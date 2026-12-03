#pragma once

#include <filesystem>

namespace okx {

// Copies each DLC pack the launcher installed to where ReXGlue lists
// marketplace content, and removes the ones no longer installed. See addons.cpp.
void MountInstalledDlc(const std::filesystem::path& game_data_root);

// The title update's default.xexp is in the game folder.
bool HasTitleUpdate(const std::filesystem::path& game_data_root);

}  // namespace okx
