#include "drive.h"
#include "registry.h"

// 8018f814  void sendQuestion()
//
// Asks the drive how it is (see drive.h): any mode, -1, and command 15, CdlGetparam. runCommands (8018fc88h) gets 8018f854h and 8.
//
// 8018f854  void answered()
//
// What is called then: the word at 801acb68h becomes 0, no command is under way any more.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void answered() { write<u32>(0x801acb68, 0); }
void answeredBroken() { write<u32>(0x801acb68, 2); }

template <s32 tries>
void ask() {
    drive::setMode(-1);
    drive::add(15);
    drive::run(0x8018f854, tries);
}

void sendQuestion() { ask<8>(); }
void sendQuestionBroken() { ask<7>(); }

}  // namespace

PORT(0x8018f854, answered, answeredBroken)
PORT(0x8018f814, sendQuestion, sendQuestionBroken)
