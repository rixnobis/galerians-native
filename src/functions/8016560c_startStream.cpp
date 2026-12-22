#include "ported.h"
#include "registry.h"

// 8016560c  void startStream(unused, u32 number)
//
// Starts one of the pieces of sound that are played from the disc. With isLoading true there is a mistake in the game: 8012b604h is called with the text at 8011b060h, "XXaPlay while File Reading", which no session has seen and which never comes back; it stays in the guest.
// Nothing happens when the word at 80193df8h or the one at 801939e4h, the list of them, is zero, or the one at 80193e08h isn't. Otherwise the one that plays, in the word at 801939e8h, is closed, and the new one opened and kept there. Up to eight times it is told to play, and then, at least once and as long as it is busy, by the two low bits
// of its word at +14h, finishFrame (80185a7ch) goes by. As soon as it really plays that is all.
//
// 8011c284  u32 isLoading()
//
// Returns the word at 801acbb8h, which isn't zero while a file is being read.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

u32 isLoading() { return read<u32>(0x801acbb8); }
u32 isLoadingBroken() { return !read<u32>(0x801acbb8); }

template <s32 times>
void start(u32 number) {
    if (isLoading()) call(0x8012b604, 0x8011b060u);
    const Ref<u32> list{0x801939e4}, stream{0x801939e8};
    if (!read<u32>(0x80193df8) || read<u32>(0x80193e08) || !list) return;
    if (stream) library::closeStream(stream);
    write<u32>(stream.address(), library::openStream(list, number));
    for (s32 i = 0; i < times; i++) {
        library::playStream(stream, 0);
        do {
            library::finishFrame();
            if (library::isStreamPlaying(stream)) return;
        } while (library::isStreamBusy(stream));
    }
}

}  // namespace

void game::startStream(u32, u32 number) { start<8>(number); }

namespace {

// Tries once less.
void startStreamBroken(u32, u32 number) { start<7>(number); }

}  // namespace

PORT(0x8011c284, isLoading, isLoadingBroken)
PORT(0x8016560c, startStream, startStreamBroken)
