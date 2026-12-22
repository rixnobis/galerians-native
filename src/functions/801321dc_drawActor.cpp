#include "ported.h"
#include "registry.h"

// 801321dc  void drawActor(Actor* actor, s32 depth, u32 lit)
//
// Draws the parts of an actor, all but the first, as many as the halfword at +1398h says, which counts the first one too. Of each the matrix (+88h) and the place (+9ch, three words of which 16 bits count) go through the view, the matrix at the address in the word at 801eb574h, into the one at the address in
// 801eb56ch, and that into the GTE. Then 8018da4ch gets what there is to draw, from +24h of the part on, four lots of 24 bytes, each with a count at +14h:
//   the first word of the first lot becomes the address of a list, 34h behind the start of the working memory, which is where the word at 801eb558h says. By what is done with it later
//     that function fills it with addresses, one for each thing that is there to draw, lot after lot
//   the word at +8 becomes the address of the lot's primitives, of the frame's own two sets, 4 bytes behind the start of it: from the words at +4, +8, +0ch and +10h of the part, with 40, 32, 52 and 40 bytes more for the second set
// The entry of the ordering table is the depth, a word each, in the table of the frame.
// With the third argument not zero the matrix and the place go through the one at the address in 801eb55ch as well, and the result, over the one before, becomes the light matrix of the GTE, which the original loads itself. Then for each lot with a count that isn't zero the colours are done: 8018d5d8h for the first two,
// 8018d82ch and 8018d734h for the others, with the count, where the lot starts in that list, the working memory, and a colour. That is the one the word at 801e2590h points at, whose top byte is taken from the primitive first:
// byte 3 at the address at +8 of the first thing in the lot.
// The working memory's first 34 words are kept at 801bfcf8h while all that goes on, and what is behind its start in the scratchpad is cleared before.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

// A times B, translation included. Of B's translation only 16 bits count. The library writes the last number of the matrix as a word, and so into the gap behind it, which the original leaves
// alone.
void game::combineInto(u32 a, u32 matrix, u32 place, u32 out) {
    const u16 gap = read<u16>(out + 18);
    library::multiplyMatrix(a, matrix, out);
    write<u16>(out + 18, gap);
    library::setTranslation(a);
    const Stack stack(12);
    const Ptr<u16> vector{stack.address()};
    for (s32 i = 0; i < 3; i++) vector[i] = read<u16>(place + i * 4);
    library::rotateAndTranslate(vector.address(), out + 20, stack.address() + 8);
}

namespace {

constexpr u32 c_kept = 0x801bfcf8;

u32 working() { return read<u32>(0x801eb558); }
u32 result() { return read<u32>(0x801eb56c); }

}  // namespace

void game::keepWorkingMemory() {
    for (u32 i = 0; i < 34 * 4; i += 4) write<u32>(c_kept + i, read<u32>(working() + i));
    for (u32 at = working(); at <= 0x1f8003fe; at += 4) write<u32>(at, 0);
}

void game::restoreWorkingMemory() {
    for (u32 i = 0; i < 34 * 4; i += 4) write<u32>(working() + i, read<u32>(c_kept + i));
}

void game::drawPart(u32 part, u32 placed, u32 table, bool lit, s32 squareSize) {
    const u32 matrix = placed + 0x88, place = placed + 0x9c;
    combineInto(read<u32>(0x801eb574), matrix, place, result());
    library::setRotation(result());
    library::setTranslation(result());

    const s32 buffer = read<u32>(0x801e258c);
    const u32 lots = part + 0x24, memory = working();
    const s32 sizes[4] = {40, 32, squareSize, 40};
    write<u32>(lots, memory + 0x34);
    for (s32 k = 0; k < 4; k++) write<u32>(lots + 8 + k * 24, read<u32>(part + 4 + k * 4) + buffer * sizes[k] + 4);
    call(0x8018da4c, lots, memory + 0x34, table, memory);
    if (!lit) return;

    combineInto(read<u32>(0x801eb55c), matrix, place, result());
    for (u32 k = 0; k < 5; k++) setGteControl(8 + k, read<u32>(result() + k * 4));
    u32 list = read<u32>(lots);
    for (s32 k = 0; k < 4; k++) {
        const s32 count = read<s32>(lots + 0x14 + k * 24);
        if (!count) continue;
        const u32 colour = read<u32>(0x801e2590);
        write<u8>(colour + 3, read<u8>(read<u32>(read<u32>(list) + 8) + 3));
        u32 value = 0;
        for (s32 b = 0; b < 4; b++) value |= u32(read<u8>(colour + b)) << b * 8;
        const u32 functions[4] = {0x8018d5d8, 0x8018d5d8, 0x8018d82c, 0x8018d734};
        call(functions[k], count, list, working(), value);
        list += count * 4;
    }
}

namespace {

template <s32 squareSize>
void draw(u32 actor, s32 depth, u32 lit) {
    keepWorkingMemory();
    const u32 table = drawnBuffer().table() + depth * 4;
    for (s32 i = 1; i < read<s16>(actor + 0x1398); i++) {
        const u32 part = actor + 0x88 + i * 244;
        drawPart(part, part, table, lit, squareSize);
    }
    restoreWorkingMemory();
}

}  // namespace

void game::drawActor(u32 actor, s32 depth, u32 lit) { draw<52>(actor, depth, lit); }

namespace {

// Has the second set of the third kind too close.
void drawActorBroken(u32 actor, s32 depth, u32 lit) { draw<48>(actor, depth, lit); }

}  // namespace

PORT(0x801321dc, drawActor, drawActorBroken)
