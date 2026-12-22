#include "ported.h"
#include "registry.h"

// 8016508c  void setMirror(s32 x0, s32 y0, s32 x1, s32 y1)
//
// Sets the line mirrorPoint (801650e4h) mirrors at, by two points of it. Seven words from 801ccb10h on: x0, x1, y0, y1, their differences dx and dy, and dx2 + dy2.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 sign>
void set(s32 x0, s32 y0, s32 x1, s32 y1) {
    const s32 dx = x1 - x0, dy = y1 - y0;
    const s32 values[7] = {x0, x1, y0, y1, dx, dy, dx * dx + sign * dy * dy};
    for (u32 i = 0; i < 7; i++) write<u32>(0x801ccb10 + i * 4, values[i]);
}

void setMirror(s32 x0, s32 y0, s32 x1, s32 y1) { set<1>(x0, y0, x1, y1); }

void setMirrorBroken(s32 x0, s32 y0, s32 x1, s32 y1) { set<-1>(x0, y0, x1, y1); }

}  // namespace

PORT(0x8016508c, setMirror, setMirrorBroken)
