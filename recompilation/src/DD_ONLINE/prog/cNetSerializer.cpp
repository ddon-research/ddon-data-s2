// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cNetSerializer.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void BitReader::fillBuffer() {
    DDON_STUB("BitReader::fillBuffer")
    /* stub */
}

__attribute__((weak)) u32 BitReader::readU32(u32 nBits) {
    DDON_STUB("BitReader::readU32")
    return {};
}

__attribute__((weak)) u64 BitReader::readU64() {
    DDON_STUB("BitReader::readU64")
    return {};
}

__attribute__((weak)) u32 BitReader::readU32() {
    DDON_STUB("BitReader::readU32")
    return {};
}

__attribute__((weak)) u16 BitReader::readU16() {
    DDON_STUB("BitReader::readU16")
    return {};
}

__attribute__((weak)) u8 BitReader::readU8() {
    DDON_STUB("BitReader::readU8")
    return {};
}

__attribute__((weak)) s32 BitReader::readS32() {
    DDON_STUB("BitReader::readS32")
    return {};
}

__attribute__((weak)) void BitReader::readBytes(void* pdst, u32 nBytes) {
    DDON_STUB("BitReader::readBytes")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU32(u32 val, u32 nBits) {
    DDON_STUB("BitWriter::writeU32")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU64(u64 n) {
    DDON_STUB("BitWriter::writeU64")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU32(u32 n) {
    DDON_STUB("BitWriter::writeU32")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU16(u16 n) {
    DDON_STUB("BitWriter::writeU16")
    /* stub */
}

__attribute__((weak)) void BitWriter::writeU8(u8 n) {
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
    // Approximate from the ELF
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

