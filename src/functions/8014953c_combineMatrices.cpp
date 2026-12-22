#include "ported.h"
#include "registry.h"

// 8014953c  void combineMatrices()
//
// Puts the two matrices whose addresses are in the words at 801eb574h and 801eb560h together, the first applied after the second, into the one at the address in the word at 801eb56ch, translation included, and loads the result into the GTE.
// The first is the view, it seems, the second where something is.
//
// Side effects: the matrix and the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 count>
void combine() {
    const auto view = [] { return read<u32>(0x801eb574); };
    const auto place = [] { return read<u32>(0x801eb560); };
    const auto result = [] { return read<u32>(0x801eb56c); };
    library::applyMatrix(view(), place() + 20, result() + 20);
    library::multiplyMatrix(view(), place(), result());
    for (s32 i = 0; i < count; i++) Ptr<u32>(result() + 20)[i] += Ptr<u32>(view() + 20)[i];
    library::setRotation(result());
    library::setTranslation(result());
}

}  // namespace

void game::combineMatrices() { combine<3>(); }

namespace {

// Forgets the depth.
void combineMatricesBroken() { combine<2>(); }

}  // namespace

PORT(0x8014953c, combineMatrices, combineMatricesBroken)
