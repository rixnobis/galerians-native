#include "ported.h"
#include "registry.h"

// 80129ab0  void runScript(u32 script, u32 what)
//
// Keeps its second argument in the word at 801afeb0h, starts the game's task 80129db4h in the first free slot with the first argument and the address of that word for its own, and keeps the
// slot in the halfword at 80191444h. Script is a guess, from the task being handed an address and a place to look something up.
//
// Side effects: the word, the halfword, the task. Returns nothing.

using namespace game;

namespace {

template <u32 place>
void run(u32 script, u32 what) {
    write<u32>(0x801afeb0, what);
    write<u16>(0x80191444, library::startTask(0x80129db4, 0, script, place));
}

void runScript(u32 script, u32 what) { run<0x801afeb0>(script, what); }

// Hands over the address of the word after it.
void runScriptBroken(u32 script, u32 what) { run<0x801afeb4>(script, what); }

}  // namespace

PORT(0x80129ab0, runScript, runScriptBroken)
