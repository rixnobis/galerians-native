#include "ported.h"
#include "registry.h"

// 8018635c  void settlePad(u8 port, u32 pad)
//
// Has the motors of a pad do what they are told, once the library is far enough with it. The port is any but 0 for the second one, which is 16 for the library. By what PadGetState (8018281ch) says: with 0, no pad, nothing. With 1 the byte at +56 of the pad becomes 0, so that everything is done again.
// While that byte is 0, PadSetAct (80182bdch) is told where the two bytes for the motors are, by the word at +36. When the state is 2 the byte becomes 1, since such a pad knows nothing else. When it is 6 PadSetActAlign (80182b5ch) gets the table at 801ac980h, and if it takes it the byte becomes 1.
// While it isn't 0, and the state is 6, PadSetActAlign is called again all the same.
//
// Side effects: those, and what the library does. Returns nothing.

using namespace game;

namespace {

template <u32 ready>
void settle(u8 port, u32 pad) {
    const u32 slot = port ? 16 : 0;
    const s32 state = call<s32>(0x8018281c, slot);
    if (!state) return;
    Ref<u8> isSet(pad + 56);
    if (state == 1) isSet = 0;
    if (isSet) {
        if (state == 6) call(0x80182b5c, slot, 0x801ac980u);
        return;
    }
    call(0x80182bdc, slot, read<u32>(pad + 36), 2);
    if (state == 2) isSet = ready;
    if (state == 6 && call<s32>(0x80182b5c, slot, 0x801ac980u)) isSet = ready;
}

void settlePad(u8 port, u32 pad) { settle<1>(port, pad); }
void settlePadBroken(u8 port, u32 pad) { settle<2>(port, pad); }

}  // namespace

PORT(0x8018635c, settlePad, settlePadBroken)
