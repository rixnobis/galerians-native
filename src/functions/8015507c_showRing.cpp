#include "effects.h"
#include "registry.h"

// 8015507c  void showRing(s32 how, const Place* place)
//
// An effect (see effects.h): a grey ring that spreads over the floor from a place, the words at +0 and +8 for x and z, at height 0, for seven frames. The lower two bits of the first argument are the number of an actor, and nothing goes on while the highest bit of its flags is set; the rest is the size.
// A brightness that starts at 128 goes down by 16 each frame, before anything is drawn, and at zero it is over. A radius that starts at 0 gets an eighth of what it is short of 64 times the size.
// It is 36 shaded quadrilaterals of 36 bytes, with a SetDrawMode packet of 12 for each to have them add, all once for each frame buffer, on its own stack. The outer edge is at the radius and 96, half as bright as that number. The inner edge is from 64 to 95 further in, by rand for each corner, and black. Both are the corners of the quadrilaterals on either side.
// They go into the entry a quarter of the depth of the inner corner and 12 of the ordering table, whatever that depth is.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 width>
void show(s32 how, u32 place) {
    const Stack stack(3560);
    const u32 quads = stack.address(), modes = quads + 2592, middle = quads + 3456, point = quads + 3464, onScreen = quads + 3472, rest = quads + 3480;
    const s32 size = how >> 2;
    const Actor actor = c_actors[how & 3];
    setPoint(middle, read<u16>(place), 0, read<u16>(place + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 36; i++) {
            setBlended(quads + buffer * 1296 + i * 36, 8, 56);
            library::setDrawMode(modes + buffer * 432 + i * 12, 0, 0, 32, 0);
        }
    }
    s32 brightness = 128, radius = 0;
    runEffect([&] {
        if (s32(actor.flags()) < 0) return true;
        brightness -= 16;
        if (brightness <= 0) return false;
        radius += (size * 64 - radius) / 8;
        useView();
        const u32 first = quads + frameBuffer() * 1296, packets = modes + frameBuffer() * 432;
        for (s32 i = 0; i < 36; i++) {
            const u32 quad = first + i * 36, next = first + (i + 1) % 36 * 36;
            const s32 angle = i * 4096 / 36;
            for (u32 k = 0; k < 2; k++) write<u32>(point + k * 4, read<u32>(middle + k * 4));
            // Goes on from the point, that far away from the middle.
            const auto goOn = [&](s32 distance) {
                write<u16>(point, read<u16>(point) + (distance * library::rsin(angle) >> 12));
                write<u16>(point + 4, read<u16>(point + 4) + (distance * library::rcos(angle) >> 12));
                return library::projectPoint(point, onScreen, rest, rest);
            };
            goOn(radius + width);
            write<u32>(quad + 8, read<u32>(onScreen));
            write<u32>(next + 24, read<u32>(onScreen));
            const s32 inside = -64 - library::rand() % 32;
            const s32 depth = goOn(inside);
            write<u32>(quad + 16, read<u32>(onScreen));
            write<u32>(next + 32, read<u32>(onScreen));
            const u8 grey = brightness >> 1;
            for (u32 corner = 0; corner < 4; corner++) {
                const u8 shade = corner & 1 ? 0 : grey;
                setCornerColour(quad, corner, shade, shade, shade);
            }
            library::addPrim(tableEntry((depth >> 2) + 12), quad);
            library::addPrim(tableEntry((depth >> 2) + 12), packets + i * 12);
        }
        return true;
    });
}

void showRing(s32 how, u32 place) { show<96>(how, place); }

// Is a bit smaller.
void showRingBroken(s32 how, u32 place) { show<94>(how, place); }

}  // namespace

PORT(0x8015507c, showRing, showRingBroken)
