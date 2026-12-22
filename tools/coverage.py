#!/usr/bin/env python3
"""How many of a function's branch edges the captured session took. An edge is one way out of a conditional branch.

usage: coverage.py <SLUS_009.86> <entry hex> <edges files from lua/capture.lua>...
"""
import sys

from selection import Executable, always, body


def main():
    exe, entry = Executable(sys.argv[1]), int(sys.argv[2], 16)
    seen, _ = body(exe, entry, set())
    taken = {}
    for name in sys.argv[3:]:
        for line in open(name):
            a, b, times = map(int, line.split())
            taken[entry + a * 4, entry + b * 4] = times
    total, missing = 0, []
    for pc in sorted(seen):
        w = exe.word(pc)
        op = w >> 26
        if not (op == 1 or 4 <= op < 8) or always(w):
            continue
        target = pc + 4 + (((w & 0xffff) ^ 0x8000) - 0x8000) * 4
        for name, to in (('taken', target), ('not taken', pc + 8)):
            total += 1
            if (pc + 4, to) not in taken:
                missing.append(f'  {pc:08x} never {name}')
    ran = {a for edge in taken for a in edge}
    print(f'{entry:08x} edges {total - len(missing)}/{total}, instructions {len(ran & seen)}/{len(seen)}')
    print('\n'.join(missing))


if __name__ == '__main__':
    main()
