#include "ported.h"
#include "registry.h"

// 801400ac  void loadActors()
//
// Loads what the actors of a room look like and how they move. First the player's animations (loadPlayersAnimations, 8012cb20h), and addBlock (8012ccach) with 68 of them and nobody for the owner.
// Then for each of the four actors, except those of kind -1, the halfword at +4, which aren't there: noteKind, loadActorsModel (8013a16ch), and when that returns something setUpModel (8013a208h) with the number of the actor, +0, and loadActorsAnimations (8012cb58h) and addBlock with 33.
// Each file is read to the address in the word at 80191318h and used from there. What the loading of the animations returns is the index for addBlock, which does nothing when it is -1, for the ones that are there already.
//
// 8014381c  void noteKind(Actor* actor)
//
// Sets the word at +84h of an actor to the address of the 8 bytes for its kind in the list at 80192ff4h.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 list>
void note(Ptr<Actor> pointer) { write<u32>((*pointer).base + 0x84, list + (*pointer).kind() * 8); }

void noteKind(Ptr<Actor> actor) { note<0x80192ff4>(actor); }
void noteKindBroken(Ptr<Actor> actor) { note<0x80192ffc>(actor); }

template <s16 count>
void load() {
    const Ref<u32> room{0x80191318};
    const s16 own = loadPlayersAnimations(room);
    addBlock(0, room, own, 68);
    for (s32 i = 0; i < 4; i++) {
        const Ptr<Actor> pointer = c_actors + i;
        const u32 actor = pointer.address();
        if ((*pointer).kind() == -1) continue;
        noteKind(pointer);
        if (loadActorsModel(actor, room)) setUpModel(actor, (*pointer).number(), room);
        const s16 index = loadActorsAnimations(actor, room);
        addBlock(actor, room, index, count);
    }
}

}  // namespace

void game::loadActors() { load<33>(); }

namespace {

// Leaves out the last.
void loadActorsBroken() { load<32>(); }

}  // namespace

PORT(0x8014381c, noteKind, noteKindBroken)
PORT(0x801400ac, loadActors, loadActorsBroken)
