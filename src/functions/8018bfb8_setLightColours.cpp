#include "mesh.h"
#include "registry.h"

// 8018bfb8  void setLightColours(const Matrix* colours)
//
// Loads nine numbers of 16 bits, in five words, into the matrix of the GTE for the colours of the lights, control registers 16 to 20.
//
// Side effects: that. Returns nothing.

using namespace game;

namespace {

template <u32 words>
void set(Ptr<u32> colours) {
    for (u32 i = 0; i < words; i++) gte::setControl(16 + i, colours[i]);
}

void setLightColours(Ptr<u32> colours) { set<5>(colours); }

// Without the last one.
void setLightColoursBroken(Ptr<u32> colours) { set<4>(colours); }

}  // namespace

PORT(0x8018bfb8, setLightColours, setLightColoursBroken)
