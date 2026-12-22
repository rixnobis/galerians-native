#include "ported.h"
#include "registry.h"

// 8011fbd8  s16 askAtPicture(Scene* scene, u32 number, s32 text, s16 comesBack)
//
// lookAtPicture (8011f9a8h) with a question: the same steps, 0 to 7, and the same things in each. The only difference is what it returns: whether the answer (lastAnswer) was 1, when the text is over, as 1 or 0, and -1 without a text.
//
// Side effects: those of lookAtPicture.
//
// No session has called it.

using namespace game;

namespace {

template <s16 yes>
s16 ask(u32 scene, u32 number, s32 text, s16 comesBack) {
    const Ref<u32> flags{scene + 0xae8};
    s16 answer = -1;
    for (s16 step = 0;;) {
        bool goesOn = false;
        switch (step) {
            case 0: goesOn = true; break;
            case 1:
                startLoading(0x801acea8, number, read<u32>(0x80191318));
                goesOn = true;
                break;
            case 2:
                if (sceneState()) break;
                startFade(0, 0, 1);
                library::nextFrame();
                write<u32>(flags.address(), flags | 0x880);
                setUpPicture();
                goesOn = true;
                break;
            case 3:
                startFade(255, -1, 1);
                loadZone(scene, read<u8>(scene + 0x11));
                goesOn = true;
                break;
            case 4:
                if (inputMode() != 255) break;
                if (text != -1) {
                    write<s32>(scene + 0x44, text);
                    write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
                }
                goesOn = true;
                break;
            case 5:
                if (text == -1) {
                    goesOn = u16(isPressed(16, read<u16>(0x801ac8dc))) != 0;
                } else if (!(read<u32>(scene + 0x3c) & 4)) {
                    answer = lastAnswer() == yes;
                    goesOn = true;
                }
                break;
            case 6:
                if (sceneState()) break;
                startFade(0, -1, 1);
                goesOn = true;
                break;
            case 7: goesOn = inputMode() == 0; break;
            default:
                write<u32>(flags.address(), flags & ~0x800u);
                leavePicture(scene, comesBack);
                return answer;
        }
        step += goesOn;
        if (step >= 3) drawPicture();
        library::nextFrame();
    }
}

s16 askAtPicture(u32 scene, u32 number, s32 text, s16 comesBack) { return ask<1>(scene, number, text, comesBack); }

// Another answer.
s16 askAtPictureBroken(u32 scene, u32 number, s32 text, s16 comesBack) { return ask<2>(scene, number, text, comesBack); }

}  // namespace

PORT(0x8011fbd8, askAtPicture, askAtPictureBroken)
