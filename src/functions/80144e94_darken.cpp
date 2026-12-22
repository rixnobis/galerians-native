#include "effects.h"
#include "registry.h"

// 80144e94  void darken(u32 thing)
//
// What fadeColours (80144fcch) starts: takes the colour of the light on a thing from what it is, the three bytes at 801c7a78h, down to 70 for each part, 8 a frame. Runs next to a task (callInTask, 80184d00h), a frame at a time (80184f24h).
// The colour is given with setColours (80145148h), together with another one, the four bytes at 8011ac6ch; both are on its own stack. A part becomes 70 when 8 less would be under 71. In the frame in which all three are 70 that is still given and shown, and then it is over.
//
// Side effects: those of setColours. Returns nothing.

using namespace game;

namespace {

template <s32 least>
void fade(u32 thing) {
    const Stack stack(32);
    const u32 first = stack.address(), second = first + 8;
    library::fill(second, 0, 4);
    for (u32 i = 0; i < 3; i++) write<u8>(second + i, read<u8>(0x801c7a78 + i));
    write<u32>(first, read<u32>(second));
    write<u32>(second, read<u32>(0x8011ac6c));
    s32 over;
    do {
        over = 0;
        for (u32 i = 0; i < 3; i++) {
            const s32 less = read<u8>(first + i) - 8;
            write<u8>(first + i, less > least ? less : least);
            if (less <= least) over++;
        }
        setColours(thing, first, second);
        library::nextCall();
    } while (over != 3);
}

void darken(u32 thing) { fade<70>(thing); }

// Stops sooner.
void darkenBroken(u32 thing) { fade<80>(thing); }

}  // namespace

PORT(0x80144e94, darken, darkenBroken)
