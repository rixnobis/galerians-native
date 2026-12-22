// Ported functions that other ported functions call. A call between two of them never leaves the host.
//
// What a function describes is in its own file. Where the original hands over the address of something on its stack, the
// function here takes or returns the values instead: a port has no guest stack.
#pragma once

#include "game.h"

namespace game {

// 801232b8h. Does not return anything else.
enum { INSIDE = 1, OUTSIDE = 2 };

struct Vector {
    s32 x, y;
};

struct Point : View {
    static constexpr u32 c_size = 8;
    FIELD(s32, x, 0)
    FIELD(s32, y, 4)
    Vector value() const { return {x(), y()}; }
};

s32 triangleTest(Vector p, Vector a, Vector b, Vector c);

// 801218b0h
struct Slide {
    bool hit;
    s32 x, y;
};

Slide slide(s32 side, s32 x, s32 y, s32 endX, s32 endY, s32 fromX, s32 fromY, s32 toX, s32 toY);

// 801236a8h
struct Frame : View {
    static constexpr u32 c_size = 100;
    FIELD_ARRAY(u16, values, 0)
    FIELD_ARRAY(u8, tail, 96)
    FIELD(u16, flags, 98)
    FIELD_ARRAY(u8, bytes, 0)
};

s32 decodeFrame(Ptr<u8> data, Ptr<Frame> out, s32 offset);

// 8012386ch, 801238fch
void setShade(u8 shade);
s16 exchangeSetting(s16 value);

// 80128600h
struct Bits : View {
    static constexpr u32 c_size = 0x6f8;  // at least
    FIELD(s32, current, 0)
    FIELD_ARRAY(u32, groups, 0x698)
};

s32 testBit(Ptr<Bits> bits, s16 number);

// 8012a18ch
struct Item : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, kind, 0)
    FIELD(u16, other, 2)
    FIELD(u16, x, 4)
    FIELD(u16, y, 6)
    FIELD_ARRAY(u16, halves, 0)
};

struct Layout : View {
    FIELD(s16, width, 0x06)
    FIELD(u16, count, 0x10)
    FIELD(u16, x, 0x12)
    FIELD(u16, y, 0x14)
    FIELD(u16, style, 0x16)
    FIELD(s16, breakAt, 0x20)
    FIELD(s16, breakHere, 0x22)
    FIELD_PTR(Item, items, 0x28)
};

constexpr Layout c_layout{{0x801afec0}};

void wrapLine();

// 8012b784h
u32 allocateFromEnd(s32 size);

// 8012c284h
struct Player : View {
    static constexpr u32 c_size = 0x18;
    FIELD(u16, remaining, 0x04)
    FIELD(s16, index, 0x06)
    FIELD(u32, sequence, 0x10)
    FIELD(u32, picture, 0x14)
};

void loadStep(Ptr<Player> player);

// 8012decch
struct Rotation : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, x, 0)
    FIELD(u16, y, 2)
    FIELD(u16, z, 4)
};

void pickNearestRotation(Ptr<Rotation> from, Ptr<Rotation> to);

// 801451a8h
void copyLights(Ptr<u8> thing, Ptr<u8> lights);

// 801657b8h
void raiseLevel(s32 pair, s32 which, s32 level);

}  // namespace game
