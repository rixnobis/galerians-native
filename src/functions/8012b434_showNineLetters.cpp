#include "effects.h"
#include "registry.h"

// 8012b434  void showNineLetters()
//
// The task startTaskOnce (8012b3e4h) starts. It shows nine small pictures in a row, a word of as many letters, I think, for as long as the word at 8019179ch isn't zero. Each comes up brighter for a moment, goes on, and goes out again, one after the other.
// The pictures are players (createPlayer, 8012c314h) of the sequence whose address is in the word at 80191468h, 24 apart from x = 48 on, at y = 100. Without a sequence it ends at once. For each there are two bytes in a table at 8011a724h, two steps of the sequence.
// A picture has a count, that starts at 0, -2, -4 and so on, goes up by one before it is used, and begins at 0 again at 36. By that count
//   7, 8, 16, 17    it shows the second step
//   9 to 15         it shows the first
//   else            it shows nothing, by the word at +0
// A step is set with setStep (8012c2e4h). All are given to drawParts (8012c4f0h) every frame, for entry 0 of the ordering table.
// In the end the nine are given back (releaseBlock, 8012c260h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 period>
void show() {
    const Ref<u32> sequence{0x80191468}, isOn{0x8019179c};
    const Ptr<u8> steps{0x8011a724};
    if (!sequence) return;
    u32 players[9];
    s32 counts[9];
    for (s32 i = 0; i < 9; i++) {
        const u32 player = players[i] = createPlayer(sequence, steps[i * 2 + 1], 0, 0);
        write<u16>(player + 8, 48 + i * 24);
        write<u16>(player + 10, 100);
        write<u32>(player, 0);
        counts[i] = -2 * i;
    }
    while (isOn) {
        for (s32 i = 0; i < 9; i++) {
            const u32 player = players[i];
            if (++counts[i] >= period) counts[i] = 0;
            const s32 count = counts[i];
            if (count >= 7 && count < 18) {
                setStep(Ptr<Player>(player), steps[i * 2 + (count >= 9 && count < 16 ? 0 : 1)]);
                write<u32>(player, 1);
            } else {
                write<u32>(player, 0);
            }
            drawParts(player, drawnBuffer().table());
        }
        library::nextFrame();
    }
    for (const u32 player : players) releaseBlock(player, 0, 0, 0);
}

void showNineLetters() { show<36>(); }

// Begins again too early.
void showNineLettersBroken() { show<35>(); }

}  // namespace

PORT(0x8012b434, showNineLetters, showNineLettersBroken)
