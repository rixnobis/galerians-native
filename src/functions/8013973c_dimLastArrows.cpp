#include "projector.h"
#include "projector.h"
#include "registry.h"

// 8013973c  void dimLastArrows(s32 entry, s32 page)
//
// Draws the arrows of the projector like queueArrows (80139274h), but getting darker: a step up, the halfword at 801c1578h, becomes one down first. Below 48 the brightness is 48 and the step turns around, so that the next call turns it back again.
// The lower one always has its picture from row 232, the one of the last page, on.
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


template <s16 darkest>
void queue(s32 entry, s32 page) {
    const Projector projector = c_projector;
    const Ref<u16> brightness = projector.brightness(), step = projector.step();
    if (s16(step) > 0) write<u16>(step.address(), -step);
    write<u16>(brightness.address(), brightness + step);
    if (s16(brightness) < darkest) {
        write<u16>(brightness.address(), darkest);
        write<u16>(step.address(), -step);
    }
    queueBoth(entry, page != 0, 232);
}

}  // namespace

void game::dimLastArrows(s32 entry, s32 page) { queue<48>(entry, page); }

namespace {

// Gets darker still.
void dimLastArrowsBroken(s32 entry, s32 page) { queue<40>(entry, page); }

}  // namespace

PORT(0x8013973c, dimLastArrows, dimLastArrowsBroken)
