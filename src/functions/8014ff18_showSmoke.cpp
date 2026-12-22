#include "effects.h"
#include "registry.h"

// 8014ff18  void showSmoke(unused, const Actor* actor)
//
// An effect (see effects.h): eight puffs that come out of an actor's point 31 (pointOfBody, 8014c58ch) one after another and rise, steam or smoke, I think, again and again until the room is left.
// They have one brightness, which starts at 256 and goes down by 8 each frame before anything is drawn. When it is at zero or less nothing is for 27 frames, and then it all begins again.
// Each has a count of frames until it comes, its number at the beginning. In the frame in which it is zero the puff gets its place, one of two pictures, by rand, and its speed, the third column of the matrix at +3ech of the actor times the brightness less 184, divided by 4096. From then on it moves by an eighth of its speed. When it can be seen, with a depth above zero, it is drawn, and then x and z
// of the speed get an eighth less and y gets 2 more.
// It is a square, larger the later it is and the lower its number i: with d what is missing from 256, the side is d/32 + 28 - i, and the corner is d/64 + 14 - i/2 up and to the left of the point, both times the screen's distance divided by the depth.
// The pictures are 32 by 32 texels in a row from (192, 192) on in page 42, with palette 32193, and a quarter of the brightness for the colour. It is a textured quadrilateral that blends, 40 bytes, for each frame buffer, on its own stack, and goes into the entry a quarter of its depth and 12 of the ordering table.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 rises>
void show(u32 base) {
    const Stack stack(856);
    const u32 quads = stack.address(), points = quads + 640, onScreen = quads + 784, rest = quads + 792;
    s16 speed[8][3], left[8];
    for (s32 i = 0; i < 8; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 320 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 42);
            write<u16>(quad + 14, 32193);
        }
        left[i] = i;
    }
    s32 brightness = 256, pause = 26;
    runEffect([&] {
        brightness -= 8;
        if (brightness <= 0) {
            if (pause > 0) {
                pause--;
            } else {
                brightness = 256;
                pause = 26;
                for (s32 i = 0; i < 8; i++) left[i] = i;
            }
            return true;
        }
        useView();
        const s32 distance = library::screenDistance(), missing = 256 - brightness;
        for (s32 i = 0; i < 8; i++) {
            const u32 point = points + i * 8, quad = quads + frameBuffer() * 320 + i * 40;
            if (left[i] == 0) {
                pointOfBody(Ptr<Actor>(base), 31, Ptr<u16>(point));
                for (s32 k = 0; k < 3; k++) speed[i][k] = (brightness - 184) * read<s16>(base + 0x3f0 + k * 6) / 4096;
                const u8 column = library::rand() % 2 * 32 + 192;
                for (s32 buffer = 0; buffer < 2; buffer++) setTexels(quads + buffer * 320 + i * 40, 8, column, 192, column + 31, 223);
            }
            if (left[i] >= 0 && --left[i] >= 0) continue;
            for (s32 k = 0; k < 3; k++) write<u16>(point + k * 2, read<u16>(point + k * 2) + speed[i][k] / 8);
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth <= 0) continue;
            const s32 half = ((missing >> 6) + 14 - (i >> 1)) * distance / depth, size = ((missing >> 5) + 28 - i) * distance / depth;
            const u16 x = read<u16>(onScreen) - half, y = read<u16>(onScreen + 2) - half;
            setCorners(quad, 8, x, y, x + size, y + size);
            for (s32 k = 4; k < 7; k++) write<u8>(quad + k, brightness >> 2);
            library::addPrim(tableEntry((depth >> 2) + 12), quad);
            speed[i][0] -= speed[i][0] / 8;
            speed[i][1] += rises;
            speed[i][2] -= speed[i][2] / 8;
        }
        return true;
    });
}

void showSmoke(u32, u32 actor) { show<2>(actor); }

// Has it rise more slowly.
void showSmokeBroken(u32, u32 actor) { show<1>(actor); }

}  // namespace

PORT(0x8014ff18, showSmoke, showSmokeBroken)
