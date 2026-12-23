# Ledger of the layer

The same as [`LEDGER.md`](LEDGER.md), for the code between the game and Sony's libraries, by rule 17 of [`SELECTION.md`](SELECTION.md): the claim and the port are committed before the first test, and what that test said stays.

First try: 179 of 180 passed.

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
| 20 | 8018e12c | findArchive | 18 | pass | 1 | - | 1/2 | 30 | 30 | 4 | 4 | claude-opus-5-6 |
| 21 | 8018e174 | readSectors | 32 | pass | 1 | - | 1/2 | 22 | 22 | 10 | 10 | claude-opus-5-6 |
| 22 | 8018ea74 | freeReader | 8 | pass | 1 | - | no branches | 3 | 3 | 10 | 10 | claude-opus-5-6 |
| 23 | 8018eb98 | readHalf | 15 | pass | 1 | - | no branches | 6 | 6 | 60 | 60 | claude-opus-5-6 |
| 24 | 8018ec44 | readWord | 28 | pass | 1 | - | no branches | 63 | 63 | 60 | 60 | claude-opus-5-6 |
| 25 | 8018ece0 | findReader | 22 | pass | 1 | - | 1/4 | 3 | 0 | 60 | 6 | claude-opus-5-6 |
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
| 43 | 801877a4 | moveMatrix | 120 | pass | 1 | - | no branches | 153 | 0 | 150 | 150 | claude-opus-5-6 |
| 44 | 8018bd88 | multiplyBySet | 57 | pass | 1 | - | no branches | 103 | 35 | 150 | 108 | claude-opus-5-6 |
| 45 | 8018bfb8 | setLightColours | 12 | pass | 1 | - | no branches | 128 | 10 | 20 | 20 | claude-opus-5-6 |
| 46 | 8018bfe8 | setLightFromAll | 8 | pass | 1 | - | no branches | 99 | 99 | 20 | 20 | claude-opus-5-6 |
| 47 | 8018c1d4 | crossProduct | 22 | pass | 1 | - | no branches | 87 | 87 | 150 | 150 | claude-opus-5-6 |
| 48 | 8018c248 | matrixOfAngles | 163 | pass | 1 | - | 12/12 | 150 | 0 | 400 | 344 | claude-opus-5-6 |
| 49 | 8018c4d8 | drawTriangles | 119 | pass | 1 | - | 14/38 | 20 | 20 | 200 | 102 | claude-opus-5-6 |
| 50 | 8018c6b8 | drawShadedTriangles | 119 | pass | 1 | - | 14/38 | 60 | 52 | 200 | 76 | claude-opus-5-6 |
| 51 | 8018c898 | drawSquares | 139 | pass | 1 | - | 14/46 | 20 | 20 | 200 | 156 | claude-opus-5-6 |
| 52 | 8018cac8 | drawShadedSquares | 139 | pass | 1 | - | 14/46 | 58 | 56 | 200 | 143 | claude-opus-5-6 |
| 53 | 8018d5d8 | lightPoints | 87 | pass | 1 | - | 10/10 | 104 | 104 | 120 | 120 | claude-opus-5-6 |
| 54 | 8018d734 | lightTriangles | 62 | pass | 1 | - | 2/2 | 147 | 147 | 120 | 120 | claude-opus-5-6 |
| 55 | 8018d82c | lightSquares | 136 | pass | 1 | - | 10/10 | 153 | 153 | 120 | 120 | claude-opus-5-6 |
| 56 | 8018da4c | drawSorted | 302 | pass | 1 | - | 24/24 | 152 | 136 | 150 | 150 | claude-opus-5-6 |
| 57 | 80185b38 | mixNumbers | 36 | pass | 1 | - | no branches | 81 | 81 | 60 | 60 | claude-opus-5-6 |
| 58 | 80185cc8 | takePad | 83 | pass | 1 | - | 5/8 | 95 | 0 | 200 | 57 | claude-opus-5-6 |
| 59 | 80187294 | loadMatrix | 23 | pass | 1 | - | 4/4 | 114 | 4 | 40 | 30 | claude-opus-5-6 |
| 60 | 801874c8 | lightModel | 183 | pass | 1 | - | 9/16 | 58 | 32 | 150 | 127 | claude-opus-5-6 |
| 61 | 80187984 | scaleMatrix | 33 | pass | 1 | - | no branches | 103 | 103 | 100 | 100 | claude-opus-5-6 |
| 62 | 80187a08 | turnMatrix | 124 | pass | 1 | - | no branches | 150 | 150 | 150 | 150 | claude-opus-5-6 |
| 63 | 80187bf8 | turnMatrixAround | 89 | pass | 1 | - | 1/8 | 103 | 0 | 150 | 37 | claude-opus-5-6 |
| 64 | 80187d5c | anglesOf | 38 | pass | 1 | - | 1/4 | 24 | 0 | 300 | 71 | claude-opus-5-6 |
| 65 | 8018842c | setLens | 103 | pass | 1 | - | 6/16 | 18 | 0 | 300 | 116 | claude-opus-5-6 |
| 66 | 801885c8 | lookFrom | 99 | pass | 1 | - | no branches | 40 | 40 | 200 | 200 | claude-opus-5-6 |
| 67 | 8018877c | setAmbientLight | 8 | pass | 1 | - | no branches | 99 | 0 | 30 | 30 | claude-opus-5-6 |
| 68 | 80188860 | switchLight | 47 | pass | 1 | - | 3/4 | 128 | 60 | 100 | 91 | claude-opus-5-6 |
| 69 | 80188e24 | unpackModel | 1123 | pass | 1 | - | 26/168 | 59 | 0 | 150 | 102 | claude-opus-5-6 |
| 70 | 8018b52c | drawModel | 224 | pass | 1 | - | 5/8 | 58 | 39 | 150 | 21 | claude-opus-5-6 |
| 71 | 8018e1f4 | readOn | 16 | pass | 1 | - | no branches | 22 | 22 | 10 | 10 | claude-opus-5-6 |
| 72 | 8018e3dc | closeArchive | 15 | pass | 1 | - | 1/2 | 30 | 30 | 60 | 48 | claude-opus-5-6 |
| 73 | 8018e718 | findSectors | 28 | pass | 1 | - | 1/4 | 21 | 0 | 100 | 46 | claude-opus-5-6 |
| 74 | 8018e788 | findBytes | 42 | pass | 1 | - | 2/6 | 18 | 18 | 150 | 94 | claude-opus-5-6 |
| 75 | 8018ea30 | openReader | 17 | pass | 1 | - | no branches | 3 | 3 | 40 | 40 | claude-opus-5-6 |
| 76 | 8018f254 | filesReady | 39 | pass | 1 | - | 3/8 | 30 | 0 | 60 | 10 | claude-opus-5-6 |
| 77 | 8018fb78 | takeAnswer | 68 | pass | 1 | - | 1/18 | 81 | 0 | 400 | 51 | claude-opus-5-6 |
| 78 | 801903a4 | openSounds | 97 | pass | 1 | - | 8/12 | 3 | 3 | 60 | 44 | claude-opus-5-6 |
| 79 | 80190528 | closeSounds | 27 | pass | 1 | - | 1/2 | 3 | 3 | 100 | 75 | claude-opus-5-6 |
| 80 | 80190658 | openStream | 60 | pass | 1 | - | 3/8 | 12 | 0 | 100 | 20 | claude-opus-5-6 |
| 81 | 80190748 | playStream | 43 | pass | 1 | - | 2/4 | 12 | 0 | 100 | 49 | claude-opus-5-6 |
| 82 | 8019087c | closeStream | 41 | pass | 1 | - | 3/6 | 12 | 0 | 100 | 49 | claude-opus-5-6 |
| 83 | 801909f0 | endStream | 36 | pass | 1 | - | 3/6 | 3 | 0 | 100 | 54 | claude-opus-5-6 |
| 84 | 80185a3c | readPads | 16 | pass | 1 | - | no branches | 81 | 81 | 60 | 53 | claude-opus-5-6 |
| 85 | 8018879c | setLight | 49 | pass | 1 | - | no branches | 110 | 110 | 100 | 100 | claude-opus-5-6 |
| 86 | 8018e234 | readRest | 36 | pass | 1 | - | 2/4 | 30 | 0 | 20 | 16 | claude-opus-5-6 |
| 87 | 8018e484 | startReading | 56 | pass | 1 | - | 6/10 | 32 | 32 | 100 | 80 | claude-opus-5-6 |
| 88 | 8018e564 | readFound | 40 | pass | 1 | - | 4/8 | 21 | 1 | 30 | 23 | claude-opus-5-6 |
| 89 | 8018f9a4 | nextCommand | 89 | pass | 1 | - | 9/14 | 51 | 0 | 300 | 62 | claude-opus-5-6 |
| 90 | 80190a80 | finishStream | 65 | pass | 1 | - | 4/12 | 13 | 0 | 150 | 30 | claude-opus-5-6 |
| 91 | 80190bd0 | endIfFrom | 12 | pass | 1 | - | 1/2 | 3 | 3 | 60 | 60 | claude-opus-5-6 |
| 92 | 8018e644 | readBySectors | 20 | pass | 1 | - | no branches | 20 | 20 | 30 | 30 | claude-opus-5-6 |
| 93 | 8018e694 | readByBytes | 33 | pass | 1 | - | 1/2 | 16 | 16 | 30 | 15 | claude-opus-5-6 |
| 94 | 8018fc88 | runCommands | 72 | pass | 1 | - | 9/12 | 41 | 3 | 200 | 19 | claude-opus-5-6 |
| 95 | 8018feac | commandDone | 63 | pass | 1 | - | 2/12 | 44 | 0 | 300 | 33 | claude-opus-5-6 |
| 96 | 8019012c | statusCame | 8 | pass | 1 | - | no branches | 3 | 3 | 40 | 40 | claude-opus-5-6 |
| 97 | 8019014c | mindStream | 150 | pass | 1 | - | 1/40 | 66 | 0 | 600 | 117 | claude-opus-5-6 |
| 98 | 8018e418 | readFile | 27 | pass | 1 | - | 4/6 | 21 | 0 | 40 | 23 | claude-opus-5-6 |
| 99 | 8018f0f8 | lookIfPlaying | 70 | pass | 1 | - | 7/14 | 20 | 20 | 300 | 13 | claude-opus-5-6 |
| 100 | 8018f690 | sendPlay | 42 | pass | 1 | - | no branches | 12 | 12 | 100 | 100 | claude-opus-5-6 |
| 101 | 8018f738 | sendPause | 18 | pass | 1 | - | no branches | 13 | 13 | 60 | 60 | claude-opus-5-6 |
| 102 | 8018f814 | sendQuestion | 16 | pass | 1 | - | no branches | 29 | 29 | 60 | 60 | claude-opus-5-6 |
| 103 | 8018f860 | playWasSent | 81 | pass | 1 | - | 4/10 | 12 | 12 | 300 | 103 | claude-opus-5-6 |
| 104 | 8018f590 | beginPlaying | 14 | pass | 1 | - | no branches | 12 | 12 | 100 | 100 | claude-opus-5-6 |
| 105 | 8018f5c8 | beginPause | 10 | pass | 1 | - | no branches | 13 | 13 | 60 | 60 | claude-opus-5-6 |
| 106 | 8018f5f0 | beginQuestion | 10 | pass | 1 | - | no branches | 29 | 29 | 60 | 60 | claude-opus-5-6 |
| 107 | 8018ed50 | takeRequest | 97 | pass | 1 | - | 7/20 | 86 | 3 | 400 | 15 | claude-opus-5-6 |
| 108 | 8018eed4 | runSound | 137 | pass | 1 | - | 2/38 | 81 | 0 | 800 | 150 | claude-opus-5-6 |
| 109 | 8018f514 | mindSound | 8 | pass | 1 | - | no branches | 81 | 81 | 60 | 60 | claude-opus-5-6 |
| 110 | 8019060c | mindStreams | 19 | pass | 1 | - | 1/2 | 81 | 0 | 100 | 23 | claude-opus-5-6 |
| 111 | 80185a7c | finishFrame | 36 | pass | 1 | - | no branches | 81 | 81 | 10 | 10 | claude-opus-5-6 |
| 112 | 8018e2c4 | openArchive | 70 | pass | 1 | - | 4/6 | 30 | 30 | 14 | 14 | claude-opus-5-6 |
| 113 | 8018e830 | readInTask | 124 | pass | 1 | - | 11/16 | 32 | 9 | 200 | 25 | claude-opus-5-6 |
| 114 | 8018554c | setUpHeap | 26 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 115 | 80185858 | measureHeap | 26 | pass | 1 | - | 0/6 | 0 | 0 | 100 | 45 | claude-opus-5-6 |
| 116 | 801858c0 | getMemory | 8 | pass | 1 | - | no branches | 0 | 0 | 60 | 48 | claude-opus-5-6 |
| 117 | 80185a18 | resetFrames | 9 | pass | 1 | - | no branches | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 118 | 80185c98 | setRepeating | 12 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 21 | claude-opus-5-6 |
| 119 | 80185f68 | takeSticks | 253 | pass | 1 | - | 0/30 | 0 | 0 | 3000 | 437 | claude-opus-5-6 |
| 120 | 80186468 | isSmallMotorOn | 10 | pass | 1 | - | no branches | 0 | 0 | 30 | 16 | claude-opus-5-6 |
| 121 | 80186490 | speedOfBigMotor | 10 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 122 | 801864b8 | useSticks | 21 | pass | 1 | - | 0/2 | 0 | 0 | 40 | 24 | claude-opus-5-6 |
| 123 | 8018650c | usesSticks | 8 | pass | 1 | - | no branches | 0 | 0 | 30 | 10 | claude-opus-5-6 |
| 124 | 801871e4 | isUsable | 11 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 18 | claude-opus-5-6 |
| 125 | 8018721c | showBuffer | 19 | pass | 1 | - | no branches | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 126 | 80187268 | multiplyMatrix | 11 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 127 | 8018746c | matrixOfSizes | 23 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 128 | 80187df4 | setUpDrawing | 140 | pass | 1 | - | 0/2 | 0 | 0 | 10 | 10 | claude-opus-5-6 |
| 129 | 80188198 | groupPrimitives | 68 | pass | 1 | - | 0/10 | 0 | 0 | 300 | 252 | claude-opus-5-6 |
| 130 | 80188938 | useLights | 22 | pass | 1 | - | 0/4 | 0 | 0 | 30 | 10 | claude-opus-5-6 |
| 131 | 801889a8 | unpackPlainModel | 287 | pass | 1 | - | 0/8 | 0 | 0 | 150 | 126 | claude-opus-5-6 |
| 132 | 8018c038 | colourOfLight | 10 | pass | 1 | - | no branches | 0 | 0 | 150 | 150 | claude-opus-5-6 |
| 133 | 8018c060 | fadeLit | 10 | pass | 1 | - | no branches | 0 | 0 | 150 | 150 | claude-opus-5-6 |
| 134 | 8018c088 | fadeThree | 15 | pass | 1 | - | no branches | 0 | 0 | 150 | 150 | claude-opus-5-6 |
| 135 | 8018c0c4 | fadeNumbers | 9 | pass | 1 | - | no branches | 0 | 0 | 150 | 150 | claude-opus-5-6 |
| 136 | 8018c0e8 | squares | 10 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 137 | 8018c110 | wholeSquares | 10 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 138 | 8018c138 | depthOfThree | 8 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 139 | 8018c158 | depthOfFour | 9 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 140 | 8018c17c | crossProductSmall | 22 | pass | 1 | - | no branches | 0 | 0 | 150 | 150 | claude-opus-5-6 |
| 141 | 8018d4d8 | defaultDrawing | 45 | pass | 1 | - | 0/2 | 0 | 0 | 100 | 9 | claude-opus-5-6 |
| 142 | 8018d598 | defaultShowing | 15 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 143 | 8018df04 | multiplyFixed | 8 | pass | 1 | - | no branches | 0 | 0 | 200 | 97 | claude-opus-5-6 |
| 144 | 8018e008 | arcCosine | 52 | pass | 1 | - | 0/8 | 0 | 0 | 400 | 194 | claude-opus-5-6 |
| 145 | 8018e0e4 | setUpDrive | 18 | pass | 1 | - | 0/2 | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 146 | 8018e604 | sizeOfFile | 16 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 147 | 80185c0c | setUpPads | 35 | pass | 1 | - | 0/2 | 0 | 0 | 6 | 6 | claude-opus-5-6 |
| 148 | 80188024 | setUpScreen | 93 | pass | 1 | - | no branches | 0 | 0 | 12 | 12 | claude-opus-5-6 |
| 149 | 801882a8 | setUpTables | 97 | pass | 1 | - | 0/2 | 0 | 0 | 12 | 12 | claude-opus-5-6 |
| 150 | 80189fb0 | shadeModel | 219 | pass | 1 | - | 0/16 | 0 | 0 | 100 | 84 | claude-opus-5-6 |
| 151 | 8018a31c | copyPlainModel | 90 | pass | 1 | - | 0/16 | 0 | 0 | 100 | 94 | claude-opus-5-6 |
| 152 | 8018a484 | fogModel | 187 | pass | 1 | - | 0/8 | 0 | 0 | 150 | 138 | claude-opus-5-6 |
| 153 | 8018a770 | colourModel | 49 | pass | 1 | - | 0/8 | 0 | 0 | 100 | 96 | claude-opus-5-6 |
| 154 | 8018a834 | colourAllBut | 39 | pass | 1 | - | 0/6 | 0 | 0 | 150 | 71 | claude-opus-5-6 |
| 155 | 8018ac20 | drawModelWide | 224 | pass | 1 | - | 0/8 | 0 | 0 | 150 | 71 | claude-opus-5-6 |
| 156 | 8018bc0c | unpackPlainModels | 95 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 39 | claude-opus-5-6 |
| 157 | 8018ccf8 | drawTrianglesBoth | 116 | pass | 1 | - | 0/36 | 0 | 0 | 200 | 119 | claude-opus-5-6 |
| 158 | 8018cec8 | drawShadedTrianglesBoth | 116 | pass | 1 | - | 0/36 | 0 | 0 | 200 | 115 | claude-opus-5-6 |
| 159 | 8018d098 | drawSquaresBoth | 136 | pass | 1 | - | 0/44 | 0 | 0 | 200 | 113 | claude-opus-5-6 |
| 160 | 8018d2b8 | drawShadedSquaresBoth | 136 | pass | 1 | - | 0/44 | 0 | 0 | 200 | 113 | claude-opus-5-6 |
| 161 | 8018ea94 | readBytes | 28 | pass | 1 | - | 0/4 | 0 | 0 | 100 | 32 | claude-opus-5-6 |
| 162 | 8018eb0c | readSignedByte | 10 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 163 | 8018eb34 | readByte | 9 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 164 | 8018eb58 | readSignedHalf | 16 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 165 | 8018ebd4 | readSignedWord | 28 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 166 | 8018ecb4 | freeReaders | 11 | pass | 1 | - | 0/2 | 0 | 0 | 5 | 5 | claude-opus-5-6 |
| 167 | 8018f210 | resetSound | 17 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 168 | 8018f3c8 | stopSoon | 8 | pass | 1 | - | 0/2 | 0 | 0 | 40 | 19 | claude-opus-5-6 |
| 169 | 8018f640 | askAgain | 20 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 170 | 8018f7c8 | sendMotorOn | 16 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 171 | 8018ffa8 | tryAgain | 14 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 8 | claude-opus-5-6 |
| 172 | 801907f4 | stopStream | 34 | pass | 1 | - | 0/6 | 0 | 0 | 100 | 53 | claude-opus-5-6 |
| 173 | 80190984 | lengthOfStream | 27 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 48 | claude-opus-5-6 |
| 174 | 80190b90 | firstSector | 16 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 48 | claude-opus-5-6 |
| 175 | 80190c00 | takeStream | 57 | pass | 1 | - | 0/8 | 0 | 0 | 100 | 20 | claude-opus-5-6 |
| 176 | 801858e0 | runEverything | 78 | pass | 1 | - | no branches | 0 | 0 | 10 | 10 | claude-opus-5-6 |
| 177 | 8018afa0 | drawModelWideBoth | 224 | pass | 1 | - | 0/8 | 0 | 0 | 150 | 21 | claude-opus-5-6 |
| 178 | 8018b8ac | drawModelBoth | 216 | pass | 1 | - | 0/8 | 0 | 0 | 150 | 130 | claude-opus-5-6 |
| 179 | 8018f618 | beginMotorOn | 10 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 180 | 80190594 | setUpStreams | 30 | pass | 1 | - | 0/4 | 0 | 0 | 40 | 40 | claude-opus-5-6 |

Here is what went wrong, and what was put right in a test without the port being touched.

Row 17, 8018b320, failed on everything at the first test, 26 captured states and 60 made-up inputs. The original loads the word at +12 of a list and then a byte at +3 of that: the word is an address. The claim took the two for one, the top byte of the word itself. I had read the listing of all 42 before writing the claims, and here the second load looked like a detail of the first. A new class of error, missed indirection: a pointer taken for the thing it points at.

The broken ports of rows 3, 6, 29, 31 and 35 didn't show at first. What row 3 keeps is one of the words that aren't compared because they are times, so its broken port writes next to it now. For the others there are made-up inputs in which functions of the library are replaced by ones that give any answer, or write down what they got. None of the ports was touched for it.

Rows 43 to 56 are the functions of this level that work in the GTE. They had to wait for one that a port can use, `src/gte.h`, which has the 14 commands they need and was written before any of them. `tools/gtetest.sh` compares it with the GTE of the emulated machine, and all 64 registers with it; it agreed in every case. What the GTE has left in its registers is part of what a row has to get right, and that includes the corners of the next shape these functions have already loaded.
Four of them keep the registers of their caller in memory they are given and leave them there. A port has none, and those bytes aren't compared.

Rows 57 to 83 are the second level: what calls only the first, and libraries. All passed at the first test. Row 69, 80188e24, didn't build when it was committed, because its name was taken, and has another in a commit of its own, before its test.
In three tests something was put right. Row 80's broken port wasn't caught, because the case that was meant for it, one stream left, always had a second one freed. Rows 73 and 74 made the original stop the game: they ask for memory, and I had them ask for more than there is, which `allocate` answers by ending everything. Their claims say 0 comes back then, which is what the code would do with it and never gets to do.
In 13 of them, row 58 and rows 63 to 65 among them, the broken port passes all captured states: none of those has a pad with sticks, a rotation around z, a matrix that looks straight down, or a view wider than 100 degrees. What the broken port does wrong rests on the made-up inputs there.

Row 69 is the longest so far, 1123 instructions, and they are four times nearly the same. The original has each kind of shape written out, with the loops over the corners unrolled; the port has a table with four rows.

Rows 84 to 112 are all that is left of what sessions have called, ten levels. Their claims and ports were written and committed in the order of the levels, but all before the first test of any, so no claim could learn from a test of the level below. All passed.
The test of row 104, 8018f590, failed at first, on 4 of its 12 captured states and all made-up inputs, and the port was not what had to be changed. sendPlay (row 100) gives two bytes to a function that copies four, and the other two are whatever its stack had there. The claim of row 100 says so, and the port has a frame of the same size to get the same two. But where that frame is depends on how much stack the callers use, and a port uses less of it.
The tester can be told now where such bytes end up, and the tests of rows 104 and 107 to 111 leave those two out. The drive looks at the first two only.

Row 27, playRequest, has a wrong meaning that no test could see: its claim called the third number "how long", and row 108 compares it with where the drive is. It is the last sector. The behaviour is the same, so the row stays as it is, and the comment is put right.
Four functions under eight instructions had no ported caller, or one whose row was written without them, and have a commit of their own: 8018891c, 80190920, 8018e0d8 and 8018c028. The last should have come with row 65. They and the six that came with rows 97 to 104 are tested by themselves.

With all of it in place, played live, the sessions 111, 118 and 159 look the same with rows 84 to 112 and without them, 30 of 30 shots each. In 118 sound is read from the disc while the game goes on, and in 159 the disc is changed.

Row 113, 8018e830, is the first by rule 18: a task, so nothing calls it, but its captured states are from play like the others. It passed all 32 of them, and failed 180 of 200 made-up inputs at first. There the drive is a few instructions of mine that write down what they are told, and they wrote down four bytes of a place on the disc, of which the original sets three. With three all pass. Live, in the sessions 111 and 159, it reads 12 and 9 files, and all 30 shots are the same with and without it.

Rows 114 to 146 are the first 33 by rule 18, what no session calls, and all passed. Their tests begin with a state of another function and rest on made-up inputs alone, so each row says 0 captured states, and what those inputs leave out isn't tested. Three under eight instructions came along with them, with tests of their own.
For four new commands of the GTE (INTPL, SQR, DPCL and DPCT) `src/gte.h` got them first, and `tools/gtetest.sh` compared them with the machine in 3000 cases each before any claim used them; none differed.
Row 131, unpackPlainModel, has a mistake of the original's in it: for triangles it writes two halfwords where they would be if the list were one of squares. The claim says so and the port does the same.

Rows 147 to 180 are the rest by rule 18, and all passed, again on made-up inputs alone. With them 16 functions under eight instructions have been written that no ported function calls, without a row but with a claim and a test each; none of those failed.
The broken ports of rows 155, 177 and 180 weren't caught at first. In the first two every shape was so near that all of them went into the first entry of the table whatever the shift was; they are farther away now. In the third the last stream, which the broken port forgets, was free already. No port was changed for it.
Row 150, shadeModel, has another mistake of the original's in it: the triangles it makes get the length and the code of a square. Nothing in the game calls it.
Row 176, runEverything, is what the library's start calls, and calls the game. In its test each of the 25 functions it calls is replaced by one that writes down which it was and what it was given, so the test is about the order and the arguments.

That is the whole layer: 214 functions, 10975 instructions. 111 of the 112 rows sessions call passed at the first test, and so did the 68 behind them. `rest.py` with `layer` finds nothing more.

No session calls what the start does, but the game does, when it is switched on. So it was started from power-on with the ports put in place while the executable was still being read (`GAL_INSTALL=boot`), into the first room: 34 of 34 screenshots are the same with rows 114 to 180 and without them, and 17 of the functions in question ran, setUpHeap, setUpDrawing and runEverything among them.
Then the same with everything behind the two instructions of each hook replaced by breaks (`GAL_EMPTY`), 973 functions, 84667 instructions: again the same 34. So in that run no instruction of the original was used from either the game or the layer.

