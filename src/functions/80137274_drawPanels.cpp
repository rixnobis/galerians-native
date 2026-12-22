#include "projector.h"
#include "registry.h"

// 80137274  void drawPanels(const s16* state)
//
// Draws the three panels of the item menu (runItemMenu, 801354b4h) with their edges. Runs next to that task (callInTask, 80184d00h), a frame at a time (80184f24h), as long as the halfword at 801c0f90h isn't zero, and draws when the state is 2 or more and bit 7 of the word at 801afdf0h, the scene's at +0ae8h, is clear.
// Each panel is a shaded quadrilateral, which blends, on the function's own stack, where they stay from frame to frame: 36 bytes each, three for one frame buffer and three for the other. Where a panel is says the pair of halfwords for it at 801c00b0h, and how large it is the ones at +4 and +6 of its 8 bytes at 801929e0h. Its corners, left before right and top before bottom:
//   the first 30, 80, 30, 80     the second 30, 80, 30, 30     the third 70, 30, 60, 30, all grey
// Then four edges, at 801c1040h, 36 bytes each, twelve for each buffer, each between a side of the panel and the line one pixel further out: the top in grey 160, the left in 150, the bottom in 10 and the right in 20. The last two are drawn as they are, without blending, from the first time on.
// All of it is hung in entry 9 of the ordering table, one after the other, and then the primitive that says how to blend, by adding, and to dither, from the stack as well, 12 bytes for each buffer behind the panels.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

constexpr u8 c_greys[3][4] = {{30, 80, 30, 80}, {30, 80, 30, 30}, {70, 30, 60, 30}};

// An edge: from which corner to which it goes, how far out it is at either end, and its grey.
struct Edge {
    s32 from, to;
    s16 fromX, fromY, toX, toY;
    u8 grey;
};
constexpr Edge c_edges[4] = {{0, 1, -1, -1, 1, -1, 160}, {2, 0, -1, 1, -1, -1, 150}, {3, 2, 1, 1, -1, 1, 10}, {1, 3, 1, -1, 1, 1, 20}};

void prepare(u32 quad) {
    write<u8>(quad + 3, 8);
    write<u8>(quad + 7, 56);
    library::setSemiTrans(quad, 1);
}

template <s32 lastEdge>
void draw(Ptr<s16> state) {
    const Stack stack(296);
    const u32 panels = stack.address(), modes = panels + 216, edges = 0x801c1040;
    const auto corner = [](u32 quad, s32 i) { return Ptr<u16>(quad + 8 + i * 8); };
    for (s32 i = 0; i < 3; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) prepare(panels + buffer * 108 + i * 36);
    }
    for (s32 i = 0; i < 12; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) prepare(edges + buffer * 432 + i * 36);
    }
    do {
        if (*state >= 2 && !(read<u32>(0x801afdf0) & 0x80)) {
            const u32 entry = drawnBuffer().table() + 36;
            for (s32 i = 0; i < 3; i++) {
                const u32 panel = panels + frameBuffer() * 108 + i * 36;
                const Ptr<u16> place{0x801c00b0u + i * 4}, size{0x801929e4u + i * 8};
                for (s32 k = 0; k < 4; k++) {
                    for (s32 channel = 4; channel < 7; channel++) write<u8>(panel + k * 8 + channel, c_greys[i][k]);
                }
                setCorners(panel, 8, place[0], place[1], place[0] + size[0], place[1] + size[1]);
                library::addPrim(entry, panel);
                for (s32 k = 0; k < 4; k++) {
                    const Edge& edge = c_edges[k];
                    const u32 quad = edges + frameBuffer() * 432 + (i * 4 + k) * 36;
                    if (k >= 2) library::setSemiTrans(quad, 0);
                    for (s32 c = 0; c < 4; c++) {
                        for (s32 channel = 4; channel < 7; channel++) write<u8>(quad + c * 8 + channel, k == 3 ? lastEdge : edge.grey);
                    }
                    const auto from = corner(panel, edge.from), to = corner(panel, edge.to);
                    const auto set = [&](s32 which, u16 x, u16 y) {
                        write<u16>(corner(quad, which).address(), x);
                        write<u16>(corner(quad, which).address() + 2, y);
                    };
                    set(0, from[0] + edge.fromX, from[1] + edge.fromY);
                    set(1, to[0] + edge.toX, to[1] + edge.toY);
                    set(2, from[0], from[1]);
                    set(3, to[0], to[1]);
                    library::addPrim(entry, quad);
                }
            }
            const u32 mode = modes + frameBuffer() * 12;
            library::setDrawMode(mode, 0, 1, library::texturePage(0, 1, 0, 0), 0);
            library::addPrim(entry, mode);
        }
        library::nextCall();
    } while (read<s16>(0x801c0f90));
}

void drawPanels(Ptr<s16> state) { draw<20>(state); }

// Has the right edge as bright as the panel.
void drawPanelsBroken(Ptr<s16> state) { draw<30>(state); }

}  // namespace

PORT(0x80137274, drawPanels, drawPanelsBroken)
