# Which function comes next

Written before any function was counted, so that the order is not a choice made function by function.

1. The corpus is a scripted play session, `play/session1.txt`, and only the stretches between `control on`
   and `control off` in it, where the player has control.
2. A candidate is a function of the game itself, not of the Sony libraries it was linked with. It is a leaf: no
   `jal`, no `jalr`, no jump out of its own body, no `syscall` or `break`. It is at least 8 instructions
   long; a shorter one can't fail in an interesting way and would pad the score. Library code is told apart by signature
   matching against the PsyQ objects, and by address, since the linker put it in one block.
3. Candidates go in order of the number of times they were called in the corpus, most called first, ties by address.
4. Nobody is skipped. A candidate the tester can't handle yet still takes its place and its row in the ledger, with the reason:
   GTE instructions and hardware registers are the two known ones, and they come back in the same order once the
   tester can compare that state.
5. When the leaves run out, the same rule applies to the functions that only call functions already ported,
   and so on up.

6. (After row 11.) `play/session2.txt` is a second session: firing, sensing, the menus. States are captured from both sessions for every
   function from row 12 on. The order still comes from the first session until its candidates run out; then the
   candidates only the second one called follow, by their count in it.

Any change to these rules is a commit of its own, and applies only to functions picked after it.
