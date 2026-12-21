#!/bin/sh
# Runs Redux headless on the disc with a Lua file from lua/. Needs, from the environment:
#   REDUX  the pcsx-redux binary       BIOS  a PlayStation BIOS image
#   DISC   the .cue of disc 1          GAL_OUT  a directory for everything the run writes
# usage: tools/redux.sh <lua file> [more redux options]
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
script=$1
shift
mkdir -p "$GAL_OUT"
# A pcsx.json in the current directory makes Redux portable: its settings and memory cards stay here.
cd "$GAL_OUT"
[ -e pcsx.json ] || echo '{}' > pcsx.json
export GAL_ROOT="$here"
exec "$REDUX" -no-ui -testmode -stdout -lua_stdout -safe -softgpu -bios "$BIOS" -iso "$DISC" -run \
    -dofile "$here/lua/$script" "$@"
