#include "keypad.h"
#include "registry.h"

// 8011d198  s16 useKeypad(Scene* scene, s16 which, s16 comesBack, s32 code)
//
// Lets the player type a number into a lock, and says whether it was right: 1, and 0 when it is given up. It takes as many frames as it needs (nextFrame, 8018539ch). By steps, of which each frame does one. "Says n" asks for the text whose number is the word at 80190eb4h + 4 * (which + n), with bit 2 of the word at +40h of the scene and
// the number in the one at +44h; a text is over when bit 2 of the word at +3ch is clear. Sounds are played with playBank (8012fa98h) from the first bank at the address in the word at 801ad6d8h.
//   0    a fade to 0 (startFade, 8011cdach, -1 step), sound 1, and sound 6, which goes on, silent at first, on voice 0. clearKeypad (8011d0d4h), prepareKeypad (8011e624h), and the digits start with the first of the two frame buffers. Starts to read the pictures, file 56 of the archive at 801acfd8h, to the address in the word at
//        80191318h. Then 1
//   1    when it is dark and the file is there: bit 7 of the word at +0ae8h of the scene, uploadKeypad (8011e714h), a fade to 255. Then 2
//   2    when it is bright, 3
//   3    says 0. Then 4
//   4    when that is over, 5
//   5    draws the cursor and the small picture (queueCursor, 8011d8a8h, queueSmallPicture, 8011db9ch), and asks operateKeypad (8011e010h) for a key. 99, enter: with the number right, and seven digits of it, sound 4 and step 9, and otherwise sound 5 and step 6. Any other key: typeKey (8011e2a8h), and step 12
//   12   draws the same and for three frames the key pressed (queuePressedKey, 8011e404h); then 5
//   6    says 2. Then 7
//   7    when that is over, asks for text 3, which is a question. Then 8
//   8    when that is over: with 1 for the answer (answerGiven, 80129b74h) clearKeypad and step 3 again, and otherwise 99
//   9    says 1. Then 10
//   10   when that is over, 99
//   99   a fade to 0. Then 100
//   100  sound 6 gets one quieter. When it is dark and nothing is being read: stopSound (8012fca4h) for it, leaveKeypad (8011d120h) with the third argument, and that is all
// From step 2 on, the one it has gone on to, but not in 100, each frame ends with sound 6 one louder, up to 30 on both sides, and the keypad and the number are drawn (queueKeypad, 8011d670h, addNumber, 8011dad8h, queueDigits, 8011dd08h).
//
// Side effects: those.

using namespace game;

namespace {

template <s16 loudest>
s16 use(u32 scene, s16 which, s16 comesBack, s32 code) {
    const u32 keypad = c_keypad.base;
    const Ref<u32> flags{scene + 0xae8}, asked{scene + 0x40}, going{scene + 0x3c}, room{0x80191318};
    const auto sound = [](s16 number, s16 voice) { return playBank(Ptr<Bank>(read<u32>(0x801ad6d8)), 0, number, voice); };
    const auto ask = [&](u32 text) {
        write<u32>(asked.address(), asked | 4);
        write<u32>(scene + 0x44, text);
    };
    const auto says = [&](s32 number) { ask(read<u32>(0x80190eb4 + (which + number) * 4)); };
    const auto isOver = [&] { return !(going & 4); };
    const auto drawKeys = [&] {
        queueCursor(scene, keypad);
        queueSmallPicture(scene, keypad);
    };
    s16 step = 0, volume = 0, voice = 0, key = 0, shown = 0, solved = 0;
    while (true) {
        switch (step) {
            case 0:
                volume = 0;
                startFade(0, -1, 1);
                sound(1, -1);
                voice = sound(6, 0);
                library::voiceSetVolume(voice, 0, 0);
                clearKeypad();
                prepareKeypad(keypad);
                write<u16>(keypad + 0x514, 0);
                write<u32>(keypad + 0x510, 0x801ad210);
                startLoading(0x801acfd8, 56, room);
                step = 1;
                break;
            case 1:
                if (inputMode() || sceneState()) break;
                write<u32>(flags.address(), flags | 0x80);
                uploadKeypad();
                startFade(255, -1, 1);
                step = 2;
                break;
            case 2:
                if (inputMode() == 255) step = 3;
                break;
            case 3:
                says(0);
                step = 4;
                break;
            case 4:
                if (isOver()) step = 5;
                break;
            case 5:
                drawKeys();
                key = operateKeypad();
                if (key < 0) break;
                if (key == 99) {
                    solved = c_keypad.number() == code && s16(c_keypad.typed()) == 7;
                    sound(solved ? 4 : 5, -1);
                    step = solved ? 9 : 6;
                } else {
                    typeKey(key);
                    shown = 3;
                    step = 12;
                }
                break;
            case 6:
                says(2);
                step = 7;
                break;
            case 7:
                if (!isOver()) break;
                ask(3);
                step = 8;
                break;
            case 8:
                if (!isOver()) break;
                if (lastAnswer() == 1) {
                    clearKeypad();
                    step = 3;
                } else {
                    step = 99;
                }
                break;
            case 9:
                says(1);
                step = 10;
                break;
            case 10:
                if (isOver()) step = 99;
                break;
            case 12:
                drawKeys();
                if (shown > 0) {
                    shown--;
                    queuePressedKey(key);
                } else {
                    step = 5;
                }
                break;
            case 99:
                startFade(0, -1, 1);
                step = 100;
                break;
            case 100:
                if (volume > 0) volume--;
                library::voiceSetVolume(voice, volume, volume);
                if (inputMode() || sceneState()) break;
                stopSound(read<u32>(0x801ad6d8), 0, voice);
                leaveKeypad(scene, comesBack);
                return solved;
        }
        if (step >= 2 && step != 100) {
            if (volume < loudest) volume++;
            library::voiceSetVolume(voice, volume, volume);
            queueKeypad(scene, keypad);
            addNumber(scene, keypad);
            queueDigits();
        }
        library::nextFrame();
    }
}

s16 useKeypad(u32 scene, s16 which, s16 comesBack, s32 code) { return use<30>(scene, which, comesBack, code); }

// A bit louder.
s16 useKeypadBroken(u32 scene, s16 which, s16 comesBack, s32 code) { return use<31>(scene, which, comesBack, code); }

}  // namespace

PORT(0x8011d198, useKeypad, useKeypadBroken)
