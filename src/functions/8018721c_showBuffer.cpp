#include "ported.h"
#include "registry.h"

// 8018721c  void showBuffer()
//
// Shows what was drawn last and has the next picture drawn. What it needs for a buffer is where the word at 801eb578h points: 92 bytes with how to draw, 20 bytes with how to show, and at +112 the address of the ordering table. PutDispEnv (8017954ch) gets the second, PutDrawEnv (80179380h) the first, and DrawOTag (80179310h) the last entry of the table, 18380 bytes behind its beginning.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 last>
void show() {
    const Ref<u32> buffer(0x801eb578);
    call(0x8017954c, buffer + 92);
    call(0x80179380, u32(buffer));
    call(0x80179310, read<u32>(buffer + 112) + last);
}

void showBuffer() { show<18380>(); }

// Without the last entry.
void showBufferBroken() { show<18376>(); }

}  // namespace

PORT(0x8018721c, showBuffer, showBufferBroken)
