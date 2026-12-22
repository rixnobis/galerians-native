#include "effects.h"
#include "registry.h"

// 80153f94  void showFlash(s32 how, const Place* place)
//
// An effect (see effects.h): a flash at a place, three words of which the lower halves are used, for five frames. It is the one of showImpact (8014a5d0h): six shaded triangles of 28 bytes around the place, whose outer corners are at every sixth of a turn, shared with the one before, away by 24 to 47, by rand, and a sixteenth of what is missing from 256, times the screen's distance divided by the
// depth, times the size, divided by 5; x and y get two numbers of their own. They blend, are on its own stack once for each frame buffer, with a SetDrawMode packet that has them add, and go into the entry a quarter of the depth and 6 of the ordering table. Nothing is drawn when that depth is zero or less.
// The lower two bits of the first argument are the number of an actor, and nothing goes on while the highest bit of its flags is set. The rest is zero for a yellow one of size 2 and anything else for a blue one of size 3. The brightness b starts at 256 and goes down by 48 each frame, before anything is drawn. As red, green and blue:
//              middle         outside
//   yellow     b, b, b/2      b/4, 0, 0
//   blue       b/2, b/2, b    b/4, b/4, b/4
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 step>
void show(s32 how, u32 place) {
    const Stack stack(456);
    const u32 flash = stack.address(), modes = flash + 336, middle = flash + 360, onScreen = flash + 368, rest = flash + 376;
    const Actor actor = c_actors[how & 3];
    const bool isBlue = how >> 2;
    const s32 size = isBlue ? 3 : 2;
    setPoint(middle, read<u16>(place), read<u16>(place + 4), read<u16>(place + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 6; i++) setBlended(flash + buffer * 168 + i * 28, 6, 48);
        library::setDrawMode(modes + buffer * 12, 0, 0, 32, 0);
    }
    s32 brightness = 256;
    runEffect([&] {
        if (s32(actor.flags()) < 0) return true;
        brightness -= step;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        const s32 depth = library::projectPoint(middle, onScreen, rest, rest);
        if (depth <= 0) return true;
        const u32 triangles = flash + frameBuffer() * 168, entry = tableEntry((depth >> 2) + 6);
        const u8 whole = brightness, half = brightness >> 1, quarter = brightness >> 2;
        for (s32 i = 0; i < 6; i++) {
            const u32 triangle = triangles + i * 28, next = triangles + (i + 1) % 6 * 28;
            const s32 angle = i * 4096 / 6;
            const auto away = [&](s32 random) { return ((256 - brightness) / 16 + random % 24 + 24) * distance / depth; };
            write<u32>(triangle + 8, read<u32>(onScreen));
            const s32 across = library::rand();
            const u16 x = read<u16>(onScreen) + (away(across) * library::rsin(angle) >> 12) * size / 5;
            write<u16>(next + 24, x);
            write<u16>(triangle + 16, x);
            const s32 down = library::rand();
            const u16 y = read<u16>(onScreen + 2) + (away(down) * library::rcos(angle) >> 12) * size / 5;
            write<u16>(next + 26, y);
            write<u16>(triangle + 18, y);
            if (isBlue) {
                setCornerColour(triangle, 0, half, half, whole);
                setCornerColour(triangle, 1, quarter, quarter, quarter);
                setCornerColour(triangle, 2, quarter, quarter, quarter);
            } else {
                setCornerColour(triangle, 0, whole, whole, half);
                setCornerColour(triangle, 1, quarter, 0, 0);
                setCornerColour(triangle, 2, quarter, 0, 0);
            }
            library::addPrim(entry, triangle);
        }
        library::addPrim(entry, modes + frameBuffer() * 12);
        return true;
    });
}

void showFlash(s32 how, u32 place) { show<48>(how, place); }

// Gets dark faster.
void showFlashBroken(s32 how, u32 place) { show<50>(how, place); }

}  // namespace

PORT(0x80153f94, showFlash, showFlashBroken)
