#!/usr/bin/env bash
# Tests the Linux release in WSL as RecompLauncher runs it: the tarball unpacked, APPIMAGE unset, APPDIR set,
# RECOMPLAUNCHER=1 and RECOMPLAUNCHER_DATA in the folder. Everything stays in <work>/linux-test.
#   bash test_wsl.sh <version> <work folder> <game files folder>
set -uo pipefail
VERSION="$1"; WORK="$2"; FILES="$3"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
T="$WORK/linux-test"
rm -rf "$T"; mkdir -p "$T"
tar -C "$T" -xJf "$ROOT/dist/linux/OutpostKalokiX-v$VERSION-linux-x86_64.tar.xz"
I="$T/OutpostKalokiX"
export RECOMPLAUNCHER=1 RECOMPLAUNCHER_DATA="$I/recompdata" APPDIR="$I"
unset APPIMAGE
mkdir -p "$RECOMPLAUNCHER_DATA"
cd /tmp
echo "== prepare"
"$I/AppRun" --prepare \
  "--game=$FILES/Base game/Outpost Kaloki X (World) (XBLA)/584107DB/000D0000/184E782DEB7F52EC476A563C6BB17BC8B451259A58" \
  "--update=$FILES/Title update/Outpost Kaloki X (World) (v2) (Title Update)/584107DB/000B0000/CADEA11928F31F3EA06BFFE8EC3E54B800275EDA58" \
  "--dlc1=$FILES/DLC/Outpost Kaloki X - The Swarm Scenario (World) (Addon)/584107DB/00000002/B577A6C058678EDE20486FF70639A50B3BB483A958"
echo "prepare exit $?"
echo "== prepare again"
"$I/AppRun" --prepare "--update=$FILES/Title update/Outpost Kaloki X (World) (v2) (Title Update)/584107DB/000B0000/CADEA11928F31F3EA06BFFE8EC3E54B800275EDA58" \
  "--dlc1=$FILES/DLC/Outpost Kaloki X - The Swarm Scenario (World) (Addon)/584107DB/00000002/B577A6C058678EDE20486FF70639A50B3BB483A958"
echo "prepare exit $?"
echo "== play (20 s, muted)"
timeout -s INT 20 "$I/AppRun" --play --apu.mute=true; echo "play exit $?"
L=$(ls -t "$RECOMPLAUNCHER_DATA/games/outpost_kaloki_x/logs/"*.log 2>/dev/null | head -1)
[ -n "$L" ] && grep -E "OKX:|vulkan|Vulkan|error|Created" "$L" | head -20
echo "== files written outside the folder?"
find "$T" -newer "$T/OutpostKalokiX/AppRun" -maxdepth 3 -type d | sed "s|$T||" | head -20
