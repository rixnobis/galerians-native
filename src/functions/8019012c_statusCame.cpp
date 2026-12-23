#include "ported.h"
#include "registry.h"

// 8019012c  void statusCame()
//
// What is called when CdlNop, sent by askStatus (801900f0h) or modeWasRead (80190050h), is through: nextCommand (8018f9a4h), however it went.
//
// Side effects: those of that. Returns nothing.

using namespace game;

namespace {

void statusCame() { call(0x8018f9a4); }

// Asks again.
void statusCameBroken() { call(0x801900f0); }

}  // namespace

PORT(0x8019012c, statusCame, statusCameBroken)
