#!/usr/bin/env python3
"""Prints the disassembly of one function out of your own copy of the executable, and its call sites, with
what each does to $v0 afterwards: that is what says whether the function returns something.

usage: show.py <SLUS_009.86> <entry hex> <instruction count>        needs mipsel-none-elf-objdump
"""
import re
import struct
import subprocess
import sys
import tempfile


def disassemble(exe, base, address, count):
    data = exe[address - base + 0x800:address - base + 0x800 + count * 4]
    with tempfile.NamedTemporaryFile() as f:
        f.write(data)
        f.flush()
        text = subprocess.run(['mipsel-none-elf-objdump', '-D', '-b', 'binary', '-m', 'mips:3000', '-M', 'reg-names=32',
                               '-z', f'--adjust-vma={address:#x}', f.name], capture_output=True, text=True, check=True).stdout
    return [m.groups() for m in re.finditer(r'^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(.*)$', text, re.M)]


def after(exe, base, site):
    """First thing done with $v0 after the call returns, following straight-line code only."""
    for address, _, text in disassemble(exe, base, site + 8, 24):
        mnemonic, _, operands = text.partition('\t')
        parts = operands.replace('(', ',').replace(')', '').split(',')
        stores = mnemonic in ('sw', 'sh', 'sb', 'swl', 'swr', 'mtc0', 'mult', 'multu', 'div', 'divu', 'mtlo', 'mthi', 'jr',
                              'jalr', 'mtc2', 'ctc2') or mnemonic.startswith('b')
        sources = parts if stores else parts[1:]
        if len(parts) == 2 and mnemonic in ('addu', 'subu', 'and', 'or', 'addiu', 'andi', 'ori'):
            sources = parts
        if 'v0' in sources:
            return f'reads it at {address}'
        if mnemonic in ('jal', 'jalr'):
            return 'another call first'
        if not stores and parts[0] == 'v0':
            return 'overwrites it'
        if mnemonic in ('j', 'jr'):
            return 'leaves with it' if mnemonic == 'jr' else 'jumps away'
        if mnemonic.startswith('b'):
            return f'branches at {address}'
    return 'undecided'


def main():
    exe = open(sys.argv[1], 'rb').read()
    base, = struct.unpack_from('<I', exe, 0x18)
    entry, count = int(sys.argv[2], 16), int(sys.argv[3])
    for line in disassemble(exe, base, entry, count):
        print('%s:  %s' % (line[0], line[2]))
    want = 0x0c000000 | (entry & 0x0fffffff) >> 2
    sites = [base + i for i in range(0, len(exe) - 0x800, 4) if struct.unpack_from('<I', exe, i + 0x800)[0] == want]
    print(f'\n{len(sites)} call sites')
    for site in sites:
        print(f'  {site:08x}  $v0: {after(exe, base, site)}')
    pointers = [base + i for i in range(0, len(exe) - 0x800, 4) if struct.unpack_from('<I', exe, i + 0x800)[0] == entry]
    print(f'{len(pointers)} words holding its address:', ' '.join(f'{p:08x}' for p in pointers[:8]))


if __name__ == '__main__':
    main()
