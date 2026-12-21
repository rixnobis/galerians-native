#include "registry.h"

// 80124d80  void leftoverCopy()
//
// Copies 16 constant bytes from 8011a548h to its own stack frame and returns. Nothing reads the copy: the body of the
// function is gone and an initialised local array is what is left of it. The port is empty.
//
// Side effects: none. Returns nothing.

using namespace guest;

namespace {

void leftoverCopy() {}

// Does something.
void leftoverCopyBroken() { write<u32>(0x801afdec, read<u32>(0x801afdec) + 1); }

}  // namespace

PORT(0x80124d80, leftoverCopy, leftoverCopyBroken)
