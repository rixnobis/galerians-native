#include "effects.h"
#include "registry.h"

// 80164b44  void askForDisc(s16 which)
//
// The task that asks for another disc and waits until it is there. It waits until files can be read (8018f254h), and then gets the screen ready with prepareDiscScreen (80164538h) and loadDiscPictures (80164968h), sets the drive's mode to 0 with CdControl(14) until that works, stops the disc (stopDisc, 80164a0ch), and has the screen get bright (startFade, 8011cdach).
// Every frame it asks for the drive's status, CdControl(1), whose first byte has bit 4 set while the lid is open, or was since the last time, and bit 1 when the disc turns. With the lid open it begins again, at 0, in all states but 5, 98 and 99.
//   0    waits until the lid was open and is closed; shows the line of text for the disc
//   1    until the disc turns, for up to 600 frames; then the disc is stopped, and 90
//   2    asks for the number of tracks, CdControl(19), again and again; when the lid is opened meanwhile the disc is stopped, and 90
//   3    CdDiskReady(1), 80176300h, until it is 2; after 1800 frames 50 when it is 5, and else 90
//   4    CdGetDiskType, 8017643ch: when it isn't 2 the disc is stopped, and 50
//   5    whichDisc (80164a34h): with the number in the word at 801939d4h + 4 * which it is the right one, and 98, and else 50
//   50   the wrong disc: sets the mode and stops it
//   51   shows the third line for 60 frames, and then 0
//   90   sets the mode and stops it, and then 0
//   98   has the screen get dark        99   until it is
// From one of the others it goes on to the one after it. In 1 to 5, 50 and 90 the second line is shown. The states that count share one counter, and not every way to 51 sets it to 0, so the third line may be shown for less. What goes wrong is printed.
// The picture and the line go into the entry 100 of the ordering table. In the end 8011cf34h and 8011ce48h, which no session has called, and the task is over.
//
// Side effects: those, and the library's. Returns nothing.

using namespace game;

namespace {

template <u32 number>
void ask(s16 which) {
    const Stack stack(80);
    const u32 answer = stack.address(), status = answer + 8, mode = answer + 40;
    const auto isOpen = [&] { return read<u8>(status) & 16; };
    const auto setMode = [&] {
        write<u8>(mode, 0);
        return library::cdControl(14, mode, answer);
    };
    library::fill(status, 0, 8);
    while (!library::filesReady()) library::nextFrame();
    prepareDiscScreen(which);
    loadDiscPictures();
    while (!setMode()) library::print(0x8011ae4c);
    stopDisc();
    startFade(255, -1, 1);
    s16 state = 0, count = 0;
    do {
        library::nextFrame();
        const u32 table = tableEntry(100);
        const bool wasOpen = isOpen();
        library::cdControl(1, 0, status);
        if (isOpen() && state != 5 && state != 98 && state != 99) state = 0;
        const auto show = [&](u32 quad) { library::addPrim(table, quad + frameBuffer() * 40); };
        if ((state >= 1 && state <= 5) || state == 50 || state == 90) show(0x801cc220);
        const auto goOn = [&] {
            count = 0;
            state++;
        };
        switch (state) {
            case 0:
                show(0x801cc1d0);
                if (wasOpen && !isOpen()) goOn();
                break;
            case 1:
                if (read<u8>(status) & 2) {
                    goOn();
                } else if (++count >= 600) {
                    stopDisc();
                    state = 90;
                }
                break;
            case 2:
                while (!library::cdControl(19, 0, answer)) {
                    library::print(0x8011ae60);
                    library::cdControl(1, 0, status);
                    if (isOpen()) {
                        stopDisc();
                        state = 89;
                        break;
                    }
                }
                goOn();
                break;
            case 3: {
                const s32 ready = call<s32>(0x80176300, 1);
                if (ready == 2) {
                    state++;
                } else if (++count >= 1800) {
                    state = ready == 5 ? 50 : 90;
                }
                break;
            }
            case 4: {
                const s32 type = call<s32>(0x8017643c);
                if (type == 2) {
                    goOn();
                } else {
                    call(0x8017d620, 0x8011ae74u, type);
                    stopDisc();
                    state = 50;
                }
                break;
            }
            case 5:
                if (whichDisc() == read<s32>(0x801939d4 + which * 4)) {
                    state = 98;
                } else {
                    count = 0;
                    state = 50;
                }
                break;
            case 50:
                if (setMode() == 1) {
                    stopDisc();
                    state++;
                } else {
                    library::print(0x8011ae4c);
                }
                break;
            case 51:
                show(0x801cc270);
                if (++count >= 60) state = 0;
                break;
            case 90:
                if (setMode() == 1) {
                    stopDisc();
                    state = 0;
                } else {
                    library::print(0x8011ae4c);
                }
                break;
            case 98:
                startFade(0, -1, 1);
                state++;
                break;
            case 99:
                if (!inputMode()) state = -1;
                break;
            default: library::print(0x8011ae8c);
        }
        show(0x801cc130);
        show(0x801cc180);
    } while (state >= 0);
    call(0x8011cf34);
    call(number);
}

void askForDisc(s16 which) { ask<0x8011ce48>(which); }

// Leaves something of the screen's.
void askForDiscBroken(s16 which) { ask<0x8011cf34>(which); }

}  // namespace

PORT(0x80164b44, askForDisc, askForDiscBroken)
