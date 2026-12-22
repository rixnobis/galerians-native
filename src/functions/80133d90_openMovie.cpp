#include "ported.h"
#include "registry.h"

// 80133d90  s32 openMovie(const char* name, Stream* stream, void* buffer)
//
// Gets ready to show a movie: waits until files can be read (8018f254h), a frame at a time (8018539ch). Keeps the addresses of buffer and stream in the words at 801c0014h and 801c0018h. Fills 65a00h bytes at buffer with zero, and in stream the words at +28h, +2ch, +30h, +34h and +70h.
// Looks the file up on the disc with the library's CdSearchFile, into what is at +38h of stream, again and again until it is found: without the file, or the disc, it never comes back.
// Then the sound of the disc: SsSetSerialAttr(0, 0, 1) and SsSetSerialVol(0, 127, 127), setVolume (8012ec54h) with 127, or with 63 for the movie "\\T4\\MOV\\ASCII.STR;1", and setDiscVolume (8016536ch) with 127 for both sides.
// Last the word at 801929dch becomes 1, and those at 801929d8h and 801929c8h 0.
//
// Side effects: those. Returns 1.

using namespace game;

namespace {

template <s32 usual, s32 special>
s32 open(u32 name, u32 stream, u32 buffer) {
    while (!library::filesReady()) library::nextFrame();
    const Ref<u32> kept(0x801c0018);
    write<u32>(0x801c0018, stream);
    write<u32>(0x801c0014, buffer);
    library::fill(buffer, 0, 0x65a00);
    const u32 at = kept;
    for (const u32 offset : {0x70, 0x28, 0x2c, 0x30, 0x34}) write<u32>(at + offset, 0);
    while (!library::searchFile(kept + 0x38, name)) {}
    library::setSerialAttribute(0, 0, 1);
    library::setSerialVolume(0, 127, 127);
    setVolume(library::compareTexts(name, 0x8011a788) ? usual : special);
    setDiscVolume(127, 127);
    write<u32>(0x801929dc, 1);
    write<u32>(0x801929d8, 0);
    write<u32>(0x801929c8, 0);
    return 1;
}

}  // namespace

s32 game::openMovie(u32 name, u32 stream, u32 buffer) { return open<127, 63>(name, stream, buffer); }

namespace {

// The other way around.
s32 openMovieBroken(u32 name, u32 stream, u32 buffer) { return open<63, 127>(name, stream, buffer); }

}  // namespace

PORT(0x80133d90, openMovie, openMovieBroken)
