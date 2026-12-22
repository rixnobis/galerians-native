#include "ported.h"
#include "registry.h"

// 8011e858  s32 showFoundThing(Scene* scene, s32 which, u32 text, s16 how, const Thing* things, const Place* place)
//
// Shows a thing the player found: a picture for the background, and in front of it the thing itself, which comes nearer and turns. The things are 16 bytes each: the number of the file at +0, how much of its size it has, in percent, at +8, and how many parts at +0ch. The place, which may be missing, has a sound at +0, the address of its
// bank, with its two numbers in the halfwords at +4 and +6, where the player is to be, x and z, in those at +8 and +0ah, its heading at +0ch, and a zone at +0eh. It takes as many frames as it needs (nextFrame, 8018539ch) and returns 1.
// Before: dropShadeRequest (801239d0h), and unless the screen is dark, by inputMode (8011ce38h), the player's animations for this, number 56, are loaded: loadAnimations (8012cc4ch) and addBlock (8012ccach) with 6. Both go by way of the address in the word at 80191318h, as all files here.
// By steps, of which each frame does one, and goes on to the next when it says so; "hidden" is bits 15, 22 and 31 of the flags of an actor:
//   0   waits for leavePlay (80145f4ch). Writes down which of the three bits each actor has, in three lists of four halfwords from 801ad6e8h on. With a place, and if the halfword at 801af1f0h is zero: requestShade (801239f8h), holdZone (80123e7ch) with the zone, and the other three actors are hidden. The player is put at the place
//       (placeAt, 801458d4h) and gets the heading. Goes on
//   1   starts to read the model (loadModelFile, 8013a1c0h), unless bit 7 of how is set. With the screen dark bit 11 of the word at +0ae8h of the scene is set, all are hidden, and step 11 is next. Otherwise the player starts to pick it up (playOut, 80145cf4h): animation 5 with bit 2 of how, else 2 with bit 1, and else 0, all with bit
//       14 set; the number is kept in the halfword at 801ad6e0h. Goes on
//   2   when the model is there: loadItem (8013a93ch) builds it at 801ad830h, with its texture at (640, 256) and its colours at palette 31552; its second part is blended for thing 40, and when there are two parts at least, but not for thing 24. Then starts to read the background (loadPictureFile, 8011f5fch) and goes on
//   3   when the animation is over and the file is there: a fade to 0 with 4 steps (startFade, 8011cdach), and goes on
//   4   when it is dark: with a sound, that is played (playBank, 8012fa98h), and ten frames go by. Bit 7 of the scene's word, a frame, setUpPicture (8011f64ch), bit 11, all are hidden, a fade to 255 with 4, and goes on
//   5   the file of the zone is read again (loadZone, 80123d80h), the text is asked for, with bit 2 of the word at +40h of the scene, and the text in the one at +44h; goes on
//   6   when the text is over, by bit 2 of the word at +3ch, and the file is there: a fade to 0 with -1, and goes on
//   7   goes on when it is dark
//   11  as 2, but with the texture at (320, 256) and nothing special about 24 and 40; step 12 is next
//   12  when the file is there: bit 7, setUpPicture, and step 4 is next
//   8   setView (801495f4h), if the zone was held releaseZone (80123e40h) with -1, requestShade, bit 11 is cleared, leavePicture (8011f74ch) with bit 0 of how, the player's state becomes 0, the bits written down as missing are cleared again for each actor, popPicture (8013a0f8h), and that is all
// From step 5 on, the one it has gone on to, but not in 11, each frame ends with drawPicture (8011f23ch) and the thing: the view from (0, 0, distance) to the origin (801885c8h), the distance from 3000 down to 500 by 100 a frame, and drawItem (8013ab8ch), 64 further around each time.
// A place without a sound is looked at even when there is no place: that reads the word at address 0. leavePlay passes on what is in $a3, the first time how, or what addBlock leaves.
//
// Side effects: those.

using namespace game;

namespace {

constexpr u32 c_hidden[] = {0x8000, 0x400000, 0x80000000};

void hideFrom(s32 first) {
    for (s32 i = first; i < 4; i++) c_actors[i].flags() |= 0x80408000;
}

template <s32 nearest>
s32 show(u32 scene, s32 which, u32 text, s16 how, u32 things, u32 place) {
    const Ref<u32> room{0x80191318}, flags{scene + 0xae8};
    const Ref<s16> chosen{0x801ad6e0};
    const u32 thing = things + which * 16, player = c_actors.address(), model = 0x801ad830;
    const Ref<s16> parts{thing + 12};
    const auto kept = [](s32 bit, s32 actor) { return Ref<u16>(0x801ad6e8 + bit * 8 + actor * 2); };
    const auto sets = [&](u32 bits) { write<u32>(flags.address(), flags | bits); };
    s32 distance = 3000;
    s16 angle = 0, step = 0;
    bool isHeld = false, hasSound = false;
    const auto build = [&](s16 x, bool isBlended) {
        {
            const Stack blended(4);
            write<u32>(blended.address(), isBlended ? 0x100 : 0);
            loadItem(model, room, parts, x, 256, 31552, blended.address());
        }
        loadPictureFile();
        hasSound = read<u32>(place) && place;
    };
    const auto hasTwo = [&] { return read<s32>(thing + 12) >= 2; };

    u32 a3 = u32(s32(how));
    dropShadeRequest();
    if (inputMode() > 0) {
        const s16 index = loadAnimations(player, room, 56);
        // addBlock leaves the address of the first record it adds there, or how many there are when there is no room, or the 6.
        const u16 used = read<u16>(0x801bc15a);
        a3 = index < 0 ? 6 : s16(used) + 6 >= 200 ? used : 0x801bc160 + s16(used) * 8;
        addBlock(player, room, index, 6);
    }
    while (true) {
        switch (step) {
            case 0:
                if (!leavePlay(0, 0, 0, a3)) break;
                for (s32 i = 0; i < 4; i++) {
                    for (s32 bit = 0; bit < 3; bit++) write<u16>(kept(bit, i).address(), c_actors[i].flags() & c_hidden[bit] ? 1 : 0);
                }
                if (place) {
                    isHeld = !read<u16>(0x801af1f0);
                    if (isHeld) {
                        requestShade();
                        holdZone(Ptr<u8>(scene), read<s16>(place + 14));
                        hideFrom(1);
                    }
                    placeAt(c_actors, read<s16>(place + 8) << 12, read<s16>(place + 10) << 12);
                    (*c_actors).heading() = read<u16>(place + 12);
                }
                step++;
                break;
            case 1:
                if (!(how & 0x80)) loadModelFile(room, read<u32>(thing));
                if (inputMode() > 0) {
                    write<u16>(chosen.address(), 0x4000 | (how & 4 ? 5 : how & 2 ? 2 : 0));
                    playOut(player, chosen);
                    step++;
                } else {
                    sets(0x800);
                    hideFrom(0);
                    step = 11;
                }
                break;
            case 2:
                if (sceneState()) break;
                build(640, which == 24 ? false : which == 40 ? true : hasTwo());
                step++;
                break;
            case 3:
                if (!playOut(player, chosen) || sceneState()) break;
                startFade(0, 4, 1);
                step++;
                break;
            case 4:
                if (inputMode() > 0) break;
                if (hasSound) {
                    playBank(Ptr<Bank>(read<u32>(place)), read<s16>(place + 4), read<s16>(place + 6), -1);
                    for (s32 i = 0; i < 10; i++) library::nextFrame();
                    hasSound = false;
                }
                sets(0x80);
                library::nextFrame();
                setUpPicture();
                sets(0x800);
                hideFrom(0);
                startFade(255, 4, 1);
                distance = 3000;
                step++;
                break;
            case 5:
                loadZone(scene, read<u8>(scene + 0x11));
                write<u32>(scene + 0x44, text);
                write<u32>(scene + 0x40, read<u32>(scene + 0x40) | 4);
                step++;
                break;
            case 6:
                if (read<u32>(scene + 0x3c) & 4 || sceneState()) break;
                startFade(0, -1, 1);
                step++;
                break;
            case 7: step += inputMode() == 0; break;
            case 11:
                if (sceneState()) break;
                build(320, hasTwo());
                step++;
                break;
            case 12:
                if (sceneState()) break;
                sets(0x80);
                setUpPicture();
                step = 4;
                break;
            default:
                setView(Ptr<Scene>(scene));
                if (isHeld) releaseZone(scene, -1);
                requestShade();
                write<u32>(flags.address(), flags & ~0x800u);
                leavePicture(scene, how & 1);
                (*c_actors).state() = 0;
                for (s32 i = 0; i < 4; i++) {
                    for (s32 bit = 0; bit < 3; bit++) {
                        if (!kept(bit, i)) c_actors[i].flags() &= ~c_hidden[bit];
                    }
                }
                popPicture();
                return 1;
        }
        if (step >= 5 && step != 11) {
            drawPicture();
            library::lookFrom(0, 0, distance, 0, 0, 0, 0);
            if (distance > nearest) distance -= 100;
            angle = (angle + 64) & 0xfff;
            drawItem(model, parts, angle, read<s32>(thing + 8));
        }
        library::nextFrame();
        a3 = leftoverA3();
    }
}

}  // namespace

s32 game::showFoundThing(u32 scene, s32 which, u32 text, s16 how, u32 things, u32 place) { return show<500>(scene, which, text, how, things, place); }

namespace {

// Stops further away.
s32 showFoundThingBroken(u32 scene, s32 which, u32 text, s16 how, u32 things, u32 place) { return show<600>(scene, which, text, how, things, place); }

}  // namespace

PORT(0x8011e858, showFoundThing, showFoundThingBroken)
