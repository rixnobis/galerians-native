#include "ported.h"
#include "registry.h"

// 80144ff8  int attach(Actor* actor, u32 what, s16 once)
//
// The actor has eight slots of 8 bytes at +1880h: a word, and a signed halfword at +4 that is negative when the slot is free and the slot's own number when it
// is taken. Puts what in the first free slot and returns its number, or -1 when all are taken.
// With once nonzero, first looks for a taken slot that already holds what, and returns its number without changing anything.
// When bit 15 of the flags at +1858h is set, returns -1 straight away.
//
// Side effects: the slot taken.

using namespace game;

namespace {

struct Slot : View {
    static constexpr u32 c_size = 8;
    FIELD(u32, what, 0)
    FIELD(s16, number, 4)
};

struct Holder : View {
    static constexpr u32 c_size = 0x18c0;  // at least
    FIELD(u32, flags, 0x1858)
    FIELD_ARRAY(Slot, slots, 0x1880)
};

template <bool checksTaken>
s32 put(Ptr<Holder> actor, u32 what, s16 once) {
    if ((*actor).flags() & 0x8000) return -1;
    const Ptr<Slot> slots = (*actor).slots();
    for (s32 i = 0; once && i < 8; i++) {
        if ((!checksTaken || slots[i].number() >= 0) && slots[i].what() == what) return i;
    }
    for (s32 i = 0; i < 8; i++) {
        if (slots[i].number() >= 0) continue;
        slots[i].what() = what;
        slots[i].number() = i;
        return i;
    }
    return -1;
}

}  // namespace

s32 game::attach(u32 actor, u32 what, s16 once) { return put<true>(Ptr<Holder>(actor), what, once); }

namespace {

// Takes what a free slot was left with for a match.
s32 attachBroken(u32 actor, u32 what, s16 once) { return put<false>(Ptr<Holder>(actor), what, once); }

}  // namespace

PORT(0x80144ff8, attach, attachBroken)
