#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtStream.h"

// Forward declarations
class MtMemoryStream;
class MtStream;

// Declarations
namespace nNetwork { class PacketBase; }
namespace nNetwork { class PacketReader; }
namespace nNetwork { class PacketWriter; }

// Type aliases from DWARF
using s32 = int;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nNetwork {
    class PacketBase
    {
        friend class nNetwork::PacketWriter;
    public:
        enum
        {
            HASH_TYPE_NONE = 0,
            HASH_TYPE_CRC32 = 1,
            HASH_TYPE_SHA_1 = 2,
        };
    public:
        PacketBase();
        virtual ~PacketBase() {}
        u32 head() const;
    protected:
        void hmac(const u8* pbuf, u32 length, const u8* pass);
        bool check(const u8* pbuf, u32 length, const u8* pass);
        void reserve(MtStream& stream);
        void write(MtStream& stream);
        void read(MtStream& stream);
    private:
        void hash(const u8* pbuf, u32 length);
    private:
        u32 mHash[5];  // offset: 0x8
        u32 mHashLength;  // offset: 0x1c
        s32 mHashType;  // offset: 0x20
        s32 mReservePos;  // offset: 0x24
    public:
        static const u32 MAX_HASH_LENGTH = 5;
    };
}  // namespace nNetwork

namespace nNetwork {
    class PacketReader : public nNetwork::PacketBase
    {
    public:
        PacketReader(const void* data_ptr, u32 data_size);
        virtual ~PacketReader();
        MtMemoryStream& getGameStream();
        MtMemoryStream& getVoiceStream();
        s32 remain();
        bool check(const u8* pass);
    private:
        u32 mGameData;  // offset: 0x28
        MtMemoryStream mGameStream;  // offset: 0x30
        MtMemoryStream mVoiceStream;  // offset: 0x58
    };
}  // namespace nNetwork

namespace nNetwork {
    class PacketWriter : public nNetwork::PacketBase
    {
    public:
        PacketWriter(u32 length);
        virtual ~PacketWriter();
        const u8* getBuffer();
        MtMemoryStream& getGameStream();
        MtMemoryStream& getVoiceStream();
        void updatePosition();
        u32 getGameDiff();
        u32 getVoiceDiff();
        u32 usage();
        s32 space();
        void finalize(const u8* pass);
        void setNonce(u32 nonce);
        u32 getNonce() const;
    private:
        u32 mLength;  // offset: 0x28
        u32 mNonce;  // offset: 0x2c
        u32 mGamePosition;  // offset: 0x30
        u32 mVoicePosition;  // offset: 0x34
        MtMemoryStream mGameStream;  // offset: 0x38
        MtMemoryStream mVoiceStream;  // offset: 0x60
        u8 mGameBuffer[768];  // offset: 0x88
        u8 mVoiceBuffer[768];  // offset: 0x388
    public:
        static const u32 MAX_BUFFER_SIZE = 768;
    };
}  // namespace nNetwork

inline void nNetwork::PacketWriter::setNonce(u32 nonce) {
    mNonce = nonce;
}
