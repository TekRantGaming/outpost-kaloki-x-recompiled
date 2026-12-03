// Outpost Kaloki X for PC: the Xbox Live Arcade game with its title update,
// recompiled with the ReXGlue SDK v0.12.0.
//
// TRG Launcher 3.0 (../launcher) installs the player's game, title update and
// DLC, prepares the shaders and starts this program with
//   --okx_from_launcher=true --app.root=<games/outpost_kaloki_x> --game_data_root=<.../game>
// It also runs on its own: the settings file, saves, logs and shader cache stay
// in one folder either way (paths.cpp).

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

#include <rex/app/title_app.h>
#include <rex/kernel/title_runtime.h>
#include <rex/logging/logger.h>
#include <rex/platform/process.h>
#include <rex/settings_registry.h>
#include <rex/ui/ui_system.h>

#include "achievement_chime.h"
#include "addons.h"
#include "recomp_achievements.h"
#include "generated/default/outpost_kaloki_x_init.h"
#include "paths.h"
#include "settings.h"
#include "shader_prepare.h"

namespace {

// Exit codes the launchers explain to the player (recomplauncher.json exit_codes).
constexpr rex::i32 kExitNoTitleUpdate = 3;
constexpr rex::i32 kExitNoGameFiles = 4;

std::filesystem::path SettingPath(rex::SettingsRegistry& registry, std::string_view name) {
  auto s = registry.Find(name);
  return s && *s ? std::filesystem::path((*s)->GetText()) : std::filesystem::path();
}

}  // namespace

class OutpostKalokiXApp : public rex::app::TitleApp {
 public:
  OutpostKalokiXApp() : TitleApp("outpost_kaloki_x", kPPCImageConfig) {}

 protected:
  rex::Result<void> OnConfigure(rex::SettingsRegistry& settings) override {
    okx::HideWindowsFromStart();
    if (auto r = settings.Register(okx::Settings()); !r) return r;
    okx::RegisterAliases(settings);
    okx::ApplyPortableRoot(settings);
    if (auto r = okx::ApplyPortDefaults(settings); !r) return r;
    okx::ApplyDerived(settings);
    registry_ = &settings;
    return TitleApp::OnConfigure(settings);
  }

  rex::Result<void> OnInit() override {
    if (auto r = TitleApp::OnInit(); !r) return r;
    REXLOG_INFO("OKX: Outpost Kaloki X {} (ReXGlue {})", OKX_VERSION, "0.12.0");
    const std::filesystem::path game = SettingPath(*registry_, "title.game_root");
    std::error_code ec;
    if (game.empty() || !std::filesystem::exists(game / "default.xex", ec)) {
      Refuse(kExitNoGameFiles, "Game files needed",
             "Outpost Kaloki X needs your own copy of the game. Start it from its launcher and install your Xbox "
             "Live Arcade package there.");
      return {};
    }
    if (!okx::HasTitleUpdate(game)) {
      Refuse(kExitNoTitleUpdate, "Title update needed",
             "This port is built on the game's Title Update 2 (version 0.0.2.1). Add it in the launcher: "
             "Settings, Add-ons, Title update.");
      return {};
    }
    if (!GetUI().IsHeadless()) okx::StyleAchievementPopUp(GetUI());
    okx::PrepareShaderCache();
    okx::MountInstalledDlc(game);
    if (okx::PreparingShaders()) {
      (void)registry_->SetText("apu.mute", "true");  // the shader screen is silent
      okx::BeginShaderPreparation();
    }
    return {};
  }

  rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
    // Test aid: OKX_DUMP_IMAGE=<file> writes the loaded, title updated image
    // (0x82000000 onwards) for analysis (tools/find_missing_funcs.py). Test builds only.
#if OKX_DEV_AIDS
    if (const char* dump = std::getenv("OKX_DUMP_IMAGE"); dump && *dump) {
      const rex::u8* image = title.GetMembase().GetBase() + kPPCImageConfig.image_base;
      std::ofstream(dump, std::ios::binary).write(reinterpret_cast<const char*>(image), kPPCImageConfig.image_size);
      REXLOG_INFO("OKX: image written to {}", dump);
    }
#endif
    okx::ConnectRecompAchievements(title.GetAchievementManager());
    // Never released: the achievement manager goes with the title (TitleApp's final OnStop, before any hook of
    // ours) and drops its callbacks then, so unregistering afterwards would reach a manager that is gone.
    if (!achievements_) achievements_ = new rex::ScopeGuard(okx::ListenForAchievements(title.GetAchievementManager()));
    return TitleApp::OnTitleLaunch(title);
  }

  // After the renderer has closed its shader store: the manifest the launcher checks (shader_prepare.cpp).
  void OnShutdown() override {
    okx::DisconnectRecompAchievements();
    TitleApp::OnShutdown();
  }

  void OnRelease() override {
    TitleApp::OnRelease();
    okx::FinishShaderCache();
  }

  // The game has a Return to Arcade item that ends the title: close, so the
  // launcher comes back, instead of asking to restart.
  void OnTitleExit(rex::kernel::TitleExitReason reason) override {
    REXLOG_INFO("OKX: the game ended ({})", static_cast<int>(reason));
    rex::app::RequestShutdown(0);
  }

 private:
  void Refuse(rex::i32 code, std::string_view heading, std::string_view body) {
    REXLOG_WARN("OKX: {}: {}", heading, body);
    if (!okx::Settings().from_launcher.Get() && !okx::PreparingShaders())
      GetUI().ShowMessage(rex::MessageType::kError, heading, body);
    rex::app::RequestShutdown(code);
  }

  rex::SettingsRegistry* registry_ = nullptr;
  rex::ScopeGuard* achievements_ = nullptr;
};

REX_TITLE_APP(OutpostKalokiXApp)
