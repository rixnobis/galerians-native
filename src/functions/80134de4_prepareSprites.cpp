#include "ported.h"
#include "registry.h"

// 80134de4  void prepareSprites(Slot* slots, s16 page)
//
// Sets up GPU primitives that others fill in later, like drawIconStrip (80136148h). First 58 slots of 64 bytes: two copies of a 20-byte sprite, a textured rectangle of any size, opaque and with colour 128, then
// at +28h two copies of a 12-byte drawing mode command for the texture page given. The original does them as 43, 12 and 3.
// Then the four textured quadrilaterals of 40 bytes at 801c0fa0h, semi-transparent and with colour 128.
// The library's SetShadeTex, SetSemiTrans and SetDrawMode are used on them.
//
// Side effects: the length and command bytes and the colour of each primitive, and the two words of each mode command. Returns nothing.

using namespace game;

namespace {

void prepare(u32 primitive, u8 length, u8 command, s32 transparent) {
    write<u8>(primitive + 3, length);
    write<u8>(primitive + 7, command);
    call(0x8017d310, primitive, 0);
    call(0x8017d2e0, primitive, transparent);
    for (u32 channel = 4; channel < 7; channel++) write<u8>(primitive + channel, 128);
}

template <s32 count>
void prepareAll(u32 slots, s16 page) {
    for (s32 i = 0; i < count; i++) {
        for (s32 copy = 0; copy < 2; copy++) {
            const u32 slot = slots + i * 64;
            prepare(slot + copy * 20, 4, 0x64, 0);
            call(0x8017d4b0, slot + 40 + copy * 12, 0, 0, page, 0);
        }
    }
    for (u32 i = 0; i < 4; i++) prepare(0x801c0fa0 + i * 40, 9, 0x2c, 1);
}

}  // namespace

void game::prepareSprites(u32 slots, s16 page) { prepareAll<58>(slots, page); }

namespace {

// Is one slot short.
void prepareSpritesBroken(u32 slots, s16 page) { prepareAll<57>(slots, page); }

}  // namespace

PORT(0x80134de4, prepareSprites, prepareSpritesBroken)
