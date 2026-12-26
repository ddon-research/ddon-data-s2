#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataAreaWarpPoint;
class CDataFavoriteWarpPoint;
class CDataJumpLocation;
class CDataWarpPoint;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class CDataAreaWarpPoint : public CPacketDataBase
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
    explicit CDataAreaWarpPoint();
    explicit CDataAreaWarpPoint(u32, u32, u32);
public:
    u32 m_unAreaID;  // offset: 0x8
    u32 m_unWarpPointID;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    static MyDTI DTI;
};

class CDataFavoriteWarpPoint : public CPacketDataBase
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
    explicit CDataFavoriteWarpPoint();
    explicit CDataFavoriteWarpPoint(u32 in_SlotNo, u32 in_WarpPointID, u32 in_Price);
public:
    u32 m_ulSlotNo;  // offset: 0x8
    u32 m_ulWarpPointID;  // offset: 0xc
    u32 m_unPrice;  // offset: 0x10
    static MyDTI DTI;
};

class CDataJumpLocation : public CPacketDataBase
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
    explicit CDataJumpLocation();
    explicit CDataJumpLocation(u32, u32);
public:
    u32 m_ulStageId;  // offset: 0x8
    u32 m_unStartPos;  // offset: 0xc
    static MyDTI DTI;
};

class CDataWarpPoint : public CPacketDataBase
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
    explicit CDataWarpPoint();
    explicit CDataWarpPoint(u32, u32);
public:
    u32 m_ulID;  // offset: 0x8
    u32 m_ulRimPrice;  // offset: 0xc
    static MyDTI DTI;
};

inline void* CDataAreaWarpPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaWarpPoint::CDataAreaWarpPoint() {
    this->m_unAreaID = 0;
    this->m_unWarpPointID = 0;
    this->m_unPrice = 0;
}

inline void* CDataFavoriteWarpPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFavoriteWarpPoint::CDataFavoriteWarpPoint() {
    this->m_ulSlotNo = 0;
    this->m_ulWarpPointID = 0;
    this->m_unPrice = 0;
}

inline void* CDataJumpLocation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJumpLocation::CDataJumpLocation() {
    this->m_ulStageId = 0;
    this->m_unStartPos = 0;
}

inline void* CDataWarpPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataWarpPoint::CDataWarpPoint() {
    this->m_ulID = 0;
    this->m_ulRimPrice = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataFavoriteWarpPoint::CDataFavoriteWarpPoint(u32 in_SlotNo, u32 in_WarpPointID, u32 in_Price) {
    this->m_ulSlotNo = in_SlotNo;
    this->m_ulWarpPointID = in_WarpPointID;
    this->m_unPrice = in_Price;
}

inline MtAllocator* CDataAreaWarpPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaWarpPoint::DTI);
}

inline MtAllocator* CDataFavoriteWarpPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFavoriteWarpPoint::DTI);
}

inline MtAllocator* CDataJumpLocation::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJumpLocation::DTI);
}

inline void* CDataJumpLocation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataJumpLocation::DTI)->memAlloc(sz, align, ::CDataJumpLocation::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataWarpPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWarpPoint::DTI);
}

template <> inline int nPacket::Read<CDataWarpPoint>(CPacket& packet, CDataWarpPoint& d) {
    if (::nPacket::Read(packet, d.m_ulID) != 0) {
        return ::nPacket::Read(packet, d.m_ulRimPrice) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataFavoriteWarpPoint>(CPacket& packet, CDataFavoriteWarpPoint& d) {
    if (::nPacket::Read(packet, d.m_ulSlotNo) != 0) {
        if (::nPacket::Read(packet, d.m_ulWarpPointID) != 0) {
            return ::nPacket::Read(packet, d.m_unPrice) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAreaWarpPoint>(CPacket& packet, CDataAreaWarpPoint& d) {
    if (::nPacket::Read(packet, d.m_unAreaID) != 0) {
        if (::nPacket::Read(packet, d.m_unWarpPointID) != 0) {
            return ::nPacket::Read(packet, d.m_unPrice) != 0;
        }
    }
    return 0;
}
