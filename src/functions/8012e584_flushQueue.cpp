#include "game.h"
#include "ported.h"
#include "registry.h"

// 8012e584  void flushQueue()
//
// Hangs a queue of GPU primitives on the current ordering table and starts the queue of the other frame buffer. Does nothing when
// the halfword at 8019182ch is zero.
//   8019182eh  signed halfword, which of the two queues is being filled, 0 or 1
//   80191830h  two primitives of 12 bytes, one per queue
//   801bc8dch  address of the first free slot of the queue being filled
//   801bc8e0h  the two queues, 300 slots of 20 bytes each
// Every primitive from the start of the queue to the free slot is linked to entry 2 of the ordering table, in order, then the
// 12-byte one of the same queue. The GPU sees them the other way round, the 12-byte one first. Then the queue number becomes
// 1 minus itself and the free slot is the start of that queue.
//
// Side effects: tags of the primitives, that ordering table entry, the queue number and the free slot. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_queues = 0x801bc8e0;
constexpr u32 c_queueSize = 300 * 20;
const Ptr<s16> c_which{0x8019182e};
const Ptr<u32> c_free{0x801bc8dc};

template <bool switches>
void flush() {
    if (read<u16>(0x8019182c) == 0) return;
    const s16 which = *c_which;
    const u32 entry = (game::orderingTable() + 2).address();
    const u32 end = *c_free;
    for (u32 primitive = c_queues + which * c_queueSize; primitive != end; primitive += 20) game::link(primitive, entry);
    const s16 next = switches ? 1 - which : which;
    *c_which = next;
    game::link(0x80191830 + which * 12, entry);
    *c_free = c_queues + next * c_queueSize;
}

}  // namespace

void game::flushQueue() { flush<true>(); }

namespace {

// Stays on the same queue.
void flushQueueBroken() { flush<false>(); }

}  // namespace

PORT(0x8012e584, flushQueue, flushQueueBroken)
