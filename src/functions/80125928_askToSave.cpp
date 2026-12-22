#include "registry.h"
#include "saving.h"

// 80125928  s32 askToSave(Scene* scene, s16 what, u32 text, s16 leaves, const void* picture)
//
// Asks with a text whether the game is to be saved, and has that done. Returns 0 at once unless isBlinkOn (801258f8h) says 1, and otherwise 1 when all is over.
// With a picture, which is one in the format TIM, that goes to video memory at (320, 0), 256 colours with the palette 7940h (uploadPicture, 8012890ch), and two textured rectangles show it, 20 bytes each and 40 for a frame buffer from 801af208h on, which are made here in grey 127: the left 256 and the right 64 of 320 by 240. The drawing modes are at 801af258h, 12 bytes each and 24 for a frame buffer, with dithering and the pages for (320, 0) and (448, 0).
// Then loadSoundFile (801316d8h), and frames (nextFrame, 8018539ch) until loadMenuSounds (80131708h) says 0. From then on, every frame, as long as the state, the halfword at 801af1f8h, isn't negative:
//   With a picture, and as long as the halfword at 801912c0h is -1, the two rectangles are drawn, the left one into the entry 4595 of the ordering table, the last, and the right one into entry 9, each with its mode in front of it. So the right part is in front of nearly everything
//   0   the text's number goes to the word at +44h of the scene, bit 2 of the one at +40h is set, and file 48 of the archive at 801ace30h is started to be read to 2688 behind the address in the word at 80191318h (startLoading, 8011c39ch). On to 1
//   1   keepHealth (80148650h), and on to 2
//   2   until the file is there (sceneState, 8011c38ch) and the text is over, bit 2 of the word at +3ch. Any answer but 1 (answerGiven, 80129b74h): dropMenuSounds (80131754h), and on to 99. With 1 first
//         the halfword at 801912c0h is 1, and file 129 is loaded into slot 3 (loadSlot, 8011d0a8h), which is the code for the memory card, at 80060000h. Its 80060514h gets the scene and the second argument, and frames go by until its 80060574h says something even
//         clearEntries (8012c8a4h), and the animations are loaded again, since they were where that went: loadPlayersAnimations (8012cb20h) and addBlock (8012ccach) with 68 for owner 0, and loadActorsAnimations (8012cb58h) and addBlock with 33 for the player, all by the address in the word at 80191318h
//         unless the fourth argument isn't zero, showZone (80123f14h) with the zone in the byte at +11h and 0, bit 7 of the word at +0ae8h of the scene is cleared, a frame, and a fade to 255 (startFade, 8011cdach, with -1 and 1)
//   99  the halfword at 801912c0h and the state are -1
//
// Side effects: those.
//
// The sessions 27, 115 and 125 call it, once each.

using namespace game;

namespace {

template <u32 more>
s32 ask(u32 scene, s16 what, u32 text, s16 leaves, u32 picture) {
    if (!isBlinkOn()) return 0;
    const auto sprite = [](u32 part) { return 0x801af208 + part * 20; };
    if (picture) {
        uploadPicture(picture, 320, 0, 0x7940, 256);
        for (u32 part = 0; part < 4; part++) {
            const u32 at = sprite(part);
            write<u8>(at + 3, 4);
            write<u8>(at + 7, 0x64);
            library::setSemiTrans(at, 0);
            library::setShadeTexture(at, 0);
            for (u32 k = 4; k < 7; k++) write<u8>(at + k, 127);
        }
    }
    const Ref<s16> state{0x801af1f8}, busy{0x801912c0};
    const Ref<u32> room{0x80191318};
    const auto set = [&](s32 value) { write<u16>(state.address(), value); };
    const auto draw = [&](u32 part, u16 x, u16 width, s32 page, s32 entry) {
        const u32 frame = frameBuffer(), at = sprite(frame * 2 + part), mode = 0x801af258 + frame * 24 + part * 12;
        write<u16>(at + 14, 0x7940);
        write<u16>(at + 16, width);
        write<u16>(at + 18, 240);
        write<u16>(at + 8, x);
        write<u16>(at + 10, 0);
        write<u8>(at + 12, 0);
        write<u8>(at + 13, 0);
        library::setDrawMode(mode, 0, 1, library::texturePage(1, 0, page, 0), 0);
        library::addPrim(tableEntry(entry), at);
        library::addPrim(tableEntry(entry), mode);
    };
    set(0);
    loadSoundFile();
    do library::nextFrame();
    while (loadMenuSounds());
    do {
        library::nextFrame();
        if (picture && busy == -1) {
            draw(0, 0, 256, 320, 4595);
            draw(1, 256, 64, 448, 9);
        }
        switch (state) {
            case 0:
                write<u32>(scene + 0x44, text + more);
                write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
                startLoading(0x801ace30, 48, room + 2688);
                set(state + 1);
                break;
            case 1:
                keepHealth(scene);
                set(state + 1);
                break;
            case 2:
                if (sceneState() || read<u32>(scene + 0x3c) & 4) break;
                if (lastAnswer() == 1) {
                    write<u16>(busy.address(), 1);
                    loadSlot(3, 129);
                    call(0x80060514, scene, s32(what));
                    do library::nextFrame();
                    while (call<u32>(0x80060574) & 1);
                    clearEntries();
                    const s16 usual = loadPlayersAnimations(room);
                    addBlock(0, room, usual, 68);
                    const u32 player = c_actors.address();
                    const s16 own = loadActorsAnimations(player, room);
                    addBlock(player, room, own, 33);
                    if (!leaves) {
                        showZone(scene, read<u8>(scene + 0x11), 0);
                        write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) & ~0x80u);
                        library::nextFrame();
                        startFade(255, -1, 1);
                    }
                }
                set(99);
                dropMenuSounds();
                break;
            case 99:
                write<u16>(busy.address(), -1);
                set(-1);
                break;
        }
    } while (state >= 0);
    return 1;
}

s32 askToSave(u32 scene, s16 what, u32 text, s16 leaves, u32 picture) { return ask<0>(scene, what, text, leaves, picture); }

// The text after it.
s32 askToSaveBroken(u32 scene, s16 what, u32 text, s16 leaves, u32 picture) { return ask<1>(scene, what, text, leaves, picture); }

}  // namespace

PORT(0x80125928, askToSave, askToSaveBroken)
