// The GTE, for ports of functions that work in it themselves. It has the commands those use. Written from the description of the hardware; tools/gtetest.sh compares it with the machine the game runs on.
// What is in guest::g_gte is what mfc2 and cfc2 read: 32 data registers, and 32 control registers behind them.
#pragma once

#include <algorithm>
#include <bit>

#include "guest.h"

namespace gte {

using namespace guest;

inline u32 data(u32 which) { return g_gte[which]; }
inline u32 control(u32 which) { return g_gte[32 + which]; }

// mtc2 and lwc2, and ctc2.
inline void setData(u32 which, u32 value) {
    if (which == 15) {
        g_gte[12] = g_gte[13];
        g_gte[13] = g_gte[14];
        g_gte[14] = value;
    } else if (which == 1 || which == 3 || which == 5 || (which >= 8 && which <= 11)) {
        value = u32(s32(s16(value)));
    } else if (which == 7 || (which >= 16 && which <= 19)) {
        value = u16(value);
    } else if (which == 30) {
        // How many bits at the top are the same.
        g_gte[31] = std::countl_zero(value ^ u32(s32(value) >> 31));
    }
    g_gte[which] = value;
}
inline void setControl(u32 which, u32 value) { setGteControl(which, value); }

namespace detail {

enum : u32 { VXY0 = 0, VZ0 = 1, RGBC = 6, OTZ = 7, IR0 = 8, IR1 = 9, SXY0 = 12, SXYP = 15, SZ0 = 16, RGB0 = 20, MAC0 = 24, MAC1 = 25 };
enum : u32 { ROTATION = 0, TRANSLATION = 5, OFX = 24, OFY = 25, H = 26, DQA = 27, DQB = 28, ZSF3 = 29, ZSF4 = 30, FLAG = 31, FAR = 21 };

inline void raise(u32 bit) { g_gte[32 + FLAG] |= 1u << bit; }

inline s64 clamp(s64 value, s64 low, s64 high, u32 bit) {
    if (value < low || value > high) raise(bit);
    return std::clamp(value, low, high);
}

// The three adders have 44 bits, and what doesn't fit is noted after each step. i: 0 to 2.
inline s64 add44(u32 i, s64 sum) {
    if (sum >= s64(1) << 43) raise(30 - i);
    if (sum < -(s64(1) << 43)) raise(27 - i);
    return sum << 20 >> 20;
}

inline void setMac0(s64 value) {
    if (value > INT32_MAX) raise(16);
    if (value < INT32_MIN) raise(15);
    g_gte[MAC0] = u32(value);
}

inline void setIR(u32 i, s64 value, bool positive) { g_gte[IR1 + i] = u32(s32(clamp(value, positive ? 0 : -0x8000, 0x7fff, 24 - i))); }

// Nine numbers of 16 bits in five words.
inline s16 element(u32 matrix, u32 row, u32 column) {
    const u32 n = row * 3 + column;
    return s16(control(matrix + n / 2) >> (n & 1) * 16);
}

inline s16 component(u32 vector, u32 i) {
    if (vector == 3) return s16(data(IR1 + i));
    return i == 2 ? s16(data(VZ0 + vector * 2)) : s16(data(VXY0 + vector * 2) >> i * 16);
}

// How large something is on the screen for how far away it is: H / SZ3, with 16 bits behind the point, by a table and two steps of Newton's.
inline u32 quotient(u32 h, u32 depth) {
    if (h >= depth * 2) {
        raise(17);
        return 0x1ffff;
    }
    const u32 shift = std::countl_zero(u16(depth));
    const u64 n = u64(h) << shift;
    u32 d = depth << shift;
    const s32 index = (d - 0x7fc0) >> 7;
    const u32 u = std::max(0, (0x40000 / (index + 0x100) + 1) / 2 - 0x101) + 0x101;
    d = (0x2000080 - d * u) >> 8;
    d = (0x0000080 + d * u) >> 8;
    return u32(std::min<u64>(0x1ffff, (n * d + 0x8000) >> 16));
}

inline void average(u32 factor, u32 sum) {
    setMac0(s64(s16(control(factor))) * sum);
    g_gte[OTZ] = u32(clamp(s64(s32(sum)) * s16(control(factor)) >> 12, 0, 0xffff, 18));
}

inline void project(u32 vector, bool last) {
    s64 sums[3];
    for (u32 i = 0; i < 3; i++) {
        s64 sum = s64(s32(control(TRANSLATION + i))) << 12;
        for (u32 k = 0; k < 3; k++) sum = add44(i, sum + s64(element(ROTATION, i, k)) * component(vector, k));
        sums[i] = sum >> 12;
    }
    for (u32 i = 0; i < 3; i++) {
        g_gte[MAC1 + i] = u32(sums[i]);
        setIR(i, s32(sums[i]), false);
    }
    for (u32 i = 0; i < 3; i++) g_gte[SZ0 + i] = g_gte[SZ0 + i + 1];
    g_gte[SZ0 + 3] = u32(clamp(sums[2], 0, 0xffff, 18));
    const s64 scale = quotient(u16(control(H)), g_gte[SZ0 + 3]);
    u32 point = 0;
    for (u32 i = 0; i < 2; i++) {
        const s64 at = scale * s32(data(IR1 + i)) + s32(control(OFX + i));
        setMac0(at);
        point |= u32(u16(clamp(at >> 16, -0x400, 0x3ff, 14 - i))) << i * 16;
    }
    setData(SXYP, point);
    if (!last) return;
    const s64 cue = scale * s16(control(DQA)) + s32(control(DQB));
    setMac0(cue);
    g_gte[IR0] = u32(clamp(cue >> 12, 0, 0x1000, 12));
}

inline void multiply(u32 matrix, u32 vector, u32 translation, u32 shift, bool positive) {
    s64 sums[3];
    for (u32 i = 0; i < 3; i++) {
        s64 sum = translation == 3 ? 0 : s64(s32(control(TRANSLATION + translation * 8 + i))) << 12;
        for (u32 k = 0; k < 3; k++) sum = add44(i, sum + s64(element(matrix * 8, i, k)) * component(vector, k));
        sums[i] = sum >> shift;
    }
    for (u32 i = 0; i < 3; i++) {
        g_gte[MAC1 + i] = u32(sums[i]);
        setIR(i, s32(sums[i]), positive);
    }
}

// The colour of a point by its normal: how much of each of the three lights it gets, what colour that makes with the light from everywhere, and that times the colour of the thing itself.
inline void light(u32 vector, u32 shift, bool positive) {
    multiply(1, vector, 3, shift, positive);
    multiply(2, 3, 1, shift, positive);
    u32 colour = data(RGBC) & 0xff000000;
    for (u32 i = 0; i < 3; i++) {
        const s64 sum = s64(data(RGBC) >> i * 8 & 0xff) * s32(data(IR1 + i)) * 16 >> shift;
        g_gte[MAC1 + i] = u32(sum);
        setIR(i, s32(sum), positive);
        colour |= u32(clamp(s32(sum) >> 4, 0, 0xff, 21 - i)) << i * 8;
    }
    g_gte[RGB0] = g_gte[RGB0 + 1];
    g_gte[RGB0 + 1] = g_gte[RGB0 + 2];
    g_gte[RGB0 + 2] = colour;
}

// The next colour: 16 times what MAC1 to MAC3 say, and the kind of the primitive from the colour of the thing.
inline void pushColour() {
    u32 colour = data(RGBC) & 0xff000000;
    for (u32 i = 0; i < 3; i++) colour |= u32(clamp(s32(data(MAC1 + i)) >> 4, 0, 0xff, 21 - i)) << i * 8;
    g_gte[RGB0] = g_gte[RGB0 + 1];
    g_gte[RGB0 + 1] = g_gte[RGB0 + 2];
    g_gte[RGB0 + 2] = colour;
}

// From three numbers towards the far colour, by as much as IR0 says.
inline void fade(const s64 (&from)[3], u32 shift, bool positive) {
    for (u32 i = 0; i < 3; i++) setIR(i, s32(add44(i, (s64(s32(control(FAR + i))) << 12) - from[i]) >> shift), false);
    for (u32 i = 0; i < 3; i++) {
        const s64 sum = add44(i, from[i] + s64(s16(data(IR0))) * s32(data(IR1 + i))) >> shift;
        g_gte[MAC1 + i] = u32(sum);
        setIR(i, s32(sum), positive);
    }
    pushColour();
}

}  // namespace detail

// A command by its number, as it is in the instruction.
inline void command(u32 code) {
    using namespace detail;
    g_gte[32 + FLAG] = 0;
    const u32 shift = code >> 19 & 1 ? 12 : 0;
    const bool positive = code >> 10 & 1;
    const auto sz = [](u32 i) { return data(SZ0 + i); };
    switch (code & 63) {
        case 0x01:  // RTPS
        case 0x30:  // RTPT
            if (!shift) fault(code, "a GTE command that isn't here");
            if ((code & 63) == 0x01) {
                project(0, true);
            } else {
                for (u32 vector = 0; vector < 3; vector++) project(vector, vector == 2);
            }
            break;
        case 0x06: {  // NCLIP
            const auto x = [](u32 i) { return s64(s16(data(SXY0 + i))); };
            const auto y = [](u32 i) { return s64(s16(data(SXY0 + i) >> 16)); };
            setMac0(x(0) * (y(1) - y(2)) + x(1) * (y(2) - y(0)) + x(2) * (y(0) - y(1)));
            break;
        }
        case 0x0c: {  // OP
            const s64 a[] = {element(ROTATION, 0, 0), element(ROTATION, 1, 1), element(ROTATION, 2, 2)};
            const s64 b[] = {component(3, 0), component(3, 1), component(3, 2)};
            for (u32 i = 0; i < 3; i++) {
                const u32 j = (i + 1) % 3, k = (i + 2) % 3;
                const s64 product = (a[j] * b[k] - a[k] * b[j]) >> shift;
                g_gte[MAC1 + i] = u32(product);
                setIR(i, s32(product), positive);
            }
            break;
        }
        case 0x12: {  // MVMVA
            const u32 matrix = code >> 17 & 3, vector = code >> 15 & 3, translation = code >> 13 & 3;
            if (matrix == 3 || translation == 2) fault(code, "a GTE command that isn't here");
            multiply(matrix, vector, translation, shift, positive);
            break;
        }
        case 0x10: {  // DPCS
            s64 from[3];
            for (u32 i = 0; i < 3; i++) from[i] = s64(data(RGBC) >> i * 8 & 0xff) << 16;
            fade(from, shift, positive);
            break;
        }
        case 0x11: {  // INTPL
            const s64 from[] = {s64(component(3, 0)) << 12, s64(component(3, 1)) << 12, s64(component(3, 2)) << 12};
            fade(from, shift, positive);
            break;
        }
        case 0x28:  // SQR
            for (u32 i = 0; i < 3; i++) {
                const s64 square = s64(component(3, i)) * component(3, i) >> shift;
                g_gte[MAC1 + i] = u32(square);
                setIR(i, s32(square), positive);
            }
            break;
        case 0x29: {  // DPCL
            s64 from[3];
            for (u32 i = 0; i < 3; i++) from[i] = s64(data(RGBC) >> i * 8 & 0xff) * component(3, i) << 4;
            fade(from, shift, positive);
            break;
        }
        case 0x2a:  // DPCT
            for (u32 n = 0; n < 3; n++) {
                s64 from[3];
                for (u32 i = 0; i < 3; i++) from[i] = s64(data(RGB0) >> i * 8 & 0xff) << 16;
                fade(from, shift, positive);
            }
            break;
        case 0x1b: light(0, shift, positive); break;  // NCCS
        case 0x3f:                                    // NCCT
            for (u32 vector = 0; vector < 3; vector++) light(vector, shift, positive);
            break;
        case 0x2d: average(ZSF3, sz(1) + sz(2) + sz(3)); break;          // AVSZ3
        case 0x2e: average(ZSF4, sz(0) + sz(1) + sz(2) + sz(3)); break;  // AVSZ4
        default: fault(code, "a GTE command that isn't here");
    }
    if (g_gte[32 + FLAG] & 0x7f87e000) raise(31);
}

}  // namespace gte
