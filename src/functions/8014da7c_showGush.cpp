#include "effects.h"
#include "registry.h"

// 8014da7c  void showGush(s32 which, const Matrix* matrix)
//
// An effect like those in effects.h: up to 40 drops that keep coming out of a part of an actor, by its number, of which the lower two bits count. That is blood, I think. The part's matrix is read again for each drop: it begins at the translation and 120 along the second column.
// While it goes on the halfword at 8019322ch is 1, set at the end of every frame, and it is zero when it is over. That is when the room is left or bit 15 of the actor's flags is set, both looked at before each frame, or when a number that starts at 256 and goes down by 2 each frame, unless bit 10 of the word at +0ae8h of the scene is set, gets to zero. A quarter of that number is the last of the drops
// that still move and are drawn.
// Nothing goes on while bit 7 of that word is set, or the highest bit of the actor's flags, or while the screen is darker than 9, by inputMode (8011ce38h).
// A drop has a life of 256, which goes down by 16 a frame and is zero at once when it gets under the floor, and then it begins again: with one of four pictures, by rand, and a speed that is by rand from -24 to 24 in each direction and the second column divided by 128. At the very beginning they all start together, with -32 to 32 and nothing of the matrix. It moves by the speed, that for y goes down by 12, and it is
// drawn as a square whose side is 48 times the screen's distance divided by the depth, with its middle at the point.
// The pictures are 32 by 32 texels in a row from (128, 224) on in page 42, with palette 32195, and (32, 32, 32) for the colour. A drop has a textured quadrilateral that blends, 40 bytes, for each frame buffer, on its own stack, and goes into the entry a quarter of its depth and 12 of the ordering table, when that depth is above zero.
//
// Side effects: those, and the count of the effects. Returns nothing.

using namespace game;

namespace {

template <s16 gravity>
void show(s32 which, u32 matrix) {
    const Ref<u16> goesOn{0x8019322c};
    const Stack stack(4000);
    const u32 quads = stack.address(), points = quads + 3200, onScreen = quads + 3920, rest = quads + 3928;
    const Actor actor = c_actors[which & 3];
    s16 speed[40][3], life[40];
    const auto start = [&](s32 i, s32 range, bool along) {
        const u8 column = library::rand() % 4 * 32 + 128;
        for (s32 buffer = 0; buffer < 2; buffer++) setTexels(quads + buffer * 1600 + i * 40, 8, column, 224, column + 31, 255);
        const auto direction = [&](s32 k) { return read<s16>(matrix + 2 + k * 6); };
        for (s32 k = 0; k < 3; k++) write<u16>(points + i * 8 + k * 2, read<u16>(matrix + 20 + k * 4) + direction(k) * 120 / 4096);
        for (s32 k = 0; k < 3; k++) speed[i][k] = library::rand() % (range * 2 + 1) - range + (along ? direction(k) >> 7 : 0);
        life[i] = 256;
    };
    for (s32 i = 0; i < 40; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 1600 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 42);
            write<u16>(quad + 14, 32195);
        }
        start(i, 32, false);
    }
    s32 left = 256;
    const auto draw = [&] {
        useView();
        const s32 size = library::screenDistance() * 48;
        for (s32 i = 0; i < 40 && i <= left >> 2; i++) {
            const u32 point = points + i * 8, quad = quads + frameBuffer() * 1600 + i * 40;
            if (life[i] <= 0) start(i, 24, true);
            for (s32 k = 0; k < 3; k++) write<u16>(point + k * 2, read<u16>(point + k * 2) + speed[i][k]);
            speed[i][1] -= gravity;
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth > 0) {
                const u16 x = read<u16>(onScreen) - size / 2 / depth, y = read<u16>(onScreen + 2) - size / 2 / depth;
                setCorners(quad, 8, x, y, x + size / depth, y + size / depth);
                for (s32 k = 4; k < 7; k++) write<u8>(quad + k, 32);
                if (areShown()) library::addPrim(tableEntry((depth >> 2) + 12), quad);
            }
            life[i] = read<s16>(point + 2) < 0 ? 0 : life[i] - 16;
        }
    };
    while (!(effectFlags() & 4) && !(actor.flags() & 0x8000)) {
        if (!(effectFlags() & 0x80) && s32(actor.flags()) >= 0 && inputMode() >= 9) {
            if (!(effectFlags() & 0x400)) left -= 2;
            if (left <= 0) break;
            draw();
        }
        write<u16>(goesOn.address(), 1);
        library::nextFrame();
    }
    write<u16>(goesOn.address(), 0);
    endEffect();
}

void showGush(s32 which, u32 matrix) { show<12>(which, matrix); }

// Has them fall more slowly.
void showGushBroken(s32 which, u32 matrix) { show<11>(which, matrix); }

}  // namespace

PORT(0x8014da7c, showGush, showGushBroken)
