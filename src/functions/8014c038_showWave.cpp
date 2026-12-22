#include "effects.h"
#include "registry.h"

// 8014c038  void showWave(s32 size, const Place* place)
//
// An effect (see effects.h): a ring of light that spreads over the floor from a place, the halfwords at +0 and +8 of it for x and z, at height 0. It lasts seven frames.
// 36 shaded quadrilaterals, 36 bytes each, and a SetDrawMode packet of 12 for each to blend by adding, all once for each frame buffer, on its own stack. A brightness that starts at 256 goes down by 32 each frame, and at zero it is over.
// The inner edge is as far away as twice what is missing from 256, and as bright as that brightness, at every 36th of a turn. The outer edge is black, and further out by 64 times the size and something by rand from 0 to 32 times it, a new one for each corner and each frame; that is also how far down it goes, times twice the brightness and divided by 256, in the direction y grows.
// Both are the corners of the quadrilaterals on either side. Everything is in the view's coordinates, and the entry of the ordering table is a quarter of the depth of the outer corner and 12.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 pieces>
void show(s32 size, u32 place) {
    const Stack stack(3544);
    const u32 quads = stack.address(), modes = quads + 2592, point = quads + 3464, onScreen = quads + 3472, rest = quads + 3480;
    const u16 x = read<u16>(place), z = read<u16>(place + 8);
    s32 brightness = 256;
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 36; i++) {
            setBlended(quads + buffer * 1296 + i * 36, 8, 56);
            library::setDrawMode(modes + buffer * 432 + i * 12, 0, 0, 32, 0);
        }
    }
    runEffect([&] {
        brightness -= 32;
        if (brightness <= 0) return false;
        useView();
        const u32 first = quads + frameBuffer() * 1296, packets = modes + frameBuffer() * 432;
        for (s32 i = 0; i < pieces; i++) {
            const u32 quad = first + i * 36, next = first + (i + 1) % 36 * 36;
            const s32 angle = i * 4096 / 36, inner = (256 - brightness) * 2;
            // The same corner for this one, on the left, and for the next, on the right.
            const auto set = [&](s32 edge) {
                const s32 depth = library::projectPoint(point, onScreen, rest, rest);
                for (s32 k = 0; k < 2; k++) {
                    write<u16>(next + 24 + edge * 8 + k * 2, read<u16>(onScreen + k * 2));
                    write<u16>(quad + 8 + edge * 8 + k * 2, read<u16>(onScreen + k * 2));
                }
                return depth;
            };
            const u16 innerX = x + (inner * library::rsin(angle) >> 12), innerZ = z + (inner * library::rcos(angle) >> 12);
            setPoint(point, innerX, 0, innerZ);
            set(0);
            const s32 further = size * 64 + library::rand() % (size * 32 + 1);
            const u16 outerX = innerX + (further * library::rsin(angle) >> 12), outerZ = innerZ + (further * library::rcos(angle) >> 12);
            setPoint(point, outerX, further * brightness >> 7, outerZ);
            const s32 entry = (set(1) >> 2) + 12;
            for (s32 k = 0; k < 4; k++) {
                const u8 shade = k & 1 ? 0 : brightness;
                setCornerColour(quad, k, shade, shade, shade);
            }
            library::addPrim(tableEntry(entry), quad);
            library::addPrim(tableEntry(entry), packets + i * 12);
        }
        return true;
    });
}

void showWave(s32 size, u32 place) { show<36>(size, place); }

// Leaves a gap.
void showWaveBroken(s32 size, u32 place) { show<35>(size, place); }

}  // namespace

PORT(0x8014c038, showWave, showWaveBroken)
