#include "ported.h"
#include "registry.h"

// 801903a4  u32 openSounds(u32 reader, const char* name)
//
// Reads a list of the pieces of sound in a file on the disc, and finds that file. The list gets 16 bytes from the heap (8016571ch). What readHalf (8018eb98h) gives first goes to its word at +4, and if that isn't 8941h it is returned like that, with the rest as it came from the heap. Otherwise its first word is 1, the one at +8 is the next halfword, how many there are,
// and the one at +12 the address of 12 bytes for each, from the heap too: three words by readWord (8018ec44h), of which the second and third are sectors.
// The name is copied to the stack (8017d5c0h), and CdSearchFile (80174dc0h) looks for it until it finds it. Where that is, as a number of sectors (CdPosToInt, 801775d4h), goes to the word at 801acbb4h, and is added to the second and third word of each piece. In between a text is written with it, by the one at 8011c188h, into 256 bytes of the stack, and nobody gets to see it. Returns the list.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 moved>
u32 open(u32 reader, u32 name) {
    const Ptr<u32> list{call<u32>(0x8016571c, 16)};
    list[1] = call<u32>(0x8018eb98, reader);
    if (list[1] != 0x8941) return list.address();
    const Stack path(128), found(24), text(256);
    call(0x8017d5c0, path.address(), name);
    list[0] = 1;
    const u32 count = call<u32>(0x8018eb98, reader);
    list[2] = count;
    const Ptr<u32> pieces{call<u32>(0x8016571c, count * 12)};
    list[3] = pieces.address();
    for (s32 i = 0; i < s32(list[2]); i++) {
        for (s32 word = 0; word < 3; word++) pieces[i * 3 + word] = call<u32>(0x8018ec44, reader);
    }
    while (!library::searchFile(found.address(), path.address())) {
    }
    const u32 place = call<u32>(0x801775d4, found.address());
    write<u32>(0x801acbb4, place);
    const Ptr<u8> at{found.address()};
    call(0x8017d630, text.address(), 0x8011c188u, path.address(), u8(at[0]), u8(at[1]), u8(at[2]), place);
    for (s32 i = 0; i < s32(list[2]); i++) {
        for (u32 word = 1; word <= moved; word++) pieces[i * 3 + word] += place;
    }
    return list.address();
}

u32 openSounds(u32 reader, u32 name) { return open<2>(reader, name); }

// Leaves where they end.
u32 openSoundsBroken(u32 reader, u32 name) { return open<1>(reader, name); }

}  // namespace

PORT(0x801903a4, openSounds, openSoundsBroken)
