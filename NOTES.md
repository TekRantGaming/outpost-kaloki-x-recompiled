# Outpost Kaloki X: Xbox 360 static recompilation

Toolchain: [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) v0.12.0 (prebuilt, in `tools/rexglue/win-amd64`; Linux in `linux-amd64`).
Build: VS 2022 Build Tools (clang 19.1.5 works despite the docs asking for 20), CMake 4.4.3, Ninja 1.13.2.

**Status (2026-10-04): builds and boots to the title screen** with D3D12 rendering and SDL audio.

## v2.0 (2026-12): ReXGlue SDK v0.12.0, TRG Launcher v3, RecompLauncher

The sections after this one are the v1.x notes; where they disagree, this one is current.

- **SDK v0.12.0** (`TitleApp`, `SettingsRegistry`). The launcher still writes the flat v1 keys (`vsync`,
  `resolution_scale`, `okx_frame_rate`...): `okx/src/settings.cpp` aliases them to the v0.12 names, so old
  `outpost_kaloki_x.toml` files keep working and are not rewritten. Port defaults (full licence, windowed, cache in
  `{app.root}/cache`, synchronous shader compilation, no submit at primary buffer end, 1280x720 video mode) are set in
  the title layer. The SDK loads its modules (`rex*.dll` / `librex*.so`) from beside the program at run time, so every
  one must ship: `ldd` does not show them (tools/linux/build_appimage.sh lists them).
- **Launcher**: `launcher/` builds TRG Launcher v3 (`third_party/trg-launcher`, branch `portable-and-recomplauncher`)
  with this game's facts in `launcher/src/project.cpp`: base package (0.0.1.1, SHA1 `ADC98D32...`), Title Update 2
  (0.0.2.1, required), the five scenario packs (optional), shader preparing, portable mode, the RecompLauncher entry
  points, and the projects row (1943 Reborn and King Kong pinned first, the rest shuffled each start).
- **Title update**: the `.xexp` has no execution info (0x40006), only the delta patch descriptor 0x5FF (target
  0.0.2.1, source 0.0.1.1); the launcher's `ReadXexInfo` reads that.
- **Portable**: the launcher, the game and all they write (game files, add-ons, settings, saves, logs, shader and
  driver caches) stay in the unzipped folder. Linux: in `OutpostKalokiX` beside the AppImage, or inside the unpacked
  folder; AppRun points `MESA_SHADER_CACHE_DIR` and `__GL_SHADER_DISK_CACHE_PATH` there too.
- **Shaders** (nothing ships): after setup the launcher runs the game with `--okx_prepare_shaders` in a hidden
  640x360 window with a throwaway save folder (`cache/shader-warmup`, removed after); the game plays a built-in input script
  through the menus and a scenario for 82 s (`okx/src/shader_prepare.cpp`, `WarmupScript`), which builds all 19
  pipelines. At exit (`OnRelease`) the game writes `cache/shaders/shader-manifest.txt`: each store file's length and
  FNV-1a 64 hash. Before every Play the launcher (`GameInfo::verifies_shaders`, launcher2/src/shaders.cpp) checks the
  stores against it and prepares again if one is missing or damaged; the game also deletes a store that does not
  match at start, and then writes no manifest, so the launcher rebuilds it fully next time.
  The warm-up window never shows: the SDK creates and shows it before `OnInit`, so `OnConfigure` first calls
  `okx::HideWindowsFromStart()`, which (only when `prepare_shaders=true` is on the command line, quotes stripped, as
  the launcher quotes it on Windows) adds an SDL event watch that hides every window on `SDL_EVENT_WINDOW_SHOWN`;
  `BeginShaderPreparation` hides them all again. Frames still run while hidden. The launcher sets
  `SDL_WINDOW_ACTIVATE_WHEN_SHOWN=0` only around starting the warm-up and clears it after, so Play is not affected.
- **After preparing**, the "how to get back to the launcher" pop up offers Play, Game settings (opens the game's
  settings in the launcher) and "Play, and don't show this again" (`App::Play`, three-button `Dash::Choose`).
- **Window title**: `ui.title` / `ProjectConfig::window_title` = "Outpost Kaloki X Recompiled <version>".
- **Exe names**: the launcher is `outpost_kaloki_x(.exe)` (v1.x's game name) and the game `outpost_kaloki_x_game`, so
  v1.x's updater (which takes the first `*-windows-x64.zip` of the newest release, finds `outpost_kaloki_x.exe` in it
  and restarts that) installs the whole v2 folder and restarts into the v2 launcher. `MigrateFromV1`
  (launcher/src/project.cpp) then moves v1's `game/` and `outpost_kaloki_x.toml` into
  `games/outpost_kaloki_x`, copies saves from `Documents\outpost_kaloki_x` (Linux: `${XDG_DATA_HOME:-~/.local/share}/outpost_kaloki_x`) when v2 has none, and removes v1's
  leftovers (`rexruntime.dll`, `rexgpu-xenos.dll`, `*.old`). Tested with a harness built from v1.1.1's updater.
  **Publish order**: `packages-vX` first, then `vX` last, so `vX` is newest for v1.x (both parse as X).
- **Achievements**: the SDK draws the pop up; `okx/src/achievement_chime.cpp` restyles it as a 360 pill and plays
  the TRG chime. `okx/src/recomp_achievements.cpp` passes unlocks to RecompLauncher when
  `third_party/rl-achievements` (github.com/elripalda/RecompAchievements) is checked out; without it, stubs.
- **RecompLauncher**: `recomplauncher.json` (validated against the schema). Prepare runs the launcher with
  `--prepare --game= --update= --dlc1..5=`, which installs, builds shaders and writes
  `{data}/outpost_kaloki_x_recompiled.prepared`; `--play` starts the game and returns its exit code (4 not
  installed, 5 could not start). Everything goes in `RECOMPLAUNCHER_DATA`.
- **Test aids** (`OKX_DEV_INPUT` scripted input, `OKX_DUMP_IMAGE`) exist only in RelWithDebInfo builds
  (`OKX_DEV_AIDS`); the release scripts refuse a build that has them.
- **Releases**: `tools\make_release.ps1 -Version X` writes `dist\vX\` (players zip, plus `packages\` for the
  `packages-vX` release the launcher updates from, never marked latest); `tools/linux/build_linux.sh` and
  `tools/linux/build_appimage.sh X <appimagetool>` write the AppImage and tarball. VirusTotal before publishing.
- **Tested**: Windows (RecompLauncher route and the launcher's own install, all 5 packs; shaders built on the PC: 19
  d3d12 pipelines, loaded at the next start, a damaged store rebuilt before Play), v1.1.1's updater (harness built
  from its source) to v2 on Windows with the migration, the launcher's own Download through a local fake GitHub,
  v1.1.1 AppImage to v2 in WSL (game, settings and saves moved in), ROG Ally on Bazzite (RADV: 19 Vulkan pipelines
  built in the 82 s warm-up, steady 60 fps, damaged store rebuilt, nothing written outside the data folder).
  Not yet: a real achievement unlock (chime), the Recomp Achievements build (needs third_party/rl-achievements), a
  v2 to v2.x self-update, macOS (needs a Mac to build and test on).

## Game
- Package: XBLA STFS `LIVE` file (supply your own dump)
- Title ID `584107DB`, version 0.0.1.1, built 2005-11-04 (launch-era XBLA title)
- Contents: `default.xex` (3.2 MB) + `fsxb2/blockfiles/*.blk.bz2` (engine's own chunked bzip2 container, read by game code) + `arcadefiles/` (achievement/rating PNGs)

## Quick start
```
okx\build.bat            # configure + build (okx-relwithdebinfo by default)
okx\run.bat              # launch (launcher first; hold Shift to force it when disabled)
okx\run.bat --okx_frame_rate=0 --okx_launcher=false   # any setting can be overridden per run
```
Settings live in `outpost_kaloki_x.toml` next to the exe (written by the launcher; only non-default values,
command-line overrides are never saved). Game files default to `game\` next to the exe (the launcher installs
there from an XBLA package); `run.bat` points at `okx\assets` instead.

## Layout
| Path | What |
|---|---|
| `tools/extract_stfs.ps1`, `tools/StfsExtract.cs` | STFS extractor (no Python needed) |
| `tools/FindMissingFuncs.cs` | Finds functions only referenced via pointers (needs `okx/image.bin`) |
| `tools/snap_window.ps1` | Screenshot of just the game window |
| `game/` | Pristine extracted package |
| `okx/` | ReXGlue project (`assets/` = game files, `generated/` = recompiled C++) |
| `okx/overrides.toml` | Hand-made analysis fixes |
| `okx/missing_funcs.toml` | Scanner-found indirect-only functions (81) |
| `okx/src/outpost_kaloki_x_app.h` | App: GPU/audio setup, license mask default, image dump |
| `okx/src/fpe_guard.cpp` | Workaround for ReXGlue FP-exception bug (below) |

## Steps done
1. `tools/extract_stfs.ps1 -Package <pkg> -OutDir game`
2. `rexglue init --project-name outpost_kaloki_x --xex-path assets/default.xex --game-root assets` (inside `okx/`)
3. `rexglue codegen outpost_kaloki_x_manifest.toml` → 8340 + 83 functions, 0 errors
4. `build.bat` → `out/build/okx-relwithdebinfo/outpost_kaloki_x.exe`

## Analysis fixes
- `overrides.toml`:
  - `0x82294C98–0x82294D60`: message dispatcher only reachable via thunk `sub_8229A6E8` (vtable slot).
  - `0x82073660–0x820736B0`: qsort comparator; analyzer had split it at `0x82073680`.
- `missing_funcs.toml` (generated): static initializers (CRT `__xc_a` table: first runtime crash was
  `0x822C7110`), vtable/callback targets. Regenerate: run once with `OKX_DUMP_IMAGE=okx/image.bin`, then
  `Add-Type tools/FindMissingFuncs.cs; [FindMissingFuncs]::Run(image, partition.json, generated dir, 0x82060000, 0x822C807C, out)`.
  Then prune: candidates that cause unresolved branches are C++ EH catch funclets (`mr r8,r8` padding,
  referenced from EH tables in .rdata) living inside their parent function: remove them. Import thunks
  (`0x822C769C+`) are excluded automatically.

## Runtime fixes / settings
- **GPU**: `rexglue_setup_target(... GPU_PLUGINS xenos)` + `config.gpu_plugin = "xenos"` (else no rendering).
- **Audio**: `REX_AUDIO_BACKEND(rex::audio::sdl::SDLAudioSystem)`.
- **License**: `license_mask` cvar defaults to 1 (full game). ReXGlue's `XamContentGetLicenseMask`
  (`src/kernel/xam/xam_content.cpp`) returns this cvar verbatim, same as Xenia. Upstream default is 0 (trial).
- **FP exception bug (ReXGlue v0.10.0)**: only `XThread::Execute` calls `ctx->fpscr.InitHost()`. Guest
  callbacks run on host threads (audio worker, GPU interrupt) have cached `fpscr.csr == 0`, so the first
  `enableFlushMode()` writes MXCSR `0x8040` → all FP exceptions unmasked → `STATUS_FLOAT_INEXACT_RESULT`
  (0xC000008F) kills the process. `fpe_guard.cpp` masks + repairs `ctx->fpscr.csr` on first trap per thread.
  Proper fix upstream: seed `csr` via `InitHost()` in `FunctionDispatcher::Execute` / `ThreadState` ctor.

## Frame rate (src/frame_stats.cpp, settings.cpp)
- **The 30 FPS lock was an emulation artifact.** ReXGlue's `d3d12_submit_on_primary_buffer_end=true` (default)
  submits + waits on the host GPU at every ring-buffer end → ~27 ms/frame, which then rounds to 2 vblanks at
  60 Hz = 30 FPS. With it off the title runs uncapped (110 FPS = user's system cap).
- Guest `vsync` only paces the emulated console: 60 Hz fake vblank + `Sleep(wait/256 ms)` per poll in
  `WAIT_REG_MEM` (command_processor.cpp:1031). Host present is always immediate + tearing allowed
  (`d3d12_allow_variable_refresh_rate_and_tearing`). So the port forces guest `vsync=false` and paces with its
  own limiter (`okx_frame_rate`: high-res waitable timer + spin in the swap hook). Launcher "VSync" maps to the
  tearing flag.
- Game speed stays correct: `sub_820DE550` is a delta-time timer (QPC via `sub_820E94D8`, scale 60 → delta in
  1/60 s units, stored at `0x822D24E8`). Measured FPS × delta = 60 at 30/60/110 FPS.
- `sub_820F3CF8` = D3D swap (calls VdSwap), hooked for FPS counting (F3 overlay) + limiter.
- Busy-wait seen in profiles: `sub_820F5B50`/`sub_82105B08` = D3D "wait for GPU fence" spin.
- Overrides must be applied in `OnPostSetup`: GPU-plugin cvars don't exist until the plugin loads
  (SetFlagByName on an unregistered cvar silently fails; CLI values are queued and work).

## Input (src/input_remap.cpp)
- `sub_820E9678` = XInputGetState wrapper (only pad read). Post-call rewrite of guest XINPUT_STATE (BE):
  button/trigger remap (`okx_map_<button>`), stick inversion (`okx_invert_{ls,rs}_{x,y}`). Right stick = camera.
- Keyboard: ReXGlue `mnk_mode` + `keybind_*` cvars feed the same path, so remaps/inversion apply too.
- No gamertag setting: the title never imports XamUserGetName/GetGamerTag (profile name is hardcoded "User"
  in ReXGlue user_profile.cpp; also used as the save folder name).

## Launcher (src/launcher.cpp)
- Design follows the SMS launcher: header banner, sidebar pages (Play, Display, Graphics, Gameplay, Controls,
  Achievements, About), label+description rows with segmented controls, pill PLAY button, Enter/Esc/Ctrl+S.
  Theme = deep-space blues + Kaloki-planet green. Its ImGui style is restored when it closes.
- Art comes only from the player's files / the running game (src/art.cpp): `arcadefiles/titleicon.png` +
  achievement icons mapped via `ArcadeInfo.xml`; header = title-screen capture taken 14 s after the first frame
  of the first play (`Documents/outpost_kaloki_x/launcher/title.bmp`, via GraphicsSystem presenter
  `CaptureGuestOutput`); achievement names written to `launcher/achievements.toml` in OnPostSetup; unlock state
  read from ReXGlue's `achievements/584107DB.toml`. Procedural starfield + planet until then.
- Game art inside `Full_Common.blk.bz2` (FE_logo etc.) is PTC-compressed (`PTC+MSHM`, Microsoft Progressive
  Transform Codec) - not decodable outside the game. Block file format: u32 chunk count, u32 total size, then
  per chunk (u32 uncompressed, u32 compressed, bzip2 data); archive = 1741 x 0x60-byte entries
  (name[0x44], BE offset, BE size, ...) then data.
- Upscalers: user chose none. DLSS/FSR2+ need engine motion vectors (absent); prebuilt SDK lacks FidelityFX.
  `okx_render_quality` presets instead (Supersample/Native/Quality/Balanced/Performance/Ultra Performance =
  output/render ratios 0.5/1/1.5/1.7/2/3, rounded to integer multiples of 720p), applied before the GPU starts.
- Shown from `OnFinalizePaths` (window + ImGui exist, runtime not yet built) when `okx_launcher`, Shift held,
  or game files missing. PLAY → `CallInUIThreadDeferred(resume)`.
- GPU plugin DLL is preloaded in `OnConfigurePaths` (before config load) so its cvars (resolution_scale,
  swap_post_effect, native_2x_msaa, anisotropic_override) are registered, loaded and saveable.
- Presenter/window cvars (`present_effect`, `window_width/height`, `monitor`) are read before the launcher →
  changing them relaunches the exe with `--okx_skip_launcher=true`.
- `window_width/height` are logical (96-DPI) pixels; launcher converts with the window DPI.
- Combos only offer values the cvar allows: the prebuilt SDK has no FidelityFX, so `present_effect` only
  accepts `bilinear` (CAS/FSR hidden).
- Installer: C++ STFS extractor (`src/stfs.cpp`, port of tools/StfsExtract.cs), checks title ID 584107DB.
- Port defaults (`ApplyPortDefaults`, changed *defaults* so config/CLI still win): `license_mask=1`,
  `fullscreen=false`, `async_shader_compilation=false` (the D3D12 backend skips draws whose shader is still
  compiling, so things vanish for a moment on first sight; waiting pauses once, shaders are cached). Launcher:
  Graphics > Shader preparing. `gpu_allow_invalid_fetch_constants` (Earthworm Jim HD needs it) stays off: no
  "invalid" fetch constant warnings in any OKX log, including 2.5 min of Chapter 1.
- **Letterbox fix** (`PinGuestVideoMode`): ReXGlue's `VdQueryVideoMode` follows `window_width/height` when
  `video_mode_width/height` are unset, so an 800x600 window told the game the TV was 800x600 and Letterbox 16:9
  could not keep the shape (startup log: `OKX: guest video mode 800x600`). The guest mode is pinned to 1280x720
  (registered default cleared so ReXGlue's "non-default" check passes; only those two cvars). Pinned cvars
  (`IsPinnedCvar`: video mode, vsync, d3d12_submit_on_primary_buffer_end) are never saved or reset.
- **Settings file**: `SaveSettings` skips command-line overrides but keeps the file's own line for them, so a
  one-off `--okx_frame_rate=30` no longer erases the saved choice.
- **Version check**: the port is made for one default.xex (3,252,224 bytes, CRC32 `CCB0ACE9`, version 0.0.1.1).
  `setup.ps1` refuses another one before translating it; the launcher's Play card says "Different version of
  the game" (`GameVersionMatches`, cached per file time).
- **Updates** (`src/updater.cpp`, `okx_check_updates`, About page): GET `/releases?per_page=20` (not
  `/releases/latest`), newest non-draft release with this platform's asset (`-windows-x64.zip` /
  `-linux-x86_64.AppImage`), compared with `OKX_VERSION` (CMake `project(VERSION)`). Windows: download with
  WinHTTP, unpack with Windows' tar, rename each running exe/dll/txt to `*.old`, copy the new ones in, relaunch;
  `CleanUpPreviousUpdate()` deletes the `*.old` files at the next start. Linux: the running AppImage is
  replaced (rename over it). Same scheme as Earthworm Jim HD.

## Achievement notifications (src/toast.cpp)
- Game unlocks arrive as XGI message 0x000B0025 (XMsgStartIORequest; the title has no XamUserWriteAchievements
  import) → ReXGlue `KernelState::UnlockAchievement` → notification callback → our
  `CreateAchievementNotificationDialog()` override (`okx::AchievementToast`).
- 360-style toast: green orb with the achievement's own icon pops in, dark pill unfolds with
  "Achievement unlocked" / "<n>G - <name>", holds ~4.6 s, folds away; bottom-centre, foreground draw list.
- Chime is an original sound synthesized at runtime (PlaySound, SND_MEMORY). `achievement.wav` in the save
  folder replaces it (Microsoft's sound and Xbox logo are not used). Settings: okx_achievement_toasts/_sound/_volume.
- Port achievement "Welcome to Outpost Kaloki X" unlocks 6 s after the first frame of the first play; stored in
  `launcher/port_achievements.txt`, kept out of ReXGlue's AchievementManager so the game never sees an unknown ID.
- Launcher Achievements page: notification settings, Test notification button, PC-port section.

## Xbox Live and saving (checked 2026-10-07)
- **Leaderboards need no fix** (unlike Earthworm Jim HD): the menus check the online-users mask first and show
  the game's own "Not Online: You need to be signed in to Xbox Live to view leaderboards" box; A/B close it.
  The stats code (`sub_820E8238` -> XDK wrappers `sub_820E8AC8` by rank / `sub_820E8B28` by XUID, XEnumerate
  `sub_820E8E70`) is never reached because ReXGlue never reports a Live sign-in. The title notice ("signed in
  to a profile but not to Xbox Live", A continue) appears after Start on the title screen.
- **Saving works**: Save Game writes a content package (`<user data>/<XUID>/584107DB/00000001/
  OutpostKalokiSaveBlock.sav/`, ~265 KB + thumbnail) after XamShowDeviceSelectorUI; Load Saved enumerates it
  and lists "Chapter 1: Testing Your Wings, Time Remaining 09:54"; loading restores the chapter and timer.
- Options live in the profile's title-specific settings 0x63E83FFF/FE/FD (1000 + 756 + 0 bytes; the parser
  `sub_820877E8` needs exactly 1756 in total, version halfword 8). A never-written setting comes back "unset"
  and the game rebuilds defaults itself, so Earthworm Jim HD's profile seeding / XUID fill is not needed.

## Dev tools
- `OKX_DEV_INPUT="10:start;13:a;18:dpad_down"`: presses pad buttons (okx_map_* ids) for 150 ms at those many
  seconds after the first pad read, acting as a connected pad (`src/input_remap.cpp`). Logged as `OKX: dev input`.
- `OKX_DEV_CAPTURE="20;26.5"`: saves the game's own output (not the desktop) at those many seconds after the
  first frame to `<user data>/dev_capture/<s>.bmp`. With the two above, a test run with
  `--user_data_root=<scratch>` can reach any menu and be checked without touching the player's desktop or saves.
  Main menu: Start (title), A (Live notice), then Play / Scenarios / Load Saved / Leaderboards / Achievements /
  Help and Options. Pause menu: Start in game (Resume, Help and Options, Leaderboards, Achievements, Save Game,
  Retry Scenario, Main Menu).
- `OKX_UPDATE_TEST_VERSION=0.0.1`: makes the build look old so the update check finds the live release.
- `OKX_PROFILE=<s>` → profile.txt per-thread hotspots (symbolize with VS `llvm-symbolizer --relative-address`).
- `OKX_DUMP_IMAGE=<file>` → decrypted guest image. `tools/snap_window.ps1`, `tools/click_window.ps1`
  (screenshot / click the game window for automated UI checks).

## Build
- `okx\build.bat` puts the Visual Studio Installer folder on PATH before vcvars (vcvars runs vswhere by name)
  and uses Visual Studio's own CMake and clang, not other installs earlier on PATH. A CMake 4.x configure with
  a broken environment once left empty compiler features in the build folder ("No known features for CXX
  compiler Clang"); delete `CMakeCache.txt` and `CMakeFiles/<version>` in that folder to recover.

## Known log noise (harmless so far)
- `NtCreateFile 'saved'` fails at boot (before any save content exists); `viewer.ini` / `gametest.init` are dev files.

## Next
- Play-test with a controller: camera inversion, remapping, keyboard mode, gameplay at 60+ FPS (check physics/
  animation timing in actual gameplay, not just the title screen), achievements, audio. (Saving and the
  Xbox Live menus were checked with scripted input on 2026-10-07.)
- Report the FPSCR bug and the submit-on-primary-buffer-end stall upstream.

## Releases (from v1.1.0)
- Like the other TekRant ports: a ready-to-run Windows zip and a Linux AppImage, no game files (players install
  them from their own package in the launcher). v1.0.0 and v1.0.1 shipped a builder instead; that was a mistake.
- Windows: `tools\package_windows.ps1 -Version vX` builds okx-release and writes
  `dist\OutpostKalokiX-vX-windows-x64.zip` (OutpostKalokiX\: exe, rexruntime.dll, rexgpu-xenos.dll, README.txt,
  licenses\).
- Linux: `tools/build_appimage.sh vX` in WSL (Ubuntu 24.04, as root) builds on the Linux filesystem
  (`~/okx-linux-build`, default.xex copied there for the codegen step only) and writes
  `dist/OutpostKalokiX-vX-linux-x86_64.AppImage`. On Linux the float-trap guard is a SIGFPE handler, sound uses
  SDL3, the file picker is zenity/kdialog, and an AppImage keeps game files, settings and logs beside itself.
- The app icon (`docs/images/icon.png`, from `tools/make_icon.ps1`) is original art, not the game's.
- Publish by hand after the VirusTotal check: `gh release create vX <zip> <AppImage> --title vX --notes-file
  .github/release-notes.md`. There is no release workflow (the game code cannot be built on GitHub).
- The builder (`Build Outpost Kaloki X.bat`) stays in the repo for building from source; it is not released.

## Antivirus: keep the launcher exe plain (v2.0.0)
- Machine learning verdicts (`!ml`, SecureAge, Trapmine) score an exe that downloads (WinHTTP), starts programs and
  replaces its own files higher when it also has compressed data or a keylogger's imports. What happened:
  1. Static SDL2, PNG icon entries, a 250 KB PNG logo (entropy 7.96 to 7.99): 2/55, SecureAge + Trapmine
     ("obfuscated"). Defender clean.
  2. SDL2 as `SDL2.dll` beside the launcher, uncompressed logo: Defender `Trojan:Win32/Wacatac.C!ml` + SecureAge. Worse:
     an extra unsigned DLL is also one more file for Smart App Control (playbook chapter 10). Undone.
  3. Now: SDL2 static again (`TRG_LAUNCHER_SDL2_SHARED` OFF, forced in `launcher/CMakeLists.txt`); no embedded logo at
     all (the single-game Home draws the art logo; `ProjectConfig::logo_png` is unused here); `launcher/src/icon.ico`
     (also the game's) has only bitmap entries (`tools/make_ico.py`); ImGui's own Win32 clipboard and IME code off (SDL
     does both); full version info (`launcher.rc`, `game.rc`: InternalName, LegalCopyright) and an application manifest
     (`launcher/src/launcher.manifest`). Launcher: 3.7 MB, entropy 6.67, no 64 KB window above 7.2.
     Result: 1/54, SecureAge alone (Microsoft and Trapmine clean). For comparison the v1.1.1 launcher now scores
     many engines (`Gen:Variant.Application.Lazy`: BitDefender, GData, Emsisoft, ALYac and others).
  4. Then: built like ordinary release software (`launcher/CMakeLists.txt`): /guard:cf and /CETCOMPAT, a PE checksum
     (/RELEASE), a CodeView record naming the PDB (/DEBUG /PDBALTPATH:%_PDB%, PDB not shipped), and SDL's unused
     subsystems off (haptic, power, sensor, locale, misc, renderer, filesystem). 3.3 MB. Result: clean on VirusTotal, exe and zip (owner's scan,
     3 Dec 2026).
- SecureAge (APEX) flagged every build; it reviews false positives only through its own report page (a zipped
  sample, with the VirusTotal link).
- Before a release: check imports (pefile) and the entropy windows of every shipped binary against the last clean
  one, and put every file through VirusTotal before publishing.
- The lasting fixes are outside the code: submit each flagged file to Microsoft (WDSI, "Software developer", false
  positive) and, longer term, code signing.

## Antivirus false positive (v1.0.1)
- The official ReXGlue v0.10.0 `rexruntime.dll` (`e359209f...`) is flagged by Defender (`Wacatac.B!ml`, rexglue/rexglue-sdk#485).
  `tools/rexruntime-fix/rexruntime.dll` (`e87c3555...`) is the same v0.10.0 source rebuilt unmodified; `setup.ps1` checks both hashes
  and swaps it into the SDK (official kept as `rexruntime.dll.official-v0.10.0`). All 338 exe and 103 xenos imports are exported.
  Keep the official `rexgpu-xenos.dll` (a rebuilt one aborts at startup).
