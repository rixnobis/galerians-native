#include "effects.h"
#include "registry.h"

// 80151268  void showBeam(const s32* ends, s32 what)
//
// An effect (see effects.h): a beam of light between two places, with a round end and sparks at the second, that stays behind in the air for a moment where it was. The ends are the two places, three words each at +0 and +10h, looked at anew in each frame. The two low bits of the second argument say which of four words from 8019360ch on
// belongs to it: bit 0 of that is set at the start, and whoever wants it to end clears it. With bit 1 there is a thin line from end to end, too. Bits 2 and 3 are the colour: 0 blue, 1 and 2 red, 3 green, the thin line and the sparks of 1 being different from those of 2.
// All primitives blend but for the line, are made once for each frame buffer, and with b being 0 or 1 for that:
//   the round end   6 shaded triangles of 28 bytes around the second place, 6 times the screen's distance divided by the depth wide
//   the line        16 bytes; red, green and blue are 64 + 32b, 128 + 64b, 255 for colour 0; 255, 128 + 64b, 64 + 32b for 1; 255, 64 + 32b twice for 2, and 64 + 32b, 255, 64 + 32b for 3
//   the beam        6 shaded quadrilaterals of 36 bytes, each between two of the last seven frames, the first being now. Number i has (6 - i) * 128 / 6 for its own frame and (5 - i) * 128 / 6 for the one before. Colour 0 is that in blue and half of it in green, at both ends, and 3 is it in green. Colour 2 is red at the second place and black at the first.
//                   So is colour 1: the original gives it red and half of that in green, and then goes on into the case for 2, which looks like a forgotten break
//   the sparks      12 points of 12 bytes, each with a life of 1 to 4 frames by rand, then it starts anew at the second place. The speed is by rand from -16 to 16 each way, before the first time from -8 to 8
// The end, the line and a drawing mode go into the entry a quarter of the depth of the second place of the ordering table, the mode and the line even when that isn't above 0, the sparks into that of their own depth and the beam's into that of the second place of the frame before.
// While bit 0 is clear only the beam is drawn, and one piece less of it from the front each time. When there is none left, or as soon as the player is in state 24, dead, the sound stops (stopSound, 8012fca4h) and it is over. The sound is program 6, tone 0, key 60 with 80, of the bank at +1834h of actor 1 with the number at +1838h (playNoteOf, 8012fc18h).
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions 139 and 140 did.

using namespace game;

namespace {

struct Colour {
    s32 red, green, blue;
};

void paint(u32 primitive, u32 corner, Colour c) { setCornerColour(primitive, corner, c.red, c.green, c.blue); }

template <s32 wide>
void show(u32 ends, s32 what) {
    const Stack stack(1688);
    const u32 base = stack.address();
    const u32 triangles = base, triangleModes = base + 336, thin = base + 360, quads = base + 392, quadModes = base + 824, tiles = base + 968;
    const u32 history = base + 1256, points = base + 1352, speeds = base + 1448, lives = base + 1544, place = base + 1568, rest = base + 1576;
    const Ref<u32> state{0x8019360c + (what & 3) * 4};
    const s32 kind = what >> 2 & 3;
    const auto choose = [&](Colour a, Colour b, Colour c, Colour d) { return kind == 0 ? a : kind == 1 ? b : kind == 2 ? c : d; };
    const auto isOn = [&] { return (state & 1) != 0; };
    write<u32>(state.address(), state | 1);
    for (s32 b = 0; b < 2; b++) {
        for (u32 i = 0; i < 6; i++) setBlended(triangles + b * 168 + i * 28, 6, 48);
        library::setDrawMode(triangleModes + b * 12, 0, 0, 32, 0);
        const u32 line = thin + b * 16;
        write<u8>(line + 3, 3);
        write<u8>(line + 7, 64);
        const s32 low = 64 + b * 32, high = 128 + b * 64;
        const Colour c = choose({low, high, 255}, {255, high, low}, {255, low, low}, {low, 255, low});
        write<u8>(line + 4, c.red);
        write<u8>(line + 5, c.green);
        write<u8>(line + 6, c.blue);
    }
    const auto remember = [&](u32 record) {
        setPoint(record, read<u16>(ends), read<u16>(ends + 4), read<u16>(ends + 8));
        setPoint(record + 8, read<u16>(ends + 16), read<u16>(ends + 20), read<u16>(ends + 24));
    };
    for (s32 i = 0; i < 6; i++) {
        for (u32 b = 0; b < 2; b++) {
            const u32 quad = quads + b * 216 + i * 36;
            setBlended(quad, 8, 56);
            for (s32 k = 0; k < 4; k++) {
                const s32 level = (k < 2 ? 6 - i : 5 - i) * 128 / 6;
                const Colour red = k & 1 ? Colour{level, 0, 0} : Colour{0, 0, 0};
                paint(quad, k, choose({0, (k < 2 ? 6 - i : 5 - i) * 64 / 6, level}, red, red, {0, level, 0}));
            }
            library::setDrawMode(quadModes + b * 72 + i * 12, 0, 0, 32, 0);
        }
        remember(history + i * 16);
    }
    const auto scatter = [&](u32 i, s32 far) {
        for (u32 k = 0; k < 3; k++) write<u16>(speeds + i * 8 + k * 2, library::rand() % (far * 2 + 1) - far);
    };
    for (u32 i = 0; i < 12; i++) {
        for (u32 b = 0; b < 2; b++) setBlended(tiles + b * 144 + i * 12, 2, 104);
        for (u32 k = 0; k < 6; k += 2) write<u16>(points + i * 8 + k, read<u16>(history + 8 + k));
        scatter(i, 8);
        write<u16>(lives + i * 2, 0);
    }
    const u32 other = c_actors[1].base;
    const Ref<u32> banks{other + 0x1834};
    const Ref<s16> bank{other + 0x1838};
    const s16 voice = playNoteOf(Ptr<Bank>(banks), bank, 0, 6, 60, 80, -1);
    s32 left = 6;

    runEffect([&] {
        if (left <= 0 || c_actors[0].state() == 24) {
            stopSound(banks, bank, voice);
            return false;
        }
        useView();
        const s32 distance = library::screenDistance();
        const u32 buffer = frameBuffer(), quad = quads + buffer * 216;
        setPoint(place, read<u16>(ends), read<u16>(ends + 4), read<u16>(ends + 8));
        library::projectPoint(place, quad + 8, rest, rest);
        setPoint(place, read<u16>(ends + 16), read<u16>(ends + 20), read<u16>(ends + 24));
        const s32 depth = library::projectPoint(place, quad + 16, rest, rest);
        const u32 line = thin + buffer * 16;
        write<u32>(line + 8, read<u32>(quad + 8));
        write<u32>(line + 12, read<u32>(quad + 16));
        if (isOn()) {
            if (depth > 0) {
                const u16 x = read<u16>(quad + 16), y = read<u16>(quad + 18);
                const s32 radius = distance * wide / depth;
                const u32 first = triangles + buffer * 168;
                for (s32 i = 0; i < 6; i++) {
                    const u32 triangle = first + i * 28, next = first + (i + 1) % 6 * 28;
                    const s32 angle = i * 4096 / 6;
                    write<u16>(triangle + 8, x);
                    write<u16>(triangle + 10, y);
                    const u16 outX = x + (radius * library::rsin(angle) >> 12);
                    write<u16>(next + 24, outX);
                    write<u16>(triangle + 16, outX);
                    const u16 outY = y + (radius * library::rcos(angle) >> 12);
                    write<u16>(next + 26, outY);
                    write<u16>(triangle + 18, outY);
                    const Colour outside = choose({0, 32, 64}, {255, 0, 0}, {255, 0, 0}, {0, 255, 0});
                    paint(triangle, 0, choose({255, 255, 255}, {255, 0, 0}, {0, 0, 0}, {0, 255, 0}));
                    paint(triangle, 1, outside);
                    paint(triangle, 2, outside);
                    library::addPrim(tableEntry(depth >> 2), triangle);
                }
                for (u32 i = 0; i < 12; i++) {
                    const u32 tile = tiles + buffer * 144 + i * 12;
                    const Ref<s16> life{lives + i * 2};
                    const Ptr<u16> point{points + i * 8}, speed{speeds + i * 8};
                    if (life <= 0) {
                        write<u16>(life.address(), library::rand() % 4 + 1);
                        for (u32 k = 0; k < 3; k++) point[k] = read<u16>(place + k * 2);
                        scatter(i, 16);
                    }
                    for (u32 k = 0; k < 3; k++) point[k] = point[k] + speed[k];
                    const s32 its = library::projectPoint(point.address(), tile + 8, rest, rest);
                    paint(tile, 0, choose({0, 192, 255}, {255, 192, 0}, {255, 0, 0}, {0, 255, 0}));
                    library::addPrim(tableEntry(its >> 2), tile);
                    write<u16>(life.address(), life - 1);
                }
            }
            library::addPrim(tableEntry(depth >> 2), triangleModes + buffer * 12);
            if (state & 2) library::addPrim(tableEntry(depth >> 2), line);
        }
        for (s32 i = 0; i < 6; i++) {
            const u32 piece = quad + i * 36, record = history + i * 16;
            library::projectPoint(record, piece + 24, rest, rest);
            const s32 its = library::projectPoint(record + 8, piece + 32, rest, rest);
            if (i >= 6 - left) {
                library::addPrim(tableEntry(its >> 2), piece);
                library::addPrim(tableEntry(its >> 2), quadModes + buffer * 72 + i * 12);
            }
            if (i < 5) {
                write<u32>(piece + 44, read<u32>(piece + 24));
                write<u32>(piece + 52, read<u32>(piece + 32));
            }
        }
        for (u32 i = 5; i; i--) {
            for (u32 k = 0; k < 16; k += 4) write<u32>(history + i * 16 + k, read<u32>(history + i * 16 - 16 + k));
        }
        remember(history);
        if (!isOn()) left--;
        return true;
    });
}

void showBeam(u32 ends, s32 what) { show<6>(ends, what); }

// Its end isn't as wide.
void showBeamBroken(u32 ends, s32 what) { show<5>(ends, what); }

}  // namespace

PORT(0x80151268, showBeam, showBeamBroken)
