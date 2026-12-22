#include "ported.h"
#include "registry.h"

// 801342b0  void takeSlice()
//
// What the interrupt does when a slice of the movie's picture is decoded. First, if the word at 801cdea4h isn't zero, the library's StCdInterrupt, which was put off while the decoder was busy, and the word back to 0.
// Then the slice moves on by its width and the other of its two buffers is next. As long as its x is below the width of the movie (801929d0h) times 1.5, rounded toward zero, which is what 24 bits take, DecDCTout gets the next one: width * height / 2 words. Behind the last one the frame counts as decoded, the
// other one of the two places is next, the slice goes to where the frame being drawn is, and the word at 801929c8h counts.
// At last the slice that was just decoded goes to video memory, with LoadImage. But not in the first frames: not before the count is 3, and at the end of a frame not before it is 4. Its y is lower by half of what the movie, by the halfword at +26h of its record, 40 bytes at 80191f78h, picked by the word at
// 801929cch, lacks to 240 lines.
// LoadImage gets the address of the rectangle on the stack, a copy made before all that.
//
// Side effects: those, and in the hardware. Returns nothing.

using namespace game;

namespace {

template <s32 before>
void take() {
    if (read<u32>(0x801cdea4)) {
        library::movieInterrupt();
        write<u32>(0x801cdea4, 0);
    }
    const Movie playing = movie();
    const Ptr<u16> slice = playing.slice();
    const u32 done = playing.picture();
    const Stack stack(8);
    const Ptr<u16> rectangle{stack.address()};
    for (s32 i = 0; i < 4; i++) rectangle[i] = slice[i];
    playing.picture() = playing.picture() ^ 1;
    slice[0] += slice[2];
    const Ref<s32> count(0x801929c8);
    if (s16(slice[0]) < read<s32>(0x801929d0) * 3 / 2) {
        library::movieReceive(playing.pictures()[playing.picture()], s16(slice[2]) * s16(slice[3]) / 2);
    } else {
        playing.decoded() = 1;
        playing.place() = playing.place() ^ 1;
        const Buffer buffer = drawnBuffer();
        slice[0] = buffer.area()[0];
        write<s32>(0x801929c8, count + 1);
        slice[1] = buffer.area()[1];
        if (count < before + 1) return;
    }
    if (count < before) return;
    const s32 lines = read<u16>(0x80191f78 + read<u32>(0x801929cc) * 40 + 38);
    rectangle[1] += (240 - lines) / 2;
    library::loadImage(rectangle.address(), movie().pictures()[done]);
}

void takeSlice() { take<3>(); }

// Starts a frame early.
void takeSliceBroken() { take<2>(); }

}  // namespace

PORT(0x801342b0, takeSlice, takeSliceBroken)
