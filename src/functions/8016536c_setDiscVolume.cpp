#include "ported.h"
#include "registry.h"

// 8016536c  void setDiscVolume(u8 left, u8 right)
//
// Sets how loud what comes from the disc is, music and voices, from 0 to 127 for each side. First the sound chip is told to play the disc, as loud as it can, by the library's SsSetSerialAttr(0, 0, 1) and SsSetSerialVol(0, 127, 127). Then each side is multiplied with discSetting and divided by ten,
// toward zero. Of that only the low 8 bits count, and with bit 7 set among those it is 127.
// At last the drive is told, by CdMix with left for left, right for right and nothing across, but only when the word at 80193df8h isn't zero.
// In between the original makes the text "XaVolumeSet:" with the two numbers, on its stack, and hands it to 80165ee4h, which does nothing: left of a message. The port does neither.
// CdMix gets the address of its four bytes on the stack.
//
// 8012713c  s16 discSetting()
//
// Returns the signed halfword at 801afdf6h, the setting from 0 to 10.
//
// Side effects: in the sound chip and the drive. Returns nothing: $v0 is left as 0 or as what CdMix returns, and the callers don't look.

using namespace game;

namespace {

s16 discSetting() { return read<s16>(0x801afdf6); }

// Reads the high byte.
s16 discSettingBroken() { return read<s8>(0x801afdf7); }

template <s32 most>
void setBoth(u8 left, u8 right) {
    library::setSerialAttribute(0, 0, 1);
    library::setSerialVolume(0, 127, 127);
    const s32 setting = discSetting();
    const auto scaled = [&](u8 volume) -> u8 {
        const u8 result = volume * setting / most;
        return result & 0x80 ? 127 : result;
    };
    const u8 onLeft = scaled(left), onRight = scaled(right);
    if (!read<u32>(0x80193df8)) return;
    const Stack stack(4);
    const Ptr<u8> mix{stack.address()};
    mix[0] = onLeft;
    mix[1] = 0;
    mix[2] = onRight;
    mix[3] = 0;
    library::cdMix(stack.address());
}

}  // namespace

void game::setDiscVolume(u8 left, u8 right) { setBoth<10>(left, right); }

namespace {

// Takes the setting for one from 0 to 9.
void setDiscVolumeBroken(u8 left, u8 right) { setBoth<9>(left, right); }

}  // namespace

PORT(0x8012713c, discSetting, discSettingBroken)
PORT(0x8016536c, setDiscVolume, setDiscVolumeBroken)
