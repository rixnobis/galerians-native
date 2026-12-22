#include "ported.h"
#include "registry.h"

// 8012eae8  void addShape(u32, List* list, const Shape* shape)
//
// Adds a shape to a list of them: its kind and, for kinds 0 to 3, the address of its data, 12 bytes each, behind the ones there are. The signed low half of the first word of the list is how many that is, and the second word where they are. The count goes up by one, as a whole word, and
// the list becomes that of the room, by setShapes. What comes from another kind of shape is just the kind.
// The first argument isn't used.
//
// 80121194  void setShapes(s32 count, Shape* shapes)
//
// Sets the two words at 801adb64h and 801adb60h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void setShapes(s32 count, u32 shapes) {
    write<s32>(0x801adb64, count);
    write<u32>(0x801adb60, shapes);
}

// The other way round.
void setShapesBroken(s32 count, u32 shapes) {
    write<s32>(0x801adb60, count);
    write<u32>(0x801adb64, shapes);
}

template <u32 last>
void add(u32 list, Ptr<u32> shape) {
    const s16 count = read<s16>(list);
    const Ptr<u32> entry{read<u32>(list + 4) + count * 12};
    entry[0] = shape[0];
    if (shape[0] <= last) entry[1] = shape[1];
    write<s32>(list, count + 1);
    setShapes(count + 1, read<u32>(list + 4));
}

}  // namespace

void game::addShape(u32, u32 list, Ptr<u32> shape) { add<3>(list, shape); }

namespace {

// Forgets the circle.
void addShapeBroken(u32, u32 list, Ptr<u32> shape) { add<2>(list, shape); }

}  // namespace

PORT(0x80121194, setShapes, setShapesBroken)
PORT(0x8012eae8, addShape, addShapeBroken)
