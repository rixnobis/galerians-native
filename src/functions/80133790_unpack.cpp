#include "ported.h"
#include "registry.h"

// 80133790  void unpack(const u8* packed, u8* out)
//
// Byte pair encoding, unpacked. packed starts with the size of what follows, four bytes, low byte first; it is in packed bytes, and the unpacked
// size is not written anywhere. Then come blocks until that many bytes are used up; the last one is always finished.
// A block starts with its table: what each of the 256 codes stands for, either itself or a pair of codes. It is written as runs, from
// code 0. A run starts with a count:
//   under 128    count + 1 codes follow
//   128 and up   count - 127 codes stand for themselves, and then one code follows, unless that was the end of the table
// A code is given by its first half, and by its second half after it unless the first half is the code itself. The table is complete at
// code 256. After it are the number of codes in the block, two bytes, high byte first, and the codes.
// Pairs are taken apart with a stack, second half pushed first.
//
// It works in the scratchpad: first halves at 000h, second halves at 100h, stack at 200h, with room for 30 before it leaves the part that
// is put back. The first 21eh bytes of the scratchpad are saved to 801bfd80h before and restored after, so that copy is
// what is left behind.
//
// Side effects: out, and 21eh bytes at 801bfd80h. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_first = 0x1f800000, c_second = 0x1f800100, c_stack = 0x1f800200;
constexpr u32 c_saved = 0x801bfd80, c_savedSize = 0x21e;

void copy(u32 to, u32 from) {
    for (u32 i = 0; i < c_savedSize; i++) write<u8>(to + i, read<u8>(from + i));
}

template <bool secondFirst>
void unpackAll(Ptr<u8> packed, Ptr<u8> out) {
    copy(c_saved, c_first);
    const u32 size = packed[0] | packed[1] << 8 | packed[2] << 16 | u32(packed[3]) << 24;
    Ptr<u8> p = packed + 4;
    const auto used = [&]() { return p.address() - packed.address() - 4; };
    while (used() < size) {
        for (u32 code = 0; code < 256; code++) write<u8>(c_first + code, code);
        s32 code = 0;
        while (code != 256) {
            s32 count = *p++;
            if (count >= 128) {
                code += count - 127;
                count = 0;
                if (code == 256) break;
            }
            for (; count >= 0; count--, code++) {
                const u8 first = *p++;
                write<u8>(c_first + code, first);
                if (first != code) write<u8>(c_second + code, *p++);
            }
        }
        const u32 a = *p++, b = *p++;
        u32 left = a << 8 | b;
        u32 depth = 0;
        while (true) {
            u8 current;
            if (depth) {
                current = read<u8>(c_stack + --depth);
            } else {
                if (left-- == 0) break;
                current = *p++;
            }
            const u8 first = read<u8>(c_first + current);
            if (first == current) {
                *out++ = current;
            } else {
                const u8 second = read<u8>(c_second + current);
                write<u8>(c_stack + depth++, secondFirst ? second : first);
                write<u8>(c_stack + depth++, secondFirst ? first : second);
            }
        }
    }
    copy(c_first, c_saved);
}

}  // namespace

void game::unpack(Ptr<u8> packed, Ptr<u8> out) { unpackAll<true>(packed, out); }

namespace {

// Pushes the halves of a pair in the other order.
void unpackBroken(Ptr<u8> packed, Ptr<u8> out) { unpackAll<false>(packed, out); }

}  // namespace

PORT(0x80133790, unpack, unpackBroken)
