#include "ported.h"
#include "registry.h"

// 80129d00  char* takeBrackets(char* text, char* out)
//
// Takes what is in brackets out of a text for the screen, where a code is followed by its number: "(12)". When the text starts with an opening bracket, what is between it and the closing one is copied to the second address, with a zero behind it, and
// the address after the closing one is returned. When it doesn't, the result is an empty text and the address it was called with.
// The second address may be 0; then nothing is copied. The closing bracket is looked for with the C library's strchr. If there is none, the result is empty, and the address returned is the one two bytes after the opening bracket.
//
// Side effects: the copy.

using namespace game;

namespace {

template <u32 missing>
u32 take(u32 text, u32 out) {
    if (out) write<u8>(out, 0);
    if (read<u8>(text) != '(') return text;
    text++;
    const u32 end = library::stringFind(text, ')');
    if (!end) return text + missing;
    if (out) {
        while (text != end) write<u8>(out++, read<u8>(text++));
        write<u8>(out, 0);
    }
    return end + 1;
}

}  // namespace

u32 game::takeBrackets(u32 text, u32 out) { return take<1>(text, out); }

namespace {

// Skips only the opening one when there is no other.
u32 takeBracketsBroken(u32 text, u32 out) { return take<0>(text, out); }

}  // namespace

PORT(0x80129d00, takeBrackets, takeBracketsBroken)
