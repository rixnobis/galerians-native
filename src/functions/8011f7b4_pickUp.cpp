#include "ported.h"
#include "registry.h"

// 8011f7b4  s16 pickUp(Scene* scene, u32 number, unused, u32 leftover)
//
// Lets the player pick something up, from the question to the end of the last text: it runs over many frames, with nextFrame (8018539ch) after each. A text is asked for by its number in the word at +44h of the scene and bit 2 of the word at +40h, and is on as long as bit 2 of the one at +3ch is set. The step it is at:
//   0   until leavePlay (80145f4ch) says 1. Then dropShadeRequest (801239d0h), and on to 1
//   1   asks for the text findFound (801348f4h) has for the thing. On to 2 when addToList (8011f17ch), only trying, says there is room, or else to 19
//   2   when the text is over and answerGiven (80129b74h) is 1: addToList, the text findTaken (801348b4h) has, the result is 1, and on to 20. When it isn't 1, the result is 0 and on to 6
//   19  the same without room: for the answer 1 the text is number 27 and the result 2
//   20  when that text is over, on to 6
//   others  requestShade (801239f8h), freeActors (8014603ch), 0 to the halfword at 801c2fd4h, the player's state, and it is over, after one more frame
// findFound and findTaken get the number as a whole word, addToList its low half with the sign. What leavePlay hands on from $a3 is this function's own fourth argument the first time. After that it starts nothing any more, so it doesn't matter what it is.
//
// Side effects: those. Returns the result: 0 for left there, 1 for taken, 2 for no room.

using namespace game;

namespace {

template <s16 full>
s16 pick(u32 scene, u32 number, u32 leftover) {
    const auto say = [&](u32 text) {
        write<u32>(scene + 0x44, text);
        write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
    };
    const auto isTalking = [&] { return read<u32>(scene + 0x3c) & 4; };
    s16 result = 0;
    for (s16 step = 0; step >= 0; library::nextFrame()) {
        switch (step) {
            case 0:
                if (!leavePlay(0, 0, 0, leftover)) break;
                dropShadeRequest();
                step = 1;
                break;
            case 1:
                step = s16(addToList(scene, number, 0)) ? 2 : 19;
                say(findFound(number));
                break;
            case 2:
            case 19:
                if (isTalking()) break;
                if (lastAnswer() != 1) {
                    result = 0;
                    step = 6;
                    break;
                }
                if (step == 2) {
                    addToList(scene, number, 1);
                    say(findTaken(number));
                    result = 1;
                } else {
                    say(27);
                    result = full;
                }
                step = 20;
                break;
            case 20:
                if (!isTalking()) step = 6;
                break;
            default:
                requestShade();
                step = -1;
                freeActors();
                write<u16>(0x801c2fd4, 0);
        }
    }
    return result;
}

}  // namespace

s16 game::pickUp(u32 scene, u32 number, u32, u32 leftover) { return pick<2>(scene, number, leftover); }

namespace {

// Says it was left there when there was no room.
s16 pickUpBroken(u32 scene, u32 number, u32, u32 leftover) { return pick<0>(scene, number, leftover); }

}  // namespace

PORT(0x8011f7b4, pickUp, pickUpBroken)
