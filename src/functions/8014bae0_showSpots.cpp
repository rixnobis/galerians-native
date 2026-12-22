#include "effects.h"
#include "registry.h"

// 8014bae0  void showSpots(s32 which)
//
// An effect (see effects.h): spots of blood, I think, that appear on the floor around an actor, by its number, one after another, up to 42.
// Each has a point, whose y is how many frames are left before it appears, from -32 to 31 by rand. When it gets to zero the spot gets a place, from 300 below to 299 above the actor's +400h for x and +408h for z, by rand, and is there from the next frame on. One that starts below zero would have to go all the way around, so about half never come, and one that starts with zero is there at once and has no
// place yet: what is on the stack.
// It has a brightness that starts at 128, goes down by 1 each frame, and is over at 13; what is above 64 counts as 64. It is a square of 144 flat on the floor, with the texels from (0, 40) to (11, 51) of page 10 with palette 32204, a textured quadrilateral that blends, 40 bytes, for each frame buffer, on its own stack. It goes into the entry a quarter of the largest depth of its corners
// and 12 of the ordering table, when that is above zero.
// Nothing goes on while bit 22 of the actor's flags is set, or while the screen is darker than 9, by inputMode (8011ce38h).
// It is over when 41 are, which those that never come see to that it isn't, so it lasts until the room is left.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 half>
void show(s32 which) {
    const Stack stack(3864);
    const u32 quads = stack.address(), points = quads + 3360, corners = quads + 3784, rest = quads + 3816;
    const Actor actor = c_actors[which];
    for (s32 i = 0; i < 42; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 1680 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 10);
            write<u16>(quad + 14, 32204);
        }
    }
    s16 brightness[42];
    for (s32 i = 0; i < 42; i++) {
        write<u16>(points + i * 8 + 2, library::rand() % 64 - 32);
        brightness[i] = 128;
    }
    runEffect([&] {
        if (actor.flags() & 0x400000 || inputMode() < 9) return true;
        s32 over = 0;
        useView();
        for (s32 i = 0; i < 42; i++) {
            const u32 point = points + i * 8;
            if (const u16 left = read<u16>(point + 2)) {
                write<u16>(point + 2, left - 1);
                if (left != 1) continue;
                write<u16>(point, read<u16>(actor.base + 0x400) - 300 + library::rand() % 600);
                write<u16>(point + 4, read<u16>(actor.base + 0x408) - 300 + library::rand() % 600);
                continue;
            }
            if (brightness[i] < 14) {
                over++;
                continue;
            }
            brightness[i]--;
            const u32 quad = quads + frameBuffer() * 1680 + i * 40;
            setTexels(quad, 8, 0, 40, 11, 51);
            for (s32 k = 4; k < 7; k++) write<u8>(quad + k, brightness[i] > 64 ? 64 : brightness[i]);
            for (s32 k = 0; k < 4; k++) {
                setPoint(corners + k * 8, read<u16>(point) + (k & 1 ? half : -half), read<u16>(point + 2), read<u16>(point + 4) + (k & 2 ? half : -half));
            }
            s32 depth = 0;
            for (s32 k = 0; k < 4; k++) {
                const s32 at = library::projectPoint(corners + k * 8, quad + 8 + k * 8, rest, rest);
                if (!k || at > depth) depth = at;
            }
            if (depth > 0 && areShown()) library::addPrim(tableEntry((depth >> 2) + 12), quad);
        }
        return over < 41;
    });
}

void showSpots(s32 which) { show<72>(which); }

// Makes them smaller.
void showSpotsBroken(s32 which) { show<71>(which); }

}  // namespace

PORT(0x8014bae0, showSpots, showSpotsBroken)
