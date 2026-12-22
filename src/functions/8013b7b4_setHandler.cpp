#include "ported.h"
#include "registry.h"

// 8013b7b4  void setHandler(Thing* thing, u32 handler)
//
// Stores the address of a function to the word at thing+187ch: 0 stands for 8013b7ach, 1 for 8013b63ch, and anything else is stored as it is.
//
// Side effects: that word. Returns nothing.

using namespace game;

namespace {

constexpr u32 HANDLER_0 = 0x8013b7ac, HANDLER_1 = 0x8013b63c;

}  // namespace

void game::setHandler(Ptr<u8> thing, u32 handler) {
    write<u32>(thing.address() + 0x187c, handler == 0 ? HANDLER_0 : handler == 1 ? HANDLER_1 : handler);
}

namespace {

// Has the two swapped.
void setHandlerBroken(Ptr<u8> thing, u32 handler) {
    write<u32>(thing.address() + 0x187c, handler == 0 ? HANDLER_1 : handler == 1 ? HANDLER_0 : handler);
}

}  // namespace

PORT(0x8013b7b4, setHandler, setHandlerBroken)
