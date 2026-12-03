## Outpost Kaloki X PC Port v2.0.0

A rebuild on the ReXGlue SDK v0.12.0 with the new TekRantGaming launcher.

### New
- **TRG Launcher v3**: a new home screen made for a controller as much as a mouse, with guided **Set up**, **Settings**, **Saves and install**, **Add to Steam** and one-click updates.
- **Title Update 2** is now installed with the game (it is required), and the **five scenario packs** (Bounty Hunter, Challenge of the Gods, Fireworks, Love Story, The Swarm) can be added from your own copies: none, some or all.
- **No shader stutter**: the game's shaders are built on your PC, for your graphics card, straight after setup (about a minute and a half, in a small window). They are checked before every start and built again if anything has damaged them.
- **Fully portable**: everything (game files, settings, saves, logs, caches) stays in the folder you unzip, or beside the AppImage on Linux. Nothing goes in AppData, Documents or your home folder.
- **RecompLauncher** support (`recomplauncher.json` is in the release).
- **Linux**: a `.tar.xz` of the same files alongside the AppImage. Needs glibc 2.38 or newer (Ubuntu 24.04, Fedora 39, SteamOS 3.6, Bazzite).
- **Achievement pop-up** shaped like the Xbox 360's, with the TRG chime (sound and volume in the launcher's settings).
- **Recomp Achievements**: under RecompLauncher, your unlocks are passed on to its profiles and leaderboards.
- The window is titled **Outpost Kaloki X Recompiled 2.0.0**, and the game's exe has its icon and version information.
- The licences of everything the port is built from are in the `licenses` folders.

### Coming from v1.x
Update from the v1.x launcher as usual: it installs v2.0 into the same folder and restarts into the new launcher, which moves your v1.x game files and settings in and copies your saves from `Documents\outpost_kaloki_x` (on Linux from `~/.local/share/outpost_kaloki_x`; the old copy is left as it was). Then press **Continue setup** and add Title Update 2, which v2.0 needs, and any scenario packs.

You can also download v2.0 fresh: unzip it to a new folder and run **Set up**.

### New install
- **Windows:** unzip **OutpostKalokiX-v2.0.0-windows-x64.zip** anywhere you can write to, run **outpost_kaloki_x.exe** and press **Set up**.
- **Linux:** download **OutpostKalokiX-v2.0.0-linux-x86_64.AppImage**, make it executable, run it and press **Set up**.

You need your own Outpost Kaloki X Xbox Live Arcade package (title ID `584107DB`) and Title Update 2; see the README. **No game files are included.**

### SHA-256 and VirusTotal
- `OutpostKalokiX-v2.0.0-windows-x64.zip`: `49e54c478cf1431baf6d9ef8e3dc154c6d38befdeb9b37ad3aa0d4dcd7873f8e` ([VirusTotal](https://www.virustotal.com/gui/file/49e54c478cf1431baf6d9ef8e3dc154c6d38befdeb9b37ad3aa0d4dcd7873f8e))
- `OutpostKalokiX-v2.0.0-linux-x86_64.AppImage`: `7cc3f1ce71e63ba9e4d4e77e1dea6a3eb798ef4bc750708b003f644e1e9730f9` ([VirusTotal](https://www.virustotal.com/gui/file/7cc3f1ce71e63ba9e4d4e77e1dea6a3eb798ef4bc750708b003f644e1e9730f9))
- `OutpostKalokiX-v2.0.0-linux-x86_64.tar.xz`: `9c0e8b4e78032b327658617f2f814f2dedc475daea931beed5debc7d400447d8` ([VirusTotal](https://www.virustotal.com/gui/file/9c0e8b4e78032b327658617f2f814f2dedc475daea931beed5debc7d400447d8))

Bug reports and news: [TekRantGaming Discord](https://discord.gg/8eakYSvBZS)

This build was made with AI (Claude Code). See the README for details.
