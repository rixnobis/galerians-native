#include "ported.h"
#include "registry.h"

// 80123e0c  void* currentZoneData(const Scene* scene)
//
// Returns the address of the entry of the scene's current zone in a table of 20 bytes per zone whose address is the word at +14h, or 0 when the
// zone, the byte at +11h, isn't less than the number of zones, the byte at +10h.
//
// Side effects: none.

using namespace game;

namespace {

}  // namespace

u32 game::currentZoneData(Ptr<Scene> scene) {
    const Scene here = *scene;
    return here.zone() < here.zones() ? here.zoneData() + here.zone() * 20 : 0;
}

namespace {

// Lets one zone too many through.
u32 currentZoneDataBroken(Ptr<Scene> scene) {
    const Scene here = *scene;
    return here.zone() <= here.zones() ? here.zoneData() + here.zone() * 20 : 0;
}

}  // namespace

PORT(0x80123e0c, currentZoneData, currentZoneDataBroken)
