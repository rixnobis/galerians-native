// What the tasks have in common that show an effect in a room: flames, sparks, bursts.
#pragma once

#include "projector.h"

namespace game {

// How many there are. startCounted counts one up, and it counts itself down.
inline void endEffect() { write<u16>(0x80193250, read<u16>(0x80193250) - 1); }

inline u32 effectFlags() { return read<u32>(read<u32>(0x80193228) + 0xae8); }

// With a word of its own that isn't zero effects do everything but give the ordering table what they have made. Nothing is known to set it.
inline bool areShown() { return !read<u32>(0x80193e10); }

// Has an effect draw a frame at a time, until it says that it is over or the room is left, by bit 2 of the word at +0ae8h of the scene whose address is in the word at 80193228h. With bit 7 of that it waits.
template <typename Frame>
void runEffect(Frame frame) {
    while (!(effectFlags() & 4)) {
        if (!(effectFlags() & 0x80) && !frame()) break;
        library::nextFrame();
    }
    endEffect();
}

// Makes a primitive that blends: its length in words without the first, and its command.
inline void setBlended(u32 primitive, u8 length, u8 command) {
    write<u8>(primitive + 3, length);
    write<u8>(primitive + 7, command);
    library::setSemiTrans(primitive, 1);
}

// One of the corners of a shaded primitive, which are 8 bytes apart.
inline void setCornerColour(u32 primitive, u32 corner, u8 red, u8 green, u8 blue) {
    write<u8>(primitive + 4 + corner * 8, red);
    write<u8>(primitive + 5 + corner * 8, green);
    write<u8>(primitive + 6 + corner * 8, blue);
}

// Three halfwords for the GTE.
inline void setPoint(u32 point, u16 x, u16 y, u16 z) {
    write<u16>(point, x);
    write<u16>(point + 2, y);
    write<u16>(point + 4, z);
}

// The view, for what is given in the room's own coordinates.
inline void useView() {
    library::setRotation(read<u32>(0x801eb574));
    library::setTranslation(read<u32>(0x801eb574));
}

// The entry of the ordering table with that number.
inline u32 tableEntry(s32 number) { return drawnBuffer().table() + number * 4; }

}  // namespace game
