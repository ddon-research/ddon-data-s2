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
class CDataCommonU32;
class CDataCommunityCharacterBaseInfo;
class CDataQuestId;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;
class cCycle04QuestManager;
class cCycleQuestManagerBase;

// Declarations
class CDataAreaBonus;
class CDataAreaInfoList;
class CDataBorderReward;
class CDataBorderRewardRecord;
class CDataClanQuestParamList;
class CDataClearTimePointBonus;
class CDataContentsPlayEnd;
class CDataContentsPlayStartData;
class CDataContentsPointBonus;
class CDataCycleContentsExtraReward;
class CDataCycleContentsNews;
class CDataCycleContentsNewsDetail;
class CDataCycleContentsNoticeData;
class CDataCycleContentsPenalty;
class CDataCycleContentsPlayEnd;
class CDataCycleContentsPlayStartData;
class CDataCycleContentsRank;
class CDataCycleContentsRankingRecord;
class CDataCycleContentsReward;
class CDataCycleContentsRewardRecord;
class CDataCycleContentsStateList;
class CDataDeliveredItem;
class CDataDeliveredItemRecord;
class CDataDeliveryItem;
class CDataEndContentsGroup;
class CDataExpiredQuestList;
class CDataFortDefenseNoticeData;
class CDataFortDefensePlayStartData;
class CDataGetRewardBoxItem;
class CDataHasRegionBreakReward;
class CDataKeyValue;
class CDataLightQuestClearList;
class CDataLightQuestDetail;
class CDataLightQuestList;
class CDataLightQuestOrderList;
class CDataLotQuestList;
class CDataLotQuestOrderList;
class CDataMainQuestCompleteInfo;
class CDataMainQuestList;
class CDataMainQuestOrderList;
class CDataOrderConditionInfo;
class CDataPartyQuestProgressInfo;
class CDataPawnDungeonNoticeData;
class CDataPawnDungeonPlayStartData;
class CDataPawnDungeonReward;
class CDataPenaltyRatio;
class CDataPointRewardItem;
class CDataPriorityQuest;
class CDataPriorityQuestSetting;
class CDataQuestAnnounce;
class CDataQuestCommand;
class CDataQuestContents;
class CDataQuestContentsSituationInfo;
class CDataQuestContentsSituationInfoDetail;
class CDataQuestDefine;
class CDataQuestEnemyInfo;
class CDataQuestFlag;
class CDataQuestIdScheduleId;
class CDataQuestKeyItemPoint;
class CDataQuestKeyItemPointRecord;
class CDataQuestLayoutFlag;
class CDataQuestLayoutFlagSetInfo;
class CDataQuestList;
class CDataQuestListDetail;
class CDataQuestLog;
class CDataQuestOrderCondition;
class CDataQuestOrderConditionParam;
class CDataQuestOrderList;
class CDataQuestPartyBonusInfo;
class CDataQuestPhaseEvent;
class CDataQuestPhaseEventParam;
class CDataQuestPointDetail;
class CDataQuestPointDetailRecord;
class CDataQuestPointReward;
class CDataQuestPointRewardBorder;
class CDataQuestPointRewardRecord;
class CDataQuestProcessNo;
class CDataQuestProcessState;
class CDataQuestProgressInfo;
class CDataQuestProgressWork;
class CDataQuestRandomRewardItem;
class CDataQuestRandomRewardRank;
class CDataQuestScheduleId;
class CDataQuestSetInfo;
class CDataQuestSwitchReward;
class CDataQuestSwitchRewardBase;
class CDataQuestTalkInfo;
class CDataRaidBossEnemyParam;
class CDataRaidBossNoticeData;
class CDataRaidBossPlayStartData;
class CDataRankingReward;
class CDataRankingRewardRecord;
class CDataRecommendedQuestInfoList;
class CDataRewardAbility;
class CDataRewardBoxItem;
class CDataRewardBoxRecord;
class CDataRewardItem;
class CDataRewardItemDetail;
class CDataRewardJobValue;
class CDataRewardWalletPoint;
class CDataSetQuestDetail;
class CDataSetQuestHintPrice;
class CDataSetQuestInfoList;
class CDataSetQuestList;
class CDataSetQuestOpenDate;
class CDataSetQuestOrderList;
class CDataTimeGainQuestList;
class CDataTimeGainQuestPlayStartData;
class CDataTimeLimitedQuestList;
class CDataTimeLimitedQuestOrderList;
class CDataTutorialQuestList;
class CDataTutorialQuestOrderList;
class CDataWorldManageQuestList;
class CDataWorldManageQuestOrderList;

// Type aliases from DWARF
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using CContentsPlayStartData = CDataContentsPlayStartData;
using CCycleContentsNoticeData = CDataCycleContentsNoticeData;
using CCycleContentsPlayStartData = CDataCycleContentsPlayStartData;
using CLightQuestDetail = CDataLightQuestDetail;
using CQuestContents = CDataQuestContents;
using CQuestList = CDataQuestList;
using CQuestLog = CDataQuestLog;
using CQuestOrderList = CDataQuestOrderList;
using CQuestPointDetail = CDataQuestPointDetail;
using CRaidBossEnemyParam = CDataRaidBossEnemyParam;
using CRewardItem = CDataRewardItem;
using CSetQuestDetail = CDataSetQuestDetail;
using CSetQuestInfoList = CDataSetQuestInfoList;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using __uint64_t = long unsigned int;
using b8 = bool;
using s32 = int;
using s64 = __int64_t;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class CDataAreaBonus : public CPacketDataBase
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
    explicit CDataAreaBonus();
    explicit CDataAreaBonus(u32, u16, u16, u16, u16);
public:
    u32 m_unAreaId;  // offset: 0x8
    u16 m_usGoldRatio;  // offset: 0xc
    u16 m_usExpRatio;  // offset: 0xe
    u16 m_usRimRatio;  // offset: 0x10
    u16 m_usAreaPointRatio;  // offset: 0x12
    static MyDTI DTI;
};

class CDataAreaInfoList : public CPacketDataBase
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
    explicit CDataAreaInfoList();
    explicit CDataAreaInfoList(u32, u8, u8, u8, b8);
public:
    u32 m_unAreaId;  // offset: 0x8
    u8 m_ucWeather;  // offset: 0xc
    u8 m_ucUndiscoveredQuestNum;  // offset: 0xd
    u8 m_ucHighDiffcultyQuestNum;  // offset: 0xe
    b8 m_bIsBonus;  // offset: 0xf
    static MyDTI DTI;
};

class CDataClanQuestParamList : public CPacketDataBase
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
    explicit CDataClanQuestParamList();
    explicit CDataClanQuestParamList(u32, u32, u32, u32);
public:
    u32 m_unBoardID;  // offset: 0x8
    u32 m_unDifficultID;  // offset: 0xc
    u32 m_unMaxClearNum;  // offset: 0x10
    u32 m_unGetCP;  // offset: 0x14
    static MyDTI DTI;
};

class CDataClearTimePointBonus : public CPacketDataBase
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
    explicit CDataClearTimePointBonus();
    explicit CDataClearTimePointBonus(u32, u32);
public:
    u32 m_unSeconds;  // offset: 0x8
    u32 m_unRatio;  // offset: 0xc
    static MyDTI DTI;
};

class CDataCycleContentsNewsDetail : public CPacketDataBase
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
    explicit CDataCycleContentsNewsDetail();
    explicit CDataCycleContentsNewsDetail(u32, u32, u16, u8);
public:
    u32 m_unQuestId;  // offset: 0x8
    u32 m_unBaseLevel;  // offset: 0xc
    u16 m_usContentJoinItemRank;  // offset: 0x10
    u8 m_ucSituationLevel;  // offset: 0x12
    static MyDTI DTI;
};

class CDataCycleContentsRank : public CPacketDataBase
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
    explicit CDataCycleContentsRank();
    explicit CDataCycleContentsRank(u8, u32, u32, u64);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unRank;  // offset: 0xc
    u32 m_unScore;  // offset: 0x10
    u64 m_ullUpdateDate;  // offset: 0x18
    static MyDTI DTI;
};

class CDataCycleContentsRankingRecord : public CPacketDataBase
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
    explicit CDataCycleContentsRankingRecord();
    explicit CDataCycleContentsRankingRecord(const CCommunityCharacterBaseInfo&, u32, u32);
public:
    CCommunityCharacterBaseInfo m_CommunityCharacterBaseInfo;  // offset: 0x8
    u32 m_unRank;  // offset: 0x38
    u32 m_unPoint;  // offset: 0x3c
    static MyDTI DTI;
};

class CDataCycleContentsRewardRecord : public CPacketDataBase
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
    explicit CDataCycleContentsRewardRecord();
    explicit CDataCycleContentsRewardRecord(u64, b8);
public:
    u64 m_ullRecvMaxDate;  // offset: 0x8
    b8 m_bIsExistExtraReward;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCycleContentsStateList : public CPacketDataBase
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
    explicit CDataCycleContentsStateList();
    explicit CDataCycleContentsStateList(u32, u8, u32, u8);
public:
    u32 m_unCycleContentsScheduleId;  // offset: 0x8
    u8 m_ucCategory;  // offset: 0xc
    u32 m_unCategoryType;  // offset: 0x10
    u8 m_ucState;  // offset: 0x14
    static MyDTI DTI;
};

class CDataDeliveredItem : public CPacketDataBase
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
    explicit CDataDeliveredItem();
    explicit CDataDeliveredItem(u32, u16, u16);
public:
    u32 m_unItemId;  // offset: 0x8
    u16 m_usItemNum;  // offset: 0xc
    u16 m_usNeedNum;  // offset: 0xe
    static MyDTI DTI;
};

class CDataDeliveredItemRecord : public CPacketDataBase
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
    explicit CDataDeliveredItemRecord();
    explicit CDataDeliveredItemRecord(u32, u32, u16, const MtTypedArray<CDataDeliveredItem>&);
public:
    u32 m_unCharacterId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    u16 m_usProcessNo;  // offset: 0x10
    MtTypedArray<CDataDeliveredItem> m_DeliveredItemList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataDeliveryItem : public CPacketDataBase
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
    explicit CDataDeliveryItem();
    explicit CDataDeliveryItem(u32, u16);
public:
    u32 m_unItemId;  // offset: 0x8
    u16 m_usNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataExpiredQuestList : public CPacketDataBase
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
    explicit CDataExpiredQuestList();
    explicit CDataExpiredQuestList(u32, u32);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataGetRewardBoxItem : public CPacketDataBase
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
    explicit CDataGetRewardBoxItem();
    explicit CDataGetRewardBoxItem(const char* in_strUID);
public:
    MtString m_wstrUID;  // offset: 0x8
    static MyDTI DTI;
};

class CDataHasRegionBreakReward : public CPacketDataBase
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
    explicit CDataHasRegionBreakReward();
    explicit CDataHasRegionBreakReward(u8);
public:
    u8 m_ucRegionNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataKeyValue : public CPacketDataBase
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
    explicit CDataKeyValue();
    explicit CDataKeyValue(s32, s32);
public:
    s32 m_nKey;  // offset: 0x8
    s32 m_nValue;  // offset: 0xc
    static MyDTI DTI;
};

class CDataLightQuestClearList : public CPacketDataBase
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
    explicit CDataLightQuestClearList();
    explicit CDataLightQuestClearList(u32, u32);
public:
    u32 m_unScheduleId;  // offset: 0x8
    u32 m_unClearNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataLightQuestDetail : public CPacketDataBase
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
    explicit CDataLightQuestDetail();
    explicit CDataLightQuestDetail(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unAreaId;  // offset: 0x8
    u32 m_unBaseAreaPoint;  // offset: 0xc
    u32 m_unGetCP;  // offset: 0x10
    u32 m_unOrderLimit;  // offset: 0x14
    u32 m_unClearNum;  // offset: 0x18
    u32 m_unBoardType;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataMainQuestCompleteInfo : public CPacketDataBase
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
    explicit CDataMainQuestCompleteInfo();
    explicit CDataMainQuestCompleteInfo(const MtTypedArray<CDataQuestId>&, u32);
public:
    MtTypedArray<CDataQuestId> m_QuestIdList;  // offset: 0x8
    u32 m_unTotalNum;  // offset: 0x28
    static MyDTI DTI;
};

class CDataOrderConditionInfo : public CPacketDataBase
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
    explicit CDataOrderConditionInfo();
    explicit CDataOrderConditionInfo(u32 in_QuestScheduleId, b8 in_CanProgress);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    b8 m_bCanProgress;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPenaltyRatio : public CPacketDataBase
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
    explicit CDataPenaltyRatio();
    explicit CDataPenaltyRatio(u32, u32);
public:
    u32 m_unNum;  // offset: 0x8
    u32 m_unRatio;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestAnnounce : public CPacketDataBase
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
    explicit CDataQuestAnnounce();
    explicit CDataQuestAnnounce(u32);
public:
    u32 m_unAnnounceNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestCommand : public CPacketDataBase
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
    explicit CDataQuestCommand();
    explicit CDataQuestCommand(u16, s32, s32, s32, s32);
public:
    u16 m_usCommand;  // offset: 0x8
    s32 m_nParam01;  // offset: 0xc
    s32 m_nParam02;  // offset: 0x10
    s32 m_nParam03;  // offset: 0x14
    s32 m_nParam04;  // offset: 0x18
    static MyDTI DTI;
};

class CDataQuestContents : public CPacketDataBase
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
    explicit CDataQuestContents();
    explicit CDataQuestContents(u8, s32, s32, s32, s32);
public:
    u8 m_ucType;  // offset: 0x8
    s32 m_nParam01;  // offset: 0xc
    s32 m_nParam02;  // offset: 0x10
    s32 m_nParam03;  // offset: 0x14
    s32 m_nParam04;  // offset: 0x18
    static MyDTI DTI;
};

class CDataQuestContentsSituationInfo : public CPacketDataBase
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
    explicit CDataQuestContentsSituationInfo();
    explicit CDataQuestContentsSituationInfo(u32, u32);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestDefine : public CPacketDataBase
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
    explicit CDataQuestDefine();
    explicit CDataQuestDefine(u8, u8, u8, u16);
public:
    u8 m_ucOrderMaxNum;  // offset: 0x8
    u8 m_ucChargeAddOrderNum;  // offset: 0x9
    u8 m_ucRewardBoxMaxNum;  // offset: 0xa
    u16 m_usCycleContentsPlaydataRemainDay;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestEnemyInfo : public CPacketDataBase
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
    explicit CDataQuestEnemyInfo();
    explicit CDataQuestEnemyInfo(u32, u16, b8);
public:
    u32 m_unGroupId;  // offset: 0x8
    u16 m_usLv;  // offset: 0xc
    b8 m_bIsPartyRecommend;  // offset: 0xe
    static MyDTI DTI;
};

class CDataQuestFlag : public CPacketDataBase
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
    explicit CDataQuestFlag();
    explicit CDataQuestFlag(u32);
public:
    u32 m_unFlagId;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestIdScheduleId : public CPacketDataBase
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
    explicit CDataQuestIdScheduleId();
    explicit CDataQuestIdScheduleId(u32, u32);
public:
    u32 m_unQuestId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestKeyItemPoint : public CPacketDataBase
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
    explicit CDataQuestKeyItemPoint();
    explicit CDataQuestKeyItemPoint(u8, u16);
public:
    u8 m_ucPointID;  // offset: 0x8
    u16 m_usPoint;  // offset: 0xa
    static MyDTI DTI;
};

class CDataQuestKeyItemPointRecord : public CPacketDataBase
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
    explicit CDataQuestKeyItemPointRecord();
    explicit CDataQuestKeyItemPointRecord(u32, u16, const MtTypedArray<CDataQuestKeyItemPoint>&);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u16 m_usProcessNo;  // offset: 0xc
    MtTypedArray<CDataQuestKeyItemPoint> m_QuestKeyItemPointList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestLayoutFlag : public CPacketDataBase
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
    explicit CDataQuestLayoutFlag();
    explicit CDataQuestLayoutFlag(u32);
public:
    u32 m_unFlagId;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestOrderConditionParam : public CPacketDataBase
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
    explicit CDataQuestOrderConditionParam();
    explicit CDataQuestOrderConditionParam(u32, s32, s32);
public:
    u32 m_unType;  // offset: 0x8
    s32 m_nParam01;  // offset: 0xc
    s32 m_nParam02;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestPartyBonusInfo : public CPacketDataBase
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
    explicit CDataQuestPartyBonusInfo();
    explicit CDataQuestPartyBonusInfo(u32, u32, u16, u16, u16, u16, u32, b8);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    u16 m_usGoldRatio;  // offset: 0x10
    u16 m_usExpRatio;  // offset: 0x12
    u16 m_usRimRatio;  // offset: 0x14
    u16 m_usAreaPointRatio;  // offset: 0x16
    u32 m_unDorb;  // offset: 0x18
    b8 m_bIsReceived;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataQuestPhaseEventParam : public CPacketDataBase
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
    explicit CDataQuestPhaseEventParam();
    explicit CDataQuestPhaseEventParam(u32, u32, u32);
public:
    u32 m_unType;  // offset: 0x8
    u32 m_unIndex;  // offset: 0xc
    u32 m_unValue;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestPointDetailRecord : public CPacketDataBase
{
    friend class cCycle04QuestManager;
    friend class cCycleQuestManagerBase;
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
    explicit CDataQuestPointDetailRecord();
    explicit CDataQuestPointDetailRecord(u32, u32);
public:
    u32 m_unQuestPointRecordId;  // offset: 0x8
    u32 m_unPoint;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestProcessNo : public CPacketDataBase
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
    explicit CDataQuestProcessNo();
    explicit CDataQuestProcessNo(u16);
public:
    u16 m_usProcessNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestProgressWork : public CPacketDataBase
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
    explicit CDataQuestProgressWork();
    explicit CDataQuestProgressWork(u32, s32, s32, s32, s32);
public:
    u32 m_unCommandNo;  // offset: 0x8
    s32 m_nWork01;  // offset: 0xc
    s32 m_nWork02;  // offset: 0x10
    s32 m_nWork03;  // offset: 0x14
    s32 m_nWork04;  // offset: 0x18
    static MyDTI DTI;
};

class CDataQuestRandomRewardRank : public CPacketDataBase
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
    explicit CDataQuestRandomRewardRank();
    explicit CDataQuestRandomRewardRank(u8, u16);
public:
    u8 m_ucRank;  // offset: 0x8
    u16 m_usWeight;  // offset: 0xa
    static MyDTI DTI;
};

class CDataQuestScheduleId : public CPacketDataBase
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
    explicit CDataQuestScheduleId();
    explicit CDataQuestScheduleId(u32);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    static MyDTI DTI;
};

class CDataQuestSetInfo : public CPacketDataBase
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
    explicit CDataQuestSetInfo();
    explicit CDataQuestSetInfo(u32, u32);
public:
    u32 m_unStageNo;  // offset: 0x8
    u32 m_unGroupId;  // offset: 0xc
    static MyDTI DTI;
};

class CDataQuestSwitchRewardBase : public CPacketDataBase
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
    explicit CDataQuestSwitchRewardBase();
    explicit CDataQuestSwitchRewardBase(u32, s64, u32, u32);
public:
    u32 m_unBaseId;  // offset: 0x8
    s64 m_llBaseTime;  // offset: 0x10
    u32 m_unSwitchHour;  // offset: 0x18
    u32 m_unSwitchNum;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataQuestTalkInfo : public CPacketDataBase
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
    explicit CDataQuestTalkInfo();
    explicit CDataQuestTalkInfo(u32, u16, b8);
public:
    u32 m_unTalkNo;  // offset: 0x8
    u16 m_usNpcId;  // offset: 0xc
    b8 m_bIsOneOnly;  // offset: 0xe
    static MyDTI DTI;
};

class CDataRaidBossEnemyParam : public CPacketDataBase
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
    explicit CDataRaidBossEnemyParam();
    explicit CDataRaidBossEnemyParam(u32, u32, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16, u16);
public:
    u32 m_unRaidBossId;  // offset: 0x8
    u32 m_unRateHp;  // offset: 0xc
    u16 m_usRateHpPart;  // offset: 0x10
    u16 m_usRateShrinkDef;  // offset: 0x12
    u16 m_usRateShrinkDefPart;  // offset: 0x14
    u16 m_usRateBlowDef;  // offset: 0x16
    u16 m_usRateBlowDefPart;  // offset: 0x18
    u16 m_usRateOcdDef;  // offset: 0x1a
    u16 m_usRateOcdAtk;  // offset: 0x1c
    u16 m_usRateShakeDef;  // offset: 0x1e
    u16 m_usRateDownDef;  // offset: 0x20
    u16 m_usRateStr;  // offset: 0x22
    u16 m_usRatePhyAtkBase;  // offset: 0x24
    u16 m_usRateMagAtkBase;  // offset: 0x26
    u16 m_usRatePhyDefBase;  // offset: 0x28
    u16 m_usRateMagDefBase;  // offset: 0x2a
    static MyDTI DTI;
};

class CDataRewardAbility : public CPacketDataBase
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
    explicit CDataRewardAbility();
    explicit CDataRewardAbility(u32);
public:
    u32 m_unAbilityNo;  // offset: 0x8
    static MyDTI DTI;
};

class CDataRewardBoxItem : public CPacketDataBase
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
    explicit CDataRewardBoxItem();
    explicit CDataRewardBoxItem(u32 in_ItemId, u16 in_Num, const char* in_strUID, u8 in_Type, b8 in_IsCharge, b8 in_IsHelp);
public:
    u32 m_unItemId;  // offset: 0x8
    u16 m_usNum;  // offset: 0xc
    MtString m_wstrUID;  // offset: 0x10
    u8 m_ucType;  // offset: 0x18
    b8 m_bIsCharge;  // offset: 0x19
    b8 m_bIsHelp;  // offset: 0x1a
    static MyDTI DTI;
};

class CDataRewardBoxRecord : public CPacketDataBase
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
    explicit CDataRewardBoxRecord();
    explicit CDataRewardBoxRecord(u32, u32, const MtTypedArray<CDataRewardBoxItem>&);
public:
    u32 m_unListNo;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    MtTypedArray<CDataRewardBoxItem> m_RewardItemList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataRewardItem : public CPacketDataBase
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
    explicit CDataRewardItem();
    explicit CDataRewardItem(u32, u16);
public:
    u32 m_unItemId;  // offset: 0x8
    u16 m_usNum;  // offset: 0xc
    static MyDTI DTI;
};

class CDataRewardItemDetail : public CPacketDataBase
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
    explicit CDataRewardItemDetail();
    explicit CDataRewardItemDetail(u32, u16, u8);
public:
    u32 m_unItemId;  // offset: 0x8
    u16 m_usNum;  // offset: 0xc
    u8 m_ucType;  // offset: 0xe
    static MyDTI DTI;
};

class CDataRewardJobValue : public CPacketDataBase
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
    explicit CDataRewardJobValue();
    explicit CDataRewardJobValue(u8, u32, u32);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unAddPoint;  // offset: 0xc
    u32 m_unExtraBonusPoint;  // offset: 0x10
    static MyDTI DTI;
};

class CDataRewardWalletPoint : public CPacketDataBase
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
    explicit CDataRewardWalletPoint();
    explicit CDataRewardWalletPoint(u8, u32, u32);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unAddPoint;  // offset: 0xc
    u32 m_unExtraBonusPoint;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSetQuestDetail : public CPacketDataBase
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
    explicit CDataSetQuestDetail();
    explicit CDataSetQuestDetail(u32, u32, u32, u32, u16, u16, u16, u16, u16, u8, u8, u8, u8, u8, b8);
public:
    u32 m_unImageId;  // offset: 0x8
    u32 m_unClearCount;  // offset: 0xc
    u32 m_unClearCharacterNum;  // offset: 0x10
    u32 m_unBaseAreaPoint;  // offset: 0x14
    u16 m_usUndiscoveryGoldRatio;  // offset: 0x18
    u16 m_usUndiscoveryExpRatio;  // offset: 0x1a
    u16 m_usUndiscoveryRimRatio;  // offset: 0x1c
    u16 m_usLeaderCompleteNum;  // offset: 0x1e
    u16 m_usRepeatRewardType;  // offset: 0x20
    u8 m_ucRepeatRewardValue;  // offset: 0x22
    u8 m_ucRepeatRewardCompleteNum;  // offset: 0x23
    u8 m_ucRandomRewardNum;  // offset: 0x24
    u8 m_ucChargeRewardNum;  // offset: 0x25
    u8 m_ucProgressBonusNum;  // offset: 0x26
    b8 m_bIsDiscovery;  // offset: 0x27
    static MyDTI DTI;
};

class CDataSetQuestHintPrice : public CPacketDataBase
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
    explicit CDataSetQuestHintPrice();
    explicit CDataSetQuestHintPrice(u32, u32);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unPrice;  // offset: 0xc
    static MyDTI DTI;
};

class CDataBorderRewardRecord : public CPacketDataBase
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
    explicit CDataBorderRewardRecord();
    explicit CDataBorderRewardRecord(u32, u32, u32, u32, u32, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardAbility>&);
public:
    u32 m_unScore;  // offset: 0x8
    u32 m_unGold;  // offset: 0xc
    u32 m_unExp;  // offset: 0x10
    u32 m_unRim;  // offset: 0x14
    u32 m_unBorb;  // offset: 0x18
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x20
    MtTypedArray<CDataRewardAbility> m_RewardAbilityList;  // offset: 0x40
    static MyDTI DTI;
};

class CDataContentsPlayEnd : public CPacketDataBase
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
    explicit CDataContentsPlayEnd();
    explicit CDataContentsPlayEnd(u32, u32, u32, u32, const MtTypedArray<CDataRewardItemDetail>&);
public:
    u32 m_unGold;  // offset: 0x8
    u32 m_unExp;  // offset: 0xc
    u32 m_unRim;  // offset: 0x10
    u32 m_unPlayTimeMillSec;  // offset: 0x14
    MtTypedArray<CDataRewardItemDetail> m_RewardItemDetailList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataContentsPointBonus : public CPacketDataBase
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
    explicit CDataContentsPointBonus();
    explicit CDataContentsPointBonus(u32, const MtTypedArray<CDataKeyValue>&);
public:
    u32 m_unContentsPointBonusId;  // offset: 0x8
    MtTypedArray<CDataKeyValue> m_ContentsPointBonusList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCycleContentsExtraReward : public CPacketDataBase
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
    explicit CDataCycleContentsExtraReward();
    explicit CDataCycleContentsExtraReward(u8, const MtTypedArray<CDataRewardAbility>&);
public:
    u8 m_ucType;  // offset: 0x8
    MtTypedArray<CDataRewardAbility> m_RewardAbilityList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCycleContentsNews : public CPacketDataBase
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
    explicit CDataCycleContentsNews();
    explicit CDataCycleContentsNews(u32, u64, u64, u8, u32, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataCycleContentsNewsDetail>&, const MtTypedArray<CDataCycleContentsRank>&, u32, u32, b8);
public:
    u32 m_unCycleContentsScheduleId;  // offset: 0x8
    u64 m_ullBegin;  // offset: 0x10
    u64 m_ullEnd;  // offset: 0x18
    u8 m_ucCategory;  // offset: 0x20
    u32 m_unCategoryType;  // offset: 0x24
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x28
    MtTypedArray<CDataCycleContentsNewsDetail> m_DetailList;  // offset: 0x48
    MtTypedArray<CDataCycleContentsRank> m_CycleContentsRankList;  // offset: 0x68
    u32 m_unTotalPoint;  // offset: 0x88
    u32 m_unPlayNum;  // offset: 0x8c
    b8 m_bIsCreateRanking;  // offset: 0x90
    static MyDTI DTI;
};

class CDataCycleContentsPenalty : public CPacketDataBase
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
    explicit CDataCycleContentsPenalty();
    explicit CDataCycleContentsPenalty(u32, const MtTypedArray<CDataPenaltyRatio>&);
public:
    u32 m_unCycleContentsPenaltyId;  // offset: 0x8
    MtTypedArray<CDataPenaltyRatio> m_PenaltyRatioList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataCycleContentsReward : public CPacketDataBase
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
    explicit CDataCycleContentsReward();
    explicit CDataCycleContentsReward(u8, const MtTypedArray<CDataRewardWalletPoint>&, const MtTypedArray<CDataRewardJobValue>&, const MtTypedArray<CDataRewardAbility>&);
public:
    u8 m_ucType;  // offset: 0x8
    MtTypedArray<CDataRewardWalletPoint> m_RewardWalletPointList;  // offset: 0x10
    MtTypedArray<CDataRewardJobValue> m_RewardJobValueList;  // offset: 0x30
    MtTypedArray<CDataRewardAbility> m_RewardAbilityList;  // offset: 0x50
    static MyDTI DTI;
};

class CDataPawnDungeonReward : public CPacketDataBase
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
    explicit CDataPawnDungeonReward();
    explicit CDataPawnDungeonReward(u32, u32, u32, u32, const MtTypedArray<CDataRewardItem>&);
public:
    u32 m_unGold;  // offset: 0x8
    u32 m_unExp;  // offset: 0xc
    u32 m_unRim;  // offset: 0x10
    u32 m_unDorb;  // offset: 0x14
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataPointRewardItem : public CPacketDataBase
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
    explicit CDataPointRewardItem();
    explicit CDataPointRewardItem(const CRewardItem&, u16);
public:
    CRewardItem m_RewardItem;  // offset: 0x8
    u16 m_usDispType;  // offset: 0x18
    static MyDTI DTI;
};

class CDataPriorityQuest : public CPacketDataBase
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
    explicit CDataPriorityQuest();
    explicit CDataPriorityQuest(u32, u32, const MtTypedArray<CDataQuestAnnounce>&, const MtTypedArray<CDataQuestProgressWork>&);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    MtTypedArray<CDataQuestAnnounce> m_QuestAnnounceList;  // offset: 0x10
    MtTypedArray<CDataQuestProgressWork> m_WorkList;  // offset: 0x30
    static MyDTI DTI;
};

class CDataPriorityQuestSetting : public CPacketDataBase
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
    explicit CDataPriorityQuestSetting();
    explicit CDataPriorityQuestSetting(u32, const MtTypedArray<CDataPriorityQuest>&);
public:
    u32 m_unCharacterId;  // offset: 0x8
    MtTypedArray<CDataPriorityQuest> m_PriorityQuestList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestContentsSituationInfoDetail : public CPacketDataBase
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
    explicit CDataQuestContentsSituationInfoDetail();
    explicit CDataQuestContentsSituationInfoDetail(u32, u32, u32, u16, u8, const MtTypedArray<CDataQuestOrderConditionParam>&, const MtTypedArray<CDataRewardItem>&, u32, b8);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    u32 m_unBaseLevel;  // offset: 0x10
    u16 m_usContentJoinItemRank;  // offset: 0x14
    u8 m_ucNoticeType;  // offset: 0x16
    MtTypedArray<CDataQuestOrderConditionParam> m_QuestOrderConditionParamList;  // offset: 0x18
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x38
    u32 m_unClearTimePointBonus;  // offset: 0x58
    b8 m_bIsEnable;  // offset: 0x5c
    static MyDTI DTI;
};

class CDataQuestLayoutFlagSetInfo : public CPacketDataBase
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
    explicit CDataQuestLayoutFlagSetInfo();
    explicit CDataQuestLayoutFlagSetInfo(u32, const MtTypedArray<CDataQuestSetInfo>&);
public:
    u32 m_unLayoutFlagNo;  // offset: 0x8
    MtTypedArray<CDataQuestSetInfo> m_SetInfoList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestListDetail : public CPacketDataBase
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
    explicit CDataQuestListDetail();
    explicit CDataQuestListDetail(u32, u32, u32, u32, u32, u32, u16, u16, u16, u16, u16, u8, u8, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardItem>&);
public:
    u32 m_unAreaId;  // offset: 0x8
    u32 m_unDetailMsgId;  // offset: 0xc
    u32 m_unBaseAreaPoint;  // offset: 0x10
    u32 m_unBaseExp;  // offset: 0x14
    u32 m_unBaseGold;  // offset: 0x18
    u32 m_unBaseRim;  // offset: 0x1c
    u16 m_usExpRatio;  // offset: 0x20
    u16 m_usGoldRatio;  // offset: 0x22
    u16 m_usRimRatio;  // offset: 0x24
    u16 m_usLeaderCompleteNum;  // offset: 0x26
    u16 m_usRepeatRewardType;  // offset: 0x28
    u8 m_ucRepeatRewardValue;  // offset: 0x2a
    u8 m_ucRepeatRewardCompleteNum;  // offset: 0x2b
    MtTypedArray<CDataRewardItem> m_FixedRewardSelectItemList;  // offset: 0x30
    MtTypedArray<CDataRewardItem> m_FixedRewardItemList;  // offset: 0x50
    static MyDTI DTI;
};

class CDataQuestLog : public CPacketDataBase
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
    explicit CDataQuestLog();
    explicit CDataQuestLog(const MtTypedArray<CDataQuestAnnounce>&, const MtTypedArray<CDataQuestTalkInfo>&);
public:
    MtTypedArray<CDataQuestAnnounce> m_QuestAnnounceList;  // offset: 0x8
    MtTypedArray<CDataQuestTalkInfo> m_QuestTalkInfoList;  // offset: 0x28
    static MyDTI DTI;
};

class CDataQuestOrderCondition : public CPacketDataBase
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
    explicit CDataQuestOrderCondition();
    explicit CDataQuestOrderCondition(u32, const MtTypedArray<CDataQuestOrderConditionParam>&);
public:
    u32 m_unQuestOrderConditionId;  // offset: 0x8
    MtTypedArray<CDataQuestOrderConditionParam> m_QuestOrderConditionParamList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestPhaseEvent : public CPacketDataBase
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
    explicit CDataQuestPhaseEvent();
    explicit CDataQuestPhaseEvent(u32, const MtTypedArray<CDataQuestPhaseEventParam>&);
public:
    u32 m_unEventId;  // offset: 0x8
    MtTypedArray<CDataQuestPhaseEventParam> m_Params;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestPointDetail : public CPacketDataBase
{
    friend class cCycle04QuestManager;
    friend class cCycleQuestManagerBase;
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
    explicit CDataQuestPointDetail();
    explicit CDataQuestPointDetail(const MtTypedArray<CDataQuestPointDetailRecord>&, const MtTypedArray<CDataQuestPointDetailRecord>&, const MtTypedArray<CDataQuestPointDetailRecord>&, const MtTypedArray<CDataQuestPointDetailRecord>&);
public:
    MtTypedArray<CDataQuestPointDetailRecord> m_QuestPointList;  // offset: 0x8
    MtTypedArray<CDataQuestPointDetailRecord> m_QuestEnemyPointList;  // offset: 0x28
    MtTypedArray<CDataQuestPointDetailRecord> m_QuestRegionBreakPointList;  // offset: 0x48
    MtTypedArray<CDataQuestPointDetailRecord> m_QuestDeliveryPointList;  // offset: 0x68
    static MyDTI DTI;
};

class CDataQuestPointRewardRecord : public CPacketDataBase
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
    explicit CDataQuestPointRewardRecord();
    explicit CDataQuestPointRewardRecord(u32, const MtTypedArray<CDataPointRewardItem>&);
public:
    u32 m_unProbability;  // offset: 0x8
    MtTypedArray<CDataPointRewardItem> m_RewardItemList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestProcessState : public CPacketDataBase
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
    explicit CDataQuestProcessState();
    explicit CDataQuestProcessState(u16, u16, u16, const MtTypedArray<CDataQuestProgressWork>&, const MtTypedArray<MtTypedArray<CDataQuestCommand> >&, const MtTypedArray<CDataQuestCommand>&);
public:
    u16 m_usProcessNo;  // offset: 0x8
    u16 m_usSequenceNo;  // offset: 0xa
    u16 m_usBlockNo;  // offset: 0xc
    MtTypedArray<CDataQuestProgressWork> m_WorkList;  // offset: 0x10
    MtTypedArray<MtTypedArray<CDataQuestCommand> > m_CheckCommandList;  // offset: 0x30
    MtTypedArray<CDataQuestCommand> m_ResultCommandList;  // offset: 0x50
    static MyDTI DTI;
};

class CDataQuestProgressInfo : public CPacketDataBase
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
    explicit CDataQuestProgressInfo();
    explicit CDataQuestProgressInfo(u16, u16, u16, const MtTypedArray<CDataQuestProgressWork>&);
public:
    u16 m_usProcessNo;  // offset: 0x8
    u16 m_usSequenceNo;  // offset: 0xa
    u16 m_usBlockNo;  // offset: 0xc
    MtTypedArray<CDataQuestProgressWork> m_WorkList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataQuestRandomRewardItem : public CPacketDataBase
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
    explicit CDataQuestRandomRewardItem();
    explicit CDataQuestRandomRewardItem(const CRewardItem&, const MtTypedArray<CDataQuestRandomRewardRank>&);
public:
    CRewardItem m_RewardItem;  // offset: 0x8
    MtTypedArray<CDataQuestRandomRewardRank> m_QuestRandomRewardRankList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataQuestSwitchReward : public CPacketDataBase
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
    explicit CDataQuestSwitchReward();
    explicit CDataQuestSwitchReward(u32, u32, u8, u8, const MtTypedArray<CDataQuestRandomRewardItem>&);
public:
    u32 m_unBaseId;  // offset: 0x8
    u32 m_unSwitchNo;  // offset: 0xc
    u8 m_ucType;  // offset: 0x10
    u8 m_ucEnableRank;  // offset: 0x11
    MtTypedArray<CDataQuestRandomRewardItem> m_QuestRandomRewardItemList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataRankingRewardRecord : public CPacketDataBase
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
    explicit CDataRankingRewardRecord();
    explicit CDataRankingRewardRecord(u32, u32, u32, u32, u32, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardAbility>&);
public:
    u32 m_unRank;  // offset: 0x8
    u32 m_unGold;  // offset: 0xc
    u32 m_unExp;  // offset: 0x10
    u32 m_unRim;  // offset: 0x14
    u32 m_unBorb;  // offset: 0x18
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x20
    MtTypedArray<CDataRewardAbility> m_RewardAbilityList;  // offset: 0x40
    static MyDTI DTI;
};

class CDataSetQuestInfoList : public CPacketDataBase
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
    explicit CDataSetQuestInfoList();
    explicit CDataSetQuestInfoList(u32, u32, u64, u32, u32, u16, u32, u32, u32, u32, u32, const MtTypedArray<CDataCommonU32>&, u8, u8, u16, b8, const MtTypedArray<CDataQuestEnemyInfo>&, const MtTypedArray<CDataQuestLayoutFlagSetInfo>&, const MtTypedArray<CDataDeliveryItem>&);
public:
    u32 m_unQuestScheduleId;  // offset: 0x8
    u32 m_unQuestId;  // offset: 0xc
    u64 m_ullEndDistributionDate;  // offset: 0x10
    u32 m_unImageId;  // offset: 0x18
    u32 m_unBaseLevel;  // offset: 0x1c
    u16 m_usContentJoinItemRank;  // offset: 0x20
    u32 m_unDiscoverRewardItemId;  // offset: 0x24
    u32 m_unDiscoverRewardBonusGold;  // offset: 0x28
    u32 m_unDiscoverRewardBonusExp;  // offset: 0x2c
    u32 m_unDiscoverRewardBonusRim;  // offset: 0x30
    u32 m_unQuickPartyPopularity;  // offset: 0x34
    MtTypedArray<CDataCommonU32> m_SelectRewardItemIdList;  // offset: 0x38
    u8 m_ucRandomRewardNum;  // offset: 0x58
    u8 m_ucChargeRewardNum;  // offset: 0x59
    u16 m_usCompleteNum;  // offset: 0x5a
    b8 m_bIsDiscovery;  // offset: 0x5c
    MtTypedArray<CDataQuestEnemyInfo> m_QuestEnemyInfoList;  // offset: 0x60
    MtTypedArray<CDataQuestLayoutFlagSetInfo> m_QuestLayoutFlagSetInfoList;  // offset: 0x80
    MtTypedArray<CDataDeliveryItem> m_DeliveryItemList;  // offset: 0xa0
    static MyDTI DTI;
};

class CDataSetQuestOpenDate : public CPacketDataBase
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
    explicit CDataSetQuestOpenDate();
    explicit CDataSetQuestOpenDate(u64, u32, const CSetQuestInfoList&);
public:
    u64 m_ullOpenDate;  // offset: 0x8
    u32 m_unAreaId;  // offset: 0x10
    CSetQuestInfoList m_SetQuestInfo;  // offset: 0x18
    static MyDTI DTI;
};

class CDataBorderReward : public CPacketDataBase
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
    explicit CDataBorderReward();
    explicit CDataBorderReward(u32, const MtTypedArray<CDataBorderRewardRecord>&);
public:
    u32 m_unType;  // offset: 0x8
    MtTypedArray<CDataBorderRewardRecord> m_BorderRewardRecordList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataContentsPlayStartData : public CPacketDataBase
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
    explicit CDataContentsPlayStartData();
    explicit CDataContentsPlayStartData(u32, u32, u32, u32, u8, const MtTypedArray<CDataQuestProcessState>&, const MtTypedArray<CDataQuestEnemyInfo>&, const MtTypedArray<CDataQuestLayoutFlagSetInfo>&, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unKeyId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    u32 m_unQuestId;  // offset: 0x10
    u32 m_unBaseLevel;  // offset: 0x14
    u8 m_ucStartPos;  // offset: 0x18
    MtTypedArray<CDataQuestProcessState> m_QuestProcessStateList;  // offset: 0x20
    MtTypedArray<CDataQuestEnemyInfo> m_QuestEnemyInfoList;  // offset: 0x40
    MtTypedArray<CDataQuestLayoutFlagSetInfo> m_QuestLayoutFlagSetInfoList;  // offset: 0x60
    MtTypedArray<CDataCommonU32> m_QuestPhaseGroupIdList;  // offset: 0x80
    static MyDTI DTI;
};

class CDataCycleContentsNoticeData : public CPacketDataBase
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
    explicit CDataCycleContentsNoticeData();
    explicit CDataCycleContentsNoticeData(u32, u32, u32, u32, u64, u8, u8, u8, b8, b8, const MtTypedArray<CDataQuestProcessState>&);
public:
    u32 m_unCycleContentsScheduleId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    u32 m_unQuestId;  // offset: 0x10
    u32 m_unCategoryType;  // offset: 0x14
    u64 m_ullEnd;  // offset: 0x18
    u8 m_ucNoticeType;  // offset: 0x20
    u8 m_ucIsSystemNotice;  // offset: 0x21
    u8 m_ucPartyMemberNum;  // offset: 0x22
    b8 m_bIsPlay;  // offset: 0x23
    b8 m_bIsGetReward;  // offset: 0x24
    MtTypedArray<CDataQuestProcessState> m_QuestProcessStateList;  // offset: 0x28
    static MyDTI DTI;
};

class CDataCycleContentsPlayEnd : public CPacketDataBase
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
    explicit CDataCycleContentsPlayEnd();
    explicit CDataCycleContentsPlayEnd(u32, u32, u32, u32, u32, u32, u32, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardItem>&, const CQuestPointDetail&, u32, u32, u32, u16, u16, u16, u8, u32, u32, u32, b8, b8, b8);
public:
    u32 m_unGold;  // offset: 0x8
    u32 m_unExp;  // offset: 0xc
    u32 m_unRim;  // offset: 0x10
    u32 m_unDorb;  // offset: 0x14
    u32 m_unJobPoint;  // offset: 0x18
    u32 m_unExtraExp;  // offset: 0x1c
    u32 m_unExtraJobPoint;  // offset: 0x20
    MtTypedArray<CDataRewardItem> m_RewardItemList;  // offset: 0x28
    MtTypedArray<CDataRewardItem> m_RegionBreakRewardItemList;  // offset: 0x48
    CQuestPointDetail m_QuestPointDetail;  // offset: 0x68
    u32 m_unQuestPointGrandTotal;  // offset: 0xf0
    u32 m_unQuestPointTotal;  // offset: 0xf4
    u32 m_unExtraQuestPointTotal;  // offset: 0xf8
    u16 m_usQuestPointChargeBonusRatio;  // offset: 0xfc
    u16 m_usClearTimeBonusRatio;  // offset: 0xfe
    u16 m_usPenaltyNum;  // offset: 0x100
    u8 m_ucPenaltyRatio;  // offset: 0x102
    u32 m_unQuestPointTechnical;  // offset: 0x104
    u32 m_unMaxQuestPointTechnical;  // offset: 0x108
    u32 m_unTimePoint;  // offset: 0x10c
    b8 m_bHasRegionBreakReward;  // offset: 0x110
    b8 m_bIsUpdateTechnicalScore;  // offset: 0x111
    b8 m_bIsCreateRanking;  // offset: 0x112
    static MyDTI DTI;
};

class CDataCycleContentsPlayStartData : public CPacketDataBase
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
    explicit CDataCycleContentsPlayStartData();
    explicit CDataCycleContentsPlayStartData(u32, u32, u32, u32, u32, u8, const MtTypedArray<CDataQuestProcessState>&, const MtTypedArray<CDataQuestEnemyInfo>&, const MtTypedArray<CDataQuestLayoutFlagSetInfo>&);
public:
    u32 m_unCycleContentsScheduleId;  // offset: 0x8
    u32 m_unKeyId;  // offset: 0xc
    u32 m_unQuestScheduleId;  // offset: 0x10
    u32 m_unQuestId;  // offset: 0x14
    u32 m_unBaseLevel;  // offset: 0x18
    u8 m_ucStartPos;  // offset: 0x1c
    MtTypedArray<CDataQuestProcessState> m_QuestProcessStateList;  // offset: 0x20
    MtTypedArray<CDataQuestEnemyInfo> m_QuestEnemyInfoList;  // offset: 0x40
    MtTypedArray<CDataQuestLayoutFlagSetInfo> m_QuestLayoutFlagSetInfoList;  // offset: 0x60
    static MyDTI DTI;
};

class CDataFortDefenseNoticeData : public CPacketDataBase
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
    explicit CDataFortDefenseNoticeData();
    explicit CDataFortDefenseNoticeData(const CCycleContentsNoticeData&);
public:
    CCycleContentsNoticeData m_Common;  // offset: 0x8
    static MyDTI DTI;
};

class CDataFortDefensePlayStartData : public CPacketDataBase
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
    explicit CDataFortDefensePlayStartData();
    explicit CDataFortDefensePlayStartData(const CCycleContentsPlayStartData&, u32);
public:
    CCycleContentsPlayStartData m_Common;  // offset: 0x8
    u32 m_unWarSituationLevel;  // offset: 0x88
    static MyDTI DTI;
};

class CDataPawnDungeonNoticeData : public CPacketDataBase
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
    explicit CDataPawnDungeonNoticeData();
    explicit CDataPawnDungeonNoticeData(const CCycleContentsNoticeData&);
public:
    CCycleContentsNoticeData m_Common;  // offset: 0x8
    static MyDTI DTI;
};

class CDataPawnDungeonPlayStartData : public CPacketDataBase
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
    explicit CDataPawnDungeonPlayStartData();
    explicit CDataPawnDungeonPlayStartData(const CCycleContentsPlayStartData&, u32, b8);
public:
    CCycleContentsPlayStartData m_Common;  // offset: 0x8
    u32 m_unStageId;  // offset: 0x88
    b8 m_bIsExistNewPawn;  // offset: 0x8c
    static MyDTI DTI;
};

class CDataQuestList : public CPacketDataBase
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
    explicit CDataQuestList();
    explicit CDataQuestList(u32, u32, u32, u32, u16, u32, u32, u32, u32, u32, u32, u64, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataQuestOrderConditionParam>&, const CQuestLog&, const MtTypedArray<CDataQuestFlag>&, const MtTypedArray<CDataQuestLayoutFlag>&, const MtTypedArray<CDataQuestProcessState>&, const MtTypedArray<CDataQuestEnemyInfo>&, const MtTypedArray<CDataQuestLayoutFlagSetInfo>&, const MtTypedArray<CDataDeliveryItem>&, b8);
public:
    u32 m_unKeyId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    u32 m_unQuestId;  // offset: 0x10
    u32 m_unBaseLevel;  // offset: 0x14
    u16 m_usContentJoinItemRank;  // offset: 0x18
    u32 m_unBaseGold;  // offset: 0x1c
    u32 m_unBaseExp;  // offset: 0x20
    u32 m_unBaseRim;  // offset: 0x24
    u32 m_unOrderNpcId;  // offset: 0x28
    u32 m_unNameMsgId;  // offset: 0x2c
    u32 m_unDetailMsgId;  // offset: 0x30
    u64 m_ullEndDistributionDate;  // offset: 0x38
    MtTypedArray<CDataRewardItem> m_FixedRewardItemList;  // offset: 0x40
    MtTypedArray<CDataRewardItem> m_FixedRewardSelectItemList;  // offset: 0x60
    MtTypedArray<CDataQuestOrderConditionParam> m_QuestOrderConditionParamList;  // offset: 0x80
    CQuestLog m_QuestLog;  // offset: 0xa0
    MtTypedArray<CDataQuestFlag> m_QuestFlagList;  // offset: 0xe8
    MtTypedArray<CDataQuestLayoutFlag> m_QuestLayoutFlagList;  // offset: 0x108
    MtTypedArray<CDataQuestProcessState> m_QuestProcessStateList;  // offset: 0x128
    MtTypedArray<CDataQuestEnemyInfo> m_QuestEnemyInfoList;  // offset: 0x148
    MtTypedArray<CDataQuestLayoutFlagSetInfo> m_QuestLayoutFlagSetInfoList;  // offset: 0x168
    MtTypedArray<CDataDeliveryItem> m_DeliveryItemList;  // offset: 0x188
    b8 m_bIsClientOrder;  // offset: 0x1a8
    static MyDTI DTI;
};

class CDataQuestOrderList : public CPacketDataBase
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
    explicit CDataQuestOrderList();
    explicit CDataQuestOrderList(u32, u32, u32, u32, u32, u16, u32, u32, u32, u32, u32, u32, u64, u64, const MtTypedArray<CDataRewardItem>&, const MtTypedArray<CDataRewardItem>&, const CQuestLog&, const MtTypedArray<CDataQuestFlag>&, const MtTypedArray<CDataQuestLayoutFlag>&, const MtTypedArray<CDataQuestProcessState>&, const MtTypedArray<CDataQuestOrderConditionParam>&, const MtTypedArray<CDataQuestEnemyInfo>&, const MtTypedArray<CDataQuestLayoutFlagSetInfo>&, b8, b8, b8);
public:
    u32 m_unKeyId;  // offset: 0x8
    u32 m_unQuestScheduleId;  // offset: 0xc
    u32 m_unQuestId;  // offset: 0x10
    u32 m_unAreaId;  // offset: 0x14
    u32 m_unBaseLevel;  // offset: 0x18
    u16 m_usContentJoinItemRank;  // offset: 0x1c
    u32 m_unBaseGold;  // offset: 0x20
    u32 m_unBaseExp;  // offset: 0x24
    u32 m_unBaseRim;  // offset: 0x28
    u32 m_unOrderNpcId;  // offset: 0x2c
    u32 m_unNameMsgId;  // offset: 0x30
    u32 m_unDetailMsgId;  // offset: 0x34
    u64 m_ullOrderDate;  // offset: 0x38
    u64 m_ullEndDistributionDate;  // offset: 0x40
    MtTypedArray<CDataRewardItem> m_FixedRewardItemList;  // offset: 0x48
    MtTypedArray<CDataRewardItem> m_FixedRewardSelectItemList;  // offset: 0x68
    CQuestLog m_QuestLog;  // offset: 0x88
    MtTypedArray<CDataQuestFlag> m_QuestFlagList;  // offset: 0xd0
    MtTypedArray<CDataQuestLayoutFlag> m_QuestLayoutFlagList;  // offset: 0xf0
    MtTypedArray<CDataQuestProcessState> m_QuestProcessStateList;  // offset: 0x110
    MtTypedArray<CDataQuestOrderConditionParam> m_QuestOrderConditionParamList;  // offset: 0x130
    MtTypedArray<CDataQuestEnemyInfo> m_QuestEnemyInfoList;  // offset: 0x150
    MtTypedArray<CDataQuestLayoutFlagSetInfo> m_QuestLayoutFlagSetInfoList;  // offset: 0x170
    b8 m_bIsClientOrder;  // offset: 0x190
    b8 m_bIsEnable;  // offset: 0x191
    b8 m_bCanProgress;  // offset: 0x192
    static MyDTI DTI;
};

class CDataQuestPointRewardBorder : public CPacketDataBase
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
    explicit CDataQuestPointRewardBorder();
    explicit CDataQuestPointRewardBorder(u32, u32, u32, u32, u32, u32, const MtTypedArray<CDataQuestPointRewardRecord>&);
public:
    u32 m_unScore;  // offset: 0x8
    u32 m_unGold;  // offset: 0xc
    u32 m_unExp;  // offset: 0x10
    u32 m_unRim;  // offset: 0x14
    u32 m_unDorb;  // offset: 0x18
    u32 m_unJobPoint;  // offset: 0x1c
    MtTypedArray<CDataQuestPointRewardRecord> m_QuestPointRewardRecordList;  // offset: 0x20
    static MyDTI DTI;
};

class CDataRaidBossNoticeData : public CPacketDataBase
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
    explicit CDataRaidBossNoticeData();
    explicit CDataRaidBossNoticeData(const CCycleContentsNoticeData&, u32, u32);
public:
    CCycleContentsNoticeData m_Common;  // offset: 0x8
    u32 m_unRaidBossType;  // offset: 0x50
    u32 m_unPlayTimeSec;  // offset: 0x54
    static MyDTI DTI;
};

class CDataRaidBossPlayStartData : public CPacketDataBase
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
    explicit CDataRaidBossPlayStartData();
    explicit CDataRaidBossPlayStartData(const CCycleContentsPlayStartData&, const MtTypedArray<CDataClearTimePointBonus>&, const CRaidBossEnemyParam&, const MtTypedArray<CDataHasRegionBreakReward>&);
public:
    CCycleContentsPlayStartData m_Common;  // offset: 0x8
    MtTypedArray<CDataClearTimePointBonus> m_ClearTimePointBonusList;  // offset: 0x88
    CRaidBossEnemyParam m_RaidBossEnemyParam;  // offset: 0xa8
    MtTypedArray<CDataHasRegionBreakReward> m_HasRegionBreakRewardList;  // offset: 0xd8
    static MyDTI DTI;
};

class CDataRankingReward : public CPacketDataBase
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
    explicit CDataRankingReward();
    explicit CDataRankingReward(u32, const MtTypedArray<CDataRankingRewardRecord>&);
public:
    u32 m_unType;  // offset: 0x8
    MtTypedArray<CDataRankingRewardRecord> m_RankingRewardRecordList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataRecommendedQuestInfoList : public CPacketDataBase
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
    explicit CDataRecommendedQuestInfoList();
    explicit CDataRecommendedQuestInfoList(u32, const CSetQuestInfoList&);
public:
    u32 m_unAreaId;  // offset: 0x8
    CSetQuestInfoList m_SetQuestInfo;  // offset: 0x10
    static MyDTI DTI;
};

class CDataSetQuestList : public CPacketDataBase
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
    explicit CDataSetQuestList();
    explicit CDataSetQuestList(const CQuestList&, const CSetQuestDetail&);
public:
    CQuestList m_Param;  // offset: 0x8
    CSetQuestDetail m_Detail;  // offset: 0x1b8
    static MyDTI DTI;
};

class CDataSetQuestOrderList : public CPacketDataBase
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
    explicit CDataSetQuestOrderList();
    explicit CDataSetQuestOrderList(u32, const CQuestOrderList&, const CSetQuestDetail&);
public:
    u32 m_unDistributeId;  // offset: 0x8
    CQuestOrderList m_Param;  // offset: 0x10
    CSetQuestDetail m_Detail;  // offset: 0x1a8
    static MyDTI DTI;
};

class CDataTimeGainQuestList : public CPacketDataBase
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
    explicit CDataTimeGainQuestList();
    explicit CDataTimeGainQuestList(const CQuestList&, u32, b8, b8, b8, b8, u8, const MtTypedArray<CDataRewardItemDetail>&);
public:
    CQuestList m_Param;  // offset: 0x8
    u32 m_unPlayTimeSec;  // offset: 0x1b8
    b8 m_bIsNoTimeup;  // offset: 0x1bc
    b8 m_bIsJoinCharacter;  // offset: 0x1bd
    b8 m_bIsJoinPawn;  // offset: 0x1be
    b8 m_bIsJoinSupportPawn;  // offset: 0x1bf
    u8 m_ucJoinPawnNum;  // offset: 0x1c0
    MtTypedArray<CDataRewardItemDetail> m_RewardItemDetailList;  // offset: 0x1c8
    static MyDTI DTI;
};

class CDataTimeGainQuestPlayStartData : public CPacketDataBase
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
    explicit CDataTimeGainQuestPlayStartData();
    explicit CDataTimeGainQuestPlayStartData(const CContentsPlayStartData&);
public:
    CContentsPlayStartData m_Common;  // offset: 0x8
    static MyDTI DTI;
};

class CDataTimeLimitedQuestList : public CPacketDataBase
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
    explicit CDataTimeLimitedQuestList();
    explicit CDataTimeLimitedQuestList(const CQuestList&, u32, u32);
public:
    CQuestList m_Param;  // offset: 0x8
    u32 m_unBannerId;  // offset: 0x1b8
    u32 m_unTextId;  // offset: 0x1bc
    static MyDTI DTI;
};

class CDataTimeLimitedQuestOrderList : public CPacketDataBase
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
    explicit CDataTimeLimitedQuestOrderList();
    explicit CDataTimeLimitedQuestOrderList(const CQuestOrderList&);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    static MyDTI DTI;
};

class CDataTutorialQuestList : public CPacketDataBase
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
    explicit CDataTutorialQuestList();
    explicit CDataTutorialQuestList(const CQuestList&, u8);
public:
    CQuestList m_Param;  // offset: 0x8
    u8 m_ucEnableCancel;  // offset: 0x1b8
    static MyDTI DTI;
};

class CDataTutorialQuestOrderList : public CPacketDataBase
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
    explicit CDataTutorialQuestOrderList();
    explicit CDataTutorialQuestOrderList(const CQuestOrderList&, u8);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    u8 m_ucEnableCancel;  // offset: 0x1a0
    static MyDTI DTI;
};

class CDataWorldManageQuestList : public CPacketDataBase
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
    explicit CDataWorldManageQuestList();
    explicit CDataWorldManageQuestList(const CQuestList&, u8);
public:
    CQuestList m_Param;  // offset: 0x8
    u8 m_ucIsTutorialGuide;  // offset: 0x1b8
    static MyDTI DTI;
};

class CDataWorldManageQuestOrderList : public CPacketDataBase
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
    explicit CDataWorldManageQuestOrderList();
    explicit CDataWorldManageQuestOrderList(const CQuestOrderList&, u8);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    u8 m_ucIsTutorialGuide;  // offset: 0x1a0
    static MyDTI DTI;
};

class CDataEndContentsGroup : public CPacketDataBase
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
    explicit CDataEndContentsGroup();
    explicit CDataEndContentsGroup(const MtTypedArray<CDataTimeGainQuestList>&);
public:
    MtTypedArray<CDataTimeGainQuestList> m_TimeGainQuestList;  // offset: 0x8
    static MyDTI DTI;
};

class CDataLightQuestList : public CPacketDataBase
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
    explicit CDataLightQuestList();
    explicit CDataLightQuestList(const CQuestList&, const CLightQuestDetail&, const CQuestContents&);
public:
    CQuestList m_Param;  // offset: 0x8
    CLightQuestDetail m_Detail;  // offset: 0x1b8
    CQuestContents m_Contents;  // offset: 0x1d8
    static MyDTI DTI;
};

class CDataLightQuestOrderList : public CPacketDataBase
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
    explicit CDataLightQuestOrderList();
    explicit CDataLightQuestOrderList(const CQuestOrderList&, const CLightQuestDetail&);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    CLightQuestDetail m_Detail;  // offset: 0x1a0
    static MyDTI DTI;
};

class CDataLotQuestList : public CPacketDataBase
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
    explicit CDataLotQuestList();
    explicit CDataLotQuestList(const CQuestList&, const CQuestContents&);
public:
    CQuestList m_Param;  // offset: 0x8
    CQuestContents m_Contents;  // offset: 0x1b8
    static MyDTI DTI;
};

class CDataLotQuestOrderList : public CPacketDataBase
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
    explicit CDataLotQuestOrderList();
    explicit CDataLotQuestOrderList(const CQuestOrderList&, u8);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    u8 m_ucLotQuestType;  // offset: 0x1a0
    static MyDTI DTI;
};

class CDataMainQuestList : public CPacketDataBase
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
    explicit CDataMainQuestList();
    explicit CDataMainQuestList(const CQuestList&);
public:
    CQuestList m_Param;  // offset: 0x8
    static MyDTI DTI;
};

class CDataMainQuestOrderList : public CPacketDataBase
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
    explicit CDataMainQuestOrderList();
    explicit CDataMainQuestOrderList(const CQuestOrderList&);
public:
    CQuestOrderList m_Param;  // offset: 0x8
    static MyDTI DTI;
};

class CDataPartyQuestProgressInfo : public CPacketDataBase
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
    explicit CDataPartyQuestProgressInfo();
    explicit CDataPartyQuestProgressInfo(const MtTypedArray<CDataQuestOrderList>&, const MtTypedArray<CDataQuestIdScheduleId>&, const MtTypedArray<CDataDeliveredItemRecord>&, const MtTypedArray<CDataQuestKeyItemPointRecord>&);
public:
    MtTypedArray<CDataQuestOrderList> m_QuestOrderList;  // offset: 0x8
    MtTypedArray<CDataQuestIdScheduleId> m_SoloQuestOrderList;  // offset: 0x28
    MtTypedArray<CDataDeliveredItemRecord> m_DeliveredItemRecordList;  // offset: 0x48
    MtTypedArray<CDataQuestKeyItemPointRecord> m_QuestKeyItemPointRecordList;  // offset: 0x68
    static MyDTI DTI;
};

class CDataQuestPointReward : public CPacketDataBase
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
    explicit CDataQuestPointReward();
    explicit CDataQuestPointReward(u32, const MtTypedArray<CDataQuestPointRewardBorder>&);
public:
    u32 m_unQuestPointRewardId;  // offset: 0x8
    MtTypedArray<CDataQuestPointRewardBorder> m_QuestPointRewardBorderList;  // offset: 0x10
    static MyDTI DTI;
};

inline void* CDataAreaBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaBonus::CDataAreaBonus() {
    this->m_usRimRatio = 0;
    this->m_usAreaPointRatio = 0;
    this->m_unAreaId = 0;
    this->m_usGoldRatio = 0;
    this->m_usExpRatio = 0;
}

inline void* CDataAreaInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaInfoList::CDataAreaInfoList() {
    this->m_unAreaId = 0;
    this->m_ucWeather = 0;
    this->m_ucUndiscoveredQuestNum = 0;
    this->m_ucHighDiffcultyQuestNum = 0;
    this->m_bIsBonus = false;
}

inline void* CDataBorderReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBorderReward::CDataBorderReward() : m_unType(0u) {
}

inline void* CDataBorderRewardRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBorderRewardRecord::CDataBorderRewardRecord() : m_unBorb(0u), m_unExp(0u), m_unRim(0u), m_unScore(0u), m_unGold(0u) {
}

inline void* CDataClanQuestParamList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanQuestParamList::CDataClanQuestParamList() {
    this->m_unMaxClearNum = 0;
    this->m_unGetCP = 0;
    this->m_unBoardID = 0;
    this->m_unDifficultID = 0;
}

inline void* CDataClearTimePointBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClearTimePointBonus::CDataClearTimePointBonus() {
    this->m_unSeconds = 0;
    this->m_unRatio = 0;
}

inline void* CDataContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContentsPlayEnd::CDataContentsPlayEnd() : m_unRim(0u), m_unPlayTimeMillSec(0u), m_unGold(0u), m_unExp(0u) {
}

inline void* CDataContentsPlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContentsPlayStartData::CDataContentsPlayStartData() : m_ucStartPos(static_cast<u8>(0)), m_unQuestId(0u), m_unBaseLevel(0u), m_unKeyId(0u), m_unQuestScheduleId(0u) {
}

inline void* CDataContentsPointBonus::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataContentsPointBonus::CDataContentsPointBonus() : m_unContentsPointBonusId(0u) {
}

inline void* CDataCycleContentsExtraReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsExtraReward::CDataCycleContentsExtraReward() : m_ucType(static_cast<u8>(0)) {
}

inline void* CDataCycleContentsNews::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsNews::CDataCycleContentsNews() : m_unCycleContentsScheduleId(0u), m_unCategoryType(0u), m_ucCategory(static_cast<u8>(0)), m_ullEnd(0ul), m_ullBegin(0ul) {
    this->m_unTotalPoint = 0;
    this->m_unPlayNum = 0;
    this->m_bIsCreateRanking = false;
}

inline void* CDataCycleContentsNewsDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsNewsDetail::CDataCycleContentsNewsDetail() {
    this->m_ucSituationLevel = 0;
    this->m_usContentJoinItemRank = 0;
    this->m_unQuestId = 0;
    this->m_unBaseLevel = 0;
}

inline void* CDataCycleContentsNoticeData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsNoticeData::CDataCycleContentsNoticeData() : m_bIsGetReward(false), m_ucNoticeType(static_cast<u8>(0)), m_ucIsSystemNotice(static_cast<u8>(0)), m_ucPartyMemberNum(static_cast<u8>(0)), m_bIsPlay(false), m_ullEnd(0ul), m_unQuestId(0u), m_unCategoryType(0u), m_unCycleContentsScheduleId(0u), m_unQuestScheduleId(0u) {
}

inline void* CDataCycleContentsPenalty::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsPenalty::CDataCycleContentsPenalty() : m_unCycleContentsPenaltyId(0u) {
}

inline void* CDataCycleContentsPlayEnd::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataCycleContentsPlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsPlayStartData::CDataCycleContentsPlayStartData() : m_ucStartPos(static_cast<u8>(0)), m_unBaseLevel(0u), m_unQuestScheduleId(0u), m_unQuestId(0u), m_unCycleContentsScheduleId(0u), m_unKeyId(0u) {
}

inline void* CDataCycleContentsRank::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsRank::CDataCycleContentsRank() {
    this->m_ucType = 0;
    this->m_unRank = 0;
    this->m_unScore = 0;
    this->m_ullUpdateDate = 0;
}

inline void* CDataCycleContentsRankingRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataCycleContentsReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsReward::CDataCycleContentsReward() : m_ucType(static_cast<u8>(0)) {
}

inline void* CDataCycleContentsRewardRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsRewardRecord::CDataCycleContentsRewardRecord() {
    this->m_ullRecvMaxDate = 0;
    this->m_bIsExistExtraReward = false;
}

inline void* CDataCycleContentsStateList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataCycleContentsStateList::CDataCycleContentsStateList() {
    this->m_unCycleContentsScheduleId = 0;
    this->m_ucCategory = 0;
    this->m_unCategoryType = 0;
    this->m_ucState = 0;
}

inline void* CDataDeliveredItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDeliveredItem::CDataDeliveredItem() {
    this->m_unItemId = 0;
    this->m_usItemNum = 0;
    this->m_usNeedNum = 0;
}

inline void* CDataDeliveredItemRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDeliveredItemRecord::CDataDeliveredItemRecord() : m_unCharacterId(0u), m_unQuestScheduleId(0u), m_usProcessNo(static_cast<u16>(0)) {
}

inline void* CDataDeliveryItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDeliveryItem::CDataDeliveryItem() {
    this->m_unItemId = 0;
    this->m_usNum = 0;
}

inline void* CDataEndContentsGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataEndContentsGroup::CDataEndContentsGroup() {
}

inline void* CDataExpiredQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataExpiredQuestList::CDataExpiredQuestList() {
    this->m_unQuestScheduleId = 0;
    this->m_unQuestId = 0;
}

inline void* CDataFortDefenseNoticeData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFortDefenseNoticeData::CDataFortDefenseNoticeData() {
}

inline void* CDataFortDefensePlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFortDefensePlayStartData::CDataFortDefensePlayStartData() {
    this->m_unWarSituationLevel = 0;
}

inline void* CDataGetRewardBoxItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataGetRewardBoxItem::CDataGetRewardBoxItem() {
}

inline void* CDataHasRegionBreakReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataHasRegionBreakReward::CDataHasRegionBreakReward() {
    this->m_ucRegionNo = 0;
}

inline void* CDataKeyValue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataKeyValue::CDataKeyValue() {
    this->m_nKey = 0;
    this->m_nValue = 0;
}

inline void* CDataLightQuestClearList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLightQuestClearList::CDataLightQuestClearList() {
    this->m_unScheduleId = 0;
    this->m_unClearNum = 0;
}

inline void* CDataLightQuestDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataLightQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLightQuestList::CDataLightQuestList() {
}

inline void* CDataLightQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLightQuestOrderList::CDataLightQuestOrderList() {
}

inline void* CDataLotQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataLotQuestList::CDataLotQuestList() {
}

inline void* CDataLotQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataMainQuestCompleteInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMainQuestCompleteInfo::CDataMainQuestCompleteInfo() {
    this->m_unTotalNum = 0;
}

inline void* CDataMainQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMainQuestList::CDataMainQuestList() {
}

inline void* CDataMainQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataMainQuestOrderList::CDataMainQuestOrderList() {
}

inline void* CDataOrderConditionInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataOrderConditionInfo::CDataOrderConditionInfo() {
    this->m_unQuestScheduleId = 0;
    this->m_bCanProgress = false;
}

inline void* CDataPartyQuestProgressInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartyQuestProgressInfo::CDataPartyQuestProgressInfo() {
}

inline void* CDataPawnDungeonNoticeData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnDungeonNoticeData::CDataPawnDungeonNoticeData() {
}

inline void* CDataPawnDungeonPlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnDungeonPlayStartData::CDataPawnDungeonPlayStartData() {
    this->m_unStageId = 0;
    this->m_bIsExistNewPawn = false;
}

inline void* CDataPawnDungeonReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnDungeonReward::CDataPawnDungeonReward() : m_unRim(0u), m_unDorb(0u), m_unGold(0u), m_unExp(0u) {
}

inline void* CDataPenaltyRatio::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPenaltyRatio::CDataPenaltyRatio() {
    this->m_unNum = 0;
    this->m_unRatio = 0;
}

inline void* CDataPointRewardItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPointRewardItem::CDataPointRewardItem() {
    this->m_usDispType = 0;
}

inline void* CDataPriorityQuest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPriorityQuest::CDataPriorityQuest() : m_unQuestScheduleId(0u), m_unQuestId(0u) {
}

inline void* CDataPriorityQuestSetting::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPriorityQuestSetting::CDataPriorityQuestSetting() : m_unCharacterId(0u) {
}

inline void* CDataQuestAnnounce::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestAnnounce::CDataQuestAnnounce() {
    this->m_unAnnounceNo = 0;
}

inline void* CDataQuestCommand::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestCommand::CDataQuestCommand() {
    this->m_usCommand = 0;
    this->m_nParam03 = 0;
    this->m_nParam04 = 0;
    this->m_nParam01 = 0;
    this->m_nParam02 = 0;
}

inline void* CDataQuestContents::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataQuestContentsSituationInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestContentsSituationInfo::CDataQuestContentsSituationInfo() {
    this->m_unQuestScheduleId = 0;
    this->m_unQuestId = 0;
}

inline void* CDataQuestContentsSituationInfoDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestContentsSituationInfoDetail::CDataQuestContentsSituationInfoDetail() : m_ucNoticeType(static_cast<u8>(0)), m_usContentJoinItemRank(static_cast<u16>(0)), m_unBaseLevel(0u), m_unQuestScheduleId(0u), m_unQuestId(0u) {
    this->m_unClearTimePointBonus = 100;
    this->m_bIsEnable = true;
}

inline void* CDataQuestDefine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestDefine::CDataQuestDefine() {
    this->m_ucOrderMaxNum = 10;
    this->m_ucChargeAddOrderNum = 10;
    this->m_ucRewardBoxMaxNum = 100;
    this->m_usCycleContentsPlaydataRemainDay = 30;
}

inline void* CDataQuestEnemyInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestEnemyInfo::CDataQuestEnemyInfo() {
    this->m_unGroupId = 0;
    this->m_usLv = 0;
    this->m_bIsPartyRecommend = false;
}

inline void* CDataQuestFlag::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestFlag::CDataQuestFlag() {
    this->m_unFlagId = 0;
}

inline void* CDataQuestIdScheduleId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestIdScheduleId::CDataQuestIdScheduleId() {
    this->m_unQuestId = 0;
    this->m_unQuestScheduleId = 0;
}

inline void* CDataQuestKeyItemPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestKeyItemPoint::CDataQuestKeyItemPoint() {
    this->m_ucPointID = 0;
    this->m_usPoint = 0;
}

inline void* CDataQuestKeyItemPointRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestKeyItemPointRecord::CDataQuestKeyItemPointRecord() : m_unQuestScheduleId(0u), m_usProcessNo(static_cast<u16>(0)) {
}

inline void* CDataQuestLayoutFlag::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestLayoutFlag::CDataQuestLayoutFlag() {
    this->m_unFlagId = 0;
}

inline void* CDataQuestLayoutFlagSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestLayoutFlagSetInfo::CDataQuestLayoutFlagSetInfo() : m_unLayoutFlagNo(0u) {
}

inline void* CDataQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataQuestListDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestListDetail::CDataQuestListDetail() {
    this->m_unBaseGold = 0;
    this->m_unBaseRim = 0;
    this->m_unBaseAreaPoint = 0;
    this->m_unBaseExp = 0;
    this->m_unAreaId = 0;
    this->m_unDetailMsgId = 0;
    this->m_usExpRatio = 100;
    this->m_usGoldRatio = 100;
    this->m_usRimRatio = 100;
    this->m_ucRepeatRewardValue = 0;
    this->m_ucRepeatRewardCompleteNum = 0;
    this->m_usLeaderCompleteNum = 0;
    this->m_usRepeatRewardType = 0;
}

inline void* CDataQuestLog::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestLog::CDataQuestLog() {
}

inline void* CDataQuestOrderCondition::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestOrderCondition::CDataQuestOrderCondition() : m_unQuestOrderConditionId(0u) {
}

inline void* CDataQuestOrderConditionParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestOrderConditionParam::CDataQuestOrderConditionParam() {
    this->m_unType = 0;
    this->m_nParam01 = 0;
    this->m_nParam02 = 0;
}

inline void* CDataQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataQuestPartyBonusInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPartyBonusInfo::CDataQuestPartyBonusInfo() {
    this->m_unQuestScheduleId = 0;
    this->m_unQuestId = 0;
    this->m_usGoldRatio = 100;
    this->m_usExpRatio = 100;
    this->m_usRimRatio = 100;
    this->m_usAreaPointRatio = 100;
    this->m_unDorb = 0;
    this->m_bIsReceived = false;
}

inline void* CDataQuestPhaseEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPhaseEvent::CDataQuestPhaseEvent() : m_unEventId(0u) {
}

inline void* CDataQuestPhaseEventParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPhaseEventParam::CDataQuestPhaseEventParam() {
    this->m_unType = 0;
    this->m_unIndex = 0;
    this->m_unValue = 0;
}

inline void* CDataQuestPointDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPointDetail::CDataQuestPointDetail() {
}

inline void* CDataQuestPointDetailRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPointDetailRecord::CDataQuestPointDetailRecord() {
    this->m_unQuestPointRecordId = 0;
    this->m_unPoint = 0;
}

inline void* CDataQuestPointReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPointReward::CDataQuestPointReward() : m_unQuestPointRewardId(0u) {
}

inline void* CDataQuestPointRewardBorder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPointRewardBorder::CDataQuestPointRewardBorder() : m_unDorb(0u), m_unJobPoint(0u), m_unExp(0u), m_unRim(0u), m_unScore(0u), m_unGold(0u) {
}

inline void* CDataQuestPointRewardRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestPointRewardRecord::CDataQuestPointRewardRecord() : m_unProbability(0u) {
}

inline void* CDataQuestProcessNo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestProcessNo::CDataQuestProcessNo() {
    this->m_usProcessNo = 0;
}

inline void* CDataQuestProcessState::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataQuestProgressInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestProgressInfo::CDataQuestProgressInfo() : m_usProcessNo(static_cast<u16>(0)), m_usSequenceNo(static_cast<u16>(0)), m_usBlockNo(static_cast<u16>(0)) {
}

inline void* CDataQuestProgressWork::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestProgressWork::CDataQuestProgressWork() {
    this->m_nWork04 = 0;
    this->m_nWork02 = 0;
    this->m_nWork03 = 0;
    this->m_unCommandNo = 0;
    this->m_nWork01 = 0;
}

inline void* CDataQuestRandomRewardItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestRandomRewardItem::CDataQuestRandomRewardItem() {
}

inline void* CDataQuestRandomRewardRank::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestRandomRewardRank::CDataQuestRandomRewardRank() {
    this->m_ucRank = 0;
    this->m_usWeight = 0;
}

inline void* CDataQuestScheduleId::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestScheduleId::CDataQuestScheduleId() {
    this->m_unQuestScheduleId = 0;
}

inline void* CDataQuestSetInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestSetInfo::CDataQuestSetInfo() {
    this->m_unStageNo = 0;
    this->m_unGroupId = 0;
}

inline void* CDataQuestSwitchReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestSwitchReward::CDataQuestSwitchReward() : m_ucType(static_cast<u8>(0)), m_ucEnableRank(static_cast<u8>(0)), m_unBaseId(0u), m_unSwitchNo(0u) {
}

inline void* CDataQuestSwitchRewardBase::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestSwitchRewardBase::CDataQuestSwitchRewardBase() {
    this->m_unBaseId = 0;
    this->m_unSwitchHour = 0;
    this->m_unSwitchNum = 0;
    this->m_llBaseTime = 0;
}

inline void* CDataQuestTalkInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataQuestTalkInfo::CDataQuestTalkInfo() {
    this->m_unTalkNo = 0;
    this->m_usNpcId = 0;
    this->m_bIsOneOnly = false;
}

inline void* CDataRaidBossEnemyParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRaidBossEnemyParam::CDataRaidBossEnemyParam() {
    this->m_unRaidBossId = 0;
    this->m_unRateHp = 100;
    this->m_usRateHpPart = 100;
    this->m_usRateShrinkDef = 100;
    this->m_usRateShrinkDefPart = 100;
    this->m_usRateBlowDef = 100;
    this->m_usRateBlowDefPart = 100;
    this->m_usRateOcdDef = 100;
    this->m_usRateOcdAtk = 100;
    this->m_usRateShakeDef = 100;
    this->m_usRateDownDef = 100;
    this->m_usRateStr = 100;
    this->m_usRatePhyAtkBase = 100;
    this->m_usRateMagAtkBase = 100;
    this->m_usRatePhyDefBase = 100;
    this->m_usRateMagDefBase = 100;
}

inline void* CDataRaidBossNoticeData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRaidBossNoticeData::CDataRaidBossNoticeData() {
    this->m_unRaidBossType = 0;
    this->m_unPlayTimeSec = 0;
}

inline void* CDataRaidBossPlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRaidBossPlayStartData::CDataRaidBossPlayStartData() {
}

inline void* CDataRankingReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRankingReward::CDataRankingReward() : m_unType(0u) {
}

inline void* CDataRankingRewardRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRankingRewardRecord::CDataRankingRewardRecord() : m_unBorb(0u), m_unExp(0u), m_unRim(0u), m_unRank(0u), m_unGold(0u) {
}

inline void* CDataRecommendedQuestInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRecommendedQuestInfoList::CDataRecommendedQuestInfoList() : m_unAreaId(0u) {
}

inline void* CDataRewardAbility::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardAbility::CDataRewardAbility() {
    this->m_unAbilityNo = 0;
}

inline void* CDataRewardBoxItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardBoxItem::CDataRewardBoxItem() : m_unItemId(0u), m_usNum(static_cast<u16>(0)) {
    this->m_bIsHelp = false;
    this->m_ucType = 0;
    this->m_bIsCharge = false;
}

inline void* CDataRewardBoxRecord::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardBoxRecord::CDataRewardBoxRecord() : m_unListNo(0u), m_unQuestId(0u) {
}

inline void* CDataRewardItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardItem::CDataRewardItem() {
    this->m_unItemId = 0;
    this->m_usNum = 0;
}

inline void* CDataRewardItemDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardItemDetail::CDataRewardItemDetail() {
    this->m_unItemId = 0;
    this->m_usNum = 0;
    this->m_ucType = 0;
}

inline void* CDataRewardJobValue::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardJobValue::CDataRewardJobValue() {
    this->m_ucType = 0;
    this->m_unAddPoint = 0;
    this->m_unExtraBonusPoint = 0;
}

inline void* CDataRewardWalletPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRewardWalletPoint::CDataRewardWalletPoint() {
    this->m_ucType = 0;
    this->m_unAddPoint = 0;
    this->m_unExtraBonusPoint = 0;
}

inline void* CDataSetQuestDetail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataSetQuestHintPrice::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetQuestHintPrice::CDataSetQuestHintPrice() {
    this->m_unQuestScheduleId = 0;
    this->m_unPrice = 0;
}

inline void* CDataSetQuestInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetQuestInfoList::CDataSetQuestInfoList() : m_usContentJoinItemRank(static_cast<u16>(0)), m_unImageId(0u), m_unBaseLevel(0u), m_ullEndDistributionDate(0ul), m_unQuestScheduleId(0u), m_unQuestId(0u), m_unQuickPartyPopularity(0u), m_unDiscoverRewardBonusExp(0u), m_unDiscoverRewardBonusRim(0u), m_unDiscoverRewardItemId(0u), m_unDiscoverRewardBonusGold(0u), m_bIsDiscovery(false), m_ucRandomRewardNum(static_cast<u8>(0)), m_ucChargeRewardNum(static_cast<u8>(0)), m_usCompleteNum(static_cast<u16>(0)) {
}

inline void* CDataSetQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetQuestList::CDataSetQuestList() {
}

inline void* CDataSetQuestOpenDate::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataSetQuestOpenDate::CDataSetQuestOpenDate() : m_ullOpenDate(0ul), m_unAreaId(0u) {
}

inline void* CDataSetQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataTimeGainQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataTimeGainQuestPlayStartData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataTimeGainQuestPlayStartData::CDataTimeGainQuestPlayStartData() {
}

inline void* CDataTimeLimitedQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataTimeLimitedQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataTimeLimitedQuestOrderList::CDataTimeLimitedQuestOrderList() {
}

inline void* CDataTutorialQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataTutorialQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataWorldManageQuestList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataWorldManageQuestOrderList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataCycleContentsPlayEnd::CDataCycleContentsPlayEnd() {
    m_unGold = 0;
    m_unExp = 0;
    m_unRim = 0;
    m_unDorb = 0;
    m_unJobPoint = 0;
    m_unExtraExp = 0;
    m_unExtraJobPoint = 0;
    m_unQuestPointGrandTotal = 0;
    m_unQuestPointTotal = 0;
    m_unExtraQuestPointTotal = 0;
    m_usQuestPointChargeBonusRatio = 0;
    m_usClearTimeBonusRatio = 0;
    m_usPenaltyNum = 0;
    m_ucPenaltyRatio = 0;
    m_unQuestPointTechnical = 0;
    m_unMaxQuestPointTechnical = 0;
    m_unTimePoint = 0;
    m_bHasRegionBreakReward = false;
    m_bIsUpdateTechnicalScore = false;
    m_bIsCreateRanking = false;
}

inline MtAllocator* CDataCycleContentsRankingRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsRankingRecord::DTI);
}

inline void* CDataCycleContentsRankingRecord::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::CDataCycleContentsRankingRecord::DTI.::MtDTI::getID());
}

inline CDataGetRewardBoxItem::CDataGetRewardBoxItem(const char* in_strUID) : m_wstrUID(in_strUID) {
}

inline CDataLightQuestDetail::CDataLightQuestDetail() : m_unAreaId(0), m_unBaseAreaPoint(0), m_unGetCP(0), m_unOrderLimit(0), m_unClearNum(0), m_unBoardType(1) {
}

inline CDataLotQuestOrderList::CDataLotQuestOrderList() : m_ucLotQuestType(0) {
}

inline CDataOrderConditionInfo::CDataOrderConditionInfo(u32 in_QuestScheduleId, b8 in_CanProgress) : m_unQuestScheduleId(in_QuestScheduleId), m_bCanProgress(in_CanProgress) {
}

inline CDataQuestContents::CDataQuestContents() : m_ucType(0), m_nParam01(0), m_nParam02(0), m_nParam03(0), m_nParam04(0) {
}

inline CDataQuestList::CDataQuestList() : m_unKeyId(0), m_unQuestScheduleId(0), m_unQuestId(0), m_unBaseLevel(0), m_usContentJoinItemRank(0), m_unBaseGold(0), m_unBaseExp(0), m_unBaseRim(0), m_unOrderNpcId(0), m_unNameMsgId(0), m_unDetailMsgId(0), m_ullEndDistributionDate(0), m_bIsClientOrder(false) {
}

inline CDataQuestOrderList::CDataQuestOrderList() : m_unKeyId(0), m_unQuestScheduleId(0), m_unQuestId(0), m_unAreaId(0), m_unBaseLevel(0), m_usContentJoinItemRank(0), m_unBaseGold(0), m_unBaseExp(0), m_unBaseRim(0), m_unOrderNpcId(0), m_unNameMsgId(0), m_unDetailMsgId(0), m_ullOrderDate(0), m_ullEndDistributionDate(0), m_bIsClientOrder(false), m_bIsEnable(true), m_bCanProgress(false) {
}

inline CDataQuestProcessState::CDataQuestProcessState() : m_usProcessNo(0), m_usSequenceNo(0), m_usBlockNo(0) {
}

inline CDataSetQuestDetail::CDataSetQuestDetail() : m_unImageId(0), m_unClearCount(0), m_unClearCharacterNum(0), m_unBaseAreaPoint(0), m_usUndiscoveryGoldRatio(100), m_usUndiscoveryExpRatio(100), m_usUndiscoveryRimRatio(100), m_usLeaderCompleteNum(0), m_usRepeatRewardType(0), m_ucRepeatRewardValue(0), m_ucRepeatRewardCompleteNum(0), m_ucRandomRewardNum(0), m_ucChargeRewardNum(0), m_ucProgressBonusNum(0), m_bIsDiscovery(false) {
}

inline CDataSetQuestOrderList::CDataSetQuestOrderList() : m_unDistributeId(0) {
}

inline CDataTimeGainQuestList::CDataTimeGainQuestList() : m_unPlayTimeSec(0), m_bIsNoTimeup(false), m_bIsJoinCharacter(false), m_bIsJoinPawn(false), m_bIsJoinSupportPawn(false), m_ucJoinPawnNum(0) {
}

inline CDataTimeLimitedQuestList::CDataTimeLimitedQuestList() : m_unBannerId(0), m_unTextId(0) {
}

inline CDataTutorialQuestList::CDataTutorialQuestList() : m_ucEnableCancel(0) {
}

inline CDataTutorialQuestOrderList::CDataTutorialQuestOrderList() : m_ucEnableCancel(0) {
}

inline CDataWorldManageQuestList::CDataWorldManageQuestList() : m_ucIsTutorialGuide(0) {
}

inline CDataWorldManageQuestOrderList::CDataWorldManageQuestOrderList() : m_ucIsTutorialGuide(0) {
}

inline MtAllocator* CDataAreaBonus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaBonus::DTI);
}

inline MtAllocator* CDataAreaInfoList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaInfoList::DTI);
}

inline void* CDataBorderReward::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataBorderReward::DTI)->memAlloc(sz, align, ::CDataBorderReward::DTI.::MtDTI::getID());
}

inline void CDataBorderReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataBorderReward::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataBorderRewardRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBorderRewardRecord::DTI);
}

inline void* CDataClanQuestParamList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanQuestParamList::DTI)->memAlloc(sz, align, ::CDataClanQuestParamList::DTI.::MtDTI::getID());
}

inline void CDataClanQuestParamList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanQuestParamList::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataClearTimePointBonus::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClearTimePointBonus::DTI);
}

inline MtAllocator* CDataContentsPlayEnd::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContentsPlayEnd::DTI);
}

inline void* CDataContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContentsPlayEnd::DTI)->memAlloc(sz, align, ::CDataContentsPlayEnd::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataContentsPlayStartData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataContentsPlayStartData::DTI);
}

inline void* CDataContentsPlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContentsPlayStartData::DTI)->memAlloc(sz, align, ::CDataContentsPlayStartData::DTI.::MtDTI::getID());
}

inline void* CDataContentsPointBonus::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataContentsPointBonus::DTI)->memAlloc(sz, align, ::CDataContentsPointBonus::DTI.::MtDTI::getID());
}

inline void CDataContentsPointBonus::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataContentsPointBonus::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCycleContentsExtraReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsExtraReward::DTI);
}

inline MtAllocator* CDataCycleContentsNews::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsNews::DTI);
}

inline MtAllocator* CDataCycleContentsNewsDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsNewsDetail::DTI);
}

inline MtAllocator* CDataCycleContentsNoticeData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsNoticeData::DTI);
}

inline void* CDataCycleContentsNoticeData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsNoticeData::DTI)->memAlloc(sz, align, ::CDataCycleContentsNoticeData::DTI.::MtDTI::getID());
}

inline void* CDataCycleContentsPenalty::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPenalty::DTI)->memAlloc(sz, align, ::CDataCycleContentsPenalty::DTI.::MtDTI::getID());
}

inline void CDataCycleContentsPenalty::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPenalty::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataCycleContentsPlayEnd::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPlayEnd::DTI);
}

inline void* CDataCycleContentsPlayEnd::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPlayEnd::DTI)->memAlloc(sz, align, ::CDataCycleContentsPlayEnd::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCycleContentsPlayStartData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPlayStartData::DTI);
}

inline void* CDataCycleContentsPlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsPlayStartData::DTI)->memAlloc(sz, align, ::CDataCycleContentsPlayStartData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataCycleContentsRank::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsRank::DTI);
}

inline void CDataCycleContentsRankingRecord::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataCycleContentsRankingRecord::DTI)->memFree(p_addr);
}

inline CDataCycleContentsRankingRecord::CDataCycleContentsRankingRecord() {
    this->m_unRank = 0;
    this->m_unPoint = 0;
    this->m_CommunityCharacterBaseInfo.m_wstrClanName.value = nullptr;
    this->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName.value = nullptr;
    this->m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName.value = nullptr;
}

inline MtAllocator* CDataCycleContentsReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsReward::DTI);
}

inline MtAllocator* CDataCycleContentsRewardRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsRewardRecord::DTI);
}

inline MtAllocator* CDataCycleContentsStateList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataCycleContentsStateList::DTI);
}

inline MtAllocator* CDataDeliveredItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDeliveredItem::DTI);
}

inline MtAllocator* CDataDeliveredItemRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDeliveredItemRecord::DTI);
}

inline MtAllocator* CDataDeliveryItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataDeliveryItem::DTI);
}

inline MtAllocator* CDataEndContentsGroup::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataEndContentsGroup::DTI);
}

inline void* CDataEndContentsGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataEndContentsGroup::DTI)->memAlloc(sz, align, ::CDataEndContentsGroup::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataExpiredQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataExpiredQuestList::DTI);
}

inline MtAllocator* CDataFortDefenseNoticeData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFortDefenseNoticeData::DTI);
}

inline MtAllocator* CDataFortDefensePlayStartData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFortDefensePlayStartData::DTI);
}

inline void* CDataFortDefensePlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataFortDefensePlayStartData::DTI)->memAlloc(sz, align, ::CDataFortDefensePlayStartData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataGetRewardBoxItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataGetRewardBoxItem::DTI);
}

inline void CDataGetRewardBoxItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataGetRewardBoxItem::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataHasRegionBreakReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataHasRegionBreakReward::DTI);
}

inline void* CDataKeyValue::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataKeyValue::DTI)->memAlloc(sz, align, ::CDataKeyValue::DTI.::MtDTI::getID());
}

inline void CDataKeyValue::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataKeyValue::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataLightQuestClearList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLightQuestClearList::DTI);
}

inline MtAllocator* CDataLightQuestDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLightQuestDetail::DTI);
}

inline void* CDataLightQuestDetail::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataLightQuestDetail::DTI)->memAlloc(sz, align, ::CDataLightQuestDetail::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataLightQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLightQuestList::DTI);
}

inline MtAllocator* CDataLightQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLightQuestOrderList::DTI);
}

inline MtAllocator* CDataLotQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLotQuestList::DTI);
}

inline MtAllocator* CDataLotQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLotQuestOrderList::DTI);
}

inline MtAllocator* CDataMainQuestCompleteInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMainQuestCompleteInfo::DTI);
}

inline void* CDataMainQuestCompleteInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataMainQuestCompleteInfo::DTI)->memAlloc(sz, align, ::CDataMainQuestCompleteInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataMainQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMainQuestList::DTI);
}

inline MtAllocator* CDataMainQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataMainQuestOrderList::DTI);
}

inline MtAllocator* CDataOrderConditionInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataOrderConditionInfo::DTI);
}

inline MtAllocator* CDataPartyQuestProgressInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyQuestProgressInfo::DTI);
}

inline void* CDataPartyQuestProgressInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartyQuestProgressInfo::DTI)->memAlloc(sz, align, ::CDataPartyQuestProgressInfo::DTI.::MtDTI::getID());
}

inline void* CDataPawnDungeonNoticeData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonNoticeData::DTI)->memAlloc(sz, align, ::CDataPawnDungeonNoticeData::DTI.::MtDTI::getID());
}

inline void CDataPawnDungeonNoticeData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonNoticeData::DTI)->memFree(p_addr);
}

inline void* CDataPawnDungeonPlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonPlayStartData::DTI)->memAlloc(sz, align, ::CDataPawnDungeonPlayStartData::DTI.::MtDTI::getID());
}

inline void CDataPawnDungeonPlayStartData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonPlayStartData::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataPawnDungeonReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonReward::DTI);
}

inline void* CDataPawnDungeonReward::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnDungeonReward::DTI)->memAlloc(sz, align, ::CDataPawnDungeonReward::DTI.::MtDTI::getID());
}

inline void* CDataPenaltyRatio::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPenaltyRatio::DTI)->memAlloc(sz, align, ::CDataPenaltyRatio::DTI.::MtDTI::getID());
}

inline void CDataPenaltyRatio::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataPenaltyRatio::DTI)->memFree(p_addr);
}

inline void* CDataPointRewardItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPointRewardItem::DTI)->memAlloc(sz, align, ::CDataPointRewardItem::DTI.::MtDTI::getID());
}

inline void CDataPointRewardItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataPointRewardItem::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataPriorityQuest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPriorityQuest::DTI);
}

inline MtAllocator* CDataPriorityQuestSetting::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPriorityQuestSetting::DTI);
}

inline MtAllocator* CDataQuestAnnounce::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestAnnounce::DTI);
}

inline MtAllocator* CDataQuestCommand::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestCommand::DTI);
}

inline MtAllocator* CDataQuestContents::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestContents::DTI);
}

inline void* CDataQuestContents::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestContents::DTI)->memAlloc(sz, align, ::CDataQuestContents::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuestContentsSituationInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestContentsSituationInfo::DTI);
}

inline MtAllocator* CDataQuestContentsSituationInfoDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestContentsSituationInfoDetail::DTI);
}

inline MtAllocator* CDataQuestDefine::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestDefine::DTI);
}

inline void* CDataQuestDefine::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestDefine::DTI)->memAlloc(sz, align, ::CDataQuestDefine::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuestEnemyInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestEnemyInfo::DTI);
}

inline MtAllocator* CDataQuestFlag::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestFlag::DTI);
}

inline MtAllocator* CDataQuestIdScheduleId::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestIdScheduleId::DTI);
}

inline MtAllocator* CDataQuestKeyItemPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestKeyItemPoint::DTI);
}

inline MtAllocator* CDataQuestKeyItemPointRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestKeyItemPointRecord::DTI);
}

inline MtAllocator* CDataQuestLayoutFlag::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestLayoutFlag::DTI);
}

inline MtAllocator* CDataQuestLayoutFlagSetInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestLayoutFlagSetInfo::DTI);
}

inline MtAllocator* CDataQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestList::DTI);
}

inline void* CDataQuestList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestList::DTI)->memAlloc(sz, align, ::CDataQuestList::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuestListDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestListDetail::DTI);
}

inline void* CDataQuestListDetail::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestListDetail::DTI)->memAlloc(sz, align, ::CDataQuestListDetail::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuestLog::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestLog::DTI);
}

inline void* CDataQuestLog::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestLog::DTI)->memAlloc(sz, align, ::CDataQuestLog::DTI.::MtDTI::getID());
}

inline void* CDataQuestOrderCondition::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestOrderCondition::DTI)->memAlloc(sz, align, ::CDataQuestOrderCondition::DTI.::MtDTI::getID());
}

inline void CDataQuestOrderCondition::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestOrderCondition::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataQuestOrderConditionParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestOrderConditionParam::DTI);
}

inline MtAllocator* CDataQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestOrderList::DTI);
}

inline MtAllocator* CDataQuestPartyBonusInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPartyBonusInfo::DTI);
}

inline MtAllocator* CDataQuestPhaseEvent::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPhaseEvent::DTI);
}

inline MtAllocator* CDataQuestPhaseEventParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPhaseEventParam::DTI);
}

inline MtAllocator* CDataQuestPointDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointDetail::DTI);
}

inline void* CDataQuestPointDetail::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointDetail::DTI)->memAlloc(sz, align, ::CDataQuestPointDetail::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataQuestPointDetailRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointDetailRecord::DTI);
}

inline void* CDataQuestPointReward::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointReward::DTI)->memAlloc(sz, align, ::CDataQuestPointReward::DTI.::MtDTI::getID());
}

inline void CDataQuestPointReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestPointReward::DTI)->memFree(p_addr);
}

inline void* CDataQuestPointRewardBorder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointRewardBorder::DTI)->memAlloc(sz, align, ::CDataQuestPointRewardBorder::DTI.::MtDTI::getID());
}

inline void CDataQuestPointRewardBorder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestPointRewardBorder::DTI)->memFree(p_addr);
}

inline void* CDataQuestPointRewardRecord::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestPointRewardRecord::DTI)->memAlloc(sz, align, ::CDataQuestPointRewardRecord::DTI.::MtDTI::getID());
}

inline void CDataQuestPointRewardRecord::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestPointRewardRecord::DTI)->memFree(p_addr);
}

inline void* CDataQuestProcessNo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestProcessNo::DTI)->memAlloc(sz, align, ::CDataQuestProcessNo::DTI.::MtDTI::getID());
}

inline void CDataQuestProcessNo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestProcessNo::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataQuestProcessState::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestProcessState::DTI);
}

inline void* CDataQuestProgressInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestProgressInfo::DTI)->memAlloc(sz, align, ::CDataQuestProgressInfo::DTI.::MtDTI::getID());
}

inline void CDataQuestProgressInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestProgressInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataQuestProgressWork::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestProgressWork::DTI);
}

inline void* CDataQuestRandomRewardItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestRandomRewardItem::DTI)->memAlloc(sz, align, ::CDataQuestRandomRewardItem::DTI.::MtDTI::getID());
}

inline void CDataQuestRandomRewardItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestRandomRewardItem::DTI)->memFree(p_addr);
}

inline void* CDataQuestRandomRewardRank::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestRandomRewardRank::DTI)->memAlloc(sz, align, ::CDataQuestRandomRewardRank::DTI.::MtDTI::getID());
}

inline void CDataQuestRandomRewardRank::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestRandomRewardRank::DTI)->memFree(p_addr);
}

inline void* CDataQuestScheduleId::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestScheduleId::DTI)->memAlloc(sz, align, ::CDataQuestScheduleId::DTI.::MtDTI::getID());
}

inline void CDataQuestScheduleId::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestScheduleId::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataQuestSetInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestSetInfo::DTI);
}

inline void* CDataQuestSwitchReward::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestSwitchReward::DTI)->memAlloc(sz, align, ::CDataQuestSwitchReward::DTI.::MtDTI::getID());
}

inline void CDataQuestSwitchReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestSwitchReward::DTI)->memFree(p_addr);
}

inline void* CDataQuestSwitchRewardBase::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestSwitchRewardBase::DTI)->memAlloc(sz, align, ::CDataQuestSwitchRewardBase::DTI.::MtDTI::getID());
}

inline void CDataQuestSwitchRewardBase::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataQuestSwitchRewardBase::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataQuestTalkInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataQuestTalkInfo::DTI);
}

inline MtAllocator* CDataRaidBossEnemyParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRaidBossEnemyParam::DTI);
}

inline void* CDataRaidBossEnemyParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRaidBossEnemyParam::DTI)->memAlloc(sz, align, ::CDataRaidBossEnemyParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataRaidBossNoticeData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRaidBossNoticeData::DTI);
}

inline MtAllocator* CDataRaidBossPlayStartData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRaidBossPlayStartData::DTI);
}

inline void* CDataRaidBossPlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRaidBossPlayStartData::DTI)->memAlloc(sz, align, ::CDataRaidBossPlayStartData::DTI.::MtDTI::getID());
}

inline void* CDataRankingReward::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataRankingReward::DTI)->memAlloc(sz, align, ::CDataRankingReward::DTI.::MtDTI::getID());
}

inline void CDataRankingReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataRankingReward::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataRankingRewardRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRankingRewardRecord::DTI);
}

inline MtAllocator* CDataRecommendedQuestInfoList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRecommendedQuestInfoList::DTI);
}

inline MtAllocator* CDataRewardAbility::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardAbility::DTI);
}

inline MtAllocator* CDataRewardBoxItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardBoxItem::DTI);
}

inline MtAllocator* CDataRewardBoxRecord::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardBoxRecord::DTI);
}

inline MtAllocator* CDataRewardItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardItem::DTI);
}

inline MtAllocator* CDataRewardItemDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardItemDetail::DTI);
}

inline MtAllocator* CDataRewardJobValue::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardJobValue::DTI);
}

inline MtAllocator* CDataRewardWalletPoint::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRewardWalletPoint::DTI);
}

inline MtAllocator* CDataSetQuestDetail::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestDetail::DTI);
}

inline void* CDataSetQuestDetail::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestDetail::DTI)->memAlloc(sz, align, ::CDataSetQuestDetail::DTI.::MtDTI::getID());
}

inline void* CDataSetQuestHintPrice::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestHintPrice::DTI)->memAlloc(sz, align, ::CDataSetQuestHintPrice::DTI.::MtDTI::getID());
}

inline void CDataSetQuestHintPrice::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataSetQuestHintPrice::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataSetQuestInfoList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestInfoList::DTI);
}

inline MtAllocator* CDataSetQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestList::DTI);
}

inline MtAllocator* CDataSetQuestOpenDate::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestOpenDate::DTI);
}

inline MtAllocator* CDataSetQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataSetQuestOrderList::DTI);
}

inline MtAllocator* CDataTimeGainQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTimeGainQuestList::DTI);
}

inline MtAllocator* CDataTimeGainQuestPlayStartData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTimeGainQuestPlayStartData::DTI);
}

inline void* CDataTimeGainQuestPlayStartData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataTimeGainQuestPlayStartData::DTI)->memAlloc(sz, align, ::CDataTimeGainQuestPlayStartData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataTimeLimitedQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTimeLimitedQuestList::DTI);
}

inline MtAllocator* CDataTimeLimitedQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTimeLimitedQuestOrderList::DTI);
}

inline MtAllocator* CDataTutorialQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTutorialQuestList::DTI);
}

inline MtAllocator* CDataTutorialQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataTutorialQuestOrderList::DTI);
}

inline MtAllocator* CDataWorldManageQuestList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWorldManageQuestList::DTI);
}

inline MtAllocator* CDataWorldManageQuestOrderList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataWorldManageQuestOrderList::DTI);
}

template <> inline int nPacket::Read<CDataQuestCommand>(CPacket& packet, CDataQuestCommand& d) {
    if (::nPacket::Read(packet, d.m_usCommand) != 0) {
        if (::nPacket::Read(packet, d.m_nParam01) != 0) {
            if (::nPacket::Read(packet, d.m_nParam02) != 0) {
                if (::nPacket::Read(packet, d.m_nParam03) != 0) {
                    return ::nPacket::Read(packet, d.m_nParam04) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestIdScheduleId>(CPacket& packet, CDataQuestIdScheduleId& d) {
    if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
        return ::nPacket::Read(packet, d.m_unQuestScheduleId) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestProgressWork>(CPacket& packet, CDataQuestProgressWork& d) {
    if (::nPacket::Read(packet, d.m_unCommandNo) != 0) {
        if (::nPacket::Read(packet, d.m_nWork01) != 0) {
            if (::nPacket::Read(packet, d.m_nWork02) != 0) {
                if (::nPacket::Read(packet, d.m_nWork03) != 0) {
                    return ::nPacket::Read(packet, d.m_nWork04) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestProcessState>(CPacket& packet, CDataQuestProcessState& d) {
    if (::nPacket::Read(packet, d.m_usProcessNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usSequenceNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usBlockNo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_WorkList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CheckCommandList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ResultCommandList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataQuestTalkInfo>(CPacket& packet, CDataQuestTalkInfo& d) {
    if (::nPacket::Read(packet, d.m_unTalkNo) != 0) {
        if (::nPacket::Read(packet, d.m_usNpcId) != 0) {
            return ::nPacket::Read(packet, d.m_bIsOneOnly) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestAnnounce>(CPacket& packet, CDataQuestAnnounce& d) {
    return ::nPacket::Read(packet, d.m_unAnnounceNo) != 0;
}

template <> inline int nPacket::Read<CDataQuestLog>(CPacket& packet, CDataQuestLog& d) {
    if (::nPacket::Read(packet, d.m_QuestAnnounceList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestTalkInfoList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataQuestFlag>(CPacket& packet, CDataQuestFlag& d) {
    return ::nPacket::Read(packet, d.m_unFlagId) != 0;
}

template <> inline int nPacket::Read<CDataQuestLayoutFlag>(CPacket& packet, CDataQuestLayoutFlag& d) {
    return ::nPacket::Read(packet, d.m_unFlagId) != 0;
}

template <> inline int nPacket::Read<CDataExpiredQuestList>(CPacket& packet, CDataExpiredQuestList& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        return ::nPacket::Read(packet, d.m_unQuestId) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestOrderConditionParam>(CPacket& packet, CDataQuestOrderConditionParam& d) {
    if (::nPacket::Read(packet, d.m_unType) != 0) {
        if (::nPacket::Read(packet, d.m_nParam01) != 0) {
            return ::nPacket::Read(packet, d.m_nParam02) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardBoxItem>(CPacket& packet, CDataRewardBoxItem& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        if (::nPacket::Read(packet, d.m_usNum) != 0) {
            if (::nPacket::Read(packet, d.m_wstrUID) != 0) {
                if (::nPacket::Read(packet, d.m_ucType) != 0) {
                    if (::nPacket::Read(packet, d.m_bIsCharge) != 0) {
                        return ::nPacket::Read(packet, d.m_bIsHelp) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardBoxRecord>(CPacket& packet, CDataRewardBoxRecord& d) {
    if (::nPacket::Read(packet, d.m_unListNo) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
            return ::nPacket::Read(packet, d.m_RewardItemList) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCycleContentsRewardRecord>(CPacket& packet, CDataCycleContentsRewardRecord& d) {
    if (::nPacket::Read(packet, d.m_ullRecvMaxDate) != 0) {
        return ::nPacket::Read(packet, d.m_bIsExistExtraReward) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardItem>(CPacket& packet, CDataRewardItem& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        return ::nPacket::Read(packet, d.m_usNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardItemDetail>(CPacket& packet, CDataRewardItemDetail& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        if (::nPacket::Read(packet, d.m_usNum) != 0) {
            return ::nPacket::Read(packet, d.m_ucType) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardWalletPoint>(CPacket& packet, CDataRewardWalletPoint& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_unAddPoint) != 0) {
            return ::nPacket::Read(packet, d.m_unExtraBonusPoint) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataRewardJobValue>(CPacket& packet, CDataRewardJobValue& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_unAddPoint) != 0) {
            return ::nPacket::Read(packet, d.m_unExtraBonusPoint) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataDeliveryItem>(CPacket& packet, CDataDeliveryItem& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        return ::nPacket::Read(packet, d.m_usNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataDeliveredItem>(CPacket& packet, CDataDeliveredItem& d) {
    if (::nPacket::Read(packet, d.m_unItemId) != 0) {
        if (::nPacket::Read(packet, d.m_usItemNum) != 0) {
            return ::nPacket::Read(packet, d.m_usNeedNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataDeliveredItemRecord>(CPacket& packet, CDataDeliveredItemRecord& d) {
    if (::nPacket::Read(packet, d.m_unCharacterId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(packet, d.m_usProcessNo) != 0) {
                return ::nPacket::Read(packet, d.m_DeliveredItemList) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestEnemyInfo>(CPacket& packet, CDataQuestEnemyInfo& d) {
    if (::nPacket::Read(packet, d.m_unGroupId) != 0) {
        if (::nPacket::Read(packet, d.m_usLv) != 0) {
            return ::nPacket::Read(packet, d.m_bIsPartyRecommend) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestSetInfo>(CPacket& packet, CDataQuestSetInfo& d) {
    if (::nPacket::Read(packet, d.m_unStageNo) != 0) {
        return ::nPacket::Read(packet, d.m_unGroupId) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestLayoutFlagSetInfo>(CPacket& packet, CDataQuestLayoutFlagSetInfo& d) {
    if (::nPacket::Read(packet, d.m_unLayoutFlagNo) != 0) {
        return ::nPacket::Read(packet, d.m_SetInfoList) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataQuestList>(CPacket& packet, CDataQuestList& d) {
    if (::nPacket::Read(packet, d.m_unKeyId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseLevel) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usContentJoinItemRank) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseGold) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseRim) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unOrderNpcId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unNameMsgId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDetailMsgId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEndDistributionDate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_FixedRewardItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_FixedRewardSelectItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestOrderConditionParamList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLog) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestFlagList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLayoutFlagList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestProcessStateList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestEnemyInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLayoutFlagSetInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_DeliveryItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsClientOrder) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLightQuestDetail>(CPacket& packet, CDataLightQuestDetail& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseAreaPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unGetCP) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unOrderLimit) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unClearNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBoardType) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataQuestContents>(CPacket& packet, CDataQuestContents& d) {
    if (::nPacket::Read(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nParam01) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nParam02) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nParam03) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_nParam04) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataSetQuestDetail>(CPacket& packet, CDataSetQuestDetail& d) {
    if (::nPacket::Read(packet, d.m_unImageId) != 0) {
        if (::nPacket::Read(packet, d.m_unClearCount) != 0) {
            if (::nPacket::Read(packet, d.m_unClearCharacterNum) != 0) {
                if (::nPacket::Read(packet, d.m_unBaseAreaPoint) != 0) {
                    if (::nPacket::Read(packet, d.m_usUndiscoveryGoldRatio) != 0) {
                        if (::nPacket::Read(packet, d.m_usUndiscoveryExpRatio) != 0) {
                            if (::nPacket::Read(packet, d.m_usUndiscoveryRimRatio) != 0) {
                                if (::nPacket::Read(packet, d.m_usLeaderCompleteNum) != 0) {
                                    if (::nPacket::Read(packet, d.m_usRepeatRewardType) != 0) {
                                        if (::nPacket::Read(packet, d.m_ucRepeatRewardValue) != 0) {
                                            if (::nPacket::Read(packet, d.m_ucRepeatRewardCompleteNum) != 0) {
                                                if (::nPacket::Read(packet, d.m_ucRandomRewardNum) != 0) {
                                                    if (::nPacket::Read(packet, d.m_ucChargeRewardNum) != 0) {
                                                        if (::nPacket::Read(packet, d.m_ucProgressBonusNum) != 0) {
                                                            return ::nPacket::Read(packet, d.m_bIsDiscovery) != 0;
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
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataLightQuestList>(CPacket& packet, CDataLightQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Detail) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Contents) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLightQuestClearList>(CPacket& packet, CDataLightQuestClearList& d) {
    if (::nPacket::Read(packet, d.m_unScheduleId) != 0) {
        return ::nPacket::Read(packet, d.m_unClearNum) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataSetQuestList>(CPacket& packet, CDataSetQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Detail) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataMainQuestList>(CPacket& packet, CDataMainQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataTutorialQuestList>(CPacket& packet, CDataTutorialQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEnableCancel) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLotQuestList>(CPacket& packet, CDataLotQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Contents) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataTimeLimitedQuestList>(CPacket& packet, CDataTimeLimitedQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBannerId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unTextId) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataWorldManageQuestList>(CPacket& packet, CDataWorldManageQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucIsTutorialGuide) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataTimeGainQuestList>(CPacket& packet, CDataTimeGainQuestList& d) {
    if (::nPacket::Read(packet, d.m_Param) != 0) {
        if (::nPacket::Read(packet, d.m_unPlayTimeSec) != 0) {
            if (::nPacket::Read(packet, d.m_bIsNoTimeup) != 0) {
                if (::nPacket::Read(packet, d.m_bIsJoinCharacter) != 0) {
                    if (::nPacket::Read(packet, d.m_bIsJoinPawn) != 0) {
                        if (::nPacket::Read(packet, d.m_bIsJoinSupportPawn) != 0) {
                            if (::nPacket::Read(packet, d.m_ucJoinPawnNum) != 0) {
                                return ::nPacket::Read(packet, d.m_RewardItemDetailList) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataQuestListDetail>(CPacket& packet, CDataQuestListDetail& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) != 0) {
        if (::nPacket::Read(packet, d.m_unDetailMsgId) != 0) {
            if (::nPacket::Read(packet, d.m_unBaseAreaPoint) != 0) {
                if (::nPacket::Read(packet, d.m_unBaseExp) != 0) {
                    if (::nPacket::Read(packet, d.m_unBaseGold) != 0) {
                        if (::nPacket::Read(packet, d.m_unBaseRim) != 0) {
                            if (::nPacket::Read(packet, d.m_usExpRatio) != 0) {
                                if (::nPacket::Read(packet, d.m_usGoldRatio) != 0) {
                                    if (::nPacket::Read(packet, d.m_usRimRatio) != 0) {
                                        if (::nPacket::Read(packet, d.m_usLeaderCompleteNum) != 0) {
                                            if (::nPacket::Read(packet, d.m_usRepeatRewardType) != 0) {
                                                if (::nPacket::Read(packet, d.m_ucRepeatRewardValue) != 0) {
                                                    if (::nPacket::Read(packet, d.m_ucRepeatRewardCompleteNum) != 0) {
                                                        if (::nPacket::Read(packet, d.m_FixedRewardSelectItemList) != 0) {
                                                            return ::nPacket::Read(packet, d.m_FixedRewardItemList) != 0;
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
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPriorityQuest>(CPacket& packet, CDataPriorityQuest& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
            if (::nPacket::Read(packet, d.m_QuestAnnounceList) != 0) {
                return ::nPacket::Read(packet, d.m_WorkList) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPriorityQuestSetting>(CPacket& packet, CDataPriorityQuestSetting& d) {
    if (::nPacket::Read(packet, d.m_unCharacterId) != 0) {
        return ::nPacket::Read(packet, d.m_PriorityQuestList) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataQuestOrderList>(CPacket& packet, CDataQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_unKeyId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAreaId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseLevel) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usContentJoinItemRank) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseGold) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseRim) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unOrderNpcId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unNameMsgId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDetailMsgId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullOrderDate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEndDistributionDate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_FixedRewardItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_FixedRewardSelectItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLog) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestFlagList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLayoutFlagList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestProcessStateList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestOrderConditionParamList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestEnemyInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLayoutFlagSetInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsClientOrder) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsEnable) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bCanProgress) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLightQuestOrderList>(CPacket& packet, CDataLightQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Detail) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataSetQuestOrderList>(CPacket& packet, CDataSetQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_unDistributeId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Detail) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataMainQuestOrderList>(CPacket& packet, CDataMainQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataTutorialQuestOrderList>(CPacket& packet, CDataTutorialQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucEnableCancel) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataLotQuestOrderList>(CPacket& packet, CDataLotQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucLotQuestType) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataTimeLimitedQuestOrderList>(CPacket& packet, CDataTimeLimitedQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataWorldManageQuestOrderList>(CPacket& packet, CDataWorldManageQuestOrderList& d) {
    if (::nPacket::Read(packet, d.m_Param) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucIsTutorialGuide) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataQuestPointDetailRecord>(CPacket& packet, CDataQuestPointDetailRecord& d) {
    if (::nPacket::Read(packet, d.m_unQuestPointRecordId) != 0) {
        return ::nPacket::Read(packet, d.m_unPoint) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestPointDetail>(CPacket& packet, CDataQuestPointDetail& d) {
    if (::nPacket::Read(packet, d.m_QuestPointList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestEnemyPointList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestRegionBreakPointList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestDeliveryPointList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataQuestContentsSituationInfo>(CPacket& packet, CDataQuestContentsSituationInfo& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        return ::nPacket::Read(packet, d.m_unQuestId) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataQuestContentsSituationInfoDetail>(CPacket& packet, CDataQuestContentsSituationInfoDetail& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
            if (::nPacket::Read(packet, d.m_unBaseLevel) != 0) {
                if (::nPacket::Read(packet, d.m_usContentJoinItemRank) != 0) {
                    if (::nPacket::Read(packet, d.m_ucNoticeType) != 0) {
                        if (::nPacket::Read(packet, d.m_QuestOrderConditionParamList) != 0) {
                            if (::nPacket::Read(packet, d.m_RewardItemList) != 0) {
                                if (::nPacket::Read(packet, d.m_unClearTimePointBonus) != 0) {
                                    return ::nPacket::Read(packet, d.m_bIsEnable) != 0;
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

template <> inline int nPacket::Read<CDataAreaBonus>(CPacket& packet, CDataAreaBonus& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) != 0) {
        if (::nPacket::Read(packet, d.m_usGoldRatio) != 0) {
            if (::nPacket::Read(packet, d.m_usExpRatio) != 0) {
                if (::nPacket::Read(packet, d.m_usRimRatio) != 0) {
                    return ::nPacket::Read(packet, d.m_usAreaPointRatio) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataContentsPlayStartData>(CPacket& packet, CDataContentsPlayStartData& d) {
    if (::nPacket::Read(packet, d.m_unKeyId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
                if (::nPacket::Read(packet, d.m_unBaseLevel) != 0) {
                    if (::nPacket::Read(packet, d.m_ucStartPos) != 0) {
                        if (::nPacket::Read(packet, d.m_QuestProcessStateList) != 0) {
                            if (::nPacket::Read(packet, d.m_QuestEnemyInfoList) != 0) {
                                if (::nPacket::Read(packet, d.m_QuestLayoutFlagSetInfoList) != 0) {
                                    return ::nPacket::Read(packet, d.m_QuestPhaseGroupIdList) != 0;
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

template <> inline int nPacket::Read<CDataRewardAbility>(CPacket& packet, CDataRewardAbility& d) {
    return ::nPacket::Read(packet, d.m_unAbilityNo) != 0;
}

template <>
inline int nPacket::Read<CDataBorderRewardRecord>(CPacket& packet, CDataBorderRewardRecord& d) {
    if (::nPacket::Read(packet, d.m_unScore) != 0) {
        if (::nPacket::Read(packet, d.m_unGold) != 0) {
            if (::nPacket::Read(packet, d.m_unExp) != 0) {
                if (::nPacket::Read(packet, d.m_unRim) != 0) {
                    if (::nPacket::Read(packet, d.m_unBorb) != 0) {
                        if (::nPacket::Read(packet, d.m_RewardItemList) != 0) {
                            return ::nPacket::Read(packet, d.m_RewardAbilityList) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataRankingRewardRecord>(CPacket& packet, CDataRankingRewardRecord& d) {
    if (::nPacket::Read(packet, d.m_unRank) != 0) {
        if (::nPacket::Read(packet, d.m_unGold) != 0) {
            if (::nPacket::Read(packet, d.m_unExp) != 0) {
                if (::nPacket::Read(packet, d.m_unRim) != 0) {
                    if (::nPacket::Read(packet, d.m_unBorb) != 0) {
                        if (::nPacket::Read(packet, d.m_RewardItemList) != 0) {
                            return ::nPacket::Read(packet, d.m_RewardAbilityList) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestKeyItemPoint>(CPacket& packet, CDataQuestKeyItemPoint& d) {
    if (::nPacket::Read(packet, d.m_ucPointID) != 0) {
        return ::nPacket::Read(packet, d.m_usPoint) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestKeyItemPointRecord>(CPacket& packet, CDataQuestKeyItemPointRecord& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_usProcessNo) != 0) {
            return ::nPacket::Read(packet, d.m_QuestKeyItemPointList) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataAreaInfoList>(CPacket& packet, CDataAreaInfoList& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) != 0) {
        if (::nPacket::Read(packet, d.m_ucWeather) != 0) {
            if (::nPacket::Read(packet, d.m_ucUndiscoveredQuestNum) != 0) {
                if (::nPacket::Read(packet, d.m_ucHighDiffcultyQuestNum) != 0) {
                    return ::nPacket::Read(packet, d.m_bIsBonus) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataSetQuestInfoList>(CPacket& packet, CDataSetQuestInfoList& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ullEndDistributionDate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unImageId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unBaseLevel) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usContentJoinItemRank) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDiscoverRewardItemId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDiscoverRewardBonusGold) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDiscoverRewardBonusExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDiscoverRewardBonusRim) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuickPartyPopularity) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_SelectRewardItemIdList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucRandomRewardNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucChargeRewardNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usCompleteNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsDiscovery) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestEnemyInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestLayoutFlagSetInfoList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_DeliveryItemList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataRecommendedQuestInfoList>(CPacket& packet, CDataRecommendedQuestInfoList& d) {
    if (::nPacket::Read(packet, d.m_unAreaId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_SetQuestInfo) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataSetQuestOpenDate>(CPacket& packet, CDataSetQuestOpenDate& d) {
    if (::nPacket::Read(packet, d.m_ullOpenDate) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAreaId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_SetQuestInfo) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataCycleContentsReward>(CPacket& packet, CDataCycleContentsReward& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_RewardWalletPointList) != 0) {
            if (::nPacket::Read(packet, d.m_RewardJobValueList) != 0) {
                return ::nPacket::Read(packet, d.m_RewardAbilityList) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCycleContentsExtraReward>(CPacket& packet, CDataCycleContentsExtraReward& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        return ::nPacket::Read(packet, d.m_RewardAbilityList) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCycleContentsRank>(CPacket& packet, CDataCycleContentsRank& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_unRank) != 0) {
            if (::nPacket::Read(packet, d.m_unScore) != 0) {
                return ::nPacket::Read(packet, d.m_ullUpdateDate) != 0;
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataCycleContentsNewsDetail>(CPacket& packet, CDataCycleContentsNewsDetail& d) {
    if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
        if (::nPacket::Read(packet, d.m_unBaseLevel) != 0) {
            if (::nPacket::Read(packet, d.m_usContentJoinItemRank) != 0) {
                return ::nPacket::Read(packet, d.m_ucSituationLevel) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCycleContentsNews>(CPacket& packet, CDataCycleContentsNews& d) {
    if (::nPacket::Read(packet, d.m_unCycleContentsScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_ullBegin) != 0) {
            if (::nPacket::Read(packet, d.m_ullEnd) != 0) {
                if (::nPacket::Read(packet, d.m_ucCategory) != 0) {
                    if (::nPacket::Read(packet, d.m_unCategoryType) != 0) {
                        if (::nPacket::Read(packet, d.m_RewardItemList) != 0) {
                            if (::nPacket::Read(packet, d.m_DetailList) != 0) {
                                if (::nPacket::Read(packet, d.m_CycleContentsRankList) != 0) {
                                    if (::nPacket::Read(packet, d.m_unTotalPoint) != 0) {
                                        if (::nPacket::Read(packet, d.m_unPlayNum) != 0) {
                                            return ::nPacket::Read(packet, d.m_bIsCreateRanking) != 0;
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

template <> inline int nPacket::Read<CDataCycleContentsStateList>(CPacket& packet, CDataCycleContentsStateList& d) {
    if (::nPacket::Read(packet, d.m_unCycleContentsScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_ucCategory) != 0) {
            if (::nPacket::Read(packet, d.m_unCategoryType) != 0) {
                return ::nPacket::Read(packet, d.m_ucState) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataCycleContentsNoticeData>(CPacket& packet, CDataCycleContentsNoticeData& d) {
    if (::nPacket::Read(packet, d.m_unCycleContentsScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
            if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
                if (::nPacket::Read(packet, d.m_unCategoryType) != 0) {
                    if (::nPacket::Read(packet, d.m_ullEnd) != 0) {
                        if (::nPacket::Read(packet, d.m_ucNoticeType) != 0) {
                            if (::nPacket::Read(packet, d.m_ucIsSystemNotice) != 0) {
                                if (::nPacket::Read(packet, d.m_ucPartyMemberNum) != 0) {
                                    if (::nPacket::Read(packet, d.m_bIsPlay) != 0) {
                                        if (::nPacket::Read(packet, d.m_bIsGetReward) != 0) {
                                            return ::nPacket::Read(packet, d.m_QuestProcessStateList) != 0;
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

template <> inline int nPacket::Read<CDataFortDefenseNoticeData>(CPacket& packet, CDataFortDefenseNoticeData& d) {
    if (::nPacket::Read(packet, d.m_Common) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataCycleContentsPlayStartData>(CPacket& packet, CDataCycleContentsPlayStartData& d) {
    if (::nPacket::Read(packet, d.m_unCycleContentsScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_unKeyId) != 0) {
            if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
                if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
                    if (::nPacket::Read(packet, d.m_unBaseLevel) != 0) {
                        if (::nPacket::Read(packet, d.m_ucStartPos) != 0) {
                            if (::nPacket::Read(packet, d.m_QuestProcessStateList) != 0) {
                                if (::nPacket::Read(packet, d.m_QuestEnemyInfoList) != 0) {
                                    return ::nPacket::Read(packet, d.m_QuestLayoutFlagSetInfoList) != 0;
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

template <> inline int nPacket::Read<CDataRaidBossNoticeData>(CPacket& packet, CDataRaidBossNoticeData& d) {
    if (::nPacket::Read(packet, d.m_Common) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unRaidBossType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unPlayTimeSec) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataClearTimePointBonus>(CPacket& packet, CDataClearTimePointBonus& d) {
    if (::nPacket::Read(packet, d.m_unSeconds) != 0) {
        return ::nPacket::Read(packet, d.m_unRatio) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataRaidBossEnemyParam>(CPacket& packet, CDataRaidBossEnemyParam& d) {
    if (::nPacket::Read(packet, d.m_unRaidBossId) != 0) {
        if (::nPacket::Read(packet, d.m_unRateHp) != 0) {
            if (::nPacket::Read(packet, d.m_usRateHpPart) != 0) {
                if (::nPacket::Read(packet, d.m_usRateShrinkDef) != 0) {
                    if (::nPacket::Read(packet, d.m_usRateShrinkDefPart) != 0) {
                        if (::nPacket::Read(packet, d.m_usRateBlowDef) != 0) {
                            if (::nPacket::Read(packet, d.m_usRateBlowDefPart) != 0) {
                                if (::nPacket::Read(packet, d.m_usRateOcdDef) != 0) {
                                    if (::nPacket::Read(packet, d.m_usRateOcdAtk) != 0) {
                                        if (::nPacket::Read(packet, d.m_usRateShakeDef) != 0) {
                                            if (::nPacket::Read(packet, d.m_usRateDownDef) != 0) {
                                                if (::nPacket::Read(packet, d.m_usRateStr) != 0) {
                                                    if (::nPacket::Read(packet, d.m_usRatePhyAtkBase) != 0) {
                                                        if (::nPacket::Read(packet, d.m_usRateMagAtkBase) != 0) {
                                                            if (::nPacket::Read(packet, d.m_usRatePhyDefBase) != 0) {
                                                                return ::nPacket::Read(packet, d.m_usRateMagDefBase) != 0;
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
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataHasRegionBreakReward>(CPacket& packet, CDataHasRegionBreakReward& d) {
    return ::nPacket::Read(packet, d.m_ucRegionNo) != 0;
}

template <>
inline int nPacket::Read<CDataCycleContentsPlayEnd>(CPacket& packet, CDataCycleContentsPlayEnd& d) {
    if (::nPacket::Read(packet, d.m_unGold) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unRim) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unDorb) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unJobPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExtraExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExtraJobPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_RewardItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_RegionBreakRewardItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_QuestPointDetail) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestPointGrandTotal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestPointTotal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unExtraQuestPointTotal) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usQuestPointChargeBonusRatio) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usClearTimeBonusRatio) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usPenaltyNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPenaltyRatio) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unQuestPointTechnical) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMaxQuestPointTechnical) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unTimePoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHasRegionBreakReward) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsUpdateTechnicalScore) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsCreateRanking) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataOrderConditionInfo>(CPacket& packet, const CDataOrderConditionInfo& d) {
    if (::nPacket::Write(packet, d.m_unQuestScheduleId) != 0) {
        if (::nPacket::Write(packet, d.m_bCanProgress) != 0) {
            *reinterpret_cast<u16*>(packet.m_pReader) = __builtin_bswap16(static_cast<u16>(packet.m_pWriter - packet.m_pReader));
            return 1;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataOrderConditionInfo>(CPacket& packet, CDataOrderConditionInfo& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        return ::nPacket::Read(packet, d.m_bCanProgress) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestPhaseEventParam>(CPacket& packet, CDataQuestPhaseEventParam& d) {
    if (::nPacket::Read(packet, d.m_unType) != 0) {
        if (::nPacket::Read(packet, d.m_unIndex) != 0) {
            return ::nPacket::Read(packet, d.m_unValue) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataQuestPhaseEvent>(CPacket& packet, CDataQuestPhaseEvent& d) {
    if (::nPacket::Read(packet, d.m_unEventId) != 0) {
        return ::nPacket::Read(packet, d.m_Params) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataQuestPartyBonusInfo>(CPacket& packet, CDataQuestPartyBonusInfo& d) {
    if (::nPacket::Read(packet, d.m_unQuestScheduleId) != 0) {
        if (::nPacket::Read(packet, d.m_unQuestId) != 0) {
            if (::nPacket::Read(packet, d.m_usGoldRatio) != 0) {
                if (::nPacket::Read(packet, d.m_usExpRatio) != 0) {
                    if (::nPacket::Read(packet, d.m_usRimRatio) != 0) {
                        if (::nPacket::Read(packet, d.m_usAreaPointRatio) != 0) {
                            if (::nPacket::Read(packet, d.m_unDorb) != 0) {
                                return ::nPacket::Read(packet, d.m_bIsReceived) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataOrderConditionInfo>(CPacket& packet, const MtTypedArray<CDataOrderConditionInfo>& mtar) {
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
