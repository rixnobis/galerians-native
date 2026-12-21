# Ledger

One row per function, in the order `SELECTION.md` fixes. The claim and the port are written from the disassembly and
committed before the function is tested; the first-try column is whatever that first test said, kept whether it passed
or not. Model is the one that wrote the row, since that is what the first-try rate is measuring.

First try: 32 of 33 passed.

| # | address | name | instructions | first try | attempts | error class | branch edges seen in play | captured states | broken port fails on | made-up inputs | broken port fails on | model |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 801232b8 | pointInTriangle | 123 | pass | 1 | - | 15/20 | 88 | 14 | 3000 | 757 | claude-opus-5-6 |
| 2 | 8012cf68 | mapPartIndex | 15 | pass | 1 | - | 2/2 | 78 | 60 | 400 | 342 | claude-opus-5-6 |
| 3 | 8012decc | pickNearestRotation | 73 | pass | 1 | - | 10/10 | 67 | 1 | 2000 | 938 | claude-opus-5-6 |
| 4 | 80128600 | testBit | 74 | pass | 1 | - | 4/16 | 59 | 0 | 2000 | 779 | claude-opus-5-6 |
| 5 | 80123b48 | setMaskBit | 30 | pass | 1 | - | 2/2 | 61 | 58 | 1000 | 118 | claude-opus-5-6 |
| 6 | 801236a8 | decodeFrame | 113 | pass | 1 | - | 13/16 | 57 | 57 | 500 | 500 | claude-opus-5-6 |
| 7 | 80124c18 | linkMaskedPrimitives | 90 | pass | 1 | - | 6/8 | 53 | 53 | 500 | 381 | claude-opus-5-6 |
| 8 | 80124d80 | leftoverCopy | 22 | pass | 1 | - | no branches | 54 | 54 | none |  | claude-opus-5-6 |
| 9 | 80127060 | tickPlayTime | 11 | pass | 1 | - | 1/2 | 54 | 0 | 9 | 1 | claude-opus-5-6 |
| 10 | 8012b740 | selectBuffer | 17 | pass | 1 | - | no branches | 54 | 54 | 6 | 6 | claude-opus-5-6 |
| 11 | 8012e584 | flushQueue | 84 | pass | 1 | - | 2/6 | 54 | 54 | 300 | 272 | claude-opus-5-6 |
| 12 | 8013d8dc | isInTrigger | 44 | pass | 1 | - | 1/14 | 53 | 0 | 3000 | 155 | claude-opus-5-6 |
| 13 | 80148b34 | updateFrameEvent | 32 | pass | 1 | - | 2/6 | 53 | 0 | 400 | 78 | claude-opus-5-6 |
| 14 | 801496f0 | quarterAtLeast12 | 11 | fail | 2 | branch sense | 2/4 | 53 | 0 | 400 | 298 | claude-opus-5-6 |
| 15 | 80149330 | progressStage | 12 | pass | 1 | - | 2/4 | 49 | 49 | 11 | 10 | claude-opus-5-6 |
| 16 | 8012b784 | allocateFromEnd | 9 | pass | 1 | - | no branches | 57 | 57 | 6 | 5 | claude-opus-5-6 |
| 17 | 801218b0 | slideAlongEdge | 118 | pass | 1 | - | 33/48 | 54 | 7 | 5000 | 398 | claude-opus-5-6 |
| 18 | 80126200 | isAllowed | 20 | pass | 1 | - | 5/6 | 42 | 38 | 1000 | 499 | claude-opus-5-6 |
| 19 | 8012fff0 | scale127 | 19 | pass | 1 | - | 1/2 | 23 | 23 | 3000 | 1910 | claude-opus-5-6 |
| 20 | 8012a18c | wrapLine | 66 | pass | 1 | - | 1/6 | 13 | 0 | 1000 | 474 | claude-opus-5-6 |
| 21 | 801461c4 | spend | 15 | pass | 1 | - | 3/4 | 15 | 0 | 1000 | 107 | claude-opus-5-6 |
| 22 | 80146200 | timesTwoHundred | 10 | pass | 1 | - | no branches | 23 | 23 | 11 | 9 | claude-opus-5-6 |
| 23 | 801657b8 | raiseLevel | 42 | pass | 1 | - | 6/16 | 21 | 20 | 1000 | 314 | claude-opus-5-6 |
| 24 | 8012386c | setShade | 18 | pass | 1 | - | 4/4 | 6 | 0 | 20 | 19 | claude-opus-5-6 |
| 25 | 801238fc | exchangeSetting | 8 | pass | 1 | - | 1/2 | 6 | 0 | 7 | 5 | claude-opus-5-6 |
| 26 | 801451a8 | copyLights | 38 | pass | 1 | - | 2/2 | 6 | 0 | 50 | 50 | claude-opus-5-6 |
| 27 | 8012ca08 | claimEntry | 70 | pass | 1 | - | 4/8 | 2 | 0 | 1000 | 510 | claude-opus-5-6 |
| 28 | 8013b7b4 | setHandler | 13 | pass | 1 | - | 2/4 | 2 | 0 | 5 | 2 | claude-opus-5-6 |
| 29 | 801458d4 | placeAt | 18 | pass | 1 | - | no branches | 2 | 0 | 100 | 75 | claude-opus-5-6 |
| 30 | 80147640 | skipToChange | 45 | pass | 1 | - | 7/14 | 3 | 0 | 2000 | 240 | claude-opus-5-6 |
| 31 | 8015ddb4 | fadeQuad | 55 | pass | 1 | - | 6/6 | 21 | 0 | 1000 | 118 | claude-opus-5-6 |
| 32 | 80136148 | drawIconStrip | 120 | pass | 1 | - | 11/16 | 13 | 0 | 500 | 349 | claude-opus-5-6 |
| 33 | 80136c1c | drawPicture | 135 | pass | 1 | - | 4/8 | 12 | 11 | 500 | 500 | claude-opus-5-6 |

Row 14 failed on every captured state. The function is `max((value + 48) / 4, 12)` and the claim said `min`: the
branch that skips the constant is taken when the quarter is not under 12, and it was read the other way.

Row 1's made-up inputs were written after its first test; from row 2 on they are committed with the port. The first tests of rows 2 and 3
ran one captured state short, because the capture was still going. Rows 1 to 11 were first tested on the states of the first play session
and later on both; the counts are for both.

Where the broken port fails on none of the captured states, play never reached what it gets wrong, and what the row proves rests on
the made-up inputs. Where the edges are few it is much the same: in row 12 there was never a trigger in the room, in row 11 the
queue was empty every time.

Rows 1 to 30 are every candidate the first play session called. From row 31 on they are the ones only the second session did.

With all 33 in place, both sessions were played on the interpreter and compared with the unmodified game: 7 screenshots of the first and 26 of the second,
all identical.

## Error classes

signedness, width, delay slot, aliasing, missed side effect, wrong struct, wrong meaning with the right behaviour. Added with row 14:
branch sense, a condition read as its opposite.

## What a row's test covered

A pass covers the states the session ran and, where a `tests/<address>.lua` exists, inputs it never did. The
captured-edge column is how much of the function the session exercised; the made-up cases are noted where they add
to it. A function that needs state the tester cannot yet compare (the GTE, hardware registers) still gets its row,
marked, and comes back when it can.
