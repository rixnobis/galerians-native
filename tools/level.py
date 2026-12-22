#!/usr/bin/env python3
"""Applies rules 5 to 15 of SELECTION.md: the functions that can be ported next.

usage: level.py <SLUS_009.86> <calls.txt> [<calls.txt> ...]

calls.txt is what lua/count.lua wrote, one per session, in order. Reads functions.tsv for what is ported. Prints session, entry, calls,
instructions, and the callees that aren't ported: those under 8 instructions, that come along, with a star those in the libraries, and with a dash those no session called; 00000000 is a call through a register. With --blocked, prints what is in the way of the others instead.
"""
import collections
import os
import sys

from selection import GAME, Executable, body

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')


def main():
    blocked = '--blocked' in sys.argv
    names = [a for a in sys.argv[1:] if a != '--blocked']
    exe = Executable(names[0])
    ported = {int(line.split()[0], 16) for line in open(f'{ROOT}/functions.tsv') if not line.startswith('#')}
    walked = {}
    sessions = [{int(a, 16): (int(calls), int(ran)) for a, calls, ran in map(str.split, open(name))} for name in names[1:]]
    called = {entry for session in sessions for entry, (calls, _) in session.items() if calls}

    def walk(entry):
        if entry not in walked:
            calls = set()
            try:
                seen, _ = body(exe, entry, calls)
                walked[entry] = seen, calls, None
            except ValueError as why:
                walked[entry] = set(), set(), str(why)
        return walked[entry]

    def short(entry, inside=()):
        """Too small for a row, and nothing under it is in the way."""
        if entry not in GAME or entry in inside:
            return False
        seen, calls, why = walk(entry)
        return not why and len(seen) < 8 and all(c in ported or short(c, (*inside, entry)) or not waits(c) for c in calls)

    def waits(callee):
        """What stays in the guest is no obstacle: library code, and what no session has called."""
        return callee in GAME and callee in called

    def tasks():
        """What ran without being called, by rule 15: the first instruction of what is in no function that was. The library jumps there."""
        covered = set()
        for entry in called | ported:
            covered |= walk(entry)[0] if entry in GAME else set()
        found = set()
        for address in sorted({a for session in sessions for a in session if a in GAME and a >= 0x80100000}):
            # What comes before it is the end of another function.
            if address not in covered and exe.word(address - 8) == 0x03e00008:
                found.add(address)
                covered |= walk(address)[0]
        return found

    found = tasks()
    called |= found
    done, ways = set(ported), collections.Counter()
    for session, counts in enumerate(sessions, 1):
        rows = []
        for entry, (count, ran) in counts.items():
            if entry in found:
                count = ran
            if count and entry in GAME and entry not in done:
                rows.append((-count, entry))
        for count, entry in sorted(rows):
            done.add(entry)
            seen, calls, why = walk(entry)
            if not why and len(seen) < 8:
                continue
            missing = [c for c in calls if c not in ported and not short(c) and waits(c)]
            if why or missing:
                if blocked:
                    print(f'{session}\t{entry:08x}\t{-count}\t{len(seen)}\t{why or " ".join(f"{c:08x}" for c in sorted(missing))}')
                    ways.update(missing if len(missing) == 1 else [])
                continue
            if not blocked:
                along = ' '.join(f'{c:08x}' + ('*' if c not in GAME else '' if c in called else '-') for c in sorted(calls - ported))
                gte = any(exe.word(a) >> 26 in (0x12, 0x32, 0x3a) for a in seen)
                print(f'{session}\t{entry:08x}\t{-count}\t{len(seen)}\t{along}{" GTE" if gte else ""}')
    for entry, times in ways.most_common():
        print(f'{entry:08x} alone in the way of {times}, {"game" if entry in GAME else "library"}, {len(walk(entry)[0])} instructions')


if __name__ == '__main__':
    main()
