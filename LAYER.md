# Ledger of the layer

The same as [`LEDGER.md`](LEDGER.md), for the code between the game and Sony's libraries, by rule 17 of [`SELECTION.md`](SELECTION.md): the claim and the port are committed before the first test, and what that test said stays.

First try: 41 of 42 passed.

| # | address | name | instructions | first try | attempts | error class | branch edges seen in play | captured states | broken port fails on | made-up inputs | broken port fails on | model |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 801855b4 | allocate | 74 | pass | 1 | - | 5/12 | 36 | 0 | 400 | 43 | claude-opus-5-6 |
| 2 | 801856dc | release | 95 | pass | 1 | - | 8/10 | 38 | 6 | 400 | 67 | claude-opus-5-6 |
| 3 | 80185b0c | noteLines | 11 | pass | 1 | - | no branches | 103 | 103 | none |  | claude-opus-5-6 |
| 4 | 80185bc8 | nextNumber | 17 | pass | 1 | - | 1/2 | 108 | 108 | 300 | 300 | claude-opus-5-6 |
| 5 | 80185e14 | takeButtons | 85 | pass | 1 | - | 10/10 | 93 | 20 | 2000 | 136 | claude-opus-5-6 |
| 6 | 8018635c | settlePad | 51 | pass | 1 | - | 4/14 | 81 | 0 | 100 | 18 | claude-opus-5-6 |
| 7 | 80186428 | setSmallMotor | 8 | pass | 1 | - | no branches | 81 | 0 | 20 | 20 | claude-opus-5-6 |
| 8 | 80186448 | setBigMotor | 8 | pass | 1 | - | no branches | 81 | 16 | 20 | 20 | claude-opus-5-6 |
| 9 | 801872f0 | copyPlainMatrix | 12 | pass | 1 | - | 2/2 | 120 | 82 | 30 | 30 | claude-opus-5-6 |
| 10 | 80187320 | copyMatrix | 12 | pass | 1 | - | 2/2 | 150 | 77 | 30 | 30 | claude-opus-5-6 |
| 11 | 80187350 | pushMatrix | 26 | pass | 1 | - | 2/2 | 139 | 37 | 60 | 60 | claude-opus-5-6 |
| 12 | 801873b8 | popMatrix | 26 | pass | 1 | - | 2/2 | 139 | 117 | 60 | 60 | claude-opus-5-6 |
| 13 | 80187420 | resetMatrix | 12 | pass | 1 | - | 2/2 | 75 | 75 | 20 | 20 | claude-opus-5-6 |
| 14 | 80188754 | setColour | 10 | pass | 1 | - | no branches | 99 | 99 | 30 | 30 | claude-opus-5-6 |
| 15 | 8018a8d0 | setTexture | 62 | pass | 1 | - | 10/16 | 59 | 14 | 60 | 60 | claude-opus-5-6 |
| 16 | 8018a9c8 | setBlending | 150 | pass | 1 | - | 17/32 | 62 | 0 | 80 | 47 | claude-opus-5-6 |
| 17 | 8018b320 | sortShapes | 131 | fail | 2 | missed indirection | 5/8 | 53 | 53 | 60 | 60 | claude-opus-5-6 |
| 18 | 8018be78 | scaleColumns | 78 | pass | 1 | - | no branches | 103 | 0 | 200 | 200 | claude-opus-5-6 |
| 19 | 8018df38 | arcSine | 52 | pass | 1 | - | 7/8 | 25 | 25 | 400 | 400 | claude-opus-5-6 |
| 20 | 8018e12c | findArchive | 18 | pass | 1 | - | 1/2 | 20 | 20 | 4 | 4 | claude-opus-5-6 |
| 21 | 8018e174 | readSectors | 32 | pass | 1 | - | 1/2 | 22 | 22 | 10 | 10 | claude-opus-5-6 |
| 22 | 8018ea74 | freeReader | 8 | pass | 1 | - | no branches | 2 | 2 | 10 | 10 | claude-opus-5-6 |
| 23 | 8018eb98 | readHalf | 15 | pass | 1 | - | no branches | 4 | 4 | 60 | 60 | claude-opus-5-6 |
| 24 | 8018ec44 | readWord | 28 | pass | 1 | - | no branches | 42 | 42 | 60 | 60 | claude-opus-5-6 |
| 25 | 8018ece0 | findReader | 22 | pass | 1 | - | 1/4 | 2 | 0 | 60 | 6 | claude-opus-5-6 |
| 26 | 8018f2f0 | stopRequest | 26 | pass | 1 | - | 1/8 | 13 | 0 | 20 | 4 | claude-opus-5-6 |
| 27 | 8018f358 | playRequest | 28 | pass | 1 | - | no branches | 12 | 12 | 30 | 30 | claude-opus-5-6 |
| 28 | 8018f434 | whereItPlays | 8 | pass | 1 | - | no branches | 83 | 83 | 10 | 10 | claude-opus-5-6 |
| 29 | 8018f454 | setOwnVolume | 25 | pass | 1 | - | 2/2 | 12 | 0 | 60 | 39 | claude-opus-5-6 |
| 30 | 8018f4cc | isAtWork | 18 | pass | 1 | - | 3/4 | 80 | 55 | 40 | 13 | claude-opus-5-6 |
| 31 | 8018f534 | sendVolume | 23 | pass | 1 | - | 1/2 | 48 | 0 | 60 | 40 | claude-opus-5-6 |
| 32 | 8018f780 | endedPlaying | 18 | pass | 1 | - | 3/8 | 13 | 0 | 20 | 8 | claude-opus-5-6 |
| 33 | 8018fb14 | addCommand | 25 | pass | 1 | - | 2/2 | 44 | 44 | 60 | 60 | claude-opus-5-6 |
| 34 | 8018fda8 | clearCommands | 15 | pass | 1 | - | no branches | 30 | 30 | 10 | 10 | claude-opus-5-6 |
| 35 | 8018fe08 | askPlace | 28 | pass | 1 | - | 1/8 | 81 | 0 | 80 | 31 | claude-opus-5-6 |
| 36 | 8018ffe0 | modeWasSet | 28 | pass | 1 | - | 1/4 | 3 | 3 | 12 | 3 | claude-opus-5-6 |
| 37 | 80190050 | modeWasRead | 40 | pass | 1 | - | 3/8 | 3 | 3 | 30 | 8 | claude-opus-5-6 |
| 38 | 801900f0 | askStatus | 15 | pass | 1 | - | no branches | 3 | 3 | 4 | 4 | claude-opus-5-6 |
| 39 | 8019092c | isStreamPlaying | 9 | pass | 1 | - | 2/2 | 41 | 38 | 20 | 5 | claude-opus-5-6 |
| 40 | 80190cf0 | insertBehind | 11 | pass | 1 | - | 1/2 | 12 | 0 | 40 | 22 | claude-opus-5-6 |
| 41 | 80190d1c | takeOut | 13 | pass | 1 | - | 1/2 | 12 | 0 | 40 | 23 | claude-opus-5-6 |
| 42 | 80190d50 | forEach | 37 | pass | 1 | - | 5/8 | 81 | 81 | 60 | 60 | claude-opus-5-6 |

Here is what went wrong, and what was put right in a test without the port being touched.

Row 17, 8018b320, failed on everything at the first test, 26 captured states and 60 made-up inputs. The original loads the word at +12 of a list and then a byte at +3 of that: the word is an address. The claim took the two for one, the top byte of the word itself. I had read the listing of all 42 before writing the claims, and here the second load looked like a detail of the first. A new class of error, missed indirection: a pointer taken for the thing it points at.

The broken ports of rows 3, 6, 29, 31 and 35 didn't show at first. What row 3 keeps is one of the words that aren't compared because they are times, so its broken port writes next to it now. For the others there are made-up inputs in which functions of the library are replaced by ones that give any answer, or write down what they got. None of the ports was touched for it.

Functions that work in the GTE wait for a model of it that a port can use. They are of this level, too, and come in the same order when there is one.
