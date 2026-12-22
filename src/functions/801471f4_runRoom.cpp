#include "ported.h"
#include "registry.h"

// 801471f4  void runRoom(Scene* scene)
//
// A frame of the room the player is in: everything that moves, and most of what is drawn. In this order:
//   readButtons (8014751ch) with the history of buttons at +0aa0h of the scene and the player, and measureActors (80147700h).
//   drawStatus (80160dd0h), unless bit 27 of the scene's word at +0ae8h is set, with the charge at +182eh of the player, 0, whether that is the most, as timesTwoHundred (80146200h) gives it, but not for zero, and the charge again unless the halfword at +668h of the scene is set.
//     Then drawMap (8016296ch). For a player of kind 1 there is no status, and the map unless bit 30 of the actor's flags is set.
//   The halfword at +1780h of the player becomes zero, and resolveHits (801486a4h). updateMenu (8012906ch), always for the scene at 801af308h; its fourth argument isn't given, and is what is in $a3: what resolveHits gave testHits last, or what was left before.
//   The place 128 ahead of the player, by its heading, goes to the words at +17bch and +17c4h, without the fraction.
//   runHandler (8013b7e8h) for each of the four actors that exists, kind +4 not -1. Then the function at 801cad3ch, if there is one. runThing (80146a6ch) for the things from 801c7ac0h on, as many as the halfword at 8019315ah says, with the word at 801cad38h counting through them.
//   moveActor (8013b888h) for each actor that exists, and drawShadow (80149824h) after it, unless bit 15 or 22 of its flags is set. showThing (80146aa8h) for the things, the same way as before.
//   pickZone (80123be0h) for where the player is now, and setZone (801266e0h) when that isn't the zone at +11h of the scene.
//   The position in the history goes back by one of its 32.
//
// 80149320  void nothing()
// 80149328  void nothing2()
// 80149508  void nothing3()
//
// Empty. They are called behind drawStatus, the first two, and behind resolveHits.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void nothing() {}
void nothingBroken() { write<u32>(0x801cad38, 0); }
void nothing2() {}
void nothing2Broken() { write<u32>(0x801cad38, 0); }
void nothing3() {}
void nothing3Broken() { write<u32>(0x801cad38, 0); }

template <typename F>
void forThings(F f) {
    Ref<u32> thing{0x801cad38};
    thing = c_things.address();
    for (s32 i = 0; i < read<s16>(0x8019315a); i++) {
        f(u32(thing));
        thing += Thing::c_size;
    }
}

template <s32 reach>
void run(u32 scene) {
    const Actor player = *c_actors;
    const Ptr<Scene> pointer{scene};
    const Ptr<History> history{scene + 0xaa0};
    readButtons(history, c_actors);
    measureActors();
    if (player.kind() == 1) {
        if (!(player.flags() & 0x40000000)) drawMap(scene);
    } else if (!((*pointer).flags() & 0x08000000)) {
        const s16 charge = read<s16>(player.base + 0x182e);
        drawStatus(charge, 0, charge && charge == timesTwoHundred(), read<u16>(scene + 0x668) ? 0 : charge);
        drawMap(scene);
    }
    u32 a3 = leftoverA3();
    write<u16>(player.base + 0x1780, 0);
    resolveHitsOfAll(a3);
    updateMenu(c_scene, 0, 0, a3);

    const s16 heading = player.heading();
    write<u32>(player.base + 0x17bc, (player.position()[0] + library::rsin(heading) * reach) >> 12);
    write<u32>(player.base + 0x17c4, (player.position()[2] + library::rcos(heading) * reach) >> 12);
    for (s32 i = 0; i < 4; i++) {
        if (c_actors[i].kind() != -1) runHandler(pointer, c_actors + i);
    }
    if (const u32 function = read<u32>(0x801cad3c)) call(function);
    forThings([&](u32 thing) { runThing(pointer, Ptr<Thing>(thing)); });
    for (s32 i = 0; i < 4; i++) {
        const Actor actor = c_actors[i];
        if (actor.kind() == -1) continue;
        moveActor(scene, actor.base);
        if (!(actor.flags() & 0x408000)) drawShadow(actor.base);
    }
    forThings([&](u32 thing) { showThing(scene, thing); });
    const s16 zone = pickZone(Ptr<u8>(scene), player.position()[0] >> 12, player.position()[2] >> 12);
    if (zone != (*pointer).zone()) setZone(zone);
    (*history).position() = ((*history).position() + 31) % 32;
}

}  // namespace

void game::runRoom(u32 scene) { run<128>(scene); }

namespace {

// Looks half as far ahead.
void runRoomBroken(u32 scene) { run<64>(scene); }

}  // namespace

PORT(0x80149320, nothing, nothingBroken)
PORT(0x80149328, nothing2, nothing2Broken)
PORT(0x80149508, nothing3, nothing3Broken)
PORT(0x801471f4, runRoom, runRoomBroken)
