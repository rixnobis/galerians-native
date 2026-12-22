#include "effects.h"
#include "registry.h"

// 80156ddc  void showTrail(unused, const Place* place)
//
// An effect (see effects.h): red streaks that fall off something that moves, by the address of its place, three words that are read again each frame. It begins one frame after it is started.
// In each of the first five frames there are six more, whose points start at each sixth of the way from where the place was the frame before, and whose speed in each direction is a third of that way and from -16 to 16 by rand; so the first six are all where it was at the start, if it didn't move.
// A streak is a shaded line of 20 bytes from where its point is to where it was the frame before, which is half as bright. That for y of the speed goes down by 12 each frame, and when the point is under the floor, below zero, it stops, at that height. The brightness starts at 256 and goes down by 8 each frame before anything is drawn, and at zero it is over.
// Each has a SetDrawMode packet of 12 for page 0, which mixes them half and half with what is there; all is on its own stack once for each frame buffer. They go into the entry a quarter of the depth of the point and 6 of the ordering table, when that depth is above zero.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 gravity>
void show(u32 place) {
    const Stack stack(2504);
    const u32 lines = stack.address(), modes = lines + 1200, points = lines + 1920, rest = lines + 2408;
    const auto now = [&](u32 k) { return read<s32>(place + k * 4); };
    s16 before[3], speed[30][3];
    for (u32 k = 0; k < 3; k++) before[k] = now(k);
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 30; i++) {
            setBlended(lines + buffer * 600 + i * 20, 4, 80);
            library::setDrawMode(modes + buffer * 360 + i * 12, 0, 0, 0, 0);
        }
    }
    library::nextFrame();
    s32 brightness = 256, count = 0;
    runEffect([&] {
        brightness -= 8;
        if (brightness <= 0) return false;
        useView();
        library::screenDistance();
        if (count < 30) {
            for (s32 j = 0; j < 6; j++, count++) {
                for (u32 k = 0; k < 3; k++) write<u16>(points + count * 8 + k * 2, before[k] + (now(k) - before[k]) * j / 6);
                for (u32 k = 0; k < 3; k++) speed[count][k] = (now(k) - before[k]) / 3 + library::rand() % 33 - 16;
            }
            for (u32 k = 0; k < 3; k++) before[k] = now(k);
        }
        for (s32 i = 0; i < count; i++) {
            const u32 point = points + i * 8, line = lines + frameBuffer() * 600 + i * 20, mode = modes + frameBuffer() * 360 + i * 12;
            library::projectPoint(point, line + 16, rest, rest);
            for (u32 k = 0; k < 3; k++) write<u16>(point + k * 2, read<u16>(point + k * 2) + speed[i][k]);
            speed[i][1] -= gravity;
            const s32 depth = library::projectPoint(point, line + 8, rest, rest);
            if (read<s16>(point + 2) < 0) {
                for (s16& one : speed[i]) one = 0;
            }
            if (depth <= 0) continue;
            setCornerColour(line, 0, brightness, 0, 0);
            setCornerColour(line, 1, brightness >> 1, 0, 0);
            library::addPrim(tableEntry((depth >> 2) + 6), line);
            library::addPrim(tableEntry((depth >> 2) + 6), mode);
        }
        return true;
    });
}

void showTrail(u32, u32 place) { show<12>(place); }

// Has them fall more slowly.
void showTrailBroken(u32, u32 place) { show<11>(place); }

}  // namespace

PORT(0x80156ddc, showTrail, showTrailBroken)
