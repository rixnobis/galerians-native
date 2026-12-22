#include "effects.h"
#include "registry.h"

// 8012af78  void runOptions(Scene* scene)
//
// The menu for the options, a task of updateMenu (8012906ch): how the buttons are used, the volume, and whether the controller shakes. Waits with nextFrame (8018539ch).
// Has all pieces of the screen started first (startPiece, 8012aad0h), records of 12 bytes: those at 801915dch, 801915e8h and 801915f4h, 28 from 8019148ch on, 4 from 80191624h on, the one at 80191600h, 2 from 8019160ch on and 16 from 80191654h on. In the end stopPiece (8012ab5ch) for all of them, and closeMenu (801291dch).
// It works on the halfwords at 801aff52h, 801aff54h and 801aff56h: the way of the buttons from 0 on, which is one less than in the scene at +0aech, the volume there was, by +0aeeh, and the shaking, by +0af0h. The volume itself is changed in the scene.
// Every frame, with action numbers for isPressed (80165cech) and the halfword at 801ac8dch, which buttons are new:
//   first the library's 8018281ch is asked about the first controller: 6 is one that can shake, 2 is none that can, and anything else leaves it as it was
//   17   puts the volume back, setVolume (8012ec54h) with 127, and it is over
//   16   has the way of the buttons and the shaking go to the scene, setVolume with 127, and it is over
//   18, 19   one row up or down, in the halfword at 80191794h, which stays from 0 to 1, or to 2 when it can shake
//   then left (8000h) and right (2000h) for that row: the way of the buttons from 0 to 3, the volume from 0 to 10, with setVolume(127) in any case, or the shaking on or off with either
//   drawOptions (8012ab98h), which is told whether it can shake
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 loudest>
void run(u32 scene) {
    struct Pieces {
        u32 first, count;
    };
    const Pieces single[] = {{0x801915dc, 1}, {0x801915e8, 1}, {0x801915f4, 1}};
    const Pieces lists[] = {{0x8019148c, 28}, {0x80191624, 4}, {0x80191600, 1}, {0x8019160c, 2}, {0x80191654, 16}};
    const auto each = [](const auto& all, auto what) {
        for (const Pieces& pieces : all) {
            for (u32 i = 0; i < pieces.count; i++) what(pieces.first + i * 12);
        }
    };
    const auto set = [](const Ref<s16>& value, s32 to) { write<u16>(value.address(), to); };
    const Ref<s16> buttons{0x801aff52}, before{0x801aff54}, shakes{0x801aff56}, row{0x80191794}, volume{scene + 0xaee};
    const auto pressed = [] { return read<u16>(0x801ac8dc); };
    const auto isAction = [&](u32 action) { return u16(isPressed(action, pressed())) != 0; };

    each(single, startPiece);
    each(lists, startPiece);
    set(buttons, read<u16>(scene + 0xaec) - 1);
    set(before, volume);
    set(shakes, read<u16>(scene + 0xaf0));
    bool canShake = false;
    for (;;) {
        library::nextFrame();
        const s32 controller = call<s32>(0x8018281c, 0);
        if (controller == 6) {
            canShake = true;
        } else if (controller == 2) {
            canShake = false;
        }
        if (isAction(17)) {
            set(volume, before);
            setVolume(127);
            break;
        }
        if (isAction(16)) {
            write<u16>(scene + 0xaec, buttons + 1);
            write<u16>(scene + 0xaf0, shakes);
            setVolume(127);
            break;
        }
        const s32 rows = canShake ? 3 : 2;
        if (isAction(18)) set(row, row - 1);
        if (isAction(19)) set(row, row + 1);
        if (row < 0) set(row, 0);
        if (row >= rows) set(row, rows - 1);
        if (row == 0) {
            if (pressed() & 0x8000 && buttons > 0) set(buttons, buttons - 1);
            if (pressed() & 0x2000 && buttons < 3) set(buttons, buttons + 1);
        } else if (row == 1) {
            if (pressed() & 0x8000 && volume > 0) set(volume, volume - 1);
            if (pressed() & 0x2000 && volume < loudest) set(volume, volume + 1);
            setVolume(127);
        } else if (row == 2) {
            if (pressed() & 0xa000) set(shakes, shakes == 0);
        }
        drawOptions(scene, canShake);
    }
    each(lists, stopPiece);
    each(single, stopPiece);
    closeMenu(Ptr<Scene>(scene));
}

void runOptions(u32 scene) { run<10>(scene); }

// Lets it get louder than that.
void runOptionsBroken(u32 scene) { run<11>(scene); }

}  // namespace

PORT(0x8012af78, runOptions, runOptionsBroken)
