#include "projector.h"
#include "projector.h"
#include "registry.h"

// 801390f4  void queuePhoto(s32 entry)
//
// Draws the picture on a page of the projector (see projector.h) for this frame, in an entry of the ordering table: a textured quadrilateral of 200 by 160, all of it in grey 128, neither blended nor without its colour, at x = 60 and at the y in the halfword at 801c15c2h.
// Its texture is the top left corner of the page in the halfword at 801c15b0h, which uploadPackedPicture (80128a58h) left there, and its palette GetClut(16, 484).
// limitPage (80138534h) makes the two primitives that go around it: drawing is limited to where the pages are before it, and to the whole screen again after it. That way it can slide in and out when the page is turned.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 width>
void queue(s32 entry) {
    const Projector projector = c_projector;
    const u32 photo = projector.photo() + frameBuffer() * 40;
    library::setTexturedQuad(photo);
    library::setSemiTrans(photo, 0);
    library::setShadeTexture(photo, 0);
    for (u32 k = 4; k < 7; k++) write<u8>(photo + k, 128);
    const u16 y = projector.pictureY();
    setCorners(photo, 8, 60, y, 60 + width, y + 160);
    setTexels(photo, 8, 0, 0, width, 160);
    write<u16>(photo + 22, projector.picture()[0]);
    write<u16>(photo + 14, library::paletteAt(16, 484));
    limitPage();
    const u32 at = drawnBuffer().table() + entry * 4;
    library::addPrim(at, (projector.whole() + frameBuffer() * 12).address());
    library::addPrim(at, photo);
    library::addPrim(at, (projector.window() + frameBuffer() * 12).address());
}

}  // namespace

void game::queuePhoto(s32 entry) { queue<200>(entry); }

namespace {

void queuePhotoBroken(s32 entry) { queue<199>(entry); }

}  // namespace

PORT(0x801390f4, queuePhoto, queuePhotoBroken)
