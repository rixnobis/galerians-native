#!/bin/sh
# usage: tools/gtetest.sh
# Compares src/gte.h with the GTE of the machine. Needs REDUX in the environment, a pcsx-redux binary with PCSX.callGuest. GAL_CASES is how many for each command.
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
make -s -C "$here"
export GAL_ROOT="$here"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
echo '{"SPU":{"Speed":0,"UseNullSync":true}}' > pcsx.json
"$REDUX" -no-ui -testmode -stdout -lua_stdout -safe -interpreter ${BIOS:+-bios "$BIOS"} -dofile "$here/lua/gtetest.lua" > log 2>&1 && status=0 || status=$?
grep -E '^GTE' log || tail -20 log
exit $status
