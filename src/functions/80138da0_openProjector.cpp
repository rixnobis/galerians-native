#include "projector.h"
#include "registry.h"

// 80138da0  void openProjector(s32 entry, s32 item)
//
// Gets the projector (see projector.h) ready for the pages of an item, which the player has from then on (addItem, 80134a9ch, with the scene at 801af308h). The task that runs it, 801399e0h, is started by the caller, who also waits until the word at 801c15e0h, 1 from here on, is zero again.
// A page starts as nothing, 0 by 0 at (160, 120), the middle of the screen; the picture on it is at y = 40, and the arrows have brightness 128, which changes by 8. All is drawn in the given entry of the ordering table.
// Which pictures there are comes from a table of ten records of 28 bytes at 80192df8h, with the number of the item in the halfword at +0: the address of the last one that has it goes to the word at 801c15cch. When none has, that stays as it was.
// The primitives, for prepareProjector (801386dch), are at the address in the word at 80191318h, where files go, and 1096 bytes further on is where the projector reads its own.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 records>
void open(s32 entry, u32 item) {
    const Projector projector = c_projector;
    projector.entry() = entry;
    projector.isOpen() = 1;
    projector.x() = 160;
    projector.y() = 120;
    projector.width() = 0;
    projector.height() = 0;
    projector.pictureY() = 40;
    projector.brightness() = 128;
    projector.step() = 8;
    addItem(c_scene.address(), item);
    for (s32 i = 0; i < records; i++) {
        const u32 record = 0x80192df8 + i * 28;
        if (read<u16>(record) == item) projector.pages() = record;
    }
    const u32 memory = read<u32>(0x80191318);
    projector.file() = memory + 1096;
    prepareProjector(memory);
}

}  // namespace

void game::openProjector(s32 entry, s32 item) { open<10>(entry, item); }

namespace {

// Doesn't look at the last record.
void openProjectorBroken(s32 entry, s32 item) { open<9>(entry, item); }

}  // namespace

PORT(0x80138da0, openProjector, openProjectorBroken)
