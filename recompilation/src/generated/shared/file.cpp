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

bool io::file::exist(MT_CTSTR src) {
    return ::MtFile::isExist(src);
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

bool io::file::append(MT_CTSTR src, MT_CTSTR dst) {
    if (!exist(src)) {
        return false;
    }
    if (!exist(dst)) {
        return false;
    }
    MtFile sf(nullptr, MtFile::MODE_UNDEFINED);
    if (!sf.open(src, MtFile::MODE_WRITE_APPEND, false)) {
        return false;
    }
    MtFile df(nullptr, MtFile::MODE_UNDEFINED);
    if (!df.open(dst, MtFile::MODE_READ, false)) {
        return false;
    }
    const size_t total = size(dst);
    const size_t block_size = 1048576;
    const size_t alloc_size = total < block_size ? total : block_size;
    size_t write_size;
    size_t copy_size;
    u8* temp_buf = new u8[alloc_size];
    size_t offset = 0;
    do {
        copy_size = offset + block_size > total ? total - offset : block_size;
        write_size = copy_size;
        df.read(temp_buf, write_size);
        sf.write(temp_buf, write_size);
        offset += copy_size;
    } while (offset < total);
    df.close();
    sf.close();
    delete[] temp_buf;
    return true;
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

