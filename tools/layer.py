#!/usr/bin/env python3
"""Applies rule 17 of SELECTION.md: which functions of the layer between the game and Sony's libraries can be ported next.

usage: layer.py <SLUS_009.86> <calls.txt> [<calls.txt> ...] [--blocked]

Prints, in the order of addresses, the entry, the instructions, how often all sessions together called it, and the callees that aren't ported: those under 8 instructions, that come
along, with a star Sony's, with a dash those no session called; 00000000 is a call through a register. With --blocked, prints the others, and what is in their way.
"""
import collections
import glob
import os
import re
import sys

from selection import BY_ADDRESS, Executable, body, in_layer

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
# They exchange the registers of one task for those of another, and that can only happen in the guest.
SWITCHES = {0x80184f0c, 0x80184f24, 0x8018536c, 0x8018539c}


def main():
    blocked = '--blocked' in sys.argv
    names = [a for a in sys.argv[1:] if a != '--blocked']
    exe = Executable(names[0])
    ported = {int(a, 16) for path in glob.glob(f'{ROOT}/src/functions/*.cpp') for a in re.findall(r'PORT\(0x([0-9a-f]+)', open(path).read())}
    counts = collections.Counter()
    for name in names[1:]:
        for line in open(name):
            address, calls, _ = line.split()
            counts[int(address, 16)] += int(calls)
    walked = {}

    def walk(entry):
        if entry not in walked:
            calls = set()
            try:
                walked[entry] = len(body(exe, entry, calls)[0]), calls, None
            except ValueError as why:
                walked[entry] = 0, set(), str(why)
        return walked[entry]

    def waits(callee):
        return in_layer(callee) and callee not in SWITCHES and callee not in ported and counts[callee] > 0

    def short(entry, inside=()):
        if entry in inside:
            return False
        count, calls, why = walk(entry)
        return not why and count < 8 and all(not waits(c) or short(c, (*inside, entry)) for c in calls)

    left = 0
    for entry in sorted(a for a in counts if counts[a] and in_layer(a) and a not in ported and a not in SWITCHES):
        count, calls, why = walk(entry)
        left += count
        missing = [c for c in calls if waits(c) and not short(c)]
        if count < 8 and not why:
            continue
        if blocked and (why or missing):
            print(f'{entry:08x}\t{count}\t{counts[entry]}\t{why or " ".join(f"{c:08x}" for c in sorted(missing))}')
        if not blocked and not why and not missing:
            along = ' '.join(f'{c:08x}' + ('' if waits(c) else '*' if c != BY_ADDRESS and not in_layer(c) else '-' if c != BY_ADDRESS and c not in SWITCHES else '') for c in sorted(calls - ported))
            print(f'{entry:08x}\t{count}\t{counts[entry]}\t{along}')
    print(f'# {left} instructions of what sessions called are left')


if __name__ == '__main__':
    main()
