#include "ported.h"
#include "registry.h"

// 8012c3b8  void queueDimming(u32* entry)
//
// Makes what is on the screen darker: a quadrilateral over all of it, (0, 0) to (320, 240), 36 bytes from allocateFromEnd (8012b784h), with a colour at each corner (8017d3a0h), which are all (110, 90, 90), and blended. It goes in front of what hangs from the entry of the ordering table, and in front of it a primitive of 8 bytes that
// sets the drawing mode, e1000040h, so blending mode 2, which takes the colour away from what is there.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 red>
void queue(u32 entry) {
    const u32 quad = allocateFromEnd(36);
    library::setShadedQuad(quad);
    library::setSemiTrans(quad, 1);
    for (u32 corner = 0; corner < 4; corner++) {
        const u32 at = quad + 4 + corner * 8;
        write<u8>(at, red);
        write<u8>(at + 1, 90);
        write<u8>(at + 2, 90);
        write<u16>(at + 4, corner & 1 ? 320 : 0);
        write<u16>(at + 6, corner & 2 ? 240 : 0);
    }
    link(quad, entry);
    const u32 mode = allocateFromEnd(8);
    write<u8>(mode + 3, 1);
    write<u32>(mode + 4, 0xe1000040);
    link(mode, entry);
}

}  // namespace

void game::queueDimming(u32 entry) { queue<110>(entry); }

namespace {

// The same grey for all three.
void queueDimmingBroken(u32 entry) { queue<90>(entry); }

}  // namespace

PORT(0x8012c3b8, queueDimming, queueDimmingBroken)
