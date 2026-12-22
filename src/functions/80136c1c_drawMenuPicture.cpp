#include "game.h"
#include "ported.h"
#include "registry.h"

// 80136c1c  void drawMenuPicture(unused, const Picture* picture, u16 x, u16 y, u16 clut)
//
// Fills in a textured quad and hangs it on entry 7 of the current ordering table. The quad is one of two at 801c0fa0h, 80 bytes apart, picked by the word at
// 801e258ch. Picture is
//   +0 u16  texture page     +2 s16  left edge in video memory, in 16-bit units     +4 u8  top
//   +6 s16  width, in 16-bit units     +8 u16  height
// and the texture is 4 bits a pixel: a unit is four texels, so widths and the left edge's remainder by 64 are multiplied by four, on screen too.
// The texture's right and bottom edges are left plus width and top plus height, cut to 8 bits, so a picture that ends on the edge of the page
// wraps to 0. The colour and the command byte are not written. The first argument is not looked at.
//
// Side effects: the quad's corners, texture coordinates, page, colour table and tag, and the ordering table entry. Returns
// nothing.

using namespace game;

namespace {

struct Picture : View {
    static constexpr u32 c_size = 10;
    FIELD(u16, page, 0)
    FIELD(s16, left, 2)
    FIELD(u8, top, 4)
    FIELD(s16, width, 6)
    FIELD(u16, height, 8)
};

template <s32 texels>
void draw(Ptr<Picture> pointer, u16 x, u16 y, u16 clut) {
    const Picture picture = *pointer;
    const u32 quad = 0x801c0fa0 + read<u32>(0x801e258c) * 80;
    const s32 left = picture.left() % 64 * texels, top = picture.top();
    const s32 width = picture.width() * texels, height = picture.height();
    for (u32 corner = 0; corner < 4; corner++) {
        const u32 at = quad + 8 + corner * 8;
        const s32 right = corner & 1 ? width : 0, down = corner & 2 ? height : 0;
        write<u16>(at, x + right);
        write<u16>(at + 2, y + down);
        write<u8>(at + 4, left + right);
        write<u8>(at + 5, top + down);
    }
    write<u16>(quad + 14, clut);
    write<u16>(quad + 22, picture.page());
    game::link(quad, (game::orderingTable() + 7).address());
}

}  // namespace

void game::drawMenuPicture(u32, u32 picture, u16 x, u16 y, u16 clut) { draw<4>(Ptr<Picture>(picture), x, y, clut); }

namespace {

// Takes the texture for 8 bits a pixel.
void drawMenuPictureBroken(u32, u32 picture, u16 x, u16 y, u16 clut) { draw<2>(Ptr<Picture>(picture), x, y, clut); }

}  // namespace

PORT(0x80136c1c, drawMenuPicture, drawMenuPictureBroken)
