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

// 80121344h
s32 touchesShape(s32 x, s32 y, s32 count, Ptr<Shape> shapes);

// 80147640h
struct History : View {
    static constexpr u32 c_size = 0x44;
    FIELD_ARRAY(u16, entries, 0)
    FIELD(u16, position, 0x40)
    FIELD(u16, count, 0x42)
};

s32 skipToChange(Ptr<History> history);

// 8011ce38h, 80127de0h, 80165cech: pad and what the game makes of it.
s16 inputMode();
s16 padConfiguration();
u32 isPressed(u32 action, u32 buttons);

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

// 8012cf68h. A character or a thing of the game; this is what more than one port knows about it.
struct Part : View {
    static constexpr u32 c_size = 244;
    FIELD_ARRAY(u16, angles, 192)
};

struct Actor : View {
    static constexpr u32 c_size = 6336;
    FIELD(s16, kind, 0x04)
    FIELD(u16, progress, 0x76)
    FIELD_PTR(Frame, frame, 0x7c)
    FIELD(u16, lift, 0x82)
    FIELD_ARRAY(Part, parts, 0x88)
    FIELD(u16, heading, 0x1814)
    FIELD(u16, held, 0x181c)
    FIELD(u16, pressed, 0x181e)
    FIELD(u16, released, 0x1820)
    FIELD(u32, flags, 0x1858)
};

// There are four, one after the other; the first is the player.
const Ptr<Actor> c_actors{0x801c1778};

s16 mapPartIndex(Ptr<Actor> actor, s16 part);

// 8012cf4ch, 801266e0h, 801440cch, 80144128h, 8011c38ch: too short for a row, each is described with the function it came with.
s16 wrapAngle(s16 angle);
void setZone(s16 zone);
void setFlag17(Ptr<Actor> actor);
void clearFlag17(Ptr<Actor> actor);
s32 sceneState();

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
    FIELD(u16, left, 0x00)
    FIELD(u16, top, 0x02)
    FIELD(s16, width, 0x06)
    FIELD(u16, count, 0x10)
    FIELD(u16, x, 0x12)
    FIELD(u16, y, 0x14)
    FIELD(u16, style, 0x16)
    FIELD(u16, page, 0x1c)
    FIELD(s16, breakAt, 0x20)
    FIELD(s16, breakHere, 0x22)
    FIELD(s16, start, 0x24)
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

// 8012c74ch
struct Sprite {
    u32 entry;
    u16 x, y;
    u8 u, v;
    u16 width, height;
    u8 colour[3];
    u16 palette, page;
};

void queueSprite(const Sprite& sprite);

// 8012dd18h, 8012decch
struct Rotation : View {
    static constexpr u32 c_size = 8;
    FIELD(u16, x, 0)
    FIELD(u16, y, 2)
    FIELD(u16, z, 4)
};

void pickNearestRotation(Ptr<Rotation> from, Ptr<Rotation> to);
void turnToward(Ptr<Rotation> target, Ptr<Rotation> current, s16 step, s16 total, s32 nearest);

// 801451a8h
void copyLights(Ptr<u8> thing, Ptr<u8> lights);

// 801657b8h
void raiseLevel(s32 pair, s32 which, s32 level);

}  // namespace game
