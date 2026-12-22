#include "ported.h"
#include "registry.h"

// 801262a8  s32 checkEvents(Scene* scene, u32 cause)
//
// Looks for something in the room that goes off where the player is, for a cause as eventApplies (801265a4h) has them, and starts it. Something of the kind may still be going on, by bit 1 of the word at +3ch of the scene: then this is runPending (80126198h), and when isAllowed (80126200h) says so endEvent
// (80126134h) after it. The result is 0 if it doesn't, and else what endEvent happens to leave in $v0, which is that word at +3ch, with bit 1 cleared.
// Otherwise it goes through the events, as many as the halfword at +24h says, 16 bytes each, from the address at +30h on. By bits 8 to 11 of the word at +4 of an event the player has to be
//   none of them set: inside the box at the same place in the list at +34h, 10 bytes each: x, z, width and depth in halfwords from +2 on. Only when the halfword at 801af2a8h is zero
//   1, 2 or 4 in bits 8 to 10: within 200 to each side of actor 1, 2 or 3, by its place at +218h and +220h, cut to 16 bits. The halfword at 26h + 16 * that number of what the address at +2ch of the scene points at must not be -1, and without bit 11 actorEntry (80147b94h) for the number must not be above zero
//   anything else: nowhere
// The player is where the words at +17bch and +17c4h say. On the edge is outside.
// Then eventApplies has to say yes, and, except for causes with 1 in their low half, 80128e64h has to be zero. The first event startAction (8012604ch) starts then is the one: runPending, and 1 is the result. Without one it is 0.
// The halfword at +28h of the scene is the number of the last event whose place was right, or -1, written before startAction and at the end, and the one at +26h that of the last one startAction was called for, or -1.
//
// 80128e64  s16 menuState()
//
// Returns the signed halfword at 80191340h. The name is a guess.
//
// Side effects: those.

using namespace game;

namespace {

s16 menuState() { return read<s16>(0x80191340); }

// Reads the low byte.
s16 menuStateBroken() { return read<u8>(0x80191340); }

template <s32 reach>
s32 check(Ptr<Scene> pointer, u32 cause) {
    const Scene scene = *pointer;
    const Ref<u16> last(scene.base + 0x26), found(scene.base + 0x28);
    const s16 count = read<s16>(scene.base + 0x24);
    const u32 list = read<u32>(scene.base + 0x2c), boxes = read<u32>(scene.base + 0x34);
    write<u16>(scene.base + 0x28, 0xffff);
    if (scene.requests() & 2) {
        runPending(pointer);
        if (!isAllowed(pointer)) return 0;
        endEvent(pointer);
        return scene.requests();
    }
    const u32 events = read<u32>(scene.base + 0x30);
    write<u16>(scene.base + 0x26, 0xffff);
    const u32 player = c_actors.address();
    const auto inside = [&](s32 x, s32 z, s32 width, s32 depth) {
        const s32 atX = read<s32>(player + 0x17bc), atZ = read<s32>(player + 0x17c4);
        return x < atX && atX < x + width && z < atZ && atZ < z + depth;
    };
    s32 matched = -1;
    for (s32 i = 0; i < count; i++) {
        const Ptr<u32> event{events + i * 16};
        const u32 where = event[1];
        if (where & 0xf00) {
            s32 which;
            switch (where & 0x700) {
                case 0x100: which = 1; break;
                case 0x200: which = 2; break;
                case 0x400: which = 3; break;
                default: continue;
            }
            if (read<s16>(list + 0x26 + which * 16) == -1) continue;
            if (!(where & 0x800) && actorEntry(pointer, which) > 0) continue;
            const u32 actor = player + which * 6336;
            if (!inside(s16(read<u16>(actor + 0x218) - reach), s16(read<u16>(actor + 0x220) - reach), reach * 2, reach * 2)) continue;
        } else {
            if (read<s16>(0x801af2a8)) continue;
            const Ptr<s16> box{boxes + i * 10 + 2};
            if (!inside(box[0], box[1], box[2], box[3])) continue;
        }
        matched = i;
        if (!eventApplies(scene.base, event, cause)) continue;
        if (u16(cause) != 1 && menuState()) continue;
        write<u16>(scene.base + 0x28, matched);
        write<u16>(scene.base + 0x26, i);
        if (startAction(pointer, i, cause, cause)) {
            runPending(pointer);
            return 1;
        }
    }
    write<u16>(scene.base + 0x28, matched);
    return 0;
}

}  // namespace

s32 game::checkEvents(Ptr<Scene> scene, u32 cause) { return check<200>(scene, cause); }

namespace {

// Reaches less far.
s32 checkEventsBroken(Ptr<Scene> scene, u32 cause) { return check<180>(scene, cause); }

}  // namespace

PORT(0x80128e64, menuState, menuStateBroken)
PORT(0x801262a8, checkEvents, checkEventsBroken)
