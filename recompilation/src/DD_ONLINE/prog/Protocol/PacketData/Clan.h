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
class CDataCharacterName;
class CDataCommonU32;
class CDataCommunityCharacterBaseInfo;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

namespace nClan {
    enum E_CLAN_PERMISSION
    {
        CLAN_PERMISSION_NONE = 0,
        CLAN_PERMISSION_JOIN_REQUEST_OK = 1,
        CLAN_PERMISSION_JOIN_REQUEST_NG = 2,
        CLAN_PERMISSION_SCOUT_ENTRY_INVITE = 3,
        CLAN_PERMISSION_MEMBER_KICK = 4,
        CLAN_PERMISSION_MASTER_NEGOTIATE = 5,
        CLAN_PERMISSION_STATUS_CHANGE = 6,
        CLAN_PERMISSION_POSITION_SET = 7,
        CLAN_PERMISSION_INVITE = 8,
        CLAN_PERMISSION_SHOP_BUY = 9,
        CLAN_PERMISSION_CONCIERGE_CHANGE = 10,
        CLAN_PERMISSION_BASE_RELEASE = 11,
    };
}  // namespace nClan

// Declarations
class CDataAreaClanParam;
class CDataBattleResultInfo;
class CDataClanConciergeInfo;
class CDataClanConciergeNpc;
class CDataClanCreateCondition;
class CDataClanDungeonInfo;
class CDataClanEmblemInfo;
class CDataClanFunctionInfo;
class CDataClanHistoryElement;
class CDataClanJoinRequest;
class CDataClanMemberInfo;
class CDataClanMissionTask;
class CDataClanNoticePackage;
class CDataClanParam;
class CDataClanPartnerPawnInfo;
class CDataClanPersonalReward;
class CDataClanPoint;
class CDataClanRewardItem;
class CDataClanScoutEntryInviteInfo;
class CDataClanScoutEntryParam;
class CDataClanScoutEntrySearchResult;
class CDataClanSearchParam;
class CDataClanSearchResult;
class CDataClanServerParam;
class CDataClanShopBuffInfo;
class CDataClanShopBuffItem;
class CDataClanShopConciergeItem;
class CDataClanShopFunctionInfo;
class CDataClanShopFunctionItem;
class CDataClanShopInfo;
class CDataClanShopLineupName;
class CDataClanUserParam;
class CDataClanValueInfo;
class CDataDBClanPoint;
class CDataPawnExpeditionClanSallySpotInfo;
class CDataPawnExpeditionInformation;

// Type aliases from DWARF
using CCharacterListElement = CDataCharacterListElement;
using CCharacterName = CDataCharacterName;
using CClanMemberInfo = CDataClanMemberInfo;
using CClanPoint = CDataClanPoint;
using CClanServerParam = CDataClanServerParam;
using CClanUserParam = CDataClanUserParam;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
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

class CDataAreaClanParam : public CPacketDataBase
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
    explicit CDataAreaClanParam();
    explicit CDataAreaClanParam(u32, u32, u32);
public:
    u32 m_unAreaID;  // offset: 0x8
    u32 m_unLimit;  // offset: 0xc
    u32 m_unRate;  // offset: 0x10
    static MyDTI DTI;
};

class CDataBattleResultInfo : public CPacketDataBase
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
    explicit CDataBattleResultInfo();
    explicit CDataBattleResultInfo(u32, u32, u32);
public:
    u32 m_unEnemyId;  // offset: 0x8
    u32 m_unEnemyNum;  // offset: 0xc
    u32 m_unEnemyLevel;  // offset: 0x10
    static MyDTI DTI;
};

class CDataClanConciergeNpc : public CPacketDataBase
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
    explicit CDataClanConciergeNpc();
    explicit CDataClanConciergeNpc(u32, u32, b8, u32);
public:
    u32 m_unNpcId;  // offset: 0x8
    u32 m_unPrice;  // offset: 0xc
    b8 m_bIsInit;  // offset: 0x10
    u32 m_unSortId;  // offset: 0x14
    static MyDTI DTI;
};

class CDataClanCreateCondition : public CPacketDataBase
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
    explicit CDataClanCreateCondition();
    explicit CDataClanCreateCondition(u32);
public:
    u32 m_unClanID;  // offset: 0x8
    static MyDTI DTI;
};

class CDataClanDungeonInfo : public CPacketDataBase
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
    explicit CDataClanDungeonInfo();
    explicit CDataClanDungeonInfo(const MtTypedArray<CDataCommonU32>&);
public:
    MtTypedArray<CDataCommonU32> m_ReleaseIdList;  // offset: 0x8
    static MyDTI DTI;
};

class CDataClanEmblemInfo : public CPacketDataBase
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
    explicit CDataClanEmblemInfo();
    explicit CDataClanEmblemInfo(u8, u8, u8, u8);
public:
    u8 m_ucEmblemMarkType;  // offset: 0x8
    u8 m_ucEmblemBaseType;  // offset: 0x9
    u8 m_ucEmblemBaseMainColor;  // offset: 0xa
    u8 m_ucEmblemBaseSubColor;  // offset: 0xb
    static MyDTI DTI;
};

class CDataClanFunctionInfo : public CPacketDataBase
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
    explicit CDataClanFunctionInfo();
    explicit CDataClanFunctionInfo(const MtTypedArray<CDataCommonU32>&);
public:
    MtTypedArray<CDataCommonU32> m_ReleaseIdList;  // offset: 0x8
    static MyDTI DTI;
};

class CDataClanHistoryElement : public CPacketDataBase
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
    explicit CDataClanHistoryElement();
    explicit CDataClanHistoryElement(s64 in_Date, u8 in_Type, const CCharacterName& in_CharacterName, u32 in_Value1, u32 in_Value2, u32 in_Value3, const char* in_strFreeText);
public:
    s64 m_llDate;  // offset: 0x8
    u8 m_ucType;  // offset: 0x10
    CCharacterName m_CharacterName;  // offset: 0x18
    u32 m_unValue1;  // offset: 0x30
    u32 m_unValue2;  // offset: 0x34
    u32 m_unValue3;  // offset: 0x38
    MtString m_wstrFreeText;  // offset: 0x40
    static MyDTI DTI;
};

class CDataClanJoinRequest : public CPacketDataBase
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
    explicit CDataClanJoinRequest();
    explicit CDataClanJoinRequest(u32, const char*, const CCommunityCharacterBaseInfo&, s64);
public:
    u32 m_unClanID;  // offset: 0x8
    MtString m_wstrClanName;  // offset: 0x10
    CCommunityCharacterBaseInfo m_CommunityCharacterBaseInfo;  // offset: 0x18
    s64 m_llCreated;  // offset: 0x48
    static MyDTI DTI;
};

class CDataClanMemberInfo : public CPacketDataBase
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
    explicit CDataClanMemberInfo();
    explicit CDataClanMemberInfo(u32, s64, s64, s64, u32, const CCharacterListElement&);
public:
    u32 m_unRank;  // offset: 0x8
    s64 m_llCreated;  // offset: 0x10
    s64 m_llLastLoginTime;  // offset: 0x18
    s64 m_llLeaveTime;  // offset: 0x20
    u32 m_unPermission;  // offset: 0x28
    CCharacterListElement m_CharacterListElement;  // offset: 0x30
    static MyDTI DTI;
};

class CDataClanMissionTask : public CPacketDataBase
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
    explicit CDataClanMissionTask();
    explicit CDataClanMissionTask(u32, u32, u32, u32, u32, u32);
public:
    u32 m_unType;  // offset: 0x8
    u32 m_unTargetID;  // offset: 0xc
    u32 m_unTime;  // offset: 0x10
    u32 m_unNow;  // offset: 0x14
    u32 m_unMax;  // offset: 0x18
    u32 m_unExp;  // offset: 0x1c
    static MyDTI DTI;
};

class CDataClanNoticePackage : public CPacketDataBase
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
    explicit CDataClanNoticePackage();
    explicit CDataClanNoticePackage(u8, u32, u32, u32, const char*);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unValue1;  // offset: 0xc
    u32 m_unValue2;  // offset: 0x10
    u32 m_unValue3;  // offset: 0x14
    MtString m_wstrText;  // offset: 0x18
    static MyDTI DTI;
};

class CDataClanPartnerPawnInfo : public CPacketDataBase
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
    explicit CDataClanPartnerPawnInfo();
    explicit CDataClanPartnerPawnInfo(const MtTypedArray<CDataCommonU32>&, const MtTypedArray<CDataCommonU32>&);
public:
    MtTypedArray<CDataCommonU32> m_MyPartnerPawnList;  // offset: 0x8
    MtTypedArray<CDataCommonU32> m_MemberPartnerPawnList;  // offset: 0x28
    static MyDTI DTI;
};

class CDataClanPoint : public CPacketDataBase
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
    explicit CDataClanPoint();
    explicit CDataClanPoint(u32, u32, u32);
public:
    u32 m_unType;  // offset: 0x8
    u32 m_unAreaID;  // offset: 0xc
    u32 m_unPoint;  // offset: 0x10
    static MyDTI DTI;
};

class CDataClanRewardItem : public CPacketDataBase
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
    explicit CDataClanRewardItem();
    explicit CDataClanRewardItem(u32);
public:
    u32 m_unID;  // offset: 0x8
    static MyDTI DTI;
};

class CDataClanScoutEntryInviteInfo : public CPacketDataBase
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
    explicit CDataClanScoutEntryInviteInfo();
    explicit CDataClanScoutEntryInviteInfo(u32, u32, const char*, const CCommunityCharacterBaseInfo&, s64);
public:
    u32 m_unID;  // offset: 0x8
    u32 m_unClanID;  // offset: 0xc
    MtString m_wstrClanName;  // offset: 0x10
    CCommunityCharacterBaseInfo m_BaseInfo;  // offset: 0x18
    s64 m_llCreated;  // offset: 0x48
    static MyDTI DTI;
};

class CDataClanScoutEntryParam : public CPacketDataBase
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
    explicit CDataClanScoutEntryParam();
    explicit CDataClanScoutEntryParam(u16, u16, u32, u32, u32, u32, const char*);
public:
    u16 m_usLv;  // offset: 0x8
    u16 m_usMemberNum;  // offset: 0xa
    u32 m_unMotto;  // offset: 0xc
    u32 m_unActiveDays;  // offset: 0x10
    u32 m_unActiveTime;  // offset: 0x14
    u32 m_unCharacteristic;  // offset: 0x18
    MtString m_wstrComment;  // offset: 0x20
    static MyDTI DTI;
};

class CDataClanScoutEntrySearchResult : public CPacketDataBase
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
    explicit CDataClanScoutEntrySearchResult();
    explicit CDataClanScoutEntrySearchResult(const CCommunityCharacterBaseInfo&, const char*);
public:
    CCommunityCharacterBaseInfo m_CommunityCharacterBaseInfo;  // offset: 0x8
    MtString m_wstrComment;  // offset: 0x38
    static MyDTI DTI;
};

class CDataClanSearchParam : public CPacketDataBase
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
    explicit CDataClanSearchParam();
    explicit CDataClanSearchParam(u8, const char*, u16, u16, u32, u32, u32, u32);
public:
    u8 m_ucNameSearchType;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u16 m_usLv;  // offset: 0x18
    u16 m_usMemberNum;  // offset: 0x1a
    u32 m_unMotto;  // offset: 0x1c
    u32 m_unActiveDays;  // offset: 0x20
    u32 m_unActiveTime;  // offset: 0x24
    u32 m_unCharacteristic;  // offset: 0x28
    static MyDTI DTI;
};

class CDataClanSearchResult : public CPacketDataBase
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
    explicit CDataClanSearchResult();
    explicit CDataClanSearchResult(u32, const char*, u16, u16, u32, u8, u8, u8, u8, u32, const CCharacterName&, s64);
public:
    u32 m_unClanID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u16 m_usLv;  // offset: 0x18
    u16 m_usMemberNum;  // offset: 0x1a
    u32 m_unMotto;  // offset: 0x1c
    u8 m_ucEmblemMarkType;  // offset: 0x20
    u8 m_ucEmblemBaseType;  // offset: 0x21
    u8 m_ucEmblemBaseMainColor;  // offset: 0x22
    u8 m_ucEmblemBaseSubColor;  // offset: 0x23
    u32 m_unMasterCharacterID;  // offset: 0x24
    CCharacterName m_MasterCharacterName;  // offset: 0x28
    s64 m_llCreated;  // offset: 0x40
    static MyDTI DTI;
};

class CDataClanServerParam : public CPacketDataBase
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
    explicit CDataClanServerParam();
    explicit CDataClanServerParam(u32, u16, u16, const CClanMemberInfo&, b8, b8, b8, u32, u32, u32);
public:
    u32 m_unID;  // offset: 0x8
    u16 m_usLv;  // offset: 0xc
    u16 m_usMemberNum;  // offset: 0xe
    CClanMemberInfo m_MasterInfo;  // offset: 0x10
    b8 m_bIsSystemRestriction;  // offset: 0xa8
    b8 m_bIsClanBaseRelease;  // offset: 0xa9
    b8 m_bCanClanBaseRelease;  // offset: 0xaa
    u32 m_unTotalClanPoint;  // offset: 0xac
    u32 m_unMoneyClanPoint;  // offset: 0xb0
    u32 m_unNextClanPoint;  // offset: 0xb4
    static MyDTI DTI;
};

class CDataClanShopBuffInfo : public CPacketDataBase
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
    explicit CDataClanShopBuffInfo();
    explicit CDataClanShopBuffInfo(u32, u8);
public:
    u32 m_unBuffID;  // offset: 0x8
    u8 m_ucBuffType;  // offset: 0xc
    static MyDTI DTI;
};

class CDataClanShopBuffItem : public CPacketDataBase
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
    explicit CDataClanShopBuffItem();
    explicit CDataClanShopBuffItem(u32, u32, u8, u32, const char*, const MtTypedArray<CDataClanShopBuffInfo>&, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unLineupId;  // offset: 0x8
    u32 m_unRequireClanPoint;  // offset: 0xc
    u8 m_ucRequiredLevel;  // offset: 0x10
    u32 m_unIconID;  // offset: 0x14
    MtString m_wstrName;  // offset: 0x18
    MtTypedArray<CDataClanShopBuffInfo> m_BuffInfo;  // offset: 0x20
    MtTypedArray<CDataCommonU32> m_RequireLineupId;  // offset: 0x40
    static MyDTI DTI;
};

class CDataClanShopConciergeItem : public CPacketDataBase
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
    explicit CDataClanShopConciergeItem();
    explicit CDataClanShopConciergeItem(u32, u32);
public:
    u32 m_unNpcId;  // offset: 0x8
    u32 m_unRequireClanPoint;  // offset: 0xc
    static MyDTI DTI;
};

class CDataClanShopFunctionInfo : public CPacketDataBase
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
    explicit CDataClanShopFunctionInfo();
    explicit CDataClanShopFunctionInfo(u32, u8);
public:
    u32 m_unFunctionID;  // offset: 0x8
    u8 m_ucFunctionType;  // offset: 0xc
    static MyDTI DTI;
};

class CDataClanShopFunctionItem : public CPacketDataBase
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
    explicit CDataClanShopFunctionItem();
    explicit CDataClanShopFunctionItem(u32, u32, u8, u32, const char*, const MtTypedArray<CDataClanShopFunctionInfo>&, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unLineupId;  // offset: 0x8
    u32 m_unRequireClanPoint;  // offset: 0xc
    u8 m_ucRequiredLevel;  // offset: 0x10
    u32 m_unIconID;  // offset: 0x14
    MtString m_wstrName;  // offset: 0x18
    MtTypedArray<CDataClanShopFunctionInfo> m_FunctionInfo;  // offset: 0x20
    MtTypedArray<CDataCommonU32> m_RequireLineupId;  // offset: 0x40
    static MyDTI DTI;
};

class CDataClanShopInfo : public CPacketDataBase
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
    explicit CDataClanShopInfo();
    explicit CDataClanShopInfo(u32, const MtTypedArray<CDataCommonU32>&, const MtTypedArray<CDataCommonU32>&);
public:
    u32 m_unClanPoint;  // offset: 0x8
    MtTypedArray<CDataCommonU32> m_CurrentFunctionList;  // offset: 0x10
    MtTypedArray<CDataCommonU32> m_CurrentBuffList;  // offset: 0x30
    static MyDTI DTI;
};

class CDataClanShopLineupName : public CPacketDataBase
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
    explicit CDataClanShopLineupName();
    explicit CDataClanShopLineupName(u32, const char*);
public:
    u32 m_unLineupID;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    static MyDTI DTI;
};

class CDataClanUserParam : public CPacketDataBase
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
    explicit CDataClanUserParam();
    explicit CDataClanUserParam(const char*, const char*, u8, u8, u8, u8, u32, u32, u32, u32, b8, const char*, const char*, s64);
public:
    MtString m_wstrName;  // offset: 0x8
    MtString m_wstrShortName;  // offset: 0x10
    u8 m_ucEmblemMarkType;  // offset: 0x18
    u8 m_ucEmblemBaseType;  // offset: 0x19
    u8 m_ucEmblemBaseMainColor;  // offset: 0x1a
    u8 m_ucEmblemBaseSubColor;  // offset: 0x1b
    u32 m_unMotto;  // offset: 0x1c
    u32 m_unActiveDays;  // offset: 0x20
    u32 m_unActiveTime;  // offset: 0x24
    u32 m_unCharacteristic;  // offset: 0x28
    b8 m_bIsPublish;  // offset: 0x2c
    MtString m_wstrComment;  // offset: 0x30
    MtString m_wstrBoardMessage;  // offset: 0x38
    s64 m_llCreated;  // offset: 0x40
    static MyDTI DTI;
};

class CDataClanValueInfo : public CPacketDataBase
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
    explicit CDataClanValueInfo();
    explicit CDataClanValueInfo(u8, u32);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unValue;  // offset: 0xc
    static MyDTI DTI;
};

class CDataDBClanPoint : public CPacketDataBase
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
    explicit CDataDBClanPoint();
    explicit CDataDBClanPoint(const CClanPoint&, u32);
public:
    CClanPoint m_ClanPoint;  // offset: 0x8
    u32 m_unSeq;  // offset: 0x20
    static MyDTI DTI;
};

class CDataPawnExpeditionClanSallySpotInfo : public CPacketDataBase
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
    explicit CDataPawnExpeditionClanSallySpotInfo();
    explicit CDataPawnExpeditionClanSallySpotInfo(u32, u32, u32);
public:
    u32 m_unAreaID;  // offset: 0x8
    u32 m_unSpotID;  // offset: 0xc
    u32 m_unSallyNum;  // offset: 0x10
    static MyDTI DTI;
};

class CDataPawnExpeditionInformation : public CPacketDataBase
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
    explicit CDataPawnExpeditionInformation();
    explicit CDataPawnExpeditionInformation(u8, u8, u8);
public:
    u8 m_ucSallyStatus;  // offset: 0x8
    u8 m_ucGoldenSallyPrice;  // offset: 0x9
    u8 m_ucChargeSallyPrice;  // offset: 0xa
    static MyDTI DTI;
};

class CDataClanConciergeInfo : public CPacketDataBase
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
    explicit CDataClanConciergeInfo();
    explicit CDataClanConciergeInfo(u32, const MtTypedArray<CDataClanConciergeNpc>&);
public:
    u32 m_unNpcId;  // offset: 0x8
    MtTypedArray<CDataClanConciergeNpc> m_ClanConciergeNpcList;  // offset: 0x10
    static MyDTI DTI;
};

class CDataClanParam : public CPacketDataBase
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
    explicit CDataClanParam();
    explicit CDataClanParam(const CClanUserParam&, const CClanServerParam&);
public:
    CClanUserParam m_ClanUserParam;  // offset: 0x8
    CClanServerParam m_ClanServerParam;  // offset: 0x50
    static MyDTI DTI;
};

class CDataClanPersonalReward : public CPacketDataBase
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
    explicit CDataClanPersonalReward();
    explicit CDataClanPersonalReward(const MtTypedArray<CDataClanRewardItem>&);
public:
    MtTypedArray<CDataClanRewardItem> m_Emotions;  // offset: 0x8
    static MyDTI DTI;
};

inline void* CDataAreaClanParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataAreaClanParam::CDataAreaClanParam() {
    this->m_unAreaID = 0;
    this->m_unLimit = 0;
    this->m_unRate = 0;
}

inline void* CDataBattleResultInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataBattleResultInfo::CDataBattleResultInfo() {
    this->m_unEnemyId = 0;
    this->m_unEnemyNum = 0;
    this->m_unEnemyLevel = 0;
}

inline void* CDataClanConciergeInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanConciergeInfo::CDataClanConciergeInfo() : m_unNpcId(0u) {
}

inline void* CDataClanConciergeNpc::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanConciergeNpc::CDataClanConciergeNpc() {
    this->m_unNpcId = 0;
    this->m_unPrice = 0;
    this->m_bIsInit = false;
    this->m_unSortId = 0;
}

inline void* CDataClanCreateCondition::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanCreateCondition::CDataClanCreateCondition() {
    this->m_unClanID = 0;
}

inline void* CDataClanDungeonInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanDungeonInfo::CDataClanDungeonInfo() {
}

inline void* CDataClanEmblemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanEmblemInfo::CDataClanEmblemInfo() {
    this->m_ucEmblemMarkType = 0;
    this->m_ucEmblemBaseType = 0;
    this->m_ucEmblemBaseMainColor = 0;
    this->m_ucEmblemBaseSubColor = 0;
}

inline void* CDataClanFunctionInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanFunctionInfo::CDataClanFunctionInfo() {
}

inline void* CDataClanHistoryElement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanJoinRequest::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanJoinRequest::CDataClanJoinRequest() : m_unClanID(0u) {
    this->m_llCreated = 0;
}

inline void* CDataClanMemberInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanMissionTask::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanMissionTask::CDataClanMissionTask() {
    this->m_unMax = 0;
    this->m_unExp = 0;
    this->m_unTime = 0;
    this->m_unNow = 0;
    this->m_unType = 0;
    this->m_unTargetID = 0;
}

inline void* CDataClanNoticePackage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanParam::CDataClanParam() {
}

inline void* CDataClanPartnerPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanPartnerPawnInfo::CDataClanPartnerPawnInfo() {
}

inline void* CDataClanPersonalReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanPoint::CDataClanPoint() {
    this->m_unType = 0;
    this->m_unAreaID = 0;
    this->m_unPoint = 0;
}

inline void* CDataClanRewardItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanRewardItem::CDataClanRewardItem() {
    this->m_unID = 0;
}

inline void* CDataClanScoutEntryInviteInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanScoutEntryParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanScoutEntryParam::CDataClanScoutEntryParam() {
    this->m_unCharacteristic = 0;
    this->m_unActiveDays = 0;
    this->m_unActiveTime = 0;
    this->m_usLv = 0;
    this->m_usMemberNum = 0;
    this->m_unMotto = 0;
}

inline void* CDataClanScoutEntrySearchResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanScoutEntrySearchResult::CDataClanScoutEntrySearchResult() {
}

inline void* CDataClanSearchParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanSearchParam::CDataClanSearchParam() : m_ucNameSearchType(static_cast<u8>(0)) {
    this->m_unCharacteristic = 0;
    this->m_unActiveDays = 0;
    this->m_unActiveTime = 0;
    this->m_usLv = 0;
    this->m_usMemberNum = 0;
    this->m_unMotto = 0;
}

inline void* CDataClanSearchResult::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanServerParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataClanShopBuffInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopBuffInfo::CDataClanShopBuffInfo() {
    this->m_unBuffID = 0;
    this->m_ucBuffType = 0;
}

inline void* CDataClanShopBuffItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopBuffItem::CDataClanShopBuffItem() : m_unLineupId(0u), m_unRequireClanPoint(0u), m_ucRequiredLevel(static_cast<u8>(0)), m_unIconID(0u) {
}

inline void* CDataClanShopConciergeItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopConciergeItem::CDataClanShopConciergeItem() {
    this->m_unNpcId = 0;
    this->m_unRequireClanPoint = 0;
}

inline void* CDataClanShopFunctionInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopFunctionInfo::CDataClanShopFunctionInfo() {
    this->m_unFunctionID = 0;
    this->m_ucFunctionType = 0;
}

inline void* CDataClanShopFunctionItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopFunctionItem::CDataClanShopFunctionItem() : m_unLineupId(0u), m_unRequireClanPoint(0u), m_ucRequiredLevel(static_cast<u8>(0)), m_unIconID(0u) {
}

inline void* CDataClanShopInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopInfo::CDataClanShopInfo() {
    this->m_unClanPoint = 0;
}

inline void* CDataClanShopLineupName::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanShopLineupName::CDataClanShopLineupName() : m_unLineupID(0u) {
}

inline void* CDataClanUserParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanUserParam::CDataClanUserParam() {
    this->m_bIsPublish = false;
    this->m_unCharacteristic = 0;
    this->m_unActiveDays = 0;
    this->m_unActiveTime = 0;
    this->m_ucEmblemMarkType = 0;
    this->m_ucEmblemBaseType = 0;
    this->m_ucEmblemBaseMainColor = 0;
    this->m_ucEmblemBaseSubColor = 0;
    this->m_unMotto = 0;
    this->m_llCreated = 0;
}

inline void* CDataClanValueInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataClanValueInfo::CDataClanValueInfo() {
    this->m_ucType = 0;
    this->m_unValue = 0;
}

inline void* CDataDBClanPoint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataDBClanPoint::CDataDBClanPoint() {
    this->m_unSeq = 0;
}

inline void* CDataPawnExpeditionClanSallySpotInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnExpeditionClanSallySpotInfo::CDataPawnExpeditionClanSallySpotInfo() {
    this->m_unAreaID = 0;
    this->m_unSpotID = 0;
    this->m_unSallyNum = 0;
}

inline void* CDataPawnExpeditionInformation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnExpeditionInformation::CDataPawnExpeditionInformation() {
    this->m_ucSallyStatus = 0;
    this->m_ucGoldenSallyPrice = 0;
    this->m_ucChargeSallyPrice = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataClanHistoryElement::CDataClanHistoryElement() : m_llDate(0), m_ucType(0), m_unValue1(0), m_unValue2(0), m_unValue3(0) {
}

inline CDataClanHistoryElement::CDataClanHistoryElement(s64 in_Date, u8 in_Type, const CCharacterName& in_CharacterName, u32 in_Value1, u32 in_Value2, u32 in_Value3, const char* in_strFreeText) : m_llDate(in_Date), m_ucType(in_Type), m_CharacterName(in_CharacterName), m_unValue1(in_Value1), m_unValue2(in_Value2), m_unValue3(in_Value3), m_wstrFreeText(in_strFreeText) {
}

inline CDataClanMemberInfo::CDataClanMemberInfo() : m_unRank(0), m_llCreated(0), m_llLastLoginTime(0), m_llLeaveTime(0), m_unPermission(0) {
}

__attribute__((used)) inline const MtDTI& CDataClanMemberInfo::getDTI() const {
    // unproven
    return CDataClanMemberInfo::DTI;
}

inline CDataClanNoticePackage::CDataClanNoticePackage() : m_ucType(0), m_unValue1(0), m_unValue2(0), m_unValue3(0) {
}

inline void* CDataClanNoticePackage::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanNoticePackage::DTI)->memAlloc(sz, align, ::CDataClanNoticePackage::DTI.::MtDTI::getID());
}

__attribute__((used)) inline const MtDTI& CDataClanParam::getDTI() const {
    // unproven
    return CDataClanParam::DTI;
}

inline CDataClanPersonalReward::CDataClanPersonalReward() : m_Emotions(0) {
    // unproven
}

inline MtAllocator* CDataClanPersonalReward::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::CDataClanPersonalReward::DTI);
}

inline void* CDataClanPersonalReward::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::CDataClanPersonalReward::DTI.::MtDTI::getID());
}

inline CDataClanServerParam::CDataClanServerParam() : m_unID(0), m_usLv(0), m_usMemberNum(0) {
    m_bIsSystemRestriction = false;
    m_bIsClanBaseRelease = false;
    m_bCanClanBaseRelease = false;
    m_unTotalClanPoint = 0;
    m_unMoneyClanPoint = 0;
    m_unNextClanPoint = 0;
}

__attribute__((used)) inline const MtDTI& CDataClanServerParam::getDTI() const {
    // unproven
    return CDataClanServerParam::DTI;
}

inline void* CDataClanServerParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanServerParam::DTI)->memAlloc(sz, align, ::CDataClanServerParam::DTI.getID());
}

__attribute__((used)) inline const MtDTI& CDataClanUserParam::getDTI() const {
    // unproven
    return CDataClanUserParam::DTI;
}

inline void* CDataAreaClanParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataAreaClanParam::DTI)->memAlloc(sz, align, ::CDataAreaClanParam::DTI.::MtDTI::getID());
}

inline void CDataAreaClanParam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataAreaClanParam::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataBattleResultInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataBattleResultInfo::DTI);
}

inline void* CDataBattleResultInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataBattleResultInfo::DTI)->memAlloc(sz, align, ::CDataBattleResultInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanConciergeInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanConciergeInfo::DTI);
}

inline void* CDataClanConciergeInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanConciergeInfo::DTI)->memAlloc(sz, align, ::CDataClanConciergeInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanConciergeNpc::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanConciergeNpc::DTI);
}

inline void* CDataClanCreateCondition::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanCreateCondition::DTI)->memAlloc(sz, align, ::CDataClanCreateCondition::DTI.::MtDTI::getID());
}

inline void CDataClanCreateCondition::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanCreateCondition::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataClanDungeonInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanDungeonInfo::DTI);
}

inline void* CDataClanDungeonInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanDungeonInfo::DTI)->memAlloc(sz, align, ::CDataClanDungeonInfo::DTI.::MtDTI::getID());
}

inline void* CDataClanEmblemInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanEmblemInfo::DTI)->memAlloc(sz, align, ::CDataClanEmblemInfo::DTI.::MtDTI::getID());
}

inline void CDataClanEmblemInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanEmblemInfo::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataClanFunctionInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanFunctionInfo::DTI);
}

inline void* CDataClanFunctionInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanFunctionInfo::DTI)->memAlloc(sz, align, ::CDataClanFunctionInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanHistoryElement::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanHistoryElement::DTI);
}

inline MtAllocator* CDataClanJoinRequest::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanJoinRequest::DTI);
}

inline MtAllocator* CDataClanMemberInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanMemberInfo::DTI);
}

inline void* CDataClanMissionTask::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanMissionTask::DTI)->memAlloc(sz, align, ::CDataClanMissionTask::DTI.::MtDTI::getID());
}

inline void CDataClanMissionTask::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanMissionTask::DTI)->memFree(p_addr);
}

inline void CDataClanNoticePackage::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanNoticePackage::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataClanParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanParam::DTI);
}

inline void* CDataClanParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanParam::DTI)->memAlloc(sz, align, ::CDataClanParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanPartnerPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanPartnerPawnInfo::DTI);
}

inline void* CDataClanPartnerPawnInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanPartnerPawnInfo::DTI)->memAlloc(sz, align, ::CDataClanPartnerPawnInfo::DTI.::MtDTI::getID());
}

inline void CDataClanPersonalReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanPersonalReward::DTI)->memFree(p_addr);
}

inline void* CDataClanPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanPoint::DTI)->memAlloc(sz, align, ::CDataClanPoint::DTI.::MtDTI::getID());
}

inline void CDataClanPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanPoint::DTI)->memFree(p_addr);
}

inline void* CDataClanRewardItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanRewardItem::DTI)->memAlloc(sz, align, ::CDataClanRewardItem::DTI.::MtDTI::getID());
}

inline void CDataClanRewardItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataClanRewardItem::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataClanScoutEntryInviteInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanScoutEntryInviteInfo::DTI);
}

inline CDataClanScoutEntryInviteInfo::CDataClanScoutEntryInviteInfo() : m_unID(0u), m_unClanID(0u) {
    this->m_llCreated = 0;
    this->m_BaseInfo.m_wstrClanName.value = nullptr;
    this->m_BaseInfo.m_CharacterName.m_wstrLastName.value = nullptr;
    this->m_BaseInfo.m_CharacterName.m_wstrFirstName.value = nullptr;
}

inline MtAllocator* CDataClanScoutEntryParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanScoutEntryParam::DTI);
}

inline void* CDataClanScoutEntryParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanScoutEntryParam::DTI)->memAlloc(sz, align, ::CDataClanScoutEntryParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanScoutEntrySearchResult::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanScoutEntrySearchResult::DTI);
}

inline MtAllocator* CDataClanSearchParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanSearchParam::DTI);
}

inline void* CDataClanSearchParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanSearchParam::DTI)->memAlloc(sz, align, ::CDataClanSearchParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanSearchResult::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanSearchResult::DTI);
}

inline CDataClanSearchResult::CDataClanSearchResult() : m_unClanID(0u), m_ucEmblemMarkType(static_cast<u8>(0)), m_ucEmblemBaseType(static_cast<u8>(0)), m_ucEmblemBaseMainColor(static_cast<u8>(0)), m_ucEmblemBaseSubColor(static_cast<u8>(0)), m_unMasterCharacterID(0u), m_usLv(static_cast<u16>(0)), m_usMemberNum(static_cast<u16>(0)), m_unMotto(0u) {
    this->m_llCreated = 0;
    this->m_MasterCharacterName.m_wstrLastName.value = nullptr;
    this->m_MasterCharacterName.m_wstrFirstName.value = nullptr;
}

inline MtAllocator* CDataClanServerParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanServerParam::DTI);
}

inline MtAllocator* CDataClanShopBuffInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopBuffInfo::DTI);
}

inline MtAllocator* CDataClanShopBuffItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopBuffItem::DTI);
}

inline MtAllocator* CDataClanShopConciergeItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopConciergeItem::DTI);
}

inline MtAllocator* CDataClanShopFunctionInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopFunctionInfo::DTI);
}

inline MtAllocator* CDataClanShopFunctionItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopFunctionItem::DTI);
}

inline MtAllocator* CDataClanShopInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopInfo::DTI);
}

inline void* CDataClanShopInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopInfo::DTI)->memAlloc(sz, align, ::CDataClanShopInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanShopLineupName::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanShopLineupName::DTI);
}

inline MtAllocator* CDataClanUserParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanUserParam::DTI);
}

inline void* CDataClanUserParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataClanUserParam::DTI)->memAlloc(sz, align, ::CDataClanUserParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataClanValueInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataClanValueInfo::DTI);
}

inline void* CDataDBClanPoint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataDBClanPoint::DTI)->memAlloc(sz, align, ::CDataDBClanPoint::DTI.::MtDTI::getID());
}

inline void CDataDBClanPoint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::CDataDBClanPoint::DTI)->memFree(p_addr);
}

inline MtAllocator* CDataPawnExpeditionClanSallySpotInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnExpeditionClanSallySpotInfo::DTI);
}

inline MtAllocator* CDataPawnExpeditionInformation::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnExpeditionInformation::DTI);
}

inline void* CDataPawnExpeditionInformation::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnExpeditionInformation::DTI)->memAlloc(sz, align, ::CDataPawnExpeditionInformation::DTI.::MtDTI::getID());
}

template <> inline int nPacket::Read<CDataClanMemberInfo>(CPacket& packet, CDataClanMemberInfo& d) {
    if (::nPacket::Read(packet, d.m_unRank) != 0) {
        if (::nPacket::Read(packet, d.m_llCreated) != 0) {
            if (::nPacket::Read(packet, d.m_llLastLoginTime) != 0) {
                if (::nPacket::Read(packet, d.m_llLeaveTime) != 0) {
                    if (::nPacket::Read(packet, d.m_unPermission) != 0) {
                        return ::nPacket::Read(packet, d.m_CharacterListElement) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataClanUserParam>(CPacket& packet, const CDataClanUserParam& d) {
    if (::nPacket::Write(packet, d.m_wstrName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrShortName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEmblemMarkType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEmblemBaseType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEmblemBaseMainColor) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucEmblemBaseSubColor) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMotto) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveDays) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveTime) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCharacteristic) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bIsPublish) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrComment) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrBoardMessage) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_llCreated) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataClanUserParam>(CPacket& packet, CDataClanUserParam& d) {
    if (::nPacket::Read(packet, d.m_wstrName) != 0) {
        if (::nPacket::Read(packet, d.m_wstrShortName) != 0) {
            if (::nPacket::Read(packet, d.m_ucEmblemMarkType) != 0) {
                if (::nPacket::Read(packet, d.m_ucEmblemBaseType) != 0) {
                    if (::nPacket::Read(packet, d.m_ucEmblemBaseMainColor) != 0) {
                        if (::nPacket::Read(packet, d.m_ucEmblemBaseSubColor) != 0) {
                            if (::nPacket::Read(packet, d.m_unMotto) != 0) {
                                if (::nPacket::Read(packet, d.m_unActiveDays) != 0) {
                                    if (::nPacket::Read(packet, d.m_unActiveTime) != 0) {
                                        if (::nPacket::Read(packet, d.m_unCharacteristic) != 0) {
                                            if (::nPacket::Read(packet, d.m_bIsPublish) != 0) {
                                                if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                                    if (::nPacket::Read(packet, d.m_wstrBoardMessage) != 0) {
                                                        return ::nPacket::Read(packet, d.m_llCreated) != 0;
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

template <>
inline int nPacket::Read<CDataClanServerParam>(CPacket& packet, CDataClanServerParam& d) {
    if (::nPacket::Read(packet, d.m_unID) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usLv) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_usMemberNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_MasterInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsSystemRestriction) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bIsClanBaseRelease) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bCanClanBaseRelease) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unTotalClanPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMoneyClanPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unNextClanPoint) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Write<CDataClanSearchParam>(CPacket& packet, const CDataClanSearchParam& d) {
    if (::nPacket::Write(packet, d.m_ucNameSearchType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usLv) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMemberNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMotto) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveDays) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveTime) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCharacteristic) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataClanSearchResult>(CPacket& packet, CDataClanSearchResult& d) {
    if (::nPacket::Read(packet, d.m_unClanID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_usLv) != 0) {
                if (::nPacket::Read(packet, d.m_usMemberNum) != 0) {
                    if (::nPacket::Read(packet, d.m_unMotto) != 0) {
                        if (::nPacket::Read(packet, d.m_ucEmblemMarkType) != 0) {
                            if (::nPacket::Read(packet, d.m_ucEmblemBaseType) != 0) {
                                if (::nPacket::Read(packet, d.m_ucEmblemBaseMainColor) != 0) {
                                    if (::nPacket::Read(packet, d.m_ucEmblemBaseSubColor) != 0) {
                                        if (::nPacket::Read(packet, d.m_unMasterCharacterID) != 0) {
                                            if (::nPacket::Read(packet, d.m_MasterCharacterName.m_wstrFirstName) != 0) {
                                                if (::nPacket::Read(packet, d.m_MasterCharacterName.m_wstrLastName) != 0) {
                                                    return ::nPacket::Read(packet, d.m_llCreated) != 0;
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

template <>
inline int nPacket::Read<CDataClanJoinRequest>(CPacket& packet, CDataClanJoinRequest& d) {
    if (::nPacket::Read(packet, d.m_unClanID) != 0) {
        if (::nPacket::Read(packet, d.m_wstrClanName) != 0) {
            if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_unCharacterID) != 0) {
                if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                    if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                        if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_wstrClanName) != 0) {
                            return ::nPacket::Read(packet, d.m_llCreated) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataClanScoutEntryParam>(CPacket& packet, const CDataClanScoutEntryParam& d) {
    if (::nPacket::Write(packet, d.m_usLv) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_usMemberNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMotto) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveDays) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unActiveTime) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCharacteristic) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrComment) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataClanScoutEntrySearchResult>(CPacket& packet, CDataClanScoutEntrySearchResult& d) {
    if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_unCharacterID) != 0) {
        if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                if (::nPacket::Read(packet, d.m_CommunityCharacterBaseInfo.m_wstrClanName) != 0) {
                    return ::nPacket::Read(packet, d.m_wstrComment) != 0;
                }
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataClanScoutEntryInviteInfo>(CPacket& packet, CDataClanScoutEntryInviteInfo& d) {
    if (::nPacket::Read(packet, d.m_unID) != 0) {
        if (::nPacket::Read(packet, d.m_unClanID) != 0) {
            if (::nPacket::Read(packet, d.m_wstrClanName) != 0) {
                if (::nPacket::Read(packet, d.m_BaseInfo.m_unCharacterID) != 0) {
                    if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                        if (::nPacket::Read(packet, d.m_BaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                            if (::nPacket::Read(packet, d.m_BaseInfo.m_wstrClanName) != 0) {
                                return ::nPacket::Read(packet, d.m_llCreated) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanConciergeNpc>(CPacket& packet, CDataClanConciergeNpc& d) {
    if (::nPacket::Read(packet, d.m_unNpcId) != 0) {
        if (::nPacket::Read(packet, d.m_unPrice) != 0) {
            if (::nPacket::Read(packet, d.m_bIsInit) != 0) {
                return ::nPacket::Read(packet, d.m_unSortId) != 0;
            }
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataClanHistoryElement>(CPacket& packet, CDataClanHistoryElement& d) {
    if (::nPacket::Read(packet, d.m_llDate) != 0) {
        if (::nPacket::Read(packet, d.m_ucType) != 0) {
            if (::nPacket::Read(packet, d.m_CharacterName.m_wstrFirstName) != 0) {
                if (::nPacket::Read(packet, d.m_CharacterName.m_wstrLastName) != 0) {
                    if (::nPacket::Read(packet, d.m_unValue1) != 0) {
                        if (::nPacket::Read(packet, d.m_unValue2) != 0) {
                            if (::nPacket::Read(packet, d.m_unValue3) != 0) {
                                return ::nPacket::Read(packet, d.m_wstrFreeText) != 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanShopFunctionInfo>(CPacket& packet, CDataClanShopFunctionInfo& d) {
    if (::nPacket::Read(packet, d.m_unFunctionID) != 0) {
        return ::nPacket::Read(packet, d.m_ucFunctionType) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataClanShopFunctionItem>(CPacket& packet, CDataClanShopFunctionItem& d) {
    if (::nPacket::Read(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Read(packet, d.m_unRequireClanPoint) != 0) {
            if (::nPacket::Read(packet, d.m_ucRequiredLevel) != 0) {
                if (::nPacket::Read(packet, d.m_unIconID) != 0) {
                    if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                        if (::nPacket::Read(packet, d.m_FunctionInfo) != 0) {
                            return ::nPacket::Read(packet, d.m_RequireLineupId) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanShopBuffInfo>(CPacket& packet, CDataClanShopBuffInfo& d) {
    if (::nPacket::Read(packet, d.m_unBuffID) != 0) {
        return ::nPacket::Read(packet, d.m_ucBuffType) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataClanShopBuffItem>(CPacket& packet, CDataClanShopBuffItem& d) {
    if (::nPacket::Read(packet, d.m_unLineupId) != 0) {
        if (::nPacket::Read(packet, d.m_unRequireClanPoint) != 0) {
            if (::nPacket::Read(packet, d.m_ucRequiredLevel) != 0) {
                if (::nPacket::Read(packet, d.m_unIconID) != 0) {
                    if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                        if (::nPacket::Read(packet, d.m_BuffInfo) != 0) {
                            return ::nPacket::Read(packet, d.m_RequireLineupId) != 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanShopConciergeItem>(CPacket& packet, CDataClanShopConciergeItem& d) {
    if (::nPacket::Read(packet, d.m_unNpcId) != 0) {
        return ::nPacket::Read(packet, d.m_unRequireClanPoint) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanValueInfo>(CPacket& packet, CDataClanValueInfo& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        return ::nPacket::Read(packet, d.m_unValue) != 0;
    }
    return 0;
}

template <> inline int nPacket::Read<CDataPawnExpeditionClanSallySpotInfo>(CPacket& packet, CDataPawnExpeditionClanSallySpotInfo& d) {
    if (::nPacket::Read(packet, d.m_unAreaID) != 0) {
        if (::nPacket::Read(packet, d.m_unSpotID) != 0) {
            return ::nPacket::Read(packet, d.m_unSallyNum) != 0;
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataClanShopLineupName>(CPacket& packet, CDataClanShopLineupName& d) {
    if (::nPacket::Read(packet, d.m_unLineupID) != 0) {
        return ::nPacket::Read(packet, d.m_wstrName) != 0;
    }
    return 0;
}
