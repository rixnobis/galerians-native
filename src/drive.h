// What the functions have in common that play sound from the disc: how they give commands to the drive.
//
// There are two sets of four words, what is asked for at 801eb6d8h, and what is being done at 801eb6c8h: 1 for nothing, 2 for playing or 3 for stopping, then the first sector, the last one, and which of the sounds in it. Four words say how far that is: 801acb68h is 1 while commands are under way,
// 801acb80h says which ones or what came of them, 801acb70h how loud it is, and 801acb7ch that it is to stop.
//
// Commands go in groups, see addCommand (8018fb14h). There are 16 groups from 801eb6e8h on, 112 bytes each, used one after the other. The word at 801acb8ch is the number of the one that is done next, the one at 801acb90h the number of the one that is put together, and 801acb94h says whether one is being done, whose address is at 801acb88h.
#pragma once

#include "ported.h"

namespace drive {

using namespace guest;

constexpr u32 c_done = 0x801eb6c8, c_asked = 0x801eb6d8, c_groups = 0x801eb6e8;

inline void copyFour(u32 from, u32 to) {
    for (u32 i = 0; i < 16; i += 4) write<u32>(to + i, read<u32>(from + i));
}

inline void setBusy() { write<u32>(0x801acb68, 1); }

// Nothing is called any more when a sector is there, and what is playing is to stop.
inline void beginStopping() {
    call(0x801731d8, 0);
    write<u32>(c_done, 3);
    setBusy();
    write<u32>(0x801acb80, 5);
}

// The next command, and what is called when it is done.
inline void send(u8 command, u32 parameter, u32 whenDone) {
    write<u32>(0x801acb34, whenDone);
    write<u32>(0x801acb2c, 0);
    write<u32>(0x801acb9c, command);
    call(0x80173328, command, parameter);
}

// The mode the drive is to have, or -1 for any.
inline void setMode(s32 mode) { call(0x8018fde4, mode); }
inline void add(u32 command, u32 parameter = 0) { call(0x8018fb14, command, parameter, 0); }
inline void run(u32 whenDone, s32 tries) { call(0x8018fc88, whenDone, tries); }

// Begins with the group that is next, if there is one, and sees to it that the drive has the mode it should have before.
template <s32 groups>
void startNext() {
    const s32 next = read<s32>(0x801acb8c);
    if (next == read<s32>(0x801acb90)) {
        write<u32>(0x801acb94, 0);
        return;
    }
    const u32 group = c_groups + next * 112;
    write<u32>(0x801acb94, 1);
    write<u32>(0x801acb88, group);
    write<u32>(group + 4, 0);
    write<s32>(0x801acb8c, (next + 1) % groups);
    const s32 mode = read<s32>(0x801acba8);
    if (mode == -1 || mode == read<s32>(0x801acba4)) {
        call(0x8018f9a4);
    } else {
        send(14, 0x801acba8, 0x8018ffe0);
    }
}

}  // namespace drive
