#include "mesh.h"
#include "registry.h"

// 8018d5d8  void lightPoints(s32 count, const u32* points, u32* kept, u32 colour)
//
// Lights points by their normals, with the lights that are set in the GTE (NCCT, 118043fh) and a colour, whose top byte is the kind of the primitive. The second argument is a list of the addresses of the points. A point has 16 bytes: its normal, in two words, and the addresses of the two words its colour goes to, one for each buffer. It goes three points at a time.
// When one or two are left at the end, the first two vectors are taken from the list all the same, whatever is behind it, the third stays as it was, and only the colours that count are written.
//
// The original keeps the registers $s0 to $s7 of its caller in the 32 bytes at the third argument, and leaves them there. The port has none, so it leaves that memory alone.
//
// Side effects: the colours, and what is left in the GTE. Returns nothing.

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

template <u32 first>
void lightAll(s32 count, Ptr<u32> points, u32 colour) {
    gte::setData(6, colour);
    lightListed<first>(count, points);
}

void lightPoints(s32 count, Ptr<u32> points, u32, u32 colour) { lightAll<0>(count, points, colour); }

// In another colour.
void lightPointsBroken(s32 count, Ptr<u32> points, u32, u32 colour) { lightAll<0>(count, points, colour ^ 0x40); }

}  // namespace

PORT(0x8018d5d8, lightPoints, lightPointsBroken)
