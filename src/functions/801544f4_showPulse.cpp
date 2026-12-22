#include "effects.h"
#include "registry.h"

// 801544f4  void showPulse(s32 frames, const s32* place)
//
// An effect (see effects.h): rings that go out over the floor from a place, one after the other. The place is the words at +0 and +8, looked at again for each ring, at height 0.
// A ring has 36 sides. Its outer edge is 192 from the middle and a number that starts at 0 and gets a tenth of what is missing to 1024 every frame. For each of the 36 the inner edge is 128 to 191 less, by rand. The outer edge is as bright as the product of two numbers divided by 1024, and the inner one black. One starts at 256 for each ring and goes down by 32 a frame,
// before it is used, and when that is over a frame goes by with nothing and the next ring begins. The other starts at 256, too, and goes down by 16 a frame, but only after as many frames as the first argument says; when it isn't above zero the effect is over.
// Each side is a shaded quadrilateral that blends, 36 bytes, with a drawing mode for page 32, 12 bytes, in front of it, in the entry a quarter of the depth of the inner point it begins with and 12 of the ordering table. They are on its own stack for each frame buffer. A side gets the points at its end from the one after it, so the last one gives the first the end it has, after that was put into the table.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 loss>
void show(s32 frames, u32 from) {
    constexpr s32 sides = 36;
    const Stack stack(3560);
    const u32 quads = stack.address(), modes = quads + 2592, middle = quads + 3456, point = quads + 3464, onScreen = quads + 3472, rest = quads + 3480;
    const auto begin = [&] { setPoint(middle, read<u16>(from), 0, read<u16>(from + 8)); };
    begin();
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < sides; i++) {
            setBlended(quads + buffer * 1296 + i * 36, 8, 56);
            library::setDrawMode(modes + buffer * 432 + i * 12, 0, 0, 32, 0);
        }
    }
    s32 ring = 256, strength = 256, grown = 0;
    runEffect([&] {
        ring -= loss;
        if (frames > 0) {
            frames--;
        } else {
            strength -= 16;
        }
        if (strength <= 0) return false;
        if (ring <= 0) {
            begin();
            ring = 256;
            grown = 0;
            return true;
        }
        useView();
        grown += (1024 - grown) / 10;
        const u8 shade = ring * strength / 1024;
        const s32 buffer = frameBuffer(), radius = grown + 192;
        for (s32 i = 0; i < sides; i++) {
            const u32 quad = quads + buffer * 1296 + i * 36, next = quads + buffer * 1296 + (i + 1) % sides * 36;
            const s32 angle = i * 4096 / sides;
            for (u32 k = 0; k < 8; k += 4) write<u32>(point + k, read<u32>(middle + k));
            const auto move = [&](s32 far) {
                write<u16>(point, read<u16>(point) + (far * library::rsin(angle) >> 12));
                write<u16>(point + 4, read<u16>(point + 4) + (far * library::rcos(angle) >> 12));
            };
            const auto put = [&](u32 begins, u32 ends) {
                const s32 depth = library::projectPoint(point, onScreen, rest, rest);
                for (u32 k = 0; k < 4; k += 2) {
                    write<u16>(next + ends + k, read<u16>(onScreen + k));
                    write<u16>(quad + begins + k, read<u16>(onScreen + k));
                }
                return depth;
            };
            move(radius);
            put(8, 24);
            const s32 width = library::rand() % 64 + 128;
            write<u16>(point, read<u16>(point) - (width * library::rsin(angle) >> 12));
            write<u16>(point + 4, read<u16>(point + 4) - (width * library::rcos(angle) >> 12));
            const s32 depth = put(16, 32);
            setCornerColour(quad, 0, shade, shade, shade);
            setCornerColour(quad, 1, 0, 0, 0);
            setCornerColour(quad, 2, shade, shade, shade);
            setCornerColour(quad, 3, 0, 0, 0);
            const s32 entry = (depth >> 2) + 12;
            library::addPrim(tableEntry(entry), quad);
            library::addPrim(tableEntry(entry), modes + buffer * 432 + i * 12);
        }
        return true;
    });
}

void showPulse(s32 frames, u32 from) { show<32>(frames, from); }

// The rings last longer.
void showPulseBroken(s32 frames, u32 from) { show<28>(frames, from); }

}  // namespace

PORT(0x801544f4, showPulse, showPulseBroken)
