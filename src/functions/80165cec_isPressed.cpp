#include "ported.h"
#include "registry.h"

// 80165cec  u32 isPressed(u32 action, u32 buttons)
//
// Picks out of a word of pad buttons those that do something in the game, and returns them: zero when none is down. Buttons are in the usual
// order, a set bit for each one that is held.
// Actions 14 to 23 are the same whatever the configuration: any direction or face button, start, cross, triangle, up, down, left, right, cross, square.
// For actions 0 to 13 there is a list per controller configuration, whose number is what padConfiguration returns, 0 to 5. Configuration 5 has in
// addition action 24, select. Every other action or configuration gives zero; so do three actions, one of them twice over, that a configuration
// has no button for.
//
// 80127de0  s16 padConfiguration()
//
// Returns the signed halfword at 801afdf4h.
//
// Side effects: none in either.

using namespace game;

namespace {

enum : u16 {
    L2 = 0x0001, R2 = 0x0002, L1 = 0x0004, R1 = 0x0008, TRIANGLE_ = 0x0010, CIRCLE_ = 0x0020, CROSS = 0x0040, SQUARE = 0x0080,
    SELECT = 0x0100, START = 0x0800, UP = 0x1000, RIGHT = 0x2000, DOWN = 0x4000, LEFT = 0x8000,
    ANY = UP | RIGHT | DOWN | LEFT | TRIANGLE_ | CIRCLE_ | CROSS | SQUARE,
};

constexpr u16 c_fixed[10] = {ANY, START, CROSS, TRIANGLE_, UP, DOWN, LEFT, RIGHT, CROSS, SQUARE};

constexpr u16 c_configurations[6][14] = {
    {UP, DOWN, LEFT, RIGHT, 0, CROSS, SQUARE, SQUARE, TRIANGLE_, R1, L1, SELECT, START, 0},
    {UP, DOWN, LEFT, RIGHT, L2, SQUARE, CROSS, CROSS, TRIANGLE_, R1, L1, CIRCLE_, SELECT, R2},
    {UP, DOWN, LEFT, RIGHT, L1, CROSS, SQUARE, SQUARE, CIRCLE_, R1, L2, SELECT, START, R2},
    {TRIANGLE_, CROSS, SQUARE, CIRCLE_, R1, DOWN, RIGHT, RIGHT, UP, L1, R2, START, SELECT, L2},
    {UP, DOWN, LEFT, RIGHT, L2, CROSS, SQUARE, SQUARE, L1, R2, CIRCLE_, SELECT, START, R1},
    {UP, DOWN, LEFT, RIGHT, L2, SQUARE, CROSS, CROSS, TRIANGLE_, R1, L1, CIRCLE_, START, 0},
};

u32 pick(u32 action, u32 buttons, u32 configuration) {
    if (action >= 14 && action < 24) return buttons & c_fixed[action - 14];
    if (configuration >= 6) return 0;
    if (action < 14) return buttons & c_configurations[configuration][action];
    return configuration == 5 && action == 24 ? buttons & SELECT : 0;
}

}  // namespace

s16 game::padConfiguration() { return read<s16>(0x801afdf4); }
u32 game::isPressed(u32 action, u32 buttons) { return pick(action, buttons, padConfiguration()); }

namespace {

// Reads the byte below.
s16 padConfigurationBroken() { return read<s8>(0x801afdf5); }

// Has the first two configurations the other way round.
u32 isPressedBroken(u32 action, u32 buttons) {
    const u32 configuration = padConfiguration();
    return pick(action, buttons, configuration < 2 ? 1 - configuration : configuration);
}

}  // namespace

PORT(0x80127de0, padConfiguration, padConfigurationBroken)
PORT(0x80165cec, isPressed, isPressedBroken)
