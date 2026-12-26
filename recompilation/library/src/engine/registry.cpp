#include "engine.h"

// The class registry's data that the reconstruction leaves undefined, and,
// where it has no body of them, the registry's own two functions, written
// from the game's code: `MtDTI::MtDTI` (0xd61660) and `MtCRC::getCRC`
// (0xd7e390).

namespace {

// The reflected CRC-32 table, polynomial 0xEDB88320; its values are the
// ELF's `MtCRC::mCRCtable` at 0x1c1af20 byte for byte.
struct CrcTable {
    u32 value[256];
};
constexpr CrcTable reflected_crc32() {
    CrcTable table{};
    for (u32 n = 0; n < 256; ++n) {
        u32 c = n;
        for (int k = 0; k < 8; ++k) {
            c = (c & 1) != 0 ? (c >> 1) ^ 0xEDB88320u : c >> 1;
        }
        table.value[n] = c;
    }
    return table;
}
constexpr CrcTable kCrc = reflected_crc32();

}  // namespace

#define DDON_CRC1(i) kCrc.value[i]
#define DDON_CRC4(i) DDON_CRC1(i), DDON_CRC1((i) + 1), DDON_CRC1((i) + 2), DDON_CRC1((i) + 3)
#define DDON_CRC16(i) DDON_CRC4(i), DDON_CRC4((i) + 4), DDON_CRC4((i) + 8), DDON_CRC4((i) + 12)
#define DDON_CRC64(i) \
    DDON_CRC16(i), DDON_CRC16((i) + 16), DDON_CRC16((i) + 32), DDON_CRC16((i) + 48)
// Not defined in the reconstruction (a const object whose value its unit's bodies
// would fold); 0xd7e39b reads it.
const u32 MtCRC::mCRCtable[256] = {DDON_CRC64(0), DDON_CRC64(64), DDON_CRC64(128), DDON_CRC64(192)};
#undef DDON_CRC64
#undef DDON_CRC16
#undef DDON_CRC4
#undef DDON_CRC1

#if __has_include("MtPropertyList.h")
#include "MtPropertyList.h"

// The three statics that `newElement` (0xd6cf40) takes a property's elements
// from. Not defined in the reconstruction, which infers no constructor from a loop:
// the unit's start-up code (0xd6d3b0) builds the 2,048 elements in one, then
// the critical section; nothing there touches the chain.
MtProperty MtPropertyList::mBasePool[2048];
MtPropertyList::poolChain MtPropertyList::mBaseChain;
MtCriticalSection MtPropertyList::mCS;
#endif


// The registry's root: the reconstruction leaves it undefined (no member-wise
// spelling), and 0xd616ee takes it for a class with no parent. Its proven
// default constructor (0xd61650) sets the vtable pointer only.
MtDTI MtDTI::mDTI;

