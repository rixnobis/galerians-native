#include "effects.h"
#include "registry.h"

// 8014a5d0  void showImpact(s32 size, const Matrix* matrix)
//
// An effect (see effects.h): a flash at a place with a ring that spreads and 24 splinters that fly off, for a hit. The place is the matrix's translation, and its third column is the direction the hit came with. Size 2 is blue, 3 is violet, and all others are red. It lasts ten frames: a brightness that starts at 256 goes down by 24 each frame, before anything is drawn, and at zero
// or less it is over.
// All primitives are shaded or plain, blend, and are on its own stack once for each frame buffer; a SetDrawMode packet has them add. They go into the entry a quarter of the depth of the place and 6 of the ordering table, and nothing is drawn or moved when that depth is zero or less. Below, "on the screen" is a length times the screen's distance divided by that depth.
//   the flash       6 triangles of 28 bytes around the place, whose outer corners are at every sixth of a turn, shared with the one before. Each is away by 24 to 47, by rand, and a sixteenth of what is missing from 256, on the screen, times the size, divided by 5; x and y get two numbers of their own. The middle has the brightness for all three colours
//   the ring        12 quadrilaterals of 36 bytes. Its radius starts at 0 and gets a sixth of what is missing from 128 each frame, also when nothing is drawn. The inner edge is at half of it, on the screen, and both times the size and divided by 5
//   the splinters   24 triangles of 20 bytes, from the three points at 80193258h, each with a matrix of its own that turns around x and z by 64 times two of its three speeds each frame (RotMatrixX, RotMatrixZ), and moves by all three. They start at the place; a speed is by rand from -16 to 16 times the size, less the direction divided by 128, times the size, divided by 5.
//                   That for y goes down by the size each time, and turns around when the splinter is below zero. The rotation goes on from the one before and isn't made anew
// Their colours, with b the brightness, as red, green and blue:
//              flash, outside     ring, inside       ring, outside     splinters
//   2          0, 0, b/4          0, 0, b/4          0, 0, b           b/2, b/2, b
//   3          b/8, 0, b/4        b/8, 0, b/4        b/2, 0, b         b, b/2, b
//   others     b/8, 0, 0          b/4, 0, 0          b, 0, 0           b, b/2, b/2
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

struct Colour {
    s32 red, green, blue;
};

template <s32 slower>
void show(s32 size, u32 matrix) {
    const Stack stack(3248);
    const u32 flash = stack.address(), ring = flash + 336, splinters = flash + 1200, modes = flash + 2160, matrices = flash + 2184;
    const u32 middle = flash + 3144, onScreen = flash + 3152, rest = flash + 3160;
    setPoint(middle, read<u16>(matrix + 20), read<u16>(matrix + 24), read<u16>(matrix + 28));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 6; i++) setBlended(flash + buffer * 168 + i * 28, 6, 48);
        for (s32 i = 0; i < 12; i++) setBlended(ring + buffer * 432 + i * 36, 8, 56);
        for (s32 i = 0; i < 24; i++) setBlended(splinters + buffer * 480 + i * 20, 4, 32);
        library::setDrawMode(modes + buffer * 12, 0, 0, 32, 0);
    }
    s16 speed[24][3];
    for (s32 i = 0; i < 24; i++) {
        const u32 own = matrices + i * 32;
        library::resetMatrix(own);
        for (s32 k = 0; k < 3; k++) write<u32>(own + 20 + k * 4, s32(read<s16>(middle + k * 2)));
        for (s16& one : speed[i]) one = library::rand() % (size * 32 + 1) - size * 16;
        for (s32 k = 0; k < 3; k++) speed[i][k] -= (read<s16>(matrix + 4 + k * 6) >> 7) * size / 5;
    }
    s32 brightness = 256, radius = 0;
    runEffect([&] {
        brightness -= 24;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        const s32 depth = library::projectPoint(middle, onScreen, rest, rest);
        radius += (128 - radius) / 6;
        if (depth <= 0) return true;
        const s32 b = brightness;
        const auto choose = [&](Colour blue, Colour violet, Colour red) { return size == 2 ? blue : size == 3 ? violet : red; };
        const auto queue = [&](u32 primitive) { library::addPrim(tableEntry((depth >> 2) + 6), primitive); };
        const auto paint = [](u32 primitive, u32 corner, Colour c) { setCornerColour(primitive, corner, c.red, c.green, c.blue); };
        const auto fromMiddle = [&](u32 axis, s32 length) { return u16(read<u16>(onScreen + axis * 2) + length * size / 5); };

        const u32 triangles = flash + frameBuffer() * 168;
        for (s32 i = 0; i < 6; i++) {
            const u32 triangle = triangles + i * 28, next = triangles + (i + 1) % 6 * 28;
            const s32 angle = i * 4096 / 6;
            const auto away = [&](s32 random) { return ((256 - b) / 16 + random % 24 + 24) * distance / depth; };
            write<u32>(triangle + 8, read<u32>(onScreen));
            const s32 across = library::rand();
            const u16 x = fromMiddle(0, away(across) * library::rsin(angle) >> 12);
            write<u16>(next + 24, x);
            write<u16>(triangle + 16, x);
            const s32 down = library::rand();
            const u16 y = fromMiddle(1, away(down) * library::rcos(angle) >> 12);
            write<u16>(next + 26, y);
            write<u16>(triangle + 18, y);
            const Colour outside = choose({0, 0, b / 4}, {b / 8, 0, b / 4}, {b / 8, 0, 0});
            paint(triangle, 0, {b, b, b});
            paint(triangle, 1, outside);
            paint(triangle, 2, outside);
            queue(triangle);
        }

        const u32 quads = ring + frameBuffer() * 432;
        for (s32 i = 0; i < 12; i++) {
            const u32 quad = quads + i * 36, next = quads + (i + 1) % 12 * 36;
            const s32 angle = i * 4096 / 12, far = radius * distance;
            for (s32 edge = 0; edge < 2; edge++) {
                const s32 length = edge ? far : far / 2;
                const u16 x = fromMiddle(0, (length * library::rsin(angle) >> 12) / depth);
                write<u16>(next + 24 + edge * 8, x);
                write<u16>(quad + 8 + edge * 8, x);
                const u16 y = fromMiddle(1, (length * library::rcos(angle) >> 12) / depth);
                write<u16>(next + 26 + edge * 8, y);
                write<u16>(quad + 10 + edge * 8, y);
            }
            const Colour inside = choose({0, 0, b / 4}, {b / 8, 0, b / 4}, {b / 4, 0, 0}), outside = choose({0, 0, b}, {b / 2, 0, b}, {b, 0, 0});
            for (u32 corner = 0; corner < 4; corner++) paint(quad, corner, corner & 1 ? outside : inside);
            queue(quad);
        }

        const u32 pieces = splinters + frameBuffer() * 480;
        for (s32 i = 0; i < 24; i++) {
            const u32 own = matrices + i * 32, piece = pieces + i * 20;
            library::rotateX(speed[i][0] * 64, own);
            library::rotateZ(speed[i][2] * 64, own);
            for (s32 k = 0; k < 3; k++) write<u32>(own + 20 + k * 4, read<u32>(own + 20 + k * 4) + speed[i][k]);
            speed[i][1] -= size - slower;
            if (read<s32>(own + 24) < 0) speed[i][1] = -speed[i][1];
            library::loadMatrix(own);
            combineMatrices();
            library::projectTriangle(0x80193258, 0x80193260, 0x80193268, piece + 8, piece + 12, piece + 16, rest, rest);
            paint(piece, 0, choose({b / 2, b / 2, b}, {b, b / 2, b}, {b, b / 2, b / 2}));
            queue(piece);
        }
        queue(modes + frameBuffer() * 12);
        return true;
    });
}

void showImpact(s32 size, u32 matrix) { show<0>(size, matrix); }

// Has the splinters fall more slowly.
void showImpactBroken(s32 size, u32 matrix) { show<1>(size, matrix); }

}  // namespace

PORT(0x8014a5d0, showImpact, showImpactBroken)
