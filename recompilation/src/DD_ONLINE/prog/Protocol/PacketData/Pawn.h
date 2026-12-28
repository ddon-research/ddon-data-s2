#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "CharacterCommon.h"
#include "CharacterEdit.h"
#include "Community.h"
#include "Item.h"
#include "../../../../MT/MtCollection.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtString.h"
#include "../../cPacket.h"

// Forward declarations
class CDataArisenProfile;
class CDataCharacterEquipData;
class CDataCharacterJobData;
class CDataCommunityCharacterBaseInfo;
class CDataContextAcquirementData;
class CDataContextNormalSkillData;
class CDataEditInfo;
class CDataEquipJobItem;
class CDataOrbGainExtendParam;
class MtAllocator;
class MtDTI;
class MtObject;
class MtString;

// Declarations
class CDataFreeRentalPawnList;
class CDataLostPawnList;
class CDataNoraPawnInfo;
class CDataPartnerPawnData;
class CDataPartnerPawnReward;
class CDataPartnerPawnRewardParam;
class CDataPawnCraftData;
class CDataPawnCraftSkill;
class CDataPawnFeedback;
class CDataPawnHistory;
class CDataPawnHp;
class CDataPawnInfo;
class CDataPawnList;
class CDataPawnListData;
class CDataPawnName;
class CDataPawnProfile;
class CDataPawnReaction;
class CDataPawnTotalScore;
class CDataRegisterdPawnList;
class CDataRentedPawnList;
class CDataUnlockPawnTalk;

// Type aliases from DWARF
using CArisenProfile = CDataArisenProfile;
using CCommunityCharacterBaseInfo = CDataCommunityCharacterBaseInfo;
using CEditInfo = CDataEditInfo;
using COrbGainExtendParam = CDataOrbGainExtendParam;
using CPartnerPawnRewardParam = CDataPartnerPawnRewardParam;
using CPawnCraftData = CDataPawnCraftData;
using CPawnFeedback = CDataPawnFeedback;
using CPawnListData = CDataPawnListData;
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

class CDataFreeRentalPawnList : public CPacketDataBase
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
    explicit CDataFreeRentalPawnList();
    explicit CDataFreeRentalPawnList(u32, const char*, u32, u32, u32, u64);
public:
    u32 m_unPawnId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u32 m_unFrameIconId;  // offset: 0x18
    u32 m_unBackIconId;  // offset: 0x1c
    u32 m_unLineupId;  // offset: 0x20
    u64 m_ullExpireDateTime;  // offset: 0x28
    static MyDTI DTI;
};

class CDataNoraPawnInfo : public CPacketDataBase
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
    explicit CDataNoraPawnInfo();
    explicit CDataNoraPawnInfo(u32, const char*, const CEditInfo&, u8, const MtTypedArray<CDataCharacterEquipData>&);
public:
    u32 m_unVersion;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    CEditInfo m_EditInfo;  // offset: 0x18
    u8 m_ucJob;  // offset: 0xa0
    MtTypedArray<CDataCharacterEquipData> m_CharacterEquipDataList;  // offset: 0xa8
    static MyDTI DTI;
};

class CDataPartnerPawnData : public CPacketDataBase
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
    explicit CDataPartnerPawnData();
    explicit CDataPartnerPawnData(u32, u32, u8);
public:
    u32 m_unPawnId;  // offset: 0x8
    u32 m_unLikability;  // offset: 0xc
    u8 m_ucPersonality;  // offset: 0x10
    static MyDTI DTI;
};

class CDataPartnerPawnRewardParam : public CPacketDataBase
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
    explicit CDataPartnerPawnRewardParam();
    explicit CDataPartnerPawnRewardParam(u32, u32);
public:
    u32 m_unParamTypeId;  // offset: 0x8
    u32 m_unUID;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPawnCraftSkill : public CPacketDataBase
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
    explicit CDataPawnCraftSkill();
    explicit CDataPawnCraftSkill(u8 in_Type, u32 in_Level);
public:
    u8 m_ucType;  // offset: 0x8
    u32 m_unLevel;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPawnFeedback : public CPacketDataBase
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
    explicit CDataPawnFeedback();
    explicit CDataPawnFeedback(u8 in_Type, u8 in_Value, u8 in_CommentNo);
public:
    u8 m_ucType;  // offset: 0x8
    u8 m_ucValue;  // offset: 0x9
    u8 m_ucCommentNo;  // offset: 0xa
    static MyDTI DTI;
};

class CDataPawnHistory : public CPacketDataBase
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
    explicit CDataPawnHistory();
    explicit CDataPawnHistory(u32, const CCommunityCharacterBaseInfo&, u64, u64, u8, u8, u32, const CPawnFeedback&);
public:
    u32 m_unPawnID;  // offset: 0x8
    CCommunityCharacterBaseInfo m_DebtorBaseInfo;  // offset: 0x10
    u64 m_ullReturnDate;  // offset: 0x40
    u64 m_ullAdventureTime;  // offset: 0x48
    u8 m_ucAdventureCount;  // offset: 0x50
    u8 m_ucCraftCount;  // offset: 0x51
    u32 m_unKillEnemyNum;  // offset: 0x54
    CPawnFeedback m_PawnFeedback;  // offset: 0x58
    static MyDTI DTI;
};

class CDataPawnHp : public CPacketDataBase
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
    explicit CDataPawnHp();
    explicit CDataPawnHp(u32 in_PawnId, u32 in_Hp);
public:
    u32 m_unPawnId;  // offset: 0x8
    u32 m_unHp;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPawnListData : public CPacketDataBase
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
    explicit CDataPawnListData();
    explicit CDataPawnListData(u8, u32, u32, const MtTypedArray<CDataPawnCraftSkill>&, u32, u64);
public:
    u8 m_ucJob;  // offset: 0x8
    u32 m_unLevel;  // offset: 0xc
    u32 m_unCraftRank;  // offset: 0x10
    MtTypedArray<CDataPawnCraftSkill> m_PawnCraftSkillList;  // offset: 0x18
    u32 m_unCommentSize;  // offset: 0x38
    u64 m_ullLatestReturnDate;  // offset: 0x40
    static MyDTI DTI;
};

class CDataPawnName : public CPacketDataBase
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
    explicit CDataPawnName();
    explicit CDataPawnName(const char*);
public:
    MtString m_wstrName;  // offset: 0x8
    static MyDTI DTI;
};

class CDataPawnProfile : public CPacketDataBase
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
    explicit CDataPawnProfile();
    explicit CDataPawnProfile(const CCommunityCharacterBaseInfo&, const CArisenProfile&, const char*, u32);
public:
    CCommunityCharacterBaseInfo m_OwnerBaseInfo;  // offset: 0x8
    CArisenProfile m_ProfileInfo;  // offset: 0x38
    MtString m_wstrComment;  // offset: 0x60
    u32 m_unRentalCost;  // offset: 0x68
    static MyDTI DTI;
};

class CDataPawnReaction : public CPacketDataBase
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
    explicit CDataPawnReaction();
    explicit CDataPawnReaction(u8, u32);
public:
    u8 m_ucReactionType;  // offset: 0x8
    u32 m_unMotionNo;  // offset: 0xc
    static MyDTI DTI;
};

class CDataPawnTotalScore : public CPacketDataBase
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
    explicit CDataPawnTotalScore();
    explicit CDataPawnTotalScore(u32, u32, u32, const MtTypedArray<CDataPawnFeedback>&);
public:
    u32 m_unRentalCount;  // offset: 0x8
    u32 m_unBattleCount;  // offset: 0xc
    u32 m_unCraftCount;  // offset: 0x10
    MtTypedArray<CDataPawnFeedback> m_AveragePawnFeedbackList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataRegisterdPawnList : public CPacketDataBase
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
    explicit CDataRegisterdPawnList();
    explicit CDataRegisterdPawnList(s32, const char*, u8, u32, u64, const CPawnListData&);
public:
    s32 m_nPawnId;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    u8 m_ucSex;  // offset: 0x18
    u32 m_unRentalCost;  // offset: 0x1c
    u64 m_ullUpdated;  // offset: 0x20
    CPawnListData m_PawnListData;  // offset: 0x28
    static MyDTI DTI;
};

class CDataRentedPawnList : public CPacketDataBase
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
    explicit CDataRentedPawnList();
    explicit CDataRentedPawnList(s32, u32, const char*, u8, u8, u8, u8, const CPawnListData&, u8);
public:
    s32 m_nPawnId;  // offset: 0x8
    u32 m_unSlotNo;  // offset: 0xc
    MtString m_wstrName;  // offset: 0x10
    u8 m_ucSex;  // offset: 0x18
    u8 m_ucPawnState;  // offset: 0x19
    u8 m_ucCraftCount;  // offset: 0x1a
    u8 m_ucAdventureCount;  // offset: 0x1b
    CPawnListData m_PawnListData;  // offset: 0x20
    u8 m_ucPawnType;  // offset: 0x68
    static MyDTI DTI;
};

class CDataUnlockPawnTalk : public CPacketDataBase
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
    explicit CDataUnlockPawnTalk();
    explicit CDataUnlockPawnTalk(u32, u8);
public:
    u32 m_unPawnTalkId;  // offset: 0x8
    u8 m_ucUnlockType;  // offset: 0xc
    static MyDTI DTI;
};

class CDataLostPawnList : public CPacketDataBase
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
    explicit CDataLostPawnList();
    explicit CDataLostPawnList(s32, u32, const char*, u8, u8, u8, u32, const CPawnListData&);
public:
    s32 m_nPawnId;  // offset: 0x8
    u32 m_unSlotNo;  // offset: 0xc
    MtString m_wstrName;  // offset: 0x10
    u8 m_ucSex;  // offset: 0x18
    u8 m_ucPawnState;  // offset: 0x19
    u8 m_ucShareRange;  // offset: 0x1a
    u32 m_unReviveCost;  // offset: 0x1c
    CPawnListData m_PawnListData;  // offset: 0x20
    static MyDTI DTI;
};

class CDataPartnerPawnReward : public CPacketDataBase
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
    explicit CDataPartnerPawnReward();
    explicit CDataPartnerPawnReward(u8, const CPartnerPawnRewardParam&);
public:
    u8 m_ucType;  // offset: 0x8
    CPartnerPawnRewardParam m_Value;  // offset: 0x10
    static MyDTI DTI;
};

class CDataPawnCraftData : public CPacketDataBase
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
    explicit CDataPawnCraftData();
    explicit CDataPawnCraftData(u32, u32, u32, u32, const MtTypedArray<CDataPawnCraftSkill>&);
public:
    u32 m_unCraftExp;  // offset: 0x8
    u32 m_unCraftRank;  // offset: 0xc
    u32 m_unCraftRankLimit;  // offset: 0x10
    u32 m_unCraftPoint;  // offset: 0x14
    MtTypedArray<CDataPawnCraftSkill> m_PawnCraftSkillList;  // offset: 0x18
    static MyDTI DTI;
};

class CDataPawnInfo : public CPacketDataBase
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
    explicit CDataPawnInfo();
    explicit CDataPawnInfo(u32, const char*, const CEditInfo&, u8, u32, u32, u8, const MtTypedArray<CDataCharacterJobData>&, const MtTypedArray<CDataCharacterEquipData>&, const MtTypedArray<CDataCharacterEquipData>&, const MtTypedArray<CDataEquipJobItem>&, u8, const CPawnCraftData&, const MtTypedArray<CDataPawnReaction>&, b8, b8, u8, u8, u8, u8, const MtTypedArray<CDataContextNormalSkillData>&, const MtTypedArray<CDataContextAcquirementData>&, const MtTypedArray<CDataContextAcquirementData>&, u32, const COrbGainExtendParam&, u8, u8, u32);
public:
    u32 m_unVersion;  // offset: 0x8
    MtString m_wstrName;  // offset: 0x10
    CEditInfo m_EditInfo;  // offset: 0x18
    u8 m_ucState;  // offset: 0xa0
    u32 m_unMaxHp;  // offset: 0xa4
    u32 m_unMaxStamina;  // offset: 0xa8
    u8 m_ucJob;  // offset: 0xac
    MtTypedArray<CDataCharacterJobData> m_CharacterJobDataList;  // offset: 0xb0
    MtTypedArray<CDataCharacterEquipData> m_CharacterEquipDataList;  // offset: 0xd0
    MtTypedArray<CDataCharacterEquipData> m_CharacterEquipViewDataList;  // offset: 0xf0
    MtTypedArray<CDataEquipJobItem> m_CharacterEquipJobItemList;  // offset: 0x110
    u8 m_ucJewelrySlotNum;  // offset: 0x130
    CPawnCraftData m_CraftData;  // offset: 0x138
    MtTypedArray<CDataPawnReaction> m_PawnReactionList;  // offset: 0x170
    b8 m_bHideEquipHead;  // offset: 0x190
    b8 m_bHideEquipLantern;  // offset: 0x191
    u8 m_ucAdventureCount;  // offset: 0x192
    u8 m_ucCraftCount;  // offset: 0x193
    u8 m_ucMaxAdventureCount;  // offset: 0x194
    u8 m_ucMaxCraftCount;  // offset: 0x195
    MtTypedArray<CDataContextNormalSkillData> m_ContextNormalSkillList;  // offset: 0x198
    MtTypedArray<CDataContextAcquirementData> m_ContextSkillList;  // offset: 0x1b8
    MtTypedArray<CDataContextAcquirementData> m_ContextAbilityList;  // offset: 0x1d8
    u32 m_unAbilityCostMax;  // offset: 0x1f8
    COrbGainExtendParam m_ExtendParam;  // offset: 0x200
    u8 m_ucPawnType;  // offset: 0x228
    u8 m_ucShareRange;  // offset: 0x229
    u32 m_unLikability;  // offset: 0x22c
    static MyDTI DTI;
};

class CDataPawnList : public CPacketDataBase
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
    explicit CDataPawnList();
    explicit CDataPawnList(s32, u32, const char*, u8, u8, u8, const CPawnListData&);
public:
    s32 m_nPawnId;  // offset: 0x8
    u32 m_unSlotNo;  // offset: 0xc
    MtString m_wstrName;  // offset: 0x10
    u8 m_ucSex;  // offset: 0x18
    u8 m_ucPawnState;  // offset: 0x19
    u8 m_ucShareRange;  // offset: 0x1a
    CPawnListData m_PawnListData;  // offset: 0x20
    static MyDTI DTI;
};

inline void* CDataFreeRentalPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataFreeRentalPawnList::CDataFreeRentalPawnList() {
    this->m_unPawnId = 0;
    this->m_ullExpireDateTime = 0;
    this->m_unLineupId = 0;
    this->m_unFrameIconId = 0;
    this->m_unBackIconId = 0;
}

inline void* CDataLostPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataNoraPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataNoraPawnInfo::CDataNoraPawnInfo() : m_unVersion(0u), m_ucJob(static_cast<u8>(0)) {
}

inline void* CDataPartnerPawnData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartnerPawnData::CDataPartnerPawnData() {
    this->m_unPawnId = 0;
    this->m_unLikability = 0;
    this->m_ucPersonality = 0;
}

inline void* CDataPartnerPawnReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartnerPawnReward::CDataPartnerPawnReward() : m_ucType(static_cast<u8>(0)) {
}

inline void* CDataPartnerPawnRewardParam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPartnerPawnRewardParam::CDataPartnerPawnRewardParam() {
    this->m_unParamTypeId = 0;
    this->m_unUID = 0;
}

inline void* CDataPawnCraftData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnCraftData::CDataPawnCraftData() : m_unCraftRankLimit(0u), m_unCraftPoint(0u), m_unCraftExp(0u), m_unCraftRank(0u) {
}

inline void* CDataPawnCraftSkill::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnCraftSkill::CDataPawnCraftSkill() {
    this->m_ucType = 0;
    this->m_unLevel = 0;
}

inline void* CDataPawnFeedback::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnFeedback::CDataPawnFeedback() {
    this->m_ucType = 0;
    this->m_ucValue = 0;
    this->m_ucCommentNo = 0;
}

inline void* CDataPawnHistory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnHistory::CDataPawnHistory() : m_unPawnID(0u), m_unKillEnemyNum(0u), m_ucAdventureCount(static_cast<u8>(0)), m_ucCraftCount(static_cast<u8>(0)), m_ullAdventureTime(0ul), m_ullReturnDate(0ul) {
}

inline void* CDataPawnHp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnHp::CDataPawnHp() {
    this->m_unPawnId = 0;
    this->m_unHp = 0;
}

inline void* CDataPawnInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataPawnListData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnListData::CDataPawnListData() : m_ucJob(static_cast<u8>(0)), m_unLevel(0u), m_unCraftRank(0u) {
    this->m_unCommentSize = 0;
    this->m_ullLatestReturnDate = 0;
}

inline void* CDataPawnName::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnName::CDataPawnName() {
}

inline void* CDataPawnProfile::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataPawnReaction::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnReaction::CDataPawnReaction() {
    this->m_ucReactionType = 0;
    this->m_unMotionNo = 0;
}

inline void* CDataPawnTotalScore::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataPawnTotalScore::CDataPawnTotalScore() : m_unRentalCount(0u), m_unBattleCount(0u), m_unCraftCount(0u) {
}

inline void* CDataRegisterdPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataRegisterdPawnList::CDataRegisterdPawnList() : m_nPawnId(0), m_ucSex(static_cast<u8>(0)), m_unRentalCost(0u), m_ullUpdated(0ul) {
}

inline void* CDataRentedPawnList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* CDataUnlockPawnTalk::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline CDataUnlockPawnTalk::CDataUnlockPawnTalk() {
    this->m_unPawnTalkId = 0;
    this->m_ucUnlockType = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtMemoryAllocator.h"

inline CDataLostPawnList::CDataLostPawnList() : m_nPawnId(0), m_unSlotNo(0), m_ucSex(0), m_ucPawnState(0), m_ucShareRange(0), m_unReviveCost(0) {
}

inline CDataPawnCraftSkill::CDataPawnCraftSkill(u8 in_Type, u32 in_Level) {
    m_ucType = in_Type;
    m_unLevel = in_Level;
}

inline CDataPawnFeedback::CDataPawnFeedback(u8 in_Type, u8 in_Value, u8 in_CommentNo) : m_ucType(in_Type), m_ucValue(in_Value), m_ucCommentNo(in_CommentNo) {
}

inline CDataPawnHp::CDataPawnHp(u32 in_PawnId, u32 in_Hp) {
    m_unPawnId = in_PawnId;
    m_unHp = in_Hp;
}

inline CDataPawnInfo::CDataPawnInfo() : m_unVersion(0), m_ucState(0), m_unMaxHp(0), m_unMaxStamina(0), m_ucJob(0), m_ucJewelrySlotNum(0), m_bHideEquipHead(false), m_bHideEquipLantern(false), m_ucAdventureCount(0), m_ucCraftCount(0), m_ucMaxAdventureCount(0), m_ucMaxCraftCount(0), m_unAbilityCostMax(0), m_ucPawnType(0), m_ucShareRange(0), m_unLikability(0) {
}

inline void* CDataPawnInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnInfo::DTI)->memAlloc(sz, align, ::CDataPawnInfo::DTI.::MtDTI::getID());
}

inline CDataPawnList::CDataPawnList() : m_nPawnId(0), m_unSlotNo(0), m_ucSex(0), m_ucPawnState(0), m_ucShareRange(0) {
}

inline CDataPawnProfile::CDataPawnProfile() : m_unRentalCost(0) {
}

inline CDataRentedPawnList::CDataRentedPawnList() : m_nPawnId(0), m_unSlotNo(0), m_ucSex(0), m_ucPawnState(0), m_ucCraftCount(0), m_ucAdventureCount(0), m_ucPawnType(0) {
}

inline MtAllocator* CDataFreeRentalPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataFreeRentalPawnList::DTI);
}

inline MtAllocator* CDataLostPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataLostPawnList::DTI);
}

inline MtAllocator* CDataNoraPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataNoraPawnInfo::DTI);
}

inline void* CDataNoraPawnInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataNoraPawnInfo::DTI)->memAlloc(sz, align, ::CDataNoraPawnInfo::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPartnerPawnData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartnerPawnData::DTI);
}

inline void* CDataPartnerPawnData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartnerPawnData::DTI)->memAlloc(sz, align, ::CDataPartnerPawnData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPartnerPawnReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartnerPawnReward::DTI);
}

inline MtAllocator* CDataPartnerPawnRewardParam::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPartnerPawnRewardParam::DTI);
}

inline void* CDataPartnerPawnRewardParam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPartnerPawnRewardParam::DTI)->memAlloc(sz, align, ::CDataPartnerPawnRewardParam::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnCraftData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnCraftData::DTI);
}

inline void* CDataPawnCraftData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnCraftData::DTI)->memAlloc(sz, align, ::CDataPawnCraftData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnCraftSkill::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnCraftSkill::DTI);
}

inline MtAllocator* CDataPawnFeedback::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnFeedback::DTI);
}

inline MtAllocator* CDataPawnHistory::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnHistory::DTI);
}

inline MtAllocator* CDataPawnHp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnHp::DTI);
}

inline MtAllocator* CDataPawnInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnInfo::DTI);
}

inline MtAllocator* CDataPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnList::DTI);
}

inline MtAllocator* CDataPawnListData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnListData::DTI);
}

inline void* CDataPawnListData::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnListData::DTI)->memAlloc(sz, align, ::CDataPawnListData::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnName::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnName::DTI);
}

inline void* CDataPawnName::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnName::DTI)->memAlloc(sz, align, ::CDataPawnName::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnProfile::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnProfile::DTI);
}

inline void* CDataPawnProfile::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnProfile::DTI)->memAlloc(sz, align, ::CDataPawnProfile::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataPawnReaction::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnReaction::DTI);
}

inline MtAllocator* CDataPawnTotalScore::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnTotalScore::DTI);
}

inline void* CDataPawnTotalScore::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::CDataPawnTotalScore::DTI)->memAlloc(sz, align, ::CDataPawnTotalScore::DTI.::MtDTI::getID());
}

inline MtAllocator* CDataRegisterdPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRegisterdPawnList::DTI);
}

inline MtAllocator* CDataRentedPawnList::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataRentedPawnList::DTI);
}

inline MtAllocator* CDataUnlockPawnTalk::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::CDataUnlockPawnTalk::DTI);
}

template <> inline int nPacket::Write<CDataPawnReaction>(CPacket& packet, const MtTypedArray<CDataPawnReaction>& mtar);

template <> inline int nPacket::Write<CDataPawnCraftSkill>(CPacket& packet, const MtTypedArray<CDataPawnCraftSkill>& mtar);

template <> inline int nPacket::Write<CDataPawnCraftSkill>(CPacket& packet, const CDataPawnCraftSkill& d) {
    if (::nPacket::Write(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unLevel) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPawnCraftSkill>(CPacket& packet, CDataPawnCraftSkill& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        return ::nPacket::Read(packet, d.m_unLevel) != 0;
    }
    return 0;
}

template <>
inline int nPacket::Write<CDataPawnCraftData>(CPacket& packet, const CDataPawnCraftData& d) {
    if (::nPacket::Write(packet, d.m_unCraftExp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCraftRank) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCraftRankLimit) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unCraftPoint) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_PawnCraftSkillList) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPawnCraftData>(CPacket& packet, CDataPawnCraftData& d) {
    if (::nPacket::Read(packet, d.m_unCraftExp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCraftRank) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCraftRankLimit) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unCraftPoint) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_PawnCraftSkillList) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataPawnReaction>(CPacket& packet, const CDataPawnReaction& d) {
    if (::nPacket::Write(packet, d.m_ucReactionType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMotionNo) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPawnReaction>(CPacket& packet, CDataPawnReaction& d) {
    if (::nPacket::Read(packet, d.m_ucReactionType) != 0) {
        return ::nPacket::Read(packet, d.m_unMotionNo) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataPawnName>(CPacket& packet, const CDataPawnName& d) {
    if (::nPacket::Write(packet, d.m_wstrName) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Write<CDataPawnFeedback>(CPacket& packet, const CDataPawnFeedback& d) {
    if (::nPacket::Write(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucValue) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCommentNo) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPawnFeedback>(CPacket& packet, CDataPawnFeedback& d) {
    if (::nPacket::Read(packet, d.m_ucType) != 0) {
        if (::nPacket::Read(packet, d.m_ucValue) != 0) {
            return ::nPacket::Read(packet, d.m_ucCommentNo) != 0;
        }
    }
    return 0;
}

template <>
inline int nPacket::Read<CDataPawnHistory>(CPacket& packet, CDataPawnHistory& d) {
    if (::nPacket::Read(packet, d.m_unPawnID) != 0) {
        if (::nPacket::Read(packet, d.m_DebtorBaseInfo.m_unCharacterID) != 0) {
            if (::nPacket::Read(packet, d.m_DebtorBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
                if (::nPacket::Read(packet, d.m_DebtorBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                    if (::nPacket::Read(packet, d.m_DebtorBaseInfo.m_wstrClanName) != 0) {
                        if (::nPacket::Read(packet, d.m_ullReturnDate) != 0) {
                            if (::nPacket::Read(packet, d.m_ullAdventureTime) != 0) {
                                if (::nPacket::Read(packet, d.m_ucAdventureCount) != 0) {
                                    if (::nPacket::Read(packet, d.m_ucCraftCount) != 0) {
                                        if (::nPacket::Read(packet, d.m_unKillEnemyNum) != 0) {
                                            if (::nPacket::Read(packet, d.m_PawnFeedback.m_ucType) != 0) {
                                                if (::nPacket::Read(packet, d.m_PawnFeedback.m_ucValue) != 0) {
                                                    return !(::nPacket::Read(packet, d.m_PawnFeedback.m_ucCommentNo) == 0);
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
inline int nPacket::Write<CDataPawnInfo>(CPacket& packet, const CDataPawnInfo& d) {
    if (::nPacket::Write(packet, d.m_unVersion) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_wstrName) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_EditInfo) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucState) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMaxHp) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unMaxStamina) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterJobDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipViewDataList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CharacterEquipJobItemList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucJewelrySlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_CraftData) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_PawnReactionList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipHead) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_bHideEquipLantern) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucAdventureCount) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucCraftCount) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMaxAdventureCount) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucMaxCraftCount) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ContextNormalSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ContextSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ContextAbilityList) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unAbilityCostMax) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ExtendParam) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucPawnType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_ucShareRange) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unLikability) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <>
inline int nPacket::Read<CDataPawnInfo>(CPacket& packet, CDataPawnInfo& d) {
    if (::nPacket::Read(packet, d.m_unVersion) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_wstrName) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_EditInfo) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucState) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMaxHp) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unMaxStamina) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJob) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterJobDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipViewDataList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CharacterEquipJobItemList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucJewelrySlotNum) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_CraftData) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_PawnReactionList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipHead) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_bHideEquipLantern) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucAdventureCount) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucCraftCount) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMaxAdventureCount) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucMaxCraftCount) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextNormalSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextSkillList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ContextAbilityList) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unAbilityCostMax) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ExtendParam) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucPawnType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_ucShareRange) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unLikability) == 0) {
        return 0;
    }
    return 1;
}

template <>
inline int nPacket::Read<CDataPawnProfile>(CPacket& packet, CDataPawnProfile& d) {
    if (::nPacket::Read(packet, d.m_OwnerBaseInfo.m_unCharacterID) != 0) {
        if (::nPacket::Read(packet, d.m_OwnerBaseInfo.m_CharacterName.m_wstrFirstName) != 0) {
            if (::nPacket::Read(packet, d.m_OwnerBaseInfo.m_CharacterName.m_wstrLastName) != 0) {
                if (::nPacket::Read(packet, d.m_OwnerBaseInfo.m_wstrClanName) != 0) {
                    if (::nPacket::Read(packet, d.m_ProfileInfo.m_ucBackgroundID) != 0) {
                        if (::nPacket::Read(packet, d.m_ProfileInfo.m_Title.m_unUid) != 0) {
                            if (::nPacket::Read(packet, d.m_ProfileInfo.m_Title.m_unIndex) != 0) {
                                if (::nPacket::Read(packet, d.m_ProfileInfo.m_usMotionID) != 0) {
                                    if (::nPacket::Read(packet, d.m_ProfileInfo.m_unMotionFrameNo) != 0) {
                                        if (::nPacket::Read(packet, d.m_wstrComment) != 0) {
                                            return ::nPacket::Read(packet, d.m_unRentalCost) != 0;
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
inline int nPacket::Read<CDataPawnList>(CPacket& packet, CDataPawnList& d) {
    if (::nPacket::Read(packet, d.m_nPawnId) != 0) {
        if (::nPacket::Read(packet, d.m_unSlotNo) != 0) {
            if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                if (::nPacket::Read(packet, d.m_ucSex) != 0) {
                    if (::nPacket::Read(packet, d.m_ucPawnState) != 0) {
                        if (::nPacket::Read(packet, d.m_ucShareRange) != 0) {
                            if (::nPacket::Read(packet, d.m_PawnListData.m_ucJob) != 0) {
                                if (::nPacket::Read(packet, d.m_PawnListData.m_unLevel) != 0) {
                                    if (::nPacket::Read(packet, d.m_PawnListData.m_unCraftRank) != 0) {
                                        if (::nPacket::Read(packet, d.m_PawnListData.m_PawnCraftSkillList) != 0) {
                                            if (::nPacket::Read(packet, d.m_PawnListData.m_unCommentSize) != 0) {
                                                return !(::nPacket::Read(packet, d.m_PawnListData.m_ullLatestReturnDate) == 0);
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
inline int nPacket::Read<CDataRegisterdPawnList>(CPacket& packet, CDataRegisterdPawnList& d) {
    if (::nPacket::Read(packet, d.m_nPawnId) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_ucSex) != 0) {
                if (::nPacket::Read(packet, d.m_unRentalCost) != 0) {
                    if (::nPacket::Read(packet, d.m_ullUpdated) != 0) {
                        if (::nPacket::Read(packet, d.m_PawnListData.m_ucJob) != 0) {
                            if (::nPacket::Read(packet, d.m_PawnListData.m_unLevel) != 0) {
                                if (::nPacket::Read(packet, d.m_PawnListData.m_unCraftRank) != 0) {
                                    if (::nPacket::Read(packet, d.m_PawnListData.m_PawnCraftSkillList) != 0) {
                                        if (::nPacket::Read(packet, d.m_PawnListData.m_unCommentSize) != 0) {
                                            return !(::nPacket::Read(packet, d.m_PawnListData.m_ullLatestReturnDate) == 0);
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
inline int nPacket::Read<CDataRentedPawnList>(CPacket& packet, CDataRentedPawnList& d) {
    if (::nPacket::Read(packet, d.m_nPawnId) != 0) {
        if (::nPacket::Read(packet, d.m_unSlotNo) != 0) {
            if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                if (::nPacket::Read(packet, d.m_ucSex) != 0) {
                    if (::nPacket::Read(packet, d.m_ucPawnState) != 0) {
                        if (::nPacket::Read(packet, d.m_ucCraftCount) != 0) {
                            if (::nPacket::Read(packet, d.m_ucAdventureCount) != 0) {
                                if (::nPacket::Read(packet, d.m_PawnListData.m_ucJob) != 0) {
                                    if (::nPacket::Read(packet, d.m_PawnListData.m_unLevel) != 0) {
                                        if (::nPacket::Read(packet, d.m_PawnListData.m_unCraftRank) != 0) {
                                            if (::nPacket::Read(packet, d.m_PawnListData.m_PawnCraftSkillList) != 0) {
                                                if (::nPacket::Read(packet, d.m_PawnListData.m_unCommentSize) != 0) {
                                                    if (::nPacket::Read(packet, d.m_PawnListData.m_ullLatestReturnDate) != 0) {
                                                        return ::nPacket::Read(packet, d.m_ucPawnType) != 0;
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
inline int nPacket::Read<CDataLostPawnList>(CPacket& packet, CDataLostPawnList& d) {
    if (::nPacket::Read(packet, d.m_nPawnId) != 0) {
        if (::nPacket::Read(packet, d.m_unSlotNo) != 0) {
            if (::nPacket::Read(packet, d.m_wstrName) != 0) {
                if (::nPacket::Read(packet, d.m_ucSex) != 0) {
                    if (::nPacket::Read(packet, d.m_ucPawnState) != 0) {
                        if (::nPacket::Read(packet, d.m_ucShareRange) != 0) {
                            if (::nPacket::Read(packet, d.m_unReviveCost) != 0) {
                                if (::nPacket::Read(packet, d.m_PawnListData.m_ucJob) != 0) {
                                    if (::nPacket::Read(packet, d.m_PawnListData.m_unLevel) != 0) {
                                        if (::nPacket::Read(packet, d.m_PawnListData.m_unCraftRank) != 0) {
                                            if (::nPacket::Read(packet, d.m_PawnListData.m_PawnCraftSkillList) != 0) {
                                                if (::nPacket::Read(packet, d.m_PawnListData.m_unCommentSize) != 0) {
                                                    return !(::nPacket::Read(packet, d.m_PawnListData.m_ullLatestReturnDate) == 0);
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

template <> inline int nPacket::Read<CDataFreeRentalPawnList>(CPacket& packet, CDataFreeRentalPawnList& d) {
    if (::nPacket::Read(packet, d.m_unPawnId) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_unFrameIconId) != 0) {
                if (::nPacket::Read(packet, d.m_unBackIconId) != 0) {
                    if (::nPacket::Read(packet, d.m_unLineupId) != 0) {
                        return ::nPacket::Read(packet, d.m_ullExpireDateTime) != 0;
                    }
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Read<CDataNoraPawnInfo>(CPacket& packet, CDataNoraPawnInfo& d) {
    if (::nPacket::Read(packet, d.m_unVersion) != 0) {
        if (::nPacket::Read(packet, d.m_wstrName) != 0) {
            if (::nPacket::Read(packet, d.m_EditInfo) != 0) {
                if (::nPacket::Read(packet, d.m_ucJob) != 0) {
                    return ::nPacket::Read(packet, d.m_CharacterEquipDataList) != 0;
                }
            }
        }
    }
    return 0;
}

template <> inline int nPacket::Write<CDataPartnerPawnRewardParam>(CPacket& packet, const CDataPartnerPawnRewardParam& d) {
    if (::nPacket::Write(packet, d.m_unParamTypeId) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_unUID) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPartnerPawnRewardParam>(CPacket& packet, CDataPartnerPawnRewardParam& d) {
    if (::nPacket::Read(packet, d.m_unParamTypeId) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_unUID) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Write<CDataPartnerPawnReward>(CPacket& packet, const CDataPartnerPawnReward& d) {
    if (::nPacket::Write(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Write(packet, d.m_Value) == 0) {
        return 0;
    }
    packet.Update();
    return 1;
}

template <> inline int nPacket::Read<CDataPartnerPawnReward>(CPacket& packet, CDataPartnerPawnReward& d) {
    if (::nPacket::Read(packet, d.m_ucType) == 0) {
        return 0;
    }
    if (::nPacket::Read(packet, d.m_Value) == 0) {
        return 0;
    }
    return 1;
}

template <> inline int nPacket::Read<CDataUnlockPawnTalk>(CPacket& packet, CDataUnlockPawnTalk& d) {
    if (::nPacket::Read(packet, d.m_unPawnTalkId) != 0) {
        return ::nPacket::Read(packet, d.m_ucUnlockType) != 0;
    }
    return 0;
}

template <> inline int nPacket::Write<CDataPawnReaction>(CPacket& packet, const MtTypedArray<CDataPawnReaction>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataPawnReaction& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> inline int nPacket::Write<CDataPawnCraftSkill>(CPacket& packet, const MtTypedArray<CDataPawnCraftSkill>& mtar) {
    u32 dwSize = mtar.mLength;
    if (dwSize > mtar.mBufsiz) {
        return 0;
    }
    int nRet = ::nPacket::Write(packet, dwSize);
    if (nRet > 0) {
        for (u32 i = 0; i < dwSize; i++) {
            const CDataPawnCraftSkill& t = *mtar.at(i);
            ::nPacket::Write(packet, t);
        }
    }
    return nRet;
}

template <> int nPacket::Write<CDataPartnerPawnReward>(CPacket& packet, const MtTypedArray<CDataPartnerPawnReward>& mtar);

template <> int nPacket::Write<CDataPawnFeedback>(CPacket& packet, const MtTypedArray<CDataPawnFeedback>& mtar);
