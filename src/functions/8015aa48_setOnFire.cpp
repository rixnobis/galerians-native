#include "flames.h"
#include "registry.h"

// 8015aa48  void setOnFire(s32 how, Actor* actor)
//
// An effect (see effects.h): an actor is on fire, with 31 flames (see flames.h) at the points of the body (pointOfBody, 8014c58ch).
// When the halfword at +1768h of the actor isn't 0, it is already on fire, and this ends at once. The count of effects startCounted has raised isn't lowered then, which looks like a mistake. Otherwise that halfword and the one at +176ah become 1, and all four actors get a light (attach, 80144ff8h, with 8014d09ch and no second one of it): in its records, 16 bytes from 801cad60h + 128 * the actor's
// number + 16 * the slot on, the last word is 0 and the place the one at +218h of the one on fire, and the halfword at 801caf60h + 16 * number + 2 * slot is its number.
// The flames begin with a number below zero, that goes up by one a frame, and are there from 0 on: with 0 for the first argument the one in the list of words at 801938a4h, with 1 the halfword in the one at 80193828h, 4 bytes apart, less 1 and 0 to 2 by rand. A -20000 in the first list means that there is no such flame. For any other argument it isn't set at all; nobody is known to do that.
// How bright a flame is starts at 0 and grows by one a frame up to 64. It goes out, by 1 to 3 a frame, by rand for each, once 90 frames are over, or the halfword at +1786h of the actor is 0. While bit 10 of the word at +0ae8h of the scene is set the time stands still, but only that.
// On the screen it is 60 by 60, 30 to the left and 45 up, times the screen's distance divided by the depth, and goes into the entry a quarter of the depth and 6.
// When the time is over the actor's state becomes 36, the halfword at +176ah 0 and the one at +175eh 3, once.
// Unlike other effects this one doesn't wait: bit 7 of the word at +0ae8h of the scene, or bit 31 of the actor's flags at +1858h, is the end of it, and so is a frame in which all 31 are out. Then the halfwords at +1768h and +176ah become 0.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

template <s16 brightest>
void burn(s32 how, u32 base) {
    if (read<s16>(base + 0x1768)) return;
    const Stack stack(2776);
    const u32 flames = stack.address(), stages = flames + 2480, lights = flames + 2544, fades = flames + 2608;
    const u32 point = flames + 2672, onScreen = flames + 2680, rest = flames + 2688;
    const Actor actor{base};
    write<u16>(base + 0x1768, 1);
    write<u16>(base + 0x176a, 1);
    for (s32 i = 0; i < 4; i++) {
        const u32 lit = c_actors[i].base;
        const s16 slot = attach(lit, 0x8014d09c, 1);
        if (slot < 0) continue;
        write<u16>(0x801caf60 + read<s16>(lit) * 16 + slot * 2, read<u16>(base));
        const u32 record = 0x801cad60 + read<s16>(lit) * 128 + slot * 16;
        write<u32>(record + 12, 0);
        for (u32 k = 0; k < 12; k += 4) write<u32>(record + k, read<u32>(base + 0x218 + k));
    }
    for (u32 i = 0; i < 31; i++) {
        write<u16>(lights + i * 2, 0);
        write<u16>(fades + i * 2, library::rand() % 3 + 1);
        for (u32 b = 0; b < 2; b++) setFlame(flames + b * 1240 + i * 40);
        const u32 entry = (how == 0 ? 0x801938a4 : 0x80193828) + i * 4;
        if (how == 0 && read<s32>(entry) == -20000) {
            write<s16>(stages + i * 2, -20000);
        } else if (how == 0 || how == 1) {
            const s32 random = library::rand() % 3;
            write<u16>(stages + i * 2, read<u16>(entry) - 1 + random);
        }
    }
    s16 time = 90;
    bool isOver = false;
    const auto burnsOn = [&] { return read<s16>(base + 0x1786) != 0; };

    while (!(effectFlags() & 0x84) && s32(u32(actor.flags())) >= 0) {
        if (!(effectFlags() & 0x400)) {
            if (time > 0) {
                time--;
            } else if (!isOver) {
                isOver = true;
                actor.state() = 36;
                write<u16>(base + 0x176a, 0);
                write<u16>(base + 0x175e, 3);
            }
        }
        useView();
        const s32 distance = library::screenDistance();
        const u32 buffer = frameBuffer();
        s32 dead = 0;
        for (u32 i = 0; i < 31; i++) {
            const Ref<s16> stage{stages + i * 2};
            const Ref<u16> light{lights + i * 2};
            if (!burnsOn() || !time) write<u16>(light.address(), light & 0x7fff);
            if (stage == -20000) {
                dead++;
                continue;
            }
            if (stage < 0) {
                write<u16>(stage.address(), stage + 1);
                if (stage == 0) write<u16>(light.address(), burnsOn() ? 0x8000 : 0);
                continue;
            }
            pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(point));
            const s32 depth = library::projectPoint(point, onScreen, rest, rest);
            if (depth > 0) {
                const u32 flame = flames + buffer * 1240 + i * 40;
                const s32 size = distance * 60 / depth;
                placeFlame(flame, onScreen, distance * 30 / depth, distance * 45 / depth, size, size, stage);
                const u16 now = light;
                u16 shown = now & 0x7fff;
                if (now & 0x8000) {
                    if (shown < brightest) {
                        shown++;
                        write<u16>(light.address(), shown | 0x8000);
                    }
                } else {
                    const s16 less = now - read<u16>(fades + i * 2);
                    write<u16>(light.address(), less < 0 ? 0 : less);
                    dead += less < 0;
                }
                for (u32 k = 4; k < 7; k++) write<u8>(flame + k, shown);
                library::addPrim(tableEntry((depth >> 2) + 6), flame);
            }
            write<u16>(stage.address(), nextPicture(stage));
        }
        if (dead == 31) break;
        library::nextFrame();
    }
    endEffect();
    write<u16>(base + 0x176a, 0);
    write<u16>(base + 0x1768, 0);
}

void setOnFire(s32 how, u32 actor) { burn<64>(how, actor); }

// They don't get as bright.
void setOnFireBroken(s32 how, u32 actor) { burn<60>(how, actor); }

}  // namespace

PORT(0x8015aa48, setOnFire, setOnFireBroken)
