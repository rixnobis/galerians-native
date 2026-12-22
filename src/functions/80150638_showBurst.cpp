#include "effects.h"
#include "registry.h"

// 80150638  void showBurst(s32 size, Actor* actor)
//
// An effect (see effects.h) for the power that is let go: a star of six triangles around a point in front of the actor, and a bowl of twelve quadrilaterals around it, which opens. It lasts ten frames. firePower (8013e158h) starts it, with 6 or 8.
// All primitives are on its own stack, once for each frame buffer, with SetDrawMode packets for blending by adding: the six triangles, 28 bytes each, with one packet, and the twelve quadrilaterals, 36 each, with one for each.
// Where it is: the matrix of nothing turned around y by the actor's heading, +1814h, with the place in the three words at +6dch of the actor. 384 along the z axis of that goes to the three words at 801cafb0h, the size to the halfword at 801cafa0h, and zero to the word at 801cafbch, and attach (80144ff8h) gives the actor the function 80150574h, which I haven't read: something that goes with it, by those.
// A frame: a brightness that starts at 256 goes down by 24, and it is over when it isn't above zero; what is missing from 256 is how far it has got, p.
//   the star    384 along the z axis from the actor, too, in the view's coordinates, and not when it is behind the picture: the middle is as bright as the brightness, and each point is p / 8 * the distance of the picture / the depth * size / 5 away, all rounded toward zero, at every sixth of a turn. Entry depth / 4 + 6 of the ordering table
//   the bowl    in the coordinates of that matrix, on a ball with radius 512 that is moved back by 128: one edge at the angle 2 * p from the z axis and the other at 4 / 3 of p, at every twelfth of a turn, the first as bright as a quarter of the brightness and the second as all of it. Entry depth / 4 + 12, by the depth of the last corner
// A star's points are dark, an eighth of the brightness in red from size 7 on, and a quarter in blue below that. The bowl is red or blue the same way.
// The original also makes 16 small triangles for each buffer, 16 matrices and as many random directions, with 96 calls of rand, and uses nothing of it; the port only calls rand.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 radius>
void show(s32 size, u32 actor) {
    const Stack stack(3376);
    const u32 star = stack.address(), starMode = star + 336, bowl = star + 360, bowlModes = star + 1224;
    const u32 matrix = star + 3176, point = star + 3208, onScreen = star + 3216, rest = star + 3272;
    const Ptr<s32> place{matrix + 20};
    const auto axis = [&](s32 row) { return s32(read<s16>(matrix + 4 + row * 6)); };
    const bool isRed = size >= 7;
    s32 brightness = 256, progress = 0;

    library::loadMatrix(0);
    library::turnMatrixAround(read<s16>(actor + 0x1814), 'y');
    const u32 top = read<u32>(0x801eb560);
    for (u32 i = 0; i < 32; i += 4) write<u32>(matrix + i, read<u32>(top + i));
    for (s32 i = 0; i < 3; i++) write<s32>(matrix + 20 + i * 4, read<s32>(actor + 0x6dc + i * 4));
    write<u16>(0x801cafa0, size);
    write<u32>(0x801cafbc, 0);
    attach(actor, 0x80150574, 0);
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < 6; i++) setBlended(star + buffer * 168 + i * 28, 6, 48);
        library::setDrawMode(starMode + buffer * 12, 0, 0, 32, 0);
        for (s32 i = 0; i < 12; i++) {
            setBlended(bowl + buffer * 432 + i * 36, 8, 56);
            library::setDrawMode(bowlModes + buffer * 144 + i * 12, 0, 0, 32, 0);
        }
    }
    for (s32 i = 0; i < 96; i++) library::rand();
    for (s32 i = 0; i < 3; i++) write<s32>(0x801cafb0 + i * 4, place[i] + axis(i) * 384 / 4096);

    const auto project = [&] { return library::projectPoint(point, onScreen, rest, rest); };
    const auto x = [&] { return read<u16>(onScreen); };
    const auto y = [&] { return read<u16>(onScreen + 2); };
    const auto drawStar = [&] {
        useView();
        const s32 distance = library::screenDistance();
        setPoint(point, place[0] + (axis(0) * 3 >> 5), place[1] + (axis(1) * 3 >> 5), place[2] + (axis(2) * 3 >> 5));
        const s32 depth = project();
        if (depth <= 0) return;
        const u32 first = star + frameBuffer() * 168, entry = (depth >> 2) + 6;
        const s32 length = (progress >> 3) * distance / depth;
        for (s32 i = 0; i < 6; i++) {
            const u32 triangle = first + i * 28, next = first + (i + 1) % 6 * 28;
            const s32 angle = i * 4096 / 6;
            write<u16>(triangle + 8, x());
            write<u16>(triangle + 10, y());
            const u16 pointX = x() + (length * library::rsin(angle) >> 12) * size / 5;
            const u16 pointY = y() + (length * library::rcos(angle) >> 12) * size / 5;
            write<u16>(next + 24, pointX);
            write<u16>(triangle + 16, pointX);
            write<u16>(next + 26, pointY);
            write<u16>(triangle + 18, pointY);
            setCornerColour(triangle, 0, brightness, brightness, brightness);
            for (s32 k = 1; k < 3; k++) setCornerColour(triangle, k, isRed ? brightness >> 3 : 0, 0, isRed ? 0 : brightness >> 2);
            library::addPrim(tableEntry(entry), triangle);
        }
        library::addPrim(tableEntry(entry), starMode + frameBuffer() * 12);
    };
    const auto drawBowl = [&] {
        library::loadMatrix(matrix);
        combineMatrices();
        const u32 first = bowl + frameBuffer() * 432, modes = bowlModes + frameBuffer() * 144;
        const auto along = [](s32 value) { return value * radius >> 12; };
        for (s32 i = 0; i < 12; i++) {
            const u32 quad = first + i * 36, next = first + (i + 1) % 12 * 36;
            const s32 turn = i * 4096 / 12;
            s32 depth = 0;
            for (s32 edge = 0; edge < 2; edge++) {
                const s32 angle = edge ? progress * 4 / 3 : progress * 2;
                const s32 away = along(library::rsin(angle));
                setPoint(point, away * library::rsin(turn) >> 12, away * library::rcos(turn) >> 12, along(library::rcos(angle)) - 128);
                depth = project();
                write<u16>(next + 24 + edge * 8, x());
                write<u16>(quad + 8 + edge * 8, x());
                write<u16>(next + 26 + edge * 8, y());
                write<u16>(quad + 10 + edge * 8, y());
            }
            for (s32 k = 0; k < 4; k++) {
                const s32 shade = k & 1 ? brightness : brightness >> 2;
                setCornerColour(quad, k, isRed ? shade : 0, 0, isRed ? 0 : shade);
            }
            const s32 entry = (depth >> 2) + 12;
            library::addPrim(tableEntry(entry), quad);
            library::addPrim(tableEntry(entry), modes + i * 12);
        }
    };
    runEffect([&] {
        progress += 24;
        brightness -= 24;
        if (brightness <= 0) return false;
        drawStar();
        drawBowl();
        return true;
    });
}

void showBurst(s32 size, u32 actor) { show<512>(size, actor); }

// Has the bowl a bit larger.
void showBurstBroken(s32 size, u32 actor) { show<520>(size, actor); }

}  // namespace

PORT(0x80150638, showBurst, showBurstBroken)
