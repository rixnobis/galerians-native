#include "ported.h"
#include "registry.h"

// 80144718  void lightThingWhole(const Thing* thing)
//
// Sets up the light for a thing that isn't an actor, like the first part of lightActor (80144a3ch): its colour, the three bytes at +9b0h, the light that is everywhere, those at +9b4h, and the three lights with lightThing (80144400h).
//
// Side effects: the library's, and lightThing's. Returns nothing.

using namespace game;

namespace {

template <u32 ambientAt>
void light(u32 thing) {
    const Ptr<u8> colour{thing + 0x9b0}, ambient{thing + ambientAt};
    library::setColour(colour[0], colour[1], colour[2]);
    library::setAmbientLight(ambient[0], ambient[1], ambient[2]);
    lightThing(thing);
}

}  // namespace

void game::lightThingWhole(u32 thing) { light<0x9b4>(thing); }

namespace {

// Has the same colour for both.
void lightThingWholeBroken(u32 thing) { light<0x9b0>(thing); }

}  // namespace

PORT(0x80144718, lightThingWhole, lightThingWholeBroken)
