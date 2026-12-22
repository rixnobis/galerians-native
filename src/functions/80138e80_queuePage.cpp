#include "projector.h"
#include "projector.h"
#include "registry.h"

// 80138e80  void queuePage(s32 entry, s32 hasPicture)
//
// Draws the page of the projector (see projector.h) for this frame, in an entry of the ordering table, where the four halfwords from 801c15c4h on say: height, width, x and y.
// With a picture it is two halves side by side, the second in front of the first, each half as wide as the page, rounded toward zero. Without one it is the paper, a rectangle of one colour, and in front of it the primitive that sets how things are drawn.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 half>
void queue(s32 entry, s32 hasPicture) {
    const Projector projector = c_projector;
    const s32 buffer = frameBuffer();
    const u32 at = drawnBuffer().table() + entry * 4;
    const u16 x = projector.x(), y = projector.y(), bottom = y + projector.height();
    if (hasPicture) {
        const u16 width = s16(projector.width()) / half;
        for (s32 i = 0; i < 2; i++) {
            const u32 quad = (projector.halves() + i * 80 + buffer * 40).address();
            setCorners(quad, 8, x + i * width, y, x + (i + 1) * width, bottom);
            library::addPrim(at, quad);
        }
    } else {
        const u32 quad = projector.paper() + buffer * 24;
        setCorners(quad, 4, x, y, x + projector.width(), bottom);
        library::addPrim(at, quad);
        library::addPrim(at, projector.modes() + buffer * 12);
    }
}

}  // namespace

void game::queuePage(s32 entry, s32 hasPicture) { queue<2>(entry, hasPicture); }

namespace {

// Has both as wide as the page.
void queuePageBroken(s32 entry, s32 hasPicture) { queue<1>(entry, hasPicture); }

}  // namespace

PORT(0x80138e80, queuePage, queuePageBroken)
