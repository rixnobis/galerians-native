#include "ported.h"
#include "registry.h"

// 8012391c  void setCamera()
//
// Points the camera by the zone the scene is in: calls 801885c8h with seven numbers out of the zone's record, 20 bytes in the list whose address is at +14h of the scene: the six signed halfwords from +6 on and then the unsigned one at +0. By the look of it the first three are where
// it is, the next where it looks and the last one is how far away the picture is.
//
// Side effects: those of that function. Returns nothing.

using namespace game;

namespace {

template <u32 size>
void point() {
    const Scene scene = *c_scene;
    const u32 record = scene.zoneData() + scene.zone() * size;
    const Ptr<s16> numbers{record + 6};
    library::lookFrom(numbers[0], numbers[1], numbers[2], numbers[3], numbers[4], numbers[5], read<u16>(record));
}

}  // namespace

void game::setCamera() { point<20>(); }

namespace {

// Takes the record to be shorter.
void setCameraBroken() { point<18>(); }

}  // namespace

PORT(0x8012391c, setCamera, setCameraBroken)
