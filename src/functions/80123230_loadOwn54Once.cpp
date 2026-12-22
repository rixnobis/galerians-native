#include "boot.h"
#include "registry.h"

// 80123230  s32 loadOwn54Once()
//
// loadPlayersOwn54 (8014017ch), and the halfword at 80191274h becomes 1. Returns 1.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <u16 mark>
s32 load() {
    loadPlayersOwn54();
    write<u16>(0x80191274, mark);
    return 1;
}

s32 loadOwn54Once() { return load<1>(); }

// Another mark.
s32 loadOwn54OnceBroken() { return load<2>(); }

}  // namespace

PORT(0x80123230, loadOwn54Once, loadOwn54OnceBroken)
