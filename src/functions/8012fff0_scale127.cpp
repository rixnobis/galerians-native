#include "ported.h"
#include "registry.h"

// 8012fff0  u8 scale127(u8 a, u8 b)
//
// a * b / 127, rounded down, for values where 127 stands for one: volumes, by the look of it. A result over 255 is not
// capped, it loses its high bits, so it is only right for a * b under 32512. The original also turns a negative result into
// zero, which can't happen with unsigned inputs.
//
// Side effects: none.

using namespace game;

u8 game::scale127(u8 a, u8 b) { return u8(a * b / 127); }

namespace {

// Divides by 128.
u8 scale127Broken(u8 a, u8 b) { return u8(a * b / 128); }

}  // namespace

PORT(0x8012fff0, scale127, scale127Broken)
