#include "ported.h"
#include "registry.h"

// 8011fe44  void showMovie(Scene* scene, s32 number, s16 isDark, s16 after)
//
// Shows a movie in the middle of the game, and brings the room back.
//   Before. How loud the seven sounds of c_stock are (stockOf, 80130504h) goes to the halfwords at 801adb10h, and 16 for each to those at 801adb20h; setAllStock (801303d8h) with 16. When the third argument is zero and the screen isn't dark, by what inputMode (8011ce38h) returns, it fades to 0 (startFade, 8011cdach, -1 step), a frame at a time
//   (8018539ch) until it is. In any other case nine frames go by. Then a fade to 255 with no steps, the video memory of both buffers, 512 by 480 from (0, 0), is filled with black, silence (80130434h), and two more frames. Bit 7 of the word at +0ae8h of the scene is set, and once more after the movie.
//   The movie: playMovie (80133b8ch) with the number and 1.
//   After it. setStock (8013032ch) and setSecondStock (801303a0h) get the two lists. Unless the last argument is 2 the models of the actors, whose room the movie needed, are loaded again: clearBlocks (8013a038h), and for each actor whose kind, the halfword at +4, isn't -1 loadActorsModel (8013a16ch) and, whatever that returns, setUpModel
//   (8013a208h), then numberRecords (801464ach); and after movies 2, 21 and 22 the function at the address in the word at 801adb30h is called with the scene, if there is one. No session has had one.
//   A fade to 0 without steps. When the last argument is 1 the scene comes back as well: showZone (80123f14h) with its zone, the byte at +11h, a fade to 255 with -1, and bit 7 is cleared.
// The fade's third argument is always 1. A list of eight halfwords on the stack, zeros and a -1, is made and not used.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 frames>
void show(u32 scene, s32 number, s16 isDark, s16 after) {
    const Ref<u32> flags{scene + 0xae8}, function{0x801adb30};
    const Ref<u32> room{0x80191318};
    const Ptr<s16> first{0x801adb10}, second{0x801adb20};
    for (s32 i = 0; i < 7; i++) {
        write<u16>((first + i).address(), stockOf(i));
        write<u16>((second + i).address(), 16);
    }
    setAllStock(16);
    if (!isDark && inputMode() > 0) {
        startFade(0, -1, 1);
        do library::nextFrame();
        while (inputMode() > 0);
    } else {
        for (s32 i = 0; i < frames; i++) library::nextFrame();
    }
    startFade(255, 0, 1);
    {
        const Stack rectangle(8);
        write<u32>(rectangle.address(), 0);
        write<u16>(rectangle.address() + 4, 512);
        write<u16>(rectangle.address() + 6, 480);
        library::clearImage(rectangle.address(), 0, 0, 0);
    }
    write<u32>(flags.address(), flags | 0x80);
    silence();
    library::nextFrame();
    library::nextFrame();
    playMovie(number, 1);
    write<u32>(flags.address(), flags | 0x80);
    setStock(first);
    setSecondStock(second);
    if (after != 2) {
        clearBlocks();
        for (s32 i = 0; i < 4; i++) {
            const Actor actor = c_actors[i];
            if (actor.kind() == -1) continue;
            loadActorsModel(actor.base, room);
            setUpModel(actor.base, actor.number(), room);
        }
        numberRecords();
        if ((number == 2 || number == 21 || number == 22) && function) call(function, scene);
    }
    startFade(0, 0, 1);
    if (after == 1) {
        showZone(scene, read<u8>(scene + 0x11), 0);
        startFade(255, -1, 1);
        write<u32>(flags.address(), flags & ~0x80u);
    }
}

}  // namespace

void game::showMovie(u32 scene, s32 number, s16 isDark, s16 after) { show<9>(scene, number, isDark, after); }

namespace {

// Waits a frame less.
void showMovieBroken(u32 scene, s32 number, s16 isDark, s16 after) { show<8>(scene, number, isDark, after); }

}  // namespace

PORT(0x8011fe44, showMovie, showMovieBroken)
