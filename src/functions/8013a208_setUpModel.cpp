#include "ported.h"
#include "registry.h"

// 8013a208  void setUpModel(Actor* actor, s16 place, const void* file)
//
// Gets an actor's model ready from its file. The places are 0 to 3, one for each actor: a palette for each is in the four halfwords at 80192f10h, and the texture goes to x = 768 + 64 * place in video memory, y = 0.
// The file starts with the offsets of the parts, for setSkeleton (8013acf0h). At 92 follows the texture, 256 by 256 with 16 colours, uploaded with uploadPage (80165f0ch), blending mode 0, and DrawSync(0) after it. The page that gives goes to the halfword at +64h. Behind the 8000h bytes of that are the colours: uploadColours
// (80128df8h) puts 256 of them to the palette, the word at +68h, although the shapes, for buildPlayer (8013a2cch), start after only 64. So what is behind the first 64 in video memory is data of the shapes.
// This shows that buildPlayer isn't for the player alone.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <s32 colours>
void setUp(u32 actor, s16 place, u32 file) {
    write<u32>(actor + 0x68, read<u16>(0x80192f10 + place * 2));
    setSkeleton(actor, Ptr<s16>(file));
    const u32 texture = file + 92, palette = texture + 0x8000;
    write<u16>(actor + 0x64, uploadPage(texture, 0, 0, s16(place * 64 + 768), 0, 256, 256));
    library::drawSync(0);
    uploadColours(read<u16>(actor + 0x68), 0, palette, colours);
    buildPlayer(actor, palette + 128);
}

}  // namespace

void game::setUpModel(u32 actor, s16 place, u32 file) { setUp<256>(actor, place, file); }

namespace {

// Uploads the colours there are.
void setUpModelBroken(u32 actor, s16 place, u32 file) { setUp<64>(actor, place, file); }

}  // namespace

PORT(0x8013a208, setUpModel, setUpModelBroken)
