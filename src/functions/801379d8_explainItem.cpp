#include "projector.h"
#include "registry.h"

// 801379d8  void explainItem(const s16* state, const s16* chosen)
//
// Shows what is known about the thing that is chosen in the item menu (runItemMenu, 801354b4h). Runs next to that task (callInTask, 80184d00h), a frame at a time (80184f24h), as long as the halfword at 801c0f90h isn't zero, and does something when the state is 2 or more and bit 7 of the scene's word at +0ae8h is clear.
// A thing has a list of halfwords with a negative one at its end, each the number of a record of 24 bytes at 80192af4h: the step of a sequence to show, at +0, and where, x and y at +4 and +6, from the place of the second panel, the halfwords at 801c00b8h and 801c00bah. There is one player for each, of five (createPlayer, 8012c314h, with step 0 of the sequence whose address is in the word at 80192d04h),
// shown with setStep (8012c2e4h) and drawParts (8012c4f0h) in entry 8 of the ordering table. Number 19 is 20 instead as long as isMarked (80134994h) says no for 2, in the scene. The lists, by the row in use, the halfword at 801c0108h:
//   0      at 80192d18h for place 0, 80192d20h for 1 and 80192d28h for any other
//   1      by the item, at +7a4h of the scene: none for -1, at 80192d38h for 28 to 36 and for 39, which have pictures to look at, and 80192d30h for all others
//   other  by what is there, from the list whose address is in the word at 801c00bch: none for -1, else findItem's (80134874h)
// In that row 0, 1 and 2, the drugs, have a bar too, for how much there is: the word at +670h + 4 * number of the scene, of 200, times the width of the panel less 3, rounded toward zero. It is 3 high and starts 2 to the right and 30 down, and goes from black at the top to a colour, 4 bytes each at 8019393ch, at the bottom: a shaded quadrilateral at 801c13a0h, 36 bytes, 72 for each frame
// buffer, that blends, by adding, with the primitive for that at 801c1430h, in entry 7.
// At the end the players are given back (releaseBlock, 8012c260h).
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

constexpr u32 c_none = 0xffffffff;

// The list for what is chosen.
u32 listFor(s16 row, s16 place) {
    if (row == 0) return place == 0 ? 0x80192d18 : place == 1 ? 0x80192d20 : 0x80192d28;
    if (row == 1) {
        const s16 item = read<s16>(c_scene.address() + 0x7a4 + place * 2);
        if (item == -1) return c_none;
        return (item >= 28 && item < 37) || item == 39 ? 0x80192d38 : 0x80192d30;
    }
    const s16 other = read<s16>(read<u32>(0x801c00bc) + place * 2);
    return other == -1 ? c_none : findItem(other);
}

void showList(u32 list, const u32 (&players)[5]) {
    const u32 entry = drawnBuffer().table() + 32;
    const Ptr<u16> panel{0x801c00b8};
    for (s32 i = 0;; i++) {
        s16 number = read<s16>(list + i * 2);
        if (number < 0) break;
        if (number == 19 && !u16(isMarked(c_scene.address(), 2))) number = 20;
        const u32 record = 0x80192af4 + number * 24, player = players[i];
        setStep(Ptr<Player>(player), read<u16>(record));
        write<u16>(player + 8, read<u16>(record + 4) + panel[0]);
        write<u16>(player + 10, read<u16>(record + 6) + panel[1]);
        write<u32>(player, 1);
        drawParts(player, entry);
    }
}

template <s32 full>
void showAmount(s16 drug) {
    const u32 colour = 0x8019393c + drug * 4, entry = drawnBuffer().table() + 28;
    const u32 bar = 0x801c13a0 + frameBuffer() * 72, mode = 0x801c1430 + frameBuffer() * 12;
    const Ptr<u16> panel{0x801c00b8};
    const s32 width = (read<s16>(0x801929f4) - 3) * read<s32>(c_scene.address() + 0x670 + drug * 4) / full;
    setCorners(bar, 8, panel[0] + 2, panel[1] + 30, panel[0] + width + 2, panel[1] + 33);
    for (s32 i = 0; i < 4; i++) {
        for (s32 k = 0; k < 3; k++) write<u8>(bar + 4 + i * 8 + k, i < 2 ? 0 : u8(read<u8>(colour + k)));
    }
    library::addPrim(entry, bar);
    library::setDrawMode(mode, 0, 0, library::texturePage(0, 1, 0, 0), 0);
    library::addPrim(entry, mode);
}

template <s32 full>
void explain(Ptr<s16> state, Ptr<s16> chosen) {
    u32 players[5];
    for (u32& player : players) player = createPlayer(read<u32>(0x80192d04), 0, 0, 0);
    for (s32 i = 0; i < 2; i++) {
        for (s32 buffer = 0; buffer < 2; buffer++) {
            const u32 bar = 0x801c13a0 + i * 36 + buffer * 72;
            write<u8>(bar + 3, 8);
            write<u8>(bar + 7, 56);
            library::setShadeTexture(bar, 0);
            library::setSemiTrans(bar, 1);
        }
    }
    const Ref<s16> row{0x801c0108};
    do {
        if (*state >= 2 && !((*c_scene).flags() & 0x80)) {
            if (const u32 list = listFor(row, *chosen); list != c_none) showList(list, players);
            if (row == 2) {
                const s16 other = read<s16>(read<u32>(0x801c00bc) + *chosen * 2);
                if (other >= 0 && other < 3) showAmount<full>(other);
            }
        }
        library::nextCall();
    } while (read<s16>(0x801c0f90));
    for (const u32 player : players) releaseBlock(player, 0, 0, 0);
}

void explainItem(Ptr<s16> state, Ptr<s16> chosen) { explain<200>(state, chosen); }

// Has bars for 100.
void explainItemBroken(Ptr<s16> state, Ptr<s16> chosen) { explain<100>(state, chosen); }

}  // namespace

PORT(0x801379d8, explainItem, explainItemBroken)
