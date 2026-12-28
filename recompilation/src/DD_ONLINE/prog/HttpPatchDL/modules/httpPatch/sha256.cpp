// Reconstructed from the game's DWARF debug information.
#include <new>
#include "HttpPatchManager.h"
#include "../../../../../MT/MtFile.h"
#include "../../../../../MT/MtMemoryAllocator.h"
#include "../../../../../MT/MtStream.h"
#include "../../../../../generated/shared/file.h"
#include "utility/hash.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void httpdl_appFree(void* adrs, MtMemoryAllocator::AllocatorType aType);
using u32 = unsigned int;
void* httpdl_appAlloc(u32 size, MtMemoryAllocator::AllocatorType aType);
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u8 = unsigned char;
namespace via { using sha256hash_t = via::hash<via::HashType_SHA256>::value_type; }
namespace via { bool calcSha256(MT_CTSTR filename, via::sha256hash_t& digest, bool gdata); }
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
namespace via { using sha256 = via::hash<via::HashType_SHA256>; }
namespace via { bool calcSha256(MT_CTSTR filename, via::sha256& h_sha256, bool gdata); }

bool via::calcSha256(MT_CTSTR filename, via::sha256& h_sha256, bool gdata) {
    const size_t buffer_size = 4194304;
    u8* buffer = static_cast<u8*>(::httpdl_appAlloc(buffer_size, MtMemoryAllocator::TEMPORARY));
    size_t totalSize = 0;
    if (!io::file::exist(filename)) {
        ::httpdl_appFree(buffer, MtMemoryAllocator::TEMPORARY);
        return false;
    }
    MtFile rf(nullptr, MtFile::MODE_UNDEFINED);
    if (!rf.open(filename, MtFile::MODE_READ, false)) {
        ::httpdl_appFree(buffer, MtMemoryAllocator::TEMPORARY);
        return false;
    }
    MtFileStream mfs;
    if (gdata) {
        mfs.open(rf);
    }
    size_t file_size = 0;
    if (gdata) {
        file_size = mfs.getLength();
    } else {
        file_size = rf.length();
    }
    bool result = true;
    do {
        if (via::module::http_patch::HttpPatchManager::instance()->isAbortFlag()) {
            result = false;
            break;
        }
        size_t readSize = buffer_size;
        if (totalSize + buffer_size >= file_size) {
            readSize = file_size - totalSize;
        }
        void* buffer_ptr = buffer;
        if (gdata) {
            readSize = mfs.read(buffer_ptr, readSize);
        } else {
            readSize = rf.read(buffer_ptr, readSize);
        }
        if (readSize == 0) {
            result = false;
            break;
        }
        h_sha256.update(buffer_ptr, readSize);
        totalSize += readSize;
    } while (totalSize != file_size);
    if (gdata) {
        mfs.close();
    } else {
        rf.close();
    }
    ::httpdl_appFree(buffer, MtMemoryAllocator::TEMPORARY);
    return result;
}

bool via::calcSha256(MT_CTSTR filename, via::sha256hash_t& digest, bool gdata) {
    via::sha256 sha;
    if (::via::calcSha256(filename, sha, gdata)) {
        sha.getDigest(digest);
        return true;
    }
    return false;
}

