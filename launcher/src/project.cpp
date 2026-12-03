// Outpost Kaloki X Recompiled's launcher: TRG Launcher 3.0 (one game). Everything specific to the port is here.
//
// Portable: the launcher, the game and everything they write stay in the launcher's folder (Windows) or in an
// OutpostKalokiX folder beside the AppImage (Linux). Under RecompLauncher everything goes in its data folder
// instead, and its --prepare and --play modes are used (recomplauncher.json).

#include <trg/launcher3.h>

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>
#endif


namespace {

using trg::launcher3::DlcInfo;
using trg::launcher3::GameInfo;
using trg::launcher3::InstallSource;
using trg::launcher3::OtherProject;

constexpr const char* kRaw = "https://raw.githubusercontent.com/TekRantGaming/";

// Other TekRantGaming projects. Battlefield 1943 Reborn and King Kong first, always; the rest are shuffled each time
// the launcher starts (ProjectConfig::other_projects_pinned).
std::vector<OtherProject> OtherProjects() {
  static const std::string base = kRaw;
  // Art from each repo's own docs/steam folder (kept alive by these strings for the whole run).
  static const std::string whopping_wide = base + "whopping-recompilation-collection/main/docs/steam/wide.png",
                           whopping_hero = base + "whopping-recompilation-collection/main/docs/steam/hero.png",
                           cnr_wide = base + "cartoon-network-racing-recompiled/main/docs/steam/wide.png",
                           cnr_hero = base + "cartoon-network-racing-recompiled/main/docs/steam/hero.png",
                           muppet_wide = base + "muppet-racemania-recompiled/main/docs/steam/wide.png",
                           muppet_hero = base + "muppet-racemania-recompiled/main/docs/steam/hero.png",
                           trials_wide = base + "Trials-ReVolution-Collection/main/docs/steam/wide.png",
                           trials_hero = base + "Trials-ReVolution-Collection/main/docs/steam/hero.png",
                           birds_wide = base + "angry-birds-re-hatched-collection/main/docs/steam/wide.png",
                           birds_hero = base + "angry-birds-re-hatched-collection/main/docs/steam/hero.png",
                           avp_header = base + "avp-evolution-pc-edition/main/docs/images/header.jpg";
  const std::vector<OtherProject>& trg = trg::hub::TrgProjects();
  auto from_trg = [&](const char* repo) {
    for (const OtherProject& p : trg)
      if (std::string(p.repo) == repo) return p;
    return OtherProject{repo, "TekRantGaming", repo, "", ""};
  };
  return {
      // Pinned, in this order.
      // Its SteamGridDB art (Battlefield 1943, game 5248468): the wide Reborn grid and the game's hero.
      {"Battlefield 1943 Reborn", "TekRantGaming", "Battlefield-1943-Reborn",
       "https://cdn2.steamgriddb.com/grid/ebd0afd3781bb3e963025fae35e53ffd.png",
       "https://cdn2.steamgriddb.com/hero/aa826555e21b7c95a06600456effd501.png"},
      from_trg("king-kong-recompiled"),
      // Shuffled.
      {"AVP Evolution PC Edition", "TekRantGaming", "avp-evolution-pc-edition", avp_header.c_str(),
       avp_header.c_str()},
      {"The Whopping Recompilation Collection", "TekRantGaming", "whopping-recompilation-collection",
       whopping_wide.c_str(), whopping_hero.c_str()},
      {"Cartoon Network Racing Recompiled", "TekRantGaming", "cartoon-network-racing-recompiled", cnr_wide.c_str(),
       cnr_hero.c_str()},
      {"Muppet RaceMania Recompiled", "TekRantGaming", "muppet-racemania-recompiled", muppet_wide.c_str(),
       muppet_hero.c_str()},
      {"Trials ReVolution Collection", "TekRantGaming", "Trials-ReVolution-Collection", trials_wide.c_str(),
       trials_hero.c_str()},
      {"Angry Birds Re-Hatched Collection", "TekRantGaming", "angry-birds-re-hatched-collection",
       birds_wide.c_str(), birds_hero.c_str()},
      from_trg("earthworm-jim-hd-recompiled"),
      from_trg("south-park-tower-defense-recompiled"),
      from_trg("point-blank-recompiled"),
      from_trg("simpsons-wrestling-recompiled"),
  };
}

// Players coming from v1.x (one program that was launcher and game, its data in Documents). v1.x's updater installs
// this release over the v1.x folder (it takes the folder holding outpost_kaloki_x.exe: this launcher), and some
// players unzip v2 where v1 was. Once, before the launcher starts (never under RecompLauncher, whose data folder
// is its own):
//  - v1.x's installed game (game\ beside the program) moves to games\outpost_kaloki_x\game: Set up then only asks
//    for the title update, which v1.x did not use;
//  - v1.x's settings file moves beside the game (the game still reads its v1.x keys, okx/src/settings.cpp);
//  - v1.x's saves and options are COPIED in from its user folder (Documents\outpost_kaloki_x on Windows,
//    ~/.local/share/outpost_kaloki_x on Linux), which is only read, when this copy has none of its own;
//  - v1.x's leftover program files (its old exe kept as .old, rexruntime.dll, rexgpu-xenos.dll, README.txt) go.
// What happened is written to v1-import.txt beside the game.
namespace fs = std::filesystem;

fs::path V1UserFolder() {
#if defined(_WIN32)
  PWSTR docs = nullptr;
  fs::path out;
  if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &docs)) && docs) out = fs::path(docs) / "outpost_kaloki_x";
  CoTaskMemFree(docs);
  return out;
#else
  // v1.x's SDK kept it in the XDG data folder (librexruntime.so: XDG_DATA_HOME, else ~/.local/share).
  if (const char* xdg = std::getenv("XDG_DATA_HOME"); xdg && *xdg) return fs::path(xdg) / "outpost_kaloki_x";
  const char* home = std::getenv("HOME");
  return home && *home ? fs::path(home) / ".local" / "share" / "outpost_kaloki_x" : fs::path();
#endif
}

bool IsXuid(const std::string& name) {
  if (name.size() != 16) return false;
  for (char c : name)
    if (!std::isxdigit(static_cast<unsigned char>(c))) return false;
  return true;
}

bool HasSaves(const fs::path& user) {
  std::error_code ec;
  if (fs::exists(user / "584107DB" / "profile", ec)) return true;
  for (const auto& e : fs::directory_iterator(user, ec))
    if (IsXuid(e.path().filename().string()) && fs::exists(e.path() / "584107DB" / "00000001", ec)) return true;
  return false;
}

void MigrateFromV1() {
  if (const char* rl = std::getenv("RECOMPLAUNCHER"); rl && *rl) return;
  fs::path v1, game;
#if defined(_WIN32)
  wchar_t exe[MAX_PATH];
  if (!GetModuleFileNameW(nullptr, exe, MAX_PATH)) return;
  v1 = fs::path(exe).parent_path();
  game = v1 / "games" / "outpost_kaloki_x";
#else
  const char* appimage = std::getenv("APPIMAGE");
  if (!appimage || !*appimage) return;  // only the AppImage had a v1.x
  v1 = fs::path(appimage).parent_path();
  game = v1 / "OutpostKalokiX" / "games" / "outpost_kaloki_x";
#endif
  std::error_code ec;
  const fs::path report = game / "v1-import.txt";
  if (fs::exists(report, ec)) return;
  std::string done;
  // The installed game and the settings.
  if (fs::exists(v1 / "game" / "default.xex", ec) && !fs::exists(game / "game", ec)) {
    fs::create_directories(game, ec);
    fs::rename(v1 / "game", game / "game", ec);
    if (!ec) done += "game files moved from " + (v1 / "game").u8string() + "\n";
  }
  if (fs::exists(v1 / "outpost_kaloki_x.toml", ec) && !fs::exists(game / "outpost_kaloki_x.toml", ec)) {
    fs::create_directories(game, ec);
    fs::rename(v1 / "outpost_kaloki_x.toml", game / "outpost_kaloki_x.toml", ec);
    if (!ec) done += "settings moved from " + (v1 / "outpost_kaloki_x.toml").u8string() + "\n";
  }
  // Saves and options: copied, the v1.x folder is left as it is.
  const fs::path from = V1UserFolder(), user = game / "user";
  if (!from.empty() && fs::exists(from / "584107DB", ec) && !HasSaves(user)) {
    std::vector<std::pair<fs::path, fs::path>> parts = {{from / "584107DB", user / "584107DB"}};
    for (const auto& e : fs::directory_iterator(from, ec)) {
      const std::string name = e.path().filename().string();
      if (IsXuid(name) && name != "0000000000000000" && fs::exists(e.path() / "584107DB", ec))
        parts.push_back({e.path() / "584107DB", user / name / "584107DB"});
    }
    for (const auto& [a, b] : parts) {
      if (!fs::exists(a, ec)) continue;
      fs::create_directories(b, ec);
      fs::copy(a, b, fs::copy_options::recursive | fs::copy_options::skip_existing, ec);
      done += (ec ? "could not copy " : "saves copied from ") + a.u8string() + "\n";
    }
  }
#if defined(_WIN32)
  // v1.x's program files, only where v1.x's runtime shows it was there.
  if (fs::exists(v1 / "rexruntime.dll", ec)) {
    for (const char* f : {"outpost_kaloki_x.exe.old", "rexruntime.dll", "rexgpu-xenos.dll", "rexruntime.dll.old",
                          "rexgpu-xenos.dll.old", "README.txt", "fpe.log"})
      if (fs::remove(v1 / f, ec)) done += std::string("removed v1.x's ") + f + "\n";
  }
#endif
  if (done.empty() && !fs::exists(game, ec)) return;  // nothing from v1.x, and nothing set up yet: look again later
  fs::create_directories(game, ec);
  std::ofstream(report) << "Outpost Kaloki X Recompiled " PROJECT_VERSION ": moving in from v1.x\n"
                        << (done.empty() ? std::string("nothing from v1.x found\n") : done);
}

trg::launcher3::ProjectConfig OutpostKalokiX() {
  trg::launcher3::ProjectConfig p;
  p.name = "Outpost Kaloki X Recompiled";
  p.id = "outpost_kaloki_x_recompiled";
  p.version = PROJECT_VERSION;  // from CMake
  p.window_title = "Outpost Kaloki X Recompiled " PROJECT_VERSION;
  p.home_line = "Build the station, keep the aliens happy";
  p.about =
      "Outpost Kaloki X for PC, a native recompilation of the Xbox Live Arcade game made with the ReXGlue SDK. It "
      "needs your own copy of the game and its Title Update 2. All five scenario packs work, in any mix.";
  p.made_by = "NinjaBee, 2007";
  p.region = "World";
  // No built in logo: the single game Home draws the game's logo art (game.art_logo), and pictures packed inside the
  // exe count against it with antivirus scores.

  // Art: this repo's own docs/steam pictures (there is no SteamGridDB entry). steamgriddb_id only names the cache.
  static const std::string art = std::string(kRaw) + "outpost-kaloki-x-recompiled/main/docs/steam/";
  static const std::string cover = art + "cover.png", hero = art + "hero.png", logo = art + "logo.png";
  GameInfo game = {
      "outpost_kaloki_x", "Outpost Kaloki X", "outpost_kaloki_x_game.exe", "OutpostKalokiXGame", 0x584107DB,
      ImVec4(0.42f, 0.74f, 0.30f, 1.0f), "Run a space station for the strangest customers in the galaxy.",
      InstallSource::kPackage, 584107, cover.c_str(), hero.c_str(), logo.c_str(),
      "0.0.1.1", "184E782DEB7F52EC476A563C6BB17BC8B451259A58", "21,557,248 bytes",
      "ADC98D32346DC02770F80C4F9A69A031903DC220", "F2EC9CE09A29060439F30BFCC246401F", "5875D95E", nullptr,
      "about 25 MB"};

  // The port is built on Title Update 2: setup needs it straight after the game.
  game.title_update.name = "Title Update 2";
  game.title_update.version = "0.0.2.1";
  game.title_update.required = true;
  game.title_update.note = "The port is built on this update, so the game needs it.";
  game.title_update.copy_name = "CADEA11928F31F3EA06BFFE8EC3E54B800275EDA58";
  game.title_update.copy_size = "208,896 bytes";
  game.title_update.copy_sha1 = "7D2D0B23DBC7772415DA0C0D9B77CD2113E01ED3";

  // The five scenario packs: none, some or all.
  game.dlc = {
      DlcInfo{"bounty_hunter", "Bounty Hunter Scenario", "Bounty Hunter", "545DD3F3BE41F6F9ADE5E5397C22917FD788304658",
              false, "Adds the Bounty Hunter scenario."},
      DlcInfo{"challenge_gods", "Challenge of the Gods Scenario", "Challenge of the Gods",
              "290ECB572EF5C921B2ECF0F11B6E95673E52365258", false, "Adds the Challenge of the Gods scenario."},
      DlcInfo{"fireworks", "Fireworks Scenario", "Fireworks", "36821133F240E8543350F483963E978F9159BC7458", false,
              "Adds the Fireworks Sandbox scenario."},
      DlcInfo{"love_story", "Love Story Scenario", "Love Story", "59EF6B6B6457DB14A8040E0C49674E10F1CEEBCD58", false,
              "Adds the Love Story scenario."},
      DlcInfo{"swarm", "The Swarm Scenario", "Swarm", "B577A6C058678EDE20486FF70639A50B3BB483A958", false,
              "Adds The Swarm scenario."},
  };
  game.prepares_shaders = true;
  // Built on the player's PC (nothing of the game ships): the game plays a short walk through its menus with a
  // throwaway save folder in a small window, then writes a manifest the launcher checks before every Play
  // (okx/src/shader_prepare.cpp).
  game.verifies_shaders = true;
  game.shader_args = {"--app.user_root={dir}/cache/shader-warmup", "--ui.fullscreen=false", "--ui.window_width=640",
                      "--ui.window_height=360"};
  p.games = {game};

  // Releases: vX holds the launcher, packages-vX the files it installs (launcher2/README.md).
  p.repo = "TekRantGaming/outpost-kaloki-x-recompiled";
  p.packages_tag_prefix = "packages-v";
  p.launcher_zip = "OutpostKalokiX";
  p.launcher_exe = "outpost_kaloki_x";  // the name v1.x had (launcher/CMakeLists.txt)
  p.linux_data_folder = "OutpostKalokiX";

  // The game side (okx/src): settings start with okx_, --okx_from_launcher=true turns on return to launcher.
  p.setting_prefix = "okx_";
  p.from_launcher_flag = "--okx_from_launcher=true";
  p.test_background_env = "OKX_TEST_BACKGROUND";
  p.release_server_env = "OKX_RELEASE_SERVER";
  p.features.render_quality = false;      // no upscaler modes in this port
  p.features.achievement_toasts = false;  // the SDK's own achievement pop up...
  p.features.achievement_chime = true;    // ...with the TRG chime (okx/src/achievement_chime.cpp)
  p.features.output_resolution = false;   // Window size and Render resolution rows

  p.discord_url = "https://discord.gg/8eakYSvBZS";
  p.steam_art_base = art;
  p.other_projects = OtherProjects();
  p.other_projects_pinned = 2;

  p.portable = true;
  p.recomplauncher = true;
  return p;
}

}  // namespace

int main(int argc, char** argv) {
  MigrateFromV1();
  return trg::launcher3::Run(OutpostKalokiX(), argc, argv);
}
