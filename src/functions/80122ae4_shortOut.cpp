#include "effects.h"
#include "registry.h"

// 80122ae4  void shortOut()
//
// The task for the player's power getting out of control: Rion shorts. tryEvent (80122a94h) starts it as an event of the scene. It takes no arguments, and goes by steps, a frame each (nextFrame, 8018539ch).
// Before: dropShadeRequest (801239d0h), the animations number 58 for the player, by the address in the word at 80191318h, and added with 2 (loadAnimations, 8012cc4ch, addBlock, 8012ccach), the player's own function is 1 (setHandler, 8013b7b4h), and what stockOf (80130504h) says of the seven drugs is put aside.
//   0  setAllStock(8), and goes on
//   1  waits for ten frames, and for leavePlay (80145f4ch). Then each actor of kind 38 that there is loses bit 17 of its flags and gets the same animations; the player's function is the usual one (defaultHandler, 8013b608h); the bank of sounds number 176 is loaded with the notes at 80191e80h (replaceBanks, 8012f4dch); shakeScreen (80149f5ch) starts next to a task, by callInTask
//      (80184d00h); and two sounds of the bank whose address is in the word at 801bfa08h, 2 and 3 of the first, are played, by playBank (8012fa98h). Goes on
//   2  animation 16384, so 0 with bit 14, at half speed (playOutSlowly, 80145da4h). At frame 14 of it showSparks starts, counted, from point 15, and a note, 0 of 0, key 60, as loud as it goes. A strength goes up by one at every eighth frame, by the halfword at 801e2282h, until it would be over 10, and from then on down again.
//      When the animation is over and the strength zero, it goes on. The number that turns the strength around is the one that counted frames before; when an actor of kind 38 was there, it is the number of the animations it got instead, and then the strength never goes up when that isn't zero
//   3  animation 16385, the same way. showSparks starts at frame 2 from point 0, at 6 from 15, and at 10 from 27 and once more from 28. When it is over the drugs' stock is what it was (setStock, 8013032ch), the second number of each 8 (setSecondStock, 801303a0h), and it goes on
//   4  the word at 80193254h becomes zero, which stops shakeScreen, both sounds are stopped (stopSound, 8012fca4h), the halfword at 801af970h becomes 1, the player stands (80143c94h), freeActors (8014603ch), requestShade (801239f8h), and that is all
// The strength had to do with something else once: its product with the sine and the cosine of an angle is computed in every frame of step 2, and not used. The port leaves that out.
// leavePlay gets what is in $a3 the first time, which addBlock left.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 strongest>
void shortCircuit() {
    const u32 player = c_actors.address(), sparks = 0x80155524;
    const Ref<u32> room{0x80191318}, bank{0x801bfa08};
    const Stack stack(88);
    const Ptr<s16> kept{stack.address()}, eights{stack.address() + 16};
    s16 step = 0, waits = 0, sound = 0, other = 0;
    s32 strength = 0;

    dropShadeRequest();
    const s16 index = loadAnimations(player, room, 58);
    // What addBlock leaves in $a3: the address of the first record it adds, how many there are when there is no room, or the 2.
    const u16 count = read<u16>(0x801bc15a);
    const u32 a3 = index < 0 ? 2 : s16(count) + 2 >= 200 ? count : 0x801bc160 + s16(count) * 8;
    addBlock(player, room, index, 2);
    setHandler(Ptr<u8>(player), 1);
    for (s32 i = 0; i < 7; i++) {
        kept[i] = stockOf(i);
        eights[i] = 8;
    }
    do {
        library::nextFrame();
        switch (step) {
            case 0:
                setAllStock(8);
                waits = 10;
                step++;
                break;
            case 1:
                if (waits) waits--;
                if (!leavePlay(0, 0, 0, a3) || waits) break;
                for (s32 i = 0; i < 4; i++) {
                    const Actor actor = c_actors[i];
                    if (actor.kind() != 38) continue;
                    write<u32>(actor.flags().address(), actor.flags() & ~0x20000u);
                    waits = loadAnimations(actor.base, room, 58);
                    addBlock(actor.base, room, waits, 2);
                }
                defaultHandler(c_actors);
                replaceBanks(0x80191e80, 176);
                library::callInTask(0x80149f5c, 0, 0, 0);
                sound = playBank(Ptr<Bank>(bank), 0, 2, -1);
                other = playBank(Ptr<Bank>(bank), 0, 3, -1);
                step++;
                break;
            case 2:
                if (!(read<u16>(0x801e2282) & 7)) {
                    if (waits) {
                        if (strength > 0) strength--;
                    } else if (++strength > strongest) {
                        waits = 1;
                        strength = strongest;
                    }
                }
                if (reaches(player, 14)) {
                    startCounted(sparks, 0x8000, player);
                    playNote(Ptr<Bank>(bank), 0, 0, 60, 127, 127, -1);
                }
                if (playOutSlowly(player, 16384) && !strength) step++;
                break;
            case 3:
                if (reaches(player, 2)) startCounted(sparks, 1, player);
                if (reaches(player, 6)) startCounted(sparks, 0x8000, player);
                if (reaches(player, 10)) {
                    startCounted(sparks, 0x8000000, player);
                    startCounted(sparks, 0x10000000, player);
                }
                if (!playOutSlowly(player, 16385)) break;
                setStock(kept);
                setSecondStock(eights);
                step++;
                break;
            default:
                step = -1;
                write<u32>(0x80193254, 0);
                stopSound(bank, 0, sound);
                stopSound(bank, 0, other);
                write<u16>(0x801af970, 1);
                stand(player);
                freeActors();
                requestShade();
        }
    } while (step >= 0);
}

void shortOut() { shortCircuit<10>(); }

// Turns around a bit earlier.
void shortOutBroken() { shortCircuit<9>(); }

}  // namespace

PORT(0x80122ae4, shortOut, shortOutBroken)
