# Ledger

One row per function, in the order `SELECTION.md` fixes. The claim and the port are written from the disassembly and
committed before the function is tested; the first-try column is whatever that first test said, kept whether it passed
or not. Model is the one that wrote the row, since that is what the first-try rate is measuring.

First try: 647 of 662 passed.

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
| 12 | 8013d8dc | isInTrigger | 44 | pass | 1 | - | 1/14 | 84 | 0 | 3000 | 155 | claude-opus-5-6 |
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
| 33 | 80136c1c | drawMenuPicture | 135 | pass | 1 | - | 4/8 | 12 | 11 | 500 | 500 | claude-opus-5-6 |
| 34 | 80135064 | selectedValue | 9 | pass | 1 | - | no branches | 11 | 2 | 100 | 100 | claude-opus-5-6 |
| 35 | 801504cc | projectOnto | 42 | pass | 1 | - | 1/2 | 6 | 6 | 1000 | 900 | claude-opus-5-6 |
| 36 | 8012c284 | loadStep | 24 | pass | 1 | - | 1/2 | 5 | 0 | 300 | 81 | claude-opus-5-6 |
| 37 | 80133790 | unpack | 255 | pass | 1 | - | 28/36 | 3 | 3 | 300 | 219 | claude-opus-5-6 |
| 38 | 801284e8 | testBitOf | 70 | pass | 1 | - | 3/16 | 1 | 0 | 2000 | 975 | claude-opus-5-6 |
| 39 | 80134d30 | resetItemMenu | 45 | pass | 1 | - | 4/4 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 40 | 8013b608 | defaultHandler | 13 | pass | 1 | - | 1/2 | 1 | 0 | 100 | 38 | claude-opus-5-6 |
| 41 | 80144ff8 | attach | 50 | pass | 1 | - | 3/14 | 1 | 0 | 2000 | 226 | claude-opus-5-6 |
| 42 | 801450c0 | detach | 14 | pass | 1 | - | 1/2 | 1 | 0 | 200 | 61 | claude-opus-5-6 |
| 43 | 80146228 | drainGauge | 65 | fail | 2 | aliasing | 5/14 | 1 | 0 | 2000 | 274 | claude-opus-5-6 |
| 44 | 80165b84 | startPattern | 10 | pass | 1 | - | no branches | 1 | 0 | 5 | 5 | claude-opus-5-6 |
| 45 | 80162818 | chooseRow | 85 | pass | 1 | - | 3/22 | 145 | 0 | 1000 | 29 | claude-opus-5-6 |
| 46 | 8012dd18 | turnToward | 109 | pass | 1 | - | 10/22 | 98 | 36 | 3000 | 2005 | claude-opus-5-6 |
| 47 | 80121344 | touchesShape | 135 | pass | 1 | - | 24/30 | 124 | 0 | 4000 | 252 | claude-opus-5-6 |
| 48 | 80120d88 | slideOffBox | 146 | pass | 1 | - | 20/26 | 111 | 0 | 4000 | 164 | claude-opus-5-6 |
| 49 | 80123be0 | pickZone | 85 | pass | 1 | - | 14/18 | 102 | 0 | 3000 | 256 | claude-opus-5-6 |
| 50 | 801659d8 | playPattern | 80 | pass | 1 | - | 12/14 | 71 | 2 | 3000 | 2276 | claude-opus-5-6 |
| 51 | 8012c74c | drawSprite | 86 | pass | 1 | - | no branches | 64 | 0 | 500 | 395 | claude-opus-5-6 |
| 52 | 80120fd0 | slideOffTriangle | 113 | pass | 1 | - | 1/14 | 49 | 0 | 4000 | 994 | claude-opus-5-6 |
| 53 | 801234a4 | decodeAnimation | 129 | pass | 1 | - | 8/14 | 36 | 36 | 300 | 300 | claude-opus-5-6 |
| 54 | 8012a294 | placeCharacter | 50 | pass | 1 | - | 2/2 | 24 | 24 | 1000 | 1000 | claude-opus-5-6 |
| 55 | 80144348 | relight | 46 | pass | 1 | - | 5/6 | 9 | 0 | 300 | 285 | claude-opus-5-6 |
| 56 | 8012c4f0 | drawParts | 151 | pass | 1 | - | 8/12 | 25 | 0 | 1000 | 715 | claude-opus-5-6 |
| 57 | 8012c2e4 | setStep | 12 | pass | 1 | - | 2/2 | 24 | 0 | 500 | 56 | claude-opus-5-6 |
| 58 | 80165cec | isPressed | 126 | pass | 1 | - | 4/16 | 146 | 0 | 1728 | 79 | claude-opus-5-6 |
| 59 | 8012da70 | poseActor | 170 | pass | 1 | - | 15/18 | 100 | 24 | 1000 | 412 | claude-opus-5-6 |
| 60 | 8014751c | readButtons | 73 | pass | 1 | - | 6/10 | 97 | 0 | 2000 | 778 | claude-opus-5-6 |
| 61 | 80121580 | isBlocked | 39 | pass | 1 | - | 5/6 | 64 | 0 | 2000 | 200 | claude-opus-5-6 |
| 62 | 8012a60c | drawText | 88 | pass | 1 | - | 8/12 | 41 | 0 | 500 | 67 | claude-opus-5-6 |
| 63 | 8012ce0c | turnHeading | 38 | pass | 1 | - | 1/8 | 24 | 0 | 2000 | 908 | claude-opus-5-6 |
| 64 | 80123e7c | holdZone | 22 | pass | 1 | - | 1/2 | 2 | 0 | 200 | 42 | claude-opus-5-6 |
| 65 | 80144084 | setFlag17OnAll | 18 | pass | 1 | - | 2/2 | 8 | 8 | 50 | 29 | claude-opus-5-6 |
| 66 | 80123dec | sceneStateAgain | 8 | pass | 1 | - | no branches | 17 | 0 | 6 | 4 | claude-opus-5-6 |
| 67 | 801440e0 | clearFlag17OnAll | 18 | pass | 1 | - | 2/2 | 8 | 7 | 50 | 23 | claude-opus-5-6 |
| 68 | 80123e40 | releaseZone | 15 | pass | 1 | - | 1/2 | 1 | 1 | 200 | 43 | claude-opus-5-6 |
| 69 | 80128ea4 | wantsAction12 | 59 | pass | 1 | - | 13/18 | 104 | 0 | 2000 | 139 | claude-opus-5-6 |
| 70 | 80128f90 | wantsAction13 | 55 | pass | 1 | - | 12/16 | 104 | 0 | 2000 | 103 | claude-opus-5-6 |
| 71 | 8013d4a4 | stopAtWalls | 56 | pass | 1 | - | 7/12 | 96 | 0 | 3000 | 221 | claude-opus-5-6 |
| 72 | 801265a4 | eventApplies | 79 | pass | 1 | - | 15/22 | 84 | 0 | 3000 | 163 | claude-opus-5-6 |
| 73 | 80126134 | endEvent | 25 | pass | 1 | - | no branches | 7 | 7 | 100 | 47 | claude-opus-5-6 |
| 74 | 801291dc | closeMenu | 16 | pass | 1 | - | no branches | 1 | 1 | 100 | 82 | claude-opus-5-6 |
| 75 | 8014603c | freeActors | 34 | pass | 1 | - | 4/4 | 2 | 0 | 100 | 51 | claude-opus-5-6 |
| 76 | 80147b94 | actorEntry | 26 | pass | 1 | - | 1/2 | 28 | 0 | 500 | 373 | claude-opus-5-6 |
| 77 | 801487e8 | testHits | 211 | pass | 1 | - | 24/44 | 30 | 0 | 3000 | 408 | claude-opus-5-6 |
| 78 | 8014c4a4 | stepToward | 58 | pass | 1 | - | 6/18 | 26 | 24 | 1000 | 260 | claude-opus-5-6 |
| 79 | 8012cea4 | turnToActor | 42 | pass | 1 | - | 3/8 | 21 | 21 | 1000 | 999 | claude-opus-5-6 |
| 80 | 801402ac | stateClass | 60 | pass | 1 | - | 10/42 | 21 | 0 | 105 | 1 | claude-opus-5-6 |
| 81 | 80143764 | isInSpecialAnimation | 14 | pass | 1 | - | 1/2 | 18 | 0 | 300 | 1 | claude-opus-5-6 |
| 82 | 8013d840 | facingError | 34 | pass | 1 | - | 4/4 | 14 | 14 | 1000 | 832 | claude-opus-5-6 |
| 83 | 80123e0c | currentZoneData | 13 | pass | 1 | - | 1/2 | 10 | 0 | 300 | 28 | claude-opus-5-6 |
| 84 | 80130dc0 | pan | 59 | pass | 1 | - | 7/16 | 10 | 1 | 2000 | 196 | claude-opus-5-6 |
| 85 | 80130504 | stockOf | 11 | pass | 1 | - | no branches | 7 | 7 | 100 | 100 | claude-opus-5-6 |
| 86 | 8013032c | setStock | 14 | pass | 1 | - | 3/4 | 2 | 0 | 300 | 136 | claude-opus-5-6 |
| 87 | 801303a0 | setSecondStock | 14 | pass | 1 | - | 3/4 | 2 | 0 | 300 | 105 | claude-opus-5-6 |
| 88 | 801463fc | countDown | 19 | pass | 1 | - | 1/6 | 2 | 0 | 500 | 29 | claude-opus-5-6 |
| 89 | 80165b18 | startPatternNumber | 27 | pass | 1 | - | 1/2 | 2 | 0 | 100 | 53 | claude-opus-5-6 |
| 90 | 8012c990 | fillEntry | 30 | pass | 1 | - | 2/4 | 1 | 0 | 500 | 28 | claude-opus-5-6 |
| 91 | 8012ee04 | sizeOfItem | 23 | pass | 1 | - | 3/4 | 1 | 1 | 1000 | 219 | claude-opus-5-6 |
| 92 | 801486a4 | resolveHits | 70 | pass | 1 | - | 7/12 | 95 | 0 | 2000 | 920 | claude-opus-5-6 |
| 93 | 8012ccac | addBlock | 88 | pass | 1 | - | 11/16 | 3 | 0 | 1000 | 62 | claude-opus-5-6 |
| 94 | 8014c58c | pointOfBody | 301 | pass | 1 | - | 6/20 | 58 | 0 | 3400 | 100 | claude-opus-5-6 |
| 95 | 801435b0 | sortOthers | 109 | pass | 1 | - | 14/18 | 113 | 72 | 1500 | 218 | claude-opus-5-6 |
| 96 | 80145240 | distance | 28 | pass | 1 | - | no branches | 113 | 82 | 1000 | 980 | claude-opus-5-6 |
| 97 | 8012906c | updateMenu | 92 | pass | 1 | - | 13/18 | 99 | 2 | 1000 | 149 | claude-opus-5-6 |
| 98 | 80165860 | sendLevels | 44 | pass | 1 | - | 4/8 | 96 | 0 | 200 | 69 | claude-opus-5-6 |
| 99 | 80160dd0 | drawStatus | 1386 | pass | 1 | - | 48/70 | 103 | 8 | 2000 | 626 | claude-opus-5-6 |
| 100 | 80120a28 | slideAroundCircle | 108 | pass | 1 | - | 1/16 | 49 | 0 | 1500 | 195 | claude-opus-5-6 |
| 101 | 8012fe14 | playNote | 61 | pass | 1 | - | 3/4 | 43 | 0 | 300 | 11 | claude-opus-5-6 |
| 102 | 80130970 | stopVoice0 | 9 | pass | 1 | - | no branches | 24 | 24 | none |  | claude-opus-5-6 |
| 103 | 801308e8 | bendVoice0 | 34 | pass | 1 | - | no branches | 28 | 26 | 300 | 51 | claude-opus-5-6 |
| 104 | 801654a8 | isBusy | 14 | pass | 1 | - | 1/2 | 17 | 0 | 20 | 8 | claude-opus-5-6 |
| 105 | 8012fd38 | playBankNote | 55 | pass | 1 | - | 3/4 | 16 | 16 | 300 | 299 | claude-opus-5-6 |
| 106 | 801251b4 | startOnce | 16 | fail | 2 | left-over argument | 2/2 | 11 | 8 | 6 | 4 | claude-opus-5-6 |
| 107 | 80129ab0 | runScript | 17 | pass | 1 | - | no branches | 2 | 2 | 100 | 90 | claude-opus-5-6 |
| 108 | 8013082c | playVoice0 | 47 | pass | 1 | - | no branches | 4 | 4 | 12 | 10 | claude-opus-5-6 |
| 109 | 80136e38 | moveWindow | 271 | pass | 1 | - | 28/46 | 21 | 8 | 500 | 279 | claude-opus-5-6 |
| 110 | 8016571c | forward1 | 8 | pass | 1 | - | no branches | 9 | 9 | none |  | claude-opus-5-6 |
| 111 | 8016573c | forward2 | 8 | pass | 1 | - | no branches | 9 | 9 | none |  | claude-opus-5-6 |
| 112 | 8015da60 | buildScreens | 168 | pass | 1 | - | 8/8 | 4 | 4 | 20 | 20 | claude-opus-5-6 |
| 113 | 80129af4 | runScriptAt | 15 | pass | 1 | - | no branches | 1 | 1 | 100 | 90 | claude-opus-5-6 |
| 114 | 80134de4 | prepareSprites | 160 | pass | 1 | - | 16/16 | 1 | 1 | 10 | 10 | claude-opus-5-6 |
| 115 | 80130eac | placeSound | 171 | pass | 1 | - | 12/22 | 10 | 0 | 2000 | 779 | claude-opus-5-6 |
| 116 | 8012fca4 | stopSound | 37 | pass | 1 | - | 2/4 | 2 | 0 | 100 | 39 | claude-opus-5-6 |
| 117 | 80125fac | startEvent | 40 | pass | 1 | - | 1/2 | 1 | 1 | 200 | 180 | claude-opus-5-6 |
| 118 | 801303d8 | setAllStock | 23 | pass | 1 | - | no branches | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 119 | 80147700 | measureActors | 89 | pass | 1 | - | 11/12 | 33 | 0 | 1000 | 950 | claude-opus-5-6 |
| 120 | 80126198 | runPending | 26 | pass | 1 | - | 1/4 | 22 | 0 | 60 | 21 | claude-opus-5-6 |
| 121 | 8012fa98 | playBank | 48 | pass | 1 | - | 2/4 | 4 | 0 | 24 | 8 | claude-opus-5-6 |
| 122 | 80145f4c | leavePlay | 60 | pass | 1 | - | 8/14 | 1 | 0 | 300 | 16 | claude-opus-5-6 |
| 123 | 8012c260 | releaseBlock | 9 | pass | 1 | - | 1/2 | 9 | 9 | none |  | claude-opus-5-6 |
| 124 | 8012c314 | createPlayer | 41 | pass | 1 | - | no branches | 9 | 9 | none |  | claude-opus-5-6 |
| 125 | 8012921c | dismissMenu | 41 | pass | 1 | - | 2/6 | 1 | 0 | 60 | 32 | claude-opus-5-6 |
| 126 | 80131158 | playSound4 | 17 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 127 | 801311e0 | playSound3 | 17 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 128 | 80130cfc | playNoteAt | 49 | pass | 1 | - | no branches | 10 | 10 | 300 | 212 | claude-opus-5-6 |
| 129 | 8012fc18 | playNoteOf | 35 | pass | 1 | - | 1/2 | 2 | 0 | 200 | 129 | claude-opus-5-6 |
| 130 | 80122a94 | tryEvent | 20 | pass | 1 | - | 1/2 | 1 | 1 | 30 | 7 | claude-opus-5-6 |
| 131 | 80164168 | showPicture | 244 | pass | 1 | - | 12/16 | 32 | 1 | 1500 | 57 | claude-opus-5-6 |
| 132 | 8011cc88 | fadeDown | 73 | pass | 1 | - | 8/14 | 22 | 21 | 600 | 318 | claude-opus-5-6 |
| 133 | 8011cb64 | fadeUp | 73 | pass | 1 | - | 8/14 | 15 | 14 | 600 | 320 | claude-opus-5-6 |
| 134 | 8012eddc | clearBank | 10 | pass | 1 | - | no branches | 14 | 14 | 100 | 100 | claude-opus-5-6 |
| 135 | 80130764 | stopAll | 50 | pass | 1 | - | 4/8 | 2 | 2 | none |  | claude-opus-5-6 |
| 136 | 80124624 | startEffect | 16 | pass | 1 | - | 1/2 | 1 | 0 | 8 | 4 | claude-opus-5-6 |
| 137 | 8012ec54 | setVolume | 25 | pass | 1 | - | 1/2 | 1 | 0 | 300 | 4 | claude-opus-5-6 |
| 138 | 80147bfc | setHealth | 29 | pass | 1 | - | 2/4 | 1 | 0 | 100 | 73 | claude-opus-5-6 |
| 139 | 80121a88 | crossing | 113 | pass | 1 | - | 13/22 | 14 | 1 | 3000 | 177 | claude-opus-5-6 |
| 140 | 8014039c | canBeHit | 70 | pass | 1 | - | 10/26 | 2 | 0 | 4000 | 39 | claude-opus-5-6 |
| 141 | 80122664 | isActive | 16 | pass | 1 | - | 3/6 | 1 | 0 | 400 | 2 | claude-opus-5-6 |
| 142 | 80128380 | setBit | 90 | pass | 1 | - | 4/16 | 1 | 0 | 1000 | 340 | claude-opus-5-6 |
| 143 | 801302f0 | storeFirst | 15 | pass | 1 | - | 1/2 | 1 | 0 | 200 | 19 | claude-opus-5-6 |
| 144 | 80130364 | storeSecond | 15 | pass | 1 | - | 1/2 | 1 | 0 | 200 | 22 | claude-opus-5-6 |
| 145 | 80143290 | damageOf | 153 | pass | 1 | - | 7/18 | 1 | 0 | 3000 | 12 | claude-opus-5-6 |
| 146 | 80136328 | drawItems | 238 | pass | 1 | - | 13/32 | 27 | 27 | 600 | 361 | claude-opus-5-6 |
| 147 | 80134874 | findItem | 16 | pass | 1 | - | 2/4 | 20 | 20 | 120 | 7 | claude-opus-5-6 |
| 148 | 80136ab4 | limitDrawing | 90 | pass | 1 | - | 2/2 | 20 | 8 | 100 | 52 | claude-opus-5-6 |
| 149 | 801366e0 | drawOthers | 245 | pass | 1 | - | 19/34 | 20 | 20 | 600 | 348 | claude-opus-5-6 |
| 150 | 8013119c | playSound5 | 17 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 151 | 80130994 | setRecord | 41 | pass | 1 | - | no branches | 4 | 0 | 60 | 60 | claude-opus-5-6 |
| 152 | 8013b584 | clearHandlers | 14 | pass | 1 | - | 2/2 | 4 | 0 | 20 | 20 | claude-opus-5-6 |
| 153 | 80144174 | resetLights | 41 | pass | 1 | - | 4/4 | 4 | 4 | 40 | 40 | claude-opus-5-6 |
| 154 | 80147864 | kindToNumber | 24 | pass | 1 | - | 2/2 | 4 | 0 | 50 | 1 | claude-opus-5-6 |
| 155 | 80125e98 | setLimit | 21 | pass | 1 | - | 2/2 | 2 | 1 | 60 | 29 | claude-opus-5-6 |
| 156 | 80123ad0 | resetEffects | 30 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 157 | 80123d34 | enterZone | 19 | pass | 1 | - | no branches | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 158 | 80125e68 | resetEvent | 12 | pass | 1 | - | no branches | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 159 | 8012b3e4 | startTaskOnce | 17 | pass | 1 | - | 1/2 | 1 | 0 | 4 | 2 | claude-opus-5-6 |
| 160 | 8012c8a4 | clearEntries | 25 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 161 | 8012e3a8 | resetNumbers | 24 | pass | 1 | - | 2/2 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 162 | 8012e868 | measureRoom | 67 | pass | 1 | - | 9/12 | 1 | 0 | 300 | 85 | claude-opus-5-6 |
| 163 | 8012eb80 | choose | 8 | pass | 1 | - | no branches | 1 | 1 | 12 | 12 | claude-opus-5-6 |
| 164 | 8013003c | clearSounds | 20 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 165 | 80131330 | clearFour | 11 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 166 | 80131544 | setSounds | 70 | pass | 1 | - | 2/8 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 167 | 8013a038 | clearBlocks | 18 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 168 | 8013a080 | pushBlock | 30 | pass | 1 | - | 2/4 | 1 | 0 | 200 | 12 | claude-opus-5-6 |
| 169 | 8013a14c | halve | 8 | pass | 1 | - | 1/2 | 1 | 1 | 200 | 99 | claude-opus-5-6 |
| 170 | 8013acf0 | setSkeleton | 28 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 171 | 8013b5bc | setOwnHandler | 8 | pass | 1 | - | no branches | 1 | 1 | 8 | 8 | claude-opus-5-6 |
| 172 | 80144218 | setLights | 76 | pass | 1 | - | 5/6 | 1 | 1 | 100 | 81 | claude-opus-5-6 |
| 173 | 801464ac | numberRecords | 12 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 174 | 80147144 | resetFight | 44 | pass | 1 | - | 8/8 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 175 | 80148650 | keepHealth | 21 | pass | 1 | - | 4/4 | 1 | 0 | 60 | 35 | claude-opus-5-6 |
| 176 | 801494d0 | clearProgress | 14 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 177 | 80135fcc | slideWindows | 95 | pass | 1 | - | 5/32 | 18 | 0 | 600 | 274 | claude-opus-5-6 |
| 178 | 80135088 | moveChoice | 217 | pass | 1 | - | 17/44 | 18 | 0 | 2000 | 15 | claude-opus-5-6 |
| 179 | 8013dbe8 | chargeFeedback | 69 | pass | 1 | - | 4/10 | 1 | 0 | 300 | 168 | claude-opus-5-6 |
| 180 | 801431d4 | damageTaken | 47 | pass | 1 | - | 2/8 | 2 | 0 | 1000 | 55 | claude-opus-5-6 |
| 181 | 80143fcc | hurt | 46 | pass | 1 | - | 4/14 | 2 | 0 | 600 | 26 | claude-opus-5-6 |
| 182 | 8011cdac | startFade | 35 | pass | 1 | - | 5/6 | 5 | 0 | 300 | 7 | claude-opus-5-6 |
| 183 | 8012ed4c | closeBanks | 36 | pass | 1 | - | 4/4 | 2 | 0 | 20 | 20 | claude-opus-5-6 |
| 184 | 8012f998 | freeBanks | 64 | pass | 1 | - | 8/10 | 1 | 0 | 60 | 16 | claude-opus-5-6 |
| 185 | 80143e74 | die | 52 | pass | 1 | - | 3/10 | 1 | 0 | 300 | 19 | claude-opus-5-6 |
| 186 | 80125200 | firstWall | 138 | pass | 1 | - | 8/12 | 2 | 0 | 800 | 43 | claude-opus-5-6 |
| 187 | 8013165c | playHitSound | 31 | pass | 1 | - | 3/6 | 1 | 1 | 8 | 2 | claude-opus-5-6 |
| 188 | 8013b2c0 | resetActor | 167 | pass | 1 | - | 4/4 | 4 | 0 | 20 | 7 | claude-opus-5-6 |
| 189 | 8013008c | playKept | 153 | pass | 1 | - | 6/14 | 2 | 2 | 60 | 50 | claude-opus-5-6 |
| 190 | 8012e980 | useRoom | 90 | pass | 1 | - | 9/12 | 1 | 0 | 60 | 46 | claude-opus-5-6 |
| 191 | 80149360 | raiseGauge | 79 | pass | 1 | - | 4/10 | 46 | 0 | 1500 | 640 | claude-opus-5-6 |
| 192 | 80148bb4 | pickTargets | 327 | pass | 1 | - | 11/88 | 21 | 0 | 3000 | 150 | claude-opus-5-6 |
| 193 | 801434f4 | hurtAndTurn | 45 | pass | 1 | - | 2/20 | 2 | 0 | 1500 | 17 | claude-opus-5-6 |
| 194 | 801460c4 | chargeUp | 48 | pass | 1 | - | 3/6 | 7 | 0 | 1500 | 109 | claude-opus-5-6 |
| 195 | 801226a4 | aim | 124 | pass | 1 | - | 4/14 | 1 | 0 | 3000 | 330 | claude-opus-5-6 |
| 196 | 8013135c | shareSounds | 49 | pass | 1 | - | 5/6 | 3 | 0 | 1000 | 146 | claude-opus-5-6 |
| 197 | 8013b5dc | resetFields | 11 | pass | 1 | - | no branches | 3 | 3 | 100 | 100 | claude-opus-5-6 |
| 198 | 80129d00 | takeBrackets | 37 | pass | 1 | - | 6/12 | 2 | 0 | 400 | 112 | claude-opus-5-6 |
| 199 | 80129d94 | number | 8 | pass | 1 | - | no branches | 2 | 1 | 36 | 24 | claude-opus-5-6 |
| 200 | 801353ec | resetEntry | 20 | pass | 1 | - | no branches | 1 | 1 | 200 | 182 | claude-opus-5-6 |
| 201 | 80140000 | struggle | 27 | pass | 1 | - | 2/6 | 19 | 0 | 1500 | 31 | claude-opus-5-6 |
| 202 | 8013414c | nextMovieFrame | 34 | pass | 1 | - | 4/6 | 16 | 0 | 300 | 21 | claude-opus-5-6 |
| 203 | 801341d4 | finishMovieFrame | 55 | pass | 1 | - | 1/6 | 16 | 0 | 102 | 2 | claude-opus-5-6 |
| 204 | 8014006c | leaveState | 8 | pass | 1 | - | 2/2 | 14 | 1 | 200 | 89 | claude-opus-5-6 |
| 205 | 80130434 | silence | 41 | pass | 1 | - | 3/6 | 1 | 0 | 500 | 500 | claude-opus-5-6 |
| 206 | 8013445c | placeMovie | 13 | pass | 1 | - | no branches | 1 | 1 | 200 | 200 | claude-opus-5-6 |
| 207 | 8016536c | setDiscVolume | 71 | pass | 1 | - | 3/6 | 1 | 0 | 1500 | 1151 | claude-opus-5-6 |
| 208 | 80134934 | findChoice | 16 | pass | 1 | - | 2/4 | 1 | 1 | 120 | 7 | claude-opus-5-6 |
| 209 | 80134974 | isUnderThree | 8 | pass | 1 | - | 1/4 | 1 | 0 | 20 | 5 | claude-opus-5-6 |
| 210 | 801457e4 | placePart | 60 | pass | 1 | - | no branches | 46 | 38 | 400 | 400 | claude-opus-5-6 |
| 211 | 8011c648 | showFrame | 61 | pass | 1 | - | 2/4 | 33 | 33 | 40 | 40 | claude-opus-5-6 |
| 212 | 8011c73c | startFrame | 38 | pass | 1 | - | 2/2 | 33 | 33 | 60 | 60 | claude-opus-5-6 |
| 213 | 8013b7e8 | runHandler | 40 | pass | 1 | - | 7/12 | 34 | 0 | 400 | 148 | claude-opus-5-6 |
| 214 | 80144780 | placeLights | 175 | pass | 1 | - | 17/38 | 33 | 0 | 1500 | 362 | claude-opus-5-6 |
| 215 | 8014953c | combineMatrices | 46 | pass | 1 | - | no branches | 33 | 33 | 400 | 400 | claude-opus-5-6 |
| 216 | 80165eec | upload | 8 | pass | 1 | - | no branches | 33 | 33 | none |  | claude-opus-5-6 |
| 217 | 801209c8 | slideOffCircle | 24 | pass | 1 | - | 1/2 | 24 | 0 | 1500 | 242 | claude-opus-5-6 |
| 218 | 8012dff0 | settlePose | 98 | pass | 1 | - | 11/12 | 16 | 0 | 400 | 184 | claude-opus-5-6 |
| 219 | 80165f0c | uploadPage | 13 | pass | 1 | - | no branches | 12 | 11 | none |  | claude-opus-5-6 |
| 220 | 8011c1a4 | loadFile | 40 | pass | 1 | - | 2/4 | 5 | 5 | 40 | 38 | claude-opus-5-6 |
| 221 | 8012604c | startAction | 58 | pass | 1 | - | 4/10 | 1 | 0 | 600 | 172 | claude-opus-5-6 |
| 222 | 8011c244 | claimLoader | 16 | pass | 1 | - | 1/2 | 8 | 8 | 1 | 1 | claude-opus-5-6 |
| 223 | 8015dd00 | keepPicture | 25 | pass | 1 | - | no branches | 4 | 1 | none |  | claude-opus-5-6 |
| 224 | 8012ecb8 | loadSamples | 37 | pass | 1 | - | 2/4 | 1 | 0 | 40 | 20 | claude-opus-5-6 |
| 225 | 8012391c | setCamera | 38 | pass | 1 | - | no branches | 1 | 0 | 300 | 261 | claude-opus-5-6 |
| 226 | 8012eba0 | startSound | 45 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 227 | 80125eec | startPrepared | 48 | pass | 1 | - | 2/6 | 1 | 1 | 600 | 245 | claude-opus-5-6 |
| 228 | 801342b0 | takeSlice | 107 | pass | 1 | - | 8/8 | 32 | 2 | 300 | 51 | claude-opus-5-6 |
| 229 | 801340c8 | unpackFrame | 33 | pass | 1 | - | 1/4 | 16 | 16 | 20 | 20 | claude-opus-5-6 |
| 230 | 80138018 | chooseOther | 51 | pass | 1 | - | 2/6 | 1 | 0 | 300 | 14 | claude-opus-5-6 |
| 231 | 8012a35c | layOutText | 172 | pass | 1 | - | 8/10 | 1 | 0 | 1500 | 986 | claude-opus-5-6 |
| 232 | 801452ec | addLight | 318 | pass | 1 | - | 18/62 | 10 | 0 | 1500 | 31 | claude-opus-5-6 |
| 233 | 801321dc | drawActor | 476 | fail | 2 | missed side effect | 16/22 | 34 | 16 | 60 | 0 | claude-opus-5-6 |
| 234 | 801262a8 | checkEvents | 191 | pass | 1 | - | 21/52 | 37 | 0 | 3000 | 205 | claude-opus-5-6 |
| 235 | 80144a3c | lightActor | 93 | pass | 1 | - | 6/12 | 33 | 0 | 600 | 228 | claude-opus-5-6 |
| 236 | 80149824 | drawShadow | 108 | pass | 1 | - | 1/8 | 33 | 33 | 600 | 600 | claude-opus-5-6 |
| 237 | 801211a8 | keepOut | 103 | pass | 1 | - | 15/18 | 29 | 2 | 3000 | 37 | claude-opus-5-6 |
| 238 | 80128df8 | uploadColours | 19 | pass | 1 | - | no branches | 12 | 0 | 100 | 78 | claude-opus-5-6 |
| 239 | 80150574 | flash | 49 | pass | 1 | - | 3/4 | 10 | 6 | 600 | 385 | claude-opus-5-6 |
| 240 | 8011c39c | startLoading | 46 | pass | 1 | - | 2/4 | 8 | 8 | none |  | claude-opus-5-6 |
| 241 | 8015dd64 | restorePicture | 20 | pass | 1 | - | no branches | 4 | 4 | none |  | claude-opus-5-6 |
| 242 | 80134028 | decodeFrame24 | 36 | pass | 1 | - | no branches | 16 | 16 | 20 | 20 | claude-opus-5-6 |
| 243 | 80146570 | putThing | 22 | pass | 1 | - | no branches | 11 | 11 | 200 | 200 | claude-opus-5-6 |
| 244 | 80146758 | scaleThing | 14 | pass | 1 | - | no branches | 11 | 0 | 200 | 200 | claude-opus-5-6 |
| 245 | 80146674 | turnThing | 14 | pass | 1 | - | no branches | 1 | 0 | 200 | 200 | claude-opus-5-6 |
| 246 | 80146a6c | runThing | 15 | pass | 1 | - | 1/2 | 11 | 0 | 100 | 100 | claude-opus-5-6 |
| 247 | 8013a1e8 | isLoadingPicture | 8 | pass | 1 | - | no branches | 9 | 9 | 4 | 4 | claude-opus-5-6 |
| 248 | 8011f62c | isLoadingSounds | 8 | pass | 1 | - | no branches | 4 | 4 | 4 | 4 | claude-opus-5-6 |
| 249 | 8012eae8 | addShape | 38 | pass | 1 | - | 3/8 | 1 | 0 | 300 | 30 | claude-opus-5-6 |
| 250 | 80134a9c | addItem | 66 | pass | 1 | - | 6/12 | 1 | 0 | 600 | 23 | claude-opus-5-6 |
| 251 | 8013a0f8 | popPicture | 21 | pass | 1 | - | 1/2 | 1 | 0 | 100 | 56 | claude-opus-5-6 |
| 252 | 801495f4 | setView | 52 | pass | 1 | - | no branches | 1 | 1 | 300 | 300 | claude-opus-5-6 |
| 253 | 80146c08 | placeThing | 96 | pass | 1 | - | 7/16 | 11 | 0 | 400 | 350 | claude-opus-5-6 |
| 254 | 8013ab8c | drawItem | 89 | pass | 1 | - | 6/8 | 16 | 16 | 200 | 200 | claude-opus-5-6 |
| 255 | 8013294c | drawThing | 701 | pass | 1 | - | 17/24 | 11 | 11 | 60 | 60 | claude-opus-5-6 |
| 256 | 80144400 | lightThing | 198 | pass | 1 | - | 17/38 | 11 | 0 | 1500 | 1236 | claude-opus-5-6 |
| 257 | 8011f23c | drawPicture | 240 | pass | 1 | - | no branches | 16 | 16 | 60 | 60 | claude-opus-5-6 |
| 258 | 8013a704 | buildModel | 104 | pass | 1 | - | 3/4 | 1 | 0 | 40 | 6 | claude-opus-5-6 |
| 259 | 8013aa0c | buildItem | 96 | pass | 1 | - | 2/4 | 1 | 0 | 40 | 40 | claude-opus-5-6 |
| 260 | 8012ee60 | loadBanks | 242 | pass | 1 | - | 13/28 | 1 | 1 | none |  | claude-opus-5-6 |
| 261 | 8012f228 | loadBank | 101 | pass | 1 | - | 6/10 | 1 | 1 | none |  | claude-opus-5-6 |
| 262 | 8016296c | drawMap | 1275 | fail | 2 | wrong constant | 34/174 | 38 | 38 | 1500 | 1500 | claude-opus-5-6 |
| 263 | 8013c960 | layOutActor | 684 | pass | 1 | - | 57/152 | 41 | 41 | 1500 | 1407 | claude-opus-5-6 |
| 264 | 8012e178 | placeActor | 140 | pass | 1 | - | 7/10 | 15 | 0 | 1500 | 661 | claude-opus-5-6 |
| 265 | 8013d410 | showActor | 37 | pass | 1 | - | 1/8 | 33 | 33 | none |  | claude-opus-5-6 |
| 266 | 80123d80 | loadZone | 27 | pass | 1 | - | 1/2 | 4 | 0 | 30 | 10 | claude-opus-5-6 |
| 267 | 80128a58 | uploadPackedPicture | 109 | pass | 1 | - | 6/12 | 5 | 5 | 6 | 3 | claude-opus-5-6 |
| 268 | 80149254 | lookAhead | 51 | pass | 1 | - | 1/2 | 18 | 0 | 1000 | 54 | claude-opus-5-6 |
| 269 | 8012f464 | loadLastBank | 30 | pass | 1 | - | 1/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 270 | 8011f5fc | loadPictureFile | 12 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 271 | 8013a1c0 | loadModelFile | 10 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 272 | 8013a644 | loadModel | 48 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 273 | 8013a93c | loadItem | 52 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 274 | 80144718 | lightThingWhole | 26 | pass | 1 | - | 1/2 | 11 | 11 | 200 | 200 | claude-opus-5-6 |
| 275 | 8014949c | setHint | 13 | pass | 1 | - | 1/2 | 1 | 0 | 100 | 46 | claude-opus-5-6 |
| 276 | 80120620 | prepareTiles | 50 | pass | 1 | - | 5/6 | 1 | 1 | 60 | 41 | claude-opus-5-6 |
| 277 | 801206e8 | queueWide | 184 | pass | 1 | - | 4/8 | 19 | 0 | 600 | 22 | claude-opus-5-6 |
| 278 | 8014591c | keepPlace | 37 | pass | 1 | - | no branches | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 279 | 80128220 | setBitOf | 88 | pass | 1 | - | 5/16 | 2 | 0 | 600 | 10 | claude-opus-5-6 |
| 280 | 80134994 | isMarked | 23 | pass | 1 | - | 2/4 | 15 | 0 | 500 | 135 | claude-opus-5-6 |
| 281 | 8016508c | setMirror | 22 | pass | 1 | - | no branches | 1 | 0 | 200 | 200 | claude-opus-5-6 |
| 282 | 801650e4 | mirrorPoint | 62 | pass | 1 | - | 4/12 | 23 | 23 | 1000 | 1000 | claude-opus-5-6 |
| 283 | 801258f8 | isBlinkOn | 12 | pass | 1 | - | 1/2 | 1 | 0 | 200 | 37 | claude-opus-5-6 |
| 284 | 8012708c | timeOf | 44 | pass | 1 | - | 4/8 | 23 | 0 | 1000 | 720 | claude-opus-5-6 |
| 285 | 8012a76c | makeYesNo | 38 | pass | 1 | - | 4/4 | 1 | 1 | none |  | claude-opus-5-6 |
| 286 | 8012a864 | drawYesNo | 90 | pass | 1 | - | 2/4 | 19 | 19 | 200 | 200 | claude-opus-5-6 |
| 287 | 8012a9cc | answerYesNo | 39 | pass | 1 | - | 5/8 | 20 | 1 | 600 | 70 | claude-opus-5-6 |
| 288 | 801316d8 | loadSoundFile | 12 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 289 | 8013177c | playMenuSound2 | 12 | pass | 1 | - | no branches | 3 | 3 | none |  | claude-opus-5-6 |
| 290 | 801317ac | playMenuSound3 | 12 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 291 | 8013180c | playMenuSound4 | 12 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 292 | 80123a08 | prepareShades | 50 | pass | 1 | - | 4/4 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 293 | 8012b674 | next32 | 28 | pass | 1 | - | no branches | 2 | 0 | 200 | 200 | claude-opus-5-6 |
| 294 | 8012b6e4 | next16 | 15 | pass | 1 | - | no branches | 34 | 27 | 200 | 200 | claude-opus-5-6 |
| 295 | 8012b720 | next8 | 8 | pass | 1 | - | no branches | 30 | 30 | 200 | 200 | claude-opus-5-6 |
| 296 | 8012b7f4 | scaled | 10 | pass | 1 | - | no branches | 20 | 19 | 100 | 100 | claude-opus-5-6 |
| 297 | 8012b8a8 | rectangleOf | 25 | pass | 1 | - | no branches | 6 | 6 | 100 | 100 | claude-opus-5-6 |
| 298 | 8012be88 | uploadRow | 23 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 299 | 8012c10c | releaseSequence | 46 | pass | 1 | - | 6/12 | 2 | 2 | none |  | claude-opus-5-6 |
| 300 | 8012f808 | banksOfFirstKind | 21 | pass | 1 | - | 4/6 | 2 | 0 | 200 | 69 | claude-opus-5-6 |
| 301 | 80134cc4 | resetPanels | 27 | pass | 1 | - | 4/4 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 302 | 8013b274 | clearActors | 19 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 303 | 8014971c | prepareShadows | 66 | pass | 1 | - | 4/4 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 304 | 80165910 | startRumble | 13 | pass | 1 | - | no branches | 1 | 0 | 50 | 50 | claude-opus-5-6 |
| 305 | 8012890c | uploadPicture | 83 | pass | 1 | - | 2/10 | 4 | 4 | 100 | 34 | claude-opus-5-6 |
| 306 | 80128c0c | uploadPictureAsIs | 98 | pass | 1 | - | 3/12 | 12 | 12 | 100 | 100 | claude-opus-5-6 |
| 307 | 80165944 | stopRumble | 21 | pass | 1 | - | no branches | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 308 | 8012cfb8 | startFrames | 65 | pass | 1 | - | 6/8 | 18 | 0 | 1500 | 798 | claude-opus-5-6 |
| 309 | 80124084 | addShadePicture | 360 | pass | 1 | - | 16/30 | 12 | 12 | 60 | 54 | claude-opus-5-6 |
| 310 | 80164a34 | whichDisc | 68 | pass | 1 | - | 7/16 | 2 | 2 | 4 | 2 | claude-opus-5-6 |
| 311 | 80165c38 | uploadPack | 45 | pass | 1 | - | 4/6 | 1 | 1 | none |  | claude-opus-5-6 |
| 312 | 80133eac | startMovie | 95 | pass | 1 | - | 4/8 | 1 | 1 | 10 | 10 | claude-opus-5-6 |
| 313 | 80134490 | endMovie | 41 | pass | 1 | - | 2/4 | 2 | 2 | 4 | 4 | claude-opus-5-6 |
| 314 | 80146aa8 | showThing | 88 | pass | 1 | - | 5/10 | 11 | 11 | 200 | 67 | claude-opus-5-6 |
| 315 | 8011f64c | setUpPicture | 64 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 316 | 80146790 | createThing | 175 | fail | 2 | wrong constant | 6/10 | 1 | 1 | 30 | 20 | claude-opus-5-6 |
| 317 | 8012a804 | askYesNo | 24 | pass | 1 | - | no branches | 19 | 0 | 200 | 88 | claude-opus-5-6 |
| 318 | 8012b81c | textureOf | 35 | pass | 1 | - | no branches | 20 | 0 | 200 | 154 | claude-opus-5-6 |
| 319 | 8012b90c | readPalettes | 75 | pass | 1 | - | 3/4 | 2 | 2 | 60 | 40 | claude-opus-5-6 |
| 320 | 8012ba38 | readPaletteNumbers | 74 | pass | 1 | - | 5/6 | 2 | 2 | 60 | 52 | claude-opus-5-6 |
| 321 | 8012bb60 | readSteps | 81 | pass | 1 | - | 3/4 | 2 | 2 | 60 | 48 | claude-opus-5-6 |
| 322 | 8012bf90 | readPlaces | 39 | pass | 1 | - | 3/4 | 2 | 2 | 60 | 60 | claude-opus-5-6 |
| 323 | 8012f70c | dropFirstKind | 63 | pass | 1 | - | 5/10 | 2 | 2 | 100 | 83 | claude-opus-5-6 |
| 324 | 8012bee4 | readColours | 43 | pass | 1 | - | no branches | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 325 | 8012d774 | animate | 191 | pass | 1 | - | 21/36 | 38 | 36 | 1000 | 469 | claude-opus-5-6 |
| 326 | 8012d2b4 | setAnimation | 155 | pass | 1 | - | 13/16 | 18 | 0 | 300 | 144 | claude-opus-5-6 |
| 327 | 8012d520 | setNextAnimation | 149 | pass | 1 | - | 9/14 | 13 | 13 | 300 | 131 | claude-opus-5-6 |
| 328 | 8012d0bc | cutToAnimation | 126 | pass | 1 | - | 6/12 | 1 | 0 | 300 | 136 | claude-opus-5-6 |
| 329 | 8012bca4 | readPieces | 121 | pass | 1 | - | 3/4 | 2 | 2 | 100 | 85 | claude-opus-5-6 |
| 330 | 80131754 | dropMenuSounds | 10 | pass | 1 | - | no branches | 1 | 1 | none |  | claude-opus-5-6 |
| 331 | 8013b888 | moveActor | 561 | pass | 1 | - | 39/130 | 38 | 0 | 1500 | 369 | claude-opus-5-6 |
| 332 | 80143c94 | stand | 92 | pass | 1 | - | 15/20 | 35 | 1 | 300 | 31 | claude-opus-5-6 |
| 333 | 80143a44 | goSecond | 60 | pass | 1 | - | 5/6 | 25 | 1 | 300 | 55 | claude-opus-5-6 |
| 334 | 80145da4 | playOutSlowly | 54 | pass | 1 | - | 6/8 | 22 | 0 | 300 | 39 | claude-opus-5-6 |
| 335 | 801438c4 | goFourth | 87 | pass | 1 | - | 6/14 | 22 | 0 | 300 | 19 | claude-opus-5-6 |
| 336 | 8013d98c | useAtPlace | 151 | pass | 1 | - | 16/24 | 19 | 2 | 300 | 35 | claude-opus-5-6 |
| 337 | 80143b58 | goThird | 68 | pass | 1 | - | 6/8 | 16 | 0 | 300 | 89 | claude-opus-5-6 |
| 338 | 80143838 | takeDrug | 35 | pass | 1 | - | no branches | 8 | 8 | 100 | 100 | claude-opus-5-6 |
| 339 | 801421a8 | reactToLimb | 321 | pass | 1 | - | 7/30 | 9 | 9 | 1000 | 804 | claude-opus-5-6 |
| 340 | 80143e28 | startAttack | 19 | pass | 1 | - | no branches | 2 | 2 | 100 | 48 | claude-opus-5-6 |
| 341 | 8013f558 | suffer | 501 | pass | 1 | - | 45/112 | 37 | 1 | 1500 | 172 | claude-opus-5-6 |
| 342 | 8014061c | reactToShot | 626 | pass | 1 | - | 23/104 | 6 | 0 | 3000 | 169 | claude-opus-5-6 |
| 343 | 80147ad4 | poseActors | 48 | pass | 1 | - | 7/10 | 1 | 0 | 100 | 13 | claude-opus-5-6 |
| 344 | 80141d7c | reactToPower | 267 | pass | 1 | - | 14/50 | 1 | 0 | 600 | 118 | claude-opus-5-6 |
| 345 | 80145cf4 | playOut | 44 | pass | 1 | - | 6/8 | 18 | 0 | 300 | 35 | claude-opus-5-6 |
| 346 | 801651dc | mirrorPlayer | 98 | pass | 1 | - | 10/18 | 23 | 23 | 300 | 152 | claude-opus-5-6 |
| 347 | 801471f4 | runRoom | 202 | pass | 1 | - | 23/34 | 97 | 97 | 60 | 60 | claude-opus-5-6 |
| 348 | 80143c68 | goThirdAsUsual | 11 | pass | 1 | - | no branches | 19 | 0 | 300 | 300 | claude-opus-5-6 |
| 349 | 80143a20 | goFourthAsUsual | 9 | pass | 1 | - | no branches | 12 | 0 | 300 | 300 | claude-opus-5-6 |
| 350 | 80143e04 | standAsUsual | 9 | pass | 1 | - | no branches | 22 | 0 | 300 | 300 | claude-opus-5-6 |
| 351 | 80143b34 | goSecondAsUsual | 9 | pass | 1 | - | no branches | 19 | 0 | 300 | 300 | claude-opus-5-6 |
| 352 | 801459b0 | returnToPlace | 40 | pass | 1 | - | no branches | 1 | 0 | 100 | 52 | claude-opus-5-6 |
| 353 | 80149a20 | showHit | 79 | pass | 1 | - | 3/12 | 1 | 1 | 300 | 50 | claude-opus-5-6 |
| 354 | 8011f17c | addToList | 48 | pass | 1 | - | 13/14 | 2 | 1 | 1000 | 216 | claude-opus-5-6 |
| 355 | 801348b4 | findTaken | 16 | pass | 1 | - | 2/4 | 1 | 1 | 120 | 7 | claude-opus-5-6 |
| 356 | 801348f4 | findFound | 16 | pass | 1 | - | 2/4 | 1 | 1 | 120 | 7 | claude-opus-5-6 |
| 357 | 80145e7c | playAtOnce | 21 | pass | 1 | - | 1/2 | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 358 | 801349f0 | findPicture | 18 | pass | 1 | - | 4/6 | 1 | 0 | 300 | 214 | claude-opus-5-6 |
| 359 | 80134a38 | closeGap | 25 | pass | 1 | - | 3/4 | 1 | 1 | 300 | 141 | claude-opus-5-6 |
| 360 | 801490d8 | shootPlayer | 95 | pass | 1 | - | 8/12 | 4 | 0 | 1500 | 564 | claude-opus-5-6 |
| 361 | 8014281c | hurtPlayer | 377 | pass | 1 | - | 3/36 | 3 | 0 | 2000 | 286 | claude-opus-5-6 |
| 362 | 80142e00 | react | 245 | pass | 1 | - | 2/8 | 2 | 0 | 2000 | 72 | claude-opus-5-6 |
| 363 | 80134ba4 | removeItem | 72 | pass | 1 | - | 6/12 | 1 | 1 | 600 | 269 | claude-opus-5-6 |
| 364 | 801404b4 | takeHit | 60 | pass | 1 | - | 7/16 | 62 | 0 | 2000 | 1701 | claude-opus-5-6 |
| 365 | 8013e598 | putAwayPower | 27 | pass | 1 | - | 3/4 | 12 | 0 | 300 | 117 | claude-opus-5-6 |
| 366 | 8013dcfc | readyPower | 74 | pass | 1 | - | 6/8 | 31 | 3 | 400 | 90 | claude-opus-5-6 |
| 367 | 8013de24 | chargePower | 205 | pass | 1 | - | 14/24 | 32 | 0 | 2000 | 280 | claude-opus-5-6 |
| 368 | 8013e3c8 | followPower | 116 | pass | 1 | - | 6/16 | 12 | 1 | 1000 | 56 | claude-opus-5-6 |
| 369 | 8013e604 | finishPower | 31 | pass | 1 | - | 3/4 | 11 | 0 | 300 | 95 | claude-opus-5-6 |
| 370 | 8013e158 | firePower | 156 | pass | 1 | - | 20/32 | 22 | 2 | 1500 | 17 | claude-opus-5-6 |
| 371 | 8013e7d0 | recover | 19 | pass | 1 | - | 3/4 | 22 | 0 | 300 | 121 | claude-opus-5-6 |
| 372 | 8013f230 | stagger | 183 | pass | 1 | - | 10/52 | 49 | 0 | 2000 | 95 | claude-opus-5-6 |
| 373 | 8013e6c8 | swing | 27 | pass | 1 | - | 4/6 | 34 | 0 | 300 | 51 | claude-opus-5-6 |
| 374 | 8013e734 | strike | 39 | pass | 1 | - | 6/8 | 13 | 0 | 300 | 60 | claude-opus-5-6 |
| 375 | 8013fe80 | lieStunned | 88 | pass | 1 | - | 8/14 | 20 | 0 | 600 | 62 | claude-opus-5-6 |
| 376 | 80121c4c | runPlayer | 646 | pass | 1 | - | 81/130 | 157 | 2 | 4000 | 108 | claude-opus-5-6 |
| 377 | 8013b63c | runIdle | 92 | pass | 1 | - | 3/4 | 20 | 0 | 1000 | 1000 | claude-opus-5-6 |
| 378 | 8015ea7c | runScreen | 31 | pass | 1 | - | 2/2 | 6 | 6 | 60 | 43 | claude-opus-5-6 |
| 379 | 8011c2a4 | loadMeanwhile | 58 | pass | 1 | - | 4/6 | 42 | 42 | 80 | 80 | claude-opus-5-6 |
| 380 | 80126c74 | leaveScene | 27 | pass | 1 | - | 1/2 | 1 | 1 | 60 | 13 | claude-opus-5-6 |
| 381 | 801201b8 | goThrough | 219 | pass | 1 | - | 22/48 | 7 | 0 | 60 | 40 | claude-opus-5-6 |
| 382 | 80128e74 | waitForMenu | 12 | pass | 1 | - | 2/2 | 5 | 0 | 8 | 4 | claude-opus-5-6 |
| 383 | 80133d90 | openMovie | 71 | pass | 1 | - | 3/6 | 6 | 6 | none |  | claude-opus-5-6 |
| 384 | 8012a028 | stepText | 89 | pass | 1 | - | 4/4 | 92 | 1 | 400 | 54 | claude-opus-5-6 |
| 385 | 8011c454 | loadAnyhow | 25 | pass | 1 | - | 2/2 | 41 | 41 | 20 | 20 | claude-opus-5-6 |
| 386 | 8012cc4c | loadAnimations | 24 | pass | 1 | - | 2/2 | 9 | 1 | 60 | 22 | claude-opus-5-6 |
| 387 | 8011cffc | loadIntoSlot | 43 | pass | 1 | - | 1/8 | 7 | 0 | 80 | 11 | claude-opus-5-6 |
| 388 | 80163d58 | preparePicture | 260 | pass | 1 | - | 10/18 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 389 | 8013a2cc | buildPlayer | 182 | pass | 1 | - | 16/18 | 6 | 6 | 40 | 26 | claude-opus-5-6 |
| 390 | 80133b8c | playMovie | 129 | pass | 1 | - | 8/16 | 6 | 6 | 13 | 11 | claude-opus-5-6 |
| 391 | 8012c02c | readSequence | 56 | pass | 1 | - | 3/4 | 2 | 2 | 100 | 100 | claude-opus-5-6 |
| 392 | 80162394 | prepareMap | 289 | fail | 2 | branch sense | 10/20 | 2 | 2 | 80 | 80 | claude-opus-5-6 |
| 393 | 8011f7b4 | pickUp | 125 | pass | 1 | - | 10/18 | 2 | 0 | 120 | 20 | claude-opus-5-6 |
| 394 | 80123f14 | showZone | 92 | pass | 1 | - | 10/16 | 15 | 15 | 60 | 37 | claude-opus-5-6 |
| 395 | 8012f4dc | replaceBanks | 83 | pass | 1 | - | 1/2 | 4 | 4 | 60 | 60 | claude-opus-5-6 |
| 396 | 8011d0a8 | loadSlot | 11 | pass | 1 | - | no branches | 8 | 7 | 80 | 69 | claude-opus-5-6 |
| 397 | 8012f3bc | addBanks | 42 | pass | 1 | - | 1/2 | 12 | 12 | 40 | 31 | claude-opus-5-6 |
| 398 | 8012cb20 | loadPlayersAnimations | 14 | pass | 1 | - | no branches | 6 | 6 | 10 | 10 | claude-opus-5-6 |
| 399 | 8012cb58 | loadActorsAnimations | 37 | pass | 1 | - | 2/2 | 9 | 1 | 60 | 33 | claude-opus-5-6 |
| 400 | 8013a16c | loadActorsModel | 21 | pass | 1 | - | 1/2 | 11 | 11 | 60 | 60 | claude-opus-5-6 |
| 401 | 8013a208 | setUpModel | 49 | pass | 1 | - | no branches | 11 | 11 | 12 | 12 | claude-opus-5-6 |
| 402 | 8012c1c4 | createSequence | 39 | pass | 1 | - | no branches | 2 | 2 | 60 | 60 | claude-opus-5-6 |
| 403 | 80126a44 | enterRoom | 13 | pass | 1 | - | no branches | 2 | 2 | 80 | 80 | claude-opus-5-6 |
| 404 | 80129c28 | loadTexts | 54 | pass | 1 | - | 1/6 | 1 | 0 | 20 | 14 | claude-opus-5-6 |
| 405 | 801499d4 | loadShadows | 19 | pass | 1 | - | no branches | 2 | 2 | 20 | 20 | claude-opus-5-6 |
| 406 | 8011e798 | pickUpThing | 11 | pass | 1 | - | no branches | 5 | 5 | 60 | 15 | claude-opus-5-6 |
| 407 | 8014d09c | burnLight | 140 | pass | 1 | - | 11/12 | 82 | 67 | 600 | 462 | claude-opus-5-6 |
| 408 | 80145148 | setColours | 24 | pass | 1 | - | 2/4 | 28 | 3 | 40 | 28 | claude-opus-5-6 |
| 409 | 80144fcc | fadeColours | 11 | pass | 1 | - | no branches | 4 | 4 | none |  | claude-opus-5-6 |
| 410 | 8011de5c | addDigits | 60 | pass | 1 | - | 4/10 | 36 | 36 | 40 | 37 | claude-opus-5-6 |
| 411 | 8011d670 | queueKeypad | 142 | pass | 1 | - | 1/2 | 29 | 29 | 40 | 40 | claude-opus-5-6 |
| 412 | 8011dd08 | queueDigits | 85 | pass | 1 | - | 4/4 | 31 | 31 | 40 | 40 | claude-opus-5-6 |
| 413 | 8011d8a8 | queueCursor | 140 | pass | 1 | - | 4/4 | 28 | 28 | 40 | 40 | claude-opus-5-6 |
| 414 | 8011db9c | queueSmallPicture | 91 | pass | 1 | - | 1/2 | 27 | 27 | 40 | 40 | claude-opus-5-6 |
| 415 | 8011e404 | queuePressedKey | 136 | pass | 1 | - | 3/4 | 13 | 0 | 60 | 17 | claude-opus-5-6 |
| 416 | 8011dfa8 | wrapCursor | 26 | pass | 1 | - | no branches | 12 | 0 | 100 | 72 | claude-opus-5-6 |
| 417 | 8011df4c | keyAtCursor | 23 | pass | 1 | - | 4/4 | 9 | 1 | 40 | 1 | claude-opus-5-6 |
| 418 | 8011e2a8 | typeKey | 87 | pass | 1 | - | 11/16 | 9 | 0 | 300 | 34 | claude-opus-5-6 |
| 419 | 8011d0d4 | clearKeypad | 19 | pass | 1 | - | 2/2 | 1 | 1 | 10 | 10 | claude-opus-5-6 |
| 420 | 8011e624 | prepareKeypad | 60 | pass | 1 | - | 8/8 | 1 | 1 | 6 | 6 | claude-opus-5-6 |
| 421 | 8011e714 | uploadKeypad | 33 | pass | 1 | - | 2/2 | 1 | 1 | none |  | claude-opus-5-6 |
| 422 | 8012c3b8 | queueDimming | 78 | pass | 1 | - | no branches | 19 | 19 | none |  | claude-opus-5-6 |
| 423 | 8012aad0 | startPiece | 35 | pass | 1 | - | no branches | 17 | 17 | 40 | 40 | claude-opus-5-6 |
| 424 | 8012ab5c | stopPiece | 15 | pass | 1 | - | 1/2 | 17 | 17 | 1 | 1 | claude-opus-5-6 |
| 425 | 80122894 | aimAtNext | 128 | pass | 1 | - | 1/20 | 3 | 0 | 1500 | 776 | claude-opus-5-6 |
| 426 | 80126a78 | startRoom | 127 | pass | 1 | - | 6/8 | 6 | 0 | 60 | 30 | claude-opus-5-6 |
| 427 | 80131420 | loadActorsSounds | 73 | pass | 1 | - | 6/10 | 14 | 0 | 100 | 14 | claude-opus-5-6 |
| 428 | 801400ac | loadActors | 52 | pass | 1 | - | 5/6 | 6 | 6 | 40 | 40 | claude-opus-5-6 |
| 429 | 8013b55c | loadSlot1 | 10 | pass | 1 | - | no branches | 6 | 6 | 20 | 20 | claude-opus-5-6 |
| 430 | 8011fe44 | showMovie | 173 | pass | 1 | - | 20/26 | 6 | 1 | 60 | 46 | claude-opus-5-6 |
| 431 | 8011f74c | leavePicture | 26 | pass | 1 | - | 2/2 | 6 | 5 | 40 | 35 | claude-opus-5-6 |
| 432 | 80131708 | loadMenuSounds | 19 | pass | 1 | - | 2/2 | 22 | 2 | 40 | 30 | claude-opus-5-6 |
| 433 | 8012aa68 | loadPieces | 26 | pass | 1 | - | 1/2 | 1 | 1 | 40 | 40 | claude-opus-5-6 |
| 434 | 80131224 | loadPlayersSounds | 67 | pass | 1 | - | 4/12 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 435 | 80134758 | loadMenuPictures | 71 | pass | 1 | - | 3/4 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 436 | 80140fe4 | reactToFire | 571 | fail | 2 | lost case | 31/126 | 9 | 0 | 2000 | 131 | claude-opus-5-6 |
| 437 | 801418d0 | burnOn | 100 | pass | 1 | - | 2/14 | 8 | 2 | 300 | 12 | claude-opus-5-6 |
| 438 | 8011dad8 | addNumber | 49 | pass | 1 | - | 4/4 | 31 | 8 | 60 | 43 | claude-opus-5-6 |
| 439 | 8011e010 | operateKeypad | 166 | pass | 1 | - | 34/38 | 33 | 0 | 2000 | 18 | claude-opus-5-6 |
| 440 | 8011d120 | leaveKeypad | 30 | pass | 1 | - | 1/2 | 1 | 1 | 30 | 26 | claude-opus-5-6 |
| 441 | 8012ab98 | drawOptions | 224 | pass | 1 | - | 16/26 | 19 | 1 | 200 | 21 | claude-opus-5-6 |
| 442 | 80145ed0 | playOver | 31 | pass | 1 | - | 1/2 | 26 | 0 | 300 | 47 | claude-opus-5-6 |
| 443 | 80165764 | setStreamVolume | 21 | pass | 1 | - | no branches | 10 | 0 | 60 | 18 | claude-opus-5-6 |
| 444 | 8016560c | startStream | 68 | pass | 1 | - | 10/18 | 1 | 0 | 40 | 24 | claude-opus-5-6 |
| 445 | 80146458 | raisePower | 21 | pass | 1 | - | 3/6 | 1 | 0 | 60 | 9 | claude-opus-5-6 |
| 446 | 8013e928 | beHeld | 438 | pass | 1 | - | 8/44 | 87 | 0 | 1000 | 80 | claude-opus-5-6 |
| 447 | 8013e81c | wayAlong | 67 | pass | 1 | - | 5/8 | 76 | 0 | 2000 | 308 | claude-opus-5-6 |
| 448 | 8013d590 | whereHit | 172 | pass | 1 | - | 16/18 | 77 | 66 | 2000 | 1272 | claude-opus-5-6 |
| 449 | 8013f000 | beThrown | 136 | fail | 2 | left-over argument | 15/32 | 33 | 3 | 1000 | 91 | claude-opus-5-6 |
| 450 | 80145ae8 | measureTurn | 29 | pass | 1 | - | 5/10 | 2 | 0 | 500 | 44 | claude-opus-5-6 |
| 451 | 801478c4 | placeActors | 132 | pass | 1 | - | 11/12 | 7 | 0 | 100 | 48 | claude-opus-5-6 |
| 452 | 8011e858 | showFoundThing | 585 | fail | 2 | left-over argument | 70/90 | 6 | 2 | 60 | 23 | claude-opus-5-6 |
| 453 | 801268f0 | startPlay | 54 | pass | 1 | - | 1/2 | 1 | 0 | 30 | 15 | claude-opus-5-6 |
| 454 | 801269c8 | startPart | 31 | pass | 1 | - | no branches | 1 | 1 | 3 | 3 | claude-opus-5-6 |
| 455 | 80129bb8 | loadLetters | 28 | pass | 1 | - | no branches | 1 | 1 | 30 | 30 | claude-opus-5-6 |
| 456 | 8011f9a8 | lookAtPicture | 140 | pass | 1 | - | 14/20 | 1 | 1 | 40 | 40 | claude-opus-5-6 |
| 457 | 8011d198 | useKeypad | 310 | pass | 1 | - | 30/42 | 1 | 1 | 60 | 51 | claude-opus-5-6 |
| 458 | 80139098 | queueBlack | 23 | pass | 1 | - | 1/2 | 54 | 28 | 60 | 32 | claude-opus-5-6 |
| 459 | 80138e80 | queuePage | 134 | pass | 1 | - | 2/2 | 53 | 27 | 200 | 136 | claude-opus-5-6 |
| 460 | 80138534 | limitPage | 83 | pass | 1 | - | 1/2 | 53 | 53 | 40 | 23 | claude-opus-5-6 |
| 461 | 80139274 | queueArrows | 158 | pass | 1 | - | 8/8 | 57 | 10 | 300 | 27 | claude-opus-5-6 |
| 462 | 801394ec | dimArrows | 148 | pass | 1 | - | 5/6 | 40 | 33 | 300 | 51 | claude-opus-5-6 |
| 463 | 8013973c | dimLastArrows | 148 | pass | 1 | - | 5/6 | 10 | 6 | 300 | 51 | claude-opus-5-6 |
| 464 | 8013998c | loadPage | 21 | pass | 1 | - | no branches | 12 | 12 | 20 | 20 | claude-opus-5-6 |
| 465 | 80138680 | loadFirstPage | 23 | pass | 1 | - | no branches | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 466 | 801386dc | prepareProjector | 433 | pass | 1 | - | 18/18 | 2 | 2 | 6 | 6 | claude-opus-5-6 |
| 467 | 801280a0 | clearBit | 96 | pass | 1 | - | 3/16 | 1 | 0 | 1000 | 340 | claude-opus-5-6 |
| 468 | 8011e7c4 | findThing | 30 | pass | 1 | - | 1/2 | 6 | 6 | 60 | 36 | claude-opus-5-6 |
| 469 | 801390f4 | queuePhoto | 96 | pass | 1 | - | no branches | 53 | 53 | 200 | 200 | claude-opus-5-6 |
| 470 | 80138da0 | openProjector | 54 | pass | 1 | - | 4/4 | 2 | 0 | 80 | 8 | claude-opus-5-6 |
| 471 | 80124dd8 | showTextBand | 247 | pass | 1 | - | 28/32 | 5 | 5 | 60 | 60 | claude-opus-5-6 |
| 472 | 80129db4 | showText | 157 | pass | 1 | - | 14/30 | 5 | 0 | 80 | 24 | claude-opus-5-6 |
| 473 | 8015de90 | showStill | 763 | pass | 1 | - | 36/40 | 2 | 2 | 30 | 30 | claude-opus-5-6 |
| 474 | 801354b4 | runItemMenu | 710 | fail | 2 | wrong callee | 94/120 | 6 | 0 | 60 | 10 | claude-opus-5-6 |
| 475 | 80137274 | drawPanels | 473 | pass | 1 | - | 29/34 | 6 | 6 | 60 | 60 | claude-opus-5-6 |
| 476 | 801379d8 | explainItem | 400 | pass | 1 | - | 38/52 | 6 | 0 | 100 | 38 | claude-opus-5-6 |
| 477 | 80150638 | showBurst | 780 | pass | 1 | - | 45/70 | 5 | 5 | 60 | 60 | claude-opus-5-6 |
| 478 | 80155524 | showSparks | 340 | pass | 1 | - | 35/50 | 5 | 5 | 100 | 100 | claude-opus-5-6 |
| 479 | 80122ae4 | shortOut | 467 | pass | 1 | - | 59/74 | 5 | 5 | 40 | 21 | claude-opus-5-6 |
| 480 | 80149f5c | shakeScreen | 413 | pass | 1 | - | 26/28 | 5 | 0 | 20 | 16 | claude-opus-5-6 |
| 481 | 80124664 | shakeCamera | 139 | pass | 1 | - | 14/16 | 5 | 5 | 60 | 60 | claude-opus-5-6 |
| 482 | 80131998 | runOverlay | 102 | pass | 1 | - | 2/6 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 483 | 80147c70 | runGameOver | 632 | pass | 1 | - | 21/90 | 1 | 0 | 40 | 19 | claude-opus-5-6 |
| 484 | 8014c038 | showWave | 283 | pass | 1 | - | 13/20 | 5 | 5 | 60 | 60 | claude-opus-5-6 |
| 485 | 8014e318 | showStain | 274 | pass | 1 | - | 17/24 | 5 | 5 | 60 | 54 | claude-opus-5-6 |
| 486 | 8014f62c | showDrops | 571 | pass | 1 | - | 34/48 | 5 | 5 | 60 | 57 | claude-opus-5-6 |
| 487 | 80149b5c | blurScreen | 256 | pass | 1 | - | 5/6 | 6 | 6 | 40 | 37 | claude-opus-5-6 |
| 488 | 8014a5d0 | showImpact | 853 | pass | 1 | - | 51/94 | 5 | 5 | 60 | 59 | claude-opus-5-6 |
| 489 | 801305d8 | changeVolume | 99 | pass | 1 | - | 15/18 | 5 | 0 | 200 | 19 | claude-opus-5-6 |
| 490 | 80126250 | watchEvents | 22 | pass | 1 | - | 3/4 | 5 | 0 | 300 | 30 | claude-opus-5-6 |
| 491 | 8012b434 | showNineLetters | 116 | pass | 1 | - | 20/22 | 5 | 5 | 20 | 12 | claude-opus-5-6 |
| 492 | 8014b324 | showSplash | 495 | pass | 1 | - | 35/56 | 3 | 3 | 60 | 46 | claude-opus-5-6 |
| 493 | 8014bae0 | showSpots | 342 | pass | 1 | - | 31/40 | 3 | 3 | 60 | 50 | claude-opus-5-6 |
| 494 | 8014da7c | showGush | 551 | pass | 1 | - | 40/60 | 3 | 3 | 60 | 38 | claude-opus-5-6 |
| 495 | 801292c0 | useChosenDrug | 466 | pass | 1 | - | 61/90 | 7 | 6 | 100 | 90 | claude-opus-5-6 |
| 496 | 801380e4 | raiseValue | 276 | pass | 1 | - | 32/68 | 7 | 0 | 300 | 3 | claude-opus-5-6 |
| 497 | 80126cf0 | runPlay | 220 | pass | 1 | - | 8/26 | 1 | 1 | 6 | 6 | claude-opus-5-6 |
| 498 | 8014ff18 | showSmoke | 365 | pass | 1 | - | 38/54 | 1 | 1 | 40 | 40 | claude-opus-5-6 |
| 499 | 80153f94 | showFlash | 344 | pass | 1 | - | 19/34 | 3 | 3 | 80 | 80 | claude-opus-5-6 |
| 500 | 80120524 | playThreeSounds | 63 | pass | 1 | - | 8/8 | 2 | 2 | 40 | 40 | claude-opus-5-6 |
| 501 | 8014e760 | showPool | 311 | pass | 1 | - | 22/30 | 2 | 2 | 40 | 38 | claude-opus-5-6 |
| 502 | 8014d2cc | showBurning | 492 | pass | 1 | - | 50/82 | 5 | 5 | 70 | 70 | claude-opus-5-6 |
| 503 | 80144e94 | darken | 78 | pass | 1 | - | 8/8 | 6 | 6 | 100 | 100 | claude-opus-5-6 |
| 504 | 8012af78 | runOptions | 283 | pass | 1 | - | 31/60 | 1 | 1 | 60 | 27 | claude-opus-5-6 |
| 505 | 8015507c | showRing | 298 | pass | 1 | - | 14/20 | 3 | 3 | 60 | 60 | claude-opus-5-6 |
| 506 | 80156ddc | showTrail | 419 | pass | 1 | - | 23/28 | 3 | 3 | 60 | 46 | claude-opus-5-6 |
| 507 | 801399e0 | showPages | 406 | pass | 1 | - | 44/48 | 2 | 2 | 30 | 30 | claude-opus-5-6 |
| 508 | 8014ca40 | showFumes | 407 | pass | 1 | - | 34/52 | 1 | 1 | 40 | 23 | claude-opus-5-6 |
| 509 | 80153820 | showSpray | 477 | pass | 1 | - | 31/56 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 510 | 80146510 | hideThing | 24 | pass | 1 | - | 2/2 | 10 | 2 | 200 | 65 | claude-opus-5-6 |
| 511 | 8012ff08 | playNoteAsLoud | 58 | pass | 1 | - | 2/4 | 9 | 0 | 300 | 297 | claude-opus-5-6 |
| 512 | 80155a74 | throwFire | 1242 | fail | 2 | wrong register | 96/124 | 3 | 3 | 60 | 60 | claude-opus-5-6 |
| 513 | 8013c620 | moveLooseParts | 208 | pass | 1 | - | 13/22 | 38 | 12 | 1500 | 987 | claude-opus-5-6 |
| 514 | 8013c3f4 | cutOff | 139 | pass | 1 | - | 3/6 | 2 | 2 | 300 | 300 | claude-opus-5-6 |
| 515 | 80152168 | showPuddleOf | 199 | pass | 1 | - | 14/18 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 516 | 80152484 | showSpurt | 403 | pass | 1 | - | 20/26 | 1 | 1 | 25 | 23 | claude-opus-5-6 |
| 517 | 80145a7c | wayToTurn | 27 | pass | 1 | - | 2/6 | 1 | 0 | 3000 | 571 | claude-opus-5-6 |
| 518 | 801304d8 | thirdOfStock | 11 | pass | 1 | - | no branches | 17 | 17 | 100 | 100 | claude-opus-5-6 |
| 519 | 801450f8 | takeRoomsLight | 20 | pass | 1 | - | no branches | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 520 | 8011cfd0 | forgetSlots | 11 | pass | 1 | - | 2/2 | 1 | 1 | 20 | 20 | claude-opus-5-6 |
| 521 | 8012016c | goToPart | 19 | pass | 1 | - | 1/2 | 1 | 1 | 200 | 66 | claude-opus-5-6 |
| 522 | 8012714c | keepItems | 195 | pass | 1 | - | 10/36 | 1 | 0 | 300 | 107 | claude-opus-5-6 |
| 523 | 8014632c | useUpDrug | 52 | pass | 1 | - | 5/6 | 59 | 7 | 500 | 7 | claude-opus-5-6 |
| 524 | 80141a60 | reactToHold | 34 | pass | 1 | - | 1/2 | 3 | 3 | 500 | 361 | claude-opus-5-6 |
| 525 | 80141ae8 | reactToThrow | 165 | pass | 1 | - | 30/40 | 6 | 0 | 2500 | 85 | claude-opus-5-6 |
| 526 | 8014379c | pickHeld | 32 | pass | 1 | - | 10/10 | 5 | 3 | 400 | 134 | claude-opus-5-6 |
| 527 | 8014ec3c | showPuddle | 286 | pass | 1 | - | 15/22 | 2 | 2 | 40 | 32 | claude-opus-5-6 |
| 528 | 80124890 | raiseView | 73 | pass | 1 | - | 5/6 | 14 | 0 | 300 | 250 | claude-opus-5-6 |
| 529 | 80130c68 | playBankNoteAt | 37 | pass | 1 | - | no branches | 9 | 9 | 300 | 300 | claude-opus-5-6 |
| 530 | 80145b5c | startTurn | 19 | pass | 1 | - | 1/2 | 1 | 0 | 500 | 129 | claude-opus-5-6 |
| 531 | 8013055c | isAnyAtThird | 31 | pass | 1 | - | 5/8 | 18 | 0 | 500 | 80 | claude-opus-5-6 |
| 532 | 80145a50 | turnMarked | 11 | pass | 1 | - | no branches | 1 | 1 | 300 | 238 | claude-opus-5-6 |
| 533 | 80145ba8 | goTo | 83 | pass | 1 | - | 8/12 | 18 | 0 | 1500 | 183 | claude-opus-5-6 |
| 534 | 8012e408 | setNumber | 19 | pass | 1 | - | 1/2 | 1 | 1 | 300 | 220 | claude-opus-5-6 |
| 535 | 80127458 | rememberState | 63 | pass | 1 | - | 4/4 | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 536 | 8013a5a4 | setBlending | 40 | pass | 1 | - | 3/4 | 13 | 13 | 60 | 54 | claude-opus-5-6 |
| 537 | 80157468 | turnToPlayer | 115 | pass | 1 | - | 7/12 | 21 | 0 | 2000 | 448 | claude-opus-5-6 |
| 538 | 801544f4 | showPulse | 316 | pass | 1 | - | 17/22 | 1 | 1 | 30 | 30 | claude-opus-5-6 |
| 539 | 801549e4 | showDebris | 422 | pass | 1 | - | 43/52 | 1 | 1 | 30 | 30 | claude-opus-5-6 |
| 540 | 8015b2f4 | throwRings | 622 | pass | 1 | - | 45/66 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 541 | 801487bc | noteHit | 11 | pass | 1 | - | no branches | 4 | 4 | 100 | 100 | claude-opus-5-6 |
| 542 | 80164538 | prepareDiscScreen | 268 | pass | 1 | - | 8/10 | 1 | 1 | 60 | 60 | claude-opus-5-6 |
| 543 | 80164968 | loadDiscPictures | 41 | pass | 1 | - | 2/2 | 1 | 1 | 0 | 0 | claude-opus-5-6 |
| 544 | 80164a0c | stopDisc | 10 | pass | 1 | - | no branches | 1 | 1 | 0 | 0 | claude-opus-5-6 |
| 545 | 80157634 | throwLens | 1974 | pass | 1 | - | 150/306 | 1 | 1 | 60 | 45 | claude-opus-5-6 |
| 546 | 80164b44 | askForDisc | 338 | pass | 1 | - | 6/48 | 1 | 0 | 24 | 10 | claude-opus-5-6 |
| 547 | 80129a84 | choiceMade | 11 | pass | 1 | - | 1/2 | 25 | 0 | 200 | 50 | claude-opus-5-6 |
| 548 | 8011c4b8 | prepareFade | 61 | pass | 1 | - | 0/2 | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 549 | 8011c5e0 | copyScreen | 26 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 550 | 8011c7d4 | resetFade | 10 | pass | 1 | - | no branches | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 551 | 8011fbd8 | askAtPicture | 152 | pass | 1 | - | 0/22 | 0 | 0 | 40 | 16 | claude-opus-5-6 |
| 552 | 801200f8 | takeFoundThing | 29 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 24 | claude-opus-5-6 |
| 553 | 80120bd8 | slideInsideCircle | 108 | pass | 1 | - | 7/16 | 115 | 19 | 1500 | 196 | claude-opus-5-6 |
| 554 | 80121560 | twoWords | 8 | pass | 1 | - | no branches | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 555 | 80121638 | crossesEdge | 82 | pass | 1 | - | 0/22 | 0 | 0 | 3000 | 182 | claude-opus-5-6 |
| 556 | 80123258 | startAnimation74 | 24 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 134 | claude-opus-5-6 |
| 557 | 801238b4 | setPiecesColour | 18 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 558 | 80123bc0 | pieceNumberAt | 8 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 559 | 80123ed4 | changeHeldZone | 16 | pass | 1 | - | 0/2 | 0 | 0 | 100 | 46 | claude-opus-5-6 |
| 560 | 801249b4 | putViewBack | 33 | pass | 1 | - | 0/6 | 0 | 0 | 100 | 88 | claude-opus-5-6 |
| 561 | 80124a38 | startUnknown | 11 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 562 | 80125428 | panView | 147 | pass | 1 | - | 0/8 | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 563 | 80125674 | startPanBack | 13 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 564 | 801256a8 | panBack | 148 | pass | 1 | - | 0/22 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 565 | 80127818 | playMovie6 | 26 | pass | 1 | - | no branches | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 566 | 80127880 | playMovie65 | 26 | pass | 1 | - | no branches | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 567 | 801278e8 | queueFullPicture | 134 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 568 | 80127ef0 | clearBitsOf | 12 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 569 | 80127f20 | clearBitIn | 96 | pass | 1 | - | 15/16 | 33 | 1 | 600 | 137 | claude-opus-5-6 |
| 570 | 80128728 | uploadPackedPictureTo | 121 | pass | 1 | - | 0/12 | 0 | 0 | 60 | 20 | claude-opus-5-6 |
| 571 | 80128d94 | uploadPageTo | 25 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 572 | 80129a30 | takeChoice | 21 | pass | 1 | - | 2/6 | 12 | 12 | 400 | 92 | claude-opus-5-6 |
| 573 | 80129b30 | slotInUse | 17 | pass | 1 | - | 0/4 | 0 | 0 | 300 | 153 | claude-opus-5-6 |
| 574 | 8012af18 | playToTheEnd | 24 | pass | 1 | - | 0/4 | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 575 | 8012b604 | stopWithError | 13 | pass | 1 | - | no branches | 0 | 0 | 6 | 6 | claude-opus-5-6 |
| 576 | 8012b7a8 | unscaled | 19 | pass | 1 | - | 0/6 | 0 | 0 | 300 | 176 | claude-opus-5-6 |
| 577 | 8012c908 | dropLastEntry | 34 | pass | 1 | - | 0/2 | 0 | 0 | 300 | 18 | claude-opus-5-6 |
| 578 | 8012cbec | loadOwn54 | 24 | pass | 1 | - | 0/2 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 579 | 8012e454 | prepareText | 76 | pass | 1 | - | 0/4 | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 580 | 8012e6d4 | queueText | 76 | pass | 1 | - | 0/14 | 0 | 0 | 400 | 326 | claude-opus-5-6 |
| 581 | 8012e804 | writeBits | 21 | pass | 1 | - | 0/8 | 0 | 0 | 200 | 165 | claude-opus-5-6 |
| 582 | 8012f628 | replaceLastBank | 57 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 583 | 8012fb58 | playBankOnce | 48 | pass | 1 | - | 0/4 | 0 | 0 | 24 | 8 | claude-opus-5-6 |
| 584 | 80130530 | secondOfStock | 11 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 585 | 80130a38 | playActorSound1 | 35 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 140 | claude-opus-5-6 |
| 586 | 80130ac4 | playActorSound2 | 35 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 139 | claude-opus-5-6 |
| 587 | 80130b50 | playActorSound3 | 35 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 129 | claude-opus-5-6 |
| 588 | 80130bdc | playActorSound4 | 35 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 130 | claude-opus-5-6 |
| 589 | 801317dc | playMenuSound1 | 12 | pass | 1 | - | no branches | 0 | 0 | 20 | 17 | claude-opus-5-6 |
| 590 | 8013183c | startMusic | 32 | pass | 1 | - | no branches | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 591 | 801318bc | setMusicVolume | 19 | pass | 1 | - | no branches | 0 | 0 | 100 | 100 | claude-opus-5-6 |
| 592 | 80131908 | endMusic | 25 | pass | 1 | - | 0/2 | 0 | 0 | 100 | 10 | claude-opus-5-6 |
| 593 | 8013196c | hasMusicOpen | 11 | pass | 1 | - | no branches | 0 | 0 | 100 | 6 | claude-opus-5-6 |
| 594 | 80131b30 | showThrough | 427 | pass | 1 | - | 0/44 | 0 | 0 | 300 | 121 | claude-opus-5-6 |
| 595 | 80133440 | drawShapes | 212 | fail | 2 | missed side effect | 0/4 | 0 | 0 | 100 | 50 | claude-opus-5-6 |
| 596 | 80134534 | crossSide | 137 | pass | 1 | - | 0/60 | 0 | 0 | 3000 | 243 | claude-opus-5-6 |
| 597 | 8013543c | resetPanelsToo | 30 | pass | 1 | - | 0/2 | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 598 | 8013a8a4 | setItemBlending | 38 | pass | 1 | - | 3/4 | 14 | 11 | 60 | 41 | claude-opus-5-6 |
| 599 | 8013ad60 | placeFigureParts | 33 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 48 | claude-opus-5-6 |
| 600 | 8013aeb0 | buildFigure | 100 | pass | 1 | - | 0/4 | 0 | 0 | 40 | 9 | claude-opus-5-6 |
| 601 | 8013b040 | drawFigure | 141 | pass | 1 | - | 0/16 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 602 | 8013c14c | loosenParts | 59 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 54 | claude-opus-5-6 |
| 603 | 8013c238 | fallApart | 111 | pass | 1 | - | 0/8 | 0 | 0 | 100 | 73 | claude-opus-5-6 |
| 604 | 8013e680 | standAfterwards | 18 | pass | 1 | - | 0/4 | 0 | 0 | 400 | 164 | claude-opus-5-6 |
| 605 | 8013f50c | endState13 | 19 | pass | 1 | - | 0/4 | 0 | 0 | 400 | 87 | claude-opus-5-6 |
| 606 | 8013fd44 | fallDown | 79 | pass | 1 | - | 0/14 | 0 | 0 | 600 | 209 | claude-opus-5-6 |
| 607 | 8013ffe0 | standAtTheEnd | 8 | pass | 1 | - | 0/2 | 0 | 0 | 40 | 19 | claude-opus-5-6 |
| 608 | 801401d0 | loadAllAnimations | 41 | pass | 1 | - | 0/4 | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 609 | 80140274 | inSteps | 14 | pass | 1 | - | no branches | 0 | 0 | 200 | 130 | claude-opus-5-6 |
| 610 | 801405a4 | isAnotherIn | 30 | pass | 1 | - | 0/10 | 0 | 0 | 600 | 67 | claude-opus-5-6 |
| 611 | 801426ac | reactToKind6 | 92 | pass | 1 | - | 0/10 | 0 | 0 | 600 | 237 | claude-opus-5-6 |
| 612 | 80143f44 | throwBack | 34 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 613 | 80144148 | isWeak | 11 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 18 | claude-opus-5-6 |
| 614 | 80144bb0 | lightActorsNear | 185 | pass | 1 | - | 0/34 | 0 | 0 | 300 | 57 | claude-opus-5-6 |
| 615 | 801452b8 | startNothing | 13 | pass | 1 | - | no branches | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 616 | 80146184 | chargeDown | 16 | pass | 1 | - | 0/2 | 0 | 0 | 200 | 65 | claude-opus-5-6 |
| 617 | 801464dc | thingAt | 13 | pass | 1 | - | no branches | 12 | 12 | 200 | 200 | claude-opus-5-6 |
| 618 | 801465c8 | placeOfThing | 21 | pass | 1 | - | no branches | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 619 | 8014661c | pushThing | 22 | pass | 1 | - | no branches | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 620 | 801466ac | tiltThing | 14 | pass | 1 | - | no branches | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 621 | 801466e4 | rollThing | 14 | pass | 1 | - | no branches | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 622 | 8014671c | headingOfThing | 15 | pass | 1 | - | no branches | 0 | 0 | 200 | 200 | claude-opus-5-6 |
| 623 | 80146d88 | wayTo | 30 | pass | 1 | - | no branches | 0 | 0 | 300 | 151 | claude-opus-5-6 |
| 624 | 80146e08 | breakThing | 83 | pass | 1 | - | 0/8 | 0 | 0 | 60 | 53 | claude-opus-5-6 |
| 625 | 80146f54 | dropPieces | 118 | pass | 1 | - | 0/6 | 0 | 0 | 100 | 76 | claude-opus-5-6 |
| 626 | 801496c4 | quarterAndSix | 11 | pass | 1 | - | 0/4 | 0 | 0 | 200 | 96 | claude-opus-5-6 |
| 627 | 8014f0b4 | showDrips | 350 | pass | 1 | - | 0/32 | 0 | 0 | 60 | 26 | claude-opus-5-6 |
| 628 | 80151268 | showBeam | 960 | pass | 1 | - | 54/92 | 1 | 0 | 80 | 57 | claude-opus-5-6 |
| 629 | 80152ad0 | showFire | 852 | pass | 1 | - | 91/160 | 1 | 1 | 40 | 40 | claude-opus-5-6 |
| 630 | 8015950c | flickerThenGlow | 125 | pass | 1 | - | 0/12 | 0 | 0 | 1500 | 927 | claude-opus-5-6 |
| 631 | 80159700 | burstIntoFlames | 1234 | pass | 1 | - | 0/206 | 0 | 0 | 60 | 44 | claude-opus-5-6 |
| 632 | 8015aa48 | setOnFire | 555 | pass | 1 | - | 0/96 | 0 | 0 | 60 | 30 | claude-opus-5-6 |
| 633 | 8015bcac | runAlongFloor | 905 | pass | 1 | - | 67/82 | 1 | 1 | 100 | 100 | claude-opus-5-6 |
| 634 | 8015cad0 | strikeFromAbove | 996 | pass | 1 | - | 85/104 | 2 | 2 | 100 | 81 | claude-opus-5-6 |
| 635 | 8015eaf8 | showWithText | 785 | fail | 2 | wrong constant | 0/40 | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 636 | 8015f73c | runTask1 | 31 | pass | 1 | - | 0/2 | 0 | 0 | 40 | 38 | claude-opus-5-6 |
| 637 | 8015f7b8 | showTextForAWhile | 790 | fail | 2 | wrong constant | 0/42 | 0 | 0 | 30 | 30 | claude-opus-5-6 |
| 638 | 80160410 | runTask2 | 31 | pass | 1 | - | 0/2 | 0 | 0 | 40 | 39 | claude-opus-5-6 |
| 639 | 8016048c | uploadPalettes | 62 | pass | 1 | - | 0/4 | 0 | 0 | 60 | 42 | claude-opus-5-6 |
| 640 | 80165488 | prepareStreams | 8 | pass | 1 | - | no branches | 0 | 0 | 3 | 3 | claude-opus-5-6 |
| 641 | 801654f0 | dropStreams | 14 | pass | 1 | - | 2/2 | 6 | 3 | 6 | 3 | claude-opus-5-6 |
| 642 | 80165998 | resetRumble | 16 | pass | 1 | - | no branches | 0 | 0 | 20 | 20 | claude-opus-5-6 |
| 643 | 80165be0 | uploadFromPack | 22 | pass | 1 | - | no branches | 0 | 0 | 10 | 10 | claude-opus-5-6 |
| 644 | 80165f40 | fillTable868 | 15 | pass | 1 | - | 2/2 | 1 | 0 | 20 | 20 | claude-opus-5-6 |
| 645 | 80121780 | edgeCrossed | 76 | pass | 1 | - | 0/12 | 0 | 0 | 2000 | 1499 | claude-opus-5-6 |
| 646 | 80126720 | startAnew | 116 | pass | 1 | - | 19/20 | 1 | 0 | 20 | 12 | claude-opus-5-6 |
| 647 | 80127b00 | playOpening | 30 | pass | 1 | - | no branches | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 648 | 80127b78 | showPicture10 | 62 | pass | 1 | - | 0/6 | 0 | 0 | 3 | 3 | claude-opus-5-6 |
| 649 | 8011c82c | mainLoop | 206 | pass | 1 | - | 0/10 | 0 | 0 | 24 | 8 | claude-opus-5-6 |
| 650 | 8011cf34 | closeArchives | 39 | pass | 1 | - | 3/6 | 3 | 3 | 40 | 31 | claude-opus-5-6 |
| 651 | 80127554 | recallState | 175 | pass | 1 | - | 0/20 | 0 | 0 | 40 | 40 | claude-opus-5-6 |
| 652 | 8012f85c | keepFourBanks | 79 | pass | 1 | - | 0/14 | 0 | 0 | 100 | 32 | claude-opus-5-6 |
| 653 | 8013ade4 | setUpFigure | 51 | pass | 1 | - | no branches | 0 | 0 | 12 | 12 | claude-opus-5-6 |
| 654 | 8014017c | loadPlayersOwn54 | 21 | pass | 1 | - | no branches | 0 | 0 | 60 | 29 | claude-opus-5-6 |
| 655 | 80160584 | prepareStatus | 531 | pass | 1 | - | 0/52 | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 656 | 80165528 | openStreams | 57 | pass | 1 | - | 6/10 | 3 | 3 | 8 | 8 | claude-opus-5-6 |
| 657 | 8011ce48 | openArchives | 59 | pass | 1 | - | 5/10 | 3 | 3 | 6 | 6 | claude-opus-5-6 |
| 658 | 80123230 | loadOwn54Once | 10 | pass | 1 | - | no branches | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 659 | 80127c70 | setUpGame | 92 | pass | 1 | - | 0/4 | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 660 | 80127e08 | mainTask | 58 | pass | 1 | - | 0/4 | 0 | 0 | 4 | 4 | claude-opus-5-6 |
| 661 | 80124a64 | flickerTo | 109 | pass | 1 | - | 0/6 | 0 | 0 | 60 | 60 | claude-opus-5-6 |
| 662 | 80125928 | askToSave | 336 | pass | 1 | - | 32/36 | 3 | 3 | 40 | 36 | claude-opus-5-6 |

Row 14 failed on every captured state. The function is `max((value + 48) / 4, 12)` and the claim said `min`: the
branch that skips the constant is taken when the quarter is not under 12, and it was read the other way.

Row 43 passed on the one state play gave it and failed on 327 of its 2000 made-up inputs, all with an index of -1. The function lowers a gauge
picked by an index that sits right before the gauges, then reads the index again to test the gauge. With -1 it has just lowered the index.
The port read it once. Whether the game ever passes -1 is not known.

801251b4 (row 106) passed ten of its eleven captured states and all of its made-up inputs. It calls a library function that takes four arguments and gives it three, so the
fourth is whatever was in the register. The claim read the call and not what the library does with its arguments, and the port passed zero. Two other functions of the same
level do the same thing with another library function, and were read right.

The first tests of 80145240, 80120a28 and 80130eac didn't run: the tester hadn't switched the GTE on, which the library's square root needs. That was put right without touching
the ports, and what counts is the test after that. 8012fca4 passed its first test, but its broken port did too, since play never stopped a sequence; its made-up inputs
were written after that.

Three more times what was put right after the first test was the tester or the inputs. 80145f4c (row 122) failed everywhere at first, port and broken port alike, on a register of the
caller that the library had saved for a call it queued: the tester now leaves those out, as it did for new tasks. The broken ports of 8012ec54 and 8012fa98 got through: the first only sets the main volume, which wasn't
compared, and the second is wrong about music, which play never started by it. The volume is compared now, and the made-up inputs of the second have a piece of music. None of these ports was changed.
The made-up inputs of 80143fcc were changed for the same reason after its first test.

Row 233, 801321dc, passed on all its captured states and failed on 12 of its 60 made-up inputs. The original multiplies two matrices with instructions of its own, and the port calls the library's function for that. The result is
the same, but the library writes the last of the nine halfwords as a word, and with a negative number there that changes the gap behind the matrix. The reading was right and the replacement wasn't.

Row 262, 8016296c, failed on 10 of its 38 captured states and 1122 of its 1500 made-up inputs. All of it was one constant: `lui a0,0x100` is 1000000h, bit 24, and the claim said bit 20. The one place where the original has the bit in another form, a mask that clears
it, was read correctly, and instead of doubting the first reading the claim said the game probably had a bug there. With the constant right everything passes; the made-up inputs had the same wrong bit and were corrected with it.

The made-up inputs of row 259 were rewritten after its first test: the port had passed, but the first ones didn't tell the broken port from it.

Row 316, 80146790, failed on its one captured state and on 20 of 30 made-up inputs. The claim and the port put a new thing at z = -86, and the constant, 0fffa9000h in 4096ths, is -87.

The tester was wrong about rows 80124084, 80165c38 and 8012b90c at first, port and broken port alike: the library notes the address of pixels that are on the stack, which a port has in another place, and three words that depend on how long the GPU takes. And the made-up streams of 8012b90c and 8012bee4 had their pixels at addresses a DMA can't start from.

Four rows had their made-up inputs corrected after the first test, with the port as it was: 8012890c and 80128c0c failed on pictures of kind 3, for which the library leaves the width of its rectangle unset, so that the original uploads whatever its stack says; and those of 80123d80 and 80165944 didn't
tell the broken port from the port.

Reading level 12 showed that the two loaders, 8011c1a4 and 8011c39c, take an archive, the number of a file in it and an address. The claims had a file, an address and a size. The ports only hand the three on, so they had passed: a wrong meaning no test can see.

Rows 199 (80129d94), 202 (8013414c) and 203 (801341d4) failed or never came back at first, port and broken port alike: the tester didn't know how much stack the BIOS uses, and had no patience for a function that polls. None of
these ports was changed. The made-up inputs of 8013414c, 8011c244 and 801340c8 were changed so that the original comes back from them.
The library functions behind most of rows 210 to 233 work in the GTE or wait for a DMA, and those rows were first tested after the tester could do both. The three without a test wait for more than that.

Row 392, 80162394, failed on 18 of its 80 made-up inputs. In one room it loads another file, for as long as a bit isn't set, and the claim said when it is: the branch was read the other way, as in row 14. Play loaded the map in other rooms.
Its two captured states failed as well, but that was the inputs: the file isn't in memory before it has been read, and nothing reads it in a test, so the original went through whatever was there. The tests of rows 388 and 392 now put a picture there at the moment the file would have come.

From row 378 on functions wait for other tasks (rule 14). Row 381 failed on its first test, port and broken port alike, on registers of the caller that the library saves when it starts a task to read a file; that is left out now, as it already was for tasks the port starts. The arguments of the task that row starts aren't
compared either: the original doesn't give it any. Row 390 passes on made-up inputs that never get to the disc, which are the smallest part of it, so it counts as not tested.

Rows 394 and 405 failed at first, port and broken port alike, on the library's queue of uploads: how much goes through it depends on how busy the GPU is at the moment. When the two are at different places in it at the end, what is left in it is sent now, in both, before anything is compared. That was first done
on the function's own stack, which made rows 411 and 412 fail on theirs. The made-up inputs of row 404 were changed after its first test, because the original found no memory with them. None of these ports was changed.

Row 436, 80140fe4, failed on 49 of its 2000 made-up inputs, all of kind 21, and on none of the captured states. The claim said that kind 21 has its animations at speed 100. One of them, 38, has 50 like everybody else's: that way through the function doesn't pass the instruction that makes the difference.
Row 449, 8013f000, failed on 7 of 1000: a function it calls puts its argument in $a3 before it looks whether there is anything to do, and when there isn't, that is what the next one passes on. The same thing was read the right way in row 341.

Rows 395 and 397 had no test, because loading a bank of sounds waits for an interrupt. A file without a bank in it doesn't, and it shows everything those two do themselves; so do rows 427, 432 and 434. Row 430 plays its movie without a disc, which means its name on the screen for 30 frames, in the captured states as well. In row 444 the
stream never plays: nothing that can be tested gets past the eighth try.

Of the made-up inputs of this level those of rows 427, 428, 430 to 435 and 440 were changed after their first test, before which files had an odd size or a second one was refused; and in rows 432, 434 and 443 the first ones didn't tell the broken port from the port. Rows 426, 440 and 444 failed at first, port and broken port alike,
on arguments a task isn't given, on uploads that were still waiting at the end of a frame, and on the clocks. None of these ports was changed.

Row 452, 8011e858, failed on 46 of its 60 made-up inputs, every one in which the screen isn't dark at the start. It hands on what is in $a3 to a task, and the port had there what the last library function left, although a function of the game came after that one and leaves something else: the address of a record.

The inputs of rows 452, 456 and 465 were wrong at first: a file of the wrong kind at the wrong moment, a thing with more parts than the original says anything about, a text that was over before the thing was near. Row 457 failed on 20 runs that have no end, on uploads
that were still waiting when they were stopped. Row 454 starts the sound of the library, which waits for an interrupt.

Row 474, 801354b4, failed on every made-up input, in the first frame. The disassembly was read right, but two functions of this repository had the same name, resetPanels, and the port called the one at 80134cc4h where the original calls 80134d30h. That one is resetItemMenu now, and no two ports share a name any more.
None of its captured states could be run then, because they have the disc read a file at once.

The inputs of rows 472 and 474 were changed after their first test, before which the original itself ran into an exception or never ended: what is drawn is taken from a buffer that begins anew each frame, and here it had never begun again. Row 476 got the same change and had passed without it.

Rows 475, 477, 478, 480 and 483 to 485 keep what they draw with on their own stack, and at first their tests said nothing about it: the stack of a function under test isn't compared. Since then a test can say which part of it others can see, and that is compared at every frame. All of them passed again as they were.
Row 483 had to have its made-up inputs changed three times before the broken port was told from the port: going on starts the sound of the library in most places, which waits for an interrupt, and the question came too late to see a second digit. Its captured state can't be run, and neither can the five of row 479, for the disc. The first inputs of row 479 had animations that led the
original out of memory.
Row 482 starts the sound as well, as row 454 does.

Rows 490 and 495 had to have their made-up inputs changed. In row 490 the captured states are from before the room is loaded, and the original ran into what wasn't there yet. In row 495 seven cases of 100 failed at first, all with the fourth drug: startOnce (row 106) gives a task what the wait for the next frame has left in $a3, which only the other tasks decide. The test now says
that this one isn't given it. The port is as it was. Row 486 had a mistake in the test file itself.
Row 497 is the task that everything else of the game is started from: it loads a part, a place and a room and runs them. Its test needs every file those read, so a test can now ask for the file itself, from the image of the disc. With that the original gets through several rooms, in up to 200 frames of the whole game with the player and the actors in them, and the port leaves the same at every
one of them. The first runs failed, or never came back, for three reasons in the tester and none in the port, which is as it was written.
On the way there the tester learned what had kept seven earlier rows from being tested, all marked "waits for an interrupt": the library waits for the BIOS to say that samples have arrived in the sound chip, and the tester now says so. Those are 8012ecb8, 8012eba0, 8012ee60, 8012f228, 8012f464, 801269c8 and 80131998. All seven pass as they were written. The broken port of 8012ecb8 was another one
before; it differed only in what is returned for a bank whose data the library refuses, and nothing found makes it refuse that. Two more things were in the way: the BIOS keeps the registers of whoever switched interrupts off, which says nothing about a function, and which interrupts are on was left over from the run before.
Row 506 is the first claim in a while that was committed when it didn't build yet, with rows 507 and 508: a function they call wasn't declared where it should be. That was put right in a commit of its own, and nothing had been run before it. The two captured states of row 507 can't be run, as they load with the disc, and its test takes the pictures from there. With row 508 the tasks that rule 15 brought in are done,
but for two that began before any session had control.

Row 1's made-up inputs were written after its first test; from row 2 on they are committed with the port. The first tests of rows 2 and 3
ran one captured state short, because the capture was still going. Rows 1 to 11 were first tested on the states of the first play session
and later on both; the counts are for both.

Where the broken port fails on none of the captured states, play never reached what it gets wrong, and what the row proves rests on
the made-up inputs. Where the edges are few it is much the same: in row 12 there was never a trigger in the room, in row 11 the
queue was empty every time.

Rows 1 to 30 are every leaf the first play session called, rows 31 to 44 the leaves only the second did. Rows 45 to 57 are the first level above
the leaves, the functions that call only ported ones, by rule 5; rows 58 to 68 are the level above that, and 69 to 91 the one above that, 92 to 94 the next. From row 95 on ports call the library in the guest (rule 10): 95 to 118 are that level, 119 to 176 the next, 177 to 190 the one after, then 191 to 193, 194 to 209, 210 to 233 under rules 11 to 13, 234 to 262 the level after that, 263 to 307 the one after, which came in once ten more play sessions, saves and fights past the first rooms among them, were added to the corpus, 308 to 324 the next, and 325 to 330 another. Rows 378 to 383 are the first under rule 14, and 384 to 393 the level after those, with four that had been kept out by jumps the tools couldn't follow. Rows 394 to 425 are the next, with nine more play sessions, the keypad of a lock among them, and 426 to 450 the one after, with eight more, up to the first robot. Rows 451 to 467 are the next, with seven more and a projector, and 468 to 470 the level after that. From row 471 on it is what the library jumps to instead of anything calling it, by rule 15: 38 functions at once, up to 850 instructions long, tasks and what tasks are given to call. Before that rule the lists of what is left had been empty, and wrong. The rows with a dash wait for an interrupt or the disc and have no test yet. A third play session, the first fight, joins at rule 9: from row 69 the states include its, and functions only it called follow the earlier sessions by their count in it. A non-leaf's port calls its ported callees as
C++, so its differential test, where the original runs the whole MIPS subtree, also exercises what the port shares with them.

Played on the interpreter and compared with the unmodified game, 7 screenshots of the first session and 26 of the second: all 33 are identical
with every port in but row 37. With row 37 in, 9 of the 26 differ. The original takes seven vertical blanks to unpack the first of five files and the port
takes none, so the game gets through its loading sooner and the animations are at another point: its own frame counter is 5 ahead. Made to wait
for as long as the original does, the port leaves that counter where the unmodified game has it, and what still differs in memory at that point is
counters that are one off. All five calls pass the differential test.

With all rows up to 254 in, from a save state in the first room and 3500 frames on, the 7 screenshots are identical to the unmodified game's on the interpreter, and so they are on the recompiler, where 271 functions made
512057 calls back into the game on the way. Two runs of the unmodified game on the recompiler are identical to each other, too; between the two CPU cores 5 of the 7 are.

With all rows up to 330 in, 353 functions, 5 of the 7 are identical on each core and 2 aren't: they show the player in another moment of the same movement. That is time again. On the recompiler every byte of the player's record is the same as without the ports, or with all of them but row 325, until a
button is let go: the port gets to the end of its frame earlier, and sees it a frame later. With the script's buttons from there on one vertical blank later, all 7 are identical. On the interpreter the record is the same until the game has loaded a room, and with the ports that is done one frame sooner.

The same with all rows up to 363 in, 390 functions, the whole frame of a room (row 347) among them, on the recompiler: 5 of the 7, and the player's record is the same in 38 of the 39 copies of memory taken until that button is let go; one differs in 17 bytes, and two vertical blanks later it is the same again. With the buttons from there on one vertical blank later, for both, all 7 are identical.

With all rows up to 377 in, 405 functions, the player's turn (row 376) among them, and the same later buttons in both runs, all 7 are identical again.

With all rows up to 393 in, 427 functions, all 7 are identical once more. In this run loadAnyhow (row 385), the first of the ports that wait for other tasks to be played with, is called five times, and the game goes on.

The same with all rows up to 425 in, 460 functions: all 7 are identical.

The same with all rows up to 450 in, 491 functions: all 7 are identical again.

The same with all rows up to 467 in, 509 functions: all 7 are identical.

The same with all rows up to 476 in, 520 functions: all 7 are identical. The first tasks are among them. The second session, with the item menu, a text and the big pictures in it, was played three times on the recompiler: 25 screenshots with everything, with everything but those six, and unmodified. The first two are identical in all 25, so the tasks change nothing. Against the
unmodified game 11 are identical, and in the other 14 the player is in another moment of the same movement, or a flash is a bit further: the time of the earlier ports again, and here the buttons aren't moved to make up for it.

With all rows up to 485 in, 529 functions, the 7 are identical once more, and in the second session all 25 are what they are without the fifteen tasks of rows 471 to 485. So are the 29 of a fight, session 10 from its state on, where the effects are shown: seven of the fifteen run in it, 14 times in all.

With all rows up to 500 in, 544 functions, the 7 are identical once more. Four other sessions were played twice each, with everything and without the fifteen of rows 486 to 500, with 29 or 30 screenshots each, and no pair differs: the fight of session 10, in which six of the effects are shown, session 14, session 64, where a drug is taken, and session 28, which loads a game from the title screen. In that
one runPlay (row 497) is started while the ports are in, so from there on the game itself, from the loading to the room, is run by a port.

With all rows up to 508 in, 552 functions, sessions 61, 66, 73, 75 and 77 were played twice, with everything and without the last eight, which all run in one of them: the options, a letter, two fights and a fire. All 30 screenshots of each are identical.

With all rows up to 528 in, 572 functions, sessions 79, 80, 81, 85, 88, 92, 97, 99, 100 and 104 were played twice, with everything and without the last twenty. All 30 screenshots of each pair are identical. All of the twenty but wayToTurn (row 517) run in one of them: a head comes off in session 88, the fire is thrown in 85 and 88, people are lifted in 100, and in 99 a new part begins.

With all rows up to 544 in, 588 functions, sessions 81, 92, 97, 106, 109, 111, 112, 113 and 114 were played twice, with everything and without the last sixteen. All 30 screenshots of each pair are identical. The drive's three (rows 542 to 544) run in none of them: a live run has no other disc to change to.

With everything in, 759 functions, the game was started from power-on, on the recompiler, with the ports put in place while the executable was still being read, so that none of the game's own code ever ran: the logos, the title screen, New Game, and into the first room, 7000 vertical blanks. The main loop and the first task are ports there that never return.
Of 34 screenshots 28 are identical with those of the unmodified game. In the other six it is the same picture some frames further on: the letters that move while a room is loaded, and the menu's light. The ports take no time of the machine's own, so loading is over a little sooner.
To be sure that nothing of the original is left in use, the same was done once more with everything behind the two instructions of each hook replaced by breaks, 74120 instructions (`GAL_EMPTY`). All 34 screenshots are those of the run before.
The first two sessions played like that too, from power-on to their end, through the first room with its menu, map and films. Against the unmodified game, 6 of 30 and 21 of 30 screenshots are identical; the others, as far as I looked, are the same scene with the player in another moment of his movement, since the room begins a few frames sooner and the buttons don't.

Reading level 20, which has the player's list of functions by state, showed three wrong meanings of level 19 that no test can see: the claims had the functions for the states 8 and 9 the wrong way around, so that 8013e604 was named for letting go of the button and 8013e598 for the end after it went off,
and 8013fe80 is for state 20 and not 21. All three had passed; names and descriptions are put right.

Row 512, 80155a74, failed on all 3 captured states and on 40 of its 60 made-up inputs, and that was a real misreading. The function keeps the distances to the player for x and z in two words and takes the angle of them. Between the multiplication and the store is only a load, and I read the store as the square. The claim even noted that the angle of two squares isn't the
direction and took that for the game's mistake, which was the sign to read it again.

The inputs of row 525 were changed after its first test: the broken port differs only when both others are in the way, and the actor that was hit was always one of them. Row 522 has one captured state, in which the original waits for the disc, so its pass rests on made-up inputs.

Rows 548 to 573 are the first by rule 16: no session has called them, so there are no captured states, no branches seen in play and no live run, and a pass says that the port does what the original does with inputs I made up. For one of them, 80128728 (row 570), a way through is left out: without colours the original returns what is in a register of its caller's.

Rows 574 to 626 go on by rule 16. Row 595, 80133440, failed on all 100 inputs: the library function it ends with keeps the ten registers of its caller at the start of the working memory in the scratchpad and never clears them, and in the original the first of them is an address the port didn't leave there. Nothing is known to read it.
Row 575 never returns, by design, and for a while had no test for that; what can be compared are the first 200 pictures it waits for. It passes on those at the first try. The inputs of row 604 were changed after its first test, because the state it ends was already the one it ends in, so that the broken port wasn't caught. The port hadn't failed.

The inputs of rows 489 and 205 (801305d8 and 80130434) had four sequences made up for the library at 801cbbf8h. Its list is at 801ccbf8h, so the library went on with the captured ones. With the address put right both pass as before, and their broken ports are caught.

Rows 635 and 637, 8015eaf8 and 8015f7b8, failed on all 30 inputs, and that was a real misreading. They are two more of the tasks that show a picture (row 473, 8015de90), and I compared them with that port step by step, but took over where the primitives go without looking: they go into entry 6 of the ordering table and not 0. Their order in the list is what the test saw first.

Rows 636 and 638 to 648 were written and tested before rows 628 to 635, which are long. None of them failed because of the port, and three had their inputs put right: in 636 and 638 the made-up list of running tasks had left out the one that runs, whose stack the new one then got, and in 647 the queue for text was full before the movie that differs.

In the inputs of row 634 the code of a room, which that function calls, is replaced by a few instructions that write down the argument, because no captured state has that room.

Rows 220, 310, 312, 313, 543, 544, 546, 579 and 648 were written long ago and couldn't be tested, because the original waits for the disc drive. The tester has one now: what the library is asked to read it reads from the image at once, and what the drive was told is compared. All nine passed at the first try, on the captured states and on made-up inputs,
and none of them was changed for it. It doesn't show what depends on how long a drive takes.

Row 390 had to wait for one thing more, the interrupt that comes when the decoder of the movies has a slice ready. The tester now calls what the game wants called then, when the time for it has come, in the original's run and in the port's. The six captured states, 200 pictures of each, two short movies to their end, and three that are cut short with a button: all passed at the first try. Its broken port differed only without a disc before, and now puts the movie a line lower, too. With this every row has a test.

Rows 649 to 660 are how the game starts: the main loop, the first task, and what is loaded before anything is seen. All are by rule 16. The archives in 657, 659 and 660 are opened from the image, but the loop of row 649 runs another first task, a few instructions that change the fade and the background and say when it is over.
None of the twelve failed because of the port, but four had their inputs put right after they had failed or hung. In row 653 I had given it one of the four actors, and the figure's parts are written over those. In row 651 there was a fifth part of the game, for which the original takes what is in a register, as row 434 says, and files that are on another disc; 654 and 658 read a file that wasn't there.

Three functions without captured states, rows 553, 598 and 617, were called in the sessions 122 to 131. Their ports pass on all of those, 115, 14 and 12.

Five more, rows 572, 628, 629, 633 and 634, and two under eight instructions were called in the sessions 132 to 156, and pass on those 19 states too. Row 634 failed there at first: the room's code it calls is real in those states, and has another task call something, for which the library saves the registers of the caller. The tester leaves those out now, as it does when a port asks for that itself.

Seven more, rows 569, 641, 644, 646, 650, 656 and 657, are called when the disc is changed and when a game from the end is loaded, in the sessions 117, 126 and 158 to 161. They pass on the 50 states those gave.

A captured state in which the original waits for the disc drive or the screen used to be left out, and only the made-up inputs counted there. Now it is run again with both. That brought back 140 states of 31 functions, which their ports hadn't been tested on, and all pass. One is still left out, of row 228: there the function begins with the library's part of an interrupt from the disc, which waits until the drive has a sector ready. For three of them the test had to be put right first: in rows 473 and 482
the files come from the disc now, where the test had put made-up ones in for every state, and in row 482 the title screen, which is code from one of those files, starts two tasks with the registers of its caller. In row 444 the library keeps the parameter of a command as a word when it is one byte on its stack, so three bytes of it are whatever was there.

Rows 661 and 662 are the last that `tools/rest.py` finds. The first has a jump table the tools couldn't follow until now. The second saves the game, by code that is read from the disc for it, and in its test that code really runs. Its own tasks don't, so the test says when they are done; at first it did that differently for the port than for the original, and 28 of its inputs failed for that.
Its description said that no session had called it, which was wrong: the sessions 27, 115 and 125 do. It had been held back since then for the code it calls outside of the executable, and I took it from the list of the rest without looking. With those three states it passes as well.
What was left then of the game's own code were 53 functions of less than eight instructions each, 158 in all, that no ported function had to bring along. By the rules they get no row, but they are written and tested like the others, 28 of them empty. Two of the other 25 failed on their first test, and both are real misreadings:
8011c294 returns its argument, and I had it return 0, and in 8011e83c the things it lists are 16 bytes apart, and I had 4. Two in 25 is worse than in any level of the long ones, and for a simple reason: I read these as bare instruction words, one line each, and not as a listing.
With them all 75638 instructions of the game's own code are ported. What still runs of the original are the libraries under it.

## What went wrong, counted

All 662 rows, 75309 instructions, 15 of them wrong at the first test: one mistake in about 5000 instructions.

| instructions | rows | failed | instructions in them |
|---|---|---|---|
| under 16 | 104 | 1 | 1189 |
| 16 to 31 | 140 | 1 | 3204 |
| 32 to 63 | 143 | 0 | 6573 |
| 64 to 127 | 126 | 1 | 11327 |
| 128 to 255 | 75 | 3 | 12993 |
| 256 to 511 | 46 | 2 | 16682 |
| 512 and more | 28 | 7 | 23341 |

A quarter of the longest functions failed, and most of that is their length: by the instruction it is one mistake in 3300 there, one in 5900 from 128 to 511, and one in 7400 below. With 15 of them these are small numbers.

Eight were a single thing taken wrong from the listing: a constant (262, 316, 635, 637), the sense of a branch (14, 392), a register (512), one case out of many (436). Three were an argument the original never sets, so that it is what the call before has left (106, 449, 452). In two the port let the library do what the original does
itself, or the other way around, and something else was left in memory (233, 595). One read an index once that the original reads twice (43), and in one two functions of this repository had the same name (474).

Seven of the 15 fail on a state from play (14, 106, 262, 316, 452, 474, 512). The other eight pass on all there are and only fail on made-up inputs, and three of them have no such state, because nothing in all the sessions calls them (595, 635, 637). So play alone would have let half of them through. For seven rows this was measured again at the end, with the first port put back, on the states there are now; the six of row 474 couldn't be run when it was written.

What these numbers leave out: a wrong meaning that no test can see, like the arguments of the two loaders, which came to light only when their callers were read; what no input reaches, in either arm; and the 97 functions under eight instructions, which have no row. Two of those failed.

## Error classes

signedness, width, delay slot, aliasing, missed side effect, wrong struct, wrong meaning with the right behaviour. Added with row 14:
branch sense, a condition read as its opposite. Added with row 106: left-over argument, one the original never sets and its callee uses all the same. Added with row 262: wrong constant. Added with row 436: lost case, a way through the original
that the claim takes for one of the others. Added with row 474: wrong callee, the port calls another function than the claim says. Added with row 512: wrong register, a store taken for the result of the
multiplication next to it when it is what was multiplied.

## What a row's test covered

A pass covers the states the session ran and, where a `tests/<address>.lua` exists, inputs it never did. The
captured-edge column is how much of the function the session exercised; the made-up cases are noted where they add
to it. A function no test can run yet, because it waits for an interrupt or the disc drive, still gets its row,
marked, and comes back when one can.
