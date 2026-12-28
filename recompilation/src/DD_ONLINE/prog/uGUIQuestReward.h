#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cUIObject.h"
#include "nQuest.h"
#include "sItemManager.h"
#include "uGUIBase.h"

// Forward declarations
class CDataCycleContentsRewardRecord;
class CDataRewardBoxItem;
class CDataRewardBoxRecord;
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIInstance;
class cGUIObjMessage;
class rGUI;
class rSoundRequest;
class uGUIPopDetail01;
class uGUISystemMsg;

// Declarations
class uGUIQuestReward;

// Type aliases from DWARF
using CCycleContentsRewardRecord = CDataCycleContentsRewardRecord;
using CRewardBoxItem = CDataRewardBoxItem;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using RewardBoxRecordVec = MtTypedArray<CDataRewardBoxRecord>;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIQuestReward : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_LIST_INIT = 1,
        FLOW_LIST = 2,
        FLOW_REWARD = 3,
        FLOW_FLASH = 4,
        FLOW_DIALOG_RECEIVE = 5,
        FLOW_DIALOG_ALL_RECEIVE = 6,
        FLOW_DIALOG_CANCEL = 7,
        FLOW_RECEIVE_WAIT = 8,
        FLOW_NOTICE_TOTAL_SCORE = 9,
        FLOW_NOTICE_RANKING_SCORE = 10,
        FLOW_NOTICE = 11,
        FLOW_END = 12,
    };
    enum QR_GUIDE_BIT
    {
        QR_DECIDE = 1,
        QR_DETAIL = 2,
        QR_BIT_MAX = 2,
    };
    enum
    {
        MODE_NORMAL = 0,
        MODE_CYCLE_CONTENTS = 1,
    };
    enum
    {
        BUTTON_ALL = 0,
        BUTTON_SELECT = 1,
        BUTTON_NUM = 2,
    };
    enum
    {
        REWARD_KIND_FIX = 0,
        REWARD_KIND_BORDER = 1,
        REWARD_KIND_RANKING = 2,
        REWARD_KIND_BREAK = 3,
        REWARD_KIND_RANDOM = 4,
        REWARD_KIND_CHARGE = 5,
        REWARD_KIND_NUM = 6,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_CURSOR = 69,
    };
    enum
    {
        REWARD_TYPE_UNKNOWN = 0,
        REWARD_TYPE_FIXED = 1,
        REWARD_TYPE_SELECT = 2,
        REWARD_TYPE_UNDISCOVERY = 3,
        REWARD_TYPE_RANDOM = 4,
        REWARD_TYPE_REPEAT = 5,
        REWARD_TYPE_SWITCH = 6,
        REWARD_TYPE_BORDER = 7,
        REWARD_TYPE_RANKING = 8,
        REWARD_TYPE_CHARGE = 9,
        REWARD_TYPE_REGION_BREAK = 10,
        REWARD_TYPE_FIXED_FIRST = 11,
        REWARD_TYPE_FIXED_SECOND = 12,
        REWARD_TYPE_FIXED_MEMBER_FIRST = 13,
        REWARD_TYPE_PROGRESS_BONUS = 14,
        REWARD_TYPE_NUM = 15,
    };
    enum
    {
        CHARGE_TYPE_NONE = 0,
        CHARGE_TYPE_RARE = 1,
        CHARGE_TYPE_ADD = 2,
    };
public:
    class MyDTI;
    struct stMain;
    struct stList;
    struct cListItem;
    struct stReward;
    struct stRewardHeader;
    class cRewardItem;
    class cRewardItemSub;
    class cRewardInfoSub;
    class cListInfo;
    class cRewardInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstance* mpInstWindowFrame;  // offset: 0x0
        cGUIObjMessage* mpObjMsgNowNum;  // offset: 0x8
        cGUIObjMessage* mpObjMsgMaxNum;  // offset: 0x10
        cGUIObjMessage* mpObjMsgBoxNowNum;  // offset: 0x18
        cGUIObjMessage* mpObjMsgBoxMaxNum;  // offset: 0x20
        cGUIObjMessage* mpObjMsgNothing;  // offset: 0x28
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x30
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x88
        MtColor mRewardNumDefaultColor;  // offset: 0x120
        MtColor mBoxNumDefaultColor;  // offset: 0x124
    };
public:
    struct cListItem : public uGUIBase::cScrollListItemBase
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
        cListItem();
        virtual ~cListItem();
    public:
        cGUIObjMessage* mpObjMsg;  // offset: 0x58
        uGUIBase::cReferenceUIChargesInfo mCharge;  // offset: 0x60
        uGUIBase::cReferenceUIIconQuest mIcon;  // offset: 0x1b8
        static MyDTI DTI;
    };
public:
    struct stRewardHeader
    {
    public:
        stRewardHeader();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnim;  // offset: 0x8
        cGUIObjMessage* mpObjMsg;  // offset: 0x10
        uGUIBase::cReferenceUIChargesInfo mCharge;  // offset: 0x18
    };
public:
    class cRewardItemSub : public cUIObject
    {
    public:
        cRewardItemSub();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimFlash;  // offset: 0x10
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x20
    };
public:
    class cRewardInfoSub : public cUIObject
    {
    public:
        cRewardInfoSub();
    public:
        uGUIQuestReward::cRewardItemSub* mpItem;  // offset: 0x8
        u32 mItemId;  // offset: 0x10
        u32 mNum;  // offset: 0x14
        u32 mPosX;  // offset: 0x18
        u32 mPosY;  // offset: 0x1c
        bool mIsChoice;  // offset: 0x20
        bool mIsCheck;  // offset: 0x21
        bool mIsHide;  // offset: 0x22
        bool mIsForceCheck;  // offset: 0x23
        MtString mUID;  // offset: 0x28
    };
public:
    class cListInfo : public uGUIBase::cScrollListInfoBase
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
        cListInfo();
        virtual ~cListInfo() {}
    public:
        u32 mDataIndex;  // offset: 0x28
        u64 mSortId;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    class cRewardInfo : public uGUIBase::cScrollListInfoBase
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
        cRewardInfo();
        virtual ~cRewardInfo();
        virtual void addMouseTouchList(cControl* pCtrl, s32 pos);  // vtable slot 6
    public:
        uGUIQuestReward::cRewardInfoSub mInfo[7];  // offset: 0x28
        f32 mIconPosY;  // offset: 0x178
        u32 mNum;  // offset: 0x17c
        u32 mSelect;  // offset: 0x180
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        uGUIQuestReward::cListItem mList[17];  // offset: 0x8
        uGUIBase::cScrollList mListCtrl;  // offset: 0x2c20
        f32 mListItemTopPos;  // offset: 0x2ed0
        static const u32 list_num = 17;
    };
public:
    class cRewardItem : public uGUIBase::cScrollListItemBase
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
        cRewardItem();
        virtual ~cRewardItem();
    public:
        uGUIQuestReward::cRewardItemSub mItem[7];  // offset: 0x60
        static MyDTI DTI;
    };
public:
    struct stReward
    {
    public:
        stReward();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x8
        cGUIInstAnimation* mpInstAnimFlash;  // offset: 0x10
        cGUIInstAnimation* mpInstAnimTitle;  // offset: 0x18
        cGUIInstAnimation* mpInstAnimChoiceWindow;  // offset: 0x20
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x28
        cGUIObjMessage* mpObjMsgChoice;  // offset: 0x30
        cGUIObjMessage* mpObjMsgLimit;  // offset: 0x38
        cGUIObjMessage* mpObjMsgNotice;  // offset: 0x40
        uGUIQuestReward::stRewardHeader mHeader[6];  // offset: 0x48
        uGUIQuestReward::cRewardItem mItem[7];  // offset: 0x8f0
        MtTypedArray<uGUIQuestReward::cRewardInfoSub> mInfo;  // offset: 0x5b30
        uGUIBase::cScrollList mListCtrl;  // offset: 0x5b50
        uGUIBase::cReferenceUIButton mButton[2];  // offset: 0x5e00
        uGUIBase::cAdjustableWindow mChoiceWindowSizeCtrl;  // offset: 0x6120
        nQuest::QUEST_TYPE mQuestType;  // offset: 0x61c0
        s32 mChoiceNum;  // offset: 0x61c4
        s32 mHeaderOffset;  // offset: 0x61c8
        s32 mItemOffset;  // offset: 0x61cc
        s32 mChoiceOffsetX;  // offset: 0x61d0
        s32 mChoiceOffsetY;  // offset: 0x61d4
        s32 mRewardOffset;  // offset: 0x61d8
        bool mIsFlash;  // offset: 0x61dc
        static const u32 list_num = 7;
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
    uGUIQuestReward(u32 mode);
    virtual ~uGUIQuestReward();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setMode(u32);
protected:
    virtual void adjustScale();  // vtable slot 84
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void setFlowId(u32 flow_id);
    void updateMove();
    void updateExit();
    void updateBoxNum();
    bool isBoxFull(bool isAllSelect);
    void createItemList(MtTypedArray<sItemManager::cItemList>& list, bool isAll);
    sItemManager::cItemList* getItemListFromId(MtTypedArray<sItemManager::cItemList>& list, u32 itemId);
    u32 getNeedEmptySlotNum(sItemManager::cItemBag* pBox, sItemManager::cItemBag* pExBox, MtTypedArray<sItemManager::cItemList>& list);
    u32 getMaxSlotNum();
    u32 getUseSlotNum();
    void updateListInit();
    bool isLoadListComplete();
    void createList();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    const CDataRewardBoxRecord* getData(cListInfo* pInfo);
    const CDataRewardBoxRecord* getData();
    const CCycleContentsRewardRecord* getCycleContentsData(u32 index);
    const CCycleContentsRewardRecord* getCycleContentsData();
    bool isChargeReward(cListInfo* pInfo);
    const RewardBoxRecordVec& getRewardVec();
    bool beginFlash();
    void updateFlash();
    void rewardDecide();
    void rewardCancel();
    bool isChoicedSelectReward();
    void createRewardList();
    bool checkRewardItem(const CRewardBoxItem* pReward);
    void setupHeader(u32& header_num, s32& list_pos, MT_CTSTR msg, u32 charge_type);
    void addRewardInfo(u32& count, const CRewardBoxItem* pReward, s32& top_pos, s32& list_pos);
    void clearRewardFocus();
    void setupRewardItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideRewardItem(uGUIBase::cScrollListItemBase* pItemBase);
    cRewardInfo* getRewardInfo(u32 index);
    cRewardInfo* getRewardInfo();
    void adjustRewardCursor();
    void setupRewardLRNum(u32 pos);
    bool isSellAnything();
    u32 getSellPrice();
    void hideItemDetail();
    void setupItemDetail(u32 item_id);
    void updateItemDetail();
    void adjustListCursor();
    void listDecide();
    void setupDialog();
    void updateDialog();
    void receiveItem();
    void updateReceiveWait();
    void setupNotice();
    void updateNotice();
    bool checkCycleContentsAddReward(u32 reward_type);
    void addCycleContentsAddRewardText(uGUISystemMsg* pSystemMsg, u32 reward_type);
    void eventDecide();
    void eventCancel();
    void eventClose();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    bool evCtrlListScrl(cControl::Message* msg);
    bool evCtrlRewardScrl(cControl::Message* msg);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getQuestMsg(u32 index);
    MT_CTSTR getCmnMsg(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rSoundRequest* mpSeRes;  // offset: 0x8d0
    cGUIInstNull* mpInstNull;  // offset: 0x8d8
    u32 mMode;  // offset: 0x8e0
    u32 mFlowId;  // offset: 0x8e4
    MtStringEx<256> mTempStr;  // offset: 0x8e8
    u32 mDrawItemId;  // offset: 0x9ec
    u32 mSelectItemId;  // offset: 0x9f0
    bool mIsSellAll;  // offset: 0x9f4
    stMain mMain;  // offset: 0x9f8
    stList mList;  // offset: 0xb20
    stReward mReward;  // offset: 0x3a00
    cControl* mpDecideCtrl;  // offset: 0x9be0
    cControl* mpCancelCtrl;  // offset: 0x9be8
    uGUIBase::cVerticalList* mpRewardUDCtrl;  // offset: 0x9bf0
    uGUIBase::cHorizontalList* mpRewardLRCtrl;  // offset: 0x9bf8
    uGUIBase::cHorizontalList* mpButtonCtrl;  // offset: 0x9c00
    uGUISystemMsg* mpSystemMsg;  // offset: 0x9c08
    uGUIPopDetail01* mpPopDetail;  // offset: 0x9c10
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[2];  // offset: 0x9c18
public:
    static MyDTI DTI;
    static const u32 reward_num_x = 7;
};

inline void* uGUIQuestReward::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestReward::stMain::stMain() : mpObjMsgNothing(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgBoxMaxNum(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgBoxNowNum(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgMaxNum(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgNowNum(static_cast<cGUIObjMessage*>(nullptr)), mpInstWindowFrame(static_cast<cGUIInstance*>(nullptr)) {
}

inline void* uGUIQuestReward::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestReward::cListItem::cListItem() : mpObjMsg(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline uGUIQuestReward::cListItem::~cListItem() {
}

inline void* uGUIQuestReward::cRewardItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestReward::cRewardItem::~cRewardItem() {
}

inline void* uGUIQuestReward::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestReward::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mDataIndex = 0;
    this->mSortId = 0;
}

inline void* uGUIQuestReward::cRewardInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "uGUIPopDetail01.h"

inline bool uGUIQuestReward::checkCycleContentsAddReward(u32 reward_type) {
    nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardItemPacket();
    if (pData) {
        for (u32 i = 0; i < pData->m_CycleContentsExtraRewardList.length(); i++) {
            CDataCycleContentsExtraReward* pReward = static_cast<const MtTypedArray<CDataCycleContentsExtraReward>&>(pData->m_CycleContentsExtraRewardList)[i];
            if (pReward && pReward->m_ucType == reward_type && pReward->m_RewardAbilityList.length() != 0) {
                return true;
            }
        }
    }
    return false;
}

inline MT_CTSTR uGUIQuestReward::getCmnMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), index);
}

inline const CCycleContentsRewardRecord* uGUIQuestReward::getCycleContentsData(u32 index) {
    if (mMode == 1) {
        const CycleContentsRewardRecordVec& list = sQuestManagerExt::getInstance()->getCycleContentsRewardExData();
        if (index < list.length()) {
            return list[index];
        }
    }
    return nullptr;
}

inline const CDataRewardBoxRecord* uGUIQuestReward::getData(uGUIQuestReward::cListInfo* pInfo) {
    const RewardBoxRecordVec& list = getRewardVec();
    if (pInfo->mDataIndex >= list.length()) {
        return nullptr;
    }
    return list[pInfo->mDataIndex];
}

inline const CDataRewardBoxRecord* uGUIQuestReward::getData() {
    cListInfo* pInfo = getListInfo();
    const RewardBoxRecordVec& list = getRewardVec();
    if (pInfo && pInfo->mDataIndex < list.length()) {
        return list[pInfo->mDataIndex];
    }
    return nullptr;
}

inline uGUIQuestReward::cListInfo* uGUIQuestReward::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline uGUIQuestReward::cListInfo* uGUIQuestReward::getListInfo() {
    return getListInfo(mList.mListCtrl.getListPos());
}

inline u32 uGUIQuestReward::getMaxSlotNum() {
    if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
        sItemManager::cItemBag* pBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        sItemManager::cItemBag* pExBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
        if (pBox && pExBox) {
            return pBox->getAllItemSlotNum() + pExBox->getAllItemSlotNum();
        }
    } else {
        sItemManager::cItemBag* pBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        if (pBox) {
            return pBox->getAllItemSlotNum();
        }
    }
    return 0;
}

inline MT_CTSTR uGUIQuestReward::getMsg(u32 index) {
    return getGMDMsg(index, 0);
}

inline uGUIQuestReward::cRewardInfo* uGUIQuestReward::getRewardInfo(u32 index) {
    return static_cast<cRewardInfo*>(mReward.mListCtrl.getInfo(index));
}

inline const RewardBoxRecordVec& uGUIQuestReward::getRewardVec() {
    // unproven
    if (mMode == 1) {
        return sQuestManagerExt::getInstance()->getCycleContentsRewardData();
    }
    return sQuestManagerExt::getInstance()->getRewardBoxData();
}

inline u32 uGUIQuestReward::getSellPrice() {
    u32 price = 0;
    for (u32 i = 0; i < mReward.mInfo.length(); i++) {
        cRewardInfoSub* pInfo = mReward.mInfo[i];
        if (!pInfo->mIsCheck && !pInfo->mIsChoice) {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pInfo->mItemId);
            if (pParam && pParam->isSell()) {
                price += pParam->mPrice * pInfo->mNum;
            }
        }
    }
    return price;
}

inline bool uGUIQuestReward::isChargeReward(uGUIQuestReward::cListInfo* pInfo) {
    const CDataRewardBoxRecord* pData = getData(pInfo);
    if (pData == nullptr) {
        return false;
    }
    for (u32 i = 0; i < pData->m_RewardItemList.length(); i++) {
        if (pData->m_RewardItemList[i] != nullptr && pData->m_RewardItemList[i]->m_bIsCharge) {
            return true;
        }
    }
    return false;
}

inline bool uGUIQuestReward::isSellAnything() {
    bool isChoice = false;
    bool isSelectChoice = false;
    for (u32 i = 0; i < mReward.mInfo.length(); i++) {
        cRewardInfoSub* pInfo = mReward.mInfo[i];
        if (pInfo->mIsChoice) {
            if (pInfo->mIsCheck) {
                isSelectChoice = true;
            }
            isChoice = true;
        } else {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pInfo->mItemId);
            if (!pParam || pParam->isSell()) {
                if (!pInfo->mIsCheck) {
                    return true;
                }
            }
        }
    }
    if (isChoice) {
        if (!isSelectChoice) {
            return true;
        }
    }
    return false;
}

inline void uGUIQuestReward::rewardCancel() {
    createRewardList();
    setFlowId(2);
}

inline void uGUIQuestReward::setupItemDetail(u32 item_id) {
    if (mpPopDetail != nullptr) {
        mpPopDetail->setItemParam(nullptr, sItemManager::getInstance()->getItemParam(item_id), nCharacterData::EQUIP_SLOT_TYPE_START);
        mpPopDetail->setDraw(true);
        mDrawItemId = item_id;
    }
}

inline void uGUIQuestReward::setupRewardLRNum(u32 pos) {
    cRewardInfo* pInfo = getRewardInfo(pos);
    if (pInfo != nullptr) {
        if (pInfo->mNum != 0) {
            if (mpRewardLRCtrl != nullptr) {
                u32 t0 = pInfo->mNum - 1 < static_cast<u32>(mpRewardLRCtrl->getCurrentPos()) ? pInfo->mNum - 1 : static_cast<u32>(mpRewardLRCtrl->getCurrentPos());
                pInfo->mSelect = t0;
            } else {
                pInfo->mSelect = 0;
            }
            if (mpRewardLRCtrl != nullptr) {
                mpRewardLRCtrl->resetItemNum(pInfo->mNum, nullptr, pInfo->mSelect);
            }
            if (mpRewardLRCtrl != nullptr) {
                mpRewardLRCtrl->setFocus(true);
            }
        } else if (mpRewardLRCtrl != nullptr) {
            mpRewardLRCtrl->setFocus(false);
        }
    }
}

inline void uGUIQuestReward::updateFlash() {
    if (!mReward.mpInstAnimFlash || mReward.mpInstAnimFlash->isAnimationEnd()) {
        setFlowId(FLOW_REWARD);
    }
}

inline void uGUIQuestReward::updateListInit() {
    if (isLoadListComplete()) {
        createList();
        setFlowId(FLOW_LIST);
    }
}

inline void uGUIQuestReward::updateReceiveWait() {
    if (!(static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & sGUIExt::ITEMCBF_REWARD)) {
        setFlowId(FLOW_NOTICE);
    }
}

inline MtAllocator* uGUIQuestReward::cListInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIQuestReward::cRewardInfo::cRewardInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f), mIconPosY(0.0f), mNum(0), mSelect(0) {
}

inline MtAllocator* uGUIQuestReward::cRewardInfo::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cRewardInfo::DTI);
}

inline void* uGUIQuestReward::cRewardInfo::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIQuestReward::cRewardInfo::DTI.::MtDTI::getID());
}

__attribute__((used)) inline uGUIQuestReward::cRewardInfo::~cRewardInfo() {
    // unproven
}

inline uGUIQuestReward::cRewardInfoSub::cRewardInfoSub() : mpItem(nullptr), mItemId(0), mNum(0), mPosX(0), mPosY(0), mIsChoice(false), mIsCheck(false), mIsHide(false), mIsForceCheck(false) {
}

inline uGUIQuestReward::cRewardItem::cRewardItem() {
    // unproven
}

inline MtAllocator* uGUIQuestReward::cRewardItem::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cRewardItem::DTI);
}

inline void* uGUIQuestReward::cRewardItem::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::uGUIQuestReward::cRewardItem::DTI.::MtDTI::getID());
}

inline uGUIQuestReward::cRewardItemSub::cRewardItemSub() : mpInstNull(nullptr), mpInstAnimFlash(nullptr) {
}

inline uGUIQuestReward::stList::stList() : mpInstAnimMask(nullptr), mListItemTopPos(0.0f) {
}

inline uGUIQuestReward::stRewardHeader::stRewardHeader() : mpInstNull(nullptr), mpInstAnim(nullptr), mpObjMsg(nullptr) {
}

inline MtAllocator* uGUIQuestReward::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::DTI);
}

inline void uGUIQuestReward::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::DTI)->memFree(p_addr);
}

inline void uGUIQuestReward::hideItemDetail() {
    if (this->mpPopDetail != nullptr) {
        this->mpPopDetail->mIsDraw = false;
    }
    this->mDrawItemId = 0;
    this->mSelectItemId = 0;
}

inline void* uGUIQuestReward::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cListItem::DTI)->memAlloc(sz, align, ::uGUIQuestReward::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIQuestReward::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cListItem::DTI)->memFree(p_addr);
}

inline void uGUIQuestReward::cRewardItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cRewardItem::DTI)->memFree(p_addr);
}

inline void* uGUIQuestReward::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cListInfo::DTI)->memAlloc(sz, align, ::uGUIQuestReward::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIQuestReward::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cListInfo::DTI)->memFree(p_addr);
}

inline void uGUIQuestReward::cRewardInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestReward::cRewardInfo::DTI)->memFree(p_addr);
}
