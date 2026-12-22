#include "flames.h"
#include "registry.h"

// 80159700  void burstIntoFlames(const s16* room, Actor* actor)
//
// An effect (see effects.h) and an attack: an actor stands in flames, 31 of them (see flames.h), and then they fly off in all directions, fall to the floor and burn there. Whoever is where one comes down is hit. The first argument is a rectangle on the floor, x, z, width and height, which the flames don't leave. It also waits while bit 31 of the actor's flags at +1858h is set.
// At the start the halfwords at +1768h and +176ah of the actor are 1, and all four actors get a light (attach, 80144ff8h, with 8015950ch and no second one of it): in the records of that function, 801cafc0h + 128 * the actor's number + 16 * the slot, the counts are 0 and the place the one at +218h of the burning actor, and the halfword at 801cb1c0h + 16 * number + 2 * slot is its number.
// How bright the pieces of the room's picture are, exchangeSetting (801238fch) with 0, goes to the halfwords at 801cb200h and 801cb202h.
// There are three stages, and none of them goes on while bit 10 of the word at +0ae8h of the scene is set:
//   0   For 55 frames. The flames are at the points of the body (pointOfBody, 8014c58ch), and the room gets darker by one each frame (setPiecesColour, 801238b4h), with the halfword at 8019312eh at 0. In animation 88 this stands still. A hit of kind 0, 4 or 5 from afar, by bit 1 at +176eh, leads to stage 2: the flames all begin with their first picture and go out, and the room is as bright as before (setShade, 8012386ch).
//       When the time is over each flame stays where it is and gets a speed, by rand: -48 to 48 for x and z and 0 to 64 for y. The room becomes red, 127, the rest as dark as it is, and sound 8 is played, in key 60, at the actor's place (playNoteAt, 80130cfch, with 127, tone 0, from the bank at +1834h).
//   1   For 90 frames. The red is 127 and 64 by turns, and the sound comes twice more, at 85 in key 55 and at 75 in key 45. After that the room gets brighter again, by one each frame.
//   2   The flames stay at the body for 90 frames. Nothing comes of the time.
// Flying, a flame moves by its speed as long as it is within the rectangle and the actor has health; else it goes out. The speed loses 4 of y as long as that is above 0, and 2 from then on. Below the floor it is put on it, and stays there: y 0 means that it lies. When the time is over those that lie go out. Up to three times in every 20th frame sound 10 is played, key 45, at the flames with three numbers by rand.
// A flame that flies downwards and still burns hits the player in a square of 200 around the place at +218h of him: his halfword at +1770h is 2, the byte at +1758h 14, the one at +1772h the direction of what the word at 801eb548h points at, which is what distance (80145240h) left last, whatever that was for, and the ones at +1774h and +1776h the actor's number and animation. Then the flame goes out. One that lies does the same with 18 for 14.
// One that flies also sets actors 2 and 3 on fire: if the halfword at +1866h is 0, it counts one up, and if the one at +1768h is 0, 8015aa48h is started with the actor, by startCounted.
// Flames begin with a number below zero from the list of halfwords at 801937ach, 4 bytes apart, with 0 to 2 more by rand and 1 less, or, if the actor is in state 12 at that moment, the one at 80193828h as it is. It goes up by one a frame, also while the stages wait, and the flame is there from 0 on. From -20000 it wouldn't.
// How bright it is starts at 0, grows by one a frame up to 64, and shrinks by 1 to 3, by rand for each, once it goes out. In state 12 the later ones begin brighter, with 12 for each frame gone by, up to 64 or more.
// On the screen it is 60 by 60, 30 to the left and 45 up, times the screen's distance divided by the depth, and goes into the entry a quarter of the depth and 6.
// When all 31 are out in one frame it is over at once. At the end the room is as bright as before, the halfword at 8019312eh is 1, and those at +1768h and +176ah of the actor are 0.
//
// Side effects: those. Returns nothing.
//
// No session has called it.

using namespace game;

namespace {

constexpr u32 c_saved = 0x801cb200, c_red = 0x801cb202, c_drawsPieces = 0x8019312e;

template <s16 brightest>
void burn(u32 room, u32 base) {
    const Stack stack(3344);
    const u32 flames = stack.address(), points = flames + 2480, speeds = flames + 2728, stages = flames + 2976, lights = flames + 3040, fades = flames + 3104;
    const u32 bodyPoint = flames + 3176, onScreen = flames + 3184, rest = flames + 3216;
    const Actor actor{base}, player = c_actors[0];
    const auto isHeld = [] { return (effectFlags() & 0x400) != 0; };
    write<u16>(base + 0x1768, 1);
    write<u16>(base + 0x176a, 1);
    for (s32 i = 0; i < 4; i++) {
        const u32 lit = c_actors[i].base;
        const s16 slot = attach(lit, 0x8015950c, 1);
        if (slot < 0) continue;
        write<u16>(0x801cb1c0 + read<s16>(lit) * 16 + slot * 2, read<u16>(base));
        const u32 record = 0x801cafc0 + read<s16>(lit) * 128 + slot * 16;
        write<u32>(record + 12, 0);
        for (u32 k = 0; k < 12; k += 4) write<u32>(record + k, read<u32>(base + 0x218 + k));
    }
    bool wasFalling = false;
    for (u32 i = 0; i < 31; i++) {
        write<u16>(lights + i * 2, 0);
        write<u16>(fades + i * 2, library::rand() % 3 + 1);
        for (u32 b = 0; b < 2; b++) setFlame(flames + b * 1240 + i * 40);
        wasFalling = actor.state() == 12;
        if (wasFalling) {
            write<u16>(stages + i * 2, read<u16>(0x80193828 + i * 4));
        } else {
            const s32 random = library::rand() % 3;
            write<u16>(stages + i * 2, read<u16>(0x801937ac + i * 4) - 1 + random);
        }
    }
    s32 phase = 0;
    s16 time = 55, dark = 0, later = 0;
    const s16 saved = exchangeSetting(0);
    write<u16>(c_saved, saved);
    write<u16>(c_red, saved);
    const auto play = [&](u8 program, u8 key, s16 x, s16 z) { playNoteAt(Ptr<Bank>(read<u32>(base + 0x1834)), 0, program, key, -1, x, z, 127); };
    const auto playHere = [&](u8 key) { play(8, key, actor.position()[0] >> 12, actor.position()[2] >> 12); };
    const auto redden = [&](s16 red) {
        write<u16>(c_red, red);
        setPiecesColour(red, dark, dark);
    };
    struct Square {
        s16 x, z, width, height;
    };
    const auto isIn = [](const Square& s, u32 point) {
        const s16 x = read<s16>(point), z = read<s16>(point + 4);
        return s.x < x && x < s.x + s.width && s.z < z && z < s.z + s.height;
    };
    const auto around = [](const Actor& who) { return Square{s16(read<u16>(who.base + 0x218) - 100), s16(read<u16>(who.base + 0x220) - 100), 200, 200}; };
    const auto goOut = [&](u32 i) { write<u16>(lights + i * 2, read<u16>(lights + i * 2) & 0x7fff); };
    const auto hitPlayer = [&](u32 i, u8 kind) {
        goOut(i);
        write<u16>(player.base + 0x1770, 2);
        const u32 way = read<u32>(0x801eb548);
        write<u16>(player.base + 0x1772, library::ratan2(read<s32>(way), read<s32>(way + 8)));
        write<u8>(player.base + 0x1758, kind);
        write<u16>(player.base + 0x1774, read<u16>(base));
        write<u16>(player.base + 0x1776, read<u16>(base + 0x72));
    };

    runEffect([&] {
        if (s32(u32(actor.flags())) < 0) return true;
        const Square playersPlace = around(player), others[2] = {around(c_actors[2]), around(c_actors[3])};
        if (!isHeld()) {
            if (phase == 0 && time > 0) {
                const u8 kind = read<u8>(base + 0x1758);
                if (read<u16>(base + 0x176e) & 2 && (kind == 4 || kind == 5 || kind == 0)) {
                    for (u32 i = 0; i < 31; i++) {
                        write<u16>(stages + i * 2, 0);
                        pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(points + i * 8));
                        goOut(i);
                    }
                    phase = 2;
                    time = 90;
                    write<u16>(c_drawsPieces, 1);
                    setShade(read<s16>(c_saved));
                } else if (s16(actor.animation()) != 88) {
                    write<u16>(c_drawsPieces, 0);
                    time--;
                    dark = read<u16>(c_red) - 1;
                    write<u16>(c_red, dark);
                    setPiecesColour(dark, dark, dark);
                }
            } else if (phase == 0) {
                for (u32 i = 0; i < 31; i++) {
                    pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(points + i * 8));
                    const Ptr<u16> speed{speeds + i * 8};
                    speed[0] = library::rand() % 97 - 48;
                    speed[1] = library::rand() % 65;
                    speed[2] = library::rand() % 97 - 48;
                }
                phase = 1;
                time = 90;
                redden(127);
                playHere(60);
            } else if (phase == 1 && time > 0) {
                redden(time & 1 ? 127 : 64);
                if (time == 85) playHere(55);
                if (time == 75) playHere(45);
                time--;
            } else if (phase == 1) {
                if (dark < read<s16>(c_saved)) {
                    dark++;
                    setPiecesColour(dark, dark, dark);
                }
            } else if (time > 0) {
                time--;
            }
        }

        useView();
        const s32 distance = library::screenDistance();
        const u32 buffer = frameBuffer();
        s32 loud[3];
        for (s32& one : loud) one = library::rand() % 31;
        s32 sounds = 0, dead = 0;
        for (s32 i = 0; i < 31; i++) {
            const Ref<s16> stage{stages + i * 2};
            const Ref<u16> light{lights + i * 2};
            if (stage < 0) {
                if (stage == -20000) continue;
                write<u16>(stage.address(), stage + 1);
                if (stage == 0) write<u16>(light.address(), wasFalling ? later | 0x8000 : 0x8000);
                continue;
            }
            u32 at = points + i * 8;
            const Ptr<s16> point{at}, speed{speeds + i * 8};
            if (phase != 1) {
                at = bodyPoint;
                pointOfBody(Ptr<Actor>(base), i, Ptr<u16>(at));
            } else if (isHeld()) {
            } else if (point[1]) {
                const Square whole{read<s16>(room), read<s16>(room + 2), read<s16>(room + 4), read<s16>(room + 6)};
                if (isIn(whole, at) && read<s16>(base + 0x1824) > 0) {
                    for (u32 k = 0; k < 3; k++) point[k] = point[k] + speed[k];
                } else {
                    goOut(i);
                }
                if (sounds < 3 && time && time % 20 <= 0 && (i == loud[0] || i == loud[1] || i == loud[2])) {
                    sounds++;
                    play(10, 45, point[0], point[2]);
                }
                if (point[1] < 0) point[1] = 0;
                if (speed[1] > 0) {
                    speed[1] = speed[1] - 4;
                } else {
                    if (light & 0x8000) {
                        if (isIn(playersPlace, at)) hitPlayer(i, 14);
                        for (u32 j = 0; j < 2; j++) {
                            const u32 other = c_actors[2 + j].base;
                            if (read<s16>(other + 0x1866) || !isIn(others[j], at)) continue;
                            write<u16>(other + 0x1866, read<u16>(other + 0x1866) + 1);
                            if (!read<s16>(other + 0x1768)) startCounted(0x8015aa48, 0, other);
                            goOut(i);
                        }
                    }
                    speed[1] = speed[1] - 2;
                }
            } else if (!time) {
                goOut(i);
            } else if (light & 0x8000 && isIn(playersPlace, at)) {
                hitPlayer(i, 18);
            }

            const s32 depth = library::projectPoint(at, onScreen, rest, rest);
            if (depth > 0) {
                const u32 flame = flames + buffer * 1240 + i * 40;
                const s32 size = distance * 60 / depth;
                placeFlame(flame, onScreen, distance * 30 / depth, distance * 45 / depth, size, size, stage);
                const u16 now = light;
                u16 shown = now & 0x7fff;
                if (!isHeld()) {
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
                }
                for (u32 k = 4; k < 7; k++) write<u8>(flame + k, shown);
                library::addPrim(tableEntry((depth >> 2) + 6), flame);
            }
            write<u16>(stage.address(), nextPicture(stage));
        }
        if (wasFalling && later < 64 && !isHeld()) later += 12;
        return dead != 31;
    });
    setShade(read<s16>(c_saved));
    write<u16>(c_drawsPieces, 1);
    write<u16>(base + 0x176a, 0);
    write<u16>(base + 0x1768, 0);
}

void burstIntoFlames(u32 room, u32 actor) { burn<64>(room, actor); }

// They don't get as bright.
void burstIntoFlamesBroken(u32 room, u32 actor) { burn<60>(room, actor); }

}  // namespace

PORT(0x80159700, burstIntoFlames, burstIntoFlamesBroken)
