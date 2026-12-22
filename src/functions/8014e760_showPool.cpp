#include "effects.h"
#include "registry.h"

// 8014e760  void showPool(s32 how, const Place* place)
//
// Something that spreads on the floor under an actor that is hurt (suffer, 8013f558h), blood by its use, and stays until the room is left. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h), like showStain (8014e318h), and like that it isn't counted among the effects.
// Bits 3 and 4 of the first argument are the number of an actor. When its lower three are zero it gets larger in the end, by 96, and else by 48. The place is the words at +0 and +8 of the second, for x and z, at height 0.
// It goes through ten pictures of 24 by 24 texels, in a row from (0, 0) on in page 10 with palette 32204, a new one every third frame, and then half the side of the square, which is 192, grows by 4 each frame until that is reached.
// Nothing goes on while bit 7 of the word at +0ae8h of the scene is set, while bit 22 of the flags of that actor is, or while the screen is darker than 9, by inputMode (8011ce38h).
// A textured quadrilateral that blends, 40 bytes for each frame buffer, on its own stack, with (64, 64, 64) for its colour. It goes into the entry a quarter of the largest depth of its corners and 12 of the ordering table, when that depth is above zero.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 frames>
void show(s32 how, u32 place) {
    const Stack stack(176);
    const u32 quads = stack.address(), middle = quads + 80, corners = quads + 88, rest = quads + 120;
    const s16 most = how & 7 ? 48 : 96;
    const Actor actor = c_actors[how >> 3 & 3];
    setPoint(middle, read<u16>(place), 0, read<u16>(place + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 quad = quads + buffer * 40;
        setBlended(quad, 9, 44);
        write<u16>(quad + 22, 10);
        write<u16>(quad + 14, 32204);
    }
    s32 picture = 0, shown = 0;
    s16 more = 0;
    const auto draw = [&] {
        useView();
        if (shown >= frames && picture < 9) {
            shown = 0;
            picture++;
        } else {
            if (more < most && picture >= 9) more += 4;
            shown++;
        }
        const u32 quad = quads + frameBuffer() * 40;
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 64);
        setTexels(quad, 8, picture * 24, 0, picture * 24 + 23, 23);
        const s32 half = more + 192;
        for (s32 i = 0; i < 4; i++) {
            setPoint(corners + i * 8, read<u16>(middle) + (i & 1 ? half : -half), read<u16>(middle + 2), read<u16>(middle + 4) + (i & 2 ? half : -half));
        }
        s32 depth = 0;
        for (s32 i = 0; i < 4; i++) {
            const s32 at = library::projectPoint(corners + i * 8, quad + 8 + i * 8, rest, rest);
            if (!i || at > depth) depth = at;
        }
        if (depth > 0) library::addPrim(tableEntry((depth >> 2) + 12), quad);
    };
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80) && !(actor.flags() & 0x400000) && inputMode() >= 9) draw();
        library::nextCall();
    }
}

void showPool(s32 how, u32 place) { show<2>(how, place); }

// Goes through the pictures more slowly.
void showPoolBroken(s32 how, u32 place) { show<3>(how, place); }

}  // namespace

PORT(0x8014e760, showPool, showPoolBroken)
