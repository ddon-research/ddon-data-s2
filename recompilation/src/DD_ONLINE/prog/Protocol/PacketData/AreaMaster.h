#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Common.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../cPacket.h"

// Forward declarations
class CDataCommonU32;
class MtAllocator;
class MtDTI;
class MtObject;

// Declarations
class CDataAreaBaseInfo;
class CDataAreaQuestHint;
class CDataAreaRank;
class CDataAreaRankUpQuestInfo;
class CDataAreaSpotSet;
class CDataBorderSupplyItem;
class CDataReleaseAreaInfoSet;
class CDataRewardItemInfo;
class CDataSelectItemInfo;
class CDataSpotEnemyInfo;
class CDataSpotInfo;
class CDataSpotItemInfo;
class CDataSupplyItem;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using SpotEnemyInfoVec = MtTypedArray<CDataSpotEnemyInfo>;
using SpotItemInfoVec = MtTypedArray<CDataSpotItemInfo>;
using _Sizet = long unsigned int;
using b8 = bool;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class CDataAreaBaseInfo : public CPacketDataBase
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
    explicit CDataAreaBaseInfo();
    explicit CDataAreaBaseInfo(u32 in_AreaID, u32 in_Rank, u32 in_CurrentPoint, u32 in_NextPoint, u32 in_WeekPoint, b8 in_CanRankUp, u32 in_ClanAreaPoint, u32 in_ClanAreaPointBorder, b8 in_CanReceiveSupply);
public:
    u32 m_unAreaID;  // offset: 0x8
    u32 m_unRank;  // offset: 0xc
    u32 m_unCurrentPoint;  // offset: 0x10
    u32 m_unNextPoint;  // offset: 0x14
    u32 m_unWeekPoint;  // offset: 0x18
    b8 m_bCanRankUp;  // offset: 0x1c
    u32 m_unClanAreaPoint;  // offset: 0x20
    u32 m_unClanAreaPointBorder;  // offset: 0x24
    b8 m_bCanReceiveSupply;  // offset: 0x28
    static MyDTI DTI;
};

class CDataAreaQuestHint : public CPacketDataBase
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
    explicit CDataAreaQuestHint();
    explicit CDataAreaQuestHint(u32, u32, b8);
public:
    u32 m_unScheduleID;  // offset: 0x8
    u32 m_unPrice;  // offset: 0xc
    b8 m_bIsSold;  // offset: 0x10
    static MyDTI DTI;
};

class CDataAreaRank : public CPacketDataBase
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
    explicit CDataAreaRank();
    explicit CDataAreaRank(u32, u32);
public:
    u32 m_unAreaID;  // offset: 0x8
    u32 m_unRank;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAreaRankUpQuestInfo : public CPacketDataBase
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
    explicit CDataAreaRankUpQuestInfo();
    explicit CDataAreaRankUpQuestInfo(u32, u32);
public:
    u32 m_unRank;  // offset: 0x8
    u32 m_unQuestID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataAreaSpotSet : public CPacketDataBase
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
    explicit CDataAreaSpotSet();
    explicit CDataAreaSpotSet(u32, u32);
public:
    u32 m_unAreaId;  // offset: 0x8
    u32 m_unSpotId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataReleaseAreaInfoSet : public CPacketDataBase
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
    explicit CDataReleaseAreaInfoSet();
    explicit CDataReleaseAreaInfoSet(u32, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unAreaID;  // offset: 0x8
    MtTypedArray<CDataCommonU32> m_ReleaseList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataRewardItemInfo : public CPacketDataBase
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
    explicit CDataRewardItemInfo();
    explicit CDataRewardItemInfo(u32, u32, u8);
public:
    u32 m_unIndex;  // offset: 0x8
    u32 m_ulItemId;  // offset: 0xc
    u8 m_ucNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSelectItemInfo : public CPacketDataBase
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
    explicit CDataSelectItemInfo();
    explicit CDataSelectItemInfo(u32, u8);
public:
    u32 m_unIndex;  // offset: 0x8
    u8 m_ucNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataSpotEnemyInfo : public CPacketDataBase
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
    explicit CDataSpotEnemyInfo();
    explicit CDataSpotEnemyInfo(u32, u8);
public:
    u32 m_unEnemyID;  // offset: 0x8
    u8 m_ucEnemyLv;  // offset: 0xc
    static MyDTI DTI;
};

class CDataSpotItemInfo : public CPacketDataBase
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
    explicit CDataSpotItemInfo();
    explicit CDataSpotItemInfo(u32, u8);
public:
    u32 m_unItemId;  // offset: 0x8
    u8 m_ucPawnTakeRate;  // offset: 0xc
    static MyDTI DTI;
};

class CDataSupplyItem : public CPacketDataBase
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
    explicit CDataSupplyItem();
    explicit CDataSupplyItem(u32, u16);
public:
    u32 m_unItemID;  // offset: 0x8
    u16 m_usItemNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataBorderSupplyItem : public CPacketDataBase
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
    explicit CDataBorderSupplyItem();
    explicit CDataBorderSupplyItem(u32, const MtTypedArray<CDataSupplyItem>&);
public:
    u32 m_unMinAreaPoint;  // offset: 0x8
    MtTypedArray<CDataSupplyItem> m_SupplyItemList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSpotInfo : public CPacketDataBase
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
    explicit CDataSpotInfo();
    explicit CDataSpotInfo(u32, u32, u32, b8, b8, const SpotEnemyInfoVec&, const SpotItemInfoVec&, u32);
public:
    u32 m_unSpotID;  // offset: 0x8
    u32 m_unTextIndex;  // offset: 0xc
    u32 m_unStageID;  // offset: 0x10
    b8 m_bIsRelease;  // offset: 0x14
    b8 m_bIsNew;  // offset: 0x15
    SpotEnemyInfoVec m_SpotEnemyInfoList;  // offset: 0x18
    SpotItemInfoVec m_SpotItemInfoList;  // offset: 0x38
    u32 m_unQuickPartyPopularity;  // offset: 0x58
    static MyDTI DTI;
};

inline void* CDataAreaBaseInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaBaseInfo::CDataAreaBaseInfo() {
    this->m_unClanAreaPoint = 0;
    this->m_unClanAreaPointBorder = 0;
    this->m_bCanReceiveSupply = false;
    this->m_bCanRankUp = false;
    this->m_unWeekPoint = 0;
    this->m_unCurrentPoint = 0;
    this->m_unNextPoint = 0;
    this->m_unAreaID = 0;
    this->m_unRank = 0;
}

inline void* CDataAreaQuestHint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaQuestHint::CDataAreaQuestHint() {
    this->m_unScheduleID = 0;
    this->m_unPrice = 0;
    this->m_bIsSold = false;
}

inline void* CDataAreaRank::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaRank::CDataAreaRank() {
    this->m_unAreaID = 0;
    this->m_unRank = 0;
}

inline void* CDataAreaRankUpQuestInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaRankUpQuestInfo::CDataAreaRankUpQuestInfo() {
    this->m_unRank = 0;
    this->m_unQuestID = 0;
}

inline void* CDataAreaSpotSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaSpotSet::CDataAreaSpotSet() {
    this->m_unAreaId = 0;
    this->m_unSpotId = 0;
}

inline void* CDataBorderSupplyItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBorderSupplyItem::CDataBorderSupplyItem() : m_unMinAreaPoint(0u) {
}

inline void* CDataReleaseAreaInfoSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataReleaseAreaInfoSet::CDataReleaseAreaInfoSet() : m_unAreaID(0u) {
}

inline void* CDataRewardItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardItemInfo::CDataRewardItemInfo() {
    this->m_unIndex = 0;
    this->m_ulItemId = 0;
    this->m_ucNum = 0;
}

inline void* CDataSelectItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSelectItemInfo::CDataSelectItemInfo() {
    this->m_unIndex = 0;
    this->m_ucNum = 0;
}

inline void* CDataSpotEnemyInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSpotEnemyInfo::CDataSpotEnemyInfo() {
    this->m_unEnemyID = 0;
    this->m_ucEnemyLv = 0;
}

inline void* CDataSpotInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSpotInfo::CDataSpotInfo() {
    this->m_bIsRelease = false;
    this->m_bIsNew = false;
    this->m_unStageID = 0;
    this->m_unSpotID = 0;
    this->m_unTextIndex = 0;
    this->m_unQuickPartyPopularity = 0;
}

inline void* CDataSpotItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSpotItemInfo::CDataSpotItemInfo() {
    this->m_unItemId = 0;
    this->m_ucPawnTakeRate = 0;
}

inline void* CDataSupplyItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSupplyItem::CDataSupplyItem() {
    this->m_unItemID = 0;
    this->m_usItemNum = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataAreaBaseInfo::CDataAreaBaseInfo(u32 in_AreaID, u32 in_Rank, u32 in_CurrentPoint, u32 in_NextPoint, u32 in_WeekPoint, b8 in_CanRankUp, u32 in_ClanAreaPoint, u32 in_ClanAreaPointBorder, b8 in_CanReceiveSupply) {
    m_unAreaID = in_AreaID;
    m_unRank = in_Rank;
    m_unCurrentPoint = in_CurrentPoint;
    m_unNextPoint = in_NextPoint;
    m_unWeekPoint = in_WeekPoint;
    m_bCanRankUp = in_CanRankUp;
    m_unClanAreaPoint = in_ClanAreaPoint;
    m_unClanAreaPointBorder = in_ClanAreaPointBorder;
    m_bCanReceiveSupply = in_CanReceiveSupply;
}

inline MtAllocator* CDataAreaBaseInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaBaseInfo::DTI);
}

inline MtAllocator* CDataAreaQuestHint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaQuestHint::DTI);
}

inline MtAllocator* CDataAreaRank::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaRank::DTI);
}

inline MtAllocator* CDataAreaRankUpQuestInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaRankUpQuestInfo::DTI);
}

inline MtAllocator* CDataAreaSpotSet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaSpotSet::DTI);
}

inline MtAllocator* CDataBorderSupplyItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBorderSupplyItem::DTI);
}

inline MtAllocator* CDataReleaseAreaInfoSet::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataReleaseAreaInfoSet::DTI);
}

inline MtAllocator* CDataRewardItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardItemInfo::DTI);
}

inline MtAllocator* CDataSelectItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSelectItemInfo::DTI);
}

inline MtAllocator* CDataSpotEnemyInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSpotEnemyInfo::DTI);
}

inline MtAllocator* CDataSpotInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSpotInfo::DTI);
}

inline MtAllocator* CDataSpotItemInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSpotItemInfo::DTI);
}

inline MtAllocator* CDataSupplyItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSupplyItem::DTI);
}

template <> inline int nPacket::Read<CDataRewardItemInfo>(CPacket& packet, CDataRewardItemInfo& d) {
    if (::nPacket::Read(packet, d.m_unIndex) != 0) {
        if (::nPacket::Read(packet, d.m_ulItemId) != 0) {
            return ::nPacket::Read(packet, d.m_ucNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataReleaseAreaInfoSet>(CPacket& packet, CDataReleaseAreaInfoSet& d) {
    if (::nPacket::Read(packet, d.m_unAreaID) != 0) {
        return ::nPacket::Read(packet, d.m_ReleaseList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAreaQuestHint>(CPacket& packet, CDataAreaQuestHint& d) {
    if (::nPacket::Read(packet, d.m_unScheduleID) != 0) {
        if (::nPacket::Read(packet, d.m_unPrice) != 0) {
            return ::nPacket::Read(packet, d.m_bIsSold) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSpotEnemyInfo>(CPacket& packet, CDataSpotEnemyInfo& d) {
    if (::nPacket::Read(packet, d.m_unEnemyID) != 0) {
        return ::nPacket::Read(packet, d.m_ucEnemyLv) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSpotItemInfo>(CPacket& packet, CDataSpotItemInfo& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        return ::nPacket::Read(packet, d.m_ucPawnTakeRate) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataSpotInfo>(CPacket& packet, CDataSpotInfo& d) {
    if (::nPacket::Read(packet, d.m_unSpotID) != 0) {
        if (::nPacket::Read(packet, d.m_unTextIndex) != 0) {
            if (::nPacket::Read(packet, d.m_unStageID) != 0) {
                if (::nPacket::Read(packet, d.m_bIsRelease) != 0) {
                    if (::nPacket::Read(packet, d.m_bIsNew) != 0) {
                        if (::nPacket::Read(packet, d.m_SpotEnemyInfoList) != 0) {
                            if (::nPacket::Read(packet, d.m_SpotItemInfoList) != 0) {
                                return ::nPacket::Read(packet, d.m_unQuickPartyPopularity) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAreaRank>(CPacket& packet, CDataAreaRank& d) {
    if (::nPacket::Read(packet, d.m_unAreaID) != 0) {
        return ::nPacket::Read(packet, d.m_unRank) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataAreaBaseInfo>(CPacket& packet, CDataAreaBaseInfo& d) {
    if (::nPacket::Read(packet, d.m_unAreaID) != 0) {
        if (::nPacket::Read(packet, d.m_unRank) != 0) {
            if (::nPacket::Read(packet, d.m_unCurrentPoint) != 0) {
                if (::nPacket::Read(packet, d.m_unNextPoint) != 0) {
                    if (::nPacket::Read(packet, d.m_unWeekPoint) != 0) {
                        if (::nPacket::Read(packet, d.m_bCanRankUp) != 0) {
                            if (::nPacket::Read(packet, d.m_unClanAreaPoint) != 0) {
                                if (::nPacket::Read(packet, d.m_unClanAreaPointBorder) != 0) {
                                    return ::nPacket::Read(packet, d.m_bCanReceiveSupply) != 0;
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

template <> inline int nPacket::Read<CDataAreaSpotSet>(CPacket& packet, CDataAreaSpotSet& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) != 0) {
        return ::nPacket::Read(packet, d.m_unSpotId) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSupplyItem>(CPacket& packet, CDataSupplyItem& d) {
    if (::nPacket::Read(packet, d.m_unItemID) != 0) {
        return ::nPacket::Read(packet, d.m_usItemNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataBorderSupplyItem>(CPacket& packet, CDataBorderSupplyItem& d) {
    if (::nPacket::Read(packet, d.m_unMinAreaPoint) != 0) {
        return ::nPacket::Read(packet, d.m_SupplyItemList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAreaRankUpQuestInfo>(CPacket& packet, CDataAreaRankUpQuestInfo& d) {
    if (::nPacket::Read(packet, d.m_unRank) != 0) {
        return ::nPacket::Read(packet, d.m_unQuestID) != 0;
    }
    return 0;
}
