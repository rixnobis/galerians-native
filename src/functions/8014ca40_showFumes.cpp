#include "effects.h"
#include "registry.h"

// 8014ca40  void showFumes(unused, const Actor* actor)
//
// An effect (see effects.h): up to 42 puffs that rise from an actor who burns, smoke, I think, for as long as the halfword at +1786h of the actor isn't zero, one of which it takes away each frame itself, unless bit 10 of the word at +0ae8h of the scene is set. In the last 16 frames a brightness that starts at 256 goes down by 16 after each, and when that isn't above zero it is over, too.
// A puff starts at one of the 31 points of the actor, by rand (pointOfBody, 8014c58ch), with one of two pictures, by rand. It has an age, which starts at 0 and gets from 0 to 2 more each frame, by rand, and at 17 or more it starts anew. It rises by half its age each frame.
// It is a square whose side is 48 times the screen's distance divided by the depth, with its middle at the point. How bright it is goes up with its age to 8 and down again to 0 at 16: that, times 8, times the brightness, divided by 256.
// The pictures are 32 by 32 texels in a row from (192, 192) on in page 42, with palette 32193, the ones of showSmoke (8014ff18h). It is a textured quadrilateral that blends, 40 bytes, for each frame buffer, on its own stack, and goes into the entry a quarter of its depth and 6 of the ordering table, but only when the depth is above zero and that is 12 or more.
// Nothing goes on while the highest bit of the actor's flags is set.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 oldest>
void show(u32 base) {
    const Stack stack(3848);
    const u32 quads = stack.address(), points = quads + 3360, onScreen = quads + 3784, rest = quads + 3792;
    const Actor actor{{base}};
    const Ref<s16> left{base + 0x1786};
    s16 age[42];
    const auto start = [&](s32 i) {
        const u8 column = library::rand() % 2 * 32 + 192;
        for (s32 buffer = 0; buffer < 2; buffer++) setTexels(quads + buffer * 1680 + i * 40, 8, column, 192, column + 31, 223);
        pointOfBody(Ptr<Actor>(base), library::rand() % 31, Ptr<u16>(points + i * 8));
        age[i] = 0;
    };
    for (s32 i = 0; i < 42; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 1680 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 42);
            write<u16>(quad + 14, 32193);
        }
        start(i);
    }
    s32 brightness = 256;
    runEffect([&] {
        if (s32(actor.flags()) < 0) return true;
        if (!left) return false;
        if (!(effectFlags() & 0x400)) write<u16>(left.address(), left - 1);
        useView();
        const s32 size = library::screenDistance() * 48;
        for (s32 i = 0; i < 42; i++) {
            const u32 point = points + i * 8, quad = quads + frameBuffer() * 1680 + i * 40;
            if (age[i] > oldest) start(i);
            write<u16>(point + 2, read<u16>(point + 2) + age[i] / 2);
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth > 0) {
                const u16 x = read<u16>(onScreen) - size / 2 / depth, y = read<u16>(onScreen + 2) - size / 2 / depth;
                setCorners(quad, 8, x, y, x + size / depth, y + size / depth);
                const u8 shade = brightness * 8 * (age[i] >= 8 ? 16 - age[i] : age[i]) / 256;
                for (s32 k = 4; k < 7; k++) write<u8>(quad + k, shade);
                const s32 entry = (depth >> 2) + 6;
                if (entry >= 12) library::addPrim(tableEntry(entry), quad);
            }
            age[i] += library::rand() % 3;
        }
        if (left >= 16) return true;
        brightness -= 16;
        return brightness > 0;
    });
}

void showFumes(u32, u32 actor) { show<16>(actor); }

// Starts them anew too early.
void showFumesBroken(u32, u32 actor) { show<14>(actor); }

}  // namespace

PORT(0x8014ca40, showFumes, showFumesBroken)
