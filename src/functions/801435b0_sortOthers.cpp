#include "ported.h"
#include "registry.h"

// 801435b0  s16 sortOthers(Actor* actor)
//
// Ranks the other actors by how far they are. From +1790h on the actor has an entry of 8 bytes for each of the four: a halfword that is -1 when that one isn't there, the direction
// at +2 (see turnToActor, 8012cea4h), and the distance, a word, at +4. The numbers of the others, nearest first, go to the three halfwords at +17b0h. The actor's own number is the
// signed halfword at +0.
// When there are fewer than three others, the empty places stand for actor 0 and are ranked like the rest, by the distance the entry of actor 0 has. When there are none at all, nothing is
// written. Of two at the same distance the order isn't stable: for a first and a second that are equal the second comes first, and the third goes after the ones it equals.
// Returns the first of the three, or 0 when there was nothing to rank.
//
// Side effects: the three halfwords.

using namespace game;

namespace {

template <bool secondWinsTies>
s16 sort(Ptr<Actor> pointer) {
    const Actor actor = *pointer;
    const auto entry = [&](s32 n) { return actor.base + 0x1790 + n * 8; };
    s32 others[4] = {}, count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (read<s16>(entry(i)) == -1 || i == s16(actor.number())) continue;
        others[count++] = i;
    }
    if (!count) return 0;
    const auto distance = [&](s32 n) { return read<s32>(entry(n) + 4); };
    s32 first = others[0], second = others[1];
    const s32 third = others[2];
    if (secondWinsTies ? distance(first) >= distance(second) : distance(first) > distance(second)) std::swap(first, second);
    const Ptr<u16> ranked{actor.base + 0x17b0};
    const bool beforeFirst = distance(third) < distance(first), beforeSecond = distance(third) < distance(second);
    ranked[0] = beforeFirst ? third : first;
    ranked[1] = beforeFirst ? first : beforeSecond ? third : second;
    ranked[2] = beforeFirst || beforeSecond ? second : third;
    return ranked[0];
}

}  // namespace

s16 game::sortOthers(Ptr<Actor> actor) { return sort<true>(actor); }

namespace {

// Leaves two at the same distance in their order.
s16 sortOthersBroken(Ptr<Actor> actor) { return sort<false>(actor); }

}  // namespace

PORT(0x801435b0, sortOthers, sortOthersBroken)
