#include "ported.h"
#include "registry.h"

// 8013d8dc  int isInTrigger(const Thing* thing)
//
// Returns 1 when the thing stands inside the one current trigger rectangle, 0 otherwise.
//   801c175ch  signed halfword, which room or area the trigger belongs to; negative means there is no trigger
//   801c1758h  address of the rectangle: four signed halfwords, x, z, width, depth
//   801af319h  unsigned byte, which one is current; it has to equal the trigger's
//   thing+004h signed halfword, -1 means the thing doesn't count
//   thing+218h and thing+220h, 32-bit signed, its position on the two axes
// The borders are outside on all four sides.
//
// Side effects: none. What the numbers mean (room, trigger) is read into them from the way they are compared.

using namespace game;

namespace {

struct Standing : View {
    static constexpr u32 c_size = 0x224;  // at least
    FIELD(s16, kind, 0x004)
    FIELD(s32, x, 0x218)
    FIELD(s32, z, 0x220)
};

struct Rectangle : View {
    static constexpr u32 c_size = 8;
    FIELD(s16, x, 0)
    FIELD(s16, z, 2)
    FIELD(s16, width, 4)
    FIELD(s16, depth, 6)
};

template <s32 border>
s32 test(Ptr<Standing> thing) {
    const s32 room = read<s16>(0x801c175c);
    if (room < 0) return 0;
    if ((*thing).kind() == -1) return 0;
    if (room != read<u8>(0x801af319)) return 0;
    const Rectangle r = *Ptr<Rectangle>(read<u32>(0x801c1758));
    const s32 x = (*thing).x(), z = (*thing).z();
    return (r.x() < x + border) && (x - border < r.x() + r.width()) && (r.z() < z + border) &&
           (z - border < r.z() + r.depth());
}

}  // namespace

s32 game::isInTrigger(u32 thing) { return test<0>(Ptr<Standing>(thing)); }

namespace {

// Counts the borders as inside.
s32 isInTriggerBroken(u32 thing) { return test<1>(Ptr<Standing>(thing)); }

}  // namespace

PORT(0x8013d8dc, isInTrigger, isInTriggerBroken)
