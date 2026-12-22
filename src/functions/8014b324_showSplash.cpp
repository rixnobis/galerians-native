#include "effects.h"
#include "registry.h"

// 8014b324  void showSplash(s32 size, const Place* place)
//
// An effect (see effects.h): a red flash and 42 red streaks that fly off from a place, three words of which the lower halves are used. Nothing goes on while the screen is darker than 9, by inputMode (8011ce38h).
// The flash is 24 shaded triangles of 28 bytes around the place, whose outer corners are at every 24th of a turn, shared with the one before, and are half as bright as a number that starts at 256 and goes down by 32 each frame; at zero it isn't drawn any more. The middle is black. How far they are away is, for each, from 10 times the size to one less than 20 times it, by rand at the
// beginning, times what is missing from 256, divided by 256, times the screen's distance and divided by the depth of the place.
// A streak is a shaded line of 20 bytes from where the point is to where it was the frame before, which is half as bright. Its brightness starts at 256 and goes down by 6 each frame before anything is drawn; with that at zero or less it is all over, so after 42 frames. A point starts at the place with a speed from -48 to 48 in each direction, by rand; that for y goes down by 12 each frame. When it is
// under the floor, below zero, it stops, at that height.
// All is on its own stack once for each frame buffer, blends, and goes into the entry a quarter of the depth of the place and 6 of the ordering table, with a SetDrawMode packet for the triangles, that has them add, and another for the lines, that mixes them half and half. Nothing moves when that depth is zero or less, but the brightness goes down.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 gravity>
void show(s32 size, u32 place) {
    const Stack stack(3872);
    const u32 flash = stack.address(), lines = flash + 1344, modes = flash + 3024, points = flash + 3120;
    const u32 middle = flash + 3792, onScreen = flash + 3800, rest = flash + 3808;
    setPoint(middle, read<u16>(place), read<u16>(place + 4), read<u16>(place + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 24; i++) setBlended(flash + buffer * 672 + i * 28, 6, 48);
        library::setDrawMode(modes + buffer * 12, 0, 0, 32, 0);
        for (s32 i = 0; i < 42; i++) setBlended(lines + buffer * 840 + i * 20, 4, 80);
        library::setDrawMode(modes + 24 + buffer * 12, 0, 0, 0, 0);
    }
    s16 radius[24], speed[42][3];
    for (s16& one : radius) one = library::rand() % (size * 10) + size * 10;
    for (s32 i = 0; i < 42; i++) {
        for (s32 k = 0; k < 2; k++) write<u32>(points + i * 8 + k * 4, read<u32>(middle + k * 4));
        for (s16& one : speed[i]) one = library::rand() % 97 - 48;
    }
    s32 brightness = 256, light = 256;
    runEffect([&] {
        if (inputMode() < 9) return true;
        brightness -= 6;
        light -= 32;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        const s32 depth = library::projectPoint(middle, onScreen, rest, rest);
        if (depth <= 0) return true;
        const auto queue = [&](u32 primitive) {
            if (areShown()) library::addPrim(tableEntry((depth >> 2) + 6), primitive);
        };
        if (light > 0) {
            const u32 triangles = flash + frameBuffer() * 672;
            for (s32 i = 0; i < 24; i++) {
                const u32 triangle = triangles + i * 28, next = triangles + (i + 1) % 24 * 28;
                const s32 angle = i * 4096 / 24, away = (radius[i] * (256 - light) >> 8) * distance / depth;
                write<u32>(triangle + 8, read<u32>(onScreen));
                const u16 x = read<u16>(onScreen) + (away * library::rsin(angle) >> 12);
                write<u16>(next + 24, x);
                write<u16>(triangle + 16, x);
                const u16 y = read<u16>(onScreen + 2) + (away * library::rcos(angle) >> 12);
                write<u16>(next + 26, y);
                write<u16>(triangle + 18, y);
                setCornerColour(triangle, 0, 0, 0, 0);
                setCornerColour(triangle, 1, light / 2, 0, 0);
                setCornerColour(triangle, 2, light / 2, 0, 0);
                queue(triangle);
            }
            queue(modes + frameBuffer() * 12);
        }
        for (s32 i = 0; i < 42; i++) {
            const u32 point = points + i * 8, line = lines + frameBuffer() * 840 + i * 20;
            library::projectPoint(point, line + 16, rest, rest);
            for (s32 k = 0; k < 3; k++) write<u16>(point + k * 2, read<u16>(point + k * 2) + speed[i][k]);
            speed[i][1] -= gravity;
            library::projectPoint(point, line + 8, rest, rest);
            if (read<s16>(point + 2) < 0) {
                for (s16& one : speed[i]) one = 0;
            }
            setCornerColour(line, 0, brightness, 0, 0);
            setCornerColour(line, 1, brightness / 2, 0, 0);
            queue(line);
        }
        queue(modes + 24 + frameBuffer() * 12);
        return true;
    });
}

void showSplash(s32 size, u32 place) { show<12>(size, place); }

// Has it fall more slowly.
void showSplashBroken(s32 size, u32 place) { show<11>(size, place); }

}  // namespace

PORT(0x8014b324, showSplash, showSplashBroken)
