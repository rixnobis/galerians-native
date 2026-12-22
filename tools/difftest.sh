#!/bin/sh
# usage: tools/difftest.sh <captures dir> "<entry hex> <instruction count> <stack used>"
# Needs REDUX in the environment, a pcsx-redux binary with PCSX.callGuest.
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
make -s -C "$here"
GAL_CAPTURES=$(cd "$1" && pwd)
export GAL_CAPTURES GAL_FUNCTION="$2" GAL_ROOT="$here"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
# No sound device, and a clock as fast as it goes.
echo '{"SPU":{"Speed":0,"UseNullSync":true}}' > pcsx.json
"$REDUX" -no-ui -testmode -stdout -lua_stdout -safe -interpreter ${BIOS:+-bios "$BIOS"} -dofile "$here/lua/difftest.lua" > log 2>&1 && status=0 || status=$?
grep -E '^(DIFF|RESULT|DIFFTEST)' log || tail -20 log
exit $status
