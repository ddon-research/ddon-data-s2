// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtDataWriter.h"
#include "MtAllocator.h"
#include "MtMath.h"
#include "MtMemory.h"
#include "MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtDataWriter::MtDataWriter(MtStream& out, u32 bufsiz, u32 labelsiz) : mStream(out) {
    mBufsizMax = bufsiz;
    mSeekPt = 0;
    mBufsiz = mBufsizMax;
    mBuffer = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(bufsiz, 16u));
    mLabel = static_cast<Label*>(MtMemory::mpAllocatorType[7]->memAlloc(static_cast<size_t>(labelsiz) * 16, 16u));
    mLabelMax = labelsiz;
    mFramePt = 0;
    mFrame = &mFrameStack[0];
    mFrameStack[0].base = 0;
    mFrameStack[0].pt = 0;
    mFrameStack[0].offset = 0;
}

MtDataWriter::~MtDataWriter() {
    if (mBuffer == nullptr) {
        return;
    }
    if (mSeekPt != 0) {
        mStream.write(static_cast<const void*>(mBuffer), mSeekPt);
        mSeekPt = 0;
    }
    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mBuffer));
    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(mLabel));
    mSeekPt = 0;
}

void MtDataWriter::writeU16(u16 n) {
    if ((mSeekPt + 1u) >= mBufsiz) {
        flush();
    }
    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(n, &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 2u;
}

void MtDataWriter::writeU32(u32 n) {
    if ((mSeekPt + 3u) >= mBufsiz) {
        flush();
    }
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(n, &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 4u;
}

void MtDataWriter::writeU64(u64 n) {
    if ((mSeekPt + 7u) >= mBufsiz) {
        flush();
    }
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned long>(n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 8u;
}

void MtDataWriter::writeS16(s16 n) {
    if ((mSeekPt + 1u) >= mBufsiz) {
        flush();
    }
    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned short>(n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 2u;
}

void MtDataWriter::writeS32(s32 n) {
    if ((mSeekPt + 3u) >= mBufsiz) {
        flush();
    }
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned int>(n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 4u;
}

void MtDataWriter::writeS64(s64 n) {
    if ((mSeekPt + 7u) >= mBufsiz) {
        flush();
    }
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned long>(n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 8u;
}

void MtDataWriter::writeF32(f32 n) {
    if ((mSeekPt + 3u) >= mBufsiz) {
        flush();
    }
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(*reinterpret_cast<unsigned int*>(&n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 4u;
}

void MtDataWriter::writeF64(f64 n) {
    if ((mSeekPt + 7u) >= mBufsiz) {
        flush();
    }
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(*reinterpret_cast<unsigned long*>(&n), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 8u;
}

void MtDataWriter::writeUPtr(uintptr n) {
    writeU64(n);
}

void MtDataWriter::writeSPtr(intptr n) {
    writeS64(n);
}

void MtDataWriter::writeV3(const MtFloat3& ft3) {
    writeF32(ft3.x);
    writeF32(ft3.y);
    writeF32(ft3.z);
}

void MtDataWriter::writeV4(const MtFloat4& ft4) {
    writeF32(ft4.x);
    writeF32(ft4.y);
    writeF32(ft4.z);
    writeF32(ft4.w);
}

void MtDataWriter::writeString(MT_CTSTR str) {
    write(static_cast<const void*>(str), static_cast<unsigned int>(strlen(str) + 1ul));
}

u32 MtDataWriter::write(const void* ptr, u32 bytes) {
    if ((bytes + mSeekPt) >= mBufsiz) {
        flush();
    }
    if (bytes < mBufsiz) {
        memcpy(static_cast<void*>(&mBuffer[mSeekPt]), ptr, bytes);
        mSeekPt = bytes + mSeekPt;
        return bytes;
    } else {
        return mStream.write(ptr, bytes);
    }
}

void MtDataWriter::writeFormat(const void* ptr, MT_CTSTR format, u32 count) {
    const u8* psrc = static_cast<const u8*>(ptr);
    for (u32 i = 0; i < count; ++i) {
        for (MT_CTSTR pi = format; *pi != 0; ++pi) {
            switch (*pi) {
            case 'b':
            case 'B':
                writeU8(*psrc);
                psrc += 1;
                break;
            case 'w':
            case 'W':
                writeU16(*reinterpret_cast<const u16*>(psrc));
                psrc += 2;
                break;
            case 'l':
            case 'L':
                writeLabel(*reinterpret_cast<const void* const*>(psrc));
                psrc += 8;
                break;
            case 'q':
            case 'Q':
                writeU64(*reinterpret_cast<const u64*>(psrc));
                psrc += 8;
                break;
            case '{':
                while (*pi != '}') {
                    ++pi;
                }
            case 'd':
            case 'D':
                writeU32(*reinterpret_cast<const u32*>(psrc));
                psrc += 4;
                break;
            }
        }
    }
}

void MtDataWriter::flush() {
    if (mSeekPt == 0) {
        return;
    }
    mStream.write(static_cast<const void*>(mBuffer), mSeekPt);
    mSeekPt = 0;
}

u32 MtDataWriter::getPosition() {
    return mStream.getPosition() + mSeekPt;
}

u32 MtDataWriter::seek(s32 offset, MtStream::SEEK_ORIGIN origin) {
    flush();
    return mStream.seek(offset, origin);
}

bool MtDataWriter::addLabel(const void* addr) {
    if (addr == nullptr) {
        return false;
    }
    bool exist = false;
    bool write = false;
    for (u32 i = mFrame->base; i < mFrame->pt; i++) {
        if (mLabel[i].address == addr) {
            if (mLabel[i].backtrack) {
                u32 sp = mStream.getPosition();
                u32 pos = sp + mSeekPt;
                u32 ofs = mLabel[i].offset;
                if (ofs >= sp) {
                    setU64(ofs - sp, pos - mFrame->offset);
                } else {
                    seek(ofs, static_cast<MtStream::SEEK_ORIGIN>(0));
                    writeU64(pos - mFrame->offset);
                    seek(pos, static_cast<MtStream::SEEK_ORIGIN>(0));
                }
                mLabel[i].offset = pos - mFrame->offset;
                mLabel[i].backtrack = 0;
                write = true;
            } else {
                exist = true;
            }
        }
    }
    if (write) {
        return true;
    }
    if (exist) {
        return false;
    }
    if (mFrame->pt >= mLabelMax) {
        return false;
    }
    mLabel[mFrame->pt].address = addr;
    mLabel[mFrame->pt].offset = getPosition();
    mLabel[mFrame->pt].backtrack = 0;
    mFrame->pt++;
    return true;
}

void MtDataWriter::writeLabel(const void* addr) {
    for (u32 i = mFrame->base; i < mFrame->pt; i++) {
        if (mLabel[i].address == addr && !mLabel[i].backtrack) {
            writeU64(mLabel[i].offset);
            return;
        }
    }
    mLabel[mFrame->pt].address = addr;
    mLabel[mFrame->pt].offset = getPosition();
    mLabel[mFrame->pt].backtrack = 1;
    mFrame->pt++;
    writeU64(0);
}

void MtDataWriter::pushLabel() {
    s32 t0 = mFramePt;
    mFrameStack[t0 + 1] = mFrameStack[t0];
    s32 t1 = mFramePt;
    mFramePt = t1 + 1;
    mFrame = &mFrameStack[t1 + 1];
    mFrameStack[t1 + 1].base = mFrameStack[t1 + 1].pt;
    u32 t2 = getPosition();
    mFrame->offset = t2;
}

void MtDataWriter::popLabel() {
    s32 t0 = mFramePt;
    mFramePt = t0 - 1;
    mFrame = &mFrameStack[t0 - 1];
}

void MtDataWriter::align(u32 n) {
    u32 d = getPosition() & (n - 1);
    if (d != 0) {
        for (u32 i = 0; i < n - d; i++) {
            writeU8(0);
        }
    }
}

u32 MtDataWriter::getLength() {
    return mStream.getLength();
}

void MtDataWriter::setU32(u32 bufofs, u32 value) {
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(value, &mBuffer[bufofs]);
}

void MtDataWriter::setU64(u32 bufofs, u64 value) {
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(static_cast<unsigned long>(value), &mBuffer[bufofs]);
}

MtREDataWriter::MtREDataWriter(MtStream& out, u32 bufsiz, u32 labelsiz) : MtDataWriter(out, bufsiz, labelsiz) {
}

MtREDataWriter::~MtREDataWriter() {
}

void MtREDataWriter::writeU16(u16 n) {
    if ((mSeekPt + 1u) >= mBufsiz) {
        flush();
    }
    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 2u;
}

void MtREDataWriter::writeU32(u32 n) {
    if ((mSeekPt + 3u) >= mBufsiz) {
        flush();
    }
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap32(static_cast<unsigned int>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 4u;
}

void MtREDataWriter::writeU64(u64 n) {
    if ((mSeekPt + 7u) >= mBufsiz) {
        flush();
    }
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap64(static_cast<unsigned long>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 8u;
}

void MtREDataWriter::writeS16(s16 n) {
    if ((mSeekPt + 1u) >= mBufsiz) {
        flush();
    }
    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 2u;
}

void MtREDataWriter::writeS32(s32 n) {
    if ((mSeekPt + 3u) >= mBufsiz) {
        flush();
    }
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap32(static_cast<unsigned int>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 4u;
}

void MtREDataWriter::writeS64(s64 n) {
    if ((mSeekPt + 7u) >= mBufsiz) {
        flush();
    }
    [](unsigned long v, void* p) { typedef unsigned long t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap64(static_cast<unsigned long>(n)), &mBuffer[mSeekPt]);
    mSeekPt = mSeekPt + 8u;
}

void MtREDataWriter::writeF32(f32 n) {
    if (mSeekPt + 3 >= mBufsiz) {
        flush();
    }
    union {
        f32 f;
        u32 u;
    } i;
    i.f = n;
    u32 rn = __builtin_bswap32(i.u);
    *reinterpret_cast<u32*>(&mBuffer[mSeekPt]) = rn;
    mSeekPt += 4;
}

void MtREDataWriter::writeF64(f64 _n) {
    u64 n = *reinterpret_cast<u64*>(&_n);
    if (mSeekPt + 7 >= mBufsiz) {
        flush();
    }
    *reinterpret_cast<u64*>(&mBuffer[mSeekPt]) = __builtin_bswap64(n);
    mSeekPt += 8;
}

void MtREDataWriter::writeFormat(const void* ptr, MT_CTSTR format, u32 count) {
    const u8* psrc = static_cast<const u8*>(ptr);
    for (u32 i = 0; i < count; ++i) {
        for (MT_CTSTR pi = format; *pi != 0; ++pi) {
            switch (*pi) {
            case 'b':
            case 'B':
                writeU8(*psrc);
                psrc += 1;
                break;
            case 'q':
            case 'Q':
                writeU64(*reinterpret_cast<const u64*>(psrc));
                psrc += 8;
                break;
            case 'd':
            case 'D':
                writeU32(*reinterpret_cast<const u32*>(psrc));
                psrc += 4;
                break;
            case 'l':
            case 'L':
                writeLabel(*reinterpret_cast<const void* const*>(psrc));
                psrc += 8;
                break;
            case 'w':
            case 'W':
                writeU16(*reinterpret_cast<const u16*>(psrc));
                psrc += 2;
                break;
            case '{': {
                u32 s = *reinterpret_cast<const u32*>(psrc);
                u32 d = 0;
                u32 digit = 0;
                u32 bits = 0;
                while (*pi != '}') {
                    ++pi;
                    if (static_cast<u32>(*pi - '0') < 10) {
                        digit *= 10;
                        digit += *pi - '0';
                    } else {
                        u32 mask = (1 << digit) - 1;
                        d |= ((s >> bits) & mask) << (32 - (bits + digit));
                        bits += digit;
                        digit = 0;
                    }
                }
                writeU32(d);
                psrc += 4;
                break;
            }
            }
        }
    }
}

void MtREDataWriter::setU32(u32 bufofs, u32 n) {
    [](unsigned int v, void* p) { typedef unsigned int t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap32(static_cast<unsigned int>(n)), &mBuffer[bufofs]);
}

