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

7. (After row 44.) Rule 5 goes a level at a time. A level is every function that, when the level starts, calls only ported functions and at
   least one of them; it is finished before anything it unlocks is looked at. Order inside a level is that of rules 3 and 6. The minimum length of rule 2
   still holds, so a callee under 8 instructions keeps its callers out until a later rule says otherwise.

   The first such level: 80162818, 8012dd18, 80121344, 80120d88, 80123be0, 801659d8, 8012c74c, 80120fd0, 801234a4, 8012a294, 80144348, and then, from the
   second session, 8012c4f0 and 8012c2e4.

8. (After row 57.) A function under 8 instructions is ported together with the first function that needs it, in the same commit and written the same way, without
   a row of its own. It is tested through that caller, and a mistake in it is a mistake of that row.

   `tools/level.py` applies rules 5 to 8. The second level: 80165cec, 8012da70, 8014751c, 80121580, 8012a60c, 8012ce0c, 80123e7c, 80144084, and from the
   second session 80123dec, 801440e0, 80123e40.

9. (After row 68.) `play/session3.txt` is a third session, the first fight. It joins the way the second one did in rule 6: states come from all sessions, and
   the candidates only it called go after those of the others, by their count in it. Later sessions join the same way, in the order they are added.

   The third level: 80128ea4, 80128f90, 8013d4a4, 801265a4, from the second session 80126134, 801291dc, 8014603c, and from the third 80147b94, 801487e8,
   8014c4a4, 8012cea4, 801402ac, 80143764, 8013d840, 80123e0c, 80130dc0, 80130504, 8013032c, 801303a0, 801463fc, 80165b18, 8012c990, 8012ee04. Most of those of
   the third session are leaves the first two never called.

   The fourth level: 801486a4, 8012ccac, 8014c58c. It is short because most of what is left calls the libraries.

10. (After row 94.) Library code isn't ported. A port that needs it calls it in the guest, so a library function doesn't keep its callers out any more. Two kinds still
   do, because a test can't tell yet whether what they did is right: those that work in the GTE, except the square root, which only counts bits in it, and those that go through a table
   of functions to a device driver. Their callers wait and come back in the same order.
   (While reading the fifth level.) So do those of the one that switches to another task, 8018539ch: 8015ea7c waits. What library code writes to the hardware by itself isn't
   compared, only memory and the result are.

11. (After row 209.) A callee that no session has ever called stays in the guest too, and the port calls it there, like library code. Until now one such function kept out everything above it for good, since
   only what play has called can become a candidate. It becomes one when a session calls it. `tools/level.py` marks these with a dash.

12. (Same.) So does whatever is called through a register: the port calls the address it finds. If that is a function already ported, the live link takes the call.

13. (Same.) The two kinds of rule 10 don't keep their callers out any more. The tester now hands the registers of the GTE from one library call to the next, and compares all 64 of them at the
   end. Of a device driver, what it leaves in memory is compared and what it writes to the hardware isn't, as with all other library code. What switches to another task still keeps its callers out.

14. (After row 377.) What switches to another task, 8018539ch, doesn't keep its callers out any more. Nearly everything left waits for the next frame that way. The tester lets that call return at once and compares
   memory at every one of them, and a file in `tests` can say what the other tasks do in the meantime. A function that waits for something that never comes is compared for its first 200 frames.

Any change to these rules is a commit of its own, and applies only to functions picked after it.

15. (After row 470.) A function that another function calls is counted, and one that the library jumps to isn't. So whatever runs as a task of its own, or because of an interrupt, never came up as a candidate, and the lists of what is left were
   wrong about it. From here on it is one: when it ran in a session, wasn't called in any, and isn't part of a function that was. Its count is how many times its first instruction ran; apart from that rules 9 to 14 hold for it. A task that ends itself calls 8018536ch, which goes on with
   the others and never comes back: for the tester that call is the end.

16. (After row 546.) With 121 sessions the level is down to one function of 11 instructions, and about a fifth of the game's own code has not been called in any of them. From here on that code is a candidate too, so that nothing of the
   original is left because nobody happened to play there. `tools/rest.py` finds it, by going through the program from one end to the other. It goes a level at a time, too, and in the order of addresses, after whatever the rules before this one allow. Such a function has
   no captured state. Its test begins with one of another function, in the same surroundings, and rests on made-up inputs alone, which is weaker: they are what I think it can be called with. Its row says 0 captured states. If a session calls it later, those states are tested as well,
   and a failure then is written down as one.

17. (After row 662.) The game's own code is done, and its ledger is closed. What it is linked with isn't all Sony's: from 8018554ch to 8018652bh and from 801871e4h to 80190de3h there is a layer between the two, with memory, the pads, a stack of matrices, light, shapes, files, and sound read from the
   disc while it plays. It isn't in the libraries I know, and calls them. Between the two stretches is code that drives the pads, which I take for Sony's. The layer comes next, by rules 2, 5, 8 and 10 to 13, one level after the other, and in the order of addresses within a level.
   `tools/layer.py` applies this. Only what a session has called is a candidate. Right before the first stretch, from 80184cf0h on, is what starts tasks and changes from one to the next. That was written in assembler, and what it works on are the registers and the stack of the original code, so it stays in the guest for good.
   The rows have a table and a first-try figure of their own, since this is code of another kind, written by somebody else and called far more often.

18. (After row 112 of the layer.) Everything in the layer that a session has called is done. Two things are left. One function is never called but runs in every session: 8018e830h, which startReading starts as a task. It comes next. After that comes what no session calls, by rule 16: `tools/rest.py` with `layer` finds it, and the inputs are made up.
