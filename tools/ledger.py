#!/usr/bin/env python3
"""Rebuilds the table in LEDGER.md.

usage: ledger.py <SLUS_009.86> <captures dir>

ledger/rows.tsv, written by hand, has what the first test said, the number of attempts, the class of the error and the model. Everything else
is measured again: this runs every test. captures has a directory per entry, with the states and the edges files of lua/capture.lua.
Fails if a port fails, or if a broken port gets through both kinds of input.
"""
import concurrent.futures
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
HEAD = ['#', 'address', 'name', 'instructions', 'first try', 'attempts', 'error class', 'branch edges seen in play',
        'captured states', 'broken port fails on', 'made-up inputs', 'broken port fails on', 'model']


def main():
    exe, captures = sys.argv[1:3]
    known = {}
    for line in open(f'{ROOT}/functions.tsv'):
        if not line.startswith('#'):
            entry, count, frame, _ = line.split()
            known[entry] = count, frame
    subprocess.run(['make', '-s', '-C', ROOT], check=True)
    pool = concurrent.futures.ThreadPoolExecutor(6)
    tests = {entry: pool.submit(subprocess.run, [f'{ROOT}/tools/difftest.sh', f'{captures}/{entry}', f'{entry} {count} {frame}'], capture_output=True, text=True)
             for entry, (count, frame) in known.items() if os.path.isdir(f'{captures}/{entry}')}
    rows, passed = [], 0
    for line in open(f'{ROOT}/ledger/rows.tsv'):
        if line.startswith('#'):
            continue
        entry, first, attempts, error, model = line.rstrip('\n').split('\t')
        count, frame = known[entry]
        test = tests[entry].result()
        if test.returncode:
            sys.exit(test.stdout + test.stderr)
        found = {(arm, kind): (int(ok) + int(bad), int(bad)) for arm, kind, ok, bad in
                 re.findall(r'(port|broken), (captured|made up): (\d+) pass, (\d+) fail', test.stdout)}
        name, = re.findall(rf'^DIFF {entry} (\w+) port, captured', test.stdout, re.M)
        cover = subprocess.run([sys.executable, f'{ROOT}/tools/coverage.py', exe, entry] + glob.glob(f'{captures}/{entry}/*.edges'),
                               capture_output=True, text=True, check=True).stdout
        edges, = re.findall(r'edges (\S+),', cover)
        rows.append([len(rows) + 1, entry, name, count, first, attempts, error, 'no branches' if edges == '0/0' else edges,
                     *found['broken', 'captured'], *found.get(('broken', 'made up'), ('none', '')), model])
        passed += first == 'pass'
    text = f'First try: {passed} of {len(rows)} passed.\n\n'
    text += '| ' + ' | '.join(HEAD) + ' |\n|' + '---|' * len(HEAD) + '\n'
    text += ''.join('| ' + ' | '.join(map(str, row)) + ' |\n' for row in rows)
    path = f'{ROOT}/LEDGER.md'
    ledger = open(path).read()
    new, times = re.subn(r'First try: .*?\n(?=\n[^|\n])', lambda _: text, ledger, count=1, flags=re.S)
    assert times == 1, 'no table to replace'
    open(path, 'w').write(new)
    print(text)


if __name__ == '__main__':
    main()
