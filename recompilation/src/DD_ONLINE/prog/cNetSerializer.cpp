// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cNetSerializer.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void BitWriter::writeU32(u32 val, u32 nBits) {
    if (mBitPos + nBits >= BUFFER * 8) {
        u32 mask = 1;
        u32 bits = 0;
        while (mBitPos < BUFFER * 8) {
            if (val & mask) {
                mBits[mBitPos / 8] |= 1 << (mBitPos % 8);
            }
            mBitPos++;
            mask <<= 1;
            bits++;
        }
        flushBits();
        while (bits < nBits) {
            if (val & mask) {
                mBits[mBitPos / 8] |= 1 << (mBitPos % 8);
            }
            mBitPos++;
            mask <<= 1;
            bits++;
        }
    } else {
        u32 mask = 1;
        for (u32 bits = 0; bits < nBits; bits++) {
            if (val & mask) {
                mBits[mBitPos / 8] |= 1 << (mBitPos % 8);
            }
            mBitPos++;
            mask <<= 1;
        }
    }
}

void BitWriter::flushBits() {
    u32 bytes = (mBitPos + 7) / 8;
    mStream.write(mBits, bytes);
    mBitPos = 0;
    memset(mBits, 0, sizeof(mBits));
}

void BitWriter::writeU64(u64 n) {
    if (isEliasDelta()) { return writeEliasU64(n); }
    u8 packed[8];
    packed[0] = static_cast<u8>(n >> 56);
    packed[1] = static_cast<u8>(n >> 48);
    packed[2] = static_cast<u8>(n >> 40);
    packed[3] = static_cast<u8>(n >> 32);
    packed[4] = static_cast<u8>(n >> 24);
    packed[5] = static_cast<u8>(n >> 16);
    packed[6] = static_cast<u8>(n >> 8);
    packed[7] = static_cast<u8>(n);
    writeBytes(packed, sizeof(packed));
}

void BitWriter::writeBytes(const void* psrc, u32 nBytes) {
    u32 srcBits = 0;
    u8* src = static_cast<u8*>(const_cast<void*>(psrc));
    if (nBytes == 0) {
        return;
    }
    for (; mBitPos % 8; mBitPos++, srcBits++) {
        if (src[0] & (1 << srcBits)) {
            mBits[mBitPos / 8] |= 1 << (mBitPos % 8);
        }
    }
    if (mBitPos == BUFFER * 8) {
        flushBits();
    }
    u32 nBits = nBytes * 8;
    for (; srcBits + 8 <= nBits; srcBits += 8) {
        u8 low = src[srcBits / 8];
        u8 high = src[srcBits / 8 + 1];
        mBits[mBitPos / 8] = (low >> (srcBits % 8)) | (high << (8 - srcBits % 8));
        mBitPos += 8;
        if (mBitPos == BUFFER * 8) {
            flushBits();
        }
    }
    for (; srcBits < nBits; srcBits++) {
        if (src[srcBits / 8] & (1 << (srcBits % 8))) {
            mBits[mBitPos / 8] |= 1 << (mBitPos % 8);
        }
        mBitPos++;
        if (mBitPos == BUFFER * 8) {
            flushBits();
        }
    }
}

void BitWriter::writeU32(u32 n) {
    if (isEliasDelta()) {
        writeEliasU32(n);
        return;
    }
    u8 packed[4];
    packed[0] = static_cast<u8>(n >> 24);
    packed[1] = static_cast<u8>(n >> 16);
    packed[2] = static_cast<u8>(n >> 8);
    packed[3] = static_cast<u8>(n);
    writeBytes(packed, 4);
}

void BitWriter::writeU16(u16 n) {
    if (isEliasDelta()) {
        writeEliasU16(n);
        return;
    }
    u8 packed[2];
    packed[0] = static_cast<u8>(n >> 8);
    packed[1] = static_cast<u8>(n);
    writeBytes(packed, 2);
}

void BitWriter::writeU8(u8 n) {
    if (mIsEliasDelta) {
        deltaEncode<u16>(n);
    } else {
        writeBytes(&n, 1);
    }
}

void BitWriter::writeS32(s32 n) {
    if (isEliasDelta()) {
        writeEliasS32(n);
    } else {
        u8 packed[4];
        packed[0] = n >> 24;
        packed[1] = n >> 16;
        packed[2] = n >> 8;
        packed[3] = n;
        writeBytes(packed, sizeof(packed));
    }
}

void BitReader::fillBuffer() {
    u32 fillSize = mBitPos / 8;
    u32 offset = BUFFER - fillSize;
    if (fillSize < BUFFER) {
        MtMemory::copy(mBits, &mBits[fillSize], offset);
    }
    mBitPos -= fillSize * 8;
    u32 bytes = mStream.read(&mBits[offset], fillSize);
    mBytesInBuffer = (mBitPos + 7) / 8 + bytes;
    while (bytes < fillSize) {
        mBits[offset + bytes] = 0;
        bytes++;
    }
}

u32 BitReader::readU32(u32 nBits) {
    u32 val = 0;
    if (mBitPos + nBits >= BUFFER * 8) {
        u32 mask = 1;
        u32 bits = 0;
        for (; mBitPos < BUFFER * 8; bits++, mBitPos++, mask <<= 1) {
            if (mBits[mBitPos / 8] & (1 << (mBitPos % 8))) {
                val |= mask;
            }
        }
        fillBuffer();
        for (; bits < nBits && mBitPos < BUFFER * 8; bits++, mBitPos++, mask <<= 1) {
            if (mBits[mBitPos / 8] & (1 << (mBitPos % 8))) {
                val |= mask;
            }
        }
    } else {
        u32 mask = 1;
        for (u32 bits = 0; bits < nBits && mBitPos < BUFFER * 8; bits++, mBitPos++, mask <<= 1) {
            if (mBits[mBitPos / 8] & (1 << (mBitPos % 8))) {
                val |= mask;
            }
        }
    }
    return val;
}

void BitReader::readBytes(void* pdst, u32 nBytes) {
    u8* dst = static_cast<u8*>(pdst);
    for (u32 dstByte = 0; dstByte < nBytes; dstByte++) {
        if (mBitPos + 8 >= BUFFER * 8) {
            fillBuffer();
        }
        u8 low = mBits[mBitPos / 8] >> (mBitPos % 8);
        u8 high = mBits[mBitPos / 8 + 1] << (8 - mBitPos % 8);
        dst[dstByte] = high | low;
        mBitPos += 8;
    }
}

u64 BitReader::readU64() {
    if (isEliasDelta()) {
        return readEliasU64();
    }
    u8 packed[8];
    readBytes(packed, sizeof(packed));
    u64 unpacked = (static_cast<u64>(packed[0]) << 56)
    | (static_cast<u64>(packed[1]) << 48)
    | (static_cast<u64>(packed[2]) << 40)
    | (static_cast<u64>(packed[3]) << 32)
    | (static_cast<u64>(packed[4]) << 24)
    | (static_cast<u64>(packed[5]) << 16)
    | (static_cast<u64>(packed[6]) << 8)
    | packed[7];
    return unpacked;
}

u32 BitReader::readU32() {
    if (isEliasDelta()) {
        return readEliasU32();
    }
    u8 packed[4];
    readBytes(packed, sizeof(packed));
    u32 unpacked = (packed[0] << 24) | (packed[1] << 16) | (packed[2] << 8) | packed[3];
    return unpacked;
}

u16 BitReader::readU16() {
    if (isEliasDelta()) {
        return readEliasU16();
    }
    u8 packed[2];
    readBytes(packed, sizeof(packed));
    u16 unpacked = (packed[0] << 8) | packed[1];
    return unpacked;
}

u8 BitReader::readU8() {
    if (isEliasDelta()) {
        return readEliasU8();
    }
    u8 n;
    readBytes(&n, sizeof(n));
    return n;
}

s32 BitReader::readS32() {
    if (isEliasDelta()) {
        return readEliasS32();
    }
    u8 packed[4];
    readBytes(packed, sizeof(packed));
    s32 unpacked = (packed[0] << 24) | (packed[1] << 16) | (packed[2] << 8) | packed[3];
    return unpacked;
}

template unsigned int BitReader::readNumber<unsigned int>(unsigned int);

template unsigned short BitReader::readNumber<unsigned short>(unsigned int);

template long unsigned int BitReader::readNumber<long unsigned int>(unsigned int);

template void BitWriter::writeNumber<unsigned int>(unsigned int, unsigned int);

template void BitWriter::writeNumber<unsigned short>(unsigned short, unsigned int);

template void BitWriter::writeNumber<long unsigned int>(long unsigned int, unsigned int);

template void BitWriter::deltaEncode<long unsigned int>(long unsigned int);

template void BitWriter::deltaEncode<unsigned int>(unsigned int);

template void BitWriter::deltaEncode<unsigned short>(unsigned short);

