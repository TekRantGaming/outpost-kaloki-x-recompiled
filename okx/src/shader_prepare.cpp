// Shaders: the cache, the shipped shader list and the launcher's shader screen.
//
// ReXGlue keeps every shader and pipeline the game has used in app.cache_root
// (shaders/shareable/584107DB.xsh and 584107DB.<path>.<api>.xpso) and compiles
// all of them for the player's graphics card when the game starts. Three rules,
// from King Kong Recompiled and Battlefield 1943 Reborn (playbook chapters 4 and 9):
//
//  1. A new version deletes the cache once, before the renderer opens it: the
//     cache's own version file differs (or is missing) and the folder goes.
//  2. The release ships a shader list collected by playing the game (shaders/
//     beside the program: Xbox 360 shader code and pipeline descriptions, not
//     graphics card binaries). A cache without a file gets the shipped one, so a
//     first play does not pause for each new effect.
//  3. The launcher's shader screen (TRG Launcher 3.0) starts the game with
//     --okx_prepare_shaders=true --okx_shader_progress=<file>. The game starts as
//     usual but muted, the renderer compiles the stored pipelines, and once the
//     runtime logs that it created them the game writes "done" and exits with 0.
//     A store with no pipelines logs nothing, so then the game is done once it
//     draws (the renderer reads the store before the first frame).
//     The progress file (rewritten whole through a temporary file):
//       state = running | done | failed
//       stage = <what is happening now>
//       done = <n>
//       total = <n>
//       message = <why it failed, in words for the player>
//       step = <label>;<done>;<total>      one per step, in order

#include "shader_prepare.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <rex/app/app.h>
#include <rex/logging/logger.h>
#include <rex/path_settings.h>
#include <rex/platform/file.h>

#include "settings.h"

namespace okx {
namespace fs = std::filesystem;

namespace {

constexpr const char* kTitle = "584107DB";

class ProgressFile {
 public:
  void Step(std::string label, uint64_t total = 1) {
    std::lock_guard lock(mutex_);
    for (StepState& s : steps_) s.done = s.total;
    steps_.push_back({std::move(label), 0, total});
    WriteLocked("running");
  }
  void Done() {
    std::lock_guard lock(mutex_);
    for (StepState& s : steps_) s.done = s.total;
    WriteLocked("done");
  }
  void Failed(std::string message) {
    std::lock_guard lock(mutex_);
    message_ = std::move(message);
    WriteLocked("failed");
  }

 private:
  struct StepState {
    std::string label;
    uint64_t done, total;
  };

  void WriteLocked(const char* state) {
    const fs::path file = fs::path(std::u8string_view(
        reinterpret_cast<const char8_t*>(Settings().shader_progress.Get().data()), Settings().shader_progress.Get().size()));
    fs::path tmp = file;
    tmp += ".tmp";
    {
      std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
      const StepState* cur = steps_.empty() ? nullptr : &steps_.back();
      f << "state = " << state << "\n";
      if (cur) f << "stage = " << cur->label << "\ndone = " << cur->done << "\ntotal = " << cur->total << "\n";
      if (!message_.empty()) f << "message = " << message_ << "\n";
      for (const StepState& s : steps_) f << "step = " << s.label << ";" << s.done << ";" << s.total << "\n";
    }
    std::error_code ec;
    fs::rename(tmp, file, ec);  // replaces the old file in one step
  }

  std::mutex mutex_;
  std::vector<StepState> steps_;
  std::string message_;
};

ProgressFile& Progress() {
  static ProgressFile p;
  return p;
}

fs::path ShaderFolder() {
  const fs::path cache = REX_PATHS().cache_root.Get();
  return cache.empty() ? fs::path() : cache / "shaders";
}

// The shipped list: shaders/ beside the program (the release's own files).
fs::path ShippedFolder() {
  return rex::platform::GetExecutableFolder() / "shaders";
}

// Watches the log for the runtime's "Created N graphics pipelines ... from the storage" (Direct3D 12) or
// "Created N graphics pipelines from Vulkan storage".
class PrepareSink : public rex::log::ILogSink {
 public:
  void Write(const rex::log::Message& m) override {
    if (done_) return;
    const std::string_view t = m.text;
    if (t.rfind("Created", 0) == 0 && t.find("graphics pipelines") != std::string_view::npos &&
        (t.find("from the storage") != std::string_view::npos || t.find("from Vulkan storage") != std::string_view::npos)) {
      done_ = true;
    }
  }
  void Flush() override {}
  std::atomic<bool> done_{false};
};

PrepareSink g_sink;
rex::ScopeGuard g_sink_guard;
std::atomic<bool> g_watching{false};
bool g_store_has_pipelines = false;
std::atomic<int> g_frames{0};

// True when a pipeline store file (*.xpso) holds more than its header.
bool StoreHasPipelines() {
  std::error_code ec;
  for (const auto& e : fs::directory_iterator(ShaderFolder() / "shareable", ec))
    if (e.path().extension() == ".xpso" && e.is_regular_file(ec) && e.file_size(ec) > 64) return true;
  return false;
}

}  // namespace

bool PreparingShaders() {
  return Settings().prepare_shaders.Get() && !Settings().shader_progress.Get().empty();
}

void PrepareShaderCache() {
  const fs::path folder = ShaderFolder();
  if (folder.empty()) return;
  std::error_code ec;
  const fs::path marker = folder / "okx-version.txt";

  // 1. A cache from another version (or with no marker) is deleted once.
  std::string have;
  if (std::ifstream in(marker); in) std::getline(in, have);
  if (have != OKX_VERSION) {
    uintmax_t removed = 0;
    if (fs::exists(folder, ec)) removed = fs::remove_all(folder, ec);
    if (removed) REXLOG_INFO("OKX: the shader cache from {} deleted ({} files) for version {}",
                             have.empty() ? "an unknown version" : have, removed, OKX_VERSION);
    fs::create_directories(folder / "shareable", ec);
    std::ofstream(marker) << OKX_VERSION << "\n";
  }

  // 2. Missing storage files come from the shipped list.
  const fs::path shipped = ShippedFolder();
  for (const auto& e : fs::directory_iterator(shipped, ec)) {
    const fs::path to = folder / "shareable" / e.path().filename();
    if (!e.is_regular_file() || fs::exists(to)) continue;
    fs::copy_file(e.path(), to, ec);
    if (!ec) REXLOG_INFO("OKX: shader list {} added to the cache", e.path().filename().string());
  }
}

void BeginShaderPreparation() {
  if (!PreparingShaders()) return;
  REXLOG_INFO("OKX: preparing shaders for the launcher's shader screen");
  Progress().Step("Reading the shader list");
  Progress().Step("Compiling shaders for your graphics card");
  g_store_has_pipelines = StoreHasPipelines();
  if (!g_store_has_pipelines) REXLOG_INFO("OKX: the shader list is empty, nothing to compile");
  g_sink_guard = rex::GetLogger().AddSink(g_sink);
  g_watching = true;
  // A start that never reaches the storage (no window, a driver error) must not
  // leave the shader screen waiting for ever.
  std::thread([] {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::minutes(15);
    while (!g_sink.done_ && std::chrono::steady_clock::now() < deadline)
      std::this_thread::sleep_for(std::chrono::milliseconds(200));
    if (g_sink.done_) {
      Progress().Done();
      REXLOG_INFO("OKX: shaders prepared");
      rex::app::RequestShutdown(0);
    } else {
      Progress().Failed("The shaders took too long to prepare. Play anyway: they are made as you play.");
      rex::app::RequestShutdown(2);
    }
  }).detach();
}

void OnGuestFrame() {
  // The storage compiles on the renderer's own thread before it draws. The log line ends the wait; without one
  // (an empty store, or a runtime that words it differently) drawing for a while means the store was read.
  if (!g_watching || g_sink.done_) return;
  const int frames = ++g_frames;
  if ((!g_store_has_pipelines && frames >= 60) || frames >= 600) g_sink.done_ = true;
}

}  // namespace okx
