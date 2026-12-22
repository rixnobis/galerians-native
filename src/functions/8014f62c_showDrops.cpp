#include "effects.h"
#include "registry.h"

// 8014f62c  void showDrops(s32 flies, const Actor* actor)
//
// An effect (see effects.h): four drops, blood by its use, that come from an actor's point 31 (pointOfBody, 8014c58ch) and fall.
// Each has a brightness that starts at 64 and 8 or 16, by rand, times its number, and until it is at 64 it loses 8 a frame, isn't drawn, and stays at that point. So they start one after another. From then on it loses 4 when they fly, and else 8, not under zero, and the drop moves, unless bit 10 of the word at +0ae8h of the scene is set: by a speed of
// 10 to 29, by rand, times the sine and the cosine of where the actor looks (+1814h) for x and z, two different numbers, and for y 24 when they fly and else -4 to -6, which goes down by 6 each time. After it is projected a drop that is under the floor, at 0, is put on it.
// It is over when the first one has moved twelve times.
// A drop is a square that is 16 times the screen's distance divided by the depth wide, with its middle where the point is. It is drawn twice, with textured quadrilaterals that blend, 40 bytes each, one set for each frame buffer, on its own stack: the first adds, by page 42 and palette 32204, and the second takes away, by page 74 and palette 32205, and is drawn first. Both have the
// brightness for all three colours, and go into the entry a quarter of the depth and 12 of the ordering table. The first of the four has the texels from (0, 40) to (11, 51), the others those from (12, 40) to (23, 51).
// Nothing moves while the highest bit of the actor's flags is set, and nothing with a depth of zero or less is drawn.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 gravity>
void show(s32 flies, u32 base) {
    const Stack stack(824);
    const u32 quads = stack.address(), points = quads + 640, onScreen = quads + 712, rest = quads + 720;
    const Actor actor{{base}};
    const auto look = [&](u32 point) { pointOfBody(Ptr<Actor>(base), 31, Ptr<u16>(point)); };
    for (s32 i = 0; i < 4; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            for (s32 k = 0; k < 2; k++) {
                const u32 quad = quads + k * 320 + buffer * 160 + i * 40;
                setBlended(quad, 9, 44);
                write<u16>(quad + 22, k ? 74 : 42);
                write<u16>(quad + 14, 32204 + k);
                setTexels(quad, 8, i ? 12 : 0, 40, i ? 23 : 11, 51);
            }
        }
    }
    s16 brightness[4], speed[4][3];
    for (s32 i = 0; i < 4; i++) {
        brightness[i] = i * ((library::rand() % 2 + 1) * 8) + 64;
        look(points + i * 8);
        const auto some = [] { return library::rand() % 20 + 10; };
        const s32 x = some();
        speed[i][0] = x * library::rsin(read<s16>(base + 0x1814)) / 4096;
        speed[i][1] = flies ? 24 : -(library::rand() % 3 + 4);
        const s32 z = some();
        speed[i][2] = z * library::rcos(read<s16>(base + 0x1814)) / 4096;
    }
    s16 left = 12;
    runEffect([&] {
        if (s32(actor.flags()) < 0) return true;
        useView();
        const s32 distance = library::screenDistance();
        for (s32 i = 0; i < 4; i++) {
            const u32 point = points + i * 8;
            if (brightness[i] > 64) {
                brightness[i] -= 8;
                look(point);
                continue;
            }
            brightness[i] -= flies ? 4 : 8;
            if (brightness[i] < 0) brightness[i] = 0;
            if (!(effectFlags() & 0x400)) {
                for (s32 k = 0; k < 3; k++) write<u16>(point + k * 2, read<u16>(point + k * 2) + speed[i][k]);
                speed[i][1] -= gravity;
                if (!i) left--;
            }
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (read<s16>(point + 2) < 0) write<u16>(point + 2, 0);
            if (!left) return false;
            if (depth <= 0) continue;
            const s32 size = distance * 16 / depth;
            const u16 x = read<u16>(onScreen) - size / 2, y = read<u16>(onScreen + 2) - size / 2;
            for (s32 k = 0; k < 2; k++) {
                const u32 quad = quads + k * 320 + frameBuffer() * 160 + i * 40;
                setCorners(quad, 8, x, y, x + size, y + size);
                for (s32 j = 4; j < 7; j++) write<u8>(quad + j, brightness[i]);
                library::addPrim(tableEntry((depth >> 2) + 12), quad);
            }
        }
        return true;
    });
}

void showDrops(s32 flies, u32 actor) { show<6>(flies, actor); }

// Has them fall more slowly.
void showDropsBroken(s32 flies, u32 actor) { show<5>(flies, actor); }

}  // namespace

PORT(0x8014f62c, showDrops, showDropsBroken)
