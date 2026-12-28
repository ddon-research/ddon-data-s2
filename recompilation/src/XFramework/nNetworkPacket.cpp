// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nNetworkPacket.h"
#include "../MT/MtCRC.h"
#include "../MT/MtStream.h"
#include "nNetworkCoder.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nNetwork::PacketBase::hash(const u8* pbuf, u32 length) {
    if (mHashType == HASH_TYPE_CRC32) {
        u32 t0 = 0xffffffff;
        if ((length & 3) != 0) {
            const u8* t1 = pbuf;
            u32 t2 = length;
            while (t2 != 0) {
                t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 & 0xff) ^ *t1++];
                t2--;
            }
        } else {
            const u32* t1 = reinterpret_cast<const u32*>(pbuf);
            const u32 t2 = length >> 2;
            for (u32 t3 = 0; t3 < t2; t3++) {
                const u32 t4 = __builtin_bswap32(t1[t3]);
                t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 & 0xff) ^ (t4 >> 24)];
                t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ (t4 >> 16)) & 0xff];
                t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ (t4 >> 8)) & 0xff];
                t0 = (t0 >> 8) ^ MtCRC::mCRCtable[(t0 ^ t4) & 0xff];
            }
        }
        mHash[0] = t0;
        for (u32 i = 1; i < 5; i++) {
            mHash[i] = 0;
        }
    } else {
        for (u32 i = 0; i < 5; i++) {
            mHash[i] = 0;
        }
    }
}

void nNetwork::PacketBase::hmac(const u8* pbuf, u32 length, const u8* pass) {
    u8 buf[2048];
    memcpy(buf, pass, 64);
    for (u32 i = 0; i < 64; i++) {
        buf[i] ^= 0x36;
    }
    memcpy(&buf[64], pbuf, length);
    hash(buf, length + 64);
    memcpy(buf, pass, 64);
    for (u32 i = 0; i < 64; i++) {
        buf[i] ^= 0x5c;
    }
    memcpy(&buf[64], &mHash, sizeof(mHash));
    hash(buf, sizeof(mHash) + 64);
}

nNetwork::PacketReader::PacketReader(const void* data_ptr, u32 data_size) : mGameStream(const_cast<void*>(data_ptr), data_size, 1u), mVoiceStream(const_cast<void*>(data_ptr), data_size, 1u) {
    mGameData = data_size;
}

nNetwork::PacketReader::~PacketReader() {
}

MtMemoryStream& nNetwork::PacketReader::getGameStream() {
    return mGameStream;
}

MtMemoryStream& nNetwork::PacketReader::getVoiceStream() {
    return mGameStream;
}

bool nNetwork::PacketReader::check(const u8* pass) {
    u8* buf = mGameStream.mBuffer + mGameStream.getPosition();
    u32 rand = *buf++;
    rand |= *buf++ << 8;
    rand = rand * 0xfc21 + 0x1a2b;
    for (u32 i = 2; i < mGameData; ++i) {
        rand = (rand & 0xffff) * 0xfc21 + (rand >> 16);
        *buf++ ^= rand;
    }
    read(mGameStream);
    return PacketBase::check(mGameStream.mBuffer + mGameStream.getPosition(), mGameStream.mLength - mGameStream.getPosition(), pass);
}

s32 nNetwork::PacketReader::remain() {
    u32 t0 = mGameData;
    return static_cast<s32>(t0 - mGameStream.::MtMemoryStream::getPosition());
}

nNetwork::PacketWriter::PacketWriter(u32 length) : mGameStream(mGameBuffer, sizeof(mGameBuffer), 2u), mVoiceStream(mVoiceBuffer, sizeof(mVoiceBuffer), 2u) {
    mLength = length;
    mNonce = 0;
    reserve(mGameStream);
}

nNetwork::PacketWriter::~PacketWriter() {
}

MtMemoryStream& nNetwork::PacketWriter::getGameStream() {
    return mGameStream;
}

MtMemoryStream& nNetwork::PacketWriter::getVoiceStream() {
    return mGameStream;
}

void nNetwork::PacketWriter::updatePosition() {
    mGamePosition = mGameStream.::MtMemoryStream::getPosition();
    mVoicePosition = mVoiceStream.::MtMemoryStream::getPosition();
}

u32 nNetwork::PacketWriter::getGameDiff() {
    return mGameStream.::MtMemoryStream::getPosition() - mGamePosition;
}

u32 nNetwork::PacketWriter::getVoiceDiff() {
    return mVoiceStream.::MtMemoryStream::getPosition() - mVoicePosition;
}

u32 nNetwork::PacketWriter::usage() {
    u32 t0 = mGameStream.::MtMemoryStream::getPosition();
    return (t0 + mVoiceStream.::MtMemoryStream::getPosition()) + 7u;
}

s32 nNetwork::PacketWriter::space() {
    u32 t0 = mLength;
    u32 t1 = mGameStream.::MtMemoryStream::getPosition();
    return static_cast<s32>(((t0 - t1) - mVoiceStream.::MtMemoryStream::getPosition()) - 7u);
}

void nNetwork::PacketWriter::finalize(const u8* pass) {
    u32 game = (mGameStream.getPosition() + 7) & 0xfffffff8u;
    u32 pad = game - mGameStream.getPosition();
    for (u32 i = 0; i < pad; i++) {
        u8 val = mNonce >> ((i * 8) & 24);
        mGameStream.write(&val, 1);
    }
    u32 voice = mVoiceStream.getPosition();
    memcpy(mGameBuffer + game, mVoiceBuffer, voice);
    hmac(mGameBuffer + mHashLength * 4, voice + game - mHashLength * 4, pass);
    write(mGameStream);
    u8 temp[768];
    temp[0] = mGameBuffer[0];
    temp[1] = mGameBuffer[1];
    u32 rand = (mGameBuffer[1] << 8 | mGameBuffer[0]) * 0xfc21 + 0x1a2b;
    for (u32 i = 2; i < game; i++) {
        rand = (rand & 0xffff) * 0xfc21 + (rand >> 16);
        temp[i] = mGameBuffer[i] ^ rand;
    }
    mGameStream.seek(0, MtStream::ORG_BEGIN);
    mGameStream.write(temp, game);
    mGameStream.write(mVoiceBuffer, voice);
    mLength = mGameStream.getPosition();
}

inline nNetwork::PacketBase::PacketBase() : mHashLength(1), mHashType(HASH_TYPE_CRC32), mReservePos(-1) {
    memset(mHash, 0, sizeof(mHash));
}

inline bool nNetwork::PacketBase::check(const u8* pbuf, u32 length, const u8* pass) {
    const u32 received[5] = { mHash[0], mHash[1], mHash[2], mHash[3], mHash[4] };
    hmac(pbuf, length, pass);
    for (u32 i = 0; i < mHashLength; ++i) {
        if (received[i] != mHash[i]) {
            return false;
        }
    }
    return true;
}

inline void nNetwork::PacketBase::read(MtStream& stream) {
    nNetwork::Decoder decoder(stream);
    for (u32 i = 0; i < mHashLength; ++i) {
        mHash[i] = decoder.readU32();
    }
}

inline void nNetwork::PacketBase::reserve(MtStream& stream) {
    mReservePos = stream.getPosition();
    stream.seek(mHashLength * 4, MtStream::ORG_CURRENT);
}

inline void nNetwork::PacketBase::write(MtStream& stream) {
    // unproven
    s32 pos = -1;
    if (mReservePos >= 0) {
        pos = stream.getPosition();
        stream.seek(mReservePos, MtStream::ORG_BEGIN);
    }
    {
        nNetwork::Coder coder(stream);
        for (u32 i = 0; i < mHashLength; i++) {
            coder.writeU32(mHash[i]);
        }
    }
    if (pos >= 0) {
        stream.seek(pos, MtStream::ORG_BEGIN);
    }
}

