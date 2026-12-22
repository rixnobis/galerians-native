#include "registry.h"

// The functions of less than 8 instructions that no ported function had to bring along. Nothing calls most of them by name any more, or the ports have what they do in them.
//
// 8011c294  u32 fileIsThere(u32 given)
//   What the library calls when startLoading (8011c39ch) and loadMeanwhile (8011c2a4h) have their file: the word at 801acbb8h, which sceneState returns, becomes 0. Returns its argument.
// 8011c5ac  void forgetPair()
//   Zeroes the three halfwords from 80190df8h on. mainLoop (8011c82ch) has it with it.
// 8011c5c4  void setPair(u16 a, u16 b)
//   Puts two numbers into the halfwords at 80190df8h and 80190dfah, and 1 into the one behind them. What they are for isn't known, since nothing reads them.
// 8011c7fc  void endProgram()
//   The word at 80190e04h becomes 1, which ends mainLoop (8011c82ch).
// 8011c80c  void cutShort()
//   The word at 80190e08h becomes 1: a movie or a room was cut short. See playMovie (80133b8ch) and runPlay (80126cf0h).
// 8011c81c  u32 wasCutShort()
//   Returns the word at 80190e08h, which cutShort sets.
// 8011e83c  u32 listedThing(s32 which)
//   Returns the first word of one of the things from 80190ed4h on, by its number, 16 bytes each.
// 8012161c  void useUsualReach()
//   The word at 80191264h becomes 2000.
// 8012162c  void setReach(u32 reach)
//   Sets the word at 80191264h.
// 801239b4  void setMark()
//   The halfword at 801adc8ah becomes 1.
// 801239c4  void clearMark()
//   The halfword at 801adc8ah becomes 0.
// 801239dc  void clearOtherMark()
//   The halfword at 801adc80h becomes 0.
// 801266ec  s16 zoneToLoad()
//   Returns the signed halfword at 801af2b0h, the zone runPlay (80126cf0h) loads.
// 80127df0  void setPadConfiguration(u16 number)
//   Sets the halfword at 801afdf4h, which padConfiguration returns.
// 80128e44  s32 returnZero1()
//   Returns 0.
// 80129b84  void sayInScene(u32 text)
//   Asks for a text in the scene at 801af308h: its number goes to the word at +44h, and bit 2 of the one at +40h is set.
// 8012b428  void endLoadingPictures()
//   The word at 8019179ch becomes 0, which ends the small pictures that are shown while a room is loaded, see runPlay (80126cf0h).
// 8012e974  void setWordBySecond(u32, u32 value)
//   The word at 801bf7c4h becomes the second argument. The first isn't used.
// 801435a8  s32 returnZero2()
//   Returns 0.
// 80144140  void setTarget(u32 actor, u16 value)
//   Sets the halfword at +1826h of an actor.
// 80146a5c  void setWordInThing(u32 thing, u32 value)
//   Sets the word at +0a14h of what is at the address.
// 80147138  void setWordForAll(u32 value)
//   Sets the word at 801cad3ch.
// 80149510  void addBits(u32 actor, u16 bits)
//   Sets bits in the halfword at +1782h of an actor.
// 80149524  s32 toggleShadows()
//   The byte at 8019322eh becomes 1 when it was 0, and otherwise 0. Returns what it is now.
// 80162378  void forgetMap()
//   Zeroes the words at 80193998h, 8019399ch and 801939a0h. See runPlay (80126cf0h).
//
// Side effects: those. The ones that return nothing leave the 1 they write, or an address, in $v0.

using namespace guest;

namespace {

template <s32 what>
u32 fileIsThereOr(u32 given) {
    write<u32>(0x801acbb8, what);
    return given;
}

u32 fileIsThere(u32 given) { return fileIsThereOr<0>(given); }
u32 fileIsThereBroken(u32 given) { return fileIsThereOr<1>(given); }

template <s32 what>
void forgetPairOr() {
    for (u32 i = 0; i < what; i++) write<u16>(0x80190df8 + i * 2, 0);
}

void forgetPair() { forgetPairOr<3>(); }
void forgetPairBroken() { forgetPairOr<2>(); }

template <s32 what>
void setPairOr(u16 a, u16 b) {
    write<u16>(0x80190df8, a);
    write<u16>(0x80190dfa, b);
    write<u16>(0x80190dfc, what);
}

void setPair(u16 a, u16 b) { setPairOr<1>(a, b); }
void setPairBroken(u16 a, u16 b) { setPairOr<2>(a, b); }

template <s32 what>
void endProgramOr() {
    write<u32>(0x80190e04, what);
}

void endProgram() { endProgramOr<1>(); }
void endProgramBroken() { endProgramOr<2>(); }

template <s32 what>
void cutShortOr() {
    write<u32>(0x80190e08, what);
}

void cutShort() { cutShortOr<1>(); }
void cutShortBroken() { cutShortOr<2>(); }

template <s32 what>
u32 wasCutShortOr() {
    return read<u32>(0x80190e08) + what;
}

u32 wasCutShort() { return wasCutShortOr<0>(); }
u32 wasCutShortBroken() { return wasCutShortOr<1>(); }

template <s32 what>
u32 listedThingOr(s32 which) {
    return read<u32>(0x80190ed4 + (which + what) * 16);
}

u32 listedThing(s32 which) { return listedThingOr<0>(which); }
u32 listedThingBroken(s32 which) { return listedThingOr<1>(which); }

template <s32 what>
void useUsualReachOr() {
    write<u32>(0x80191264, what);
}

void useUsualReach() { useUsualReachOr<2000>(); }
void useUsualReachBroken() { useUsualReachOr<1999>(); }

template <s32 what>
void setReachOr(u32 reach) {
    write<u32>(0x80191264, reach + what);
}

void setReach(u32 reach) { setReachOr<0>(reach); }
void setReachBroken(u32 reach) { setReachOr<1>(reach); }

template <s32 what>
void setMarkOr() {
    write<u16>(0x801adc8a, what);
}

void setMark() { setMarkOr<1>(); }
void setMarkBroken() { setMarkOr<2>(); }

template <s32 what>
void clearMarkOr() {
    write<u16>(0x801adc8a, what);
}

void clearMark() { clearMarkOr<0>(); }
void clearMarkBroken() { clearMarkOr<2>(); }

template <s32 what>
void clearOtherMarkOr() {
    write<u16>(0x801adc80, what);
}

void clearOtherMark() { clearOtherMarkOr<0>(); }
void clearOtherMarkBroken() { clearOtherMarkOr<2>(); }

template <s32 what>
s16 zoneToLoadOr() {
    return read<s16>(0x801af2b0) + what;
}

s16 zoneToLoad() { return zoneToLoadOr<0>(); }
s16 zoneToLoadBroken() { return zoneToLoadOr<1>(); }

template <s32 what>
void setPadConfigurationOr(u16 number) {
    write<u16>(0x801afdf4, number + what);
}

void setPadConfiguration(u16 number) { setPadConfigurationOr<0>(number); }
void setPadConfigurationBroken(u16 number) { setPadConfigurationOr<1>(number); }

template <s32 what>
s32 returnZero1Or() {
    return what;
}

s32 returnZero1() { return returnZero1Or<0>(); }
s32 returnZero1Broken() { return returnZero1Or<1>(); }

template <s32 what>
void sayInSceneOr(u32 text) {
    write<u32>(0x801af34c, text);
    write<u32>(0x801af348, read<u32>(0x801af348) | what);
}

void sayInScene(u32 text) { sayInSceneOr<4>(text); }
void sayInSceneBroken(u32 text) { sayInSceneOr<8>(text); }

template <s32 what>
void endLoadingPicturesOr() {
    write<u32>(0x8019179c, what);
}

void endLoadingPictures() { endLoadingPicturesOr<0>(); }
void endLoadingPicturesBroken() { endLoadingPicturesOr<2>(); }

template <s32 what>
void setWordBySecondOr(u32, u32 value) {
    write<u32>(0x801bf7c4, value + what);
}

void setWordBySecond(u32 unused, u32 value) { setWordBySecondOr<0>(unused, value); }
void setWordBySecondBroken(u32 unused, u32 value) { setWordBySecondOr<1>(unused, value); }

template <s32 what>
s32 returnZero2Or() {
    return what;
}

s32 returnZero2() { return returnZero2Or<0>(); }
s32 returnZero2Broken() { return returnZero2Or<1>(); }

template <s32 what>
void setTargetOr(u32 actor, u16 value) {
    write<u16>(actor + 0x1826, value + what);
}

void setTarget(u32 actor, u16 value) { setTargetOr<0>(actor, value); }
void setTargetBroken(u32 actor, u16 value) { setTargetOr<1>(actor, value); }

template <s32 what>
void setWordInThingOr(u32 thing, u32 value) {
    write<u32>(thing + 0xa14, value + what);
}

void setWordInThing(u32 thing, u32 value) { setWordInThingOr<0>(thing, value); }
void setWordInThingBroken(u32 thing, u32 value) { setWordInThingOr<1>(thing, value); }

template <s32 what>
void setWordForAllOr(u32 value) {
    write<u32>(0x801cad3c, value + what);
}

void setWordForAll(u32 value) { setWordForAllOr<0>(value); }
void setWordForAllBroken(u32 value) { setWordForAllOr<1>(value); }

template <s32 what>
void addBitsOr(u32 actor, u16 bits) {
    write<u16>(actor + 0x1782, (read<u16>(actor + 0x1782) | bits) + what);
}

void addBits(u32 actor, u16 bits) { addBitsOr<0>(actor, bits); }
void addBitsBroken(u32 actor, u16 bits) { addBitsOr<1>(actor, bits); }

template <s32 what>
s32 toggleShadowsOr() {
    write<u8>(0x8019322e, read<u8>(0x8019322e) == what);
    return read<u8>(0x8019322e);
}

s32 toggleShadows() { return toggleShadowsOr<0>(); }
s32 toggleShadowsBroken() { return toggleShadowsOr<1>(); }

template <s32 what>
void forgetMapOr() {
    for (u32 i = 0; i < what; i++) write<u32>(0x80193998 + i * 4, 0);
}

void forgetMap() { forgetMapOr<3>(); }
void forgetMapBroken() { forgetMapOr<2>(); }

}  // namespace

PORT(0x8011c294, fileIsThere, fileIsThereBroken)
PORT(0x8011c5ac, forgetPair, forgetPairBroken)
PORT(0x8011c5c4, setPair, setPairBroken)
PORT(0x8011c7fc, endProgram, endProgramBroken)
PORT(0x8011c80c, cutShort, cutShortBroken)
PORT(0x8011c81c, wasCutShort, wasCutShortBroken)
PORT(0x8011e83c, listedThing, listedThingBroken)
PORT(0x8012161c, useUsualReach, useUsualReachBroken)
PORT(0x8012162c, setReach, setReachBroken)
PORT(0x801239b4, setMark, setMarkBroken)
PORT(0x801239c4, clearMark, clearMarkBroken)
PORT(0x801239dc, clearOtherMark, clearOtherMarkBroken)
PORT(0x801266ec, zoneToLoad, zoneToLoadBroken)
PORT(0x80127df0, setPadConfiguration, setPadConfigurationBroken)
PORT(0x80128e44, returnZero1, returnZero1Broken)
PORT(0x80129b84, sayInScene, sayInSceneBroken)
PORT(0x8012b428, endLoadingPictures, endLoadingPicturesBroken)
PORT(0x8012e974, setWordBySecond, setWordBySecondBroken)
PORT(0x801435a8, returnZero2, returnZero2Broken)
PORT(0x80144140, setTarget, setTargetBroken)
PORT(0x80146a5c, setWordInThing, setWordInThingBroken)
PORT(0x80147138, setWordForAll, setWordForAllBroken)
PORT(0x80149510, addBits, addBitsBroken)
PORT(0x80149524, toggleShadows, toggleShadowsBroken)
PORT(0x80162378, forgetMap, forgetMapBroken)
