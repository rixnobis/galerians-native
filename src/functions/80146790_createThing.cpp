#include "ported.h"
#include "registry.h"

// 80146790  s32 createThing(const void* file, s16 parts, s16 x, s16 y, const Shape* shape, List* shapes)
//
// Makes a thing that isn't an actor out of the file of its model, in the next of the places for them, by the signed halfword at 8019315ah, which counts them. Returns its number, or -1 when there are five already.
// The low byte of the second argument is how many parts it has, and the high one, with a sign, the depth to draw it at, where 0 stands for 12. (x, y) is where its texture goes in video memory; the page goes to +2 and the palette, from a table of halfwords at 80193150h by the number, to +4.
// What it starts with: for each part but the first no offset from its parent, the three words at +0a8h + 244 * part; scale 100 (+998h); 10000 at +99ch; the colour and the light that is everywhere as setLights (80144218h) left them, at +9b0h and +9b4h; and nothing in the push, the motion, the angles, the flags at +0a0ah and +0a0ch and a few others.
// It is put at z = -86, below y = 0, and x = 33 + 20 times the halfword at +0, which so has to be there already: out of the way.
// A shape for collisions, if there is one, is kept at +0a10h and added to the list with addShape (8012eae8h). At last loadModel (8013a644h), and setThingHandler:
//
// 80146a4c  void setThingHandler(Thing* thing)
//
// Makes 80146a64h, a function that does nothing, what runThing (80146a6ch) calls for the thing.
//
// Side effects: those.

using namespace game;

namespace {

template <u32 handler>
void setHandlerOf(u32 thing) { write<u32>(thing + 0xa14, handler); }

void setThingHandler(u32 thing) { setHandlerOf<0x80146a64>(thing); }
void setThingHandlerBroken(u32 thing) { setHandlerOf<0>(thing); }

template <s32 most>
s32 create(u32 file, u32 parts, s16 x, s16 y, u32 shape, u32 shapes) {
    const s16 number = read<s16>(0x8019315a);
    if (number >= most) return -1;
    write<u16>(0x8019315a, number + 1);
    const u32 thing = (c_things + number).address();
    write<u16>(thing + 2, library::texturePage(0, 1, x, y));
    const u16 palette = read<u16>(0x80193150 + number * 2);
    write<u32>(thing + 4, palette);
    const s32 count = parts & 0xff;
    for (s32 i = 1; i < count; i++) {
        for (u32 k = 0; k < 12; k += 4) write<u32>(thing + i * 244 + 0xa8 + k, 0);
    }
    const s16 depth = s8(parts >> 8);
    write<u16>(thing + 0x9a0, depth ? depth : 12);
    write<u32>(thing + 0x998, 100);
    write<u16>(thing + 0x994, count);
    write<u16>(thing + 0x996, count);
    write<u16>(thing + 0x99c, 10000);
    for (u32 offset : {0x8, 0x9a8, 0x9aa, 0x9ac, 0x9ae, 0xa0a, 0xa0c, 0x99e, 0x9f0, 0x9f2, 0x9f4, 0xa08}) write<u16>(thing + offset, 0);
    for (u32 i = 0; i < 3; i++) {
        write<u8>(thing + 0x9b0 + i, read<u8>(0x801c7a78 + i));
        write<u8>(thing + 0x9b4 + i, read<u8>(0x801c7a80 + i));
    }
    write<u32>(thing + 0xa10, shape);
    if (shape) addShape(c_scene.address(), shapes, Ptr<u32>(shape));
    write<u32>(thing + 0x9cc, (read<s16>(thing) * 20 + 33) << 12);
    write<u32>(thing + 0x9d0, 0);
    write<u32>(thing + 0x9d4, -86 * 4096);
    for (u32 i = 0; i < 12; i += 4) {
        write<u32>(thing + 0x9c0 + i, 0);
        write<u32>(thing + 0x9e4 + i, 0);
    }
    loadModel(thing, file, count, x, y, palette);
    setThingHandler(thing);
    return number;
}

s32 createThing(u32 file, u32 parts, s16 x, s16 y, u32 shape, u32 shapes) { return create<5>(file, parts, x, y, shape, shapes); }

// Never finds room.
s32 createThingBroken(u32 file, u32 parts, s16 x, s16 y, u32 shape, u32 shapes) { return create<0>(file, parts, x, y, shape, shapes); }

}  // namespace

PORT(0x80146a4c, setThingHandler, setThingHandlerBroken)
PORT(0x80146790, createThing, createThingBroken)
