#include "mesh.h"
#include "registry.h"

// 8018da4c  void drawSorted(Record* records, u32* seen, u32 table, u32* kept)
//
// Draws all shapes of a part, by the four records sortShapes (8018b320h) fills in, 24 bytes each: at +4 the number of shapes, at +8 the first primitive, at +12 its corners, at +16 what the shape is made from. They are quadrilaterals, triangles, and both again with a colour for each corner, from one to the next 112, 88, 136 and 104 bytes for the first two addresses, and 16, 16, 64 and 48 for the third.
// Three corners of a shape go through the GTE at once. The first two are written into the primitive in any case. If it is seen from behind it isn't drawn; one that is seen from its edge, for which NCLIP gives 0, isn't either in the first two kinds, but it is in the other two. The rest of the corners follow, from +8 on every 8 or 12 bytes. The fourth goes through the GTE alone, after the depth has been taken, by AVSZ3, of the first three.
// A shape that is drawn goes into the table, into the entry a quarter of the depth says, and the address of what it is made from goes to the list in the second argument, one behind the other, for all four kinds. How many there were of a kind is in the word at +20 of its record at the end, also when it has no shapes at all.
// The GTE has some corners of the next shape already when one is done: the second and third of a quadrilateral, and the first two of a triangle, also behind the last one.
//
// The original keeps $s0 to $s7, $gp and $s8 of its caller in the 40 bytes at the fourth argument, and leaves them there. The port has none, so it leaves that memory alone.
//
// Only the low 24 bits of the table's entry go into the primitive, whose top byte stays.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

struct Kind {
    u32 size, step, source;
    bool isSquare, withEdge;
};
constexpr Kind c_kinds[] = {{112, 8, 16, true, false}, {88, 8, 16, false, false}, {136, 12, 64, true, true}, {104, 12, 48, false, true}};

template <u32 kinds>
void draw(u32 records, u32 seen, u32 table) {
    using namespace mesh;
    for (u32 k = 0; k < kinds; k++) {
        const Kind& kind = c_kinds[k];
        const u32 record = records + k * 24;
        u32 primitive = read<u32>(record + 8), corners = read<u32>(record + 12), source = read<u32>(record + 16), drawn = 0;
        for (s32 left = read<u32>(record + 4); left; left--, primitive += kind.size, corners += kind.size, source += kind.source) {
            const u32 next = corners + kind.size;
            for (u32 i = 0; i < 3; i++) loadPoint(i, corners + i * 8);
            gte::command(c_projectThree);
            gte::command(c_facing);
            for (u32 i = 0; i < 2; i++) loadPoint(kind.isSquare ? i + 1 : i, next + (kind.isSquare ? i + 1 : i) * 8);
            const s32 facing = gte::data(24);
            for (u32 i = 0; i < 2; i++) write<u32>(primitive + 8 + i * kind.step, gte::data(12 + i));
            if (facing < 0 || (!facing && !kind.withEdge)) continue;
            drawn++;
            gte::command(c_depthOfThree);
            write<u32>(primitive + 8 + 2 * kind.step, gte::data(14));
            const u32 depth = gte::data(7);
            write<u32>(seen, source);
            seen += 4;
            if (kind.isSquare) {
                loadPoint(0, corners + 24);
                gte::command(c_projectOne);
            }
            const u32 entry = table + (depth & ~3u), before = read<u32>(entry);
            write<u32>(entry, primitive & 0x00ffffff);
            write<u32>(primitive, (read<u32>(primitive) & 0xff000000) | (before & 0x00ffffff));
            if (kind.isSquare) write<u32>(primitive + 8 + 3 * kind.step, gte::data(14));
        }
        write<u32>(record + 20, drawn);
    }
}

void drawSorted(u32 records, u32 seen, u32 table, u32) { draw<4>(records, seen, table); }

// Without the last kind.
void drawSortedBroken(u32 records, u32 seen, u32 table, u32) { draw<3>(records, seen, table); }

}  // namespace

PORT(0x8018da4c, drawSorted, drawSortedBroken)
