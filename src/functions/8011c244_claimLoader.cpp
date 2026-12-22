#include "ported.h"
#include "registry.h"

// 8011c244  void claimLoader()
//
// Sets the word at 801acbb8h to 1. If it isn't zero before, 8012b604h is called first, with the text "load2init while load2". No session has called that one, and it stays in the guest.
//
// Side effects: the word, and those of 8012b604h. Returns nothing.

using namespace game;

namespace {

template <u32 value>
void claim() {
    if (read<u32>(0x801acbb8)) call(0x8012b604, 0x8011a044u);
    write<u32>(0x801acbb8, value);
}

}  // namespace

void game::claimLoader() { claim<1>(); }

namespace {

void claimLoaderBroken() { claim<2>(); }

}  // namespace

PORT(0x8011c244, claimLoader, claimLoaderBroken)
