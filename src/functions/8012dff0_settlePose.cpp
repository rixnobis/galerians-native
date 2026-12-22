#include "ported.h"
#include "registry.h"

// 8012dff0  void settlePose(Actor* actor)
//
// Takes the pose an actor is in for the one to go to: copies the angles at +0c0h of its parts, three halfwords, to those at +0d4h, for all sixteen. Those of part 1 are worked out instead: the matrix at the address in the word at 801eb558h, turned around y by the halfword at +1816h of the actor, or
// by the opposite of it when bit 0 of its flags isn't set, and then by the angles themselves; the angles at +0d4h become those of the result (80187d5ch). For that the matrix on top of the library's stack is replaced, after pushing it, and popped at the end.
// Before that bit 7 of the flags becomes what bit 2 is, and both halfwords at +17b8h become 6 with bit 6 of the flags set and 10 without.
// The angle is a signed one of 12 bits, from -2048 to 2047.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

template <u32 forward>
void settle(u32 actor) {
    const Ref<u32> flags(actor + 0x1858);
    const u32 source = read<u32>(0x801eb558), top = read<u32>(0x801eb560);
    write<u32>(actor + 0x1858, flags & 4 ? flags | 0x80 : flags & ~0x80u);
    const u16 steps = flags & 0x40 ? 6 : 10;
    write<u16>(actor + 0x17ba, steps);
    write<u16>(actor + 0x17b8, steps);
    library::pushMatrix();
    for (s32 i = 0; i < 16; i++) {
        const u32 part = actor + 0x88 + i * 244;
        if (i != 1) {
            for (u32 k = 0; k < 6; k += 2) write<u16>(part + 0xd4 + k, read<u16>(part + 0xc0 + k));
            continue;
        }
        for (u32 k = 0; k < 32; k += 4) write<u32>(top + k, read<u32>(source + k));
        const s32 heading = read<u16>(actor + 0x1816);
        const s32 angle = (flags & forward ? heading : -heading) & 0xfff;
        library::rotateY(angle - ((angle & 0x800) << 1), read<u32>(0x801eb560));
        library::turnMatrix(part + 0xc0);
        library::anglesOf(part + 0xd4, read<u32>(0x801eb560));
    }
    library::popMatrix();
}

}  // namespace

void game::settlePose(u32 actor) { settle<1>(actor); }

namespace {

// Looks at bit 1 for the direction.
void settlePoseBroken(u32 actor) { settle<2>(actor); }

}  // namespace

PORT(0x8012dff0, settlePose, settlePoseBroken)
