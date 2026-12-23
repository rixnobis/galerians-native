#!/usr/bin/env python3
"""Applies rule 16 of SELECTION.md: what is left of the game's own code that no session has called.

usage: rest.py <SLUS_009.86> [first address | layer]

With layer, by rule 18, the same for what is linked with the game besides the libraries.

Goes through the code from the first address of the game's own part on. Whatever is in no function that is ported begins one there. Prints entry, instructions and the
callees that aren't ported, those that can be ported next first: all their callees are ported, are library code or are under 8 instructions. Those under 8 instructions
themselves are left out, and come along with a caller, or not at all when they have none.
"""
import glob
import os
import re
import sys

from selection import GAME, LAYER, Executable, body

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
FIRST = 0x8011c1a4


def main():
    exe = Executable(sys.argv[1])
    ported = {int(a, 16) for path in glob.glob(f'{ROOT}/src/functions/*.cpp') for a in re.findall(r'PORT\(0x([0-9a-f]+)', open(path).read())}
    layer = sys.argv[2:] == ['layer']
    parts = LAYER if layer else (range(int(sys.argv[2], 16) if len(sys.argv) > 2 else FIRST, GAME.stop),)

    def inside(entry):
        return any(entry in part for part in LAYER) if layer else entry in GAME

    owned = set()
    for entry in ported:
        if inside(entry):
            owned |= body(exe, entry, set())[0]
    print(f'# {len(owned)} instructions are ported')
    left = {}
    for address in (address for part in parts for address in part[::4]):
        if address in owned or not exe.word(address):
            continue
        calls = set()
        try:
            seen, _ = body(exe, address, calls)
        except ValueError as why:
            print(f'# {address:08x} {why}')
            while exe.word(address) != 0x03e00008:
                owned.add(address)
                address += 4
            owned |= {address, address + 4}
            continue
        left[address] = len(seen), {c for c in calls if inside(c) and c not in ported}
        owned |= seen
    print(f'# {sum(n for n, _ in left.values())} are left, in {len(left)} functions')
    rows = []
    for entry, (count, calls) in left.items():
        missing = {c for c in calls if left.get(c, (8, ()))[0] >= 8 and c != entry}
        if count >= 8:
            rows.append((bool(missing), entry, count, ' '.join(f'{c:08x}' for c in sorted(calls))))
    for waits, entry, count, calls in sorted(rows):
        print(f'{"waits" if waits else "next"}\t{entry:08x}\t{count}\t{calls}')


if __name__ == '__main__':
    main()
