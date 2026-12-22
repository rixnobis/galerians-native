#include "ported.h"
#include "registry.h"

// 8012dd18  void turnToward(const Rotation* target, Rotation* current, s16 step, s16 total, int nearest)
//
// Moves the three angles of current, 4096 to a turn, step/total of the way to those of target, each one going the short way
// round: the difference is brought to -2048..2047, multiplied by step and divided by total, rounding toward zero. The sum is stored
// as 16 bits and not brought back to one turn.
// When the fifth argument is nonzero, pickNearestRotation (8012decch) first rewrites current in whichever of its two forms is nearer to
// target; that happens even if nothing moves afterwards.
// A step of zero or less moves nothing. Otherwise a total of zero traps.
//
// Side effects: the three halfwords of current. Returns nothing.

using namespace game;

namespace {

template <bool shortWay>
void turn(Ptr<Rotation> target, Ptr<Rotation> current, s16 step, s16 total, s32 nearest) {
    if (nearest) pickNearestRotation(target, current);
    if (step <= 0) return;
    for (u32 angle = 0; angle < 6; angle += 2) {
        const s32 now = read<u16>(current.address() + angle);
        const s32 difference = read<u16>(target.address() + angle) - now;
        const s32 wrapped = shortWay ? (difference & 0xfff) - ((difference & 0x800) << 1) : difference & 0xfff;
        write<u16>(current.address() + angle, now + divide(wrapped * step, total));
    }
}

}  // namespace

void game::turnToward(Ptr<Rotation> target, Ptr<Rotation> current, s16 step, s16 total, s32 nearest) {
    turn<true>(target, current, step, total, nearest);
}

namespace {

// Always turns forward.
void turnTowardBroken(Ptr<Rotation> target, Ptr<Rotation> current, s16 step, s16 total, s32 nearest) {
    turn<false>(target, current, step, total, nearest);
}

}  // namespace

PORT(0x8012dd18, turnToward, turnTowardBroken)
