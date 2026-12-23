#include "ported.h"
#include "registry.h"

// 8018e830  void readInTask(u32 archive, u32 to)
//
// The task that startReading (8018e484h) starts: reads the file that was looked up while everything else goes on. It only does so when the word at +88 of the archive is negative, which findArchive (8018e12ch) makes it.
// CdIntToPos (801774d0h) makes a place of the sector, the words at +100 and +104 together, CdControl (8017345ch) gets CdlSetloc with it, and CdRead (80175e30h) the number of full sectors in the word at +108, the second argument and mode 80h, even when that number is 0. If it isn't, once in every frame, first after the next one (8018539ch), CdReadSync(1, 0) (80175fcch) says how many are left,
// which goes to the word at +96, until that is 0. The word at +104 then goes on by the number.
// If there are bytes behind the full sectors, the halfword at +114 not being 0, one more sector is read to the stack the same way, and the BIOS copies them (8018ea20h) to behind the others. The word at +104 stays then.
// When CdReadSync says -1, an error, bit 4 of the word at 801e2288h is cleared, startReading gets the same archive, the number at +112, the address and the function at +92 again, and this task ends itself (8018536ch).
// In the end bit 4 of the word at 801e2288h is cleared, and the function in the word at +92 is called with the second argument, unless it is 0.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

void forgetBusy() { Ref<u32>(0x801e2288) &= ~0x10; }

void read(u32 archive, u32 sectors, u32 to, u32 whole) {
    const Stack place(8);
    call(0x801774d0, guest::read<u32>(archive + 100) + guest::read<u32>(archive + 104), place.address());
    library::cdControl(2, place.address(), 0);
    call(0x80175e30, sectors, to, 0x80);
    if (!sectors) return;
    Ref<s32> left(archive + 96);
    do {
        library::nextFrame();
        left = call<s32>(0x80175fcc, 1, 0);
        if (left == -1) {
            forgetBusy();
            library::startReading(archive, guest::read<u16>(archive + 112), whole, guest::read<u32>(archive + 92));
            call(0x8018536c);
        }
    } while (left);
}

template <u32 more>
void readAll(u32 archive, u32 to) {
    const Ref<u32> sectors(archive + 108);
    const Ref<u16> rest(archive + 114);
    if (guest::read<s32>(archive + 88) < 0) {
        const Stack sector(2048);
        read(archive, sectors, to, to);
        if (sectors) Ref<u32>(archive + 104) += sectors;
        if (rest) {
            read(archive, 1, sector.address(), to);
            call(0x8018ea20, sector.address(), to + sectors * 2048, rest + more);
        }
    }
    forgetBusy();
    if (const u32 whenDone = guest::read<u32>(archive + 92)) call(whenDone, to);
}

void readInTask(u32 archive, u32 to) { readAll<0>(archive, to); }

// One byte too many.
void readInTaskBroken(u32 archive, u32 to) { readAll<1>(archive, to); }

}  // namespace

PORT(0x8018e830, readInTask, readInTaskBroken)
