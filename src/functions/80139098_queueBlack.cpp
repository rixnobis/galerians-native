#include "projector.h"
#include "projector.h"
#include "registry.h"

// 80139098  void queueBlack(s32 entry, s32 how)
//
// Hangs the black screen of the projector (see projector.h) for this frame in an entry of the ordering table, with AddPrim, when the second argument is 2, and does nothing otherwise.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 wanted>
void queue(s32 entry, s32 how) {
    if (how != wanted) return;
    library::addPrim(drawnBuffer().table() + entry * 4, (c_projector.black() + frameBuffer() * 24).address());
}

}  // namespace

void game::queueBlack(s32 entry, s32 how) { queue<2>(entry, how); }

namespace {

void queueBlackBroken(s32 entry, s32 how) { queue<1>(entry, how); }

}  // namespace

PORT(0x80139098, queueBlack, queueBlackBroken)
