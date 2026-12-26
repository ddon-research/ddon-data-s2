#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Common.h"
#include "Community.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCharacterListElement;
class CDataCommonU8;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataEntryBoardItemSearchParameter;
class CDataEntryItem;
class CDataEntryItemParam;
class CDataEntryMemberData;
class CDataEntryRecruitData;
class CDataEntryRecruitJob;

// Type aliases from DWARF
using CCharacterListElement = CDataCharacterListElement;
using CEntryItemParam = CDataEntryItemParam;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataEntryBoardItemSearchParameter : public CPacketDataBase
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
    explicit CDataEntryBoardItemSearchParameter();
    explicit CDataEntryBoardItemSearchParameter(const MtTypedArray<CDataCommonU8>&, const char*, const char*, b8, u32, u32, u32, b8, u32, u32);
public:
    MtTypedArray<CDataCommonU8> m_SearchGroups;  // offset: 0x8
    MtString m_wstrFirstName;  // offset: 0x28
    MtString m_wstrLastName;  // offset: 0x30
    b8 m_bRankSetting;  // offset: 0x38
    u32 m_unRankMin;  // offset: 0x3c
    u32 m_unRankMax;  // offset: 0x40
    u32 m_unJob;  // offset: 0x44
    b8 m_bIsNoPassword;  // offset: 0x48
    u32 m_unRequiredItemRankMin;  // offset: 0x4c
    u32 m_unRequiredItemRankMax;  // offset: 0x50
    static MyDTI DTI;
};

class CDataEntryMemberData : public CPacketDataBase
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
    explicit CDataEntryMemberData();
    explicit CDataEntryMemberData(u16, b8, const CCharacterListElement&);
public:
    u16 m_usID;  // offset: 0x8
    b8 m_bIsReady;  // offset: 0xa
    CCharacterListElement m_CharacterListElement;  // offset: 0x10
    static MyDTI DTI;
};

class CDataEntryRecruitJob : public CPacketDataBase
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
    explicit CDataEntryRecruitJob();
    explicit CDataEntryRecruitJob(u8);
public:
    u8 m_ucjob;  // offset: 0x8
    static MyDTI DTI;
};

class CDataEntryRecruitData : public CPacketDataBase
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
    explicit CDataEntryRecruitData();
    explicit CDataEntryRecruitData(u16, const MtTypedArray<CDataEntryRecruitJob>&);
public:
    u16 m_usID;  // offset: 0x8
    MtTypedArray<CDataEntryRecruitJob> m_EnableJobList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataEntryItemParam : public CPacketDataBase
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
    explicit CDataEntryItemParam();
    explicit CDataEntryItemParam(b8, b8, s32, s32, u16, u8, u32, u16, u16, const char*, const MtTypedArray<CDataEntryRecruitData>&);
public:
    b8 m_bPasswordOn;  // offset: 0x8
    b8 m_bPawnOn;  // offset: 0x9
    s32 m_nBottomEntryJobLevel;  // offset: 0xc
    s32 m_nTopEntryJobLevel;  // offset: 0x10
    u16 m_usRequiredItemRank;  // offset: 0x14
    u8 m_ucItemRankType;  // offset: 0x16
    u32 m_unItemRankCheckRoleType;  // offset: 0x18
    u16 m_usMinEntryNum;  // offset: 0x1c
    u16 m_usMaxEntryNum;  // offset: 0x1e
    MtString m_wstrComment;  // offset: 0x20
    MtTypedArray<CDataEntryRecruitData> m_EntryRecruitList;  // offset: 0x28
    static MyDTI DTI;
};

class CDataEntryItem : public CPacketDataBase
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
    explicit CDataEntryItem();
    explicit CDataEntryItem(u32, const CEntryItemParam&, const MtTypedArray<CDataEntryMemberData>&, u16, u16, u32);
public:
    u32 m_unID;  // offset: 0x8
    CEntryItemParam m_Param;  // offset: 0x10
    MtTypedArray<CDataEntryMemberData> m_EntryMemberList;  // offset: 0x58
    u16 m_usBoardRequiredAvgItemRank;  // offset: 0x78
    u16 m_usTimeOut;  // offset: 0x7a
    u32 m_unLeaderPartyId;  // offset: 0x7c
    static MyDTI DTI;
};

inline void* CDataEntryBoardItemSearchParameter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEntryBoardItemSearchParameter::CDataEntryBoardItemSearchParameter() {
    this->m_unRequiredItemRankMin = 0;
    this->m_unRequiredItemRankMax = 0;
    this->m_bRankSetting = false;
    this->m_bIsNoPassword = false;
    this->m_unJob = 0;
    this->m_unRankMin = 0;
    this->m_unRankMax = 0;
}

inline void* CDataEntryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEntryItem::CDataEntryItem() : m_unID(0u) {
    this->m_usBoardRequiredAvgItemRank = 0;
    this->m_usTimeOut = 0;
    this->m_unLeaderPartyId = 0;
}

inline void* CDataEntryItemParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataEntryMemberData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataEntryRecruitData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEntryRecruitData::CDataEntryRecruitData() : m_usID(static_cast<u16>(0)) {
}

inline void* CDataEntryRecruitJob::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEntryRecruitJob::CDataEntryRecruitJob() {
    this->m_ucjob = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataEntryItemParam::CDataEntryItemParam() : m_bPasswordOn(false), m_bPawnOn(false), m_nBottomEntryJobLevel(0), m_nTopEntryJobLevel(0), m_usRequiredItemRank(0), m_ucItemRankType(0), m_unItemRankCheckRoleType(0), m_usMinEntryNum(0), m_usMaxEntryNum(0) {
}

inline CDataEntryMemberData::CDataEntryMemberData() : m_usID(0), m_bIsReady(false) {
}

inline MtAllocator* CDataEntryBoardItemSearchParameter::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryBoardItemSearchParameter::DTI);
}

inline void* CDataEntryBoardItemSearchParameter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryBoardItemSearchParameter::DTI)->memAlloc(sz, align, ::CDataEntryBoardItemSearchParameter::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataEntryItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryItem::DTI);
}

inline MtAllocator* CDataEntryItemParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryItemParam::DTI);
}

inline void* CDataEntryItemParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryItemParam::DTI)->memAlloc(sz, align, ::CDataEntryItemParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataEntryMemberData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryMemberData::DTI);
}

inline MtAllocator* CDataEntryRecruitData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryRecruitData::DTI);
}

inline MtAllocator* CDataEntryRecruitJob::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEntryRecruitJob::DTI);
}

template <> inline int nPacket::Write<CDataEntryRecruitData>(CPacket& packet, const MtTypedArray<CDataEntryRecruitData>& mtar);

template <> inline int nPacket::Write<CDataEntryRecruitJob>(CPacket& packet, const MtTypedArray<CDataEntryRecruitJob>& mtar);

template <> inline int nPacket::Write<CDataEntryRecruitJob>(CPacket& packet, const CDataEntryRecruitJob& d) {
    if (::nPacket::Write(packet, d.m_ucjob) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataEntryRecruitJob>(CPacket& packet, CDataEntryRecruitJob& d) {
    return ::nPacket::Read(packet, d.m_ucjob) != 0;
}

template <> inline int nPacket::Write<CDataEntryRecruitData>(CPacket& packet, const CDataEntryRecruitData& d) {
    if (::nPacket::Write(packet, d.m_usID) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_EnableJobList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataEntryRecruitData>(CPacket& packet, CDataEntryRecruitData& d) {
    if (::nPacket::Read(packet, d.m_usID) != 0) {
        return ::nPacket::Read(packet, d.m_EnableJobList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataEntryMemberData>(CPacket& packet, CDataEntryMemberData& d) {
    if (::nPacket::Read(packet, d.m_usID) != 0) {
        if (::nPacket::Read(packet, d.m_bIsReady) != 0) {
            return ::nPacket::Read(packet, d.m_CharacterListElement) != 0;
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataEntryItemParam>(CPacket& packet, const CDataEntryItemParam& d) {
    if (::nPacket::Write(packet, d.m_bPasswordOn) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bPawnOn) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_nBottomEntryJobLevel) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_nTopEntryJobLevel) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usRequiredItemRank) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucItemRankType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unItemRankCheckRoleType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMinEntryNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMaxEntryNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrComment) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_EntryRecruitList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataEntryItemParam>(CPacket& packet, CDataEntryItemParam& d) {
    if (::nPacket::Read(packet, d.m_bPasswordOn) != 0) {
        if (::nPacket::Read(packet, d.m_bPawnOn) != 0) {
            if (::nPacket::Read(packet, d.m_nBottomEntryJobLevel) != 0) {
                if (::nPacket::Read(packet, d.m_nTopEntryJobLevel) != 0) {
                    if (::nPacket::Read(packet, d.m_usRequiredItemRank) != 0) {
                        if (::nPacket::Read(packet, d.m_ucItemRankType) != 0) {
                            if (::nPacket::Read(packet, d.m_unItemRankCheckRoleType) != 0) {
                                if (::nPacket::Read(packet, d.m_usMinEntryNum) != 0) {
                                    if (::nPacket::Read(packet, d.m_usMaxEntryNum) != 0) {
                                        if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                            return ::nPacket::Read(packet, d.m_EntryRecruitList) != 0;
                                        }
                                    }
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

template <> inline int nPacket::Read<CDataEntryItem>(CPacket& packet, CDataEntryItem& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_Param) != 0) {
            if (::nPacket::Read(packet, d.m_EntryMemberList) != 0) {
                if (::nPacket::Read(packet, d.m_usBoardRequiredAvgItemRank) != 0) {
                    if (::nPacket::Read(packet, d.m_usTimeOut) != 0) {
                        return ::nPacket::Read(packet, d.m_unLeaderPartyId) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataEntryBoardItemSearchParameter>(CPacket& packet, const CDataEntryBoardItemSearchParameter& d) {
    if (::nPacket::Write(packet, d.m_SearchGroups) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrFirstName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrLastName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bRankSetting) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unRankMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unRankMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsNoPassword) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unRequiredItemRankMin) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unRequiredItemRankMax) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Write<CDataEntryRecruitData>(CPacket& packet, const MtTypedArray<CDataEntryRecruitData>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataEntryRecruitData& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataEntryRecruitJob>(CPacket& packet, const MtTypedArray<CDataEntryRecruitJob>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataEntryRecruitJob& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}
