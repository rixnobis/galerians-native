#include "effects.h"
#include "registry.h"

// 801549e4  void showDebris(s32 frames, const s32* place)
//
// An effect (see effects.h): 32 small triangles that are lifted from the floor around a place and blown away from it, turning. The place is three words, of which the height isn't used.
// Each has a matrix of its own, three speeds and an age. When the age isn't above zero it begins anew: an empty matrix, on the floor up to 511 from the place in any direction, no speed, and an age of 192 to 255, all by rand. At the start all are like that.
// In a frame it is turned around x and z, by 64 times its speed for x and z, moved by its speed, and the speed upward loses 12. Under the floor it is put back on it, with no speed upward and seven eighths of the others. Then, less than 1024 away from the place, it gets faster in the direction away from it, by the library's 80177960h, a vector of length 4096, times the 96th part of what is missing to 1024, in 4096ths. There
// is nothing in that for the height, so none ever gets off the floor, I think: the vector has 0 there.
// The triangle is the one at 80193698h, three times three halfwords, with the matrix and combineMatrices (8014953ch). Its colour is the age, or from 128 on what is missing to 256, in red, half of it in green and a quarter in blue. It goes with a drawing mode for page 32 in front of it into the entry a quarter of its depth and 12 of the ordering table, and the age goes down by 16.
// A number that starts at 256 goes down by 16 a frame after as many frames as the first argument says. A triangle isn't there while its number is above an eighth of it, and when it isn't above zero the effect is over.
// On its own stack for each frame buffer 32 triangles of 20 bytes and 32 drawing modes of 12.
//
// Side effects: those, and what is left in the GTE. Returns nothing.

using namespace game;

namespace {

template <s32 gravity>
void show(s32 frames, u32 place) {
    constexpr s32 count = 32;
    const Stack stack(3488);
    const u32 triangles = stack.address(), modes = triangles + 1280, matrices = triangles + 2048, speeds = triangles + 3072, ages = triangles + 3328, away = triangles + 3400, rest = triangles + 3416;
    for (s32 i = 0; i < count; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            setBlended(triangles + buffer * 640 + i * 20, 4, 32);
            library::setDrawMode(modes + buffer * 384 + i * 12, 0, 0, 32, 0);
        }
        write<u16>(ages + i * 2, 0);
    }
    s32 strength = 256;
    runEffect([&] {
        if (frames > 0) {
            frames--;
        } else {
            strength -= 16;
        }
        if (strength <= 0) return false;
        const s32 buffer = frameBuffer();
        for (s32 i = 0; i < count && i <= strength >> 3; i++) {
            const u32 triangle = triangles + buffer * 640 + i * 20, matrix = matrices + i * 32, speed = speeds + i * 8, age = ages + i * 2;
            const Ptr<s32> at{matrix + 20};
            if (read<s16>(age) <= 0) {
                library::resetMatrix(matrix);
                at[0] = read<s32>(place);
                at[1] = 0;
                at[2] = read<s32>(place + 8);
                const s32 angle = library::rand() % 4096, far = library::rand() % 512;
                at[0] = at[0] + far * library::rsin(angle) / 4096;
                at[2] = at[2] + far * library::rcos(angle) / 4096;
                setPoint(speed, 0, 0, 0);
                write<u16>(age, library::rand() % 64 + 192);
            }
            library::rotateX(read<s16>(speed) * 64, matrix);
            library::rotateZ(read<s16>(speed + 4) * 64, matrix);
            for (u32 k = 0; k < 3; k++) at[k] = at[k] + read<s16>(speed + k * 2);
            write<u16>(speed + 2, read<u16>(speed + 2) - gravity);
            if (at[1] < 0) {
                write<u16>(speed, read<s16>(speed) * 7 / 8);
                write<u16>(speed + 4, read<s16>(speed + 4) * 7 / 8);
                write<u16>(speed + 2, 0);
                at[1] = 0;
            }
            const s32 x = at[0] - read<s32>(place), z = at[2] - read<s32>(place + 8);
            write<s32>(away, x);
            write<s32>(away + 4, 0);
            write<s32>(away + 8, z);
            const s32 far = library::squareRoot0(x * x + z * z);
            if (far < 1024) {
                call(0x80177960, away, away);
                const s32 push = (1024 - far) / 96;
                for (u32 k = 0; k < 3; k++) write<u16>(speed + k * 2, read<u16>(speed + k * 2) + read<s32>(away + k * 4) * push / 4096);
            }
            library::loadMatrix(matrix);
            combineMatrices();
            const s32 depth = library::projectTriangle(0x80193698, 0x801936a0, 0x801936a8, triangle + 8, triangle + 12, triangle + 16, rest, rest);
            const s16 left = read<s16>(age);
            const s32 shade = left >= 128 ? 256 - left : left;
            setCornerColour(triangle, 0, shade, shade / 2, shade / 4);
            const s32 entry = (depth >> 2) + 12;
            library::addPrim(tableEntry(entry), triangle);
            library::addPrim(tableEntry(entry), modes + buffer * 384 + i * 12);
            write<u16>(age, left - 16);
        }
        return true;
    });
}

void showDebris(s32 frames, u32 place) { show<12>(frames, place); }

// Falls more slowly.
void showDebrisBroken(s32 frames, u32 place) { show<11>(frames, place); }

}  // namespace

PORT(0x801549e4, showDebris, showDebrisBroken)
