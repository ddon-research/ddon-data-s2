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

__attribute__((weak)) u32 BitReader::readU32(u32 nBits) {
    DDON_STUB("BitReader::readU32")
    return {};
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

__attribute__((weak)) void BitReader::readBytes(void* pdst, u32 nBytes) {
    DDON_STUB("BitReader::readBytes")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU32(u32 val, u32 nBits) {
    DDON_STUB("BitWriter::writeU32")
    /* stub */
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

__attribute__((weak)) void BitWriter::writeS32(s32 n) {
    DDON_STUB("BitWriter::writeS32")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeBytes(const void* psrc, u32 nBytes) {
    DDON_STUB("BitWriter::writeBytes")
    /* stub */
}

void BitWriter::flushBits() {
    mStream.write(static_cast<const void*>(&mBits[0]), (mBitPos + 7u) >> 3);
    mBits[60] = 0;
    mBits[61] = 0;
    mBits[62] = 0;
    mBits[63] = 0;
    mBits[52] = 0;
    mBits[53] = 0;
    mBits[54] = 0;
    mBits[55] = 0;
    mBits[56] = 0;
    mBits[57] = 0;
    mBits[58] = 0;
    mBits[59] = 0;
    mBits[44] = 0;
    mBits[45] = 0;
    mBits[46] = 0;
    mBits[47] = 0;
    mBits[48] = 0;
    mBits[49] = 0;
    mBits[50] = 0;
    mBits[51] = 0;
    mBits[36] = 0;
    mBits[37] = 0;
    mBits[38] = 0;
    mBits[39] = 0;
    mBits[40] = 0;
    mBits[41] = 0;
    mBits[42] = 0;
    mBits[43] = 0;
    mBits[28] = 0;
    mBits[29] = 0;
    mBits[30] = 0;
    mBits[31] = 0;
    mBits[32] = 0;
    mBits[33] = 0;
    mBits[34] = 0;
    mBits[35] = 0;
    mBits[20] = 0;
    mBits[21] = 0;
    mBits[22] = 0;
    mBits[23] = 0;
    mBits[24] = 0;
    mBits[25] = 0;
    mBits[26] = 0;
    mBits[27] = 0;
    mBits[12] = 0;
    mBits[13] = 0;
    mBits[14] = 0;
    mBits[15] = 0;
    mBits[16] = 0;
    mBits[17] = 0;
    mBits[18] = 0;
    mBits[19] = 0;
    mBits[4] = 0;
    mBits[5] = 0;
    mBits[6] = 0;
    mBits[7] = 0;
    mBits[8] = 0;
    mBits[9] = 0;
    mBits[10] = 0;
    mBits[11] = 0;
    mBitPos = 0;
    mBits[0] = 0;
    mBits[1] = 0;
    mBits[2] = 0;
    mBits[3] = 0;
}

