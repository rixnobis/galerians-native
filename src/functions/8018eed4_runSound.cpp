#include "drive.h"
#include "registry.h"

// 8018eed4  void runSound()
//
// What the sound from the disc needs in every frame (see drive.h). The word at 801acb24h counts from 0 to 7, and takeAnswer (8018fb78h) looks what the drive says. When the state at 801eb6c8h is 0 and nothing is asked for, that is all; when something is it becomes 1. Unless a command is under way, the word at 801acb68h, takeRequest (8018ed50h).
// Then the word at 801acb78h goes down by one, and if it is still above 0 that is all. Otherwise it becomes 1 again, and the rest goes by the state.
//
// With 1, nothing plays, by the word at 801acb80h: with 1, that it has ended, beginQuestion (8018f5f0h), and if the status of the drive (8018fdf0h) doesn't have bit 1, the motor is on, 8018f618h, and the word at 801acb78h becomes 30. With 6, a pause was sent, but none is under way any more, beginPause (8018f5c8h).
// With 2, it plays, only when no command is under way and the word at 801acb80h is 4: if the word at 801acb7ch isn't 0, which it is then, or the place of the drive (8018fe94h) is behind the last sector, the word at 801eb6d0h, or more than 32 sectors in front of the first, it is to stop:
// CdReadyCallback(0) (801731d8h), the state becomes 3, and the words at 801acb68h and 801acb80h 1 and 5. The numbers are signed. Otherwise the word at 801acb78h stays 1.
// With 3, it stops: if the word at 801acb80h is 5, the one at 801acb70h, how loud, goes down by 4096, and once it is below 0 it becomes 0 and beginPause follows. In any case sendVolume (8018f534h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 quieter>
void run() {
    Ref<u32> state(drive::c_done), stops(0x801acb7c);
    const Ref<u32> busy(0x801acb68), phase(0x801acb80);
    Ref<s32> stays(0x801acb78);
    write<u32>(0x801acb24, (read<u32>(0x801acb24) + 1) & 7);
    call(0x8018fb78);
    if (!state) {
        if (!read<u32>(drive::c_asked)) return;
        state = 1;
    }
    if (!busy) call(0x8018ed50);
    stays -= 1;
    if (stays > 0) return;
    stays = 1;
    if (state == 1) {
        if (phase == 1) {
            call(0x8018f5f0);
            if (!(call<u32>(0x8018fdf0) & 2)) call(0x8018f618);
            stays = 30;
        } else if (phase == 6) {
            if (!busy) call(0x8018f5c8);
        }
    } else if (state == 2) {
        if (busy || phase != 4) return;
        const auto isOutside = [] {
            if (read<s32>(drive::c_done + 8) < call<s32>(0x8018fe94)) return true;
            const s32 first = read<u32>(drive::c_done + 4) - 32;
            return call<s32>(0x8018fe94) < first;
        };
        if (stops || isOutside()) {
            stops = 0;
            drive::beginStopping();
        }
    } else if (state == 3) {
        if (phase == 5) {
            Ref<s32> loud(0x801acb70);
            loud -= quieter;
            if (loud < 0) {
                loud = 0;
                call(0x8018f5c8);
            }
        }
        call(0x8018f534);
    }
}

void runSound() { run<4096>(); }
void runSoundBroken() { run<2048>(); }

}  // namespace

PORT(0x8018eed4, runSound, runSoundBroken)
