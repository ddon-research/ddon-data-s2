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
class CDataCDSUseSupportPoint;
class CDataSupportRate;
class CDataUseSupportPoint;
class CDataUseSupportPointRes;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataSupportRate : public CPacketDataBase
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
    explicit CDataSupportRate();
    explicit CDataSupportRate(u8 in_StatusType, u32 in_Rate);
public:
    u8 m_ucStatusType;  // offset: 0x8
    u32 m_unRate;  // offset: 0xc
    static MyDTI DTI;
};

class CDataUseSupportPoint : public CPacketDataBase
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
    explicit CDataUseSupportPoint();
    explicit CDataUseSupportPoint(u8 in_StatusType, u8 in_CharType, u8 in_JobType, u32 in_UsePoint, u32 in_CharID);
public:
    u8 m_ucStatusType;  // offset: 0x8
    u8 m_ucCharType;  // offset: 0x9
    u8 m_ucJobType;  // offset: 0xa
    u32 m_unUsePoint;  // offset: 0xc
    u32 m_unCharID;  // offset: 0x10
    static MyDTI DTI;
};

class CDataUseSupportPointRes : public CPacketDataBase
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
    explicit CDataUseSupportPointRes();
    explicit CDataUseSupportPointRes(const CDataUseSupportPoint&, u32, u32);
public:
    CDataUseSupportPoint m_UseSupportPoint;  // offset: 0x8
    u32 m_unAdjustPoint;  // offset: 0x20
    u32 m_unTotalPoint;  // offset: 0x24
    static MyDTI DTI;
};

class CDataCDSUseSupportPoint : public CPacketDataBase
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
    explicit CDataCDSUseSupportPoint();
    explicit CDataCDSUseSupportPoint(const CDataUseSupportPoint&, u32, u32, u32);
public:
    CDataUseSupportPoint m_UsePoint;  // offset: 0x8
    u32 m_unAddPoint;  // offset: 0x20
    u32 m_unAdjustPoint;  // offset: 0x24
    u32 m_unTotalPoint;  // offset: 0x28
    static MyDTI DTI;
};

inline void* CDataCDSUseSupportPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCDSUseSupportPoint::CDataCDSUseSupportPoint() {
    this->m_unAddPoint = 0;
    this->m_unAdjustPoint = 0;
    this->m_unTotalPoint = 0;
}

inline void* CDataSupportRate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSupportRate::CDataSupportRate() {
    this->m_ucStatusType = 0;
    this->m_unRate = 0;
}

inline void* CDataUseSupportPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUseSupportPoint::CDataUseSupportPoint() {
    this->m_ucStatusType = 0;
    this->m_ucCharType = 0;
    this->m_ucJobType = 0;
    this->m_unUsePoint = 0;
    this->m_unCharID = 0;
}

inline void* CDataUseSupportPointRes::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUseSupportPointRes::CDataUseSupportPointRes() {
    this->m_unAdjustPoint = 0;
    this->m_unTotalPoint = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataSupportRate::CDataSupportRate(u8 in_StatusType, u32 in_Rate) {
    m_ucStatusType = in_StatusType;
    m_unRate = in_Rate;
}

inline void* CDataCDSUseSupportPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCDSUseSupportPoint::DTI)->memAlloc(sz, align, ::CDataCDSUseSupportPoint::DTI.::MtDTI::getID());
}

inline void CDataCDSUseSupportPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCDSUseSupportPoint::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataSupportRate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSupportRate::DTI);
}

inline MtAllocator* CDataUseSupportPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUseSupportPoint::DTI);
}

inline MtAllocator* CDataUseSupportPointRes::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUseSupportPointRes::DTI);
}

template <> inline int nPacket::Read<CDataSupportRate>(CPacket& packet, CDataSupportRate& d) {
    if (::nPacket::Read(packet, d.m_ucStatusType) != 0) {
        return ::nPacket::Read(packet, d.m_unRate) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataUseSupportPoint>(CPacket& packet, CDataUseSupportPoint& d) {
    if (::nPacket::Read(packet, d.m_ucStatusType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCharType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJobType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unUsePoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCharID) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataUseSupportPointRes>(CPacket& packet, CDataUseSupportPointRes& d) {
    if (::nPacket::Read(packet, d.m_UseSupportPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAdjustPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unTotalPoint) == 0) {
        return 0;
    }
    return 1;
}
