# galerians-native

A PlayStation game, rewritten one function at a time while it keeps running.

The original runs inside the [PCSX-Redux](https://github.com/pcsx-redux/pcsx-redux) emulator. Its MIPS functions are
replaced, one by one, with C++ that runs in the emulator's own process and works on the game's own memory in place.
At every step the whole game still plays; the share of it that is still the original machine code only goes down.

Nothing from the game is in this repository: no code, no disassembly, no assets, no captured memory. Everything here
reads a copy you supply.

## Why

Two reasons.

A playable target the whole way through is a better showcase than a decompilation that only builds at the end: you watch the old code shrink.

And every function here is written by a language model reading the disassembly, so this is also a measurement of how
often that reading is wrong. The rule is strict: for each function the description of what it does and the C++ that
replaces it are both written and committed from the disassembly alone, and only then is it run against the original.
The first result is recorded whatever it is, in [`LEDGER.md`](LEDGER.md). A failed row is never dropped or rewritten.

## Where it stands

All of the game's own code has a port: 75638 instructions in 759 functions. So has the layer between it and Sony's libraries, with memory, pads, matrices, light, shapes, files and sound from the disc: 10975 instructions in 214 functions, with a ledger of its own, [`LAYER.md`](LAYER.md).
The game starts from power-on and plays with none of that code run by the emulated machine (`GAL_INSTALL=boot`). What is still original are the Sony libraries, what changes from one task to the next, some code that comes from the disc for a room or for the memory card, and all of the data.

At the first test 647 of the 662 rows of the game passed, and 179 of the 180 of the layer.

## How it fits together

- The ports build into one shared library. A small Lua script loads it; the emulator itself is unmodified.
- The first two instructions of a ported function become a jump to a stub that hands control to the library. No
  debugger, no breakpoints.
- A port that still needs a function that hasn't been rewritten yet calls back into the game, and the emulator runs
  that code, interrupts and all, before returning to the port. So the two sides can call each other to any
  depth.
- Each port is tested against the original from states captured during real play, comparing the return value and all
  of memory. Each one ships with a deliberately broken twin; a test that passes the twin is not a test.

[`DESIGN.md`](DESIGN.md) is the long version. [`SELECTION.md`](SELECTION.md) is the rule for which function is next.

## Building and running

Needs a C++20 compiler and a `mipsel-none-elf` toolchain for the game side, and a PCSX-Redux build with the
`PCSX.callGuest` and `PCSX.execSlots` scripting hooks.

    make

clangd works without setting anything up, `compile_flags.txt` has the flags.

The tools under `tools/` take the path to your own copy of the game and of the emulator; none of them is in here.
