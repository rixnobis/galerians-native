#include "effects.h"
#include "registry.h"

// 80152ad0  void showFire(s32 time, const Actor* actor)
//
// An effect (see effects.h): an actor in flames, 31 of them, one at each of the first 31 points of the body (pointOfBody, 8014c58ch). It also waits while bit 31 of the actor's flags at +1858h is set.
// How strong it is starts at 0 and grows by 24 a frame up to 256. In that frame already, and from then on, the time given goes down by one, and when it is 0 or less the strength goes down by 8 a frame. At 0 or less it is over. With bit 10 of the word at +0ae8h of the scene set, neither changes.
// A flame is one of 8 pictures of 32 by 32 texels, four to a row from (0, 64) on in page 42, palette 32192, on a quadrilateral of 40 bytes. Three times out of four, by rand, the next picture follows, else it stays. At the start each has the number in the list of halfwords at 8019361ch, 4 bytes apart, less 1 and 0 to 2 by rand; as long as that is below zero the flame isn't there, and it goes up by one each frame.
// On the screen it is as large as this divided by its depth and times the screen's distance: 60 by 60, 30 to the left and 45 up. Its colour is grey, a quarter of the strength.
// Once it goes out there is something else: a number that starts at 0 and gets a tenth of what is missing to 256 each frame, as long as the strength is below 128. With n being 256 less twice as far as that is from 128, the flames are 60 + 160n/256 wide and 60 + 120n/256 high, 30 + 80n/256 to the left and 45 + 90n/256 up. And their grey is a quarter of the strength and half of what is missing to 256, or, below 128, half the strength.
// In that time there is also a ring in red around the place at +218h of the actor: 12 shaded quadrilaterals of 36 bytes, from half of that number to all of it, with the strength on the outer corners, 1 and 3, and a quarter of it on the others.
// Everything goes into the entry a quarter of the depth and 6 of the ordering table, but in the last part, below 128, the flames come forward from it, by up to 12: 18 less 12/128 of the strength. The ring goes where the last flame of the frame before went, or was, if its depth wasn't above 0. For it there is a drawing mode.
//
// Side effects: those. Returns nothing.
//
// No session had called it when this was written. Session 156 did.

using namespace game;

namespace {

template <s32 growth>
void show(s32 time, u32 base) {
    const Stack stack(3544);
    const u32 rings = stack.address(), flames = rings + 864, modes = rings + 3344, stages = rings + 3368, point = rings + 3432, onScreen = rings + 3440, rest = rings + 3448;
    const Actor actor{base};
    for (u32 b = 0; b < 2; b++) {
        for (u32 i = 0; i < 12; i++) setBlended(rings + b * 432 + i * 36, 8, 56);
        library::setDrawMode(modes + b * 12, 0, 0, 32, 0);
    }
    for (u32 i = 0; i < 31; i++) {
        for (u32 b = 0; b < 2; b++) {
            const u32 flame = flames + b * 1240 + i * 40;
            setBlended(flame, 9, 44);
            write<u16>(flame + 22, 42);
            write<u16>(flame + 14, 32192);
        }
        const s32 random = library::rand() % 3;
        write<u16>(stages + i * 2, read<u16>(0x8019361c + i * 4) - 1 + random);
    }
    enum { fading, burning, growing } phase = growing;
    s32 strength = 0, wide = 0, entry = 0;

    runEffect([&] {
        if (s32(u32(actor.flags())) < 0) return true;
        if (!(effectFlags() & 0x400)) {
            if (phase == growing) {
                strength += growth;
                if (strength >= 256) {
                    strength = 256;
                    phase = burning;
                }
            }
            if (phase == burning && --time <= 0) phase = fading;
            if (phase == fading) strength -= 8;
        }
        if (strength <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        const u32 buffer = frameBuffer();
        const auto x = [&] { return read<u16>(onScreen); };
        const auto y = [&] { return read<u16>(onScreen + 2); };
        const bool isLast = phase == fading && strength < 128;

        if (isLast) {
            wide += (256 - wide) / 10;
            setPoint(point, read<u16>(base + 0x218), read<u16>(base + 0x21c), read<u16>(base + 0x220));
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth > 0) {
                const u32 ring = rings + buffer * 432;
                const s32 outer = wide * distance, inner = outer / 2;
                for (s32 i = 0; i < 12; i++) {
                    const u32 quad = ring + i * 36, next = ring + (i + 1) % 12 * 36;
                    const s32 angle = i * 4096 / 12;
                    const u16 inX = x() + (inner * library::rsin(angle) >> 12) / depth;
                    write<u16>(next + 24, inX);
                    write<u16>(quad + 8, inX);
                    const u16 inY = y() + (inner * library::rcos(angle) >> 12) / depth;
                    write<u16>(next + 26, inY);
                    write<u16>(quad + 10, inY);
                    const u16 outX = x() + (outer * library::rsin(angle) >> 12) / depth;
                    write<u16>(next + 32, outX);
                    write<u16>(quad + 16, outX);
                    const u16 outY = y() + (outer * library::rcos(angle) >> 12) / depth;
                    write<u16>(next + 34, outY);
                    write<u16>(quad + 18, outY);
                    for (u32 k = 0; k < 4; k++) setCornerColour(quad, k, k & 1 ? strength : strength >> 2, 0, 0);
                    library::addPrim(tableEntry(entry), quad);
                }
                library::addPrim(tableEntry(entry), modes + buffer * 12);
            }
        }

        for (u32 i = 0; i < 31; i++) {
            const Ref<s16> stage{stages + i * 2};
            if (stage < 0) {
                write<u16>(stage.address(), stage + 1);
                continue;
            }
            pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(point));
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            entry = depth;
            if (depth > 0) {
                const u32 flame = flames + buffer * 1240 + i * 40;
                s32 left, up, width, height;
                u8 grey = strength >> 2;
                if (phase != fading) {
                    left = distance * 30 / depth;
                    up = distance * 45 / depth;
                    width = height = distance * 60 / depth;
                } else {
                    const s32 n = 256 - (wide < 128 ? 128 - wide : wide - 128) * 2;
                    left = (n * 80 / 256 + 30) * distance / depth;
                    up = (n * 90 / 256 + 45) * distance / depth;
                    width = (n * 160 / 256 + 60) * distance / depth;
                    height = (n * 120 / 256 + 60) * distance / depth;
                    grey += strength >= 128 ? (256 - strength) >> 1 : strength >> 1;
                }
                const s32 picture = stage;
                for (u32 k = 0; k < 4; k++) {
                    write<u16>(flame + 8 + k * 8, x() - left + (k & 1 ? width : 0));
                    write<u16>(flame + 10 + k * 8, y() - up + (k & 2 ? height : 0));
                    write<u8>(flame + 12 + k * 8, picture % 4 * 32 + (k & 1 ? 31 : 0));
                    write<u8>(flame + 13 + k * 8, picture / 4 * 32 + 64 + (k & 2 ? 31 : 0));
                }
                for (u32 k = 4; k < 7; k++) write<u8>(flame + k, grey);
                entry = (depth >> 2) + (isLast ? 18 - strength * 12 / 128 : 6);
                library::addPrim(tableEntry(entry), flame);
            }
            const s32 now = stage;
            write<u16>(stage.address(), (library::rand() % 4 > 0 ? now + 1 : now) % 8);
        }
        return true;
    });
}

void showFire(s32 time, u32 actor) { show<24>(time, actor); }

// Grows slower.
void showFireBroken(s32 time, u32 actor) { show<23>(time, actor); }

}  // namespace

PORT(0x80152ad0, showFire, showFireBroken)
