#include "ported.h"
#include "registry.h"

// 80185cc8  void takePad(u8* data, u8 port, u8 slot)
//
// Takes in what one pad has sent. The first byte is 0 when it did, and the high half of the second one says what it is. 4 is a pad with buttons only: takeButtons (80185e14h) gets what is behind the two bytes, and the 64 bytes of the pad at 801ac900h, by the port, then settlePad (8018635ch) the port and those, and the byte for the port at 801ac8d0h becomes the third argument with bit 2 set.
// 7 is one with sticks: the same with 80185f68h in place of takeButtons, and bit 4. Anything else is left alone.
// When nothing came the third and fourth byte of the data become 0, and so do the byte at 801ac8d0h, and the three halfwords whose addresses are at the beginning of the pad: held, pressed, repeated.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u8 sticks>
void take(Ptr<u8> data, u8 port, u8 slot) {
    const u32 pad = 0x801ac900 + port * 64;
    Ref<u8> kind(0x801ac8d0 + port);
    if (data[0]) {
        data[2] = 0;
        data[3] = 0;
        kind = 0;
        for (u32 i = 0; i < 3; i++) write<u16>(read<u32>(pad + i * 4), 0);
        return;
    }
    const u32 sent = data[1] >> 4;
    if (sent == 4) {
        call(0x80185e14, data + 2, pad);
        call(0x8018635c, port, pad);
        kind = slot | 4;
    } else if (sent == 7) {
        call(0x80185f68, data + 2, pad);
        call(0x8018635c, port, pad);
        kind = slot | sticks;
    }
}

void takePad(Ptr<u8> data, u8 port, u8 slot) { take<16>(data, port, slot); }

// Takes one with sticks for one without.
void takePadBroken(Ptr<u8> data, u8 port, u8 slot) { take<4>(data, port, slot); }

}  // namespace

PORT(0x80185cc8, takePad, takePadBroken)
