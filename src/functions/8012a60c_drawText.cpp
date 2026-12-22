#include "ported.h"
#include "registry.h"

// 8012a60c  void drawText()
//
// Draws the text laid out in the structure at 801afec0h (see wrapLine, 8012a18ch, and placeCharacter, 8012a294h) as sprites of 16 by 16 on entry 2
// of the ordering table. New fields of the structure: +00h and +02h where the text goes, +1ch texture page, +24h s16 the first item to draw.
// It counts from that first item up to the number of items, but starts reading at item 0 whatever the first one is: with a first item other than
// zero it draws that many items less, off the end and not off the start.
// Kinds up to 32, among them the new line and the space, draw nothing. A character is in a sheet of 16 per row, starting with the space. Its palette is the halfword at +2
// of the item plus 7f80h and its shade the neutral 128.
// Text is only visible from line 192 of the screen down. Of a character that starts above, only the lines from there on are drawn, and nothing at all when fewer
// than two would be left.
//
// Side effects: the primitives and what queues them, see drawSprite (8012c74ch). Returns nothing.

using namespace game;

namespace {

constexpr s32 c_size = 16, c_top = 192;

template <s32 least>
void draw() {
    const Layout layout = c_layout;
    Ptr<Item> next = layout.items();
    for (s32 i = layout.start(); i < layout.count(); i++) {
        const Item item = *next++;
        const s32 kind = s16(item.kind());
        if (kind <= ' ') continue;
        s32 hidden = c_top - (s16(item.y()) + s16(layout.top()));
        if (hidden > c_size - least) continue;
        if (hidden < 0) hidden = 0;
        const s32 character = kind - ' ';
        queueSprite({
            .entry = (orderingTable() + 2).address(),
            .x = u16(item.x() + layout.left()),
            .y = u16(item.y() + layout.top() + hidden),
            .u = u8(character % 16 * c_size),
            .v = u8(character / 16 * c_size + hidden),
            .width = c_size,
            .height = u16(c_size - hidden),
            .colour = {128, 128, 128},
            .palette = u16(item.other() + 0x7f80),
            .page = layout.page(),
        });
    }
}

}  // namespace

void game::drawText() { draw<2>(); }

namespace {

// Draws the last line of a character by itself too.
void drawTextBroken() { draw<1>(); }

}  // namespace

PORT(0x8012a60c, drawText, drawTextBroken)
