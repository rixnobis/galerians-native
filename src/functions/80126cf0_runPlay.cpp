#include "ported.h"
#include "registry.h"

// 80126cf0  void runPlay()
//
// The task for playing: loads what is needed, has each room run for as long as the player is in it, and goes on to the next one. It works on the scene at 801af308h and waits with nextFrame (8018539ch). By the bits of the word at +0ae8h of the scene:
//   bit 2   the room is over        bit 1   and so is this place, whose rooms are entered with enterRoom (80126a44h)
//   bit 3   the part, too (startPart, 801269c8h)        bit 4   and everything
// Each is cleared before what it ends begins, and looked at only when the one before it is set.
// At the beginning startFade (8011cdach) to 0 at once, and startPlay (801268f0h), with 1 when the word at +248h of the scene is zero. Bit 5 is set, 4 and 24 are cleared, and with 80162378h three words are zeroed, at 80193998h, 8019399ch and 801939a0h.
// For a part: startPart, loadLetters (80129bb8h), and a frame. For a place: enterRoom, and a frame. For a room
//   startTaskOnce (8012b3e4h), which shows nine small pictures while it is loaded, and the word at 801912fch is 1 meanwhile, so that files are read without waiting. SsSetTickMode with 2 and SsStart.
//   Bit 6 is set, 2, 7, 10 and 27 are cleared. clearFlag17OnAll (801440e0h), forgetCalls, the library's 80184f4ch as a task, twice, which has calls in tasks work again and gets no arguments, a frame, startRoom (80126a78h), and frames until bit 6 is clear.
//   loadActors (801400ach), loadZone (80123d80h) for the zone in the halfword at 801af2b0h, and frames until sceneState says 0. showZone (80123f14h) with 1, relight (80144348h), poseActors (80147ad4h).
//   The word at 801912fch is 0, bit 5 is cleared, and 8012b428h zeroes the word at 8019179ch, which ends the pictures. With bit 8 set startPrepared (80125eech), and else a fade to 255 with -1.
//   Every frame, unless bit 7 is set: when the byte at +11h isn't that zone, showZone with 0 and relight. Then runRoom (801471f4h). When the word at 80193e08h isn't zero, action 24 (isPressed, 80165cech, with the halfword at 801ac8dch) has 8011c80ch set the word at 80190e08h to 1, and when that is set (8011c81ch) leaveScene (80126c74h) with 0: a way out for a machine without a
//   disc, I think. linkMaskedPrimitives (80124c18h). leftoverCopy (80124d80h), also with bit 7, does nothing.
//   When it is over stopAll (80130764h), all tasks but this one are ended (80185334h), the halfwords at +4 and +0ch of the scene go to +6 and +0eh, bit 5 is set, and a frame.
// After a part SsEnd, 80165364h, which is empty, the library's 80168300h and 8016a990h, and 8011cfd0h, which makes four words -1, every other one from 80190e94h on: what the slots of loadSlot (8011d0a8h) hold, by where they are.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u16 bright>
void run() {
    const u32 scene = 0x801af308;
    const Ref<u32> flags{scene + 0xae8}, isLoading{0x801912fc}, hasNoDisc{0x80193e08};
    const Ref<s16> zone{0x801af2b0};
    const auto change = [&](u32 set, u32 clear) { write<u32>(flags.address(), (flags | set) & ~clear); };
    const bool isNew = !read<u32>(scene + 0x248);
    startFade(0, 0, 1);
    startPlay(scene, isNew);
    change(0x20, 0x1000010);
    for (u32 i = 0; i < 3; i++) write<u32>(0x80193998 + i * 4, 0);
    do {
        change(0, 8);
        startPart(scene);
        loadLetters();
        library::nextFrame();
        do {
            change(0, 2);
            enterRoom(scene);
            library::nextFrame();
            do {
                startTaskOnce();
                write<u32>(isLoading.address(), 1);
                call(0x8016d3a0, 2);
                call(0x8016d4b0);
                change(0x40, 0x8000484);
                clearFlag17OnAll();
                library::forgetCalls();
                for (s32 i = 0; i < 2; i++) library::startTask(0x80184f4c, 0, 0, 0);
                library::nextFrame();
                startRoom(scene);
                do {
                    library::nextFrame();
                } while (flags & 0x40);
                loadActors();
                loadZone(scene, zone);
                do {
                    library::nextFrame();
                } while (sceneState());
                showZone(scene, zone, 1);
                relight(Ptr<u8>(scene));
                poseActors();
                write<u32>(isLoading.address(), 0);
                change(0, 0x20);
                write<u32>(0x8019179c, 0);
                if (flags & 0x100) {
                    startPrepared(Ptr<Scene>(scene), 0, 0, leftoverA3());
                } else {
                    startFade(bright, -1, 1);
                }
                do {
                    if (!(flags & 0x80)) {
                        if (read<u8>(scene + 0x11) != zone) {
                            showZone(scene, zone, 0);
                            relight(Ptr<u8>(scene));
                        }
                        runRoom(scene);
                        if (hasNoDisc && u16(isPressed(24, read<u16>(0x801ac8dc)))) write<u32>(0x80190e08, 1);
                        if (hasNoDisc && read<u32>(0x80190e08)) leaveScene(scene, 0);
                        linkMaskedPrimitives(scene);
                    }
                    library::nextFrame();
                } while (!(flags & 4));
                stopAll();
                library::endTasks(0xffff);
                write<u16>(scene + 6, read<u16>(scene + 4));
                write<u16>(scene + 14, read<u16>(scene + 12));
                change(0x20, 0);
                library::nextFrame();
            } while (!(flags & 2));
        } while (!(flags & 8));
        call(0x8016d490);
        call(0x80168300);
        call(0x8016a990);
        for (u32 i = 0; i < 4; i++) write<u32>(0x80190e94 + i * 8, 0xffffffff);
    } while (!(flags & 0x10));
}

void runPlay() { run<255>(); }

// Stays a bit darker.
void runPlayBroken() { run<254>(); }

}  // namespace

PORT(0x80126cf0, runPlay, runPlayBroken)
