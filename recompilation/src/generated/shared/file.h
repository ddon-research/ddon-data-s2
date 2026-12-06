#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtFile;
class MtFileStream;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace io {
    namespace file {

        bool isOpened(MtFile* file);
        bool rename(MT_CTSTR src, MT_CTSTR dst);
        bool move(MT_CTSTR src, MT_CTSTR dst);
        bool copy(MT_CTSTR src, MT_CTSTR dst, bool gdata);
        bool remove(MT_CTSTR src);
        bool exist(MT_CTSTR src);
        size_t size(MT_CTSTR src);
        bool append(MT_CTSTR src, MT_CTSTR dst);
        bool stream_read(MtFileStream& rfs, void* ptr, u32 size);

    }  // namespace file
}  // namespace io
