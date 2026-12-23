#include "ported.h"
#include "registry.h"

// 8018e1f4  void readOn(u32 archive, u32 to, s32 count)
//
// Reads the next sectors of a file of an archive with readSectors (8018e174h), and moves the word at +104 of the archive, where the next ones are, on by their number.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 more>
void go(u32 archive, u32 to, s32 count) {
    call(0x8018e174, archive, to, count);
    Ref<u32>(archive + 104) += count + more;
}

void readOn(u32 archive, u32 to, s32 count) { go<0>(archive, to, count); }

// A sector too far.
void readOnBroken(u32 archive, u32 to, s32 count) { go<1>(archive, to, count); }

}  // namespace

PORT(0x8018e1f4, readOn, readOnBroken)
