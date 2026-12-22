#include "ported.h"
#include "registry.h"

// 80129c28  void loadTexts(const u32* part)
//
// Reads the file for the part of the game the word at the address given says, 0 to 3, from the archive at 801ace30h: one of the four numbers in the words at 80191450h. It goes to the address in the word at 80191448h (loadAnyhow, 8011c454h), which is copied to the one at 8019144ch then.
// The first time that address is zero, and a block is allocated (801855b4h) that is big enough for the biggest of the four, by 8018e604h.
// That these are texts is a guess, by the neighbours at 80129bb8h and the text functions around here.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 files>
void load(Ptr<u32> part) {
    const Ptr<u32> numbers{0x80191450};
    const Ref<u32> block(0x80191448);
    if (!block) {
        s32 biggest = 0;
        for (s32 i = 0; i < files; i++) {
            const s32 size = library::sizeOfFile(0x801ace30, numbers[i]);
            if (size > biggest) biggest = size;
        }
        write<u32>(block.address(), library::allocate(biggest));
    }
    loadAnyhow(0x801ace30, numbers[part[0]], block);
    write<u32>(0x8019144c, block);
}

}  // namespace

void game::loadTexts(Ptr<u32> part) { load<4>(part); }

namespace {

// Looks at the first only.
void loadTextsBroken(Ptr<u32> part) { load<1>(part); }

}  // namespace

PORT(0x80129c28, loadTexts, loadTextsBroken)
