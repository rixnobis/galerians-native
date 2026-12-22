#include "ported.h"
#include "registry.h"

// 80144a3c  void lightActor(Actor* actor)
//
// Sets up the light an actor is drawn with, and what hangs on it. First its colour, by the three bytes at +14h, and the light that is everywhere, by those at +18h.
// With bit 16 of its flags set all three lights are off. Else, when the halfword at 8019312ch isn't zero, there is one, a grey of 127 from (-1000, 800, -1000), and the other two are off; and otherwise it is placeLights (80144780h), with what is at +1ch of the actor.
// Then, unless bit 31 of the flags is set, the eight slots attach (80144ff8h) fills, from +1880h on, 8 bytes each, a function and a number: for every one whose number isn't -1 the function is called, with the scene, the actor and the number.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 grey>
void light(u32 actor) {
    const auto flags = [&] { return read<u32>(actor + 0x1858); };
    const Ptr<u8> colour{actor + 0x14}, ambient{actor + 0x18};
    library::setColour(colour[0], colour[1], colour[2]);
    library::setAmbientLight(ambient[0], ambient[1], ambient[2]);
    if (flags() & 0x10000) {
        for (s32 i = 0; i < 3; i++) library::switchLight(i, 0);
    } else if (read<s16>(0x8019312c)) {
        library::switchLight(1, 0);
        library::switchLight(2, 0);
        library::setLight(0, -1000, 800, -1000, grey, grey, grey);
        library::switchLight(0, 1);
    } else {
        placeLights(actor, actor + 0x1c);
    }
    if (flags() & 0x80000000) return;
    for (s32 i = 0; i < 8; i++) {
        const u32 slot = actor + 0x1880 + i * 8;
        const s16 number = read<s16>(slot + 4);
        if (number != -1) call(read<u32>(slot), c_scene, actor, number);
    }
}

}  // namespace

void game::lightActor(u32 actor) { light<127>(actor); }

namespace {

void lightActorBroken(u32 actor) { light<128>(actor); }

}  // namespace

PORT(0x80144a3c, lightActor, lightActorBroken)
