#include "ported.h"
#include "registry.h"

// 80130b50  s16 playActorSound3(const Actor* actor)
//
// playActorSound1 (80130a38h) for another of the four sounds of an actor.
// It is the word at +12 of the record this time.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

namespace {

s16 playActorSound3(Ptr<s16> actor) { return playActorSound(actor, 3); }
s16 playActorSound3Broken(Ptr<s16> actor) { return playActorSound(actor, 2); }

}  // namespace

PORT(0x80130b50, playActorSound3, playActorSound3Broken)
