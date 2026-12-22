#include "ported.h"
#include "registry.h"

// 80128d94  u16 uploadPageTo(const u16* picture, s16 x, s16 y)
//
// Uploads a picture without colours to a place in video memory, with uploadPage (80165f0ch), and waits for it. Its halfwords are the mode at +2, the width at +4 and the height at +6, and the texels begin at +8. Returns the texture page.
//
// Side effects: those.
//
// No session has called it.

using namespace game;

namespace {

template <u32 start>
u16 upload(u32 picture, s16 x, s16 y) {
    const u16 page = uploadPage(picture + start, read<u16>(picture + 2), 0, x, y, read<u16>(picture + 4), read<u16>(picture + 6));
    library::drawSync(0);
    return page;
}

u16 uploadPageTo(u32 picture, s16 x, s16 y) { return upload<8>(picture, x, y); }

// Begins at another word.
u16 uploadPageToBroken(u32 picture, s16 x, s16 y) { return upload<12>(picture, x, y); }

}  // namespace

PORT(0x80128d94, uploadPageTo, uploadPageToBroken)
