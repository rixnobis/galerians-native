#include "ported.h"
#include "registry.h"

// 8018ffa8  void tryAgain(u8 how)
//
// What is called when CdlNop is through, which commandDone (8018feach) sends after an error: nextCommand (8018f9a4h) sends the one that failed again, whether that went well, 2, or not, 5. With anything else nothing.
//
// Side effects: those of that. Returns nothing.

using namespace game;

namespace {

template <u8 bad>
void go(u8 how) {
    if (how == 2 || how == bad) call(0x8018f9a4);
}

void tryAgain(u8 how) { go<5>(how); }

// Not after another error.
void tryAgainBroken(u8 how) { go<2>(how); }

}  // namespace

PORT(0x8018ffa8, tryAgain, tryAgainBroken)
