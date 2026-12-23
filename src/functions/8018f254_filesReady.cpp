#include "ported.h"
#include "registry.h"

// 8018f254  u32 filesReady()
//
// Whether files can be read now, with the drive done playing sound; if it isn't, this asks for that. While the word at 801acb68h isn't 0, commands are under way, it only returns 0. Otherwise the request at 801eb6d8h becomes 0, and the rest goes by the state in the word at 801eb6c8h.
// With 0, nothing to do with sound, clearCommands (8018fda8h), and 1 is the result. With 1, it has ended, the same, and the state and the word at 801acb80h become 0. With 2, playing, the request becomes 3, to stop, with 0 in the three words behind it, and the result is 0. With anything else it is 0 as well.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 request>
u32 ready() {
    if (read<u32>(0x801acb68)) return 0;
    Ref<u32> state(0x801eb6c8);
    const Ptr<u32> asked{0x801eb6d8};
    asked[0] = 0;
    switch (state) {
        case 0: call(0x8018fda8); return 1;
        case 1:
            call(0x8018fda8);
            state = 0;
            write<u32>(0x801acb80, 0);
            return 1;
        case 2:
            for (u32 i = 1; i < 4; i++) asked[i] = 0;
            asked[0] = request;
            return 0;
        default: return 0;
    }
}

u32 filesReady() { return ready<3>(); }

// Asks for more instead.
u32 filesReadyBroken() { return ready<2>(); }

}  // namespace

PORT(0x8018f254, filesReady, filesReadyBroken)
