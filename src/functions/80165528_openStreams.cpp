#include "boot.h"
#include "registry.h"

// 80165528  void openStreams()
//
// Gets the list of the pieces of sound on the disc. The one there was is dropped (dropStreams, 801654f0h). Unless the word at 80193df8h, whether there is sound from the disc, is zero, or the one at 80193e08h isn't, whichDisc (80164a34h) is asked, and with 1 or 2 that file, and with anything else file 0, is read from the archive at 801ace30h to the address in the word at 80191318h (loadAnyhow, 8011c454h).
// In any case what is at that address is then made into a list: the library's 8018ea30h makes a stream of it, of 32767 bytes, 801903a4h reads it, for the file "\T4\XA.MXA;1", whose name is at 8011b050h, and 8018ea74h closes the stream again. The list goes to the word at 801939e4h.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. The sessions that change the disc, 117, 126 and 158 to 161, did.

using namespace game;

namespace {

template <u32 size>
void open() {
    dropStreams();
    const Ref<u32> file{0x80191318};
    if (read<u32>(0x80193df8) && !read<u32>(0x80193e08)) {
        const s32 disc = whichDisc();
        loadAnyhow(0x801ace30, disc == 1 || disc == 2 ? disc : 0, file);
    }
    const u32 stream = call<u32>(0x8018ea30, u32(file), size);
    write<u32>(0x801939e4, call<u32>(0x801903a4, stream, 0x8011b050u));
    call(0x8018ea74, stream);
}

}  // namespace

void game::openStreams() { open<32767>(); }

namespace {

// A byte less.
void openStreamsBroken() { open<32766>(); }

}  // namespace

PORT(0x80165528, openStreams, openStreamsBroken)
