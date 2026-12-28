#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtAllocator.h"

// Forward declarations
class MtAllocator;
class MtBlockAllocator;
class MtCipher;
class MtCipherStream;
class MtCriticalSection;
class MtDTI;
class MtDataReader;
class MtDataWriter;
class MtDefaultAllocator;
class MtFile;
class MtHeapAllocator;
namespace MtMemoryAllocator { class Initializer; }
class MtMemoryCachedStream;
class MtMemoryStream;
namespace MtNet { namespace Utility { namespace PS4 { class Json; } } }
class MtObject;
class MtVirtualAllocator;
class cBVHCollision;
class cBrowserRenderDevicePS4;
class cGUIUtility;
class cGeneralPointPtr;
class cpChain;
namespace nDraw { class DepthStencilView; }

namespace nDraw { class Texture; }
namespace nDraw { class IndexBuffer; }
namespace nDraw { class Texture; }
namespace nDraw { class VertexBuffer; }
namespace nNetMsg { class cDecoder; }
namespace nNetMsgData { namespace Base { struct stMsgBaseData; } }
namespace nNetMsgData { namespace Head { struct stMsgHead; } }
namespace nNetwork { class Decoder; }
namespace nNetwork { class ProtocolStandard; }
namespace nUserSession { class CPacket_S2C_LOBBY_DATA_MSG_NOTICE; }
namespace nUserSession { class CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE; }
namespace nUserSession { class CPacket_S2C_RECV_BINARY_MSG_NOTICE; }
class rArchive;
class rDynamicSbc;
class rEffect2D;
class rEffectAnim;
class rEffectList;
class rEffectStrip;
class rFacialAnimation;
class rMetaSetXml;
class rVertices;
class rVibration;
class sBrowser;
class sCapture;
class sItemManager;
class sMain;
class sRender;
class sSavedata;
class sScene;
class sScreenShot;
class uMetaSet;
class uMovie;
class uSoundOcclusion;

// Declarations
class MtMemory;

// Type aliases from DWARF
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

// Functions the classes below befriend, declared first
namespace MtMemoryAllocator { MtAllocator* getAllocator(const MtDTI& dti); }
namespace MtMemoryAllocator { void setMtMemoryAllocator(const Initializer& init); }
namespace nNetMsgData { namespace Base { stMsgBaseData* deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec); } }
namespace nNetMsgData { namespace Base { void freeData(stMsgBaseData* pData); } }
namespace nNetMsgData { namespace Head { stMsgHead* deserialize(nNetwork::Decoder& dec); } }
namespace nNetMsgData { namespace Head { void freeData(stMsgHead* pData); } }

class MtMemory
{

    friend class rZone;
    friend class MtAllocator;
    friend class MtBlockAllocator;
    friend class MtCipher;
    friend class MtCipherStream;
    friend class MtDataReader;
    friend class MtDataWriter;
    friend class MtFile;
    friend class MtHeapAllocator;
    friend class MtMemoryAllocator::Initializer;
    friend MtAllocator* MtMemoryAllocator::getAllocator(const MtDTI& dti);
    friend void MtMemoryAllocator::setMtMemoryAllocator(const MtMemoryAllocator::Initializer& init);
    friend class MtMemoryCachedStream;
    friend class MtMemoryStream;
    friend class MtNet::Utility::PS4::Json;
    friend class MtObject;
    friend class MtVirtualAllocator;
    friend class cBVHCollision;
    friend class cBrowserRenderDevicePS4;
    friend class cGUIUtility;
    friend class cGeneralPointPtr;
    friend class cpChain;
    friend class nDraw::DepthStencilView;

    friend class nDraw::Texture;
    friend class nDraw::IndexBuffer;
    friend class nDraw::Texture;
    friend class nDraw::VertexBuffer;
    friend nNetMsgData::Base::stMsgBaseData* nNetMsgData::Base::deserialize(const nNetMsgData::Head::stMsgHead& head, nNetMsg::cDecoder& dec);
    friend void nNetMsgData::Base::freeData(nNetMsgData::Base::stMsgBaseData* pData);
    friend nNetMsgData::Head::stMsgHead* nNetMsgData::Head::deserialize(nNetwork::Decoder& dec);
    friend void nNetMsgData::Head::freeData(nNetMsgData::Head::stMsgHead* pData);
    friend class nNetwork::ProtocolStandard;
    friend class nUserSession::CPacket_S2C_LOBBY_DATA_MSG_NOTICE;
    friend class nUserSession::CPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE;
    friend class nUserSession::CPacket_S2C_RECV_BINARY_MSG_NOTICE;
    friend class rArchive;

    friend class rSoundReverb;
    friend class rDynamicSbc;
    friend class rEffect2D;
    friend class rEffectAnim;
    friend class rEffectList;
    friend class rEffectStrip;
    friend class rFacialAnimation;
    friend class rMetaSetXml;
    friend class rVertices;

    friend class rDeformWeightMap;
    friend class rVibration;

    friend class cBVHCollision;
    friend class sBrowser;
    friend class sCapture;
    friend class sItemManager;
    friend class sMain;
    friend class sRender;
    friend class sSavedata;
    friend class sScene;
    friend class sScreenShot;
    friend class uMetaSet;
    friend class uMovie;
    friend class uSoundOcclusion;
public:
    static void terminateAllocator();
    static u32 getAllocatorNum();
    static MtAllocator* getAllocatorIndex(u32 index);
    static MtAllocator* getAllocator(u32 alloc_type);
    static void setAllocator(u32 alloc_type, MtAllocator* p_alloc);
    static MtAllocator* getDefaultAllocator();
    static void* memAlloc(MtAllocator::TYPE type, size_t size);
    static void memFree(MtAllocator::TYPE type, void* ptr, void* misc);
    static size_t getTotalSize();
    static size_t getAvailSize();
    static size_t getAvailAllocatorSize();
    static void clear(void* padr, size_t size);
    static void clear128(void* padr, size_t size);
    static void set(void* padr, s32 value, size_t size);
    static void set128(void*, s32, size_t);
    static void copy(void* pdst, const void* psrc, size_t size);
    static void copy128(void*, const void*, size_t);
    static void move(void* pdst, const void* psrc, size_t size);
    static bool equal(const void* a, const void* b, size_t size);
private:
    static void attach(MtAllocator* pa);
    static void detach(MtAllocator* pa);
    MtMemory();
    ~MtMemory();
private:
    MtDefaultAllocator mDefaultAllocator;  // offset: 0x0
    static MtMemory mInstance;
    static MtCriticalSection mCS;
    static u32 mAllocatorNum;
    static MtAllocator* mpAllocator[64];
    static MtAllocator* mpAllocatorType[64];
    static u64 mMemoryLeakFlag;
};

inline MtAllocator* MtMemory::getAllocator(u32 alloc_type) {
    return mpAllocatorType[alloc_type];
}

#include <string.h>
inline void MtMemory::clear(void* padr, size_t size) {
    memset(padr, 0, size);
}

inline void MtMemory::copy(void* pdst, const void* psrc, size_t size) {
    memcpy(pdst, psrc, size);
}

inline bool MtMemory::equal(const void* a, const void* b, size_t size) {
    const u64* t0 = static_cast<const u64*>(a);
    const u64* t1 = static_cast<const u64*>(b);
    size_t t2 = size / sizeof(u64);
    for (u32 i = 0; i < t2; i++) {
        if (t0[i] != t1[i]) {
            return false;
        }
    }
    const unsigned char* t3 = reinterpret_cast<const unsigned char*>(t0 + t2);
    const unsigned char* t4 = reinterpret_cast<const unsigned char*>(t1 + t2);
    size_t t5 = size % sizeof(u64);
    for (u32 i = 0; i < t5; i++) {
        if (t3[i] != t4[i]) {
            return false;
        }
    }
    return true;
}

inline MtAllocator* MtMemory::getAllocatorIndex(u32 index) {
    return mpAllocator[index];
}

inline u32 MtMemory::getAllocatorNum() {
    return mAllocatorNum;
}

inline void MtMemory::set(void* padr, s32 value, size_t size) {
    memset(padr, value, size);
}

inline void MtMemory::setAllocator(u32 alloc_type, MtAllocator* p_alloc) {
    mpAllocatorType[alloc_type] = p_alloc;
}
