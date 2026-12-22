#include "ported.h"
#include "registry.h"

// 8012ecb8  s32 loadSamples(const void* head, const void* body, s16 number)
//
// Gives a bank of samples to the library, under a number: SsVabOpenHead with its head, SsVabTransBody with its body, and SsVabTransCompleted(1) to wait for the end of that. Returns the number the library gives it, which with one asked for should be that. When the head is refused, the negative
// result is returned, and when the body gives another number than the head, -1; both times the number asked for is closed with SsVabClose first.
//
// Side effects: those of the library.

using namespace game;

namespace {

template <bool closes>
s32 load(u32 head, u32 body, s16 number) {
    const s16 opened = library::vabOpenHead(head, number);
    if (opened < 0) {
        if (closes) library::vabClose(number);
        return opened;
    }
    if (library::vabTransferBody(body, opened) == opened) {
        library::vabTransferCompleted(1);
        return opened;
    }
    library::vabClose(number);
    return -1;
}

}  // namespace

s32 game::loadSamples(u32 head, u32 body, s16 number) { return load<true>(head, body, number); }

namespace {

// Leaves the number open when there is nothing to load.
s32 loadSamplesBroken(u32 head, u32 body, s16 number) { return load<false>(head, body, number); }

}  // namespace

PORT(0x8012ecb8, loadSamples, loadSamplesBroken)
