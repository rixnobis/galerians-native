#include "ported.h"
#include "registry.h"

// 80165488  void prepareStreams()
//
// Calls the library's 80190594h with 0: it gets ready what plays pieces of sound from the disc.
//
// Side effects: that one's. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 how>
void ready() { call(0x80190594, how); }

}  // namespace

void game::prepareStreams() { ready<0>(); }

namespace {

// Another way.
void prepareStreamsBroken() { ready<1>(); }

}  // namespace

PORT(0x80165488, prepareStreams, prepareStreamsBroken)
