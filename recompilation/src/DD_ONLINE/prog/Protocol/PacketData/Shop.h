#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataGoodsParam;
class CDataInnParam;
class CDataJobValueShopItemMaster;
class CDataShopParam;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataGoodsParam : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataGoodsParam();
    explicit CDataGoodsParam(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unIndex;  // offset: 0x8
    u32 m_unPrice;  // offset: 0xc
    u32 m_unStock;  // offset: 0x10
    u32 m_unMaxStock;  // offset: 0x14
    u32 m_unRequireFavorite;  // offset: 0x18
    u32 m_unItemID;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataInnParam : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataInnParam();
    explicit CDataInnParam(u32, u8, u32);
public:
    u32 m_unInnID;  // offset: 0x8
    u8 m_ucGoldType;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    static MyDTI DTI;
};

class CDataJobValueShopItemMaster : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataJobValueShopItemMaster();
    explicit CDataJobValueShopItemMaster(u8, u32, u32, b8);
public:
    u8 m_ucJobId;  // offset: 0x8
    u32 m_unItemId;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    b8 m_bIsDuplicateBlock;  // offset: 0x14
    static MyDTI DTI;
};

class CDataShopParam : public CPacketDataBase
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    explicit CDataShopParam();
    explicit CDataShopParam(u32, u8, u8, const MtTypedArray<CDataGoodsParam>&);
public:
    u32 m_unShopID;  // offset: 0x8
    u8 m_ucShopType;  // offset: 0xc
    u8 m_ucPointType;  // offset: 0xd
    MtTypedArray<CDataGoodsParam> m_GoodsParamList;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataGoodsParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGoodsParam::CDataGoodsParam() {
    this->m_unRequireFavorite = 0;
    this->m_unItemID = 0;
    this->m_unStock = 0;
    this->m_unMaxStock = 0;
    this->m_unIndex = 0;
    this->m_unPrice = 0;
}

inline void* CDataInnParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataInnParam::CDataInnParam() {
    this->m_unInnID = 0;
    this->m_ucGoldType = 0;
    this->m_unPrice = 0;
}

inline void* CDataJobValueShopItemMaster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobValueShopItemMaster::CDataJobValueShopItemMaster() {
    this->m_ucJobId = 0;
    this->m_unItemId = 0;
    this->m_unPrice = 0;
    this->m_bIsDuplicateBlock = false;
}

inline void* CDataShopParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataShopParam::CDataShopParam() : m_unShopID(0u), m_ucShopType(static_cast<u8>(0)), m_ucPointType(static_cast<u8>(0)) {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataGoodsParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGoodsParam::DTI);
}

inline void* CDataInnParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataInnParam::DTI)->memAlloc(sz, align, ::CDataInnParam::DTI.::MtDTI::getID());
}

inline void CDataInnParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataInnParam::DTI)->memFree(p_addr);
}

inline void* CDataJobValueShopItemMaster::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataJobValueShopItemMaster::DTI)->memAlloc(sz, align, ::CDataJobValueShopItemMaster::DTI.::MtDTI::getID());
}

inline void CDataJobValueShopItemMaster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataJobValueShopItemMaster::DTI)->memFree(p_addr);
}

inline void* CDataShopParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataShopParam::DTI)->memAlloc(sz, align, ::CDataShopParam::DTI.::MtDTI::getID());
}

inline void CDataShopParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataShopParam::DTI)->memFree(p_addr);
}

template <> inline int nPacket::Read<CDataGoodsParam>(CPacket& packet, CDataGoodsParam& d) {
    if (::nPacket::Read(packet, d.m_unIndex) != 0) {
        if (::nPacket::Read(packet, d.m_unPrice) != 0) {
            if (::nPacket::Read(packet, d.m_unStock) != 0) {
                if (::nPacket::Read(packet, d.m_unMaxStock) != 0) {
                    if (::nPacket::Read(packet, d.m_unRequireFavorite) != 0) {
                        return ::nPacket::Read(packet, d.m_unItemID) != 0;
                    }
                }
            }
        }
    }
    return 0;
}
