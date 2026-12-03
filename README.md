<div align="center">

<img src="docs/images/banner.jpg" alt="Outpost Kaloki X PC Port" width="100%">

<br>

[![Latest release](https://img.shields.io/github/v/release/TekRantGaming/outpost-kaloki-x-recompiled?style=for-the-badge&label=release&color=8bd550&labelColor=07101f)](https://github.com/TekRantGaming/outpost-kaloki-x-recompiled/releases/latest)
[![Downloads](https://img.shields.io/github/downloads/TekRantGaming/outpost-kaloki-x-recompiled/total?style=for-the-badge&color=2e7d32&labelColor=07101f)](https://github.com/TekRantGaming/outpost-kaloki-x-recompiled/releases)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20Linux-00acc1?style=for-the-badge&labelColor=07101f)

### Outpost Kaloki X on PC, running natively, with the launcher and options of a modern PC release.

[<img src="https://img.shields.io/badge/Download-Windows-8bd550?style=for-the-badge&logo=windows&logoColor=white&labelColor=07101f" alt="Download for Windows" height="40">](https://github.com/TekRantGaming/outpost-kaloki-x-recompiled/releases/latest)
&nbsp;
[<img src="https://img.shields.io/badge/Download-Linux%20AppImage-00acc1?style=for-the-badge&logo=linux&logoColor=white&labelColor=07101f" alt="Download the Linux AppImage" height="40">](https://github.com/TekRantGaming/outpost-kaloki-x-recompiled/releases/latest)
&nbsp;
<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

<sub>The original Xbox 360 game code, translated to native PC code with the <a href="https://github.com/rexglue/rexglue-sdk">ReXGlue SDK</a>. <b>No game files included</b>: bring your own copy of the Outpost Kaloki X Xbox Live Arcade package.</sub>

</div>

<br>

## Highlights

<table>
<tr>
<td width="33%" valign="top">

**Up to 8K**<br>
Draw the game at 2x (1440p), 3x (4K) or up to 6x (8K), with FXAA and up to 16x texture filtering.

</td>
<td width="33%" valign="top">

**60 fps and beyond**<br>
The Xbox 360 version ran at 30 fps. Pick 60, 120, 144 or unlimited, and the game still runs at its normal speed.

</td>
<td width="33%" valign="top">

**All five scenario packs**<br>
Install the Bounty Hunter, Challenge of the Gods, Fireworks, Love Story and Swarm packs from your own copies: none, some or all.

</td>
</tr>
<tr>
<td valign="top">

**The full game, unlocked**<br>
Xbox Live Arcade games shipped as trials that you unlocked by buying them. That is no longer possible, so the full game is unlocked for you.

</td>
<td valign="top">

**Your controls, your way**<br>
Invert the camera, change its speed, set a deadzone, remap any button, adjust vibration, or play with keyboard and mouse.

</td>
<td valign="top">

**Portable, and no stutter**<br>
Everything stays in the folder you unzip it to. The game's shaders are built on your PC once, straight after setup, so it never pauses for a new effect.

</td>
</tr>
</table>

## Why this port? Isn't there already a PC version?

There is, but it is not this game. The original *Outpost Kaloki* came out on PC in 2004. A year later NinjaBee released **Outpost Kaloki X** on Xbox 360: a bigger, better version that the PC game never received.

| | PC *Outpost Kaloki* (2004) | Xbox 360 *Outpost Kaloki X* (2005) |
| --- | --- | --- |
| Levels | the original set | **more than twice as many** |
| Story campaigns | one | **two**: Adventure Story and War Story |
| Scenarios | fewer | **11**, including The Eight-Port Challenge, The Hammer and Survival |
| Challenges | none | **time challenges** with gold medal times |
| Graphics | original | **improved** |
| Achievements | none | **12** |
| Made for | mouse and keyboard | **a controller** |

Until now the only way to play it was on an Xbox 360 or an emulator. This port keeps it playable on modern PCs.

## The launcher

Version 2.0 comes with the TekRantGaming launcher v3, made for a controller as much as a mouse. It sets the game up from your own files, keeps it updated and holds every setting.

<div align="center">
<img src="docs/images/launcher-home.jpg" alt="The launcher's home screen" width="100%">
</div>

- **Set up** walks you through it: pick your game package, the title update and any scenario packs. Each file is checked, so a wrong or damaged one is caught before anything is installed.
- **Shaders** are built on your PC straight after setup (about a minute and a half), checked before every start and built again if damaged, so the game never stops to build one while you play.
- **Achievements**: an Xbox 360 style pop-up with the TRG chime; under RecompLauncher, unlocks are passed on to Recomp Achievements.
- **Coming from v1.x**: update from the v1.x launcher as usual. v2.0 moves your game files and settings in and copies your saves from where v1.x kept them; then add Title Update 2.
- **Settings**: windowed or fullscreen, resolution, frame rate, VSync, anti-aliasing, texture filtering, controller options, button remapping, keyboard and mouse keys, and achievements.
- **Saves and install**: open your save, game and log folders, back up saves, add or remove scenario packs, or reinstall.
- **Add to Steam** puts the game in your Steam library with its art, for Big Picture and Steam Deck style devices.
- **Updates**: the launcher checks this repository's releases when it opens and updates itself and the game, keeping your game files, settings and saves.
- **More from TekRantGaming**: the other ports, with their pages one click away.

### Fully portable

Nothing is written to AppData, Documents, `~/.config` or `~/.cache`. The launcher, the game, your game files, settings, saves, logs and shader caches all live in the folder you unzipped (on Linux, in an `OutpostKalokiX` folder beside the AppImage). Move or copy the folder and everything comes with it; delete it and nothing is left behind.

### RecompLauncher

This port also works with [RecompLauncher](https://recomplauncher.com). It reads `recomplauncher.json` from the release: RecompLauncher asks for your game package, title update and scenario packs, the port installs them and builds its shaders, and RecompLauncher starts the game and shows its settings. Everything then lives in RecompLauncher's own folder for the game.

## In game

<div align="center">
<img src="docs/images/game-menu.jpg" alt="The main menu at 4K" width="100%">
<sub>The main menu, rendered at 4K.</sub>
</div>

<br>

<table>
<tr>
<td width="50%"><img src="docs/images/game-station.jpg" alt="Running the space station"></td>
<td width="50%"><img src="docs/images/game-building.jpg" alt="Building a lemonade stand while visitors arrive"></td>
</tr>
<tr>
<td><img src="docs/images/game-story.jpg" alt="Choosing the Adventure Story or the War Story"></td>
<td><img src="docs/images/game-boss.jpg" alt="The Boss gives you your first job"></td>
</tr>
<tr>
<td><img src="docs/images/game-build.jpg" alt="The build menu"></td>
<td><img src="docs/images/achievement-popup.jpg" alt="An achievement pop-up over the title screen"></td>
</tr>
</table>

### Xbox 360 vs PC port

| | Xbox 360 | PC port |
| --- | :---: | :---: |
| Resolution | 1280 x 720 | up to 7680 x 4320 |
| Frame rate | 30 fps | 30 to 144 fps, or unlimited |
| Anti-aliasing | none | FXAA |
| Texture filtering | basic | up to 16x |
| Display | TV | windowed or fullscreen |
| Controls | Xbox 360 controller | any controller, remapping, keyboard and mouse |
| Camera | fixed | inverted axes, speed, deadzone |
| Scenario packs | bought on Xbox Live | from your own copies |
| Full game | bought on Xbox Live | unlocked |

## Getting started

**You need:** Windows 10 or 11 (64-bit) and a graphics card with DirectX 12, **or** 64-bit Linux with Vulkan (glibc 2.38 or newer: Ubuntu 24.04, Fedora 39, SteamOS 3.6, Bazzite and later), plus your own copies of:

| | Required | What it is |
| --- | :---: | --- |
| Outpost Kaloki X | yes | the Xbox Live Arcade package, title ID `584107DB`, game version 0.0.1.1 (21,557,248 bytes) |
| Title Update 2 | yes | the game's update to version 0.0.2.1 |
| Scenario packs | no | Bounty Hunter, Challenge of the Gods, Fireworks, Love Story, The Swarm: any of them |

The launcher checks every file and tells you if one is not the right one.

1. Download **OutpostKalokiX-v...-windows-x64.zip** from the [latest release](https://github.com/TekRantGaming/outpost-kaloki-x-recompiled/releases/latest) and unzip it anywhere you can write to (not Program Files).
2. Run **outpost_kaloki_x.exe**.
3. Press **Set up** and pick your game package, the title update and any scenario packs. The launcher installs them and builds the shaders.
4. Press **Play**.

**Linux:** download **OutpostKalokiX-v...-linux-x86_64.AppImage**, make it executable (right-click > Properties > Permissions, or `chmod +x`) and run it. Set up works the same way. A `.tar.xz` of the same files is there too, for anyone who prefers a plain folder (run `AppRun` in it).

**No game files are included.** The download is only the port: the game's files come from your own copies.

<details>
<summary><b>Building by hand (for developers)</b></summary>

```powershell
.\setup.ps1 -Package "C:\path\to\Outpost Kaloki X"   # downloads the SDK, unpacks your game, translates the code
okx\build.bat okx-release                             # the game
launcher\build.bat Release                            # the launcher
.\tools\make_release.ps1 -Version 2.0.0               # the release zips in dist\v2.0.0
```

For Linux, in Linux or WSL after `setup.ps1`: `tools/linux/build_linux.sh`, then `tools/linux/build_appimage.sh 2.0.0 <appimagetool>`.

The game builds into `okx\out\build\okx-release` and the launcher into `launcher\build`. Technical notes on every fix are in [NOTES.md](NOTES.md).

</details>

## Community

Bug reports, news and test builds: [join the TekRantGaming Discord](https://discord.gg/8eakYSvBZS).

## Credits

- **Outpost Kaloki X** by NinjaBee (Wahoo Studios), published by Microsoft in 2005.
- [**ReXGlue SDK**](https://github.com/rexglue/rexglue-sdk), which does the code translation and runs the game, built on the work of [**Xenia**](https://github.com/xenia-project/xenia) and [**XenonRecomp**](https://github.com/hedge-dev/XenonRecomp).

> [!NOTE]
> **AI disclosure:** this port was made almost entirely with Claude Code (Anthropic). The repository owner directed and tested the work; the AI did the analysis, code, tools and documentation.

> [!IMPORTANT]
> This project is not affiliated with or endorsed by NinjaBee, Wahoo Studios, Microsoft or Xbox. It contains no game code or assets. Do not open issues asking for game files.
