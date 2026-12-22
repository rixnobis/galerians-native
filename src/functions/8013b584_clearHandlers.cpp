#include "ported.h"
#include "registry.h"

// 8013b584  void clearHandlers()
//
// For each of the four actors zeroes the address of its handler, the word at +187ch that setHandler (8013b7b4h) sets, and the word for it in the array at 801c1768h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void clear() {
    for (s32 i = 0; i < count; i++) {
        write<u32>((c_actors + i).address() + 0x187c, 0);
        write<u32>(0x801c1768 + i * 4, 0);
    }
}

}  // namespace

void game::clearHandlers() { clear<4>(); }

namespace {

// Misses the last one.
void clearHandlersBroken() { clear<3>(); }

}  // namespace

PORT(0x8013b584, clearHandlers, clearHandlersBroken)
