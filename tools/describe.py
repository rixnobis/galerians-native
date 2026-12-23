#!/usr/bin/env python3
"""Prints the functions.tsv line of a function: entry, instructions, stack used by it and what it calls, hash of its code.

usage: describe.py <SLUS_009.86> <entry hex>
"""
import sys

from selection import GAME, NEXT_TASK, UNKNOWN_STACK, Executable, body, in_layer, library

ROOM_CODE = 0x801ec000  # from here on it is loaded with a room
OWN_CODE = 0x8011c1a4   # and below this it is loaded into a slot


def walk(exe, entry, inside=()):
    if entry in inside:  # it calls itself, and nothing here says how often
        return None, UNKNOWN_STACK
    if entry >= ROOM_CODE or entry < OWN_CODE:
        return None, UNKNOWN_STACK
    if entry not in GAME and (entry == NEXT_TASK or not in_layer(entry)):
        return None, library(exe, entry)
    calls = set()
    seen, _ = body(exe, entry, calls)
    frame = 0
    for address in seen:
        w = exe.word(address)
        if w >> 16 == 0x27bd and w & 0x8000:  # addiu $sp, $sp, -n
            frame = max(frame, 0x10000 - (w & 0xffff))
    return seen, frame + max((walk(exe, callee, (*inside, entry))[1] for callee in calls), default=0)


def main():
    exe, entry = Executable(sys.argv[1]), int(sys.argv[2], 16)
    seen, frame = walk(exe, entry)
    count = (max(seen) - entry) // 4 + 1
    digest = 0x811c9dc5
    for i in range(count):
        for byte in exe.word(entry + i * 4).to_bytes(4, 'little'):
            digest = (digest ^ byte) * 0x01000193 & 0xffffffff
    print(f'{entry:08x}\t{count}\t{frame}\t{digest:08x}')


if __name__ == '__main__':
    main()
