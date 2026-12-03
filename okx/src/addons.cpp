// The add-ons the launcher installed (TRG Launcher 3.0, launcher2/src/addons.h),
// as the game sees them.
//
// The title update needs nothing here: its default.xexp is in the game folder
// (--game_data_root) and the runtime applies it when it loads default.xex. The
// port's code was recompiled from the updated executable, so the update is
// required: CheckTitleUpdate refuses to start without it.
//
// DLC: each pack the player gave is extracted to games/<id>/addons/dlc/<dlc id>/
// and listed in games/<id>/addons.toml:
//
//   [[dlc]]
//   id = "bounty_hunter"
//   path = "addons/dlc/bounty_hunter"    relative to addons.toml's folder
//   package = "545DD3F3BE41F6F9ADE5E5397C22917FD788304658"   the package's file name
//
// Outpost Kaloki X finds its scenario packs as marketplace content (content type
// 0x00000002): ReXGlue lists each folder under
// <user root>/0000000000000000/584107DB/00000002/<package>/ and mounts it, and
// the game reads pack.txt and blockfile.blk from it. Before the game starts, each
// installed pack is copied there under its package name, and a pack the game put
// there before (marked with okx-dlc.txt) that is no longer installed is removed.
// Any mix of the five packs, or none, works: the game offers what it finds.

#include "addons.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <vector>

#include <rex/logging/logger.h>
#include <rex/path_settings.h>

namespace okx {
namespace fs = std::filesystem;

namespace {

struct InstalledDlc {
  std::string id, package;
  fs::path folder;  // absolute
};

std::string Trim(std::string v) {
  while (!v.empty() && (v.front() == ' ' || v.front() == '\t')) v.erase(0, 1);
  while (!v.empty() && (v.back() == ' ' || v.back() == '\r' || v.back() == '\t')) v.pop_back();
  return v;
}

std::string Value(const std::string& line) {
  const size_t eq = line.find('=');
  if (eq == std::string::npos) return {};
  std::string v = Trim(line.substr(eq + 1));
  if (v.size() >= 2 && v.front() == '"' && v.back() == '"') {
    std::string out;
    for (size_t i = 1; i + 1 < v.size(); ++i) {
      if (v[i] == '\\' && i + 2 < v.size()) ++i;
      out += v[i];
    }
    return out;
  }
  return v;
}

std::string Key(const std::string& line) {
  const size_t eq = line.find('=');
  return eq == std::string::npos ? std::string() : Trim(line.substr(0, eq));
}

std::vector<InstalledDlc> ReadInstalledDlc(const fs::path& addons_toml) {
  std::vector<InstalledDlc> out;
  std::ifstream f(addons_toml, std::ios::binary);
  std::string line;
  bool in_dlc = false;
  while (std::getline(f, line)) {
    if (line.rfind("[[dlc]]", 0) == 0) {
      in_dlc = true;
      out.emplace_back();
      continue;
    }
    if (line.rfind("[", 0) == 0) {
      in_dlc = false;
      continue;
    }
    if (!in_dlc || out.empty()) continue;
    const std::string key = Key(line), value = Value(line);
    if (key == "id") out.back().id = value;
    if (key == "package") out.back().package = value;
    if (key == "path") out.back().folder = addons_toml.parent_path() / fs::path(value);
  }
  return out;
}

bool SameFiles(const fs::path& from, const fs::path& to) {
  std::error_code ec;
  for (const auto& e : fs::directory_iterator(from, ec)) {
    if (!e.is_regular_file()) continue;
    const fs::path t = to / e.path().filename();
    if (!fs::exists(t, ec) || fs::file_size(t, ec) != e.file_size(ec)) return false;
  }
  return true;
}

}  // namespace

void MountInstalledDlc(const fs::path& game_data_root) {
  const fs::path user_root = REX_PATHS().user_root.Get();
  if (game_data_root.empty() || user_root.empty()) return;
  const fs::path market = user_root / "0000000000000000" / "584107DB" / "00000002";
  const std::vector<InstalledDlc> installed = ReadInstalledDlc(game_data_root.parent_path() / "addons.toml");
  std::error_code ec;

  std::set<std::string> wanted;
  for (const InstalledDlc& d : installed) {
    if (d.package.empty() || !fs::is_directory(d.folder, ec)) continue;
    wanted.insert(d.package);
    const fs::path to = market / d.package;
    if (fs::exists(to / "okx-dlc.txt", ec) && SameFiles(d.folder, to)) continue;
    fs::create_directories(to, ec);
    fs::copy(d.folder, to, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
    if (ec) {
      REXLOG_WARN("OKX: could not add the DLC {} ({})", d.id, ec.message());
      continue;
    }
    std::ofstream(to / "okx-dlc.txt") << d.id << "\n";
    REXLOG_INFO("OKX: DLC {} added", d.id);
  }

  // Packs this code put there before and the player has since removed.
  for (const auto& e : fs::directory_iterator(market, ec)) {
    const std::string name = e.path().filename().string();
    if (!e.is_directory() || wanted.count(name) || !fs::exists(e.path() / "okx-dlc.txt")) continue;
    fs::remove_all(e.path(), ec);
    REXLOG_INFO("OKX: DLC package {} removed (no longer installed)", name);
  }
  REXLOG_INFO("OKX: {} DLC pack(s) installed", wanted.size());
}

bool HasTitleUpdate(const fs::path& game_data_root) {
  std::error_code ec;
  return fs::exists(game_data_root / "default.xexp", ec);
}

}  // namespace okx
