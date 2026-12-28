#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtStream.h"

// Forward declarations
class MtMemoryStream;
class MtStream;
namespace nNetwork { class ProtocolStandard; }
namespace nNetwork { class RpcNetSystem_RouteKey; }

// Declarations
namespace nNetwork { class Coder; }
namespace nNetwork { class Decoder; }

// Type aliases from DWARF
using __int64_t = long int;
using __intptr_t = __int64_t;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using f64 = double;
using intptr = __intptr_t;
using s16 = short;
using s32 = int;
using s64 = __int64_t;
using s8 = signed char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;
using uintptr = __uintptr_t;

namespace nNetwork {
    class Coder
    {
        friend class nNetwork::RpcNetSystem_RouteKey;
    public:
        Coder(void* buffer, u32 bufsiz);
        Coder(MtStream& stream);
        virtual ~Coder();
        bool isOverflow() const;
        void writeU8(u8 n);
        void writeS8(s8 n);
        void writeU16(u16 n);
        void writeU32(u32 n);
        void writeU64(u64 n);
        void writeS16(s16);
        void writeS32(s32 n);
        void writeS64(s64);
        void writeF32(f32 n);
        void writeF64(f64 n);
        void writeUPtr(uintptr);
        void writeSPtr(intptr);
        void write(const void* data_ptr, u32 data_size);
        void writeU32V(u32 val);
        void writeU64V(u64 val);
        void flushBit();
        void writeBit32(u32 bit, u32 width);
        void writeBit64(u64 bit, u32 width);
    private:
        MtStream& mStream;  // offset: 0x8
        MtMemoryStream mMemory;  // offset: 0x10
        u32 mBitOffset;  // offset: 0x38
        u8 mTempBuffer;  // offset: 0x3c
        bool mIsOverflow;  // offset: 0x3d
    };
}  // namespace nNetwork

namespace nNetwork {
    class Decoder
    {
        friend class nNetwork::ProtocolStandard;
        friend class nNetwork::RpcNetSystem_RouteKey;
    public:
        Decoder(void* buffer, u32 bufsiz);
        Decoder(MtStream& stream);
        ~Decoder();
        bool isDrain() const;
        u8 readU8();
        s8 readS8();
        u16 readU16();
        u32 readU32();
        u64 readU64();
        s16 readS16();
        s32 readS32();
        s64 readS64();
        f32 readF32();
        f64 readF64();
        u32 read(void* data_ptr, u32 data_size);
        u32 seek(u32 offset);
        void flushBit();
        u32 readU32V();
        u64 readU64V();
        u32 readBit32(u32 width);
        u64 readBit64(u32 width);
    private:
        void readBit();
    private:
        MtStream& mStream;  // offset: 0x0
        MtMemoryStream mMemory;  // offset: 0x8
        u32 mBitOffset;  // offset: 0x30
        u8 mTempBuffer;  // offset: 0x34
        bool mIsDrain;  // offset: 0x35
    };
}  // namespace nNetwork

inline void nNetwork::Coder::flushBit() {
    if (mBitOffset != 0) {
        writeU8(mTempBuffer);
        mBitOffset = 0;
    }
}

inline void nNetwork::Coder::write(const void* data_ptr, u32 data_size) {
    // unproven
    if (!mIsOverflow) {
        const u32 length = mStream.getLength();
        if (length < mStream.getPosition() + data_size) {
            mIsOverflow = true;
            return;
        }
    }
    mStream.write(data_ptr, data_size);
}

inline void nNetwork::Coder::writeS32(s32 n) {
    writeU32(static_cast<u32>(n));
}

inline void nNetwork::Coder::writeU8(u8 n) {
    // unproven
    if (!mIsOverflow) {
        const u32 t0 = mStream.getLength();
        if (t0 < mStream.getPosition() + 1) {
            mIsOverflow = true;
            return;
        }
    }
    mStream.write(&n, 1);
}

inline bool nNetwork::Decoder::isDrain() const {
    // unproven
    return mIsDrain;
}

inline u32 nNetwork::Decoder::read(void* data_ptr, u32 data_size) {
    // unproven
    u32 size = mStream.read(data_ptr, data_size);
    if (size != data_size) {
        mIsDrain = true;
    }
    return size;
}

inline s32 nNetwork::Decoder::readS32() {
    return static_cast<s32>(readU32());
}

inline s8 nNetwork::Decoder::readS8() {
    s8 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return val;
}

inline u8 nNetwork::Decoder::readU8() {
    // unproven
    u8 val = 0;
    if (mStream.read(&val, sizeof(val)) != sizeof(val)) {
        mIsDrain = true;
    }
    return val;
}

inline u32 nNetwork::Decoder::seek(u32 offset) {
    u32 pos = mStream.getPosition();
    u32 next = mStream.seek(offset, MtStream::ORG_CURRENT);
    if (pos + offset != next) {
        mIsDrain = true;
    }
    return next;
}
