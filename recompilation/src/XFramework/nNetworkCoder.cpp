// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nNetworkCoder.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtStream.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nNetwork::Coder::Coder(MtStream& stream) : mMemory(static_cast<void*>(nullptr), 0u, 2u), mStream(stream) {
    mBitOffset = 0;
    mTempBuffer = 0;
    mIsOverflow = false;
}

nNetwork::Coder::~Coder() {
    flushBit();
}

void nNetwork::Coder::writeU16(u16 n) {
    u16 val = MtNetByteOrder::hostToNet16(n);
    if (!mIsOverflow) {
        const u32 t0 = mStream.getLength();
        if (t0 < mStream.getPosition() + 2) {
            mIsOverflow = true;
            return;
        }
    }
    mStream.write(&val, 2);
}

void nNetwork::Coder::writeU32(u32 n) {
    u32 val = MtNetByteOrder::hostToNet32(n);
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + 4) {
        mIsOverflow = true;
    } else {
        mStream.write(&val, 4);
    }
}

void nNetwork::Coder::writeU64(u64 n) {
    u64 val = MtNetByteOrder::hostToNet64(n);
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + 8) {
        mIsOverflow = true;
    } else {
        mStream.write(&val, 8);
    }
}

void nNetwork::Coder::writeF32(f32 n) {
    u32 val = MtNetByteOrder::hostToNet32(*reinterpret_cast<u32*>(&n));
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + static_cast<u32>(sizeof(val))) {
        mIsOverflow = true;
        return;
    }
    mStream.write(&val, sizeof(val));
}

void nNetwork::Coder::writeF64(f64 n) {
    u64 val = MtNetByteOrder::hostToNet64(*reinterpret_cast<u64*>(&n));
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + static_cast<u32>(sizeof(val))) {
        mIsOverflow = true;
        return;
    }
    mStream.write(&val, sizeof(val));
}

void nNetwork::Coder::writeU32V(u32 val) {
    u8 buf[8];
    u32 length = 0;
    while (val > 0x7f) {
        buf[length++] = static_cast<u8>(val | 0x80);
        val >>= 7;
    }
    buf[length++] = static_cast<u8>(val & 0x7f);
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + length) {
        mIsOverflow = true;
    } else {
        mStream.write(buf, length);
    }
}

void nNetwork::Coder::writeBit32(u32 bit, u32 width) {
    for (u32 w = 0; w < width; w++) {
        mTempBuffer |= ((bit >> w) & 1) << mBitOffset++;
        if (mBitOffset == 8) {
            flushBit();
        }
    }
}

void nNetwork::Coder::writeBit64(u64 bit, u32 width) {
    for (u32 w = 0; w < width; w++) {
        mTempBuffer |= ((bit >> w) & 1) << mBitOffset++;
        if (mBitOffset == 8) {
            flushBit();
        }
    }
}

nNetwork::Decoder::Decoder(MtStream& stream) : mMemory(static_cast<void*>(nullptr), 0u, 1u), mStream(stream) {
    mBitOffset = 8;
    mTempBuffer = 0;
    mIsDrain = false;
}

nNetwork::Decoder::~Decoder() {
}

u16 nNetwork::Decoder::readU16() {
    u16 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost16(val);
}

u32 nNetwork::Decoder::readU32() {
    u32 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost32(val);
}

u64 nNetwork::Decoder::readU64() {
    u64 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost64(val);
}

f32 nNetwork::Decoder::readF32() {
    u32 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    val = MtNetByteOrder::netToHost32(val);
    f32 fval = *reinterpret_cast<f32*>(&val);
    return fval;
}

f64 nNetwork::Decoder::readF64() {
    u64 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    val = MtNetByteOrder::netToHost64(val);
    f64 fval = *reinterpret_cast<f64*>(&val);
    return fval;
}

u32 nNetwork::Decoder::readU32V() {
    u32 val = 0;
    u32 length = 0;
    u8 temp;
    while ((temp = readU8()) & 0x80) {
        val += (temp & 0x7f) << (length * 7);
        length++;
    }
    val += temp << (length * 7);
    return val;
}

u32 nNetwork::Decoder::readBit32(u32 width) {
    u32 val = 0;
    for (u32 w = 0; w < width; w++) {
        if (mBitOffset == 8) {
            u8 t0 = 0;
            if (mStream.read(&t0, 1) != 1) {
                mIsDrain = true;
            }
            mTempBuffer = t0;
            mBitOffset = 0;
        }
        val |= ((mTempBuffer >> mBitOffset++) & 1) << w;
    }
    return val;
}

u64 nNetwork::Decoder::readBit64(u32 width) {
    u64 val = 0;
    for (u32 w = 0; w < width; w++) {
        if (mBitOffset == 8) {
            u8 byte = 0;
            if (mStream.read(&byte, 1) != 1) {
                mIsDrain = true;
            }
            mTempBuffer = byte;
            mBitOffset = 0;
        }
        val |= static_cast<u64>((mTempBuffer >> mBitOffset++) & 1) << w;
    }
    return val;
}

