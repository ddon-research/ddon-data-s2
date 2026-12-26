// Reconstructed from the game's DWARF debug information.
#include <new>
#include "HttpPatchManager.h"
#include "../../../../../MT/MtFile.h"
#include "../../../../../MT/MtStream.h"
#include "../../../../../generated/shared/file.h"
#include "utility/hash.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u8 = unsigned char;
namespace via { using sha256hash_t = via::hash<via::HashType_SHA256>::value_type; }
namespace via { bool calcSha256(MT_CTSTR filename, via::sha256hash_t& digest, bool gdata); }
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
namespace via { using sha256 = via::hash<via::HashType_SHA256>; }
namespace via { bool calcSha256(MT_CTSTR filename, via::sha256& h_sha256, bool gdata); }

__attribute__((weak)) bool via::calcSha256(MT_CTSTR filename, via::sha256& h_sha256, bool gdata) {
    DDON_STUB("via::calcSha256")
    return {};
}

__attribute__((weak)) bool via::calcSha256(MT_CTSTR filename, via::sha256hash_t& digest, bool gdata) {
    DDON_STUB("via::calcSha256")
    return {};
}

