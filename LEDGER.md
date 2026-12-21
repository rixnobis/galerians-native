# Ledger

One row per function, in the order `SELECTION.md` fixes. The claim and the port are written from the disassembly and
committed before the function is tested; the first-try column is whatever that first test said, kept whether it passed
or not. Model is the one that wrote the row, since that is what the first-try rate is measuring.

First-try outcomes so far: 1 of 1 passed.

| # | address | name | first try | attempts | error class | model | captured edges | notes |
|---|---------|------|-----------|----------|-------------|-------|----------------|-------|
| 1 | 801232b8 | pointInTriangle | pass | 1 | - | claude-opus-5-6 | 15/20 | 44 captured states + 3000 made-up; broken arm caught 8/44 and 757/3000 |

## Error classes

signedness, width, delay slot, aliasing, missed side effect, wrong struct, wrong meaning with the right behaviour.

## What a row's test covered

A pass covers the states the session ran and, where a `tests/<address>.lua` exists, inputs it never did. The
captured-edge column is how much of the function the session exercised; the made-up cases are noted where they add
to it. A function that needs state the tester cannot yet compare (the GTE, hardware registers) still gets its row,
marked, and comes back when it can.
