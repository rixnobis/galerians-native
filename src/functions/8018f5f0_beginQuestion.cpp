#include "drive.h"
#include "registry.h"

// 8018f5f0  void beginQuestion()
//
// The word at 801acb68h becomes 1, commands are under way, and sendQuestion (8018f814h) follows.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 how>
void begin() {
    drive::setBusy();
    call(how);
}

void beginQuestion() { begin<0x8018f814>(); }

// Pauses.
void beginQuestionBroken() { begin<0x8018f738>(); }

}  // namespace

PORT(0x8018f5f0, beginQuestion, beginQuestionBroken)
