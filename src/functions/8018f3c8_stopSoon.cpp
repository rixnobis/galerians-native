#include "drive.h"
#include "registry.h"

// 8018f3c8  void stopSoon()
//
// While sound from the disc plays, the state at 801eb6c8h being 2, the word at 801acb7ch becomes 1: runSound (8018eed4h) ends it. Otherwise nothing.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 playing>
void stop() {
    if (read<u32>(drive::c_done) == playing) write<u32>(0x801acb7c, 1);
}

void stopSoon() { stop<2>(); }
void stopSoonBroken() { stop<3>(); }

}  // namespace

PORT(0x8018f3c8, stopSoon, stopSoonBroken)
