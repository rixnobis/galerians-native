#include "ported.h"
#include "registry.h"

// 80164168  s32 showPicture(s32 depth)
//
// Draws a picture in the middle of the screen that unfolds, stays and fades, one step a call, and returns 1 once it is over, without drawing, and 0 before.
// Its state is in halfwords: the step at 801cb49ch, width and height at 801cb498h and 801cb49ah, the shade at 801cb49eh and a countdown at 801cb4a0h. The word at 801cb4b4h has the address of the picture's
// header, its full size: width at +4 in units of 4 pixels, height at +6.
//   step 0   width 0, height 2; next step
//   step 1   grows, see below; the shade goes up by 4 while it is under 124, else next step
//   step 2   grows; when both are full the countdown is set to 90; next step. The library's SetSemiTrans(primitive, 0) either way
//   step 3   counts down to 0; then sets bit 7 of the scene's word at +0ae8h, gives the four actors handler 0 (setHandler, 8013b7b4h) and bit 17 of their flags, and goes to the next step
//   step 4   the height goes up by 4 and the shade down by 4, or from under 5 to 0 and on to the next step; SetSemiTrans(primitive, 1)
//   step 5   over
// Growing: the width by 4 until it is within 4 of the full one, then it is that, and in the calls from then on the height in the same way by 2. Any other step only draws.
// The primitive is a textured quad of 40 bytes, one of two at 801cbf48h, by the word at 801e258ch. It gets the shade in its three colours and its corners around (160, 120), and AddPrim links it at that
// depth of the table at +70h of what the word at 801eb578h points at.
//
// Side effects: those. The textures of the primitive were set up elsewhere.

using namespace game;

namespace {

const u32 WIDTH = 0x801cb498, HEIGHT = 0x801cb49a, STEP = 0x801cb49c, SHADE = 0x801cb49e, COUNTDOWN = 0x801cb4a0;

void add(u32 place, s32 value) { write<u16>(place, read<u16>(place) + value); }

// Goes toward the limit by that much, and says whether it is there.
bool grow(u32 place, s32 limit, s32 by) {
    if (read<s16>(place) < limit - by) {
        add(place, by);
        return false;
    }
    write<u16>(place, limit);
    return true;
}

bool growBoth() {
    const u32 picture = read<u32>(0x801cb4b4);
    return grow(WIDTH, read<s16>(picture + 4) * 4, 4) && grow(HEIGHT, read<s16>(picture + 6), 2);
}

template <s32 stay>
s32 show(s32 depth) {
    const u32 table = read<u32>(read<u32>(0x801eb578) + 0x70) + depth * 4;
    const u32 primitive = 0x801cbf48 + read<u32>(0x801e258c) * 40;
    switch (read<s16>(STEP)) {
        case 0:
            write<u16>(WIDTH, 0);
            write<u16>(HEIGHT, 2);
            add(STEP, 1);
            break;
        case 1:
            growBoth();
            add(read<s16>(SHADE) < 124 ? SHADE : STEP, read<s16>(SHADE) < 124 ? 4 : 1);
            break;
        case 2:
            if (growBoth()) {
                write<u16>(COUNTDOWN, stay);
                add(STEP, 1);
            }
            library::setSemiTrans(primitive, 0);
            break;
        case 3:
            if (read<s16>(COUNTDOWN) > 0) {
                add(COUNTDOWN, -1);
                break;
            }
            (*c_scene).flags() |= 0x80;
            for (s32 i = 0; i < 4; i++) setHandler(Ptr<u8>((c_actors + i).address()), 0);
            setFlag17OnAll();
            add(STEP, 1);
            break;
        case 4:
            add(HEIGHT, 4);
            if (read<s16>(SHADE) < 5) {
                write<u16>(SHADE, 0);
                add(STEP, 1);
            } else {
                add(SHADE, -4);
            }
            library::setSemiTrans(primitive, 1);
            break;
        case 5:
            return 1;
    }
    const s16 width = read<s16>(WIDTH), height = read<s16>(HEIGHT);
    const u16 left = 160 - width / 2, top = 120 - height / 2;
    for (s32 i = 0; i < 3; i++) write<u8>(primitive + 4 + i, read<u8>(SHADE));
    for (s32 i = 0; i < 4; i++) {
        write<u16>(primitive + 8 + i * 8, i & 1 ? left + width : left);
        write<u16>(primitive + 10 + i * 8, i & 2 ? top + height : top);
    }
    library::addPrim(table, primitive);
    return 0;
}

}  // namespace

s32 game::showPicture(s32 depth) { return show<90>(depth); }

namespace {

// Stays for one frame less.
s32 showPictureBroken(s32 depth) { return show<89>(depth); }

}  // namespace

PORT(0x80164168, showPicture, showPictureBroken)
