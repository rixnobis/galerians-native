#include "ported.h"
#include "registry.h"

// 80130970  s16 stopVoice0()
//
// Stops voice 0 with the library's SsUtKeyOffV and returns what that does.
//
// Side effects: what the library does.

using namespace game;

namespace {

}  // namespace

s16 game::stopVoice0() { return library::keyOffV(0); }

namespace {

// Stops another one.
s16 stopVoice0Broken() { return library::keyOffV(1); }

}  // namespace

PORT(0x80130970, stopVoice0, stopVoice0Broken)
