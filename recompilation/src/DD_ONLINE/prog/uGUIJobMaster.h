#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "cUIObject.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjTexture;
namespace nUserSession { class CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES; }
namespace nUserSession { class CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES; }
namespace nUserSession { class CPacket_S2C_GET_RELEASE_SKILL_LIST_RES; }
class rGUI;

// Declarations
class uGUIJobMaster;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIJobMaster : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_SERVER_WAIT = 1,
        FLOW_LOAD_WAIT = 2,
        FLOW_JOB = 3,
        FLOW_SKILL = 4,
        FLOW_ABILITY = 5,
        FLOW_PULLDOWN = 6,
        FLOW_END = 7,
    };
    enum
    {
        GMD_JM = 0,
        GMD_ABI = 1,
        GMD_JOB = 2,
    };
    enum
    {
        TAB_SKILL = 0,
        TAB_ABILITY = 1,
        TAB_JOB = 2,
        TAB_NUM = 3,
    };
    enum
    {
        REQ_FLAG_GET_JOB_LIST = 0,
        REQ_FLAG_GET_ORDER_PROGRESS = 1,
        REQ_FLAG_GET_RELEASE_SKILL = 2,
        REQ_FLAG_GET_RELEASE_ABILITY = 3,
        REQ_FLAG_NUM = 4,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_TAB = 69,
        INPUTEVENT_ADJUST_CURSOR = 70,
    };
    enum
    {
        ITEM_HEADER = 1,
        ITEM_LIST = 2,
    };
public:
    class MyDTI;
    struct stVariable;
    struct stMain;
    struct stList;
    class cListHeader;
    class cListItem;
    struct stInfo;
    struct stTask;
    class cOrder;
    struct stProgress;
    class cRelease;
    class cListInfo;
    class cListHeaderInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct stVariable
    {
    public:
        stVariable();
    public:
        s32 mParam_list_y;  // offset: 0x0
        s32 mParam_test_y;  // offset: 0x4
        s32 mParam_lvicon_x;  // offset: 0x8
        s32 mParam_pulldown_x;  // offset: 0xc
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitleSub;  // offset: 0x8
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x10
        uGUIBase::cReferenceUITab mTab;  // offset: 0x70
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x120
    };
public:
    class cListHeader : public uGUIBase::cScrollListItemBase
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
        cListHeader();
    public:
        cGUIObjMessage* mpObjMsg;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    class cListItem : public uGUIBase::cScrollListItemBase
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
    public:
        cGUIInstAnimation* mpInstAnimStamp;  // offset: 0x58
        cGUIInstAnimation* mpInstAnimUpdateIcon;  // offset: 0x60
        cGUIInstAnimation* mpInstAnimList;  // offset: 0x68
        cGUIObjMessage* mpObjMsgName;  // offset: 0x70
        cGUIObjMessage* mpObjMsgLvVal;  // offset: 0x78
        cGUIObjMessage* mpObjMsgLvUnit;  // offset: 0x80
        cGUIObjMessage* mpObjMsgMax;  // offset: 0x88
        uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x90
        uGUIBase::cReferenceUIIconSkill mSkillIcon;  // offset: 0xe8
        static MyDTI DTI;
    };
public:
    struct stTask
    {
    public:
        stTask();
    public:
        cGUIInstAnimation* mpInstAnim;  // offset: 0x0
        cGUIObjMessage* mpObjMsgExp;  // offset: 0x8
        cGUIObjMessage* mpObjMsgNowNum;  // offset: 0x10
        cGUIObjMessage* mpObjMsgSlash;  // offset: 0x18
        cGUIObjMessage* mpObjMsgMaxNum;  // offset: 0x20
        cGUIObjTexture* mpObjTexCheck;  // offset: 0x28
    };
public:
    struct stProgress
    {
    public:
        stProgress();
    public:
        u32 mTargetID;  // offset: 0x0
        u32 mTargetRank;  // offset: 0x4
        u32 mTargetNum;  // offset: 0x8
        u32 mCurrentNum;  // offset: 0xc
        u8 mConditionType;  // offset: 0x10
    };
public:
    class cRelease : public cUIObject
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
        cRelease();
    public:
        u32 mAcquirementNo;  // offset: 0x8
        u32 mAcquirementParamID;  // offset: 0xc
        u8 mJob;  // offset: 0x10
        u8 mType;  // offset: 0x11
        u8 mAcquirementLv;  // offset: 0x12
        static MyDTI DTI;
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
    public:
        uGUIJobMaster::cOrder* mpOrder;  // offset: 0x28
        u32 mId;  // offset: 0x30
        u32 mLv;  // offset: 0x34
        bool mIsUpdate;  // offset: 0x38
        bool mIsComplete;  // offset: 0x39
        static MyDTI DTI;
    };
public:
    class cListHeaderInfo : public uGUIBase::cScrollListInfoBase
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
        cListHeaderInfo();
    public:
        u32 mType;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        cGUIObjMessage* mpObjMsgJobName;  // offset: 0x8
        uGUIJobMaster::cListHeader mListHeader[3];  // offset: 0x10
        uGUIJobMaster::cListItem mListItem[9];  // offset: 0x130
        uGUIBase::cScrollList mListCtrl;  // offset: 0x1020
        uGUIBase::cReferenceUIPullDownSkill mPulldown;  // offset: 0x12d0
        uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x1960
        u32 mJobList[10];  // offset: 0x19b8
        static const u32 header_num = 3;
        static const u32 item_num = 9;
    };
public:
    struct stInfo
    {
    public:
        stInfo();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimHeader;  // offset: 0x8
        cGUIObjMessage* mpObjMsgJobName;  // offset: 0x10
        cGUIObjMessage* mpObjMsgJobCaption;  // offset: 0x18
        cGUIObjMessage* mpObjMsgSkillName;  // offset: 0x20
        cGUIObjMessage* mpObjMsgSkillLvVal;  // offset: 0x28
        cGUIObjMessage* mpObjMsgSkillLvUnit;  // offset: 0x30
        cGUIObjMessage* mpObjMsgSkillLvMax;  // offset: 0x38
        cGUIObjMessage* mpObjMsgSkillCaption;  // offset: 0x40
        cGUIObjMessage* mpObjMsgHeader;  // offset: 0x48
        cGUIObjMessage* mpObjMsgComplete;  // offset: 0x50
        cGUIObjMessage* mpObjMsgEmpty;  // offset: 0x58
        cGUIObjTexture* mpObjTexHeaderIcon;  // offset: 0x60
        cGUIObjTexture* mpObjTexStamp;  // offset: 0x68
        uGUIJobMaster::stTask mTask[3];  // offset: 0x70
        uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x100
        uGUIBase::cReferenceUIIconSkill mSkillIcon;  // offset: 0x158
    };
public:
    class cOrder : public cUIObject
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
        cOrder();
    public:
        uGUIJobMaster::stProgress mProgress[3];  // offset: 0x8
        u32 mReleaseID;  // offset: 0x44
        u8 mReleaseType;  // offset: 0x48
        u8 mReleaseLv;  // offset: 0x49
        static MyDTI DTI;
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
    uGUIJobMaster(u32 JobId, bool isHandbook);
    virtual ~uGUIJobMaster();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
private:
    void setFlowId(u32 flow_id, bool isInit);
    void setProcess(u32 process_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupJob();
    void setupSkill();
    void setupAbility();
    void addOrderInfo(MtTypedArray<cListInfo>& list, u32 type);
    void addReleaseInfo(MtTypedArray<cListInfo>& list, bool isSkill);
    void setupList(MtTypedArray<cListInfo>& list);
    void adjustTab();
    void setFlowFromTab(bool isInit);
    void adjustCursor();
    void setupInfo();
    void setupPulldown();
    void updatePulldown();
    void updateLoadWait();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    bool isEnableJob(u32 job_id);
    bool isRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestServer(u32 bit);
    void requestServerNext();
    bool requestGetJobList();
    void callbackGetJobList();
    bool requestGetJobMasterOrderProg();
    void callbackGetJobMasterOrderProg();
    bool requestReleaseSkillList();
    void callbackReleaseSkillList();
    bool requestReleaseAbilityList();
    void callbackReleaseAbilityList();
public:
    void getPacketData(nUserSession::CPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES* pPacket);
    void getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_SKILL_LIST_RES* pPacket);
    void getPacketData(nUserSession::CPacket_S2C_GET_RELEASE_ABILITY_LIST_RES* pPacket);
private:
    void eventDecide();
    void eventCancel();
    void eventClose();
    void eventAdjustTab();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustTab(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    u32 mFlowId;  // offset: 0x8d0
    bool mIsInit;  // offset: 0x8d4
    u32 mJobId;  // offset: 0x8d8
    u32 mEnableJobBit;  // offset: 0x8dc
    bool mIsHandbook;  // offset: 0x8e0
    stVariable mVar;  // offset: 0x8e4
    stMain mMain;  // offset: 0x900
    stList mList;  // offset: 0xac0
    stInfo mInfo;  // offset: 0x24a0
    u32 mRequestFlag;  // offset: 0x26b8
    MtTypedArray<cOrder> mOrderList[10];  // offset: 0x26c0
    MtTypedArray<cRelease> mSkillReleaseList;  // offset: 0x2800
    MtTypedArray<cRelease> mAbilityReleaseList;  // offset: 0x2820
    cControl* mpDecideCtrl;  // offset: 0x2840
    cControl* mpCancelCtrl;  // offset: 0x2848
    uGUIBase::cHorizontalList* mpTabCtrl;  // offset: 0x2850
    uGUIBase::cVerticalList* mpPulldownCtrl;  // offset: 0x2858
    MtStringEx<256> mTempStr;  // offset: 0x2860
public:
    static MyDTI DTI;
    static const u32 SKILL_LV_BORDER = 5;
    static const u32 ABILITY_LV_BORDER = 4;
    static const u32 ORDER_PROGRESS_NUM = 3;
};

inline void* uGUIJobMaster::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIJobMaster::setupPulldown() {
    if (this->mList.mPulldown.::uGUIBase::cReferenceUIPullDown::mIsForbid) {
        return;
    }
    if (this->mList.mPulldown.::uGUIBase::cReferenceUIPullDown::mState != static_cast<uGUIBase::cReferenceUIPullDown::STATE>(0)) {
        return;
    }
    this->mList.mPulldown.::uGUIBase::cReferenceUIPullDown::mState = static_cast<uGUIBase::cReferenceUIPullDown::STATE>(1);
}

inline uGUIJobMaster::stVariable::stVariable() {
    this->mParam_lvicon_x = 0;
    this->mParam_pulldown_x = 0;
    this->mParam_list_y = 0;
    this->mParam_test_y = 0;
}

inline uGUIJobMaster::stMain::stMain() : mpObjMsgTitleSub(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline void* uGUIJobMaster::cListHeader::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cListHeader::cListHeader() {
    this->mpObjMsg = nullptr;
    this->::uGUIBase::cScrollListItemBase::mItemType = 1;
}

inline void* uGUIJobMaster::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cListItem::cListItem() : mpObjMsgMax(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvUnit(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgLvVal(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimList(static_cast<cGUIInstAnimation*>(nullptr)), mpInstAnimUpdateIcon(static_cast<cGUIInstAnimation*>(nullptr)), mpInstAnimStamp(static_cast<cGUIInstAnimation*>(nullptr)) {
    this->::uGUIBase::cScrollListItemBase::mItemType = 2;
}

inline void* uGUIJobMaster::cOrder::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cOrder::cOrder() {
    this->mReleaseID = 0;
    this->mReleaseType = 0;
    this->mReleaseLv = 0;
}

inline void* uGUIJobMaster::cRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cRelease::cRelease() {
    this->mAcquirementLv = 0;
    this->mJob = 0;
    this->mType = 0;
    this->mAcquirementNo = 0;
    this->mAcquirementParamID = 0;
}

inline void* uGUIJobMaster::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsUpdate = false;
    this->mIsComplete = false;
    this->mId = 0;
    this->mLv = 0;
    this->mpOrder = nullptr;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 2;
}

inline void* uGUIJobMaster::cListHeaderInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIJobMaster::cListHeaderInfo::cListHeaderInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mType = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool uGUIJobMaster::isEnableJob(u32 job_id) {
    return (mEnableJobBit & (1 << job_id)) != 0;
}

inline bool uGUIJobMaster::isRequest(u32 flag) {
    return (mRequestFlag & (1 << flag)) != 0;
}

inline void uGUIJobMaster::setFlowFromTab(bool isInit) {
    switch (mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : TAB_SKILL) {
    case TAB_SKILL:
        setFlowId(FLOW_SKILL, isInit);
        break;
    case TAB_ABILITY:
        setFlowId(FLOW_ABILITY, isInit);
        break;
    case TAB_JOB:
        setFlowId(FLOW_JOB, isInit);
        break;
    }
}

inline MtAllocator* uGUIJobMaster::cListInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListInfo::DTI);
}

inline MtAllocator* uGUIJobMaster::cOrder::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cOrder::DTI);
}

inline uGUIJobMaster::stInfo::stInfo() : mpInstNull(nullptr), mpInstAnimHeader(nullptr), mpObjMsgJobName(nullptr), mpObjMsgJobCaption(nullptr), mpObjMsgSkillName(nullptr), mpObjMsgSkillLvVal(nullptr), mpObjMsgSkillLvUnit(nullptr), mpObjMsgSkillLvMax(nullptr), mpObjMsgSkillCaption(nullptr), mpObjMsgHeader(nullptr), mpObjMsgComplete(nullptr), mpObjMsgEmpty(nullptr), mpObjTexHeaderIcon(nullptr), mpObjTexStamp(nullptr) {
}

inline uGUIJobMaster::stProgress::stProgress() : mTargetID(0), mTargetRank(0), mTargetNum(0), mCurrentNum(0), mConditionType(0) {
}

inline uGUIJobMaster::stTask::stTask() : mpInstAnim(nullptr), mpObjMsgExp(nullptr), mpObjMsgNowNum(nullptr), mpObjMsgSlash(nullptr), mpObjMsgMaxNum(nullptr), mpObjTexCheck(nullptr) {
    // unproven
}

inline MtAllocator* uGUIJobMaster::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::DTI);
}

inline void uGUIJobMaster::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cListHeader::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListHeader::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cListHeader::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cListHeader::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListHeader::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListItem::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cOrder::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cOrder::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cOrder::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cOrder::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cOrder::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cRelease::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cRelease::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cRelease::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListInfo::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListInfo::DTI)->memFree(p_addr);
}

inline void* uGUIJobMaster::cListHeaderInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListHeaderInfo::DTI)->memAlloc(sz, align, ::uGUIJobMaster::cListHeaderInfo::DTI.::MtDTI::getID());
}

inline void uGUIJobMaster::cListHeaderInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIJobMaster::cListHeaderInfo::DTI)->memFree(p_addr);
}
