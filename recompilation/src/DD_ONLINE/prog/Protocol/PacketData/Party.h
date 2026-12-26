#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Community.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCharacterListElement;
class CDataCommunityCharacterBaseInfo;
class MtAllocator;
class MtDTI;
class MtObject;

namespace nParty {
    enum E_JOIN_STATE
    {
        JOIN_STATE_NONE = 0,
        JOIN_STATE_PREPARE = 1,
        JOIN_STATE_ON = 2,
    };
}  // namespace nParty

// Declarations
class CDataPartyListInfo;
class CDataPartyMember;
class CDataPartyMemberMaxNum;
class CDataPartyMemberMinimum;

// Type aliases from DWARF
using CCharacterListElement = CDataCharacterListElement;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using b8 = bool;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataPartyMember : public CPacketDataBase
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
    explicit CDataPartyMember();
    explicit CDataPartyMember(const CCharacterListElement&, u8, s32, u32, b8, b8, b8, u8, u8);
public:
    CCharacterListElement m_CharacterListElement;  // offset: 0x8
    u8 m_ucMemberType;  // offset: 0x70
    s32 m_nMemberIndex;  // offset: 0x74
    u32 m_unPawnId;  // offset: 0x78
    b8 m_bIsLeader;  // offset: 0x7c
    b8 m_bIsPawn;  // offset: 0x7d
    b8 m_bIsPlayEntry;  // offset: 0x7e
    u8 m_ucJoinState;  // offset: 0x7f
    u8 m_ucAnyValueList[8];  // offset: 0x80
    u8 m_ucSessionStatus;  // offset: 0x88
    static MyDTI DTI;
};

class CDataPartyMemberMaxNum : public CPacketDataBase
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
    explicit CDataPartyMemberMaxNum();
    explicit CDataPartyMemberMaxNum(u32, u32);
public:
    u32 m_unContentType;  // offset: 0x8
    u32 m_unNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPartyMemberMinimum : public CPacketDataBase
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
    explicit CDataPartyMemberMinimum();
    explicit CDataPartyMemberMinimum(const CCommunityCharacterBaseInfo& in_CommunityCharacterBaseInfo, u8 in_MemberType, s32 in_MemberIndex, u32 in_PawnId, b8 in_IsLeader, b8 in_IsPawn);
public:
    CCommunityCharacterBaseInfo m_CommunityCharacterBaseInfo;  // offset: 0x8
    u8 m_ucMemberType;  // offset: 0x38
    s32 m_nMemberIndex;  // offset: 0x3c
    u32 m_unPawnId;  // offset: 0x40
    b8 m_bIsLeader;  // offset: 0x44
    b8 m_bIsPawn;  // offset: 0x45
    static MyDTI DTI;
};

class CDataPartyListInfo : public CPacketDataBase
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
    explicit CDataPartyListInfo();
    explicit CDataPartyListInfo(u32, u32, const MtTypedArray<CDataPartyMember>&, u32, u64);
public:
    u32 m_unServerId;  // offset: 0x8
    u32 m_unPartyId;  // offset: 0xc
    MtTypedArray<CDataPartyMember> m_MemberList;  // offset: 0x10
    u32 m_unSequence;  // offset: 0x30
    u64 m_ullContentNumber;  // offset: 0x38
    static MyDTI DTI;
};

inline void* CDataPartyListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartyListInfo::CDataPartyListInfo() : m_unServerId(0u), m_unPartyId(0u) {
    this->m_unSequence = 0;
    this->m_ullContentNumber = 0;
}

inline void* CDataPartyMember::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartyMember::CDataPartyMember() {
    this->m_ucMemberType = 0;
    this->m_ucSessionStatus = 0;
    this->m_ucAnyValueList[4] = 0;
    this->m_ucAnyValueList[5] = 0;
    this->m_ucAnyValueList[6] = 0;
    this->m_ucAnyValueList[7] = 0;
    this->m_bIsLeader = false;
    this->m_bIsPawn = false;
    this->m_bIsPlayEntry = false;
    this->m_ucJoinState = 0;
    this->m_ucAnyValueList[0] = 0;
    this->m_ucAnyValueList[1] = 0;
    this->m_ucAnyValueList[2] = 0;
    this->m_ucAnyValueList[3] = 0;
    this->m_nMemberIndex = 0;
    this->m_unPawnId = 0;
}

inline void* CDataPartyMemberMaxNum::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartyMemberMaxNum::CDataPartyMemberMaxNum() {
    this->m_unContentType = 0;
    this->m_unNum = 0;
}

inline void* CDataPartyMemberMinimum::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartyMemberMinimum::CDataPartyMemberMinimum() {
    this->m_ucMemberType = 0;
    this->m_bIsLeader = false;
    this->m_bIsPawn = false;
    this->m_nMemberIndex = 0;
    this->m_unPawnId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataPartyMemberMinimum::CDataPartyMemberMinimum(const CCommunityCharacterBaseInfo& in_CommunityCharacterBaseInfo, u8 in_MemberType, s32 in_MemberIndex, u32 in_PawnId, b8 in_IsLeader, b8 in_IsPawn) : m_CommunityCharacterBaseInfo(in_CommunityCharacterBaseInfo), m_ucMemberType(in_MemberType), m_nMemberIndex(in_MemberIndex), m_unPawnId(in_PawnId), m_bIsLeader(in_IsLeader), m_bIsPawn(in_IsPawn) {
}

inline MtAllocator* CDataPartyListInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyListInfo::DTI);
}

inline MtAllocator* CDataPartyMember::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyMember::DTI);
}

inline MtAllocator* CDataPartyMemberMaxNum::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyMemberMaxNum::DTI);
}

inline MtAllocator* CDataPartyMemberMinimum::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyMemberMinimum::DTI);
}

template <>
inline int nPacket::Read<CDataPartyMember>(CPacket& packet, CDataPartyMember& d) {
    if (::nPacket::Read(packet, d.m_CharacterListElement) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMemberType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nMemberIndex) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unPawnId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsLeader) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsPawn) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsPlayEntry) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJoinState) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucAnyValueList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucSessionStatus) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataPartyListInfo>(CPacket& packet, CDataPartyListInfo& d) {
    if (::nPacket::Read(packet, d.m_unServerId) != 0) {
        if (::nPacket::Read(packet, d.m_unPartyId) != 0) {
            if (::nPacket::Read(packet, d.m_MemberList) != 0) {
                if (::nPacket::Read(packet, d.m_unSequence) != 0) {
                    return ::nPacket::Read(packet, d.m_ullContentNumber) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataPartyMemberMinimum>(CPacket& packet, CDataPartyMemberMinimum& d) {
    if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_unCharacterID) != 0) {
        if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_wstrClanName) != 0) {
                    if (::nPacket::Read(packet, d.m_ucMemberType) != 0) {
                        if (::nPacket::Read(packet, d.m_nMemberIndex) != 0) {
                            if (::nPacket::Read(packet, d.m_unPawnId) != 0) {
                                if (::nPacket::Read(packet, d.m_bIsLeader) != 0) {
                                    return ::nPacket::Read(packet, d.m_bIsPawn) != 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPartyMemberMaxNum>(CPacket& packet, CDataPartyMemberMaxNum& d) {
    if (::nPacket::Read(packet, d.m_unContentType) != 0) {
        return ::nPacket::Read(packet, d.m_unNum) != 0;
    }
    return 0;
}
