#include "mesh.h"
#include "registry.h"

// 8018d82c  void lightSquares(s32 count, const u32* squares, u32* kept, u32 colour)
//
// Lights the four points of every square in a list of addresses, which are behind each other, 16 bytes each. First three of all of them, like lightTriangles (8018d734h), and then the fourth ones, three squares at a time, like lightPoints (8018d5d8h).
//
// The original keeps the registers $s0 to $s7 of its caller in the 32 bytes at the third argument, and leaves them there. The port has none, so it leaves that memory alone.
// The first two arguments go behind them, to +32 and +36, because the second round needs them again.
//
// Side effects: the colours, those two words, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

// Lights points by their normals. A point has 16 bytes: the normal in two words, and the addresses of the two words its colour goes to, one for each buffer.
void loadNormals(const u32 (&points)[3], u32 count) {
    for (u32 i = 0; i < count; i++) mesh::loadPoint(i, points[i]);
}
void storeColour(u32 point, u32 which) {
    const u32 colour = gte::data(20 + which);
    write<u32>(read<u32>(point + 8), colour);
    write<u32>(read<u32>(point + 12), colour);
}

// Three at a time, by a list of their addresses. What is left at the end, one or two, takes the first two vectors, whatever the second is, and the third stays as it was.
template <u32 offset>
void lightListed(u32 count, Ptr<u32> list) {
    for (;;) {
        const u32 points[] = {list[0] + offset, list[1] + offset, list[2] + offset};
        list = list + 3;
        const bool rest = count < 3;
        loadNormals(points, rest ? 2 : 3);
        gte::command(mesh::c_lightThree);
        if (rest) {
            if (count != 1) storeColour(points[1], 1);
            storeColour(points[0], 0);
            return;
        }
        for (u32 i = 0; i < 3; i++) storeColour(points[i], i);
        count -= 3;
        if (!count) return;
    }
}

template <u32 last>
void lightAll(s32 count, Ptr<u32> squares, u32 kept, u32 colour) {
    write<u32>(kept + 32, count);
    write<u32>(kept + 36, squares.address());
    s32 left = count;
    Ptr<u32> list = squares;
    do {
        const u32 at = *list++;
        const u32 points[] = {at, at + 16, at + 32};
        gte::setData(6, colour);
        loadNormals(points, 3);
        gte::command(mesh::c_lightThree);
        for (u32 i = 0; i < 3; i++) storeColour(points[i], i);
    } while (--left);
    lightListed<last>(count, squares);
}

void lightSquares(s32 count, Ptr<u32> squares, u32 kept, u32 colour) { lightAll<48>(count, squares, kept, colour); }

// The third one again.
void lightSquaresBroken(s32 count, Ptr<u32> squares, u32 kept, u32 colour) { lightAll<32>(count, squares, kept, colour); }

}  // namespace

PORT(0x8018d82c, lightSquares, lightSquaresBroken)
