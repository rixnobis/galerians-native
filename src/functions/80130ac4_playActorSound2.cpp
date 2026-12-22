#include "ported.h"
#include "registry.h"

// 80130ac4  s16 playActorSound2(const Actor* actor)
//
// playActorSound1 (80130a38h) for another of the four sounds of an actor.
// It is the word at +8 of the record this time.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

namespace {

s16 playActorSound2(Ptr<s16> actor) { return playActorSound(actor, 2); }
s16 playActorSound2Broken(Ptr<s16> actor) { return playActorSound(actor, 1); }

}  // namespace

PORT(0x80130ac4, playActorSound2, playActorSound2Broken)
