#include "ported.h"
#include "registry.h"

// 801232b8  int pointInTriangle(const Point* p, const Point* a, const Point* b, const Point* c)
//
// Point is two 32-bit signed coordinates, at +0 and +4.
//
// Returns 1 when p is inside the triangle or on its border, 2 when it is outside. Never anything else.
// It takes the cross product of each edge as seen from p, in the order a-b, b-c, c-a. When one of them is zero, p is on
// the line through that edge, and the sign of the dot product of the vectors to its two ends says
// which part of the line: strictly positive is outside the segment, zero or negative is on it. The first zero
// cross product decides, the ones after it are not looked at. With no zero, p is inside when all three have the same
// sign, so either winding works.
// Products and sums wrap at 32 bits.
//
// Side effects: none. It reads the four points and writes nothing but its own stack frame.

using namespace game;

namespace {

Vector from(Vector p, Vector q) { return {q.x - p.x, q.y - p.y}; }
s32 cross(Vector u, Vector v) { return u.x * v.y - v.x * u.y; }
s32 dot(Vector u, Vector v) { return u.x * v.x + u.y * v.y; }

}  // namespace

s32 game::triangleTest(Vector p, Vector a, Vector b, Vector c) {
    const Vector toA = from(p, a), toB = from(p, b), toC = from(p, c);
    const s32 ab = cross(toA, toB);
    const s32 bc = cross(toB, toC);
    const s32 ca = cross(toC, toA);
    if (ab == 0) return dot(toA, toB) > 0 ? OUTSIDE : INSIDE;
    if (bc == 0) return dot(toB, toC) > 0 ? OUTSIDE : INSIDE;
    if (ca == 0) return dot(toC, toA) > 0 ? OUTSIDE : INSIDE;
    if (ab > 0 && bc > 0 && ca > 0) return INSIDE;
    if (ab < 0 && bc < 0 && ca < 0) return INSIDE;
    return OUTSIDE;
}

namespace {

s32 pointInTriangle(Ptr<Point> p, Ptr<Point> a, Ptr<Point> b, Ptr<Point> c) {
    return triangleTest((*p).value(), (*a).value(), (*b).value(), (*c).value());
}

// Forgets the third edge.
s32 pointInTriangleBroken(Ptr<Point> p, Ptr<Point> a, Ptr<Point> b, Ptr<Point> c) {
    const Vector at = (*p).value();
    const Vector toA = from(at, (*a).value()), toB = from(at, (*b).value()), toC = from(at, (*c).value());
    const s32 ab = cross(toA, toB);
    const s32 bc = cross(toB, toC);
    if (ab == 0) return dot(toA, toB) > 0 ? OUTSIDE : INSIDE;
    if (bc == 0) return dot(toB, toC) > 0 ? OUTSIDE : INSIDE;
    if (ab > 0 && bc > 0) return INSIDE;
    if (ab < 0 && bc < 0) return INSIDE;
    return OUTSIDE;
}

}  // namespace

PORT(0x801232b8, pointInTriangle, pointInTriangleBroken)
