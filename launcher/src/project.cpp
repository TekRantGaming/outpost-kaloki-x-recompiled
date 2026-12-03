// Outpost Kaloki X Recompiled's launcher: TRG Launcher 3.0 (one game). Everything specific to the port is here.
//
// Portable: the launcher, the game and everything they write stay in the launcher's folder (Windows) or in an
// OutpostKalokiX folder beside the AppImage (Linux). Under RecompLauncher everything goes in its data folder
// instead, and its --prepare and --play modes are used (recomplauncher.json).

#include <trg/launcher3.h>

#include "logo_png.h"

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
                           bf_hero = base + "Battlefield-1943-Reborn/main/docs/images/readme/hero.png",
                           avp_header = base + "avp-evolution-pc-edition/main/docs/images/header.jpg";
  const std::vector<OtherProject>& trg = trg::hub::TrgProjects();
  auto from_trg = [&](const char* repo) {
    for (const OtherProject& p : trg)
      if (std::string(p.repo) == repo) return p;
    return OtherProject{repo, "TekRantGaming", repo, "", ""};
  };
  return {
      // Pinned, in this order.
      {"Battlefield 1943 Reborn", "TekRantGaming", "Battlefield-1943-Reborn", bf_hero.c_str(), bf_hero.c_str()},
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

trg::launcher3::ProjectConfig OutpostKalokiX() {
  trg::launcher3::ProjectConfig p;
  p.name = "Outpost Kaloki X Recompiled";
  p.id = "outpost_kaloki_x_recompiled";
  p.version = PROJECT_VERSION;  // from CMake
  p.home_line = "Build the station, keep the aliens happy";
  p.about =
      "Outpost Kaloki X for PC, a native recompilation of the Xbox Live Arcade game made with the ReXGlue SDK. It "
      "needs your own copy of the game and its Title Update 2. All five scenario packs work, in any mix.";
  p.made_by = "NinjaBee, 2007";
  p.region = "World";
  p.logo_png = kOkxLogoPng;
  p.logo_png_size = sizeof kOkxLogoPng;

  // Art: this repo's own docs/steam pictures (there is no SteamGridDB entry). steamgriddb_id only names the cache.
  static const std::string art = std::string(kRaw) + "outpost-kaloki-x-recompiled/main/docs/steam/";
  static const std::string cover = art + "cover.png", hero = art + "hero.png", logo = art + "logo.png";
  GameInfo game = {
      "outpost_kaloki_x", "Outpost Kaloki X", "outpost_kaloki_x.exe", "OutpostKalokiXGame", 0x584107DB,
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
  p.games = {game};

  // Releases: vX holds the launcher, packages-vX the files it installs (launcher2/README.md).
  p.repo = "TekRantGaming/outpost-kaloki-x-recompiled";
  p.packages_tag_prefix = "packages-v";
  p.launcher_zip = "OutpostKalokiX";
  p.launcher_exe = "outpost_kaloki_x_launcher";
  p.linux_data_folder = "OutpostKalokiX";

  // The game side (okx/src): settings start with okx_, --okx_from_launcher=true turns on return to launcher.
  p.setting_prefix = "okx_";
  p.from_launcher_flag = "--okx_from_launcher=true";
  p.test_background_env = "OKX_TEST_BACKGROUND";
  p.release_server_env = "OKX_RELEASE_SERVER";
  p.features.render_quality = false;      // no upscaler modes in this port
  p.features.achievement_toasts = false;  // the SDK's own achievement pop up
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

int main(int argc, char** argv) { return trg::launcher3::Run(OutpostKalokiX(), argc, argv); }
