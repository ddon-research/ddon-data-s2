// Reconstructed from the game's DWARF debug information.
#include <new>
#include "file.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

bool io::file::isOpened(MtFile* file) {
    if (!file->isReadable()) {
        return file->isWritable();
    } else {
        return true;
    }
}

bool io::file::rename(MT_CTSTR src, MT_CTSTR dst) {
    return ::MtFile::move(src, dst);
}

bool io::file::copy(MT_CTSTR src, MT_CTSTR dst, bool gdata) {
    return ::MtFile::copy(src, dst);
}

bool io::file::remove(MT_CTSTR src) {
    return ::MtFile::remove(src);
}

bool io::file::exist(MT_CTSTR src) {
    return ::MtFile::isExist(src);
}

size_t io::file::size(MT_CTSTR src) {
    MtFile file(static_cast<MT_CTSTR>(nullptr), ::MtFile::MODE_UNDEFINED);
    if (file.::MtFile::open(src, ::MtFile::MODE_READ, false)) {
        u32 fsize = file.::MtFile::length();
        file.::MtFile::close();
        return fsize;
    } else {
        return 0;
    }
}

__attribute__((weak)) bool io::file::append(MT_CTSTR src, MT_CTSTR dst) {
    DDON_STUB("io::file::append")
    return {};
}

bool io::file::stream_read(MtFileStream& rfs, void* ptr, u32 size) {
    size_t total_size = 0;
    u8* read_ptr = static_cast<u8*>(ptr);
    while (total_size != size) {
        size_t r_size = rfs.read(read_ptr, size);
        total_size += r_size;
        read_ptr += r_size;
    }
    return true;
}

