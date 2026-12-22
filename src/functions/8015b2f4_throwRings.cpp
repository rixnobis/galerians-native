#include "effects.h"
#include "registry.h"

// 8015b2f4  void throwRings(u32 unknown, const Actor* actor)
//
// An effect (see effects.h) of an actor, a boss by its use: six rings go up from the floor 1000 in front of it, two after two, and throw the player down. The first argument isn't looked at.
// The six places are 330, 660 and 990 of 4096 to each side of where the actor looks, by its heading at +1814h, from its place at +17c8h, at height 0. Each has a number that starts at 256, 448 and 640 and goes down by 32 a frame, unless bit 10 of the word at +0ae8h of the scene is set.
// In the frame in which it is 256 before that
//   if the actor is number 1, startEffect (80124624h) with 4, for every other one, and for all a sound with playNoteAt (80130cfch) from the bank at the address at +1834h of the actor, at that place: tone 0, program 2, key 53 and volume 127
//   if the player isn't in one of the states 24, 20 and 21 and less than 600 from the place, without the height, he is hit: the halfword at +1770h of him is 2, the one at +1772h the angle ratan2 makes of the distances for x and z, which stay behind where the word at 801eb548h points, the byte at +1758h 17, and the halfwords at +1774h and +1776h the number and the animation of the actor
// While it is between 1 and 255 the ring is there, with eight sides: the lower edge on the floor, twice what it has lost from the middle, as bright as the number is, and the upper one 96 further out, three quarters of the number higher, and black. Each side is a shaded quadrilateral that blends, 36 bytes, in the entry a quarter of the depth of the upper point it begins with and 12 of the ordering table.
// When all six have come to zero, and one more frame has gone by, it is over. If the first frame of all is one in which it waits, by bit 7 of the word at +0ae8h, that is asked with what is on the stack.
// On its own stack for each frame buffer the 48 sides, and a drawing mode that is made and not used.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 program>
void show(u32 thrower) {
    constexpr s32 rings = 6, sides = 8;
    const Stack stack(3680);
    const u32 places = stack.address(), quads = places + 48, modes = places + 3504, point = places + 3528, onScreen = places + 3536, rest = places + 3584, ended = places + 3600;
    const u32 player = c_actors.address();
    s32 left[rings] = {256, 256, 448, 448, 640, 640};
    for (s32 i = 0; i < rings; i++) {
        const s32 aside = (i / 2 + 1) * 330;
        const auto angle = [&] { return read<s16>(thrower + 0x1814) + (i & 1 ? -aside : aside); };
        const u16 x = (read<s32>(thrower + 0x17c8) + library::rsin(angle()) * 1000) / 4096;
        const u16 z = (read<s32>(thrower + 0x17d0) + library::rcos(angle()) * 1000) / 4096;
        setPoint(places + i * 8, x, 0, z);
    }
    for (s32 buffer = 0; buffer < 2; buffer++) {
        for (s32 i = 0; i < rings * sides; i++) setBlended(quads + buffer * 1728 + i * 36, 8, 56);
        library::setDrawMode(modes + buffer * 12, 0, 0, 32, 0);
    }
    const auto hit = [&](u32 place) {
        const u16 state = read<u16>(player + 0x185c);
        if (state == 24 || state == 20 || state == 21) return;
        const s32 x = read<s32>(player + 0x218) - read<s16>(place), z = read<s32>(player + 0x220) - read<s16>(place + 4);
        const Ptr<s32> difference{read<u32>(0x801eb548)};
        difference[0] = x;
        difference[2] = z;
        if (library::squareRoot0(x * x + z * z) >= 600) return;
        const Ptr<s32> kept{read<u32>(0x801eb548)};
        write<u16>(player + 0x1770, 2);
        write<u16>(player + 0x1772, library::ratan2(kept[0], kept[2]));
        write<u8>(player + 0x1758, 17);
        write<u16>(player + 0x1774, read<u16>(thrower));
        write<u16>(player + 0x1776, read<u16>(thrower + 0x72));
    };
    const auto drawRing = [&](s32 which) {
        const u32 place = places + which * 8, first = quads + frameBuffer() * 1728 + which * 288;
        const s32 now = left[which];
        useView();
        for (s32 i = 0; i < sides; i++) {
            const u32 quad = first + i * 36, next = first + (i + 1) % sides * 36;
            const s32 angle = i * 4096 / sides;
            for (u32 k = 0; k < 8; k += 4) write<u32>(point + k, read<u32>(place + k));
            const auto move = [&](s32 far) {
                write<u16>(point, read<u16>(point) + (far * library::rsin(angle) >> 12));
                write<u16>(point + 4, read<u16>(point + 4) + (far * library::rcos(angle) >> 12));
            };
            const auto put = [&](u32 begins, u32 ends) {
                const s32 depth = library::projectPoint(point, onScreen, rest, rest);
                for (u32 k = 0; k < 4; k += 2) {
                    write<u16>(next + ends + k, read<u16>(onScreen + k));
                    write<u16>(quad + begins + k, read<u16>(onScreen + k));
                }
                return depth;
            };
            move((256 - now) * 2);
            put(8, 24);
            write<u16>(point + 2, read<u16>(point + 2) + (now * 96 >> 7));
            move(96);
            const s32 depth = put(16, 32);
            setCornerColour(quad, 0, now, now, now);
            setCornerColour(quad, 1, 0, 0, 0);
            setCornerColour(quad, 2, now, now, now);
            setCornerColour(quad, 3, 0, 0, 0);
            library::addPrim(tableEntry((depth >> 2) + 12), quad);
        }
    };
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80)) {
            write<u16>(ended, 0);
            for (s32 i = 0; i < rings; i++) {
                const u32 place = places + i * 8;
                if (!(effectFlags() & 0x400)) {
                    if (left[i] == 256) {
                        if (read<s16>(thrower) == 1) {
                            if (i & 1) startEffect(4);
                            playNoteAt(Ptr<Bank>(read<u32>(thrower + 0x1834)), 0, program, 53, -1, read<s16>(place), read<s16>(place + 4), 127);
                        }
                        hit(place);
                    }
                    if (left[i] > 0) {
                        left[i] -= 32;
                    } else {
                        write<u16>(ended, read<u16>(ended) + 1);
                    }
                }
                if (left[i] > 0 && left[i] < 256) drawRing(i);
            }
        }
        library::nextFrame();
        if (read<s16>(ended) >= rings) break;
    }
    endEffect();
}

void throwRings(u32, u32 actor) { show<2>(actor); }

// Another sound.
void throwRingsBroken(u32, u32 actor) { show<3>(actor); }

}  // namespace

PORT(0x8015b2f4, throwRings, throwRingsBroken)
