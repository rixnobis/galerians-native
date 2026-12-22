#include "effects.h"
#include "registry.h"

// 80152484  void showSpurt(s32 how, const Matrix* matrix)
//
// An effect (see effects.h): blood that comes in 40 lines out of where a part was cut off (cutOff, 8013c3f4h). The low two bits of the first argument are the number of an actor. The matrix is the one of the part, and is looked at whenever a line begins, so they come from where it is then.
// A line begins at the matrix's place, the lower halves of the words at +14h, +18h and +1ch, with a speed of -16 to 16, by rand for each direction, less a 256th of the matrix's second column. It is there for as long as its brightness is above zero, 128 to 255 by rand when it begins, and 16 less in every frame, before it is drawn. At the start all have speeds, too,
// and brightness 0, so each begins anew when its turn comes.
// In a frame it goes from where it was to where the speed brings it, then the speed upward loses 12, and when it is under the floor there is no speed any more. Its colour is the brightness in red, and half of it at the end. The entry of the ordering table is a quarter of the depth of the end and 12, whatever that depth is, and each has a drawing mode of its own, for page 0, in front of it.
// A number that starts at 256 goes down by 2 each frame, unless bit 10 of the word at +0ae8h of the scene is set: a line is only there if its own number isn't above a quarter of that, and when that isn't above zero it is over. Nothing goes on while the highest bit of the flags of the actor is set.
// On its own stack 40 lines of 20 bytes and 40 drawing modes of 12 for each frame buffer.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 gravity>
void show(s32 how, u32 matrix) {
    constexpr s32 count = 40;
    const Stack stack(3368);
    const u32 lines = stack.address(), modes = lines + 1600, points = lines + 2560, speeds = lines + 2880, levels = lines + 3200, rest = lines + 3288;
    const Actor actor = c_actors[how & 3];
    const auto begin = [&](s32 i) {
        const u32 speed = speeds + i * 8;
        setPoint(points + i * 8, read<u16>(matrix + 20), read<u16>(matrix + 24), read<u16>(matrix + 28));
        for (u32 k = 0; k < 6; k += 2) write<u16>(speed + k, library::rand() % 33 - 16);
        for (u32 k = 0; k < 3; k++) write<u16>(speed + k * 2, read<u16>(speed + k * 2) - (read<s16>(matrix + 2 + k * 6) >> 8));
    };
    for (s32 i = 0; i < count; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            setBlended(lines + buffer * 800 + i * 20, 4, 80);
            library::setDrawMode(modes + buffer * 480 + i * 12, 0, 0, 0, 0);
        }
        begin(i);
        write<u16>(levels + i * 2, 0);
    }
    s32 strength = 256;
    runEffect([&] {
        if (actor.flags() & 0x80000000) return true;
        if (!(effectFlags() & 0x400)) strength -= 2;
        if (strength <= 0) return false;
        useView();
        library::screenDistance();
        const s32 buffer = frameBuffer();
        for (s32 i = 0; i < count && i <= strength >> 2; i++) {
            const u32 line = lines + buffer * 800 + i * 20, point = points + i * 8, speed = speeds + i * 8, level = levels + i * 2;
            if (read<s16>(level) <= 0) {
                begin(i);
                write<u16>(level, library::rand() % 128 + 128);
            }
            library::projectPoint(point, line + 8, rest, rest);
            for (u32 k = 0; k < 6; k += 2) write<u16>(point + k, read<u16>(point + k) + read<u16>(speed + k));
            write<u16>(speed + 2, read<u16>(speed + 2) - gravity);
            const s32 depth = library::projectPoint(point, line + 16, rest, rest);
            if (read<s16>(point + 2) < 0) setPoint(speed, 0, 0, 0);
            const u16 now = read<u16>(level) - 16;
            write<u16>(level, now);
            setCornerColour(line, 0, now, 0, 0);
            setCornerColour(line, 1, now >> 1, 0, 0);
            const s32 entry = (depth >> 2) + 12;
            library::addPrim(tableEntry(entry), line);
            library::addPrim(tableEntry(entry), modes + buffer * 480 + i * 12);
        }
        return true;
    });
}

void showSpurt(s32 how, u32 matrix) { show<12>(how, matrix); }

// Falls more slowly.
void showSpurtBroken(s32 how, u32 matrix) { show<11>(how, matrix); }

}  // namespace

PORT(0x80152484, showSpurt, showSpurtBroken)
