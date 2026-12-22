#include "ported.h"
#include "registry.h"

// 801659d8  void playPattern()
//
// One tick of the pattern startPattern (80165b84h) started. A pattern is a list of 4-byte steps: how many ticks it lasts, the level for each of
// the two bytes of the first pair of raiseLevel (801657b8h), and a byte that is not looked at. The state:
//   80193dech  ticks spent in the step     80193deeh  number of the step     80193df2h  1 while playing     801ccb30h  the pattern
// Does nothing unless the halfword at 80193df2h is exactly 1 and the one at 801afdf8h, which switches the levels off, is not zero.
// Otherwise it raises both levels to those of the step and counts a tick. When the ticks reach the length of the step it goes to the next one
// and starts from zero, skipping steps of length zero. Playing stops when that gets to step 8 or past it. Before stopping it reads the length
// of step 8, one more than there are.
// The ticks are compared signed.
//
// Side effects: the levels and the three halfwords. Returns nothing.

using namespace game;

namespace {

const Ptr<s16> c_ticks{0x80193dec}, c_step{0x80193dee}, c_playing{0x80193df2};
constexpr s32 c_steps = 8;

struct Step : View {
    static constexpr u32 c_size = 4;
    FIELD(u8, length, 0)
    FIELD_ARRAY(u8, levels, 1)
};

template <bool restarts>
void play() {
    if (*c_playing != 1 || read<s16>(0x801afdf8) == 0) return;
    const Ptr<Step> pattern{read<u32>(0x801ccb30)};
    for (s32 motor = 0; motor < 2; motor++) raiseLevel(0, motor, pattern[*c_step].levels()[motor]);
    *c_ticks += 1;
    if (*c_ticks < pattern[*c_step].length()) return;
    *c_step += 1;
    if (restarts) *c_ticks = 0;
    while (pattern[*c_step].length() == 0) {
        if (*c_step >= c_steps) break;
        *c_step += 1;
    }
    if (*c_step >= c_steps) *c_playing = 0;
}

}  // namespace

void game::playPattern() { play<true>(); }

namespace {

// Goes on counting from one step to the next.
void playPatternBroken() { play<false>(); }

}  // namespace

PORT(0x801659d8, playPattern, playPatternBroken)
