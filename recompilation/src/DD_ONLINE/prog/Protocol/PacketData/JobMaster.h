#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class CDataEquipItemInfo;
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataActiveJobOrder;
class CDataJobChangeInfo;
class CDataJobOrderProgress;
class CDataPawnJobChangeInfo;
class CDataReleaseElement;

// Type aliases from DWARF
using JobOrderProgressVec = MtTypedArray<CDataJobOrderProgress>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataJobChangeInfo : public CPacketDataBase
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
    explicit CDataJobChangeInfo();
    explicit CDataJobChangeInfo(u8, const MtTypedArray<CDataEquipItemInfo>&);
public:
    u8 m_ucJobID;  // offset: 0x8
    MtTypedArray<CDataEquipItemInfo> m_EquipItemList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataJobOrderProgress : public CPacketDataBase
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
    explicit CDataJobOrderProgress();
    explicit CDataJobOrderProgress(u8, u32, u32, u32, u32);
public:
    u8 m_ucConditionType;  // offset: 0x8
    u32 m_unTargetID;  // offset: 0xc
    u32 m_unTargetRank;  // offset: 0x10
    u32 m_unTargetNum;  // offset: 0x14
    u32 m_unCurrentNum;  // offset: 0x18
    static MyDTI DTI;
};

class CDataPawnJobChangeInfo : public CPacketDataBase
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
    explicit CDataPawnJobChangeInfo();
    explicit CDataPawnJobChangeInfo(u8, u32, const MtTypedArray<CDataJobChangeInfo>&, const MtTypedArray<CDataJobChangeInfo>&);
public:
    u8 m_ucSlotNo;  // offset: 0x8
    u32 m_unPawnId;  // offset: 0xc
    MtTypedArray<CDataJobChangeInfo> m_JobChangeInfoList;  // offset: 0x10
    MtTypedArray<CDataJobChangeInfo> m_JobReleaseInfoList;  // offset: 0x30
    static MyDTI DTI;
};

class CDataReleaseElement : public CPacketDataBase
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
    explicit CDataReleaseElement();
    explicit CDataReleaseElement(u8, u32, u8);
public:
    u8 m_ucReleaseType;  // offset: 0x8
    u32 m_unReleaseID;  // offset: 0xc
    u8 m_ucReleaseLv;  // offset: 0x10
    static MyDTI DTI;
};

class CDataActiveJobOrder : public CPacketDataBase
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
    explicit CDataActiveJobOrder();
    explicit CDataActiveJobOrder(u8, u32, u8, const JobOrderProgressVec&);
public:
    u8 m_ucReleaseType;  // offset: 0x8
    u32 m_unReleaseID;  // offset: 0xc
    u8 m_ucReleaseLv;  // offset: 0x10
    JobOrderProgressVec m_JobOrderProgressList;  // offset: 0x18
    static MyDTI DTI;
};

inline void* CDataActiveJobOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataActiveJobOrder::CDataActiveJobOrder() : m_ucReleaseType(static_cast<u8>(0)), m_unReleaseID(0u), m_ucReleaseLv(static_cast<u8>(0)) {
}

inline void* CDataJobChangeInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobChangeInfo::CDataJobChangeInfo() : m_ucJobID(static_cast<u8>(0)) {
}

inline void* CDataJobOrderProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataJobOrderProgress::CDataJobOrderProgress() {
    this->m_ucConditionType = 0;
    this->m_unTargetNum = 0;
    this->m_unCurrentNum = 0;
    this->m_unTargetID = 0;
    this->m_unTargetRank = 0;
}

inline void* CDataPawnJobChangeInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataReleaseElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataReleaseElement::CDataReleaseElement() {
    this->m_ucReleaseType = 0;
    this->m_unReleaseID = 0;
    this->m_ucReleaseLv = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataPawnJobChangeInfo::CDataPawnJobChangeInfo() : m_ucSlotNo(0), m_unPawnId(0) {
}

inline MtAllocator* CDataActiveJobOrder::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataActiveJobOrder::DTI);
}

inline MtAllocator* CDataJobChangeInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobChangeInfo::DTI);
}

inline MtAllocator* CDataJobOrderProgress::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataJobOrderProgress::DTI);
}

inline MtAllocator* CDataPawnJobChangeInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnJobChangeInfo::DTI);
}

inline MtAllocator* CDataReleaseElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataReleaseElement::DTI);
}

template <> inline int nPacket::Read<CDataJobOrderProgress>(CPacket& packet, CDataJobOrderProgress& d) {
    if (::nPacket::Read(packet, d.m_ucConditionType) != 0) {
        if (::nPacket::Read(packet, d.m_unTargetID) != 0) {
            if (::nPacket::Read(packet, d.m_unTargetRank) != 0) {
                if (::nPacket::Read(packet, d.m_unTargetNum) != 0) {
                    return ::nPacket::Read(packet, d.m_unCurrentNum) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataReleaseElement>(CPacket& packet, CDataReleaseElement& d) {
    if (::nPacket::Read(packet, d.m_ucReleaseType) != 0) {
        if (::nPacket::Read(packet, d.m_unReleaseID) != 0) {
            return ::nPacket::Read(packet, d.m_ucReleaseLv) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataActiveJobOrder>(CPacket& packet, CDataActiveJobOrder& d) {
    if (::nPacket::Read(packet, d.m_ucReleaseType) != 0) {
        if (::nPacket::Read(packet, d.m_unReleaseID) != 0) {
            if (::nPacket::Read(packet, d.m_ucReleaseLv) != 0) {
                return ::nPacket::Read(packet, d.m_JobOrderProgressList) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataJobChangeInfo>(CPacket& packet, CDataJobChangeInfo& d) {
    if (::nPacket::Read(packet, d.m_ucJobID) != 0) {
        return ::nPacket::Read(packet, d.m_EquipItemList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPawnJobChangeInfo>(CPacket& packet, CDataPawnJobChangeInfo& d) {
    if (::nPacket::Read(packet, d.m_ucSlotNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unPawnId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_JobChangeInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_JobReleaseInfoList) == 0) {
        return 0;
    }
    return 1;
}
