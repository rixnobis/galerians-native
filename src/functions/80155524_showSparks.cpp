#include "effects.h"
#include "registry.h"

// 80155524  void showSparks(u32 points, Actor* actor)
//
// An effect (see effects.h): electricity that runs over an actor's body, from the points given, one bit for each of the 31 that pointOfBody (8014c58ch) knows. It lasts ten frames.
// There is a textured quadrilateral for each point on its own stack, 40 bytes each, for each frame buffer: one of four pictures of 32 by 16 texels in a row, by rand, from row 144 of page 42, which blends. Its palette is 32197 for the player, whose number, the first halfword, is zero, and 32198 for others.
// Every point has a level, which is 256 to begin with when its bit is set and else 0. In a frame, after a brightness that starts at 256 has gone down by 24, and it isn't over because that is zero or less:
//   a level above zero goes down by 48, to zero at the least. Is there something left, the picture is drawn there, in the view's coordinates and not when that is behind the picture, as a square, 24 times the distance of the picture divided by the depth across, with the point in the middle; as bright as the level for the player, and half of that for others
//   then the points next to one with a level above zero, by the lists of bytes whose addresses are at 80193730h, each ended by a number over 30, are lit if they have none: they get the brightness as their level after all have been looked at
// The entry of the ordering table is a quarter of the depth.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 loss>
void show(u32 points, u32 actor) {
    const Stack stack(2624);
    const u32 quads = stack.address(), point = quads + 2544, onScreen = quads + 2552, rest = quads + 2560;
    const bool isPlayer = !read<s16>(actor);
    s16 levels[31];
    s32 brightness = 256;
    for (s32 i = 0; i < 31; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 1240 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 42);
            write<u16>(quad + 14, isPlayer ? 32197 : 32198);
        }
        const u8 column = library::rand() % 4 * 32;
        for (s32 buffer = 0; buffer < 2; buffer++) setTexels(quads + buffer * 1240 + i * 40, 8, column, 144, column + 31, 159);
        levels[i] = points >> i & 1 ? 256 : 0;
    }
    runEffect([&] {
        brightness -= 24;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        const u32 first = quads + frameBuffer() * 1240;
        for (s32 i = 0; i < 31; i++) {
            if (levels[i] <= 0) continue;
            levels[i] -= loss;
            if (levels[i] <= 0) {
                levels[i] = 0;
                continue;
            }
            pointOfBody(Ptr<Actor>(actor), i, Ptr<u16>(point));
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth <= 0) continue;
            const u32 quad = first + i * 40;
            const s32 half = distance * 12 / depth, size = distance * 24 / depth;
            const u16 left = read<u16>(onScreen) - half, top = read<u16>(onScreen + 2) - half;
            setCorners(quad, 8, left, top, left + size, top + size);
            const u8 shade = isPlayer ? levels[i] : u16(levels[i]) >> 1;
            for (s32 k = 4; k < 7; k++) write<u8>(quad + k, shade);
            library::addPrim(tableEntry(depth >> 2), quad);
        }
        for (s32 i = 0; i < 31; i++) {
            if (levels[i] <= 0) continue;
            for (u32 next = read<u32>(0x80193730 + i * 4); read<u8>(next) < 31; next++) {
                s16& level = levels[read<u8>(next)];
                if (!level) level = -1;
            }
        }
        for (s16& level : levels) {
            if (level == -1) level = brightness;
        }
        return true;
    });
}

void showSparks(u32 points, u32 actor) { show<48>(points, actor); }

// Has them last longer.
void showSparksBroken(u32 points, u32 actor) { show<40>(points, actor); }

}  // namespace

PORT(0x80155524, showSparks, showSparksBroken)
