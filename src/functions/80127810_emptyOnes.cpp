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

#define EMPTY_PORT(ADDRESS)              \
    static void nothingAt##ADDRESS() {}  \
    PORT(ADDRESS, nothingAt##ADDRESS, writeSomething)

EMPTY_PORT(0x80127810)
EMPTY_PORT(0x80129ba0)
EMPTY_PORT(0x80138e78)
EMPTY_PORT(0x8013b7ac)
EMPTY_PORT(0x8013f220)
EMPTY_PORT(0x8013f228)
EMPTY_PORT(0x8013fd2c)
EMPTY_PORT(0x8013fd34)
EMPTY_PORT(0x8013fd3c)
EMPTY_PORT(0x8014008c)
EMPTY_PORT(0x80140094)
EMPTY_PORT(0x8014009c)
EMPTY_PORT(0x801400a4)
EMPTY_PORT(0x801452b0)
EMPTY_PORT(0x80146448)
EMPTY_PORT(0x80146450)
EMPTY_PORT(0x80146a64)
EMPTY_PORT(0x80146e00)
EMPTY_PORT(0x801490d0)
EMPTY_PORT(0x80165364)
EMPTY_PORT(0x801654e0)
EMPTY_PORT(0x801654e8)
EMPTY_PORT(0x8016575c)
EMPTY_PORT(0x80165bac)
EMPTY_PORT(0x80165bb4)
EMPTY_PORT(0x80165bbc)
EMPTY_PORT(0x80165bc4)
EMPTY_PORT(0x80165ee4)
