#include "ported.h"
#include "registry.h"

// 8013c960  void layOutActor(Actor* actor)
//
// Works out the matrix of every part of an actor, on the library's stack of matrices, which is as before at the end, and moves the actor by what its animation says. Two halves.
//
// Where the whole actor is. The matrix starts as the one that changes nothing, gets a place, the heading at +1814h around y, and the scale, in percent, the signed halfword at +6 behind the address at +84h, for all three ways. By the flags at +1858h, the first that fits:
//   bit 17: the place is that of the body as last drawn, the words at +218h, +21ch and +220h, and that is all
//   kind 38: like the last one below; what is done for it before that is thrown away
//   bit 8 not set: the place is the actor's, +17c8h to +17d0h, 4096ths rounded toward zero, and the heading goes through wrapAngle (8012cf4ch). Then the body's own offset is added: with bit 18 only its height, +17d8h, and the bit is cleared; with bit 9 (+17e0h, +17d8h, +17e8h); and otherwise the offset itself, +17d4h to +17dch.
//       In that last case, when the place that comes out is blocked (80121580h), and bit 20 isn't set, bit 9 is set, and what is added now is (+17e0h, 0, +17e8h) less the offset, so that the body doesn't go there. Those two are zeroed before that when the current frame, at the address at +7ch, is one of the first two of the animation, which starts at the address at +78h, 100 bytes each
//   bit 8 set, which it isn't any more then: the animation moves the actor. The offset, less the one at +17e0h and +17e8h unless the frame is one of the first two, is turned and scaled (ApplyMatrixLV with the top matrix; y is whatever was on the stack, which for a turn around y has no part in x and z) and added to the actor's place.
//       With bit 20 not set, keepOut (801211a8h) may correct that, and if it does the place is what it says, in whole units. Then animations 77 to 79 also turn the actor along the wall, if neither action 2 nor 3 is held (isPressed, 80165cech, with +181ch): if it still got somewhere, and the direction of that is within 1024 of the heading, by an eighth of the difference. The difference has 4096 added when it is below -2048 but when it is above 2048 it is 4096 less it, which has the wrong sign.
//       The matrix is then the actor's place, heading, scale, and the height of the offset
//
// The parts, with placePart (801457e4h), each going on from the matrix before: 1, 2 and 3 up from the body, 4 to 6 and 7 to 9 from where 2 left it, 10 to 12 and 13 to 15 from where 1 did; so probably a trunk with a head, two arms and two legs. Parts from 16 on are extra ones only some kinds have, each at its place in that order:
//   behind 1: 16 for kinds 1 and 2         behind 2: 16 for 8, 9, 22 and 24
//   behind 3: 16 for 0, 6, 23, 28, 36, 37 and 38; 16 and 17 for 7, 26, 27 and 34; 17 and 18 for 8, 22 and 24; 18 for 9
//   behind 4: 17 for 9                     behind 6: 16 for 14, 19 and 25; 18 for 34; and 17 for 0 and 36 if the halfword at +13aah isn't zero
//   behind 7: 19 for 25                    behind 9: 17 and 18 for 14; 17 for 2; and 17 for 38 if that halfword isn't zero
// Kind 35 only has 1 to 7, one behind the other. When the halfword at +139ah isn't zero 4 to 6 are done otherwise: with 1 by 8013c3f4h, and it becomes 2, with 2 by 8013c620h, and then 5 and 6; and the same for 7 to 9 with the one at +13a0h. For kind 33 the one at +13a6h does that with all of the parts, by 8013c14ch and 8013c238h.
// No session has called those four; they stay in the guest.
//
// Side effects: those, in the GTE as well. Returns nothing.

using namespace game;

namespace {

class Body {
  public:
    explicit Body(u32 pointer, s32 last) : m_actor(pointer), m_last(last) {}

    void run() {
        library::pushMatrix();
        placeBody();
        placeParts();
        library::popMatrix();
    }

  private:
    enum : u32 { MOVES = 0x100, HELD_BACK = 0x200, STILL = 0x20000, ONLY_HEIGHT = 0x40000, PASSES = 0x100000 };

    template <typename T>
    Ref<T> at(u32 offset) const { return Ref<T>(m_actor + offset); }
    Ref<u32> flags() const { return at<u32>(0x1858); }
    s16 kind() const { return at<s16>(4); }
    template <typename... Kinds>
    bool isKind(Kinds... kinds) const { return ((kind() == kinds) || ...); }

    void scale() const {
        const s32 percent = read<s16>(at<u32>(0x84) + 6);
        library::scaleMatrix(percent, percent, percent);
    }
    void toPlace() const {
        library::loadMatrix(0);
        library::moveMatrix(at<s32>(0x17c8) / 4096, at<s32>(0x17cc) / 4096, at<s32>(0x17d0) / 4096);
    }
    void toHeight() const { library::moveMatrix(0, at<s32>(0x17d8), 0); }
    s32 frameNumber() const { return s32((at<u32>(0x7c) - at<u32>(0x78)) * 0xc28f5c29) >> 2; }

    void placeBody() const {
        if (flags() & STILL) {
            library::loadMatrix(0);
            library::moveMatrix(at<s32>(0x218), at<s32>(0x21c), at<s32>(0x220));
            library::turnMatrixAround(at<s16>(0x1814), 'y');
            scale();
            return;
        }
        if (kind() != 38) {
            if (!(flags() & MOVES)) {
                stay();
                return;
            }
            move();
        }
        toPlace();
        library::turnMatrixAround(at<s16>(0x1814), 'y');
        scale();
        toHeight();
    }

    void stay() const {
        auto offsetX = at<s32>(0x17d4), height = at<s32>(0x17d8), offsetZ = at<s32>(0x17dc), backX = at<s32>(0x17e0), backZ = at<s32>(0x17e8);
        toPlace();
        library::turnMatrixAround(wrapAngle(at<s16>(0x1814)), 'y');
        scale();
        if (flags() & ONLY_HEIGHT) {
            flags() &= ~ONLY_HEIGHT;
            toHeight();
        } else if (flags() & HELD_BACK) {
            library::moveMatrix(backX, height, backZ);
        } else {
            library::moveMatrix(offsetX, height, offsetZ);
            const Stack stack(32);
            library::copyMatrix(stack.address());
            if (!blocked(read<s32>(stack.address() + 20), read<s32>(stack.address() + 28)) || flags() & PASSES) return;
            flags() |= HELD_BACK;
            if (frameNumber() < 2) {
                backX = 0;
                backZ = 0;
            }
            library::moveMatrix(backX - offsetX, 0, backZ - offsetZ);
        }
    }

    void move() const {
        flags() &= ~MOVES;
        library::loadMatrix(0);
        scale();
        library::turnMatrixAround(at<s16>(0x1814), 'y');
        const u32 frame = at<u32>(0x7c), first = at<u32>(0x78);
        s32 x = at<s32>(0x17d4), z = at<s32>(0x17dc);
        if (frame != first && frame != first + 100) {
            x -= at<s32>(0x17e0);
            z -= at<s32>(0x17e8);
        }
        const Stack stack(32);
        const Ptr<s32> offset{stack.address()}, turned{stack.address() + 16};
        offset[0] = x << 12;
        offset[1] = 0;
        offset[2] = z << 12;
        library::applyMatrix(read<u32>(0x801eb560), offset.address(), turned.address());
        const Ref<s32> placeX = at<s32>(0x17c8), placeZ = at<s32>(0x17d0);
        const s32 fromX = placeX, fromZ = placeZ;
        at<s32>(0x17c8) = fromX + turned[0];
        at<s32>(0x17d0) = fromZ + turned[2];
        if (flags() & PASSES) return;
        const Ptr<s32> toX{stack.address()}, toZ{stack.address() + 4};
        *toX = placeX >> 12;
        *toZ = placeZ >> 12;
        if (!keepOut(fromX >> 12, fromZ >> 12, toX, toZ)) return;
        turnAlong(fromX, fromZ, *toX, *toZ);
        at<s32>(0x17c8) = *toX << 12;
        at<s32>(0x17d0) = *toZ << 12;
    }

    void turnAlong(s32 fromX, s32 fromZ, s32 toX, s32 toZ) const {
        const auto held = [&](u32 action) { return isPressed(action, at<u16>(0x181c)) & 0xffff; };
        const u16 animation = at<u16>(0x72);
        if (animation < 77 || animation > 79 || held(2) || held(3)) return;
        if (fromX >> 12 == toX && fromZ >> 12 == toZ) return;
        const s32 direction = library::ratan2((toX << 12) - fromX, (toZ << 12) - fromZ) & 0xfff;
        const s32 heading = at<s16>(0x1814);
        const s32 difference = direction - at<u16>(0x1814);
        const s32 wrapped = wrapAngle(difference);
        if ((wrapped < 0 ? -wrapped : wrapped) > 1024) return;
        s16 turn = difference;
        if (s16(difference) < 0) {
            if (direction < heading - 2048) turn = difference + 4096;
        } else if (direction > heading + 2048) {
            turn = 4096 - difference;
        }
        at<u16>(0x1814) = at<u16>(0x1814) + turn / 8;
    }

    void put(s32 part) const {
        if (part <= m_last || part > 15) placePart(m_actor, m_actor + 0x88 + part * 244);
    }
    void put(s32 from, s32 to) const {
        for (s32 i = from; i <= to; i++) put(i);
    }

    // The three parts from the first on by other means. Says whether that was so.
    bool limbOtherwise(s32 first, u32 stage) const {
        const s16 now = at<s16>(stage);
        if (now == 1) {
            call(0x8013c3f4, m_actor, first);
            at<u16>(stage) = at<u16>(stage) + 1;
        } else if (now == 2) {
            call(0x8013c620, m_actor, first);
            put(first + 1, first + 2);
        }
        return now != 0;
    }

    void placeParts() const {
        if (isKind(35)) {
            put(1, 7);
            return;
        }
        if (isKind(33) && at<s16>(0x13a6)) {
            if (at<s16>(0x13a6) == 1) {
                call(0x8013c14c, m_actor);
                at<u16>(0x13a6) = 2;
            } else if (at<s16>(0x13a6) == 2) {
                call(0x8013c238, m_actor);
            }
            return;
        }
        const bool hasMore = at<s16>(0x13aa);
        put(1);
        if (isKind(1, 2)) put(16);
        library::pushMatrix();
        put(2);
        if (isKind(8, 9, 22, 24)) put(16);
        library::pushMatrix();
        put(3);
        if (isKind(0, 6, 23, 28, 36, 37, 38)) put(16);
        if (isKind(7, 26, 27, 34)) put(16, 17);
        if (isKind(8, 22, 24)) put(17, 18);
        if (isKind(9)) put(18);
        library::popMatrix();

        library::pushMatrix();
        if (!limbOtherwise(4, 0x139a)) {
            put(4);
            if (isKind(9)) put(17);
            put(5, 6);
            if (isKind(14, 19, 25)) put(16);
            if (isKind(34)) put(18);
            if (hasMore && isKind(0, 36)) put(17);
        }
        library::popMatrix();

        library::pushMatrix();
        if (!limbOtherwise(7, 0x13a0)) {
            put(7);
            if (isKind(25)) put(19);
            put(8, 9);
            if (isKind(14)) put(17, 18);
            if (isKind(2)) put(17);
            if (hasMore && isKind(38)) put(17);
        }
        library::popMatrix();
        library::popMatrix();

        for (s32 leg = 10; leg <= 13; leg += 3) {
            library::pushMatrix();
            put(leg, leg + 2);
            library::popMatrix();
        }
    }

    u32 m_actor;
    s32 m_last;
};

}  // namespace

void game::layOutActor(u32 actor) { Body(actor, 15).run(); }

namespace {

// Forgets the last part of the second leg.
void layOutActorBroken(u32 actor) { Body(actor, 14).run(); }

}  // namespace

PORT(0x8013c960, layOutActor, layOutActorBroken)
