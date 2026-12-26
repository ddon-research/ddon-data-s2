#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace nDraw { class Resource; }
namespace nNetwork { class PacketBase; }

// Declarations
class MtCRC;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;

class MtCRC
{
    friend class nDraw::Resource;
    friend class nNetwork::PacketBase;
public:
    static u32 getCRC(MT_CTSTR str, u32 crc32);
    static u32 getCRC32C(MT_CTSTR str, u32 crc32);
    static u32 getCRC32K(MT_CTSTR str, u32 crc32);
    static u32 getCRC(const void* pbuf, u32 bytes, u32 crc32);
    static u32 getCRC32C(const void* pbuf, u32 bytes, u32 crc32);
    static u32 getCRC32K(const void* pbuf, u32 bytes, u32 crc32);
    static u32 getHashBlock32(const u32* pbuf, u32 bytes, u32 crc32);
    static u32 getCRCwithCheck(MT_CTSTR str, u32 crc32);
    static u32 getCRC32CwithCheck(MT_CTSTR str, u32 crc32);
    static u32 getCRC32KwithCheck(MT_CTSTR str, u32 crc32);
    static u32 getCRCwithCheck(const void* pbuf, u32 bytes, u32 crc32);
    static u32 getCRC32CwithCheck(const void* pbuf, u32 bytes, u32 crc32);
    static u32 getCRC32KwithCheck(const void* pbuf, u32 bytes, u32 crc32);
private:
    MtCRC();
    virtual ~MtCRC() {}
private:
    static const u32 mCRCtable[256];
    static const u32 mCRC32Ctable[256];
    static const u32 mCRC32Ktable[256];
};

inline MtCRC::MtCRC() {
}

inline u32 MtCRC::getCRC(const void* pbuf, u32 bytes, u32 crc32) {
    const u32* pdata = static_cast<const u32*>(pbuf);
    for (u32 i = 0; i < bytes / sizeof(u32); i++) {
        const u32 data = __builtin_bswap32(pdata[i]);
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 & 0xFF) ^ (data >> 24)];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ (data >> 16)) & 0xFF];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ (data >> 8)) & 0xFF];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ data) & 0xFF];
    }
    return crc32;
}

inline u32 MtCRC::getHashBlock32(const u32* pbuf, u32 bytes, u32 crc32) {
    for (u32 i = 0; i < bytes / sizeof(u32); i++) {
        u32 t0 = pbuf[i];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 & 0xFF) ^ (t0 >> 24)];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ (t0 >> 16)) & 0xFF];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ (t0 >> 8)) & 0xFF];
        crc32 = (crc32 >> 8) ^ mCRCtable[(crc32 ^ t0) & 0xFF];
    }
    return crc32;
}
