#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Mail.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataMailAttachmentList;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataAchieveCategoryStatus;
class CDataAchieveRewardCommon;
class CDataAchieveRewardStatus;
class CDataAchievementCategory;
class CDataAchievementFurnitureReward;
class CDataAchievementIdentifier;
class CDataAchievementProgress;
class CDataAchievementRewardProgress;
class CDataEventAchievementData;

// Type aliases from DWARF
using CAchieveRewardCommon = CDataAchieveRewardCommon;
using CAchievementIdentifier = CDataAchievementIdentifier;
using CAchievementProgress = CDataAchievementProgress;
using CMailAttachmentList = CDataMailAttachmentList;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using b8 = bool;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataAchieveCategoryStatus : public CPacketDataBase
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
    explicit CDataAchieveCategoryStatus();
    explicit CDataAchieveCategoryStatus(u8, u16, u16);
public:
    u8 m_ucCategoryID;  // offset: 0x8
    u16 m_usAchieveNum;  // offset: 0xa
    u16 m_usTargetNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAchieveRewardCommon : public CPacketDataBase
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
    explicit CDataAchieveRewardCommon();
    explicit CDataAchieveRewardCommon(u8 in_Type, u32 in_RewardId);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unRewardId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAchievementCategory : public CPacketDataBase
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
    explicit CDataAchievementCategory();
    explicit CDataAchievementCategory(u8, const char*);
public:
    u8 m_ucId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataAchievementIdentifier : public CPacketDataBase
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
    explicit CDataAchievementIdentifier();
    explicit CDataAchievementIdentifier(u32, u32);
public:
    u32 m_unUid;  // offset: 0x8
    u32 m_unIndex;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAchievementProgress : public CPacketDataBase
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
    explicit CDataAchievementProgress();
    explicit CDataAchievementProgress(const CAchievementIdentifier&, u32, u32, s64);
public:
    CAchievementIdentifier m_AchieveIdenfier;  // offset: 0x8
    u32 m_unCurrentNum;  // offset: 0x18
    u32 m_unSeqence;  // offset: 0x1c
    s64 m_llCompleteDate;  // offset: 0x20
    static MyDTI DTI;
};

class CDataAchievementRewardProgress : public CPacketDataBase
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
    explicit CDataAchievementRewardProgress();
    explicit CDataAchievementRewardProgress(u32, u32, u32, b8);
public:
    u32 m_unRewardId;  // offset: 0x8
    u32 m_unCurrentNum;  // offset: 0xc
    u32 m_unTargetNum;  // offset: 0x10
    b8 m_bIsRecieved;  // offset: 0x14
    static MyDTI DTI;
};

class CDataEventAchievementData : public CPacketDataBase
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
    explicit CDataEventAchievementData();
    explicit CDataEventAchievementData(const char*, s64, s64, s64, s64, const CAchievementProgress&, const CMailAttachmentList&);
public:
    MtString m_wstrName;  // offset: 0x8
    s64 m_llPeriodBegin;  // offset: 0x10
    s64 m_llPeriodEnd;  // offset: 0x18
    s64 m_llDispBegin;  // offset: 0x20
    s64 m_llDispEnd;  // offset: 0x28
    CAchievementProgress m_Data;  // offset: 0x30
    CMailAttachmentList m_Reward;  // offset: 0x58
    static MyDTI DTI;
};

class CDataAchieveRewardStatus : public CPacketDataBase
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
    explicit CDataAchieveRewardStatus();
    explicit CDataAchieveRewardStatus(const CAchieveRewardCommon&, u8, const CAchievementIdentifier&);
public:
    CAchieveRewardCommon m_Type;  // offset: 0x8
    u8 m_ucStatus;  // offset: 0x18
    CAchievementIdentifier m_AchieveIdenfier;  // offset: 0x20
    static MyDTI DTI;
};

class CDataAchievementFurnitureReward : public CPacketDataBase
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
    explicit CDataAchievementFurnitureReward();
    explicit CDataAchievementFurnitureReward(u32, u32, const CAchievementIdentifier&, u32, b8);
public:
    u32 m_unRewardId;  // offset: 0x8
    u32 m_unSortId;  // offset: 0xc
    CAchievementIdentifier m_AchieveIdenfier;  // offset: 0x10
    u32 m_unFurnitureItemId;  // offset: 0x20
    b8 m_bIsRecieved;  // offset: 0x24
    static MyDTI DTI;
};

inline void* CDataAchieveCategoryStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchieveCategoryStatus::CDataAchieveCategoryStatus() {
    this->m_ucCategoryID = 0;
    this->m_usAchieveNum = 0;
    this->m_usTargetNum = 0;
}

inline void* CDataAchieveRewardCommon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchieveRewardCommon::CDataAchieveRewardCommon() {
    this->m_ucType = 0;
    this->m_unRewardId = 0;
}

inline void* CDataAchieveRewardStatus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchieveRewardStatus::CDataAchieveRewardStatus() : m_ucStatus(static_cast<u8>(0)) {
}

inline void* CDataAchievementCategory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchievementCategory::CDataAchievementCategory() : m_ucId(static_cast<u8>(0)) {
}

inline void* CDataAchievementFurnitureReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchievementFurnitureReward::CDataAchievementFurnitureReward() : m_unRewardId(0u), m_unSortId(0u) {
    this->m_bIsRecieved = false;
    this->m_unFurnitureItemId = 0;
}

inline void* CDataAchievementIdentifier::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchievementIdentifier::CDataAchievementIdentifier() {
    this->m_unUid = 0;
    this->m_unIndex = 0;
}

inline void* CDataAchievementProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchievementProgress::CDataAchievementProgress() {
    this->m_llCompleteDate = 0;
    this->m_unCurrentNum = 0;
    this->m_unSeqence = 0;
}

inline void* CDataAchievementRewardProgress::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAchievementRewardProgress::CDataAchievementRewardProgress() {
    this->m_bIsRecieved = false;
    this->m_unTargetNum = 0;
    this->m_unRewardId = 0;
    this->m_unCurrentNum = 0;
}

inline void* CDataEventAchievementData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEventAchievementData::CDataEventAchievementData() {
    this->m_llDispEnd = 0;
    this->m_llDispBegin = 0;
    this->m_llPeriodEnd = 0;
    this->m_llPeriodBegin = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataAchieveRewardCommon::CDataAchieveRewardCommon(u8 in_Type, u32 in_RewardId) {
    m_ucType = in_Type;
    m_unRewardId = in_RewardId;
}

inline MtAllocator* CDataAchieveCategoryStatus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchieveCategoryStatus::DTI);
}

inline MtAllocator* CDataAchieveRewardCommon::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchieveRewardCommon::DTI);
}

inline void* CDataAchieveRewardStatus::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAchieveRewardStatus::DTI)->memAlloc(sz, align, ::CDataAchieveRewardStatus::DTI.::MtDTI::getID());
}

inline void CDataAchieveRewardStatus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAchieveRewardStatus::DTI)->memFree(p_addr);
}

inline void* CDataAchievementCategory::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementCategory::DTI)->memAlloc(sz, align, ::CDataAchievementCategory::DTI.::MtDTI::getID());
}

inline void CDataAchievementCategory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAchievementCategory::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataAchievementFurnitureReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementFurnitureReward::DTI);
}

inline MtAllocator* CDataAchievementIdentifier::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementIdentifier::DTI);
}

inline void* CDataAchievementIdentifier::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementIdentifier::DTI)->memAlloc(sz, align, ::CDataAchievementIdentifier::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataAchievementProgress::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementProgress::DTI);
}

inline MtAllocator* CDataAchievementRewardProgress::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAchievementRewardProgress::DTI);
}

inline void* CDataEventAchievementData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEventAchievementData::DTI)->memAlloc(sz, align, ::CDataEventAchievementData::DTI.::MtDTI::getID());
}

inline void CDataEventAchievementData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataEventAchievementData::DTI)->memFree(p_addr);
}

template <> inline int nPacket::Write<CDataAchievementIdentifier>(CPacket& packet, const CDataAchievementIdentifier& d) {
    if (::nPacket::Write(packet, d.m_unUid) != 0) {
        if (::nPacket::Write(packet, d.m_unIndex) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAchievementIdentifier>(CPacket& packet, CDataAchievementIdentifier& d) {
    if (::nPacket::Read(packet, d.m_unUid) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unIndex) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataAchievementProgress>(CPacket& packet, CDataAchievementProgress& d) {
    if (::nPacket::Read(packet, d.m_AchieveIdenfier.m_unUid) != 0) {
        if (::nPacket::Read(packet, d.m_AchieveIdenfier.m_unIndex) != 0) {
            if (::nPacket::Read(packet, d.m_unCurrentNum) != 0) {
                if (::nPacket::Read(packet, d.m_unSeqence) != 0) {
                    return ::nPacket::Read(packet, d.m_llCompleteDate) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAchievementRewardProgress>(CPacket& packet, CDataAchievementRewardProgress& d) {
    if (::nPacket::Read(packet, d.m_unRewardId) != 0) {
        if (::nPacket::Read(packet, d.m_unCurrentNum) != 0) {
            if (::nPacket::Read(packet, d.m_unTargetNum) != 0) {
                return ::nPacket::Read(packet, d.m_bIsRecieved) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAchievementFurnitureReward>(CPacket& packet, CDataAchievementFurnitureReward& d) {
    if (::nPacket::Read(packet, d.m_unRewardId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unSortId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_AchieveIdenfier) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unFurnitureItemId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsRecieved) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataAchieveRewardCommon>(CPacket& packet, const CDataAchieveRewardCommon& d) {
    if (::nPacket::Write(packet, d.m_ucType) != 0) {
        if (::nPacket::Write(packet, d.m_unRewardId) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAchieveRewardCommon>(CPacket& packet, CDataAchieveRewardCommon& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        return ::nPacket::Read(packet, d.m_unRewardId) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAchieveCategoryStatus>(CPacket& packet, CDataAchieveCategoryStatus& d) {
    if (::nPacket::Read(packet, d.m_ucCategoryID) != 0) {
        if (::nPacket::Read(packet, d.m_usAchieveNum) != 0) {
            return ::nPacket::Read(packet, d.m_usTargetNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataAchieveRewardCommon>(CPacket& packet, const MtTypedArray<CDataAchieveRewardCommon>& mtar) {
    u32 num = mtar.mLength;
    if (num > mtar.mBufsiz) {
        return 0;
    }
    int ret = ::nPacket::Write(packet, num);
    if (ret > 0) {
        for (u32 i = 0; i < num; i++) {
            ::nPacket::Write(packet, *mtar[i]);
        }
    }
    return ret;
}
