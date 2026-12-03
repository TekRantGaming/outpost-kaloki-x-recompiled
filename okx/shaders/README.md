# The shipped shader lists

Xbox 360 shader code and pipeline descriptions the game uses, collected by playing (menus, chapter 1 with its build
menus), so a first play does not pause for each new effect. Not graphics card binaries: each player's PC compiles
them for its own card (the launcher's shader screen, or the first start).

One list per graphics API, because Direct3D 12 and Vulkan both name their shader store `584107DB.xsh` but write it in
different versions, so each one wipes the other's:

- `d3d12/`: shipped in the Windows release (`games/outpost_kaloki_x/shaders`)
- `vulkan/`: shipped in the Linux release (`usr/bin/shaders`)

Collect again after a change that adds effects: `tools\testrun.ps1 -Name shaders -Seconds 240 -DevInput ...
-Extra @("--gpu.driver=d3d12")` (and `vulkan`), into a fresh folder, then copy `cache/shaders/shareable/584107DB.*`.
