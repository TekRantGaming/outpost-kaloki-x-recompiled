## Outpost Kaloki X PC Port v2.0.0

A rebuild on the ReXGlue SDK v0.12.0 with the new TekRantGaming launcher.

### New
- **TRG Launcher v3**: a new home screen made for a controller as much as a mouse, with guided **Set up**, **Settings**, **Saves and install**, **Add to Steam** and one-click updates.
- **Title Update 2** is now installed with the game (it is required), and the **five scenario packs** (Bounty Hunter, Challenge of the Gods, Fireworks, Love Story, The Swarm) can be added from your own copies: none, some or all.
- **No shader stutter**: the game's shaders are built once at setup.
- **Fully portable**: everything (game files, settings, saves, logs, caches) stays in the folder you unzip, or beside the AppImage on Linux. Nothing goes in AppData, Documents or your home folder.
- **RecompLauncher** support (`recomplauncher.json` is in the release).
- **Linux**: a `.tar.xz` of the same files alongside the AppImage. Needs glibc 2.38 or newer (Ubuntu 24.04, Fedora 39, SteamOS 3.6, Bazzite).
- The game's exe now has its icon and version information.

### Coming from v1.x
v2.0 is laid out differently, so download it fresh instead of updating from v1.x: unzip it to a new folder and run **Set up** with your game package and title update. Your v1.x folder and its saves are not touched.

### New install
- **Windows:** unzip **OutpostKalokiX-v2.0.0-windows-x64.zip** anywhere you can write to, run **outpost_kaloki_x_launcher.exe** and press **Set up**.
- **Linux:** download **OutpostKalokiX-v2.0.0-linux-x86_64.AppImage**, make it executable, run it and press **Set up**.

You need your own Outpost Kaloki X Xbox Live Arcade package (title ID `584107DB`) and Title Update 2; see the README. **No game files are included.**

### SHA-256 and VirusTotal
- `OutpostKalokiX-v2.0.0-windows-x64.zip`: `d78d63b470b51c681f396486367a33562e4756dcaf0b3b82dd3cf39d2672821d` ([VirusTotal](https://www.virustotal.com/gui/file/d78d63b470b51c681f396486367a33562e4756dcaf0b3b82dd3cf39d2672821d))
- `OutpostKalokiX-v2.0.0-linux-x86_64.AppImage`: `3b34121fe2acfd13ec1e6d75b63ea53136b26ff1962628ae595451b0926a97da` ([VirusTotal](https://www.virustotal.com/gui/file/3b34121fe2acfd13ec1e6d75b63ea53136b26ff1962628ae595451b0926a97da))
- `OutpostKalokiX-v2.0.0-linux-x86_64.tar.xz`: `f5ad0851e707db8b6d0a53b7beb0a25ecdd69ab05edcb72dc25fcb8c761eba63` ([VirusTotal](https://www.virustotal.com/gui/file/f5ad0851e707db8b6d0a53b7beb0a25ecdd69ab05edcb72dc25fcb8c761eba63))

Bug reports and news: [TekRantGaming Discord](https://discord.gg/8eakYSvBZS)

This build was made with AI (Claude Code). See the README for details.
