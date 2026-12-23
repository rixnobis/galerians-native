#include "mesh.h"
#include "registry.h"

// 80187df4  void setUpDrawing()
//
// What the functions for matrices, light and shapes begin with. All 1024 bytes of the scratchpad become 0, and 19 words say what is where in it: the stack of matrices at the beginning, 144h bytes behind that the colour of things, then eight matrices, the camera's from 148h on, 32 bytes apart, and smaller things from 248h on. The halfword at +2 of the stack becomes 0, and the second and third word of the size for setLens (8018842ch), at 801e257ch, 4096.
// resetMatrix (80187420h) gets the matrix at 1c8h and the one at 208h, the one for places, and 80187450h, all 0, those at 1a8h and 1e8h, for where the lights come from and their colours.
// The middle of the screen is half of its width and height, the words at 80193e30h and 80193e34h, by 8018c008h. SetDispMask(1) (80178c84h) switches the picture on, ClearImage (80178ea0h) makes the rectangle at 801acab8h black, and DrawSync(0) (80178d1ch) waits for that. 8018669ch gets what root counter 2 says, by GetRCnt (8017e0fch).
//
// 80187450  void clearMatrix(Matrix* matrix)
//
// Makes all 32 bytes 0.
//
// 8018c008  void setMiddle(s32 x, s32 y)
//
// Sets the middle of the screen, control registers 24 and 25 of the GTE, in 65536ths.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 words>
void clear(Ptr<u32> matrix) {
    for (u32 i = 0; i < words; i++) matrix[i] = 0;
}
void clearMatrix(Ptr<u32> matrix) { clear<8>(matrix); }
void clearMatrixBroken(Ptr<u32> matrix) { clear<7>(matrix); }

template <u32 bits>
void set(s32 x, s32 y) {
    gte::setControl(24, x << bits);
    gte::setControl(25, y << bits);
}
void setMiddle(s32 x, s32 y) { set<16>(x, y); }
void setMiddleBroken(s32 x, s32 y) { set<15>(x, y); }

struct Place {
    u32 word, at;
};

template <s32 whole>
void setUp() {
    constexpr u32 scratchpad = 0x1f800000;
    for (u32 i = 0; i < 1024; i += 4) write<u32>(scratchpad + i, 0);
    constexpr Place places[] = {{0x801eb544, 0},     {0x801e2590, 0x144}, {0x801eb574, 0x148}, {0x801eb560, 0x168}, {0x801eb56c, 0x188}, {0x801eb55c, 0x1a8}, {0x801eb558, 0x1c8},
                                {0x801eb554, 0x1e8}, {0x801e2588, 0x208}, {0x801eb564, 0x228}, {0x801eb540, 0x248}, {0x801e2574, 0x250}, {0x801eb548, 0x260}, {0x801eb54c, 0x270},
                                {0x801eb550, 0x280}, {0x801e2594, 0x290}, {0x801e2598, 0x294}, {0x801e259c, 0x298}, {0x801eb568, 0x29c}};
    for (const Place& place : places) write<u32>(place.word, scratchpad + place.at);
    write<u32>(0x801e257c, whole);
    write<u32>(0x801e2580, whole);
    call(0x80187420, scratchpad + 0x1c8);
    call(0x80187420, scratchpad + 0x208);
    call(0x80187450, scratchpad + 0x1a8);
    call(0x80187450, scratchpad + 0x1e8);
    call(0x8018c008, read<s32>(0x80193e30) / 2, read<s32>(0x80193e34) / 2);
    call(0x80178c84, 1);
    library::clearImage(0x801acab8, 0, 0, 0);
    library::drawSync(0);
    call(0x8018669c, call<u32>(0x8017e0fc, 0xf2000002u));
}

void setUpDrawing() { setUp<4096>(); }
void setUpDrawingBroken() { setUp<4095>(); }

}  // namespace

PORT(0x80187450, clearMatrix, clearMatrixBroken)
PORT(0x8018c008, setMiddle, setMiddleBroken)
PORT(0x80187df4, setUpDrawing, setUpDrawingBroken)
