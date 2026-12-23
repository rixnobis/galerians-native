#!/usr/bin/env python3
"""Rebuilds the tables in LEDGER.md and LAYER.md.

usage: ledger.py <SLUS_009.86> <captures dir> [game|layer]
Some tests read files off the first disc: GAL_DISC is its image, the .bin.

ledger/rows.tsv for the first and ledger/layer.tsv for the second, written by hand, have what the first test said, the number of attempts, the class of the error and the model. Everything else
is measured again: this runs every test. captures has a directory per entry, with the states and the edges files of lua/capture.lua.
Fails if a port fails, or if a broken port gets through both kinds of input. A row with a dash for the first test is a function no test can run yet, with the reason
for its error class: it isn't tested here either, and doesn't count.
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
    which = sys.argv[3] if len(sys.argv) > 3 else None
    tables = [t for name, t in (('game', ('rows.tsv', 'LEDGER.md')), ('layer', ('layer.tsv', 'LAYER.md'))) if which in (None, name)]
    known = {}
    for line in open(f'{ROOT}/functions.tsv'):
        if not line.startswith('#'):
            entry, count, frame, _ = line.split()
            known[entry] = count, frame
    subprocess.run(['make', '-s', '-C', ROOT], check=True)
    listed = {line.split('\t')[0] for source, _ in tables for line in open(f'{ROOT}/ledger/{source}') if '\t-\t' not in line[:12]}
    pool = concurrent.futures.ThreadPoolExecutor(6)
    tests = {entry: pool.submit(subprocess.run, [f'{ROOT}/tools/difftest.sh', f'{captures}/{entry}', f'{entry} {count} {frame}'], capture_output=True, text=True)
             for entry, (count, frame) in known.items() if entry in listed}
    for source, page in tables:
        rebuild(source, page, exe, captures, known, tests)


def rebuild(source, page, exe, captures, known, tests):
    rows, passed, failed, counted = [], 0, [], 0
    for line in open(f'{ROOT}/ledger/{source}'):
        if line.startswith('#'):
            continue
        entry, first, attempts, error, model = line.rstrip('\n').split('\t')
        count, frame = known[entry]
        if first == '-':
            name, = [os.path.basename(p)[9:-4] for p in glob.glob(f'{ROOT}/src/functions/{entry}_*.cpp')]
            rows.append([len(rows) + 1, entry, name, count, first, attempts, error, '', '', '', '', '', model])
            continue
        test = tests[entry].result()
        if test.returncode:
            failed.append(test.stdout + test.stderr)
            continue
        found = {(arm, kind): (int(ok) + int(bad), int(bad)) for arm, kind, ok, bad in
                 re.findall(r'(port|broken), (captured|made up): (\d+) pass, (\d+) fail', test.stdout)}
        name, = re.findall(rf'^DIFF {entry} (\w+) port, captured', test.stdout, re.M)
        cover = subprocess.run([sys.executable, f'{ROOT}/tools/coverage.py', exe, entry] + glob.glob(f'{captures}/{entry}/*.edges'),
                               capture_output=True, text=True, check=True).stdout
        edges, = re.findall(r'edges (\S+),', cover)
        rows.append([len(rows) + 1, entry, name, count, first, attempts, error, 'no branches' if edges == '0/0' else edges,
                     *found['broken', 'captured'], *found.get(('broken', 'made up'), ('none', '')), model])
        passed += first == 'pass'
        counted += 1
    if failed:
        sys.exit('\n'.join(failed))
    waiting = f' {len(rows) - counted} more are written and can\'t be tested yet.' if counted < len(rows) else ''
    text = f'First try: {passed} of {counted} passed.{waiting}\n\n'
    text += '| ' + ' | '.join(HEAD) + ' |\n|' + '---|' * len(HEAD) + '\n'
    text += ''.join('| ' + ' | '.join(map(str, row)) + ' |\n' for row in rows)
    path = f'{ROOT}/{page}'
    ledger = open(path).read()
    new, times = re.subn(r'First try: .*?\n(?=\n[^|\n])', lambda _: text, ledger, count=1, flags=re.S)
    assert times == 1, 'no table to replace'
    open(path, 'w').write(new)
    print(text)


if __name__ == '__main__':
    main()
