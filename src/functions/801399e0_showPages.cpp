#include "projector.h"
#include "registry.h"

// 801399e0  void showPages(Scene* scene, s32 hasPicture)
//
// The task that shows something with pages out of the item menu, a letter or a picture (see projector.h, and openProjector, 80138da0h). Loads file 0 of the archive at 801acfd8h to where the projector has its file, waits until sceneState says 0, and uploads it with 16 colours at palette 30976 (uploadPackedPicture, 80128a58h); then DrawSync(0), and with the second argument not zero the first page (loadFirstPage,
// 80138680h). After that it goes by steps, one each frame (nextFrame, 8018539ch). All of them but the last three draw the page (queuePage, 80138e80h) and the black behind it (queueBlack, 80139098h), both with the second argument; "photo" is queuePhoto (801390f4h), "dim" dimArrows (801394ech), which goes before the others.
//    0   the page opens: x less 15, y less 11, height 22 more, width 30 more, within 0, 0, 240 and 320. When x is 0 it is as large as the screen, and on with 1
//    1   waits for sceneState to say 0
//    2   has the page loaded, by its number from the list (loadPage, 8013998ch), and on with 4
//    4   queueArrows (80139274h) and photo. With the buttons in the halfword at 801ac8e0h, action 18 goes a page back, if there is one, with playSound4, and on with 20; action 19 goes a page on, with that sound, and on with 10, or behind the last page with 50. Action 17, with the ones at 801ac8dch, is playSound5 and on with 50
//   10   dim, photo; the picture goes up by 20 each frame. When it is above -160 it is put at 208, and on
//   11   dim; the next page is loaded, and on
//   12   dim, photo; up by 20, until it is at 40 or less, which is made 40, and on with 4
//   20   dim, photo; down by 20, until it is below 240. It is put at -128, and on
//   21   as 11
//   22   dim, photo; down by 20, until it is at 40 or more, which is made 40, and on with 4
//   50   as 10, but with dimLastArrows (8013973ch)
//   51   only that
//   52   the page closes, the other way around: x to 160, y to 120, height and width to 0, and on when x is there
//   53   only the black; loadZone (80123d80h) for the room, by the byte at +11h of the scene
//   54   the black, and when sceneState says 0 showZone (80123f14h) with 1, DrawSync(0), the word that says it is open is zero, and the task ends
// Any other step would do nothing for good.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 speed>
void show(u32 scene, s32 hasPicture) {
    const Projector& p = c_projector;
    const auto put = [](const Ref<u16>& value, s32 to) { write<u16>(value.address(), to); };
    const s32 entry = p.entry();
    startLoading(0x801acfd8, 0, p.file());
    while (sceneState()) library::nextFrame();
    uploadPackedPicture(p.file(), 30976, 16, p.base + 0x110);
    library::drawSync(0);
    if (hasPicture) loadFirstPage(p.file());
    s32 step = 0, page = 0;
    const auto drawPage = [&] {
        queuePage(entry, hasPicture);
        queueBlack(entry, hasPicture);
    };
    const auto number = [&] { return read<u16>(p.pages() + 6 + page * 2); };
    // The picture goes by that much, with the arrows dimmed.
    const auto slide = [&](s32 by) {
        queuePhoto(entry);
        drawPage();
        put(p.pictureY(), p.pictureY() + by);
        return s16(p.pictureY());
    };
    for (;; library::nextFrame()) {
        switch (step) {
            case 0: {
                const s16 x = p.x() - 15, y = p.y() - 11, height = p.height() + 22, width = p.width() + 30;
                put(p.x(), x < 0 ? 0 : x);
                put(p.y(), y < 0 ? 0 : y);
                put(p.height(), height > 240 ? 240 : height);
                put(p.width(), width > 320 ? 320 : width);
                if (!p.x()) {
                    step++;
                    put(p.width(), 320);
                    put(p.y(), 0);
                    put(p.height(), 240);
                }
                drawPage();
                break;
            }
            case 1:
                drawPage();
                if (!sceneState()) step++;
                break;
            case 2:
                drawPage();
                loadPage(number());
                step = 4;
                break;
            case 4:
                queueArrows(entry, page);
                queuePhoto(entry);
                drawPage();
                if (u16(isPressed(18, read<u16>(0x801ac8e0))) && page > 0) {
                    playSound4();
                    page--;
                    step = 20;
                }
                if (u16(isPressed(19, read<u16>(0x801ac8e0)))) {
                    playSound4();
                    if (page + 1 < read<u16>(p.pages() + 4)) {
                        page++;
                        step = 10;
                    } else {
                        step = 50;
                    }
                }
                if (u16(isPressed(17, read<u16>(0x801ac8dc)))) {
                    playSound5();
                    step = 50;
                }
                break;
            case 10:
            case 50:
                step == 10 ? dimArrows(entry, page) : dimLastArrows(entry, page);
                if (slide(-speed) >= -160) break;
                step++;
                put(p.pictureY(), 208);
                break;
            case 11:
            case 21:
                dimArrows(entry, page);
                drawPage();
                loadPage(number());
                step++;
                break;
            case 12:
                dimArrows(entry, page);
                if (slide(-speed) > 40) break;
                step = 4;
                put(p.pictureY(), 40);
                break;
            case 20:
                dimArrows(entry, page);
                if (slide(speed) <= 240) break;
                step++;
                put(p.pictureY(), -128);
                break;
            case 22:
                dimArrows(entry, page);
                if (slide(speed) < 40) break;
                step = 4;
                put(p.pictureY(), 40);
                break;
            case 51:
                drawPage();
                step++;
                break;
            case 52: {
                const s16 x = p.x() + 15, y = p.y() + 11, height = p.height() - 22, width = p.width() - 30;
                put(p.x(), x > 160 ? 160 : x);
                put(p.y(), y > 120 ? 120 : y);
                put(p.width(), width < 0 ? 0 : width);
                put(p.height(), height < 0 ? 0 : height);
                drawPage();
                if (p.x() != 160) break;
                step++;
                put(p.y(), 120);
                put(p.width(), 0);
                put(p.height(), 0);
                break;
            }
            case 53:
                queueBlack(entry, hasPicture);
                loadZone(scene, read<u8>(scene + 0x11));
                step++;
                break;
            case 54:
                queueBlack(entry, hasPicture);
                if (sceneState()) break;
                showZone(scene, read<u8>(scene + 0x11), 1);
                library::drawSync(0);
                write<u32>(p.base + 0x140, 0);
                return;
        }
    }
}

void showPages(u32 scene, s32 hasPicture) { show<20>(scene, hasPicture); }

// Has the picture go more slowly.
void showPagesBroken(u32 scene, s32 hasPicture) { show<19>(scene, hasPicture); }

}  // namespace

PORT(0x801399e0, showPages, showPagesBroken)
