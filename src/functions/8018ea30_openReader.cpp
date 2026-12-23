#include "ported.h"
#include "registry.h"

// 8018ea30  u32 openReader(u32 data, u32 what)
//
// Something to read numbers from memory with (see readHalf, 8018eb98h). It takes a free one (findReader, 8018ece0h), whose first word becomes -2, the one at +32 the address of the data, the one at +8 the second argument, and the one at +4, how far it is, 0. Returns it. When there was none it does all that at address 0, too.
//
// Side effects: those.

using namespace game;

namespace {

template <s32 used>
u32 open(u32 data, u32 what) {
    const Ptr<u32> reader{call<u32>(0x8018ece0)};
    reader[0] = used;
    reader[8] = data;
    reader[2] = what;
    reader[1] = 0;
    return reader.address();
}

u32 openReader(u32 data, u32 what) { return open<-2>(data, what); }
u32 openReaderBroken(u32 data, u32 what) { return open<-1>(data, what); }

}  // namespace

PORT(0x8018ea30, openReader, openReaderBroken)
