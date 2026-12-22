#include "ported.h"
#include "registry.h"

// 80131158  void playSound4()
//
// Plays one fixed sound of the bank the word at 801bfa2ch points at, with playNote (8012fe14h): tone 0, program 4, key 64, volume 80 on both sides, the next voice of the ring.
// One of the sounds of the menus, going by the callers.
//
// Side effects: those of playNote. No caller uses what it returns, the voice.

using namespace game;

namespace {

}  // namespace

void game::playSound4() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 4, 64, 80, 80, -1); }

namespace {

// Another program.
void playSound4Broken() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 3, 64, 80, 80, -1); }

}  // namespace

PORT(0x80131158, playSound4, playSound4Broken)
