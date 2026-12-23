#include "mesh.h"
#include "registry.h"

// 8018d734  void lightTriangles(s32 count, const u32* triangles, u32* kept, u32 colour)
//
// Lights the three points of every triangle in a list of addresses, as lightPoints (8018d5d8h) does. The points of one are behind each other, 16 bytes each. There has to be at least one triangle.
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

void lightAll(s32 count, Ptr<u32> triangles, u32 colour) {
    do {
        const u32 at = *triangles++;
        const u32 points[] = {at, at + 16, at + 32};
        gte::setData(6, colour);
        loadNormals(points, 3);
        gte::command(mesh::c_lightThree);
        for (u32 i = 0; i < 3; i++) storeColour(points[i], i);
    } while (--count);
}

void lightTriangles(s32 count, Ptr<u32> triangles, u32, u32 colour) { lightAll(count, triangles, colour); }

// In another colour.
void lightTrianglesBroken(s32 count, Ptr<u32> triangles, u32, u32 colour) { lightAll(count, triangles, colour ^ 0x40); }

}  // namespace

PORT(0x8018d734, lightTriangles, lightTrianglesBroken)
