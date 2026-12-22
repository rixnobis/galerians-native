#include "stills.h"
#include "registry.h"

// 8015eaf8  void showWithText(Scene* scene, u32 text)
//
// showStill (8015de90h) with a text: the same steps, 0 to 5, for the picture whose number is in the word at 801cb370h, in entry 6 of the ordering table, so that the text is in front, but it is always read to the address in the word at 80191318h. When the picture is there, at the end of step 1, the text is to be shown: its number goes to the word at +44h of the scene, and bit 2 of the one at +40h is set.
// And step 2 is over when bit 2 of the word at +3ch of the scene isn't set, so when no text is shown any more.
//
// Side effects: those of showStill. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <u32 more>
void show(Ptr<Scene> scene, u32 text) {
    const u32 base = scene.address();
    const auto begin = [&] {
        write<u32>(base + 0x44, text + more);
        write<u32>(base + 0x40, read<u32>(base + 0x40) | 4);
    };
    showForAWhile(scene, read<u32>(0x80191318), 6, 0, begin, [&](u32) { return !(read<u32>(base + 0x3c) & 4); });
}

void showWithText(Ptr<Scene> scene, u32 text) { show<0>(scene, text); }

// Another text.
void showWithTextBroken(Ptr<Scene> scene, u32 text) { show<1>(scene, text); }

}  // namespace

PORT(0x8015eaf8, showWithText, showWithTextBroken)
