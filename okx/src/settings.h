// The port's own settings (scope "okx") and its defaults for SDK settings.
//
// TRG Launcher 3.0 writes the game's settings file as flat keys from before SDK
// v0.11 (okx_frame_rate, resolution_scale, swap_post_effect, ...). RegisterAliases
// maps each of them to its v0.12 name, so the launcher and the game agree.

#pragma once

#include <string>

#include <rex/setting.h>
#include <rex/settings_registry.h>
#include <rex/types.h>

namespace okx {

class OkxSettings : public rex::SettingOwner {
 public:
  OkxSettings() : SettingOwner("okx") {}

  // The launcher contract (TRG Launcher 3.0, setting_prefix "okx_").
  REX_SETTING(bool, from_launcher, false, "Started by the launcher", rex::kNoSave);
  REX_SETTING(bool, prepare_shaders, false, "Build the shader cache, then exit", rex::kNoSave);
  REX_SETTING(std::string, shader_progress, "", "Where the shader screen reads progress from", rex::kNoSave);

  // Gameplay and display.
  REX_SETTING(i32, frame_rate, 60, "Frame rate cap: 30 is the console's, 0 is no cap", rex::Range{0, 1000});
  REX_SETTING(std::string, render_quality, "native", "Render resolution relative to the output");

  // Controller (right stick is the camera).
  REX_SETTING(bool, invert_x, false, "Turn the camera stick round left and right");
  REX_SETTING(bool, invert_y, false, "Turn the camera stick round up and down");
  REX_SETTING(i32, stick_sensitivity, 100, "Camera stick speed in percent", rex::Range{10, 400});
  REX_SETTING(i32, deadzone, 0, "Stick deadzone in percent", rex::Range{0, 90});
  REX_SETTING(i32, vibration, 100, "Vibration strength in percent", rex::Range{0, 100});
  REX_SETTING(std::string, remap_a, "a", "A button acts as");
  REX_SETTING(std::string, remap_b, "b", "B button acts as");
  REX_SETTING(std::string, remap_x, "x", "X button acts as");
  REX_SETTING(std::string, remap_y, "y", "Y button acts as");
  REX_SETTING(std::string, remap_lb, "lb", "Left bumper acts as");
  REX_SETTING(std::string, remap_rb, "rb", "Right bumper acts as");
  REX_SETTING(std::string, remap_lt, "lt", "Left trigger acts as");
  REX_SETTING(std::string, remap_rt, "rt", "Right trigger acts as");
  REX_SETTING(std::string, remap_start, "start", "Start acts as");
  REX_SETTING(std::string, remap_back, "back", "Back acts as");
  REX_SETTING(std::string, remap_ls, "ls", "Left stick click acts as");
  REX_SETTING(std::string, remap_rs, "rs", "Right stick click acts as");

  // Achievement pop ups.
  REX_SETTING(bool, achievement_toasts, true, "Show achievement pop ups");
  REX_SETTING(bool, achievement_sound, true, "Play the achievement sound");
  REX_SETTING(i32, achievement_volume, 80, "Achievement sound volume in percent", rex::Range{0, 100});

  // The launcher writes a single draw scale; the SDK has one per axis.
  REX_SETTING(i32, resolution_scale, 0, "Draw scale from 720p for both axes (0 keeps the SDK's)", rex::Range{0, 8});
};

OkxSettings& Settings();

// Old flat names (the launcher's and SDK v0.10's) for the v0.12 settings.
void RegisterAliases(rex::SettingsRegistry& registry);

// The port's defaults, written at the title layer so the settings file and the
// command line still win.
rex::Result<void> ApplyPortDefaults(rex::SettingsRegistry& registry);

// Values derived from the settings file once it is read (the draw scale).
void ApplyDerived(rex::SettingsRegistry& registry);

}  // namespace okx
