#include "registry.h"

// The empty functions of the game: they return at once and do nothing. The last one gets the messages for the developer, and some are for kinds of actors that have nothing to do in that place.
//
//   80127810, 80129ba0, 80138e78, 8013b7ac, 8013f220, 8013f228, 8013fd2c,
//   8013fd34, 8013fd3c, 8014008c, 80140094, 8014009c, 801400a4, 801452b0,
//   80146448, 80146450, 80146a64, 80146e00, 801490d0, 80165364, 801654e0,
//   801654e8, 8016575c, 80165bac, 80165bb4, 80165bbc, 80165bc4, 80165ee4
//
// Side effects: none. They return nothing.

using namespace guest;

namespace {

// Does something.
void writeSomething() { write<u32>(0x80010000, read<u32>(0x80010000) + 1); }

}  // namespace

#define EMPTY(ADDRESS)                       \
    static void nothingAt##ADDRESS() {}      \
    PORT(0x##ADDRESS, nothingAt##ADDRESS, writeSomething)

EMPTY(80127810)
EMPTY(80129ba0)
EMPTY(80138e78)
EMPTY(8013b7ac)
EMPTY(8013f220)
EMPTY(8013f228)
EMPTY(8013fd2c)
EMPTY(8013fd34)
EMPTY(8013fd3c)
EMPTY(8014008c)
EMPTY(80140094)
EMPTY(8014009c)
EMPTY(801400a4)
EMPTY(801452b0)
EMPTY(80146448)
EMPTY(80146450)
EMPTY(80146a64)
EMPTY(80146e00)
EMPTY(801490d0)
EMPTY(80165364)
EMPTY(801654e0)
EMPTY(801654e8)
EMPTY(8016575c)
EMPTY(80165bac)
EMPTY(80165bb4)
EMPTY(80165bbc)
EMPTY(80165bc4)
EMPTY(80165ee4)
