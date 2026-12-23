#include "ported.h"
#include "registry.h"

// 8018e2c4  void openArchive(u32 archive, const char* name)
//
// Opens an archive on the disc, a file with a table of the files in it at its beginning. First it waits until files can be read (filesReady, 8018f254h), with finishFrame (80185a7ch) each time they can't. The path is the text at 8011c0dch, a directory, the name, and the text at 8011c0e4h, put together on the stack by the BIOS (strcat, 8017d590h) and copied to +4 of the archive (strcpy, 8017d5c0h). findArchive (8018e12ch) finds it, and readOn (8018e1f4h) reads its first sector to the stack.
// The second halfword there says what kind it is, and goes to the first word of the archive: with 0 an archive that knows sizes only in sectors, and otherwise one that knows them to the byte. The first halfword is how many files there are. The table is 4 bytes for each and 4 more, or 8 for each and 8 more.
// It gets memory from the heap (801855b4h) for that, whose address goes to the word at +84, and if there is some readRest (8018e234h) copies the table there and reads what isn't in the first sector.
//
// Side effects: those. Returns nothing.

using namespace game;

namespace {

template <u32 more>
void open(u32 archive, u32 name) {
    while (!library::filesReady()) library::finishFrame();
    const Stack stack(2144);
    const u32 sector = stack.address() + 16, path = sector + 2048;
    write<u32>(path, read<u32>(0x8011c0dc));
    write<u8>(path + 4, read<u8>(0x8011c0e0));
    call(0x8017d590, path, name);
    call(0x8017d590, path, 0x8011c0e4u);
    call(0x8017d5c0, archive + 4, path);
    call(0x8018e12c, archive);
    call(0x8018e1f4, archive, sector, 1);
    const u32 count = read<u16>(sector), kind = read<u16>(sector + 2);
    write<u32>(archive, kind);
    const u32 size = (count + more) * (kind ? 8 : 4);
    const u32 table = library::allocate(size);
    write<u32>(archive + 84, table);
    if (table) call(0x8018e234, archive, table, sector, size);
}

void openArchive(u32 archive, u32 name) { open<1>(archive, name); }

// Without the last file.
void openArchiveBroken(u32 archive, u32 name) { open<0>(archive, name); }

}  // namespace

PORT(0x8018e2c4, openArchive, openArchiveBroken)
