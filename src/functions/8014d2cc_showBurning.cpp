#include "effects.h"
#include "registry.h"

// 8014d2cc  void showBurning(u32 kind, Actor* actor)
//
// An effect (see effects.h): an actor in flames, up to 31 of them, one for each point pointOfBody (8014c58ch) knows, by its number, and what they light.
// At the beginning the halfword at +176ah of the actor becomes 1, and the count of the effects goes into the one at +1784h: when that isn't the same any more, because another of these has begun, this one goes out. burnLight (8014d09ch) is attached to all four actors (attach, 80144ff8h, once each), and for each that has room for it the number of this actor goes to 801caf60h, a halfword by its own number and the
// slot, and into its record of 16 bytes at 801cad60h, by the same two, the words at +218h, +21ch and +220h of this actor and a zero.
// A flame has a number for its picture. While it is negative it isn't there and one is added each frame. After it is drawn it gets the next one in three of four cases, by rand, modulo 8. The first ones come from a list of 31 words, whose lower halves are used, by the kind; for the first three rand takes 1 away, or adds 1, or does neither:
//   0  80193330h     1  801933ach     2  801932b4h     3  80193428h     4  801934a4h     5  80193520h, and for any other kind they are what is on the stack
// What is far below zero never comes. So the kinds are different parts of the body.
// The brightness starts at 0, goes up by 24 each frame to 256, then stays while the halfword at +1786h of the actor is above zero, after one is taken from it each frame, and then goes down by 8. As soon as that begins the halfword at +176ah is zero. When the brightness isn't above zero it is over. None of this goes on with bit 10 of the word at +0ae8h of the scene set, and nothing at all with the
// highest bit of the actor's flags.
// A flame is a square, 60 times the screen's distance divided by the depth of its point, with the point in the middle and three quarters down. The pictures are 32 by 32 texels, four in a row, from (0, 64) on in page 42 with palette 32192, and a quarter of the brightness is the colour. A textured quadrilateral that blends, 40 bytes, for each frame buffer, on its own stack, goes into the entry a
// quarter of that depth and 6 of the ordering table, when the depth is above zero.
// In the end the halfword at +176ah is zero, in any case.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 rises>
void show(u32 kind, u32 base) {
    enum { GOES_OUT, BURNS, BEGINS };
    const Ref<u16> isBurning{base + 0x176a};
    const Stack stack(2624);
    const u32 quads = stack.address(), pictures = quads + 2480, point = quads + 2544, onScreen = quads + 2552, rest = quads + 2560;
    const Actor actor{{base}};
    const s16 mine = read<u16>(0x80193250);
    write<u16>(isBurning.address(), 1);
    write<u16>(base + 0x1784, mine);
    for (s32 i = 0; i < 4; i++) {
        const u32 lit = (c_actors + i).address();
        const s16 slot = attach(lit, 0x8014d09c, 1);
        if (slot < 0) continue;
        const s32 number = read<s16>(lit);
        write<u16>(0x801caf60 + number * 16 + slot * 2, read<u16>(base));
        const u32 light = 0x801cad60 + number * 128 + slot * 16;
        write<u32>(light + 12, 0);
        for (u32 k = 0; k < 3; k++) write<u32>(light + k * 4, read<u32>(base + 0x218 + k * 4));
    }
    for (s32 i = 0; i < 31; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 quad = quads + buffer * 1240 + i * 40;
            setBlended(quad, 9, 44);
            write<u16>(quad + 22, 42);
            write<u16>(quad + 14, 32192);
        }
        const u32 lists[] = {0x80193330, 0x801933ac, 0x801932b4, 0x80193428, 0x801934a4, 0x80193520};
        if (kind >= 6) continue;
        const s32 some = kind < 3 ? library::rand() % 3 - 1 : 0;
        write<u16>(pictures + i * 2, read<u16>(lists[kind] + i * 4) + some);
    }
    s32 brightness = 0, step = BEGINS;
    const auto next = [&] {
        if (step == BEGINS) {
            brightness += rises;
            if (brightness < 256) return;
            brightness = 256;
            step = BURNS;
        }
        if (step == BURNS) {
            const s16 left = read<u16>(base + 0x1786) - 1;
            write<u16>(base + 0x1786, left);
            if (left > 0) return;
            step = GOES_OUT;
        }
        write<u16>(isBurning.address(), 0);
        brightness -= 8;
    };
    runEffect([&] {
        if (s32(actor.flags()) < 0) return true;
        if (!(effectFlags() & 0x400)) next();
        if (read<s16>(base + 0x1784) != mine) step = GOES_OUT;
        if (brightness <= 0) return false;
        useView();
        const s32 distance = library::screenDistance();
        for (s32 i = 0; i < 31; i++) {
            const Ref<s16> picture{pictures + i * 2};
            if (picture < 0) {
                write<u16>(picture.address(), picture + 1);
                continue;
            }
            pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(point));
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth > 0) {
                const u32 quad = quads + frameBuffer() * 1240 + i * 40;
                const s32 size = distance * 60 / depth;
                const u16 x = read<u16>(onScreen) - distance * 30 / depth, y = read<u16>(onScreen + 2) - distance * 45 / depth;
                setCorners(quad, 8, x, y, x + size, y + size);
                const u8 column = picture % 4 * 32, line = picture / 4 * 32 + 64;
                setTexels(quad, 8, column, line, column + 31, line + 31);
                for (s32 k = 4; k < 7; k++) write<u8>(quad + k, brightness >> 2);
                library::addPrim(tableEntry((depth >> 2) + 6), quad);
            }
            const s16 shown = picture;
            write<u16>(picture.address(), (library::rand() % 4 > 0 ? shown + 1 : shown) % 8);
        }
        return true;
    });
    write<u16>(isBurning.address(), 0);
}

void showBurning(u32 kind, u32 actor) { show<24>(kind, actor); }

// Begins more slowly.
void showBurningBroken(u32 kind, u32 actor) { show<20>(kind, actor); }

}  // namespace

PORT(0x8014d2cc, showBurning, showBurningBroken)
