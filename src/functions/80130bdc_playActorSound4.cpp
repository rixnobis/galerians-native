#include "ported.h"
#include "registry.h"

// 80130bdc  s16 playActorSound4(const Actor* actor)
//
// playActorSound1 (80130a38h) for another of the four sounds of an actor.
// It is the word at +16 of the record this time.
//
// Side effects: those of the two.
//
// No session has called it.

using namespace game;

namespace {

s16 playActorSound4(Ptr<s16> actor) { return playActorSound(actor, 4); }
s16 playActorSound4Broken(Ptr<s16> actor) { return playActorSound(actor, 3); }

}  // namespace

PORT(0x80130bdc, playActorSound4, playActorSound4Broken)
