#include "ported.h"
#include "registry.h"

// 801292c0  void useChosenDrug(Scene* scene)
//
// What dismissMenu (8012921ch) starts when something was chosen in the item menu: the player takes it. The record at 801c1498h has the place in the list at +7f8h of the scene at +0, and which one it is, a halfword, at +2. A task, or part of one, which waits with nextFrame (8018539ch).
// With number 4, and the halfword at +668h of the scene not zero, the sounds are replaced (replaceBanks, 8012f4dch) by those of kind 178, from the list at 80191e7ch.
// For the first three (isUnderThree, 80134974h) there may be a movie, the first time, as long as the bit for it isn't set (testBitOf, 801284e8h, and setBitOf, 80128220h): the screen is set up anew after it (requestShade, 801239f8h), it is shown (showMovie, 8011fe44h, with 0 and 1), and its bit and another one are set
//   0   movie 2, bits 102 and 172, when the word at +0 of the scene is 0
//   1   movie 21, bits 103 and 173, when it is 0
//   2   movie 22, bits 104 and 174, when it is 2 and not both the halfwords at +4 and +0ch are 5
// Without one the player has something in the hand, by 1 in the halfword at +13aah.
// After a movie raiseValue (801380e4h) is started with 0 (callInTask, 80184d00h), and the drug is taken off the list, that is, the entries behind it, up to number 11, move down by one and the last becomes -1. Otherwise, by steps, a frame each:
//   0    startOnce (801251b4h), clearFlag17 (80144128h) for the player and for each of the four actors of kind 38, and those have it in the hand as well, for the first three
//   1    until the animation is over (playOut, 80145cf4h): 84 for the first three, 87 for number 4, 86 for the rest. When 84 is at frame 18, startPattern (80165b84h) with 80191344h and sound 4 of bank 1 of those at the address in the word at 801bfa2ch; at 22 sound 1 of the player's own. At frame 14 of any, but only the first time, raiseValue is started with 1. Then the text for it (findChoice, 80134934h)
//        goes to +44h of the scene and bit 2 of the word at +40h is set
//   2    once bit 2 of the word at +3ch isn't set, the drug is taken off the list. That is all, unless the animation is 84
//   3    until animation 85 is over, and then nobody has anything in the hand
//   99   stand (80143c94h) for the player, freeActors (8014603ch), and it is over
// In the end bit 10 of the word at +0ae8h of the scene is cleared and the screen is set up anew.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 first>
void use(u32 scene) {
    const Ref<s16> chosen{0x801c149a};
    const u32 player = c_actors.address();
    const u16 place = read<u16>(0x801c1498);
    const auto isInHand = [](u32 actor, u16 what) { write<u16>(actor + 0x13aa, what); };
    const auto others = [](auto what) {
        for (s32 i = 0; i < 4; i++) {
            const Ptr<Actor> actor = c_actors + i;
            if (read<s16>(actor.address() + 4) == 38) what(actor);
        }
    };
    const auto takeOff = [&] {
        const u32 list = scene + 0x7f8;
        for (s16 i = place; i < 11; i++) write<u16>(list + i * 2, read<u16>(list + i * 2 + 2));
        write<u16>(list + 22, 0xffff);
    };
    s16 animation = chosen == 4 ? 87 : 86;
    if (chosen == 4 && read<u16>(scene + 0x668)) replaceBanks(0x80191e7c, 178);
    bool hasSeen = false;
    if (isUnderThree(chosen)) {
        animation = 84;
        const auto movie = [&](s16 bit, s32 number) {
            if (testBitOf(Ptr<u32>(scene), bit, 0)) return;
            requestShade();
            showMovie(scene, number, 0, 1);
            setBitOf(scene, bit, 0);
            setBitOf(scene, bit + 70, 0);
            hasSeen = true;
        };
        const u32 part = read<u32>(scene);
        if (chosen == 0 && part == 0) {
            movie(102, 2);
        } else if (chosen == 1 && part == 0) {
            movie(103, 21);
        } else if (chosen == 2 && part == 2 && !(read<s16>(scene + 4) == 5 && read<s16>(scene + 12) == 5)) {
            movie(104, 22);
        }
        if (!hasSeen) isInHand(player, 1);
    }
    if (hasSeen) {
        library::callInTask(0x801380e4, 0, scene, 0);
        takeOff();
    } else {
        bool isStarted = false;
        s16 step = 0;
        while (step >= 0) {
            library::nextFrame();
            switch (step) {
                case 0:
                    startOnce(0, 0, 0, leftoverA3());
                    clearFlag17(c_actors);
                    others([&](Ptr<Actor> actor) {
                        clearFlag17(actor);
                        if (isUnderThree(chosen)) isInHand(actor.address(), 1);
                    });
                    step++;
                    break;
                case 1:
                    if (read<s16>(player + 0x72) == 84) {
                        if (reaches(player, 18)) {
                            startPattern(0x80191344);
                            playBank(Ptr<Bank>(read<u32>(0x801bfa2c)), 1, 4, -1);
                        }
                        if (reaches(player, 22)) playBank(Ptr<Bank>(read<u32>(player + 0x183c)), read<s16>(player + 0x1840), 1, -1);
                    }
                    if (reaches(player, first) && !isStarted) {
                        isStarted = true;
                        library::callInTask(0x801380e4, 0, scene, 1);
                    }
                    if (!playOut(player, animation)) break;
                    write<u32>(scene + 0x44, findChoice(chosen));
                    write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
                    step++;
                    break;
                case 2:
                    if (read<u32>(scene + 0x3c) & 4) break;
                    takeOff();
                    if (read<s16>(player + 0x72) == 84) {
                        animation = 85;
                        step++;
                    } else {
                        step = 99;
                    }
                    break;
                case 3:
                    if (!playOut(player, animation)) break;
                    isInHand(player, 0);
                    others([&](Ptr<Actor> actor) { isInHand(actor.address(), 0); });
                    step = 99;
                    break;
                default:
                    stand(player);
                    freeActors();
                    step = -1;
            }
        }
    }
    write<u32>(scene + 0xae8, read<u32>(scene + 0xae8) & ~0x400u);
    requestShade();
}

void useChosenDrug(u32 scene) { use<14>(scene); }

// Works a frame later.
void useChosenDrugBroken(u32 scene) { use<15>(scene); }

}  // namespace

PORT(0x801292c0, useChosenDrug, useChosenDrugBroken)
