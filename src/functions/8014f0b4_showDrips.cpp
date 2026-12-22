#include "effects.h"
#include "registry.h"

// 8014f0b4  void showDrips(s32 what, const s32* place)
//
// An effect (see effects.h): drops that come loose from something that moves, for a time, and fall to the floor. The two low bits of the first argument are the number of an actor, and the rest is for how many frames; three words that are looked at anew each time say where it is.
// It also waits while bit 31 of the actor's flags at +1858h is set, and while the screen is dark, by inputMode, the brightness at 801acc42h, below 9. The time only goes down while bit 10 of the word at +0ae8h of the scene isn't set. With the last one it is over at once, whatever is still falling. It starts a frame late.
// There are 32 drops, each a halfword for its brightness, 0 for none, a point and a speed, three halfwords each. For both frame buffers each has a shaded line that adds to what is behind it, 20 bytes, and a drawing mode of 12.
// In one frame out of 20, by rand, the first that is free starts with 240 at the place. Its speed is how far that moved in the frame before, less what of the way in this frame goes the same direction, by projectOnto (801504cch) with the vectors as they are, not of length one, so that is next to nothing.
// Then each is drawn from where it was, half as bright, to where it is after its speed, only red, into the entry a quarter of the depth of the new place and 6 of the ordering table, and not when that depth is 0 or less. The speed loses 8 of y each time. At the floor, y 0 or less, it stops, and loses 16 of its brightness each frame.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s32 loss>
void show(s32 what, u32 from) {
    const Stack stack(2744);
    const u32 lines = stack.address(), modes = lines + 1280, points = lines + 2048, speeds = lines + 2304, levels = lines + 2560;
    const Ptr<s32> last{lines + 2632}, step{lines + 2648}, along{lines + 2664}, place{from};
    const u32 rest = lines + 2680;
    const Actor actor = c_actors[what & 3];
    s32 time = what >> 2;
    s16 before[3];
    for (u32 k = 0; k < 3; k++) {
        before[k] = place[k];
        last[k] = 0;
    }
    for (u32 i = 0; i < 32; i++) {
        for (u32 buffer = 0; buffer < 2; buffer++) {
            setBlended(lines + buffer * 640 + i * 20, 4, 80);
            library::setDrawMode(modes + buffer * 384 + i * 12, 0, 0, 0, 0);
        }
        write<u16>(levels + i * 2, 0);
    }
    library::nextFrame();
    runEffect([&] {
        if (s32(u32(actor.flags())) < 0 || inputMode() < 9) return true;
        if (!(effectFlags() & 0x400)) time--;
        if (!time) return false;
        useView();
        for (u32 k = 0; k < 3; k++) step[k] = place[k] - before[k];
        projectOnto(last, step, along);
        for (u32 k = 0; k < 3; k++) last[k] = last[k] - along[k];
        if (library::rand() % 20 == 0) {
            for (u32 i = 0; i < 32; i++) {
                if (read<s16>(levels + i * 2)) continue;
                setPoint(points + i * 8, place[0], place[1], place[2]);
                setPoint(speeds + i * 8, last[0], last[1], last[2]);
                write<u16>(levels + i * 2, 240);
                break;
            }
        }
        for (u32 k = 0; k < 3; k++) {
            last[k] = s32(step[k]);
            before[k] = place[k];
        }
        for (u32 i = 0; i < 32; i++) {
            const Ref<s16> level{levels + i * 2};
            if (level <= 0) continue;
            const u32 line = lines + frameBuffer() * 640 + i * 20, mode = modes + frameBuffer() * 384 + i * 12;
            const Ptr<u16> point{points + i * 8}, speed{speeds + i * 8};
            library::projectPoint(point.address(), line + 16, rest, rest);
            for (u32 k = 0; k < 3; k++) point[k] = point[k] + speed[k];
            speed[1] = speed[1] - loss;
            const s32 depth = library::projectPoint(point.address(), line + 8, rest, rest);
            if (depth > 0) {
                setCornerColour(line, 0, level, 0, 0);
                setCornerColour(line, 1, level >> 1, 0, 0);
                const u32 entry = tableEntry((depth >> 2) + 6);
                library::addPrim(entry, line);
                library::addPrim(entry, mode);
            }
            if (s16(point[1]) <= 0) {
                write<u16>(level.address(), level - 16);
                setPoint(speed.address(), 0, 0, 0);
            }
        }
        return true;
    });
}

void showDrips(s32 what, u32 place) { show<8>(what, place); }

// They fall slower.
void showDripsBroken(s32 what, u32 place) { show<7>(what, place); }

}  // namespace

PORT(0x8014f0b4, showDrips, showDripsBroken)
