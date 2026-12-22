#include "ported.h"
#include "registry.h"

// 8012ab98  void drawOptions(Scene* scene, u32 hasRumble)
//
// Draws the screen with the options: what the buttons do, how loud it is, and whether the pad shakes. It is made of 54 pieces of 12 bytes at 8019148ch (see startPiece, 8012aad0h), whose players, at +8, are drawn with drawParts (8012c4f0h), if not said otherwise all in entry 2 of the ordering table.
//   28 to 30   the names of the three. The colour, at +0ch of the player, is 60, 60 and 60, but the chosen one, by the halfword at 80191794h, has the brightness in the word at 80191798h, and 30 and 40 more for green and blue, all as bytes. That word goes down by 16 every time, and starts again at 128 instead of going below zero
//   34 to 37   the numbers of the four configurations, of which only the one in use is drawn, the halfword at 801aff52h
//   31         the mark for the volume, at the x it has in the list plus 18 times the halfword at +0aeeh of the scene
//   32, 33     only when the second argument isn't zero: the first when the halfword at 801aff56h isn't zero, and else the second
//   38 to 53   what each of 16 buttons does, by the 16 halfwords for the configuration at 80191714h, 32 bytes each: setStep (8012c2e4h) with it, and nothing is drawn for a negative one
//   28 to 30   once more in this order, and then all from 27 down to 0 that have a player
// Drawing them in this order leaves the last ones behind the others. At the end queueDimming (8012c3b8h), for the same entry.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 brightest>
void drawAll(u32 scene, u32 hasRumble) {
    const auto place = [](s32 number) { return 0x8019148c + number * 12; };
    const auto player = [&](s32 number) { return read<u32>(place(number) + 8); };
    const auto entry = [] { return drawnBuffer().table() + 8; };
    const auto draw = [&](s32 number) { drawParts(player(number), entry()); };
    const auto colour = [&](s32 number, u8 red, u8 green, u8 blue) {
        write<u8>(player(number) + 12, red);
        write<u8>(player(number) + 13, green);
        write<u8>(player(number) + 14, blue);
    };
    const Ref<s32> light{0x80191798};
    write<s32>(light.address(), light - 16);
    if (light < 0) write<s32>(light.address(), brightest);
    for (s32 i = 28; i < 31; i++) colour(i, 60, 60, 60);
    const s16 chosen = read<s16>(0x80191794);
    if (chosen >= 0 && chosen < 3) colour(28 + chosen, light, light + 30, light + 40);
    const Ref<s16> configuration{0x801aff52};
    for (s32 i = 0; i < 4; i++) {
        if (configuration == i) draw(34 + i);
    }
    write<u16>(player(31) + 8, read<u16>(place(31)) + read<s16>(scene + 0xaee) * 18);
    draw(31);
    if (hasRumble) draw(read<u16>(0x801aff56) ? 32 : 33);
    for (s32 i = 0; i < 16; i++) {
        const s16 step = read<s16>(0x80191714 + configuration * 32 + i * 2);
        if (step < 0) continue;
        setStep(Ptr<Player>(player(38 + i)), step);
        draw(38 + i);
    }
    for (s32 i = 28; i < 31; i++) draw(i);
    for (s32 i = 27; i >= 0; i--) {
        if (player(i)) draw(i);
    }
    queueDimming(entry());
}

}  // namespace

void game::drawOptions(u32 scene, u32 hasRumble) { drawAll<128>(scene, hasRumble); }

namespace {

// Starts again a bit darker.
void drawOptionsBroken(u32 scene, u32 hasRumble) { drawAll<127>(scene, hasRumble); }

}  // namespace

PORT(0x8012ab98, drawOptions, drawOptionsBroken)
