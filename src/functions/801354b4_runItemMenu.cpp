#include "projector.h"
#include "registry.h"

// 801354b4  void runItemMenu(Scene* scene)
//
// The task that is the menu with the player's things: three rows, of which the halfword at 801c0108h is the one in use. The first is what the menu can do, the second the items, the numbers at +7a4h of the scene, and the third others, the twelve halfwords at +7f8h, where -1 is none.
// How far it is, a halfword on the stack, is known to the two other parts that run next to it (callInTask, 80184d00h): drawPanels (80137274h), which gets its address, and explainItem (801379d8h), which gets that and the address of the one behind it, the place that is chosen in the row. The halfword at 801c0f90h is 1 until the menu is over.
// What is before: 80129a14h, resetItemMenu (80134d30h), the pictures, file 53 of the archive at 801acfd8h (loadAnyhow, 8011c454h) at the address in the word at 80191318h, the chosen place of the first row from the word at +66ch of the scene, where the last time's is kept, and four players for steps 22, 23, 25 and 24 of the sequence at 80192d04h, which are arrows. Each frame then, by the first halfword:
//   1     three of the pictures in the file, by the numbers at 80192a1ch, go to video memory (uploadPackedPicture, 80128a58h) with the palettes at 80192a10h, 256 colours each, prepareSprites (80134de4h), the two other parts are started, and the first row has 3 places with bit 56 (testBitOf, 801284e8h) and 2 without. It goes on as 2
//   2     counts the third row. As long as the window isn't open, by the next halfword, moveWindow's stage (80136e38h) being 2, the place is selectedValue's (80135064h). Then the arrows for where there is more are drawn, in entry 8 of the ordering table: up and down between the rows, and right and left when a row has more than the five places the window shows. And the buttons:
//           action 16 in the first row chooses what the menu does when that is under 3: the word at +66ch, and it closes, with playSound4 (80131158h)
//           in the second it uses the item. Items 28 to 36 and 39 have pictures to look at: openProjector (80138da0h) with entry 2, bit 7 of the scene's word at +0ae8h and requestShade (801239f8h) while its task, 801399e0h, runs, and the file of the menu is read again after it. For all others checkEvents (801262a8h) gets the number and 1 for the cause:
//           when that is 1 the item was good for something here and the menu closes, with playSound4 and 80129a20h, and else it is playSound5 (8013119ch)
//           in the third it is chooseOther (80138018h), which closes it as well when it says so
//           action 17 closes it, with playSound5
//           anything else is moveChoice's (80135088h)
//         When something else is chosen, which moveChoice says with 1 in the halfword at 801c0f92h, the name of it is uploaded, a picture of the file again, with 16 colours at palette 32512. Its number is from the table at 80192ae8h for the first row, by the place, 80192a28h for the second, by the item, and 80192acch for the third, by what is in the place. Nothing chosen is number 0
//   200   closing: when the window of the row, at 801c1468h, has stopped moving, stage 3, and 201
//   201   when the stage is 5: resetEntry (801353ech) for the row if something was used, and 202
//   202   801c0f90h becomes zero and this too, which ends it
// From 2 on and up to 201 it draws all of it: slideWindows (80135fcch), the name (drawMenuPicture, 80136c1ch), and, while the windows slide, all three rows (80136148h, 80136328h, 801366e0h) and limitDrawing (80136ab4h) for them, or else the row in use only. Every frame ends with moveWindow.
// At the end the players are given back, and dismissMenu (8012921ch), whose last argument is what is in $a3: where moveWindow last had the left edge of the window.
//
// 80129a14  void forgetUse()
// 80129a20  void rememberUse()
//
// Set the halfword at 801afea8h to 0 and to 1. dismissMenu doesn't close the menu when it is 1: what was used does that then, I think.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 used>
void setUse() { write<u16>(0x801afea8, used); }

void forgetUse() { setUse<0>(); }
void forgetUseBroken() { setUse<1>(); }
void rememberUse() { setUse<1>(); }
void rememberUseBroken() { setUse<2>(); }

constexpr u32 c_file = 0x80191318, c_names = 0x801c0030, c_slots = 0x801c0110, c_windows = 0x801c1468;
const Ref<s16> c_row{0x801c0108}, c_isRunning{0x801c0f90}, c_isNew{0x801c0f92};
const Ref<s16> c_items{0x801c0028}, c_others{0x801c002a}, c_actions{0x801c002c};

s16 countOf(s16 row) { return row == 0 ? s16(c_actions) : row == 1 ? s16(c_items) : s16(c_others); }

// The arrows: at the top, at the bottom, on the right and on the left.
template <s32 shown>
void drawArrows(const u32 (&players)[4]) {
    const Ptr<u16> window{0x801c00b4};
    const s16 width = read<s16>(0x801929ec), height = read<s16>(0x801929ee), row = c_row;
    const s16 last = read<s16>(c_windows + row * 16 + 2), count = countOf(row);
    const auto draw = [&](u32 player, bool isThere, u16 x, u16 y) {
        if (!isThere) return;
        write<u32>(player, 1);
        write<u16>(player + 8, x);
        write<u16>(player + 10, y);
        drawParts(player, drawnBuffer().table() + 32);
    };
    const u16 middle = window[0] + width / 2 - 4, centre = window[1] + height / 2 - 4;
    draw(players[0], row != 0, middle, window[1] - 4);
    draw(players[1], row != 2, middle, window[1] + height - 4);
    draw(players[2], count >= shown && last < count - 1, window[0] + width - 3, centre);
    draw(players[3], last >= shown, window[0] - 4, centre);
}

template <s32 shown>
void run(Ptr<Scene> pointer) {
    const Scene scene = *pointer;
    const Ref<u32> file{c_file}, others{0x801c00bc};
    const Stack stack(80);
    const Ref<s16> state{stack.address()}, chosen{stack.address() + 2}, stage{stack.address() + 4};
    const u32 menu = scene.base + 0x700;
    const auto set = [](const Ref<s16>& what, s16 value) { write<s16>(what.address(), value); };
    const auto readFile = [&] { loadAnyhow(0x801acfd8, 53, file); };
    u16 used = 0;
    u32 name = 0;

    forgetUse();
    set(c_isRunning, 1);
    set(state, 1);
    resetItemMenu();
    write<u32>(others.address(), scene.base + 0x7f8);
    set(c_isNew, 1);
    set(stage, 0);
    write<u16>(0x801c00f2, read<u16>(scene.base + 0x66c));
    readFile();
    set(chosen, 0);
    const u32 sequence = 0x80192d04;
    u32 players[4];
    players[0] = createPlayer(read<u32>(sequence), 22, 0, 0);
    players[1] = createPlayer(read<u32>(sequence), 23, 0, 0);
    players[2] = createPlayer(read<u32>(sequence), 25, 0, 0);
    players[3] = createPlayer(read<u32>(sequence), 24, 0, 0);

    const auto close = [&](bool isUse) {
        if (isUse) {
            used++;
            rememberUse();
        }
        set(state, 200);
    };
    const auto operate = [&] {
        const u16 buttons = read<u16>(0x801ac8dc);
        const s16 row = c_row;
        if (u16(isPressed(16, buttons))) {
            if (row == 1) {
                const s16 item = read<s16>(stack.address() + 8);
                if (u16(item - 28) < 9 || item == 39) {
                    playSound4();
                    openProjector(2, item);
                    scene.flags() |= 0x80u;
                    requestShade();
                    library::nextFrame();
                    library::startTask(0x801399e0, 0, scene.base, 0);
                    while (c_projector.isOpen()) library::nextFrame();
                    dropShadeRequest();
                    scene.flags() &= ~0x80u;
                    readFile();
                } else if (s16(checkEvents(pointer, u32(item) << 16 | 1)) == 1) {
                    playSound4();
                    close(true);
                } else {
                    playSound5();
                }
            } else if (row == 2) {
                if (s16(chooseOther(scene.base, chosen))) close(true);
            } else {
                playSound4();
                if (chosen < 3) {
                    write<s32>(scene.base + 0x66c, chosen);
                    close(false);
                }
            }
        } else if (u16(isPressed(17, read<u16>(0x801ac8dc)))) {
            playSound5();
            close(false);
        } else {
            set(chosen, moveChoice(scene.base, countOf(c_row), 0));
        }
    };
    const auto uploadName = [&] {
        const s16 row = c_row, place = chosen;
        const u16 item = read<u16>(menu + 0xa4 + place * 2);
        write<u16>(stack.address() + 8, item);
        if (c_isNew != 1) return;
        set(c_isNew, 0);
        if (row == 0) {
            name = read<u32>(0x80192ae8 + place * 4);
        } else if (row == 1) {
            name = s16(item) < 0 ? 0 : read<u32>(0x80192a28 + s16(item) * 4);
        } else if (row == 2) {
            const s16 other = read<s16>(others + place * 2);
            name = other == -1 ? 0 : read<u32>(0x80192acc + other * 4);
        }
        uploadPackedPicture(fileIn(file, name), 32512, 16, c_names);
    };
    const auto drawRow = [&](s16 row, bool all) {
        if (row == 0) drawIconStrip(0, c_slots + 3520, chosen, c_actions);
        if (row == 1) drawItems(scene.base, c_slots, c_items, chosen, all);
        if (row == 2) drawOthers(0, c_slots + 2752, Ptr<s16>(others), c_others, chosen, all);
    };

    do {
        switch (state) {
            case 1:
                for (s32 i = 0; i < 3; i++) {
                    uploadPackedPicture(fileIn(file, read<s32>(0x80192a1c + i * 4)), read<u16>(0x80192a10 + i * 4), 256, 0x801c00c0 + i * 16);
                    library::drawSync(0);
                }
                prepareSprites(c_slots, read<s16>(0x801c00c0));
                // Its fourth argument isn't given, and prepareSprites leaves the page there.
                library::callInTask(0x80137274, 0, state.address(), s32(read<s16>(0x801c00c0)));
                library::callInTask(0x801379d8, 0, state.address(), chosen.address());
                set(c_items, read<s16>(menu + 0xf6));
                set(c_actions, testBitOf(Ptr<u32>(scene.base), 56, 1) ? 3 : 2);
                set(state, 2);
                break;
            case 2:
                set(c_others, 0);
                for (s32 i = 0; i < 12; i++) {
                    if (read<s16>(others + i * 2) != -1) set(c_others, c_others + 1);
                }
                if (stage == 2) {
                    drawArrows<shown>(players);
                    operate();
                } else {
                    set(chosen, selectedValue());
                }
                uploadName();
                break;
            case 200: {
                const Ptr<s16> window{c_windows + c_row * 16};
                if (window[2] != window[3] || window[5] != window[6]) break;
                set(stage, 3);
                set(state, 201);
                break;
            }
            case 201:
                if (stage != 5) break;
                if (used) resetEntry(scene.base, c_row);
                set(state, 202);
                break;
            case 202:
                set(c_isRunning, 0);
                set(state, 0);
                break;
        }
        if (state >= 2 && state != 202) {
            const s32 slides = slideWindows();
            const Ptr<u16> corner{0x801c00b0};
            drawMenuPicture(0, c_names, corner[0] + 2, corner[1] + 1, 32512);
            if (slides) {
                for (s16 row = 0; row < 3; row++) drawRow(row, true);
                limitDrawing(0);
            } else {
                drawRow(c_row, false);
            }
        }
        moveWindow(0, Ptr<s16>(stage.address()));
        library::nextFrame();
    } while (state);
    for (const u32 player : players) releaseBlock(player, 0, 0, 0);
    dismissMenu(pointer, 0, 0, s32(read<s16>(0x801c00a0)));
}

void runItemMenu(Ptr<Scene> scene) { run<5>(scene); }

// Has the arrows to the sides only with six and more.
void runItemMenuBroken(Ptr<Scene> scene) { run<6>(scene); }

}  // namespace

PORT(0x80129a14, forgetUse, forgetUseBroken)
PORT(0x80129a20, rememberUse, rememberUseBroken)
PORT(0x801354b4, runItemMenu, runItemMenuBroken)
