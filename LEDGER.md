# Ledger

One row per function, in the order `SELECTION.md` fixes. The claim and the port are written from the disassembly and
committed before the function is tested; the first-try column is whatever that first test said, kept whether it passed
or not. Model is the one that wrote the row, since that is what the first-try rate is measuring.

First try: 6 of 6 passed.

| # | address | name | instructions | first try | attempts | error class | branch edges of the original seen in play | captured states | broken port fails on | made-up inputs | broken port fails on | model |
|---|---------|------|--------------|-----------|----------|-------------|------------------------------------------|-----------------|----------------------|----------------|----------------------|-------|
| 1 | 801232b8 | pointInTriangle | 123 | pass | 1 | - | 15/20 | 44 | 8 | 3000 | 757 | claude-opus-5-6 |
| 2 | 8012cf68 | mapPartIndex | 15 | pass | 1 | - | 2/2 | 39 | 30 | 400 | 342 | claude-opus-5-6 |
| 3 | 8012decc | pickNearestRotation | 73 | pass | 1 | - | 9/10 | 33 | 0 | 2000 | 938 | claude-opus-5-6 |
| 4 | 80128600 | testBit | 74 | pass | 1 | - | 4/16 | 29 | 0 | 2000 | 779 | claude-opus-5-6 |
| 5 | 80123b48 | setMaskBit | 30 | pass | 1 | - | 2/2 | 30 | 29 | 1000 | 118 | claude-opus-5-6 |
| 6 | 801236a8 | decodeFrame | 113 | pass | 1 | - | 13/16 | 29 | 29 | 500 | 500 | claude-opus-5-6 |

Row 1's made-up inputs were written after its first test; from row 2 on they are committed with the port. The first test of rows 2 and 3
ran one captured state short, because the capture was still going; the counts are from the complete set.
In rows 3 and 4 the captured states alone would have let the broken port through: in this session no rotation was
flipped, and only the first copy of the bits was in use. What those two rows prove rests on the made-up inputs.

## Error classes

signedness, width, delay slot, aliasing, missed side effect, wrong struct, wrong meaning with the right behaviour.

## What a row's test covered

A pass covers the states the session ran and, where a `tests/<address>.lua` exists, inputs it never did. The
captured-edge column is how much of the function the session exercised; the made-up cases are noted where they add
to it. A function that needs state the tester cannot yet compare (the GTE, hardware registers) still gets its row,
marked, and comes back when it can.
