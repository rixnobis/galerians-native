#include "effects.h"
#include "registry.h"

// 80155a74  void throwFire(u32 unknown, const Actor* actor)
//
// An effect (see effects.h): an actor throws something that bursts into fire on the floor and hurts the player. The first argument isn't looked at.
// It starts at the actor's point 31 (pointOfBody, 8014c58ch), with a speed of 80 where the actor looks, by its heading at +1814h, and -8 upward, and has a size, 16 at first. Then there are three stages:
//   it flies   Each frame the speed is added, the one upward loses 12, and the size gets an eighth of what is missing to 64. A square with the texels 0 to 31 and 160 to 191, brightness 96, not blended, as big as the size at its depth. When it was drawn and is under the floor, its height is 0, and it goes on with the next, size 64 and 48 frames.
//   it spreads   Each frame the size gets 8 more, up to 200, for half the side of a square that lies on the floor, drawn twice, with palettes 32202 in page 42 and 32205 in page 74, texels 64 to 95 and 160 to 191, brightness 128 and blended. After its frames comes the last one, with 64.
//   it burns   The same two squares, with twice the frames that are left for their brightness, and 16 flames over it. In the first frame and with 50 left a sound with playNoteAt (80130cfch) from the bank at the address at +183ch of the actor, tone 0, program 7, key 60 and volume 127, where the actor is.
// A flame has an age, 256 at first. With 17 or more it begins anew: age 0, height 0, up to 192 away from the middle for x and z, and one of two pictures of 32 by 32 texels from (192, 192) on, in page 42 with palette 32193, all by rand. In each frame it rises by half its age. It is a square 48 wide at its depth, its brightness is the frames left times 8, times the age or, from 8 on, 16 less the age, divided by 48, and then the
// age gets 0 to 2 more, by rand.
// With bit 10 of the word at +0ae8h of the scene set nothing moves and no frames are counted, though the flames still do. Nothing at all goes on with the highest bit of the actor's flags.
// The player is hurt when he is less than 160 from it, without the heights: every time in flight, and once in the other two, but in the last only with more than 30 frames left. Not in the states 24, 20 and 21. In flight it is over with that, and else there is the same sound again. The halfword at +1770h of the player is 2, the one at +1772h the angle of the two squares of the distances for x and z, which isn't the direction it
// comes from, the byte at +1758h 11, and the ones at +1774h and +1776h the number and the animation of the actor. The squares stay behind where the word at 801eb548h points.
// In the ordering table the squares are in the entry a quarter of their depth and 12, the flames 6, when that depth is above zero.
// On its own stack for each frame buffer the two quadrilaterals and those of the flames, 40 bytes each, and what is known about the flames.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 gravity>
void show(u32 thrower) {
    enum { FLIES, SPREADS, BURNS, IS_OVER };
    constexpr s32 count = 16;
    const Stack stack(1760);
    const u32 squares = stack.address(), glows = squares + 80, place = squares + 160, speed = squares + 168, flames = squares + 176, points = squares + 1456, ages = squares + 1584, corners = squares + 1616, onScreen = squares + 1648, rest = squares + 1672;
    const Actor actor{thrower};
    for (s32 buffer = 0; buffer < 2; buffer++) {
        const u32 square = squares + buffer * 40, glow = glows + buffer * 40;
        setBlended(square, 9, 44);
        write<u16>(square + 22, 42);
        write<u16>(square + 14, 32202);
        setBlended(glow, 9, 44);
        write<u16>(glow + 22, 74);
        write<u16>(glow + 14, 32205);
        setTexels(square, 8, 0, 160, 31, 191);
    }
    pointOfBody(Ptr<Actor>(thrower), 31, Ptr<u16>(place));
    write<u16>(speed, library::rsin(read<s16>(thrower + 0x1814)) * 80 / 4096);
    write<u16>(speed + 2, -8);
    write<u16>(speed + 4, library::rcos(read<s16>(thrower + 0x1814)) * 80 / 4096);
    for (s32 i = 0; i < count; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 flame = flames + buffer * 640 + i * 40;
            setBlended(flame, 9, 44);
            write<u16>(flame + 22, 42);
            write<u16>(flame + 14, 32193);
        }
        write<u16>(ages + i * 2, 256);
    }
    s32 stage = FLIES, left = 256, hits = 0;
    s16 size = 16;
    const auto stands = [] { return effectFlags() & 0x400; };
    const auto sound = [&] {
        playNoteAt(Ptr<Bank>(read<u32>(thrower + 0x183c)), 0, 7, 60, -1, actor.position()[0] >> 12, actor.position()[2] >> 12, 127);
    };
    const auto square = [&](u32 quad, s32 half, s32 whole) {
        const u16 x = read<u16>(onScreen) - half, y = read<u16>(onScreen + 2) - half;
        setCorners(quad, 8, x, y, x + whole, y + whole);
    };
    const auto shade = [](u32 quad, u8 value) {
        for (s32 k = 4; k < 7; k++) write<u8>(quad + k, value);
    };
    const auto spread = [&] {
        for (s32 i = 0; i < 4; i++) {
            setPoint(corners + i * 8, read<u16>(place) + (i & 1 ? size : -size), read<u16>(place + 2), read<u16>(place + 4) + (i & 2 ? size : -size));
        }
    };
    // Both of what lies on the floor.
    const auto drawFloor = [&](u8 value) {
        const u32 first = squares + frameBuffer() * 40, second = first + 80;
        s32 depth = 0;
        for (s32 i = 0; i < 4; i++) {
            const s32 at = library::projectPoint(corners + i * 8, first + 8 + i * 8, rest, rest);
            if (!i || at > depth) depth = at;
        }
        for (s32 i = 0; i < 4; i++) write<u32>(second + 8 + i * 8, read<u32>(first + 8 + i * 8));
        if (depth <= 0) return;
        shade(first, value);
        shade(second, value);
        const s32 entry = (depth >> 2) + 12;
        library::addPrim(tableEntry(entry), first);
        library::addPrim(tableEntry(entry), second);
    };
    const auto hit = [&] {
        const u32 player = c_actors.address();
        const u16 state = read<u16>(player + 0x185c);
        if (state == 24 || state == 20 || state == 21) return;
        const s32 x = read<s32>(player + 0x218) - read<s16>(place), z = read<s32>(player + 0x220) - read<s16>(place + 4);
        const u32 squared = read<u32>(0x801eb548);
        write<s32>(squared, x * x);
        write<s32>(squared + 8, z * z);
        if (library::squareRoot0(x * x + z * z) >= 160) return;
        if (stage == FLIES) {
            stage = IS_OVER;
        } else {
            sound();
        }
        hits++;
        write<u16>(player + 0x1770, 2);
        const u32 again = read<u32>(0x801eb548);
        write<u16>(player + 0x1772, library::ratan2(read<s32>(again), read<s32>(again + 8)));
        write<u8>(player + 0x1758, 11);
        write<u16>(player + 0x1774, read<u16>(thrower));
        write<u16>(player + 0x1776, read<u16>(thrower + 0x72));
    };
    runEffect([&] {
        if (actor.flags() & 0x80000000) return true;
        useView();
        const s32 distance = library::screenDistance(), buffer = frameBuffer();
        if (stage == IS_OVER) return false;
        if (stage == FLIES) {
            const u32 quad = squares + buffer * 40;
            library::setSemiTrans(quad, 0);
            if (!stands()) {
                for (u32 k = 0; k < 6; k += 2) write<u16>(place + k, read<u16>(place + k) + read<u16>(speed + k));
                write<u16>(speed + 2, read<u16>(speed + 2) - gravity);
                size += (64 - size) / 8;
            }
            const s32 depth = library::projectPoint(place, onScreen, rest, rest);
            if (read<s16>(place + 2) < 0) {
                write<u16>(place + 2, 0);
                left = 48;
                stage = SPREADS;
            }
            if (depth > 0) {
                const s32 whole = size * distance / depth;
                square(quad, whole / 2, whole);
                shade(quad, 96);
                library::addPrim(tableEntry((depth >> 2) + 12), quad);
            }
            if (stage == SPREADS) size = 64;
            hit();
            return true;
        }
        if (stage == SPREADS) {
            library::setSemiTrans(squares + buffer * 40, 1);
            if (!stands()) {
                if (left > 0) {
                    size += 8;
                    if (size > 200) size = 200;
                    for (s32 i = 0; i < 4; i++) setTexels(squares + i * 40, 8, 64, 160, 95, 191);
                    left--;
                    spread();
                } else {
                    left = 64;
                    stage = BURNS;
                }
            }
            drawFloor(128);
        } else {
            for (s32 i = 0; i < count; i++) {
                const u32 flame = flames + buffer * 640 + i * 40, point = points + i * 8, age = ages + i * 2;
                if (read<s16>(age) >= 17) {
                    const u8 column = library::rand() % 2 * 32 + 192;
                    for (s32 k = 0; k < 2; k++) setTexels(flames + k * 640 + i * 40, 8, column, 192, column + 31, 223);
                    write<u16>(point, read<u16>(place) + library::rand() % 385 - 192);
                    write<u16>(point + 2, 0);
                    write<u16>(point + 4, read<u16>(place + 4) + library::rand() % 385 - 192);
                    write<u16>(age, 0);
                }
                write<u16>(point + 2, read<u16>(point + 2) + read<s16>(age) / 2);
                const s32 depth = library::projectPoint(point, onScreen, rest, rest);
                if (depth > 0) {
                    square(flame, distance * 24 / depth, distance * 48 / depth);
                    const s16 now = read<s16>(age);
                    shade(flame, left * 8 * (now >= 8 ? 16 - now : now) / 48);
                    library::addPrim(tableEntry((depth >> 2) + 6), flame);
                }
                write<u16>(age, read<u16>(age) + library::rand() % 3);
            }
            if (!stands()) {
                if (left > 0) {
                    if (left == 64 || left == 50) sound();
                    spread();
                } else {
                    stage = IS_OVER;
                }
            }
            drawFloor(left * 2);
            if (stage == IS_OVER) left = 256;
            if (stands()) return true;
            left--;
        }
        if (stands()) return true;
        if (!hits && (stage == SPREADS || (stage == BURNS && left >= 31))) hit();
        return true;
    });
}

void throwFire(u32, u32 actor) { show<12>(actor); }

// Falls more slowly.
void throwFireBroken(u32, u32 actor) { show<11>(actor); }

}  // namespace

PORT(0x80155a74, throwFire, throwFireBroken)
