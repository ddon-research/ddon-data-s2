#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "cItemParam.h"
#include "nCharacterData.h"
#include "nNet.h"
#include "rItemList.h"
#include "uGUIBase.h"

// Forward declarations
class CDataChangeEquipJobItem;
class CDataCraftProgress;
class CDataPawnFeedback;
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtPropertyList;
class cCharacterData;
class cContextInstHm;
class cControl;
class cEquipData;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjTexture;
class cItemParam;
namespace nEquipDataJewelry { class cJewelryData; }
namespace nJobParam { class cHumanBaseInfo; }
namespace nJobParam { class cJobInfo; }
namespace rAcquirement { class cAbilityLevelData; }
namespace rAcquirement { class rAbilityAddData; }
class rCraftElementExp;
class rGUI;
class rGUIMessage;
class uGUIPopCmd01;
class uGUIPopDetail01;
class uGUIPopItemSelect;
class uGUIPopSkillInfo;
class uGUIPresetEquip;
class uGUISystemMsg;
class uUIMockUp;

// Declarations
class uGUICharacter;

// Type aliases from DWARF
using CCraftProgress = CDataCraftProgress;
using CPawnFeedback = CDataPawnFeedback;
using ChangeEquipJobItemVec = MtTypedArray<CDataChangeEquipJobItem>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using PawnFeedbackVec = MtTypedArray<CDataPawnFeedback>;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = __uint64_t;
using u8 = unsigned char;

class uGUICharacter : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_SMENU_WAIT = 1,
        FLOW_SERVER_WAIT = 2,
        FLOW_EQUIP_INIT = 3,
        FLOW_EQUIP = 4,
        FLOW_EQUIP_CMD = 5,
        FLOW_EQUIP_SELECT = 6,
        FLOW_EQUIP_WAIT = 7,
        FLOW_EQUIP_JEWELRY_CTGR = 8,
        FLOW_PRESET = 9,
        FLOW_RESIST = 10,
        FLOW_JOB = 11,
        FLOW_SKILL = 12,
        FLOW_MONEY = 13,
        FLOW_CRAFT = 14,
        FLOW_END = 15,
    };
    enum
    {
        MODE_PLAYER = 0,
        MODE_PAWN = 1,
    };
    enum
    {
        CMD_00 = 0,
        CMD_01 = 1,
        CMD_NUM = 2,
        CMD_NONE = 3,
    };
    enum CHAR_GUIDE_BIT
    {
        CHAR_EQUIP = 1,
        CHAR_SUBME = 2,
        CHAR_CHG_INF = 4,
        CHAR_BIT_MAX = 3,
    };
    enum
    {
        TAB_NONE = 0,
        TAB_EQUIP = 1,
        TAB_RESIST = 2,
        TAB_JOB = 3,
        TAB_SKILL = 4,
        TAB_MONEY = 5,
        TAB_CRAFT = 6,
        TAB_MAX = 5,
    };
    enum
    {
        PARAM_POWER = 0,
        PARAM_CHANCE = 1,
        PARAM_TIRED = 2,
        PARAM_KO = 3,
        PARAM_ENDURANCE = 4,
        PARAM_HEAL = 5,
        PARAM_JOB_00 = 6,
        PARAM_JOB_01 = 7,
        PARAM_NUM = 8,
    };
    enum
    {
        ORB_NORMAL = 0,
        ORB_JOB = 1,
        ORB_NUM = 2,
    };
    enum
    {
        HEADER_CUSTOM_01 = 0,
        HEADER_CUSTOM_02 = 1,
        HEADER_NORMAL = 2,
        HEADER_NUM = 3,
    };
    enum
    {
        MONEY_GOLD = 0,
        MONEY_RIM = 1,
        MONEY_ORB = 2,
        MONEY_NUM = 3,
    };
    enum
    {
        TICKET_GOLD_STONE = 0,
        TICKET_SILVER_TICKET = 1,
        TICKET_NUM = 2,
    };
    enum
    {
        OTHER_SUPPORT_POINT = 0,
        OTHER_NUM = 1,
    };
    enum
    {
        GAIN_HP = 0,
        GAIN_STAMINA = 1,
        GAIN_ATK = 2,
        GAIN_DEF = 3,
        GAIN_MATK = 4,
        GAIN_MDEF = 5,
        GAIN_COST = 6,
        GAIN_JEWERLY = 7,
        GAIN_USE_ITEM = 8,
        GAIN_MAT_ITEM = 9,
        GAIN_EQUIP_ITEM = 10,
        GAIN_MAIN_PAWN = 11,
        GAIN_SUB_PAWN = 12,
        GAIN_NUM = 13,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_SUB_MENU = 68,
        INPUTEVENT_START_BTN = 69,
        INPUTEVENT_ADJUST_CURSOR = 70,
        INPUTEVENT_ADJUST_TAB = 71,
        INPUTEVENT_ADJUST_PAGE = 72,
    };
    enum
    {
        REQ_FLAG_GET_MY_PAWN_LIST = 0,
        REQ_FLAG_GET_MY_PAWN_DATA = 1,
        REQ_FLAG_GET_PAWN_SCORE = 2,
        REQ_FLAG_GET_EQUIP = 3,
        REQ_FLAG_SET_EQUIP_JOB_ITEM = 4,
        REQ_FLAG_GET_PAWN_EQUIP = 5,
        REQ_FLAG_SET_PAWN_EQUIP_JOB_ITEM = 6,
        REQ_FLAG_GET_CRAFT_PROGRESS_LIST = 7,
        REQ_FLAG_GET_JOB_ORB_TREE_INFO = 8,
        REQ_FLAG_GET_PRESET_EQUIP = 9,
        REQ_FLAG_NUM = 10,
    };
    enum
    {
        ELEMENT_FIRE = 0,
        ELEMENT_ICE = 1,
        ELEMENT_THUNDER = 2,
        ELEMENT_HOLY = 3,
        ELEMENT_DARK = 4,
        RESIST_FIRE = 5,
        RESIST_ICE = 6,
        RESIST_THUNDER = 7,
        RESIST_HOLY = 8,
        RESIST_DARK = 9,
        RESIST_POISON = 10,
        RESIST_SLOW = 11,
        RESIST_SLEEP = 12,
        RESIST_PIYO = 13,
        RESIST_WATER = 14,
        RESIST_OIL = 15,
        RESIST_SEAL = 16,
        RESIST_CURSE = 17,
        RESIST_SOFT = 18,
        RESIST_PETRI = 19,
        RESIST_GOLD = 20,
        RESIST_EROSION = 21,
        RESIST_ITEMSEAL = 22,
        RESIST_LOW_FIRE = 23,
        RESIST_LOW_ICE = 24,
        RESIST_LOW_THUNDER = 25,
        RESIST_LOW_HOLY = 26,
        RESIST_LOW_DARK = 27,
        RESIST_LOW_ATK = 28,
        RESIST_LOW_DEF = 29,
        RESIST_LOW_M_ATK = 30,
        RESIST_LOW_M_DEF = 31,
        SAV_POISON = 32,
        SAV_SLOW = 33,
        SAV_SLEEP = 34,
        SAV_WATER = 35,
        SAV_OIL = 36,
        SAV_SEAL = 37,
        SAV_SOFT = 38,
        SAV_PETRI = 39,
        SAV_GOLD = 40,
        SAV_SPRED = 41,
        SAV_FREEZE = 42,
        SAV_SHOCK = 43,
        SAV_CROSS = 44,
        SAV_BLIND = 45,
        SAV_LOW_FIRE = 46,
        SAV_LOW_ICE = 47,
        SAV_LOW_THUNDER = 48,
        SAV_LOW_HOLY = 49,
        SAV_LOW_DARK = 50,
        SAV_LOW_ATK = 51,
        SAV_LOW_DEF = 52,
        SAV_LOW_M_ATK = 53,
        SAV_LOW_M_DEF = 54,
        RESIST_NUM = 55,
    };
    enum
    {
        ITEM_TYPE_SKILL_HEADER = 0,
        ITEM_TYPE_SKILL_ITEM = 1,
    };
public:
    class MyDTI;
    class cSkillInfo;
    struct stAbilityItem;
    struct stVariable;
    struct stMain;
    struct stEquip;
    struct stGauge;
    struct stStatus;
    struct stParam;
    struct stEquipItem;
    struct stResist;
    class cResistItem;
    struct stJob;
    class cJobItem;
    struct stOrb;
    struct stOrbItem;
    struct stJobOrbItem;
    struct stSkill;
    struct stAbility;
    class cSkillItem;
    class cSkillHeaderItem;
    struct stMoney;
    struct stMoneyItem;
    struct stTicketItem;
    struct stOtherItem;
    struct stGainItem;
    struct stCraft;
    struct stCraftSkill;
    struct stReview;
    struct stReviewItem;
    class cResistInfo;
    class cSkillHeaderInfo;
    class cJobInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cSkillInfo : public uGUIBase::cScrollListInfoBase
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
        cSkillInfo();
        virtual ~cSkillInfo() {}
        virtual void addMouseTouchList(cControl* pCtrl, s32 pos);  // vtable slot 6
    public:
        u32 mIndex;  // offset: 0x28
        u32 mId;  // offset: 0x2c
        u32 mLv;  // offset: 0x30
        u32 mNeedLv;  // offset: 0x34
        u32 mNeedJp;  // offset: 0x38
        bool mIsCustom;  // offset: 0x3c
        static MyDTI DTI;
    };
public:
    struct stAbilityItem
    {
    public:
        stAbilityItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsgName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgCostVal;  // offset: 0x18
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x20
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x28
        uGUIBase::cReferenceUIIconSkill mIcon;  // offset: 0x30
        u32 mId;  // offset: 0xf0
        u32 mLv;  // offset: 0xf4
        u32 mNeedLv;  // offset: 0xf8
        u32 mNeedJp;  // offset: 0xfc
        u8 mJobId;  // offset: 0x100
    };
public:
    struct stVariable
    {
    public:
        stVariable();
    public:
        s32 mParam_list_y;  // offset: 0x0
        s32 mParam_customskill;  // offset: 0x4
        s32 mParam_skilllist;  // offset: 0x8
        s32 mParam_cr_list_x;  // offset: 0xc
        s32 mParam_cr_list_y;  // offset: 0x10
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimWindowFrame;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x10
        cGUIObjMessage* mpObjMsgSubTitle;  // offset: 0x18
        cGUIObjMessage* mpObjMsgName;  // offset: 0x20
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x28
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x30
        cGUIObjMessage* mpObjMsgJobName;  // offset: 0x38
        cGUIObjMessage* mpObjMsgAverage;  // offset: 0x40
        cGUIObjMessage* mpObjMsgAverageVal;  // offset: 0x48
        cGUIObjTexture* mpObjTexEmblem;  // offset: 0x50
        uGUIBase::cReferenceUITab mTab;  // offset: 0x60
        uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x110
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x168
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x200
        u32 mTabTable[5];  // offset: 0x258
        u32 mTabNum;  // offset: 0x26c
        u32 mPawnId;  // offset: 0x270
        u32 mPawnIndex;  // offset: 0x274
    };
public:
    struct stGauge
    {
    public:
        stGauge();
    public:
        cGUIObjMessage* mpObjMsgHp;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHpVal;  // offset: 0x8
        cGUIObjMessage* mpObjMsgHpMax;  // offset: 0x10
        cGUIObjMessage* mpObjMsgStamina;  // offset: 0x18
        cGUIObjMessage* mpObjMsgStaminaVal;  // offset: 0x20
        cGUIObjMessage* mpObjMsgStaminaMax;  // offset: 0x28
        cGUIObjPolygon* mpObjPolyHp;  // offset: 0x30
        cGUIObjPolygon* mpObjPolyHpWhite;  // offset: 0x38
        cGUIObjPolygon* mpObjPolyHpPain;  // offset: 0x40
        cGUIObjPolygon* mpObjPolyStamina;  // offset: 0x48
        MtColor mHpDefColor;  // offset: 0x50
    };
public:
    struct stStatus
    {
    public:
        stStatus();
    public:
        cGUIObjMessage* mpObjMsgAtk;  // offset: 0x0
        cGUIObjMessage* mpObjMsgAtkVal;  // offset: 0x8
        cGUIObjTexture* mpObjTexAtkIcon00;  // offset: 0x10
        cGUIObjTexture* mpObjTexAtkIcon01;  // offset: 0x18
        cGUIObjMessage* mpObjMsgDef;  // offset: 0x20
        cGUIObjMessage* mpObjMsgDefVal;  // offset: 0x28
        cGUIObjMessage* mpObjMsgAtkBase;  // offset: 0x30
        cGUIObjMessage* mpObjMsgAtkBaseVal;  // offset: 0x38
        cGUIObjMessage* mpObjMsgMAtk;  // offset: 0x40
        cGUIObjMessage* mpObjMsgMAtkVal;  // offset: 0x48
        cGUIObjMessage* mpObjMsgMDef;  // offset: 0x50
        cGUIObjMessage* mpObjMsgMDefVal;  // offset: 0x58
        cGUIObjTexture* mpObjTexMAtkIcon00;  // offset: 0x60
        cGUIObjTexture* mpObjTexMAtkIcon01;  // offset: 0x68
        cGUIObjMessage* mpObjMsgMAtkBase;  // offset: 0x70
        cGUIObjMessage* mpObjMsgMAtkBaseVal;  // offset: 0x78
        MtColor mStatusDefColor;  // offset: 0x80
        s32 mAtk;  // offset: 0x84
        s32 mDef;  // offset: 0x88
        s32 mMAtk;  // offset: 0x8c
        s32 mMDef;  // offset: 0x90
        s32 mAtkBase;  // offset: 0x94
        s32 mMatkBase;  // offset: 0x98
    };
public:
    struct stParam
    {
    public:
        stParam();
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x0
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x8
        s32 mVal;  // offset: 0x10
    };
public:
    struct stEquipItem
    {
    public:
        stEquipItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimMirage;  // offset: 0x8
        uGUIBase::cReferenceUIIconEquip mIcon;  // offset: 0x10
        bool mIsEnable;  // offset: 0x1a0
        bool mIsMirageSlot;  // offset: 0x1a1
    };
public:
    class cResistItem : public uGUIBase::cScrollListItemBase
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
        cResistItem();
        virtual ~cResistItem() {}
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x58
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x60
        static MyDTI DTI;
    };
public:
    class cJobItem : public uGUIBase::cScrollListItemBase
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
        cJobItem();
        virtual ~cJobItem() {}
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x60
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x68
        cGUIObjMessage* mpObjMsgJpVal;  // offset: 0x70
        cGUIObjMessage* mpObjMsgJpUnit;  // offset: 0x78
        cGUIObjMessage* mpObjMsgXpVal;  // offset: 0x80
        cGUIObjMessage* mpObjMsgXpUnit;  // offset: 0x88
        cGUIObjMessage* mpObjMsgPPVal;  // offset: 0x90
        cGUIObjMessage* mpObjMsgPPUnit;  // offset: 0x98
        cGUIObjMessage* mpObjMsgPointMode;  // offset: 0xa0
        cGUIObjPolygon* mpObjPolyGauge;  // offset: 0xa8
        uGUIBase::cReferenceUIIconJob mIcon;  // offset: 0xb0
        static MyDTI DTI;
    };
public:
    struct stOrbItem
    {
    public:
        stOrbItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjNull* mpObjNullGaugeTree;  // offset: 0x10
        cGUIObjNull* mpObjNullGaugeBranch00;  // offset: 0x18
        cGUIObjNull* mpObjNullGaugeBranch01;  // offset: 0x20
        cGUIObjNull* mpObjNullGaugeBranch02;  // offset: 0x28
        cGUIObjNull* mpObjNullGaugeBranch03;  // offset: 0x30
        cGUIObjMessage* mpObjMsgClass;  // offset: 0x38
        cGUIObjMessage* mpObjMsgPer;  // offset: 0x40
    };
public:
    struct stJobOrbItem
    {
    public:
        stJobOrbItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimOrb;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimPercent;  // offset: 0x10
        cGUIObjMessage* mpObjMsgPercent;  // offset: 0x18
        uGUIBase::cReferenceUIIconJob mIcon;  // offset: 0x20
    };
public:
    struct stAbility
    {
    public:
        stAbility();
    public:
        cGUIObjMessage* mpObjMsgCost;  // offset: 0x0
        cGUIObjMessage* mpObjMsgCostVal;  // offset: 0x8
        cGUIObjMessage* mpObjMsgCostMax;  // offset: 0x10
        cGUIObjTexture* mpObjTexGauge;  // offset: 0x18
        cGUIObjTexture* mpObjTexGaugeGain;  // offset: 0x20
        uGUICharacter::stAbilityItem mList[12];  // offset: 0x28
        u32 mNum;  // offset: 0xc88
        static const u32 list_num = 12;
    };
public:
    class cSkillItem : public uGUIBase::cScrollListItemBase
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
        cSkillItem();
        virtual ~cSkillItem();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjMessage* mpObjMsgName;  // offset: 0x60
        cGUIObjMessage* mpObjMsgBtnL;  // offset: 0x68
        cGUIObjMessage* mpObjMsgBtnR;  // offset: 0x70
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x78
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x80
        cGUIObjTexture* mpObjTexArrow;  // offset: 0x88
        uGUIBase::cReferenceUIIconSkill mIcon;  // offset: 0x90
        static MyDTI DTI;
    };
public:
    class cSkillHeaderItem : public uGUIBase::cScrollListItemBase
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
        cSkillHeaderItem();
        virtual ~cSkillHeaderItem() {}
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x58
        cGUIObjMessage* mpObjMsg;  // offset: 0x60
        static MyDTI DTI;
    };
public:
    struct stMoneyItem
    {
    public:
        stMoneyItem();
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x0
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x8
        cGUIObjMessage* mpObjMsgUnit;  // offset: 0x10
    };
public:
    struct stTicketItem
    {
    public:
        stTicketItem();
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x0
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x8
    };
public:
    struct stOtherItem
    {
    public:
        stOtherItem();
    public:
        cGUIObjTexture* mpObjTexIcon;  // offset: 0x0
        cGUIObjMessage* mpObjMsgName;  // offset: 0x8
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x10
        cGUIObjMessage* mpObjMsgUnit;  // offset: 0x18
    };
public:
    struct stGainItem
    {
    public:
        stGainItem();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsgName;  // offset: 0x8
        cGUIObjMessage* mpObjMsgOrb;  // offset: 0x10
    };
public:
    struct stCraftSkill
    {
    public:
        stCraftSkill();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsg;  // offset: 0x8
        cGUIObjMessage* mpObjMsgVal;  // offset: 0x10
    };
public:
    struct stReviewItem
    {
    public:
        stReviewItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimStar;  // offset: 0x10
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x18
        cGUIObjMessage* mpObjMsgReview;  // offset: 0x20
        cGUIObjTexture* mpObjTexStar[5];  // offset: 0x28
        static const u32 star_num = 5;
    };
public:
    class cResistInfo : public uGUIBase::cScrollListInfoBase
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
        cResistInfo();
        virtual ~cResistInfo() {}
    public:
        u32 mId;  // offset: 0x28
        u32 mMsgId;  // offset: 0x2c
        s32 mVal;  // offset: 0x30
        bool mIsAbility;  // offset: 0x34
        static MyDTI DTI;
    };
public:
    class cSkillHeaderInfo : public uGUIBase::cScrollListInfoBase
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
        cSkillHeaderInfo();
        virtual ~cSkillHeaderInfo() {}
    public:
        u32 mType;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    class cJobInfo : public uGUIBase::cScrollListInfoBase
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
        cJobInfo();
        virtual ~cJobInfo() {}
    public:
        u32 mJobId;  // offset: 0x28
        u16 mLv;  // offset: 0x2c
        u64 mJp;  // offset: 0x30
        u64 mExp;  // offset: 0x38
        u32 mPP;  // offset: 0x40
        bool mIsPPRelease;  // offset: 0x44
        bool mIsPPMode;  // offset: 0x45
        static MyDTI DTI;
    };
public:
    struct stEquip
    {
    public:
        stEquip();
    public:
        cGUIInstAnimation* mpInstAnimJob;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimLoad;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimMirage;  // offset: 0x10
        cGUIObjMessage* mpObjMsgStatus;  // offset: 0x18
        cGUIObjMessage* mpObjMsgOffence;  // offset: 0x20
        cGUIObjMessage* mpObjMsgDefence;  // offset: 0x28
        cGUIObjMessage* mpObjMsgJob;  // offset: 0x30
        cGUIObjMessage* mpObjMsgId;  // offset: 0x38
        cGUIObjMessage* mpObjMsgIdVal;  // offset: 0x40
        cGUIObjMessage* mpObjMsgTallVal;  // offset: 0x48
        cGUIObjMessage* mpObjMsgWeightVal;  // offset: 0x50
        cGUIObjMessage* mpObjMsgWeightRank;  // offset: 0x58
        cGUIObjTexture* mpObjTexMFIcon;  // offset: 0x60
        cGUIObjTexture* mpObjTexMockUp;  // offset: 0x68
        cGUIObjTexture* mpObjTexMockUpBg;  // offset: 0x70
        cGUIObjPolygon* mpObjPolyWeightGauge;  // offset: 0x78
        uGUICharacter::stGauge mGauge;  // offset: 0x80
        uGUICharacter::stStatus mStatus;  // offset: 0xd8
        uGUICharacter::stParam mParam[8];  // offset: 0x178
        uGUICharacter::stEquipItem mEquip[17];  // offset: 0x240
        f32 mHp;  // offset: 0x1ef0
        f32 mStamina;  // offset: 0x1ef4
        s32 mSelectPos;  // offset: 0x1ef8
        u32 mSlotNo;  // offset: 0x1efc
    };
public:
    struct stResist
    {
    public:
        stResist();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        cGUIObjMessage* mpObjMsgResist;  // offset: 0x8
        cGUIObjMessage* mpObjMsgDetail;  // offset: 0x10
        cGUIObjMessage* mpObjMsgExp;  // offset: 0x18
        s32 mVal[55];  // offset: 0x20
        uGUICharacter::cResistItem mList[18];  // offset: 0x100
        uGUIBase::cScrollList mListCtrl;  // offset: 0x850
        static const u32 list_num = 18;
    };
public:
    struct stJob
    {
    public:
        stJob();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        cGUIObjPolygon* mpObjPolyCenter;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTotalJobLv;  // offset: 0x10
        uGUICharacter::cJobItem mList[10];  // offset: 0x18
        uGUIBase::cScrollList mJobCtrl;  // offset: 0xa70
        f32 mOffset;  // offset: 0xd20
        static const u32 job_num = 10;
    };
public:
    struct stOrb
    {
    public:
        stOrb();
    public:
        cGUIInstNull* mpInstNullOrb[2];  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x10
        uGUICharacter::stOrbItem mList[4];  // offset: 0x18
        uGUICharacter::stJobOrbItem mJobList[10];  // offset: 0x138
        uGUIBase::cReferenceUINumPager mPage;  // offset: 0x5e8
        static const u32 list_num = 4;
        static const u32 job_list_num = 10;
    };
public:
    struct stSkill
    {
    public:
        stSkill();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x8
        cGUIObjMessage* mpObjMsgSkill;  // offset: 0x10
        cGUIObjMessage* mpObjMsgAbility;  // offset: 0x18
        uGUICharacter::stAbility mAbility;  // offset: 0x20
        uGUICharacter::cSkillItem mList[10];  // offset: 0xcb0
        uGUICharacter::cSkillHeaderItem mHeader[3];  // offset: 0x19d0
        uGUIBase::cScrollList mSkillCtrl;  // offset: 0x1b10
        static const u32 list_num = 10;
    };
public:
    struct stMoney
    {
    public:
        stMoney();
    public:
        cGUIObjMessage* mpObjMsgMoney;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTicket;  // offset: 0x8
        cGUIObjMessage* mpObjMsgOther;  // offset: 0x10
        cGUIObjMessage* mpObjMsgOrb;  // offset: 0x18
        uGUICharacter::stMoneyItem mMoney[3];  // offset: 0x20
        uGUICharacter::stTicketItem mTicket[2];  // offset: 0x68
        uGUICharacter::stOtherItem mOther[1];  // offset: 0x88
        uGUICharacter::stGainItem mGain[13];  // offset: 0xa8
    };
public:
    struct stCraft
    {
    public:
        stCraft();
    public:
        cGUIInstAnimation* mpInstAnimStatus;  // offset: 0x0
        cGUIObjMessage* mpObjMsgCraft;  // offset: 0x8
        cGUIObjMessage* mpObjMsgLv;  // offset: 0x10
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x18
        cGUIObjMessage* mpObjMsgXpVal;  // offset: 0x20
        cGUIObjMessage* mpObjMsgXpUnit;  // offset: 0x28
        cGUIObjMessage* mpObjMsgPointRemaind;  // offset: 0x30
        cGUIObjMessage* mpObjMsgPointVal;  // offset: 0x38
        cGUIObjMessage* mpObjMsgPoint;  // offset: 0x40
        cGUIObjMessage* mpObjMsgProgress;  // offset: 0x48
        cGUIObjMessage* mpObjMsgTimer;  // offset: 0x50
        cGUIObjMessage* mpObjMsgItemName;  // offset: 0x58
        cGUIObjTexture* mpObjTexTimer;  // offset: 0x60
        cGUIObjTexture* mpObjTexRank;  // offset: 0x68
        cGUIObjPolygon* mpObjPolyGauge;  // offset: 0x70
        uGUICharacter::stCraftSkill mSkill[5];  // offset: 0x78
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0xf0
        uGUIBase::cReferenceUIIconCraftLv mCraftLvIcon;  // offset: 0x270
        static const u32 skill_num = 5;
    };
public:
    struct stReview
    {
    public:
        stReview();
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
        cGUIObjMessage* mpObjMsgRental;  // offset: 0x8
        cGUIObjMessage* mpObjMsgRentalVal;  // offset: 0x10
        cGUIObjMessage* mpObjMsgBattle;  // offset: 0x18
        cGUIObjMessage* mpObjMsgBattleVal;  // offset: 0x20
        cGUIObjMessage* mpObjMsgCraft;  // offset: 0x28
        cGUIObjMessage* mpObjMsgCraftVal;  // offset: 0x30
        uGUICharacter::stReviewItem mReview[3];  // offset: 0x38
        static const u32 review_num = 3;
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
    uGUICharacter();
    virtual ~uGUICharacter();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setMode(u32 mode);
    void setPawnId(u32 pawn_id);
    void setBagType(u32 type);
private:
    void updateGuide();
    void setFlowId(u32 flow_id);
    void setProcess(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void updateSMenuWait();
    void setupMainData();
    void updateEquipInit();
    void setupEquipData();
    bool isMirageSlot(u32 slot_no);
    cContextInstHm* getContextOrigin();
    const cContextInstHm* getContext();
    const cCharacterData* getCharData();
    const cCharacterData::stPawnData* getPawnData();
    bool isEquipEnable();
    cEquipData* getEquipData();
    void setupTempStrMyName();
    void setupTempStrName();
    u32 getJobId();
    const nJobParam::cJobInfo* getJobInfo(u32 jobId);
    const nJobParam::cHumanBaseInfo* getBaseInfo(const cContextInstHm* pContext);
    u32 getJobLv(u32 jobId);
    u32 getJobLv();
    u32 getSex();
    f32 getHeight();
    nCharacterData::EQUIP_TYPE getEquipType();
    void setupEquip();
    void updateHpGauge();
    void adjustEquipCursor();
    void hideItemDetail();
    void setupItemDetail(u32 item_id, u32 slot_no, bool isCompare);
    void setupItemDetail(cItemParam* pParam, u32 slot_no, bool isCompare);
    void updateItemDetail();
    void setupEquipCmd();
    void updateEquipCmd();
    void setupEquipSelect();
    void updateEquipSelect();
    void setEquip(u32 bag_type, u32 slot, cItemParam* pParam, bool isOff);
    void setupEquipWait();
    void updateEquipWait();
    void setupEquipJewelryCtgr();
    void updateEquipJewelryCtgr();
    u32 getEquipJewelryNum(const MtTypedArray<nEquipDataJewelry::cJewelryData>& list, rItemList::rItemParam::EQUIP_SUB_CATEGORY sub_ctgr);
    void setupPreset();
    void updatePreset();
    void setupResist();
    void adjustResistCursor();
    void setupResistItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideResistItem(uGUIBase::cScrollListItemBase* pItemBase);
    cResistInfo* getResistInfo(u32 index);
    cResistInfo* getResistInfo();
    void setupJob();
    bool isPPRelease(u32 job_lv);
    bool isPPMode(u32 job_id);
    u32 getPP(u32 job_id);
    void updateJob();
    void setupJobItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideJobItem(uGUIBase::cScrollListItemBase* pItemBase);
    void setupSkill();
    void updateSkill();
    bool isReleaseAbilityLv(const cGUIExtNetMgr::BasicAbilityInfo& info, u32 lv);
    const rAcquirement::cAbilityLevelData* getAbilityLevelParam(u32 id, u32 lv);
    void adjustSkillCursor();
    void hideSkillInfo();
    void setupSkillInfo(cSkillInfo* pSkillInfo);
    void setupAbilityInfo(stAbilityItem* pAbilityItem);
    void updateSkillInfo();
    void setupSkillItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideSkillItem(uGUIBase::cScrollListItemBase* pItemBase);
    cSkillInfo* getSkillInfo(u32 index);
    cSkillInfo* getSkillInfo();
    void setupMoney();
    void setupGainMsg(cGUIObjMessage* pObjMsg, u16 val);
    void setupCraft();
    const CCraftProgress* getCraftProgress();
    const CPawnFeedback* getPawnFeedback(const PawnFeedbackVec& list, nNet::FEEDBACK_TYPE type);
    void adjustTab();
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestServer(u32 next_flow_id);
    bool requestGetMyPawnList();
    void callbackGetMyPawnList();
    bool requestGetMyPawnData();
    void callbackGetMyPawnData();
    bool requestGetPawnScore();
    void callbackGetPawnScore();
    bool requestGetEquip();
    void callbackGetEquip();
    bool requestSetEquipJobItem();
    void callbackSetEquipJobItem();
    bool requestGetPawnEquip();
    void callbackGetPawnEquip();
    bool requestSetPawnEquipJobItem();
    void callbackSetPawnEquipJobItem();
    bool requestGetCraftProgressList();
    void callbackGetCraftProgressList();
    bool requestGetJobOrbTreeInfo();
    void callbackGetJobOrbTreeInfo();
    bool requestGetPresetEquip();
    void callbackGetPresetEquip();
    void eventDecide();
    void eventCancel();
    void eventSubMenu();
    void eventAdjustCursor();
    void eventAdjustTab();
    void eventAdjustPage();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlSubMenu(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlAdjustTab(cControl::Message* msg);
    u32 evCtrlAdjustPage(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    u32 evCtrlDummy(cControl::Message* msg);
    u32 callbackCmd00(MtObject* pCaller, MtObject* pDummy);
    u32 callbackCmd01(MtObject* pCaller, MtObject* pDummy);
    void setInstPrio(cGUIInstance*, u32);
    void addInstPosX(cGUIInstNull*, f32);
    void addInstPosY(cGUIInstNull* pInst, f32 pos);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getCmnMsg(u32 index);
    MT_CTSTR getParamMsg(u32 index);
    MT_CTSTR getJewelryCtgrMsg(u32 index);
    MT_CTSTR getMenuCmnMsg(u32 index);
    MT_CTSTR getOrbGainMsg(u32);
    MT_CTSTR getCraftMsg(u32 index);
    MT_CTSTR getArtsMsg(u32 index);
    MT_CTSTR getAbilityInfoMsg(u32);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    rGUIMessage* mpGMDParameter;  // offset: 0x8d8
    rGUIMessage* mpGMDJewelryCtgr;  // offset: 0x8e0
    rGUIMessage* mpGMDMenuCmn;  // offset: 0x8e8
    rGUIMessage* mpGMDOrbGain;  // offset: 0x8f0
    rGUIMessage* mpGMDCraft;  // offset: 0x8f8
    rGUIMessage* mpGMDArts;  // offset: 0x900
    rGUIMessage* mpGMDAbilityInfo;  // offset: 0x908
    rAcquirement::rAbilityAddData* mpAbilityAddData;  // offset: 0x910
    rCraftElementExp* mpCraftExp;  // offset: 0x918
    cGUIInstNull* mpInstNull;  // offset: 0x920
    u32 mFlowId;  // offset: 0x928
    u32 mMode;  // offset: 0x92c
    u32 mBagType;  // offset: 0x930
    u32 mCmdResult;  // offset: 0x934
    u32 mEquipSubCtgr;  // offset: 0x938
    u32 mRequestFlag;  // offset: 0x93c
    u32 mFlowIdNext;  // offset: 0x940
    ChangeEquipJobItemVec mEquipJobItem;  // offset: 0x948
    cItemParam mSelectItemParam;  // offset: 0x968
    void* mpDrawSkillInfoPtr;  // offset: 0x9e0
    cSkillInfo* mpSelectSkillInfo;  // offset: 0x9e8
    stAbilityItem* mpSelectAbilityItem;  // offset: 0x9f0
    stVariable mVar;  // offset: 0x9f8
    stMain mMain;  // offset: 0xa10
    stEquip mEquip;  // offset: 0xc90
    stResist mResist;  // offset: 0x2b90
    stJob mJob;  // offset: 0x3690
    stOrb mOrb;  // offset: 0x43c0
    stSkill mSkill;  // offset: 0x4a50
    stMoney mMoney;  // offset: 0x6810
    stCraft mCraft;  // offset: 0x69f0
    stReview mReview;  // offset: 0x6cc0
    cEquipData mEquipData;  // offset: 0x6de8
    cControl* mpDecideCtrl;  // offset: 0x8050
    cControl* mpCancelCtrl;  // offset: 0x8058
    cControl* mpSubMenuCtrl;  // offset: 0x8060
    cControl* mpMouseCtrl;  // offset: 0x8068
    uGUIBase::cHorizontalList* mpTabCtrl;  // offset: 0x8070
    uGUIBase::cVerticalList* mpListUDCtrl;  // offset: 0x8078
    uGUIBase::cHorizontalList* mpListLRCtrl;  // offset: 0x8080
    uGUIBase::cMatrix* mpAbilityCtrl;  // offset: 0x8088
    uGUIBase::cHorizontalList* mpPageCtrl;  // offset: 0x8090
    MtStringEx<128> mTempStr;  // offset: 0x8098
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0x8120
    uGUIPopCmd01* mpGUIPopCmd;  // offset: 0x8128
    uGUIPopDetail01* mpGUIPopDetail;  // offset: 0x8130
    uGUIPopItemSelect* mpGUIPopItemSel;  // offset: 0x8138
    uGUIPopSkillInfo* mpGUIPopSkillInfo;  // offset: 0x8140
    uGUIPresetEquip* mpGUIPresetEquip;  // offset: 0x8148
    uUIMockUp* mpUIMockUp;  // offset: 0x8150
    cItemParam* mpSelectEquipPrev;  // offset: 0x8158
    bool mIsGetPreset;  // offset: 0x8160
    bool mIsEnableSubMenu;  // offset: 0x8161
    bool mIsMirage;  // offset: 0x8162
    bool mIsEnableMirage;  // offset: 0x8163
    bool mIsUpdateWait;  // offset: 0x8164
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[3];  // offset: 0x8168
public:
    static MyDTI DTI;
    static const u32 EQUIP_LEFT_NUM = 8;
    static const u32 EQUIP_RIGHT_NUM = 9;
    static const u32 EQUIP_SLOT_NUM = 17;
};

inline void* uGUICharacter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUICharacter::cSkillInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cSkillInfo::cSkillInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsCustom = false;
    this->mNeedJp = 0;
    this->mLv = 0;
    this->mNeedLv = 0;
    this->mIndex = 0;
    this->mId = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

inline uGUICharacter::stStatus::stStatus() {
    this->mpObjMsgMAtkBaseVal = nullptr;
    this->mpObjMsgMAtkBase = nullptr;
    this->mpObjTexMAtkIcon01 = nullptr;
    this->mpObjTexMAtkIcon00 = nullptr;
    this->mpObjMsgMDefVal = nullptr;
    this->mpObjMsgMDef = nullptr;
    this->mpObjMsgMAtkVal = nullptr;
    this->mpObjMsgMAtk = nullptr;
    this->mpObjMsgAtkBaseVal = nullptr;
    this->mpObjMsgAtkBase = nullptr;
    this->mpObjMsgDefVal = nullptr;
    this->mpObjMsgDef = nullptr;
    this->mpObjTexAtkIcon01 = nullptr;
    this->mpObjTexAtkIcon00 = nullptr;
    this->mpObjMsgAtkVal = nullptr;
    this->mpObjMsgAtk = nullptr;
    this->mAtkBase = 0;
    this->mMatkBase = 0;
    this->mMAtk = 0;
    this->mMDef = 0;
    this->mAtk = 0;
    this->mDef = 0;
}

inline void* uGUICharacter::cResistItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cResistItem::cResistItem() {
    this->mpObjMsgVal = nullptr;
    this->mpObjMsgName = nullptr;
}

inline void* uGUICharacter::cJobItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cJobItem::cJobItem() : mpObjPolyGauge(static_cast<cGUIObjPolygon*>(nullptr)), mpObjMsgPointMode(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgPPUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgPPVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgXpUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgXpVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgJpUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgJpVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLv(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)) {
}

inline void* uGUICharacter::cSkillItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cSkillItem::cSkillItem() : mpObjTexArrow(static_cast<cGUIObjTexture*>(nullptr)), mpObjMsgLvVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLv(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgBtnR(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgBtnL(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnim(static_cast<cGUIInstAnimation*>(nullptr)) {
    this->::uGUIBase::cScrollListItemBase::mItemType = 1;
}

inline uGUICharacter::cSkillItem::~cSkillItem() {
}

inline void* uGUICharacter::cSkillHeaderItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cSkillHeaderItem::cSkillHeaderItem() {
    this->::uGUIBase::cScrollListItemBase::mItemType = 0;
    this->mpObjMsg = nullptr;
    this->mpInstAnim = nullptr;
}

inline void* uGUICharacter::cResistInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cResistInfo::cResistInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsAbility = false;
    this->mVal = 0;
    this->mId = 0;
    this->mMsgId = 0;
}

inline void* uGUICharacter::cSkillHeaderInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cSkillHeaderInfo::cSkillHeaderInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mType = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 0;
}

inline void* uGUICharacter::cJobInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUICharacter::cJobInfo::cJobInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mJobId = 0;
    this->mLv = 0;
    this->mIsPPRelease = false;
    this->mIsPPMode = false;
    this->mPP = 0;
    this->mExp = 0;
    this->mJp = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cEditParam.h"
#include "cMenuBase.h"
#include "rCharacterEdit.h"
#include "sContextManager.h"
#include "sMenu.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopItemSelect.h"
#include "uGUIPopSkillInfo.h"

#include <string.h>
inline void uGUICharacter::adjustResistCursor() {
    cResistInfo* pInfo = getResistInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsAbility) {
            setObjectMessage(mResist.mpObjMsgExp, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityExplain(mpGMDAbilityInfo, pInfo->mId), 0, false);
        } else {
            setObjectMessage(mResist.mpObjMsgExp, "", 0, false);
        }
    }
}

inline void uGUICharacter::adjustTab() {
    const u32 select = mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0;
    mMain.mTab.setFocus(select, true, true);
}

inline void uGUICharacter::eventAdjustCursor() {
    switch (mFlowId) {
    case FLOW_EQUIP:
        adjustEquipCursor();
        break;
    case FLOW_SKILL:
        adjustSkillCursor();
        break;
    }
}

inline void uGUICharacter::eventCancel() {
    switch (mFlowId) {
    case FLOW_EQUIP:
    case FLOW_RESIST:
    case FLOW_JOB:
    case FLOW_SKILL:
    case FLOW_MONEY:
    case FLOW_CRAFT:
        setFlowId(FLOW_END);
        break;
    }
}

inline void uGUICharacter::eventSubMenu() {
    if (mFlowId == FLOW_EQUIP) {
        setFlowId(FLOW_EQUIP_CMD);
    }
}

inline MT_CTSTR uGUICharacter::getArtsMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDArts, index);
}

inline const nJobParam::cHumanBaseInfo* uGUICharacter::getBaseInfo(const cContextInstHm* pContext) {
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
    if (pPlInfo == nullptr) {
        return nullptr;
    }
    return &pPlInfo->getBaseInfo();
}

inline MT_CTSTR uGUICharacter::getCmnMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), index);
}

inline const cContextInstHm* uGUICharacter::getContext() {
    if (sMenu::getInstance()->mMenuDispStatus.mMenuRno[cMenuDispStatus::DISP_STATUS_RNO_BASE] != cMenuDispStatus::RNO_DISP) {
        return nullptr;
    }
    return sMenu::getInstance()->mMenuDispStatus.getContext();
}

inline cContextInstHm* uGUICharacter::getContextOrigin() {
    if (mMode == MODE_PLAYER) {
        return sContextManager::getInstance()->getContextMyPlayer();
    } else {
        return sContextManager::getInstance()->getMyPawnContext(mMain.mPawnId, 0);
    }
}

inline cEquipData* uGUICharacter::getEquipData() {
    return &cContextInterface::getContextEquip(const_cast<cContextInstHm*>(getContext()));
}

inline u32 uGUICharacter::getEquipJewelryNum(const MtTypedArray<nEquipDataJewelry::cJewelryData>& list, rItemList::rItemParam::EQUIP_SUB_CATEGORY sub_ctgr) {
    for (u32 i = 0; i < list.length(); i++) {
        const nEquipDataJewelry::cJewelryData* pList = list[i];
        if (pList != nullptr && pList->getKind() == sub_ctgr) {
            return pList->getNum();
        }
    }
    return 0;
}

inline nCharacterData::EQUIP_TYPE uGUICharacter::getEquipType() {
    return mIsMirage ? nCharacterData::EQUIP_TYPE_VISUAL : nCharacterData::EQUIP_TYPE_PERFORMANCE;
}

inline f32 uGUICharacter::getHeight() {
    rCharacterEdit* pEdit = cContextInterface::getCharacterEdit(getContext());
    return pEdit && pEdit->mpEditParam ? pEdit->mpEditParam->mHeight.getValue() : 0.0f;
}

inline MT_CTSTR uGUICharacter::getJewelryCtgrMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDJewelryCtgr, index);
}

inline u32 uGUICharacter::getJobId() {
    const cContextInstHm* pContext = getContext();
    if (pContext == nullptr) {
        return nHuman::JOB_ID_NONE;
    }
    u8 job = cContextInterface::getJob(pContext);
    return job < nHuman::JOB_ID_NUM ? job : nHuman::JOB_ID_NUM;
}

inline const nJobParam::cJobInfo* uGUICharacter::getJobInfo(u32 jobId) {
    if (jobId == nHuman::JOB_ID_NONE) {
        return nullptr;
    }
    const cContextInstHm* pContext = getContext();
    if (pContext != nullptr) {
        const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pPlInfo != nullptr) {
            return &pPlInfo->getJobInfo(jobId);
        }
    }
    return nullptr;
}

inline u32 uGUICharacter::getJobLv() {
    return getJobLv(getJobId());
}

inline MT_CTSTR uGUICharacter::getMenuCmnMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDMenuCmn, index);
}

inline MT_CTSTR uGUICharacter::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline MT_CTSTR uGUICharacter::getParamMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDParameter, index);
}

inline uGUICharacter::cResistInfo* uGUICharacter::getResistInfo(u32 index) {
    return static_cast<cResistInfo*>(mResist.mListCtrl.getInfo(index));
}

inline uGUICharacter::cResistInfo* uGUICharacter::getResistInfo() {
    return getResistInfo(mResist.mListCtrl.getListPos());
}

inline u32 uGUICharacter::getSex() {
    return cContextInterface::getSex(getContext());
}

inline uGUICharacter::cSkillInfo* uGUICharacter::getSkillInfo(u32 index) {
    return static_cast<cSkillInfo*>(mSkill.mSkillCtrl.getInfo(index));
}

inline uGUICharacter::cSkillInfo* uGUICharacter::getSkillInfo() {
    return getSkillInfo(mSkill.mSkillCtrl.mListPos);
}

inline void uGUICharacter::hideItemDetail() {
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->setItemParam(nullptr, nullptr, nCharacterData::EQUIP_SLOT_TYPE_START);
    }
    mSelectItemParam.init(0);
}

inline void uGUICharacter::hideSkillInfo() {
    if (mpGUIPopSkillInfo) {
        mpGUIPopSkillInfo->setDraw(false);
    }
    mpSelectAbilityItem = nullptr;
    mpSelectSkillInfo = nullptr;
    mpDrawSkillInfoPtr = nullptr;
}

inline bool uGUICharacter::isMirageSlot(u32 slot_no) {
    switch (slot_no) {
    case nCharacterData::EQUIP_SLOT_WEP_MAIN:
    case nCharacterData::EQUIP_SLOT_WEP_SUB:
    case nCharacterData::EQUIP_SLOT_ARMOR_HELM:
    case nCharacterData::EQUIP_SLOT_ARMOR_BODY:
    case nCharacterData::EQUIP_SLOT_WEAR_BODY:
    case nCharacterData::EQUIP_SLOT_ARMOR_ARM:
    case nCharacterData::EQUIP_SLOT_ARMOR_LEG:
    case nCharacterData::EQUIP_SLOT_WEAR_LEG:
    case nCharacterData::EQUIP_SLOT_ACCESSORY:
        return true;
    }
    return false;
}

inline bool uGUICharacter::isRequest(u32 flag) {
    return (mRequestFlag & (1u << flag)) != 0;
}

inline void uGUICharacter::setProcess(u32 flow_id) {
    setPlayingFlow(getFlow(flow_id), true);
    play(0.0f);
}

inline void uGUICharacter::setRequest(u32 flag) {
    this->mRequestFlag |= (1 << flag);
}

inline void uGUICharacter::setupItemDetail(cItemParam* pParam, u32 slot_no, bool isCompare) {
    if (pParam->getItemNo() != 0) {
        if (mpGUIPopDetail != nullptr) {
            mpGUIPopDetail->setOwner(mpGUIPopItemSel != nullptr && mpGUIPopItemSel->isWindowActive() ? static_cast<uGUIBase*>(mpGUIPopItemSel) : this);
            mpGUIPopDetail->setUseCompare(isCompare);
            mpGUIPopDetail->setCompereEquipData(mEquipData);
            const nCharacterData::EQUIP_SLOT_TYPE equip_slot_type = static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot_no);
            mpGUIPopDetail->setItemParam(pParam, sItemManager::getInstance()->getItemParam(pParam->getItemNo()), equip_slot_type);
        }
    }
}

inline void uGUICharacter::setupTempStrName() {
    MtString name;
    cGUIUtility::makeCharName(name, getContext(), nGUIExt::NAME_TYPE_FULL_FULL);
    mTempStr = name;
}

inline MtAllocator* uGUICharacter::cResistInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUICharacter::stAbilityItem::stAbilityItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsgName(nullptr), mpObjMsgCostVal(nullptr), mpObjMsgLv(nullptr), mpObjMsgLvVal(nullptr) {
    mJobId = 0;
    mNeedLv = 0;
    mNeedJp = 0;
    mId = 0;
    mLv = 0;
}

inline uGUICharacter::stCraft::stCraft() : mpInstAnimStatus(nullptr), mpObjMsgCraft(nullptr), mpObjMsgLv(nullptr), mpObjMsgLvVal(nullptr), mpObjMsgXpVal(nullptr), mpObjMsgXpUnit(nullptr), mpObjMsgPointRemaind(nullptr), mpObjMsgPointVal(nullptr), mpObjMsgPoint(nullptr), mpObjMsgProgress(nullptr), mpObjMsgTimer(nullptr), mpObjMsgItemName(nullptr), mpObjTexTimer(nullptr), mpObjTexRank(nullptr), mpObjPolyGauge(nullptr) {
}

inline uGUICharacter::stCraftSkill::stCraftSkill() : mpInstAnim(nullptr), mpObjMsg(nullptr), mpObjMsgVal(nullptr) {
    // unproven
}

inline uGUICharacter::stEquipItem::stEquipItem() : mpInstNull(nullptr), mpInstAnimMirage(nullptr), mIsEnable(false), mIsMirageSlot(false) {
}

inline uGUICharacter::stGainItem::stGainItem() : mpInstAnim(nullptr), mpObjMsgName(nullptr), mpObjMsgOrb(nullptr) {
    // unproven
}

inline uGUICharacter::stGauge::stGauge() : mpObjMsgHp(nullptr), mpObjMsgHpVal(nullptr), mpObjMsgHpMax(nullptr), mpObjMsgStamina(nullptr), mpObjMsgStaminaVal(nullptr), mpObjMsgStaminaMax(nullptr), mpObjPolyHp(nullptr), mpObjPolyHpWhite(nullptr), mpObjPolyHpPain(nullptr), mpObjPolyStamina(nullptr) {
    // unproven
}

__attribute__((used)) inline uGUICharacter::stJob::stJob() : mpInstAnimMask(nullptr), mpObjPolyCenter(nullptr), mpObjMsgTotalJobLv(nullptr) {
    // unproven
    mOffset = 0.0f;
}

inline uGUICharacter::stJobOrbItem::stJobOrbItem() : mpInstNull(nullptr), mpInstAnimOrb(nullptr), mpInstAnimPercent(nullptr), mpObjMsgPercent(nullptr) {
}

inline uGUICharacter::stMain::stMain() : mpInstNull(nullptr), mpInstAnimWindowFrame(nullptr), mpObjMsgTitle(nullptr), mpObjMsgSubTitle(nullptr), mpObjMsgName(nullptr), mpObjMsgLv(nullptr), mpObjMsgLvVal(nullptr), mpObjMsgJobName(nullptr), mpObjMsgAverage(nullptr), mpObjMsgAverageVal(nullptr), mpObjTexEmblem(nullptr), mTabNum(0u), mPawnId(0u), mPawnIndex(0u) {
}

inline uGUICharacter::stMoney::stMoney() : mpObjMsgMoney(nullptr), mpObjMsgTicket(nullptr), mpObjMsgOther(nullptr), mpObjMsgOrb(nullptr) {
    // unproven
}

inline uGUICharacter::stMoneyItem::stMoneyItem() : mpObjMsgName(nullptr), mpObjMsgVal(nullptr), mpObjMsgUnit(nullptr) {
    // unproven
}

inline uGUICharacter::stOrbItem::stOrbItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjNullGaugeTree(nullptr), mpObjNullGaugeBranch00(nullptr), mpObjNullGaugeBranch01(nullptr), mpObjNullGaugeBranch02(nullptr), mpObjNullGaugeBranch03(nullptr), mpObjMsgClass(nullptr), mpObjMsgPer(nullptr) {
}

inline uGUICharacter::stOtherItem::stOtherItem() : mpObjTexIcon(nullptr), mpObjMsgName(nullptr), mpObjMsgVal(nullptr), mpObjMsgUnit(nullptr) {
    // unproven
}

inline uGUICharacter::stParam::stParam() : mpObjMsgName(nullptr), mpObjMsgVal(nullptr), mVal(0) {
}

inline uGUICharacter::stResist::stResist() : mpInstAnimMask(nullptr), mpObjMsgResist(nullptr), mpObjMsgDetail(nullptr), mpObjMsgExp(nullptr) {
    memset(mVal, 0, sizeof(mVal));
}

inline uGUICharacter::stReview::stReview() : mpObjMsgTitle(nullptr), mpObjMsgRental(nullptr), mpObjMsgRentalVal(nullptr), mpObjMsgBattle(nullptr), mpObjMsgBattleVal(nullptr), mpObjMsgCraft(nullptr), mpObjMsgCraftVal(nullptr) {
}

inline uGUICharacter::stReviewItem::stReviewItem() : mpInstNull(nullptr), mpInstAnim(nullptr), mpInstAnimStar(nullptr), mpObjMsgTitle(nullptr), mpObjMsgReview(nullptr), mpObjTexStar() {
    // unproven
}

__attribute__((used)) inline uGUICharacter::stSkill::stSkill() : mpInstNull(nullptr), mpInstAnimMask(nullptr), mpObjMsgSkill(nullptr), mpObjMsgAbility(nullptr) {
    // unproven
}

inline uGUICharacter::stTicketItem::stTicketItem() : mpObjMsgName(nullptr), mpObjMsgVal(nullptr) {
    // unproven
}

inline uGUICharacter::stVariable::stVariable() : mParam_cr_list_y(0), mParam_skilllist(0), mParam_cr_list_x(0), mParam_list_y(0), mParam_customskill(0) {
    // unproven
}

inline void* uGUICharacter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::DTI)->memAlloc(sz, align, ::uGUICharacter::DTI.::MtDTI::getID());
}

inline void uGUICharacter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cSkillInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillInfo::DTI)->memAlloc(sz, align, ::uGUICharacter::cSkillInfo::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cSkillInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillInfo::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cResistItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cResistItem::DTI)->memAlloc(sz, align, ::uGUICharacter::cResistItem::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cResistItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cResistItem::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cJobItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cJobItem::DTI)->memAlloc(sz, align, ::uGUICharacter::cJobItem::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cJobItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cJobItem::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cSkillItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillItem::DTI)->memAlloc(sz, align, ::uGUICharacter::cSkillItem::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cSkillItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillItem::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cSkillHeaderItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillHeaderItem::DTI)->memAlloc(sz, align, ::uGUICharacter::cSkillHeaderItem::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cSkillHeaderItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillHeaderItem::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cResistInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cResistInfo::DTI)->memAlloc(sz, align, ::uGUICharacter::cResistInfo::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cResistInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cResistInfo::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cSkillHeaderInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillHeaderInfo::DTI)->memAlloc(sz, align, ::uGUICharacter::cSkillHeaderInfo::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cSkillHeaderInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cSkillHeaderInfo::DTI)->memFree(p_addr);
}

inline void* uGUICharacter::cJobInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUICharacter::cJobInfo::DTI)->memAlloc(sz, align, ::uGUICharacter::cJobInfo::DTI.::MtDTI::getID());
}

inline void uGUICharacter::cJobInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUICharacter::cJobInfo::DTI)->memFree(p_addr);
}
