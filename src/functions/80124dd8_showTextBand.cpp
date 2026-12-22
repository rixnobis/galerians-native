#include "projector.h"
#include "registry.h"

// 80124dd8  void showTextBand()
//
// Darkens the lower part of the screen, lines 184 to 239, for a text. Runs next to a task (callInTask, 80184d00h), started by startOnce (801251b4h), a frame at a time (80184f24h), as long as there is a text.
// Each line is a shaded quadrilateral one line high and 320 wide, with what is subtracted from the picture: the left end of an even line has the first of two levels and the right end the second, and an odd line has them the other way around. So the lines come in from both sides.
// They are at 801ae218h, 36 bytes each, 56 for a frame buffer, and are hung in entry 10 of the ordering table, with the primitive at 801af1d8h, 12 bytes for each buffer, that says how to blend, in front of them.
//   in    each frame the first level goes up by 16, until it is 48, and then it is 64 and the second goes up the same way. This lasts as long as the halfword at 801ae214h isn't zero
//   out   then the levels go down by 16 a frame, the first one first, until both are zero, and one frame more
// It is over at once when bit 7 of the word at +0ae8h of the scene is set at the start of a frame, and on the way out also when the halfword isn't zero any more.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 rows>
void show() {
    const u32 lines = 0x801ae218, modes = 0x801af1d8;
    const Ref<s16> isWanted{0x801ae214};
    const Scene scene = *c_scene;
    s16 first = 0, second = 0;
    const auto draw = [&] {
        for (s32 i = 0; i < rows; i++) {
            const u32 line = lines + frameBuffer() * 2016 + i * 36;
            const u8 left = i & 1 ? second : first, right = i & 1 ? first : second;
            for (u32 corner = 0; corner < 4; corner++) {
                for (u32 k = 4; k < 7; k++) write<u8>(line + corner * 8 + k, corner & 1 ? right : left);
            }
            setCorners(line, 8, 0, i + 184, 320, i + 185);
            library::addPrim(drawnBuffer().table() + 40, line);
        }
        library::addPrim(drawnBuffer().table() + 40, modes + frameBuffer() * 12);
    };
    for (s32 i = 0; i < rows; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 line = lines + buffer * 2016 + i * 36;
            library::setShadedQuad(line);
            library::setSemiTrans(line, 1);
            library::setDrawMode(modes + buffer * 12, 0, 0, library::texturePage(0, 2, 0, 0), 0);
        }
    }
    do {
        if (scene.flags() & 0x80) return;
        library::nextCall();
        if (first < 48) {
            first += 16;
        } else {
            first = 64;
            second = second < 48 ? second + 16 : 64;
        }
        draw();
    } while (isWanted);
    do {
        if (scene.flags() & 0x80 || isWanted) return;
        library::nextCall();
        if (first > 16) {
            first -= 16;
        } else {
            first = 0;
            second = second > 16 ? second - 16 : 0;
        }
        draw();
    } while (first || second);
    library::nextCall();
}

void showTextBand() { show<56>(); }

// Leaves out the last line.
void showTextBandBroken() { show<55>(); }

}  // namespace

PORT(0x80124dd8, showTextBand, showTextBandBroken)
