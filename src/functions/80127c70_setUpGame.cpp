#include "boot.h"
#include "registry.h"

// 80127c70  void setUpGame()
//
// What the first task does before anything else. The halfword at 801afdf4h, the configuration of the pad, is 1, or 5 when the word at 80193e08h isn't zero. In the scene at 801af308h the volume at +0aeeh is 8, whether the pad shakes at +0af0h 1, and +0a9ch 0. The rectangle at 8011a570h, the whole of what is shown, is cleared to black with ClearImage, and DrawSync(0). The fade goes to 255 at once (startFade, 8011cdach), and the pad doesn't shake (resetRumble, 80165998h).
// Then showPicture10 (80127b78h) is started as a task, whose number goes to the word at 801afe08h, and shows its picture while the rest is loaded: a frame, openArchives (8011ce48h), a frame, prepareText (8012e454h), loadLetters (80129bb8h), two functions which are empty, 80127810h and 80129ba0h, and prepareStatus (80160584h). That task is ended (80185334h) then.
// The volume is 127 (setVolume, 8012ec54h). playOpening (80127b00h) is started as another task; its number goes to the word at 801afe00h, and the bit for it to 801afe04h. It waits until that bit isn't set in the halfword at 801acb64h, so until the task is over, but for one frame at least.
// Neither of the two tasks is given its arguments.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 volume>
void setUp() {
    const Stack stack(8);
    for (u32 i = 0; i < 8; i++) write<u8>(stack.address() + i, read<u8>(0x8011a570 + i));
    write<u16>(0x801afdf4, read<u32>(0x80193e08) ? 5 : 1);
    const u32 scene = c_scene.address();
    write<u16>(scene + 0xaee, 8);
    write<u16>(scene + 0xaf0, 1);
    write<u16>(scene + 0xa9c, 0);
    library::clearImage(stack.address(), 0, 0, 0);
    library::drawSync(0);
    startFade(255, 0, 1);
    resetRumble();
    const Ref<u32> picture{0x801afe08}, opening{0x801afe04};
    write<u32>(picture.address(), library::startTask(0x80127b78, 0, 0, 0));
    library::nextFrame();
    openArchives();
    library::nextFrame();
    prepareText();
    loadLetters();
    prepareStatus();
    library::endTasks(1u << (picture & 31));
    setVolume(volume);
    const s32 task = library::startTask(0x80127b00, -1, 0, 0);
    write<u32>(0x801afe00, task);
    write<u32>(opening.address(), 1u << (task & 31));
    do library::nextFrame();
    while (read<s16>(0x801acb64) & opening);
}

}  // namespace

void game::setUpGame() { setUp<127>(); }

namespace {

// Less loud.
void setUpGameBroken() { setUp<126>(); }

}  // namespace

PORT(0x80127c70, setUpGame, setUpGameBroken)
