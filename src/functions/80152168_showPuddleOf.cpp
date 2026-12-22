#include "effects.h"
#include "registry.h"

// 80152168  void showPuddleOf(const s16* width, const s32* place)
//
// What runs out of a part that was cut off (cutOff, 8013c3f4h): a square on the floor under it, as wide to each side as the halfword at the first address says, in every frame anew. It is over when that isn't above zero, or when the room is left. The place is the lower halves of the words at +0 and +8 of the second, for x and z, at height 0.
// Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h), like showPool (8014e760h), and isn't counted among the effects. It waits while bit 7 of the word at +0ae8h of the scene is set.
// The picture is 32 by 32 texels from (32, 224) on in page 74, with palette 32193, in the usual brightness. A textured quadrilateral that blends, 40 bytes for each frame buffer, on its own stack. It goes into the entry a quarter of the largest depth of its corners and 12 of the ordering table, when that depth is above zero.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 behind>
void show(u32 width, u32 place) {
    const Stack stack(168);
    const u32 quads = stack.address(), corners = quads + 80, rest = quads + 112;
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 quad = quads + buffer * 40;
        setBlended(quad, 9, 44);
        write<u16>(quad + 22, 74);
        write<u16>(quad + 14, 32193);
        setTexels(quad, 8, 32, 224, 63, 255);
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 128);
    }
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80)) {
            useView();
            const s16 half = read<s16>(width);
            if (half <= 0) return;
            for (s32 i = 0; i < 4; i++) setPoint(corners + i * 8, read<u16>(place) + (i & 1 ? half : -half), 0, read<u16>(place + 8) + (i & 2 ? half : -half));
            const u32 quad = quads + frameBuffer() * 40;
            s32 depth = 0;
            for (s32 i = 0; i < 4; i++) {
                const s32 at = library::projectPoint(corners + i * 8, quad + 8 + i * 8, rest, rest);
                if (!i || at > depth) depth = at;
            }
            if (depth > 0) library::addPrim(tableEntry((depth >> 2) + behind), quad);
        }
        library::nextCall();
    }
}

void showPuddleOf(u32 width, u32 place) { show<12>(width, place); }

// Another entry of the ordering table.
void showPuddleOfBroken(u32 width, u32 place) { show<11>(width, place); }

}  // namespace

PORT(0x80152168, showPuddleOf, showPuddleOfBroken)
