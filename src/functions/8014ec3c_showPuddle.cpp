#include "effects.h"
#include "registry.h"

// 8014ec3c  void showPuddle(s32 how, const Place* place)
//
// Something that splashes on the floor and stays until the room is left. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h), like showPool (8014e760h), and isn't counted among the effects.
// Bits 3 and 4 of the first argument are the number of an actor. The place is the words at +0 and +8 of the second, for x and z, at height 0.
// It goes through four pictures of 32 by 32 texels, in a row from (96, 24) on in page 10 with palette 32206, a new one every frame, and half the side of the square is 200 at first and 8 more with each. The last one stays.
// Nothing goes on while bit 7 of the word at +0ae8h of the scene is set, while bit 22 of the flags of that actor is, or while the screen is darker than 9, by inputMode (8011ce38h).
// A textured quadrilateral that blends, 40 bytes for each frame buffer, on its own stack, with (64, 64, 64) for its colour. It goes into the entry a quarter of the largest depth of its corners and 12 of the ordering table, when that depth is above zero.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 last>
void show(s32 how, u32 place) {
    const Stack stack(168);
    const u32 quads = stack.address(), middle = quads + 80, corners = quads + 88, rest = quads + 120;
    const Actor actor = c_actors[how >> 3 & 3];
    setPoint(middle, read<u16>(place), 0, read<u16>(place + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 quad = quads + buffer * 40;
        setBlended(quad, 9, 44);
        write<u16>(quad + 22, 10);
        write<u16>(quad + 14, 32206);
    }
    s32 picture = 0;
    const auto draw = [&] {
        useView();
        const u32 quad = quads + frameBuffer() * 40;
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 64);
        setTexels(quad, 8, picture * 32 + 96, 24, picture * 32 + 127, 55);
        const s32 half = picture * 8 + 200;
        for (s32 i = 0; i < 4; i++) {
            setPoint(corners + i * 8, read<u16>(middle) + (i & 1 ? half : -half), read<u16>(middle + 2), read<u16>(middle + 4) + (i & 2 ? half : -half));
        }
        s32 depth = 0;
        for (s32 i = 0; i < 4; i++) {
            const s32 at = library::projectPoint(corners + i * 8, quad + 8 + i * 8, rest, rest);
            if (!i || at > depth) depth = at;
        }
        if (depth > 0) library::addPrim(tableEntry((depth >> 2) + 12), quad);
        if (picture < last) picture++;
    };
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80) && !(actor.flags() & 0x400000) && inputMode() >= 9) draw();
        library::nextCall();
    }
}

void showPuddle(s32 how, u32 place) { show<3>(how, place); }

// One picture less.
void showPuddleBroken(s32 how, u32 place) { show<2>(how, place); }

}  // namespace

PORT(0x8014ec3c, showPuddle, showPuddleBroken)
