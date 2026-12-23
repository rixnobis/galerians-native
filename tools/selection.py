#!/usr/bin/env python3
"""Applies SELECTION.md.

usage: selection.py <SLUS_009.86> <calls.txt>

calls.txt is what lua/count.lua wrote. A function starts wherever the session saw a call land, and its body
is whatever the code can reach from there without calling or returning: a disassembler's list of functions misses
the ones nothing calls by name. Prints order, entry, calls, instructions, and what needs more than RAM.
"""
import struct
import sys

GAME = range(0x80023000, 0x80165f7c)  # from __main up it is the Sony libraries, in one block
# What is linked with the game besides those, by rule 17: memory, pads, and then matrices, light, shapes, files and streams. What drives the pads is between the two, and I take that for Sony's. So is bcopy at 8018ea20, a call into the BIOS.
LAYER = (range(0x8018554c, 0x8018652c), range(0x801871e4, 0x8018ea20), range(0x8018ea30, 0x80190de4))


def in_layer(address):
    return any(address in part for part in LAYER)


class Executable:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        self.base, = struct.unpack_from('<I', self.data, 0x18)

    def has(self, address):
        return 0 <= address - self.base < len(self.data) - 0x800

    def word(self, address):
        if not self.has(address):
            raise ValueError(f'runs into {address:08x}, outside of the executable')
        return struct.unpack_from('<I', self.data, address - self.base + 0x800)[0]


def kept_base(exe, at):
    """The address of a jump table that is in a register of its own, which can be set far from the jump, before a loop: addu x, x, register; lw x, 0(x); nop; jr x."""
    add, load = exe.word(at - 12), exe.word(at - 8)
    if load >> 26 != 0x23 or load & 0xffff:
        return None
    adds = not add >> 26 and add & 63 == 0x21 and add >> 11 & 31 == load >> 21 & 31
    # Without the addu the loop goes through the table with the register itself.
    register, low = (add >> 16 if adds else load >> 21) & 31, None
    for address in range(at - 16, at - 256, -4):
        w = exe.word(address)
        if low is None and w >> 26 == 9 and w >> 16 & 31 == register != w >> 21 & 31:
            register, low = w >> 21 & 31, (w & 0xffff ^ 0x8000) - 0x8000
        elif low is not None and w >> 26 == 15 and w >> 16 & 31 == register:
            return ((w & 0xffff) << 16) + low
    return None


def table(exe, body, at):
    """Targets of a jump table: the bound is the immediate of the sltiu before it, the base a lui/addiu or lui/lw pair."""
    bound = high = low = None
    added = False
    for address in range(at - 4, at - 64, -4):
        w = exe.word(address)
        op = w >> 26
        if op == 0x23 and low is None:
            low = (w & 0xffff ^ 0x8000) - 0x8000
        if op == 9 and not added and w >> 21 & 31 == w >> 16 & 31 and (w >> 16 & 31) != 29:
            added = True
            low = (low or 0) + (w & 0xffff ^ 0x8000) - 0x8000
        if op == 15 and high is None:
            high = (w & 0xffff) << 16
        if op == 11 and bound is None:
            bound = w & 0xffff
    kept = kept_base(exe, at)
    if kept is not None:
        high, low = 0, kept
    if None in (bound, high, low):
        raise ValueError(f'jump at {at:08x} not understood')
    targets = [exe.word(high + low + i * 4) for i in range(bound)]
    if any(t not in GAME and not in_layer(t) for t in targets):
        raise ValueError(f'jump table at {high + low:08x} not understood')
    return targets


def always(w):
    """b, in either of its encodings: beq $zero, $zero or bgez $zero."""
    return w >> 16 in (0x1000, 0x0401)


def body(exe, entry, calls=None):
    """All instruction addresses reachable from entry, and whether it is a leaf. Gives up at the first call, unless it is given a set to
    put the callees in: then it goes on after them, and after a break, which is how a division by zero ends."""
    seen, work = set(), [entry]
    while work:
        pc = work.pop()
        while pc not in seen:
            seen.add(pc)
            w = exe.word(pc)
            op, function = w >> 26, w & 63
            branch = pc + 4 + (((w & 0xffff) ^ 0x8000) - 0x8000) * 4
            if op == 0 and function == 8:  # jr
                seen.add(pc + 4)
                if w >> 21 & 31 != 31:
                    work += table(exe, seen, pc)
                break
            if op == 2:  # j
                seen.add(pc + 4)
                work.append(pc & 0xf0000000 | (w & 0x3ffffff) << 2)
                break
            if op == 3 or (op == 0 and function in (9, 12, 13)) or (op == 1 and w >> 16 & 0x10):
                if calls is None:
                    return seen, False
                if op == 3:
                    calls.add(pc & 0xf0000000 | (w & 0x3ffffff) << 2)
                elif function == 9:
                    calls.add(BY_ADDRESS)
                elif function != 13:
                    raise ValueError(f'{pc:08x} calls something not known here')
            elif op == 1 or 4 <= op < 8:
                work.append(branch)
                if always(w):
                    seen.add(pc + 4)
                    break
            pc += 4
    return seen, True


NEXT_TASK = 0x8018539c  # goes on with another task, and comes back in the next frame
NEXT_TASK_STACK = 52

BY_ADDRESS = 0  # stands for whatever a call through a register goes to

# What calls that can't be followed are given to use of the stack: into the BIOS, whose printf was seen to use 584 bytes, and through a register.
BIOS_STACK = 1024
UNKNOWN_STACK = 1024


def library(exe, entry, seen=None):
    """The most stack a library function can use, with what is under it. A jump through a register is a call into the BIOS and ends the walk."""
    seen = set() if seen is None else seen
    if entry in seen:
        return 0
    seen.add(entry)
    if entry == BY_ADDRESS:
        return UNKNOWN_STACK
    if entry == NEXT_TASK:
        return NEXT_TASK_STACK
    if not exe.has(entry):  # code that is loaded over something later on
        return UNKNOWN_STACK
    frame, deepest, done, work = 0, 0, set(), [entry]
    while work:
        pc = work.pop()
        while pc not in done:
            done.add(pc)
            w = exe.word(pc)
            op, function = w >> 26, w & 63
            if w >> 16 == 0x27bd and w & 0x8000:
                frame = max(frame, 0x10000 - (w & 0xffff))
            if op == 0 and function == 9:
                deepest = max(deepest, UNKNOWN_STACK)
            if op == 0 and function == 8:
                if w >> 21 & 31 != 31:
                    deepest = max(deepest, BIOS_STACK)
                break
            if op == 2:
                work.append(pc & 0xf0000000 | (w & 0x3ffffff) << 2)
                break
            if op == 3:
                deepest = max(deepest, library(exe, pc & 0xf0000000 | (w & 0x3ffffff) << 2, seen))
            elif op == 1 or 4 <= op < 8:
                work.append(pc + 4 + (((w & 0xffff) ^ 0x8000) - 0x8000) * 4)
                if always(w):
                    break
            pc += 4
    return frame + deepest


def main():
    exe = Executable(sys.argv[1])
    rows, entries = [], set()
    for line in open(sys.argv[2]):
        address, count, _ = line.split()
        if int(count) and int(address, 16) in GAME:
            entries.add(int(address, 16))
            rows.append((-int(count), int(address, 16)))
    order = 0
    for count, entry in sorted(rows):
        try:
            seen, leaf = body(exe, entry)
        except ValueError as why:
            print(f'?\t{entry:08x}\t{-count}\t\t{why}')
            continue
        # Reaching another function's entry by jump is a tail call.
        if not leaf or (seen - {entry}) & entries or len(seen) < 8:
            continue
        order += 1
        words = [exe.word(a) for a in seen]
        notes = []
        if any(w >> 26 in (0x12, 0x32, 0x3a) for w in words):
            notes.append('GTE')
        if any(w >> 26 == 15 and w & 0xffff == 0x1f80 for w in words):
            notes.append('scratchpad or hardware')
        if min(seen) != entry or max(seen) - entry != (len(seen) - 1) * 4:
            notes.append(f'spans {min(seen):08x}-{max(seen):08x}')
        print(f'{order}\t{entry:08x}\t{-count}\t{len(seen)}\t{", ".join(notes)}')


if __name__ == '__main__':
    main()
