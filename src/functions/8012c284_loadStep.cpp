#include "registry.h"

// 8012c284  void loadStep(Player* player)
//
// Moves a player on to the step its index points at.
//   player+04h  u16, set from the step's duration     player+06h  s16, index of the step
//   player+10h  address of the sequence               player+14h  set to the address of a picture
// A sequence has the address of its steps at +0ch and of its pictures at +10h. Both are records of 24 bytes. In a step, +4 is the signed index
// of the picture and +6 the duration. When the duration is zero the picture is left as it was.
// Duration and picture are names for how an animated sprite would use these; only the copying is certain.
//
// Side effects: those two fields of the player. Returns nothing.

using namespace guest;

namespace {

struct Step : View {
    static constexpr u32 c_size = 24;
    FIELD(s16, picture, 4)
    FIELD(u16, duration, 6)
};

struct Sequence : View {
    static constexpr u32 c_size = 0x14;
    FIELD_PTR(Step, steps, 0x0c)
    FIELD(u32, pictures, 0x10)
};

struct Player : View {
    static constexpr u32 c_size = 0x18;
    FIELD(u16, remaining, 0x04)
    FIELD(s16, index, 0x06)
    FIELD_PTR(Sequence, sequence, 0x10)
    FIELD(u32, picture, 0x14)
};

template <bool always>
void load(Ptr<Player> pointer) {
    const Player player = *pointer;
    const Sequence sequence = *player.sequence();
    const Step step = sequence.steps()[player.index()];
    const u16 duration = step.duration();
    player.remaining() = duration;
    if (always || duration) player.picture() = sequence.pictures() + step.picture() * 24;
}

void loadStep(Ptr<Player> player) { load<false>(player); }

// Changes the picture for a duration of zero too.
void loadStepBroken(Ptr<Player> player) { load<true>(player); }

}  // namespace

PORT(0x8012c284, loadStep, loadStepBroken)
