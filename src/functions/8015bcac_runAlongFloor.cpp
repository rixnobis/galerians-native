#include "strips.h"
#include "registry.h"

// 8015bcac  void runAlongFloor(s32 angle, const Actor* actor)
//
// An effect (see effects.h) and an attack: four jagged lines (see strips.h) that run along the floor in four directions from the place at +218h of an actor, a right angle apart, the first by the angle given from where he looks, the halfword at +1814h.
// Each has up to six pieces of 400 or so, one more every frame from one on, up to five, so the sixth is never seen. The way each goes is that direction and up to 768 to either side, by rand, once for x and once for z, so its length varies. It is taken modulo 4095, not 4096, by mistake I think. The pieces have page 42 and don't blend as long as they are at their full brightness, 127.
// With each goes a second line, up to three pieces and straight, 32 on from its direction, page 10, blending, two thirds as bright. Its last point is made anew every time.
// When all are there it stays for eight frames; from the ninth on it gets darker by 24 a frame and the first piece still there of all lines goes, and after four more it is over. None of that happens while bit 10 of the word at +0ae8h of the scene is set.
// At full brightness and only once, and not while that bit is set, the player is hit (strike) when he is nearer than 200 to one of the points where a piece of the first lines begins.
// The pieces go into the entry quarterAtLeast12 (801496f0h) gives for their depth and 1. On the library's stack of matrices, which is as before afterwards, a matrix is loaded that changes nothing.
//
// Side effects: those, in the GTE as well. Returns nothing.
//
// No session had called it when this was written. Session 136 did.

using namespace game;

namespace {

constexpr s32 c_pieces = 5;

template <s32 far>
void run(s32 angle, u32 base) {
    const Stack stack(3448);
    const u32 pieces = stack.address(), points = pieces + 1920, thin = pieces + 2144, thinPoints = pieces + 3104, room = pieces + 3232;
    s16 ways[4];
    for (s32 k = 0; k < 4; k++) {
        ways[k] = (read<u16>(base + 0x1814) + angle + k * 1024) & 0xfff;
        s32 picture = library::rand() % 4;
        for (u32 i = 0; i < 6; i++, picture = (picture + 1) % 4) {
            for (u32 b = 0; b < 2; b++) setPiece(pieces + b * 960 + k * 240 + i * 40, 42, false, picture);
        }
        for (u32 i = 0; i < 3; i++, picture = (picture + 1) % 4) {
            for (u32 b = 0; b < 2; b++) setPiece(thin + b * 480 + k * 120 + i * 40, 10, true, picture);
        }
    }
    s32 length = 0, first = 0;
    s16 left = 0, brightness = 127;
    bool hasHit = false;
    const auto isHeld = [] { return (effectFlags() & 0x400) != 0; };
    const auto across = [](s32 way) { return library::rsin(way % 4095) * far >> 12; };
    const auto along = [](s32 way) { return library::rcos(way % 4095) * far >> 12; };
    const auto show = [](u32 piece, s32 entry, u8 grey) {
        for (u32 k = 4; k < 7; k++) write<u8>(piece + k, grey);
        library::addPrim(tableEntry(entry), piece);
    };

    runEffect([&] {
        library::pushMatrix();
        useViewOfRoom();
        if (length < c_pieces && !isHeld()) length++;
        const auto begin = [&](u32 point) {
            if (length == 1) setPoint(point, read<u16>(base + 0x218), 0, read<u16>(base + 0x220));
        };
        for (s32 k = 0; k < 4; k++) {
            begin(points + k * 56);
            for (s32 i = first; i < length; i++) {
                const u32 piece = pieces + frameBuffer() * 960 + k * 240 + i * 40, from = points + k * 56 + i * 8, to = from + 8;
                if (i == length - 1 && left >= 0 && !isHeld()) {
                    if (length == c_pieces && k == 3) left--;
                    const auto turned = [&] { return ways[k] - 768 + library::rand() % 1536; };
                    write<u16>(to, read<u16>(from) + across(turned()));
                    write<u16>(to + 2, 0);
                    write<u16>(to + 4, read<u16>(from + 4) + along(turned()));
                }
                const s32 entry = placePiece(piece, from, to, room);
                if (brightness == 127 && !hasHit && !isHeld()) hasHit = strike(from, base, 200, room);
                library::setSemiTrans(piece, brightness != 127);
                show(piece, entry, brightness);
            }
        }
        const s32 shown = length < 3 ? length : 3;
        for (s32 k = 0; k < 4; k++) {
            begin(thinPoints + k * 32);
            for (s32 i = first; i < shown; i++) {
                const u32 from = thinPoints + k * 32 + i * 8, to = from + 8, piece = thin + frameBuffer() * 480 + k * 120 + i * 40;
                if (i == shown - 1) setPoint(to, read<u16>(from) + across(ways[k] + 32), 0, read<u16>(from + 4) + along(ways[k] + 32));
                show(piece, placePiece(piece, from, to, room), brightness * 2 / 3);
            }
        }
        library::popMatrix();
        if (isHeld()) return true;
        if (left < -12) return false;
        if (left < 0) left--;
        if (left < -8) {
            brightness = brightness < 24 ? 0 : brightness - 24;
            first++;
        }
        return true;
    });
}

void runAlongFloor(s32 angle, u32 actor) { run<400>(angle, actor); }

// Not as far.
void runAlongFloorBroken(s32 angle, u32 actor) { run<390>(angle, actor); }

}  // namespace

PORT(0x8015bcac, runAlongFloor, runAlongFloorBroken)
