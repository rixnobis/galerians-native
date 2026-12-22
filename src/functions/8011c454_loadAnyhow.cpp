#include "ported.h"
#include "registry.h"

// 8011c454  u32 loadAnyhow(Archive* archive, u32 number, void* to)
//
// Reads a file out of an archive and waits for it, in the way that is right at the moment: with loadFile (8011c1a4h), which keeps everything waiting, when hasTasks is zero, and otherwise with loadMeanwhile (8011c2a4h), which lets the other tasks go on.
//
// 80126ce0  s32 hasTasks()
//
// Returns the word at 801912fch. That it means whether the game runs in tasks yet is a guess, from this function.
//
// Side effects: those of the one it calls. Returns what that one returns.

using namespace game;

namespace {

s32 hasTasks() { return read<s32>(0x801912fc); }

// Reads the low halfword.
s32 hasTasksBroken() { return read<s16>(0x801912fc); }

template <s32 more>
u32 load(u32 archive, u32 number, u32 to) {
    return hasTasks() ? loadMeanwhile(archive, number + more, to) : loadFile(archive, number + more, to);
}

}  // namespace

u32 game::loadAnyhow(u32 archive, u32 number, u32 to) { return load<0>(archive, number, to); }

namespace {

// Loads the file after it.
u32 loadAnyhowBroken(u32 archive, u32 number, u32 to) { return load<1>(archive, number, to); }

}  // namespace

PORT(0x80126ce0, hasTasks, hasTasksBroken)
PORT(0x8011c454, loadAnyhow, loadAnyhowBroken)
