// Frame rate cap and guest frame rate log.
//
// sub_820F4518 is the title's D3D swap routine in the title update's code (it
// builds the swap packet and calls VdSwap; sub_820F3CF8 in the base game), so
// it runs once per presented game frame. The game times everything by real
// elapsed time: its timer (sub_820DECB0) stores the frame delta, in 1/60 s
// units, as a float at 0x822D2518 (0x822D24E8 in the base game). So any cap
// keeps the game's speed, and the log shows the delta to prove it.
//
// okx.frame_rate: 30 is the console's rate, 0 is no cap.

#include <atomic>
#include <bit>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <thread>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <rex/logging/logger.h>
#include <rex/ppc/hook.h>
#include <rex/ppc/recompiled_code.h>

#include "settings.h"
#include "recomp_achievements.h"
#include "shader_prepare.h"

namespace okx {
namespace {

using Clock = std::chrono::steady_clock;
constexpr uint32_t kFrameDeltaAddr = 0x822D2518;

std::mutex g_mutex;
Clock::time_point g_window_start = Clock::now();
uint64_t g_window_frames = 0;
double g_window_delta = 0;

void LogGuestFrame(float delta) {
  std::lock_guard lock(g_mutex);
  ++g_window_frames;
  g_window_delta += delta;
  const auto now = Clock::now();
  const double elapsed = std::chrono::duration<double>(now - g_window_start).count();
  if (elapsed < 5.0) return;
  REXLOG_INFO("OKX: guest {:.1f} FPS, game delta {:.3f} (1/60 s units)", g_window_frames / elapsed,
              g_window_delta / double(g_window_frames));
  g_window_start = now;
  g_window_frames = 0;
  g_window_delta = 0;
}

// A high resolution waitable timer for the bulk of the wait, then a short spin.
void LimitFrameRate() {
  const int fps = Settings().frame_rate.Get();
  static Clock::time_point next{};
  if (fps <= 0 || PreparingShaders()) {
    next = {};
    return;
  }
  const auto period = std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(1.0 / fps));
  const auto now = Clock::now();
  if (next == Clock::time_point{} || now - next > period) {
    next = now + period;  // first frame, or fell behind: resync
    return;
  }
#if defined(_WIN32)
  static HANDLE timer =
      CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
  const auto coarse = next - now - std::chrono::microseconds(500);
  if (timer && coarse > Clock::duration::zero()) {
    LARGE_INTEGER due;
    due.QuadPart = -std::chrono::duration_cast<std::chrono::nanoseconds>(coarse).count() / 100;
    SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
    WaitForSingleObject(timer, INFINITE);
  }
#else
  const auto coarse = next - now - std::chrono::microseconds(1000);
  if (coarse > Clock::duration::zero()) std::this_thread::sleep_for(coarse);
#endif
  while (Clock::now() < next) std::this_thread::yield();
  next += period;
}

}  // namespace
}  // namespace okx

REX_EXTERN(__imp__sub_820F4518);
REX_HOOK_RAW(sub_820F4518) {
  okx::LimitFrameRate();
  uint32_t bits;
  std::memcpy(&bits, base + okx::kFrameDeltaAddr, sizeof(bits));
  okx::LogGuestFrame(std::bit_cast<float>(std::byteswap(bits)));
  okx::OnGuestFrame();  // shader_prepare.cpp
  okx::RecompAchievementsFrame();  // recomp_achievements.cpp
  __imp__sub_820F4518(ctx, base);
}
