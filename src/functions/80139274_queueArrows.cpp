#include "projector.h"
#include "projector.h"
#include "registry.h"

// 80139274  void queueArrows(s32 entry, s32 page)
//
// Draws the arrows of the projector (see projector.h) for this frame, in an entry of the ordering table. They glow: the brightness, the halfword at 801c15c0h, changes by the one at 801c1578h, which turns around when it gets below 48 or over 128, where it stops. All four corners have that grey.
// The upper one is only there when the page isn't 0. The lower one has its picture, 32 by 16, from row 216 of the texture on, but on the last page, by the count at +4 of the list at the address in the word at 801c15cch, from row 232, where there is another one.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

// Both arrows in the grey of the moment, the lower one with its picture from the given row on.
void queueBoth(s32 entry, bool hasUpper, u8 row) {
    const Projector projector = c_projector;
    const u8 grey = projector.brightness();
    const s32 buffer = frameBuffer();
    const u32 at = drawnBuffer().table() + entry * 4;
    if (hasUpper) {
        const u32 upper = projector.up() + buffer * 52;
        setGrey(upper, grey);
        library::addPrim(at, upper);
    }
    const u32 lower = projector.down() + buffer * 52;
    setGrey(lower, grey);
    setTexels(lower, 12, 0, row, 32, row + 16);
    library::addPrim(at, lower);
}


template <s16 brightest>
void queue(s32 entry, s32 page) {
    const Projector projector = c_projector;
    const Ref<u16> brightness = projector.brightness(), step = projector.step();
    const s16 now = brightness + step;
    write<u16>(brightness.address(), now < 48 ? 48 : now > brightest ? brightest : now);
    if (now < 48 || now > brightest) write<u16>(step.address(), -step);
    queueBoth(entry, page != 0, page + 1 == read<u16>(projector.pages() + 4) ? 232 : 216);
}

}  // namespace

void game::queueArrows(s32 entry, s32 page) { queue<128>(entry, page); }

namespace {

// Turns around a bit early.
void queueArrowsBroken(s32 entry, s32 page) { queue<127>(entry, page); }

}  // namespace

PORT(0x80139274, queueArrows, queueArrowsBroken)
