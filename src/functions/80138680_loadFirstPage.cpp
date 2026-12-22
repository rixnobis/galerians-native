#include "projector.h"
#include "projector.h"
#include "registry.h"

// 80138680  void loadFirstPage(void* to)
//
// Like loadPage (8013998ch) for the first picture of the projector, whose number is the halfword at +2 of the list at the address in the word at 801c15cch: it is read to the address given, with loadMeanwhile (8011c2a4h), and its palette is 31040, which is (0, 485).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s16 colours>
void load(u32 to) {
    const Projector projector = c_projector;
    loadMeanwhile(0x801acfd8, read<u16>(projector.pages() + 2), to);
    uploadPackedPicture(to, 31040, colours, projector.picture().address());
    library::drawSync(0);
}

}  // namespace

void game::loadFirstPage(u32 to) { load<256>(to); }

namespace {

void loadFirstPageBroken(u32 to) { load<16>(to); }

}  // namespace

PORT(0x80138680, loadFirstPage, loadFirstPageBroken)
