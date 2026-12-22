# Design

Galerians keeps running in PCSX-Redux, and its MIPS code is replaced one function at a time by C++ running in the
emulator's own process. At every step the game is whole and playable; the share of it that is MIPS only goes down.

**State stays in the guest.** Host code owns nothing. Every structure lives where the original keeps it, in emulated
RAM, and `src/guest.h` gives C++ typed 32-bit pointers into it. That is what lets one function move at a time, and
what lets a port be compared with its original byte for byte.

**Loading.** The ports build into a shared library that a Lua script loads with LuaJIT's `ffi.load`. Redux itself is
unmodified. The library knows the address each port replaces, whether it returns a value, and how many
arguments it takes, all derived from its C++ signature.

**Guest to host.** The first two words of a ported function are overwritten with a jump to a stub, which writes the
arguments to a mailbox in RAM and stores to `1f802081h`, which Redux turns into a call to a Lua handler. No breakpoint is
involved, so the debugger can stay off.

**Host to guest.** A port that needs a function that is still MIPS can't run the emulator from inside the
emulator: the handler is in the middle of an instruction. So each port runs on its own stack. Calling guest code
switches off that stack, the handler returns having pointed the CPU at the callee, and the main loop runs it like any
code, with interrupts and vertical blanks. The callee returns into a second stub, whose trap switches back to the port.
A ported function reached from inside that callee is another trap, so the nesting goes as deep as it likes. Waiting
ports are found by stack pointer, so threads and interrupts can finish in any order.

Checked by sending functions that are still MIPS through the host and back: three nested ones, and the library's `VSync`, which spent
3499 vertical blanks waiting inside a call from the host. In both cases, with the ports in place, seven screenshots spread over 3500 frames of play
come out identical to the unmodified game's on the interpreter. With a port broken on purpose they all differ. On the recompiler the session runs to its end as well, but
its timing is its own, so there is nothing to compare the pictures with yet.

What this costs: a save state taken while a port is waiting on guest code loses the port's stack, and a guest `longjmp`
past a waiting port leaks it. Host code takes no guest time. For most functions
nobody can tell; one that takes several frames makes the game run ahead, and comparing pictures stops working until its time is paid for.
The unpacker at 80133790 is the first of those, see `LEDGER.md`.

**Port to port.** A port that needs a function already ported calls it directly in C++ and the guest hears nothing of it. In a differential
test the original side still runs MIPS all the way down, so a function's test also covers what its port shares with its callees.

**Differential tests.** `lua/capture.lua` replays a scripted session and, at the entry of one function, keeps the registers,
RAM and scratchpad of a selection of its calls. `lua/difftest.lua` loads each state twice in a machine that runs nothing else,
lets the original run through `PCSX.callGuest`, lets the port run, and compares the return value and all of
memory. Each port comes with a second version that is wrong on purpose; a test that passes it proves nothing.

**Coverage.** A pass only speaks for the states it ran on. The capture follows every call of the session instruction by
instruction and lists the branch edges taken; the ledger gives how many of the function's edges that is, and the states
kept include one for each edge seen.

**Scoring.** The ports are written by a language model, and how often its reading of the code is wrong is half the
point. For each function the claim (signature, structures, behaviour, side effects) and the port are written from the
disassembly and committed before any test of it is run. `LEDGER.md` has one row per function with the result of
the first try, whatever it was. The order the functions are taken in is fixed by `SELECTION.md`.

**The rest of the machine.** `PCSX.callGuest` runs the CPU and nothing else. The tester goes through a few instructions of its own that keep the
registers of the GTE, so those are compared too. What starts a DMA and waits for it runs through `PCSX.runSlice` instead, a slice at
a time, and in between the tester marks the DMAs done that should be. Of what ends up in the hardware only a little is compared: where the
last DMA to the GPU came from, and the main volume.

**Waiting.** Most of what runs for longer than a frame waits in a loop that switches to another task, which comes back in the next frame. In play a port does the same, and its stack waits on the host. In the tester that switch returns at once, in both arms, and memory
is compared at every one, so a port has to do the right thing in the right frame. A test can say what the other tasks do in the meantime. What is a task itself ends for good with another call, and in the tester
that is where it is over; a port returns there, which in play comes to the same, since the library has a task return to that call.

**The disc drive.** The library's calls to the drive are answered by the tester, at once, from the image of the disc, and what the drive was told is compared. How long a drive takes doesn't show. A test asks for this, and a captured state that doesn't come to an end without it gets it by itself.

**Interrupts.** None comes in the tester. The one that matters to the game's own code is the decoder's, when a slice of a movie is ready, and for that the tester calls the game's function itself, on a stack of its own, when the DMA would be over. A test can also ask that waiting for the screen counts as a frame, like switching tasks does.

**Open piece.** Everything else an interrupt does isn't tested where it happens. A guest call that keeps the whole machine going would settle that,
and it is kept aside for somebody who wants a way into the project.

Nothing from the disc is in this repository: no code, no listings, no assets, no captured memory. The tools read your own copy.
