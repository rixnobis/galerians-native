#include "ported.h"
#include "registry.h"

// 80133b8c  s32 playMovie(s32 number, u16 drawsToo)
//
// Plays one of the movies in the list at 80191f78h, 40 bytes each: the name, the number of frames in the word at +20h, and width and height in the halfwords at +24h and +26h. Returns 1, always.
// When the word at 80193e08h isn't zero and 8011c81ch says so, no movie is played. That one returns the word at 80190e08h, which 8011c80ch sets to 1 here when a movie is cut short, so that the ones behind it aren't played either. No session has called the two, and they stay in the guest.
// When the word at 80193dfch is zero there is no disc to play from: for 30 frames the name is shown at (128, 60) with 8012e6d4h, which stays in the guest, too.
// Otherwise the number goes to the word at 801929cch, and openMovie (80133d90h) gets the name, the movie's structure at 801bffa0h and the buffer in the word at 80191310h. Two frames later (8018539ch) width and height go to the words at 801929d0h and 801929d4h, and to the structure, which is read back from the word at 801c0018h: one and a
// half times the width at +4 and +0ch, the height at +6, +0eh and +16h. placeMovie (8013445ch) puts it at (0, 0) and startMovie (80133each) gets the number of frames.
// Then, for as long as isPlaying says 1: a frame goes by, with nextFrame when drawsToo is zero, and otherwise with all the main loop would do in it: tickPlayTime (80127060h), showFrame (8011c648h), sendLevels (80165860h), playPattern (801659d8h), startFrame (8011c73ch) with the word at 801ace2ch, and VSync(0). Then decodeFrame24 (80134028h). It
// ends early with bit 6 or 11 of the halfword at 801ac8d8h, cross and start of the first pad, or when action 24 is pressed there (isPressed, 80165cech); only the second way is noted with 8011c80ch.
// At the end endMovie (80134490h), one more frame, and the word at 801929dch becomes 0.
//
// 801340b8  s32 isPlaying()
//
// Returns 1 when the word at 801929d8h is zero, and else 0.
//
// Side effects: those.

using namespace game;

namespace {

s32 isPlaying() { return read<u32>(0x801929d8) == 0; }

// The other way around.
s32 isPlayingBroken() { return read<u32>(0x801929d8) != 0; }

template <s32 frames, s32 top>
s32 play(s32 number, u16 drawsToo) {
    if (read<u32>(0x80193e08) && call<u32>(0x8011c81c)) return 1;
    const u32 movie = 0x80191f78 + number * 40;
    if (!read<u32>(0x80193dfc)) {
        for (s32 i = 0; i < frames; i++) {
            call(0x8012e6d4, 128, 60, movie, 0x7fc7);
            library::nextFrame();
        }
        return 1;
    }
    write<s32>(0x801929cc, number);
    openMovie(movie, 0x801bffa0, read<u32>(0x80191310));
    library::nextFrame();
    library::nextFrame();
    const u16 width = read<u16>(movie + 0x24), height = read<u16>(movie + 0x26);
    write<u32>(0x801929d0, width);
    write<u32>(0x801929d4, height);
    const u32 stream = read<u32>(0x801c0018);
    for (const u32 offset : {0xc, 4}) write<u16>(stream + offset, width * 3 >> 1);
    for (const u32 offset : {0xe, 6, 0x16}) write<u16>(stream + offset, height);
    placeMovie(0, top);
    startMovie(read<s32>(movie + 0x20));
    const Ref<u16> buttons(0x801ac8d8);
    while (isPlaying()) {
        if (!drawsToo) {
            library::nextFrame();
        } else {
            tickPlayTime();
            showFrame();
            sendLevels();
            playPattern();
            startFrame(read<u32>(0x801ace2c));
            library::vSync(0);
        }
        decodeFrame24();
        if (buttons & 0x840) break;
        if (u16(isPressed(24, buttons))) {
            call(0x8011c80c);
            break;
        }
    }
    endMovie();
    library::nextFrame();
    write<u32>(0x801929dc, 0);
    return 1;
}

}  // namespace

s32 game::playMovie(s32 number, u16 drawsToo) { return play<30, 0>(number, drawsToo); }

namespace {

// Shows the name for a frame less, and the movie a line lower.
s32 playMovieBroken(s32 number, u16 drawsToo) { return play<29, 1>(number, drawsToo); }

}  // namespace

PORT(0x801340b8, isPlaying, isPlayingBroken)
PORT(0x80133b8c, playMovie, playMovieBroken)
