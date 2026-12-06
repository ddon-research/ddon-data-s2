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
    DDON_STUB("nNetwork::Coder::~Coder")
    /* stub */
}

__attribute__((weak)) void nNetwork::Coder::writeU16(u16 n) {
    DDON_STUB("nNetwork::Coder::writeU16")
    /* stub */
}

__attribute__((weak)) void nNetwork::Coder::writeU32(u32 n) {
    u32 val = MtNetByteOrder::hostToNet32(n);
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + 4) {
        mIsOverflow = true;
    } else {
        mStream.write(&val, 4);
    }
}

__attribute__((weak)) void nNetwork::Coder::writeU64(u64 n) {
    u64 val = MtNetByteOrder::hostToNet64(n);
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + 8) {
        mIsOverflow = true;
    } else {
        mStream.write(&val, 8);
    }
}

__attribute__((weak)) void nNetwork::Coder::writeF32(f32 n) {
    u32 val = MtNetByteOrder::hostToNet32(*reinterpret_cast<u32*>(&n));
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + static_cast<u32>(sizeof(val))) {
        mIsOverflow = true;
        return;
    }
    mStream.write(&val, sizeof(val));
}

__attribute__((weak)) void nNetwork::Coder::writeF64(f64 n) {
    u64 val = MtNetByteOrder::hostToNet64(*reinterpret_cast<u64*>(&n));
    if (!mIsOverflow && mStream.getLength() < mStream.getPosition() + static_cast<u32>(sizeof(val))) {
        mIsOverflow = true;
        return;
    }
    mStream.write(&val, sizeof(val));
}

__attribute__((weak)) void nNetwork::Coder::writeU32V(u32 val) {
    DDON_STUB("nNetwork::Coder::writeU32V")
    /* stub */
}

__attribute__((weak)) void nNetwork::Coder::writeBit32(u32 bit, u32 width) {
    DDON_STUB("nNetwork::Coder::writeBit32")
    /* stub */
}

__attribute__((weak)) void nNetwork::Coder::writeBit64(u64 bit, u32 width) {
    DDON_STUB("nNetwork::Coder::writeBit64")
    /* stub */
}

nNetwork::Decoder::Decoder(MtStream& stream) : mMemory(static_cast<void*>(nullptr), 0u, 1u), mStream(stream) {
    mBitOffset = 8;
    mTempBuffer = 0;
    mIsDrain = false;
}

nNetwork::Decoder::~Decoder() {
}

__attribute__((weak)) u16 nNetwork::Decoder::readU16() {
    u16 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost16(val);
}

__attribute__((weak)) u32 nNetwork::Decoder::readU32() {
    u32 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost32(val);
}

__attribute__((weak)) u64 nNetwork::Decoder::readU64() {
    u64 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return MtNetByteOrder::netToHost64(val);
}

__attribute__((weak)) f32 nNetwork::Decoder::readF32() {
    u32 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    val = MtNetByteOrder::netToHost32(val);
    f32 fval = *reinterpret_cast<f32*>(&val);
    return fval;
}

__attribute__((weak)) f64 nNetwork::Decoder::readF64() {
    u64 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    val = MtNetByteOrder::netToHost64(val);
    f64 fval = *reinterpret_cast<f64*>(&val);
    return fval;
}

__attribute__((weak)) u32 nNetwork::Decoder::readU32V() {
    DDON_STUB("nNetwork::Decoder::readU32V")
    return {};
}

__attribute__((weak)) u32 nNetwork::Decoder::readBit32(u32 width) {
    DDON_STUB("nNetwork::Decoder::readBit32")
    return {};
}

__attribute__((weak)) u64 nNetwork::Decoder::readBit64(u32 width) {
    DDON_STUB("nNetwork::Decoder::readBit64")
    return {};
}

