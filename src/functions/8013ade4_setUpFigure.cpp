#include "boot.h"
#include "registry.h"

// 8013ade4  s32 setUpFigure(Actor* actor, s16 place, const void* file)
//
// setUpModel (8013a208h) for the figure at 801c15f0h, which has 29 parts. The palette is one of the halfwords at 80192f10h by the place, and goes to the word at +68h of the actor. The file starts with where the parts are, three halfwords for each but the first (placeFigureParts, 8013ad60h). At 176 follows the texture, 256 by 256 with 16 colours, for x = 768 + 64 * place, y = 0 in video memory (uploadPage, 80165f0ch); the page goes to the halfword at +64h, and DrawSync(0).
// Behind its 8000h bytes are the colours, of which uploadColours (80128df8h) puts 256 there, although the shapes, for buildFigure (8013aeb0h), start after only 64.
//
// Side effects: those. Returns what buildFigure does.
//
// No session has called it.

using namespace game;

namespace {

template <s32 colours>
s32 setUp(u32 actor, s16 place, u32 file) {
    write<u32>(actor + 0x68, read<u16>(0x80192f10 + place * 2));
    placeFigureParts(actor, Ptr<s16>(file), 29);
    const u32 texture = file + 176, palette = texture + 0x8000;
    write<u16>(actor + 0x64, uploadPage(texture, 0, 0, s16(place * 64 + 768), 0, 256, 256));
    library::drawSync(0);
    uploadColours(read<u16>(actor + 0x68), 0, palette, colours);
    return buildFigure(actor, palette + 128, 29);
}

s32 setUpFigure(u32 actor, s16 place, u32 file) { return setUp<256>(actor, place, file); }

// Uploads the colours there are.
s32 setUpFigureBroken(u32 actor, s16 place, u32 file) { return setUp<64>(actor, place, file); }

}  // namespace

PORT(0x8013ade4, setUpFigure, setUpFigureBroken)
