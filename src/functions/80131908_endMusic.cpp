#include "ported.h"
#include "registry.h"

// 80131908  void endMusic(const Bank* banks, s16 which)
//
// Stops the music of a bank, by the number at +14h of it, and closes it (SsSeqStop and SsSeqClose). The number stays. The signed halfword at 80191e8ah goes down by one, unless it is 0 or less.
//
// Side effects: that, and the library's. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 least>
void end(u32 banks, s16 which) {
    const Ref<s16> number{banks + which * 28 + 20}, count{0x80191e8a};
    library::seqStop(number);
    library::seqClose(number);
    if (count > least) write<s16>(count.address(), count - 1);
}

}  // namespace

void game::endMusic(u32 banks, s16 which) { end<0>(banks, which); }

namespace {

// Leaves one.
void endMusicBroken(u32 banks, s16 which) { end<1>(banks, which); }

}  // namespace

PORT(0x80131908, endMusic, endMusicBroken)
