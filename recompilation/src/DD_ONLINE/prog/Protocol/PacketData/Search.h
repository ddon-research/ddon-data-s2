#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Community.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "Pawn.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCharacterName;
class CDataPawnCraftSkill;
class CDataPawnName;
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataCharacterSearchParameter;
class CDataPartySearchParameter;
class CDataPawnSearchParameter;
class CDataQuickMatchSearchParameter;

// Type aliases from DWARF
using CCharacterName = CDataCharacterName;
using CCharacterSearchParameter = CDataCharacterSearchParameter;
using CPawnName = CDataPawnName;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataCharacterSearchParameter : public CPacketDataBase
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
    explicit CDataCharacterSearchParameter();
    explicit CDataCharacterSearchParameter(u32, u32, u32, u8, u8, u16, u16);
public:
    u32 m_unJob;  // offset: 0x8
    u32 m_unExpMin;  // offset: 0xc
    u32 m_unExpMax;  // offset: 0x10
    u8 m_ucLevelMin;  // offset: 0x14
    u8 m_ucLevelMax;  // offset: 0x15
    u16 m_usItemRankMin;  // offset: 0x16
    u16 m_usItemRankMax;  // offset: 0x18
    static MyDTI DTI;
};

class CDataPartySearchParameter : public CPacketDataBase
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
    explicit CDataPartySearchParameter();
    explicit CDataPartySearchParameter(u32, u32, const CCharacterSearchParameter&);
public:
    u32 m_unObjectiveType1;  // offset: 0x8
    u32 m_unPlayStyle;  // offset: 0xc
    CCharacterSearchParameter m_CharacterParam;  // offset: 0x10
    static MyDTI DTI;
};

class CDataPawnSearchParameter : public CPacketDataBase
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
    explicit CDataPawnSearchParameter();
    explicit CDataPawnSearchParameter(u8, u8, const MtTypedArray<CDataPawnCraftSkill>&, u8, const CCharacterName&, const CPawnName&, const CCharacterSearchParameter&, b8, b8);
public:
    u8 m_ucCraftRankMin;  // offset: 0x8
    u8 m_ucCraftRankMax;  // offset: 0x9
    MtTypedArray<CDataPawnCraftSkill> m_CraftSkillList;  // offset: 0x10
    u8 m_ucSex;  // offset: 0x30
    CCharacterName m_OwnerCharacterName;  // offset: 0x38
    CPawnName m_PawnName;  // offset: 0x50
    CCharacterSearchParameter m_CharacterParam;  // offset: 0x60
    b8 m_bIsFriend;  // offset: 0x80
    b8 m_bIsClan;  // offset: 0x81
    static MyDTI DTI;
};

class CDataQuickMatchSearchParameter : public CPacketDataBase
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
    explicit CDataQuickMatchSearchParameter();
    explicit CDataQuickMatchSearchParameter(u32, u32, b8, b8, b8);
public:
    u32 m_unObjectiveType1;  // offset: 0x8
    u32 m_unObjectiveType2;  // offset: 0xc
    b8 m_bIsPawnJoin;  // offset: 0x10
    b8 m_bIsPartyBalance;  // offset: 0x11
    b8 m_bIsLevelBalance;  // offset: 0x12
    static MyDTI DTI;
};

inline void* CDataCharacterSearchParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCharacterSearchParameter::CDataCharacterSearchParameter() {
    this->m_usItemRankMax = 0;
    this->m_unExpMax = 0;
    this->m_ucLevelMin = 0;
    this->m_ucLevelMax = 0;
    this->m_usItemRankMin = 0;
    this->m_unJob = 0;
    this->m_unExpMin = 0;
}

inline void* CDataPartySearchParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartySearchParameter::CDataPartySearchParameter() : m_unObjectiveType1(0u), m_unPlayStyle(0u) {
}

inline void* CDataPawnSearchParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnSearchParameter::CDataPawnSearchParameter() {
    this->m_ucCraftRankMin = 0;
    this->m_ucCraftRankMax = 0;
    this->m_ucSex = 0;
    this->m_bIsFriend = false;
    this->m_bIsClan = false;
}

inline void* CDataQuickMatchSearchParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuickMatchSearchParameter::CDataQuickMatchSearchParameter() {
    this->m_bIsLevelBalance = false;
    this->m_bIsPawnJoin = false;
    this->m_bIsPartyBalance = false;
    this->m_unObjectiveType1 = 0;
    this->m_unObjectiveType2 = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline MtAllocator* CDataCharacterSearchParameter::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterSearchParameter::DTI);
}

inline void* CDataCharacterSearchParameter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCharacterSearchParameter::DTI)->memAlloc(sz, align, ::CDataCharacterSearchParameter::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPartySearchParameter::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartySearchParameter::DTI);
}

inline void* CDataPartySearchParameter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartySearchParameter::DTI)->memAlloc(sz, align, ::CDataPartySearchParameter::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnSearchParameter::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnSearchParameter::DTI);
}

inline void* CDataPawnSearchParameter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnSearchParameter::DTI)->memAlloc(sz, align, ::CDataPawnSearchParameter::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuickMatchSearchParameter::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuickMatchSearchParameter::DTI);
}

inline void* CDataQuickMatchSearchParameter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuickMatchSearchParameter::DTI)->memAlloc(sz, align, ::CDataQuickMatchSearchParameter::DTI.::MtDTI::getID());
}

template <>
inline int nPacket::Write<CDataCharacterSearchParameter>(CPacket& packet, const CDataCharacterSearchParameter& d) {
    if (::nPacket::Write(packet, d.m_unJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unExpMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unExpMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucLevelMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucLevelMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usItemRankMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usItemRankMax) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Write<CDataPawnSearchParameter>(CPacket& packet, const CDataPawnSearchParameter& d) {
    if (::nPacket::Write(packet, d.m_ucCraftRankMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCraftRankMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CraftSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucSex) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_OwnerCharacterName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_PawnName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterParam) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsFriend) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsClan) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}
