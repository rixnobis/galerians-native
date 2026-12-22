#include "effects.h"
#include "registry.h"

// 801305d8  void changeVolume(s16 number)
//
// What playKept (8013008ch) starts for each sound it keeps track of: takes the volume from where it is to where it should be, a step each frame. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h). The number is that of the record of 24 bytes at 801bfbe8h (see playKept), whose
//   +12h  is the volume now, and +14h what it should be
//   +0ch  is the step. When the volume has to go down it is taken as negative, whatever its sign; a negative one also goes down when it should go up
// The volume becomes what it should be when less than a step is missing, and else it changes by the step, which stays as it is in the record.
// By the halfword at +0ah, which playKept has 1 in for a sound at a place, that volume goes to both sides, for 0, or placeSound (80130each) makes two of it by the place at +0eh, for 1. For anything else the two are those of the frame before, or what is on the stack.
// They are set for the sequence at +14h of the bank (SsSeqSetVol), or for the voice at +8 if the word at +10h of the bank is zero (SsUtSetVVol). A bank has 28 bytes, and where they begin is taken from +0 of the record once, before the first frame, but which one, at +4, every time.
// It ends when the voice at +8 is zero or less after a frame, so stopAll (80130764h) ends it by that.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 most>
void change(s16 number) {
    const u32 record = (c_stock + number).address();
    const u32 banks = read<u32>(record);
    const Stack stack(24);
    const Ptr<s16> left{stack.address()}, right{stack.address() + 2};
    const auto absolute = [](s32 value) { return value < 0 ? -value : value; };
    do {
        const s16 now = read<s16>(record + 18), goal = read<s16>(record + 20);
        s16 step = read<s16>(record + 12);
        if (goal < now && step > 0) step = -step;
        write<u16>(record + 18, absolute(s16(goal - now)) < absolute(step) + most ? goal : now + step);
        const s16 kind = read<s16>(record + 10), volume = read<s16>(record + 18);
        if (kind == 0) {
            *left = volume;
            *right = volume;
        } else if (kind == 1) {
            placeSoundAt(read<s16>(record + 14), read<s16>(record + 16), volume, left, right);
        }
        const u32 bank = banks + read<s16>(record + 4) * 28;
        if (read<u32>(bank + 16)) {
            library::seqSetVolume(read<s16>(bank + 20), *left, *right);
        } else {
            library::voiceSetVolume(read<s16>(record + 8), *left, *right);
        }
        library::nextCall();
    } while (read<s16>(record + 8) > 0);
}

void changeVolume(s16 number) { change<0>(number); }

// Is there too early.
void changeVolumeBroken(s16 number) { change<2>(number); }

}  // namespace

PORT(0x801305d8, changeVolume, changeVolumeBroken)
