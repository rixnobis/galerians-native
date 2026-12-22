#include "ported.h"
#include "registry.h"

// 801495f4  void setView(const Scene* scene)
//
// What setCamera (8012391ch) does, with the zone of the scene it is given, and before that a call of 8018842ch with the two unsigned halfwords at +2 and +4 of the same record. That function doesn't take less than 20 for the first; by that and by what it is next to, the two are how near and how far things
// are drawn.
//
// Side effects: those of the library. Returns nothing.

using namespace game;

namespace {

template <u32 first>
void point(Ptr<Scene> pointer) {
    const Scene scene = *pointer;
    const u32 record = scene.zoneData() + scene.zone() * 20;
    call(0x8018842c, read<u16>(record + first), read<u16>(record + 4));
    const Ptr<s16> numbers{record + 6};
    library::lookFrom(numbers[0], numbers[1], numbers[2], numbers[3], numbers[4], numbers[5], read<u16>(record));
}

}  // namespace

void game::setView(Ptr<Scene> scene) { point<2>(scene); }

namespace {

// Takes the first number twice.
void setViewBroken(Ptr<Scene> scene) { point<0>(scene); }

}  // namespace

PORT(0x801495f4, setView, setViewBroken)
