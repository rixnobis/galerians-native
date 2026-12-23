#include "ported.h"
#include "registry.h"

// 801858e0  s32 runEverything(u32 a, u32 b)
//
// What the library's start calls: sets everything up, runs the game, 8011c82ch, with its own two arguments, and puts everything away when that comes back. Returns 0. In this order:
// 80165f7ch; ResetCallback (80172560h); SetRCnt (8017e060h) for root counter 1, f2000001h, with ffffh and 2000h, and StartRCnt (8017e134h); resetFrames (80185a18h); setUpDrive (8018e0e4h); SetVideoMode (80172fe0h) with the word at 80193e1ch; ResetGraph(0) (801789a0h); SetGraphDebug(0) (80178b14h); 80186534h; SetDispMask(0) (80178c84h); 801866ach with 0; 8017ebd0h; setUpPads (80185c0ch);
// useSticks(0, 1) (801864b8h); DrawSyncCallback (80178c24h) with noteLines (80185b0ch); setUpHeap (8018554ch) with the words at 80193e14h and 80193e18h; 8018669ch with what GetRCnt (8017e0fch) says of counter 1; and the game.
// Then 801827b0h; DrawSyncCallback(0); StopRCnt (8017e164h) for counter 1; 8017ec40h; 801866dch; and 80172654h.
//
// Side effects: those.

using namespace game;

namespace {

constexpr u32 c_lines = 0xf2000001;

template <s32 sticks>
s32 run(u32 a, u32 b) {
    call(0x80165f7c);
    call(0x80172560);
    call(0x8017e060, c_lines, 0xffff, 0x2000);
    call(0x8017e134, c_lines);
    call(0x80185a18);
    call(0x8018e0e4);
    call(0x80172fe0, read<u32>(0x80193e1c));
    call(0x801789a0, 0);
    call(0x80178b14, 0);
    call(0x80186534);
    call(0x80178c84, 0);
    call(0x801866ac, 0);
    call(0x8017ebd0);
    call(0x80185c0c);
    call(0x801864b8, 0, sticks);
    call(0x80178c24, 0x80185b0cu);
    call(0x8018554c, read<u32>(0x80193e14), read<u32>(0x80193e18));
    call(0x8018669c, call<u32>(0x8017e0fc, c_lines));
    call(0x8011c82c, a, b);
    call(0x801827b0);
    call(0x80178c24, 0);
    call(0x8017e164, c_lines);
    call(0x8017ec40);
    call(0x801866dc);
    call(0x80172654);
    return 0;
}

s32 runEverything(u32 a, u32 b) { return run<1>(a, b); }

// Without the sticks.
s32 runEverythingBroken(u32 a, u32 b) { return run<0>(a, b); }

}  // namespace

PORT(0x801858e0, runEverything, runEverythingBroken)
