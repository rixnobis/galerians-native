#include "ported.h"
#include "registry.h"

// 8013119c  void playSound5()
//
// Plays one fixed sound like playSound4 (80131158h): from the bank the word at 801bfa2ch points at, tone 0, program 5, key 64, volume 80 on both sides, the next voice of the ring.
//
// Side effects: those of playNote (8012fe14h). No caller uses what it returns, the voice.

using namespace game;

namespace {

}  // namespace

void game::playSound5() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 5, 64, 80, 80, -1); }

namespace {

// Another program.
void playSound5Broken() { playNote(Ptr<Bank>(read<u32>(0x801bfa2c)), 0, 4, 64, 80, 80, -1); }

}  // namespace

PORT(0x8013119c, playSound5, playSound5Broken)
