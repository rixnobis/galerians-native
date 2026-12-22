#include "effects.h"
#include "registry.h"

// 8014e318  void showStain(s32 how, const Place* place)
//
// Something that spreads on the floor, blood by its use, and stays until the room is left. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h).
// The low three bits of the first argument are its size, and the two after them the number of an actor. With size 1 it is under that actor's point 31 (pointOfBody, 8014c58ch) and one of the first two pictures, and else at the place given, the halfwords at +0 and +8 for x and z, at height 0, and one of six, both by rand.
// The pictures are 32 by 32 texels in a row from (0, 192) on in page 10, with palette 32195. There is a textured quadrilateral that blends for each frame buffer, 40 bytes each, on its own stack.
// Nothing is drawn while bit 7 of the word at +0ae8h of the scene is set (see effects.h), while bit 22 of the flags of that actor is, or while the screen is darker than 9, by inputMode (8011ce38h). In every frame it is drawn a number that starts at 256 goes down by 4, until it is zero, and half the side of the square is 512 less twice that, times the size, divided by 5. The square lies
// flat, in the view's coordinates, and goes into the entry a quarter of its largest depth and 12 of the ordering table, when that depth is above zero.
// It doesn't count itself among the effects.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 speed>
void show(s32 how, u32 place) {
    const Stack stack(176);
    const u32 quads = stack.address(), middle = quads + 80, corners = quads + 88, rest = quads + 120;
    const s32 size = how & 7;
    const Actor actor = c_actors[how >> 3 & 3];
    s32 picture;
    if (size == 1) {
        pointOfBody(Ptr<Actor>(actor.base), 31, Ptr<u16>(middle));
        picture = library::rand() % 2;
    } else {
        setPoint(middle, read<u16>(place), 0, read<u16>(place + 8));
        picture = library::rand() % 6;
    }
    const u8 column = picture * 32;
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 quad = quads + buffer * 40;
        setBlended(quad, 9, 44);
        write<u16>(quad + 22, 10);
        write<u16>(quad + 14, 32195);
        setTexels(quad, 8, column, 192, column + 31, 223);
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 128);
    }
    s32 left = 256;
    const auto draw = [&] {
        useView();
        if (left > 0) {
            left -= speed;
            const s32 half = (512 - left * 2) * size / 5;
            for (s32 i = 0; i < 4; i++) {
                setPoint(corners + i * 8, read<u16>(middle) + (i & 1 ? half : -half), read<u16>(middle + 2), read<u16>(middle + 4) + (i & 2 ? half : -half));
            }
        }
        s32 depth = 0;
        for (s32 i = 0; i < 4; i++) {
            const s32 at = library::projectPoint(corners + i * 8, quads + frameBuffer() * 40 + 8 + i * 8, rest, rest);
            if (!i || at > depth) depth = at;
        }
        if (depth > 0) library::addPrim(tableEntry((depth >> 2) + 12), quads + frameBuffer() * 40);
    };
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80) && !(actor.flags() & 0x400000) && inputMode() >= 9) draw();
        library::nextCall();
    }
}

void showStain(s32 how, u32 place) { show<4>(how, place); }

// Spreads faster.
void showStainBroken(s32 how, u32 place) { show<5>(how, place); }

}  // namespace

PORT(0x8014e318, showStain, showStainBroken)
