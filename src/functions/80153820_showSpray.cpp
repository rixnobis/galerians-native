#include "effects.h"
#include "registry.h"

// 80153820  void showSpray(s32 how, const s32* place)
//
// An effect (see effects.h): something hits the floor or a wall. A flat star of six triangles grows and gets darker, and 42 shaded lines fly off, fall and bounce on the floor.
// The low two bits of the first argument are the number of an actor, and the rest, shifted down by two, is the size. The place is three words, whose lower halves are used.
// Each line has a speed, by rand between -16 and 16 times the size for x, y and z. A frame moves it from where it was to where it is, takes the size from its speed upward, and turns that around when it is below 0, but leaves it there.
// The brightness starts at 256 and goes down by 24 each frame, before it is used; the effect is over when it isn't above zero. Nothing goes on while the highest bit of the flags of that actor is set.
// A triangle goes from the middle to two of six points around it, each a sixth of a turn further. Each point is new in every frame: 24 to 47, by rand, and a sixteenth of what the brightness has lost, times the screen's distance divided by the depth of the place, times the size, divided by 5; and by rand for y again. So the ones after
// the first take the point of the one before for x and y only as it was made then. The middle has the brightness for its colour, and the points have a quarter of it, in blue. The lines begin with the brightness in red and green and half of it in blue, and end with half in red and green.
// All of it goes into the entry a quarter of the depth of the place and 6 of the ordering table, with a drawing mode for page 32 in front of the lines. When that depth isn't above zero nothing is drawn, and nothing moves.
// On its own stack, for each frame buffer: six triangles of 28 bytes, 42 lines of 20 and a drawing mode of 12.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 loss>
void show(s32 how, u32 from) {
    constexpr s32 triangles = 6, lines = 42;
    const Stack stack(2800);
    const u32 stars = stack.address(), rays = stars + 336, modes = stars + 2016, points = stars + 2040, speeds = stars + 2376, place = stars + 2712, onScreen = stars + 2720, rest = stars + 2728;
    const s32 size = how >> 2;
    const Actor actor = c_actors[how & 3];
    setPoint(place, read<u16>(from), read<u16>(from + 4), read<u16>(from + 8));
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < triangles; i++) setBlended(stars + buffer * 168 + i * 28, 6, 48);
        for (s32 i = 0; i < lines; i++) setBlended(rays + buffer * 840 + i * 20, 4, 80);
        library::setDrawMode(modes + buffer * 12, 0, 0, 32, 0);
    }
    for (s32 i = 0; i < lines; i++) {
        for (u32 k = 0; k < 8; k += 4) write<u32>(points + i * 8 + k, read<u32>(place + k));
        for (u32 k = 0; k < 6; k += 2) write<u16>(speeds + i * 8 + k, library::rand() % (size * 32 + 1) - size * 16);
    }
    s32 brightness = 256;
    runEffect([&] {
        if (actor.flags() & 0x80000000) return true;
        brightness -= loss;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance(), depth = library::projectPoint(place, onScreen, rest, rest);
        if (depth <= 0) return true;
        const s32 entry = (depth >> 2) + 6, buffer = frameBuffer();
        const u32 star = stars + buffer * 168;
        for (s32 i = 0; i < triangles; i++) {
            const u32 triangle = star + i * 28, next = star + (i + 1) % triangles * 28;
            const s32 angle = i * 4096 / triangles;
            write<u16>(triangle + 8, read<u16>(onScreen));
            write<u16>(triangle + 10, read<u16>(onScreen + 2));
            const auto reach = [&](s32 part, s32 wave) { return (((256 - brightness) >> 4) + part % 24 + 24) * distance / depth * wave >> 12; };
            s32 part = library::rand();
            const u16 x = read<u16>(onScreen) + reach(part, library::rsin(angle)) * size / 5;
            write<u16>(next + 24, x);
            write<u16>(triangle + 16, x);
            part = library::rand();
            const u16 y = read<u16>(onScreen + 2) + reach(part, library::rcos(angle)) * size / 5;
            write<u16>(next + 26, y);
            write<u16>(triangle + 18, y);
            setCornerColour(triangle, 0, brightness, brightness, brightness);
            setCornerColour(triangle, 1, 0, 0, brightness >> 2);
            setCornerColour(triangle, 2, 0, 0, brightness >> 2);
            library::addPrim(tableEntry(entry), triangle);
        }
        for (s32 i = 0; i < lines; i++) {
            const u32 line = rays + buffer * 840 + i * 20, point = points + i * 8, speed = speeds + i * 8;
            library::projectPoint(point, line + 16, rest, rest);
            for (u32 k = 0; k < 6; k += 2) write<u16>(point + k, read<u16>(point + k) + read<u16>(speed + k));
            write<u16>(speed + 2, read<u16>(speed + 2) - size);
            library::projectPoint(point, line + 8, rest, rest);
            if (read<s16>(point + 2) < 0) write<u16>(speed + 2, -read<u16>(speed + 2));
            setCornerColour(line, 0, brightness, brightness, brightness >> 1);
            setCornerColour(line, 1, brightness >> 1, brightness >> 1, 0);
            library::addPrim(tableEntry(entry), line);
        }
        library::addPrim(tableEntry(entry), modes + buffer * 12);
        return true;
    });
}

void showSpray(s32 how, u32 from) { show<24>(how, from); }

// Lasts a frame longer.
void showSprayBroken(s32 how, u32 from) { show<23>(how, from); }

}  // namespace

PORT(0x80153820, showSpray, showSprayBroken)
