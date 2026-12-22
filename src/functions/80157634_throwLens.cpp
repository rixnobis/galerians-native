#include "effects.h"
#include "registry.h"

// 80157634  void throwLens(s32 frames, const Actor* actor)
//
// An effect (see effects.h) of an actor, a boss by its use: a ball of bent air that flies to the player and throws him down. What is behind it on the screen is copied, 128 by 128 around its middle, to (512, 256) in video memory with a DR_MOVE, and drawn again through a net of twelve sides and four rings, as a lens would show it.
// It starts at the place in the three words at +9b8h of the actor, a joint of part 9, and 320 further where the actor looks, with the matrix the library makes of its heading, at +1814h. There are three stages:
//   it grows   The size starts at 0 and gets a third of what is missing to 60 every frame. When there is nothing more to add the next stage begins, with the first step of it.
//   it flies   200 a frame where its heading says, which is the actor's at first. For as many frames as the first argument says turnToPlayer (80157468h) turns it, with an eighth and up to 1024, and later that only tells how far the player is. firstWall (80125200h) cuts the step short. When the player was less than 320 away before the step, and isn't in one of the states 24, 20 and 21, he is hit: the halfword at +1770h of him is 2, the one at +1772h the heading, the byte at
//              +1758h 16, and the halfwords at +1774h and +1776h the number and the animation of the actor. After that, after 241 frames, or when firstWall says there was a wall, by the halfword at +4 of what it returns, comes the last stage. But as soon as x was -4595 or more before a step it is over the frame after, if none of those comes in the same one: that is where the room of the fight ends, I think.
//   it gets flat   for 16 frames, and then it is over
// With bit 10 of the word at +0ae8h of the scene set it doesn't grow, move or get flat, and the halfword of the wall becomes -1 when it flies. Nothing goes on while the highest bit of the actor's flags is set.
// A ring's distance from the middle is the sine of 256 times its number, 1 to 4, times the size, times the screen's distance divided by the depth of the place; while it gets flat the sine goes to 1024 times the number, so the rings are evenly apart. In the picture they always are, by a quarter of the size, times the same. A depth that is less than the screen's distance counts as that.
// Twelve triangles in the middle, 32 bytes each, and three rings of twelve quadrilaterals of 40 bytes, in the usual brightness, and the packet that copies in front of them, go into the entry a quarter of the depth of the place of the ordering table, when that depth is above zero. They are on its own stack for each frame buffer.
//
// Side effects: those, and the library's matrix. Returns nothing.

using namespace game;

namespace {

template <s32 speed>
void show(s32 frames, u32 thrower) {
    enum { GROWS, FLIES, GETS_FLAT, IS_OVER };
    constexpr s32 sides = 12;
    const Stack stack(3944);
    const u32 fans = stack.address(), nets = fans + 768, copies = fans + 3648, place = fans + 3696, onScreen = fans + 3704, area = fans + 3712, rest = fans + 3752, heading = fans + 3756;
    const Actor actor{thrower};
    library::loadMatrix(0);
    library::turnMatrixAround(read<s16>(thrower + 0x1814), 'y');
    const u32 looks = read<u32>(0x801eb560);
    const auto begins = [&](u32 k) -> u16 { return read<u32>(thrower + 0x9b8 + k * 4) + (read<s16>(looks + 4 + k * 6) * 5 >> 6); };
    setPoint(place, begins(0), begins(1), begins(2));
    write<s32>(heading, read<s16>(thrower + 0x1814));
    const auto prepare = [](u32 primitive, u8 length, u8 command) {
        write<u8>(primitive + 3, length);
        write<u8>(primitive + 7, command);
        for (u32 k = 4; k < 7; k++) write<u8>(primitive + k, 128);
        write<u16>(primitive + 22, 280);
    };
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < sides; i++) prepare(fans + buffer * 384 + i * 32, 7, 36);
        for (s32 i = 0; i < 3 * sides; i++) prepare(nets + buffer * 1440 + i * 40, 9, 44);
    }
    s32 stage = GROWS, size = 0, time = 0;
    u32 wall = 0;
    const auto stands = [] { return effectFlags() & 0x400; };
    const auto step = [&] {
        const s16 x = read<s16>(place), z = read<s16>(place + 4);
        write<u16>(place, read<u16>(place) + library::rsin(read<s32>(heading)) * speed / 4096);
        write<u16>(place + 4, read<u16>(place + 4) + library::rcos(read<s32>(heading)) * speed / 4096);
        wall = firstWall(x, z, Ptr<s16>(place), Ptr<s16>(place + 4));
    };
    const auto hits = [&](s32 squared) {
        const u32 player = c_actors.address();
        const u16 state = read<u16>(player + 0x185c);
        if (state == 24 || state == 20 || state == 21 || library::squareRoot0(squared) >= 320) return false;
        write<u16>(player + 0x1770, 2);
        write<u16>(player + 0x1772, read<u16>(heading));
        write<u8>(player + 0x1758, 16);
        write<u16>(player + 0x1774, read<u16>(thrower));
        write<u16>(player + 0x1776, read<u16>(thrower + 0x72));
        return true;
    };
    // How round it is, in sixteenths.
    const auto draw = [&](s32 round, s32 distance, s32 far) {
        const s32 depth = far < distance ? distance : far, buffer = frameBuffer();
        const u32 table = tableEntry(far >> 2), fan = fans + buffer * 384, net = nets + buffer * 1440;
        const u16 middleX = read<u16>(onScreen), middleY = read<u16>(onScreen + 2);
        const auto radius = [&](s32 ring) {
            const s32 even = ring * 1024;
            return ((library::rsin(ring * 256) - even) * round / 16 + even) * size / 4096 * distance / depth;
        };
        // One corner, for the side it begins and the one it ends.
        const auto put = [&](u32 begins, u32 ends, s32 ring, s32 angle) {
            const s32 sine = library::rsin(angle), cosine = library::rcos(angle), far = radius(ring), texels = size * ring / 4 * distance / depth;
            for (u32 at : {begins, ends}) {
                write<u16>(at, middleX + (far * sine >> 12));
                write<u16>(at + 2, middleY + (far * cosine >> 12));
                write<u8>(at + 4, (texels * sine >> 12) + 64);
                write<u8>(at + 5, (texels * cosine >> 12) + 64);
            }
        };
        for (s32 i = 0; i < sides; i++) {
            const u32 side = fan + i * 32, next = fan + (i + 1) % sides * 32;
            write<u16>(side + 8, middleX);
            write<u16>(side + 10, middleY);
            write<u8>(side + 12, 64);
            write<u8>(side + 13, 64);
            put(side + 16, next + 24, 1, i * 4096 / sides);
            library::addPrim(table, side);
        }
        for (s32 ring = 1; ring < 4; ring++) {
            const u32 first = net + (ring - 1) * 480;
            for (s32 i = 0; i < sides; i++) {
                const u32 side = first + i * 40, next = first + (i + 1) % sides * 40;
                const s32 angle = i * 4096 / sides;
                put(side + 8, next + 24, ring, angle);
                put(side + 16, next + 32, ring + 1, angle);
                library::addPrim(table, side);
            }
        }
        const u32 copy = copies + buffer * 24;
        write<u16>(area, middleX - 64);
        write<u16>(area + 2, middleY + buffer * 240 - 64);
        write<u16>(area + 4, 128);
        write<u16>(area + 6, 128);
        call(0x8017d420, copy, area, 512, 256);
        library::addPrim(table, copy);
    };
    runEffect([&] {
        if (actor.flags() & 0x80000000) return true;
        useView();
        const s32 distance = library::screenDistance(), depth = library::projectPoint(place, onScreen, rest, rest);
        if (stage == IS_OVER) return false;
        s32 round = 16;
        if (stage == GROWS) {
            const s32 more = (60 - size) / 3;
            if (more <= 0) {
                time = 0;
                stage = FLIES;
                step();
            } else if (!stands()) {
                size += more;
            }
        } else if (stage == FLIES) {
            size = 60;
            bool isHit = false;
            if (!stands()) {
                const bool turns = frames != 0;
                if (turns) frames--;
                const s32 squared = turnToPlayer(Ptr<u16>(heading), turns ? 8 : 0, 1024, Ptr<s16>(place));
                if (read<s16>(place) >= -4595) stage = IS_OVER;
                time++;
                step();
                isHit = hits(squared);
            } else {
                write<u16>(wall + 4, 0xffff);
            }
            if (isHit || time >= 241 || read<s16>(wall + 4) >= 0) {
                time = 16;
                stage = GETS_FLAT;
            }
        } else {
            if (!stands()) time--;
            if (time <= 0) stage = IS_OVER;
            round = time;
        }
        if (depth > 0) draw(round, distance, depth);
        return true;
    });
}

void throwLens(s32 frames, u32 actor) { show<200>(frames, actor); }

// Isn't as fast.
void throwLensBroken(s32 frames, u32 actor) { show<190>(frames, actor); }

}  // namespace

PORT(0x80157634, throwLens, throwLensBroken)
