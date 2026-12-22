#include "strips.h"
#include "registry.h"

// 8015cad0  void strikeFromAbove(s32 quiet, const s16* place)
//
// An effect (see effects.h) and an attack: four jagged lines (see strips.h) come down to a place on the floor, x and z being the first and the third of three halfwords. Unless the first argument isn't 0 a sound comes with it, program 5, tone 0, key 60 of the bank at +1834h of actor 1, there with 127 (playNoteAt, 80130cfch).
// First a disc on the floor: six shaded triangles of 28 bytes, white 127 in the middle and black outside, with a drawing mode of 12 bytes for each. Its radius starts at 80 and grows by 40 a frame up to 400. In the frame in which it would be more, the lines begin.
// Each has five pieces, one more every frame. It begins 4000 above the place and up to 100 to the side, by rand, and goes down by 800 a piece, or 640 for the last two lines, which so end at 800. All points but the first are around the place, not under the one before: by a direction by rand, one for x and one for z, 320 away, or 256 for the last two. The pieces have page 42 and don't blend at their full brightness, 127.
// When the first is all there, 801ecb18h, a function of the room's own code, is called with 10, and pattern 10 starts (80165b18h).
// Then it stays, and from the fourth frame on gets darker by 24 a frame, in the disc too, and the first piece that is still there of all lines goes. After nine it is over. While bit 10 of the word at +0ae8h of the scene is set nothing of all that goes on.
// At full brightness, when the first line is all there, and only once, the player is hit (strike) when he is nearer than 280 to the place, with actor 1 for the one it comes from.
// The pieces and the triangles go into the entry quarterAtLeast12 (801496f0h) gives for their depth, for a triangle that of its last corner, and 1.
//
// Side effects: those, in the GTE as well. Returns nothing.
//
// No session had called it when this was written. The sessions 134, 135 and 136 did.

using namespace game;

namespace {

template <s32 most>
void come(s32 quiet, u32 where) {
    const Stack stack(2824);
    const u32 place = stack.address(), vertex = place + 8, onScreen = place + 40, room = place + 8;
    const u32 modes = place + 72, disc = place + 216, pieces = place + 552, points = place + 2472;
    setPoint(place, read<u16>(where), 4000, read<u16>(where + 4));
    for (u32 k = 0; k < 4; k++) {
        s32 picture = library::rand() % 4;
        for (u32 i = 0; i < 6; i++, picture = (picture + 1) % 4) {
            for (u32 b = 0; b < 2; b++) setPiece(pieces + b * 960 + k * 240 + i * 40, 42, false, picture);
        }
    }
    for (u32 i = 0; i < 6; i++) {
        for (u32 b = 0; b < 2; b++) {
            const u32 triangle = disc + b * 168 + i * 28;
            call(0x8017d340, triangle);
            setCornerColour(triangle, 0, 100, 100, 0);
            setCornerColour(triangle, 1, 0, 0, 0);
            setCornerColour(triangle, 2, 0, 0, 0);
            library::setSemiTrans(triangle, 1);
            library::setShadeTexture(triangle, 0);
        }
    }
    const u32 other = c_actors[1].base;
    if (!quiet) playNoteAt(Ptr<Bank>(read<u32>(other + 0x1834)), 0, 5, 60, -1, read<s16>(place), read<s16>(place + 4), 127);
    s32 radius = 80, first = 0;
    s16 lengths[4] = {}, left[4] = {}, brightness = 127;
    bool hasBegun = false, hasHit = false;
    const auto isHeld = [] { return (effectFlags() & 0x400) != 0; };
    const auto aside = [&](u32 axis, s32 length) { return u16(read<u16>(place + axis) + length / 4096); };

    runEffect([&] {
        library::pushMatrix();
        useViewOfRoom();
        const auto project = [&](u32 out) { return library::projectPoint(vertex, out, read<u32>(0x801e2594), read<u32>(0x801e2598)); };
        const auto toEdge = [&](s32 angle) {
            const u16 x = aside(0, radius * library::rcos(angle));
            setPoint(vertex, x, 0, aside(4, radius * library::rsin(angle)));
        };
        setPoint(vertex, read<u16>(place), 0, read<u16>(place + 4));
        project(onScreen);
        toEdge(0);
        project(onScreen + 4);
        for (s32 i = 0; i < 6; i++) {
            toEdge((i + 1) * 682);
            const s32 depth = project(onScreen + 8);
            const u32 triangle = disc + frameBuffer() * 168 + i * 28, mode = modes + frameBuffer() * 72 + i * 12;
            for (u32 k = 0; k < 3; k++) write<u32>(triangle + 8 + k * 8, read<u32>(onScreen + k * 4));
            write<u32>(onScreen + 4, read<u32>(onScreen + 8));
            const u32 entry = tableEntry(quarterAtLeast12(depth) + 1);
            setCornerColour(triangle, 0, brightness, brightness, brightness);
            link(triangle, entry);
            library::setDrawMode(mode, 0, 0, 32, 0);
            link(mode, entry);
        }
        if (!isHeld()) {
            radius += 40;
            if (radius > most) {
                radius = most;
                hasBegun = true;
            }
        }
        if (!hasBegun) {
            library::popMatrix();
            return true;
        }
        for (s32 k = 0; k < 4; k++) {
            const u32 line = points + k * 48;
            if (lengths[k] < 5 && !isHeld()) {
                lengths[k]++;
                if (k == 0 && lengths[0] == 5) {
                    call(0x801ecb18, 10);
                    startPatternNumber(10);
                }
            }
            if (lengths[k] == 1) {
                const auto beside = [&](u32 axis) { return u16(read<u16>(place + axis) - 100 + library::rand() % 200); };
                write<u16>(line, beside(0));
                write<u16>(line + 2, read<u16>(place + 2));
                write<u16>(line + 4, beside(4));
            }
            for (s32 i = first; i < lengths[k]; i++) {
                const u32 piece = pieces + frameBuffer() * 960 + k * 240 + i * 40, from = line + i * 8, to = from + 8;
                if (i == lengths[k] - 1 && !left[k] && !isHeld()) {
                    const s32 down = k < 2 ? 800 : 640, far = k < 2 ? 320 : 256;
                    write<u16>(to, aside(0, far * library::rsin(library::rand() % 4096)));
                    write<u16>(to + 2, read<u16>(from + 2) - down);
                    write<u16>(to + 4, aside(4, far * library::rcos(library::rand() % 4096)));
                }
                const s32 entry = placePiece(piece, from, to, room);
                library::setSemiTrans(piece, brightness != 127);
                for (u32 c = 4; c < 7; c++) write<u8>(piece + c, brightness);
                library::addPrim(tableEntry(entry), piece);
            }
            if (isHeld()) continue;
            if (left[k] < -8) {
                library::popMatrix();
                return false;
            }
            if (lengths[k] == 5) left[k]--;
            if (left[k] < -3 && k == 0) {
                first++;
                brightness = brightness < 24 ? 0 : brightness - 24;
            }
        }
        if (lengths[0] == 5 && brightness == 127 && !hasHit && !isHeld()) hasHit = strike(place, other, 280, room);
        library::popMatrix();
        return true;
    });
}

void strikeFromAbove(s32 quiet, u32 place) { come<400>(quiet, place); }

// Its disc isn't as large.
void strikeFromAboveBroken(s32 quiet, u32 place) { come<390>(quiet, place); }

}  // namespace

PORT(0x8015cad0, strikeFromAbove, strikeFromAboveBroken)
