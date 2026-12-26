#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Achievement.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class CDataAchieveRewardCommon;
class CDataAchievementIdentifier;
class CDataAchievementProgress;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector2;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjColorAdjust;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
class cGUIObjTextureRef;
class cGUIObjTextureSet;
class cGUIObject;
class rGUI;
class rGUIMessage;
class uGUISystemMsg;

// Declarations
class uGUIAchievement;

// Type aliases from DWARF
using AchieveRewardCommonVec = MtTypedArray<CDataAchieveRewardCommon>;
using CAchievementIdentifier = CDataAchievementIdentifier;
using CAchievementProgress = CDataAchievementProgress;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIAchievement : public uGUIBase
{
public:
    enum
    {
        FILTER_UNCOMPLETE = 0,
        FILTER_COMPLETE = 1,
        FILTER_NONE = 2,
        FILTER_NUM = 3,
    };
    enum
    {
        MODE_NORMAL = 0,
        MODE_REWARD = 1,
    };
    enum
    {
        FLOW_NONE = 0,
        FLOW_WAIT_SERVER = 1,
        FLOW_INIT = 2,
        FLOW_CATE = 3,
        FLOW_LIST = 4,
        FLOW_FILTER = 5,
        FLOW_END = 6,
    };
    enum
    {
        HEAD_CATE = 0,
        HEAD_REWARD = 1,
        HEAD_NUM = 2,
    };
    enum
    {
        CATE_ADV = 0,
        CATE_BATTLE = 1,
        CATE_GROW = 2,
        CATE_COLLECT = 3,
        CATE_OTHER = 4,
        CATE_REWARD_TOP = 5,
        CATE_WALL = 5,
        CATE_FURNITURE = 6,
        CATE_NUM = 7,
    };
    enum
    {
        REQ_FLAG_GET_PROGRESS_LIST = 0,
        REQ_FLAG_GET_REWARD_LIST = 1,
        REQ_FLAG_GET_FURNITURE_REWARD_LIST = 2,
        REQ_FLAG_GET_RECEIVABLE_REWARD_LIST = 3,
        REQ_FLAG_RECEIVE_REWARD = 4,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_MENU = 67,
        INPUTEVENT_CANCEL = 68,
        INPUTEVENT_START_BTN = 69,
        INPUTEVENT_CLOSE = 70,
        INPUTEVENT_ADJUST_CURSOR = 71,
    };
    enum
    {
        REWARD_TYPE_NONE = 0,
        REWARD_TYPE_WALL_PAPER = 1,
        REWARD_TYPE_FURNITURE = 2,
    };
public:
    class MyDTI;
    struct stMain;
    struct stCateList;
    class cCateItem;
    struct stList;
    class cListItem;
    class cCateInfo;
    class cListInfo;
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
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitleSub;  // offset: 0x8
        cGUIObjMessage* mpObjMsgCategory;  // offset: 0x10
        cGUIObjMessage* mpObjMsgPerVal;  // offset: 0x18
        cGUIObjMessage* mpObjMsgPerUnit;  // offset: 0x20
        cGUIObjMessage* mpObjMsgExp;  // offset: 0x28
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x30
        cGUIObjTexture* mpObjTexIcon;  // offset: 0x38
        cGUIObjTexture* mpObjTexGauge;  // offset: 0x40
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x48
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0xa0
    };
public:
    class cCateItem : public uGUIBase::cScrollListItemBase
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
        cCateItem();
        virtual ~cCateItem() {}
    public:
        cGUIInstAnimation* mpInstAnimGetIcon;  // offset: 0x58
        cGUIObjMessage* mpObjMsg;  // offset: 0x60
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
        cGUIInstAnimation* mpInstAnimIcon;  // offset: 0x58
        cGUIInstAnimation* mpInstAnimIconRef;  // offset: 0x60
        cGUIInstAnimation* mpInstAnimGauge;  // offset: 0x68
        cGUIInstAnimation* mpInstAnimMsg;  // offset: 0x70
        cGUIInstAnimation* mpInstAnimGetIcon;  // offset: 0x78
        cGUIInstAnimation* mpInstAnimGetStatus;  // offset: 0x80
        cGUIObjMessage* mpObjMsgName;  // offset: 0x88
        cGUIObjMessage* mpObjMsgExp;  // offset: 0x90
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x98
        cGUIObjMessage* mpObjMsgGetStatus;  // offset: 0xa0
        cGUIObjTexture* mpObjTexIcon00;  // offset: 0xa8
        cGUIObjTexture* mpObjTexIcon01;  // offset: 0xb0
        cGUIObjTextureSet* mpObjTexIconLight;  // offset: 0xb8
        cGUIObjColorAdjust* mpObjColIcon00;  // offset: 0xc0
        cGUIObjColorAdjust* mpObjColIcon01;  // offset: 0xc8
        cGUIObjTexture* mpObjTexGauge;  // offset: 0xd0
        cGUIObjTextureRef* mpObjTexRewardIcon;  // offset: 0xd8
        uGUIBase::cReferenceUIIconItem mItemIcon;  // offset: 0xe0
        static MyDTI DTI;
    };
public:
    class cCateInfo : public uGUIBase::cScrollListInfoBase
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
        cCateInfo();
        virtual ~cCateInfo() {}
    public:
        MT_CTSTR mpName;  // offset: 0x28
        bool mIsReceiveEnable;  // offset: 0x30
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
        void updateTexLoad();
        bool isComplete();
    public:
        uGUIBase::cTexArcLoader* mpLoader;  // offset: 0x28
        u32 mCategory;  // offset: 0x30
        u32 mRewardId;  // offset: 0x34
        u32 mItemId;  // offset: 0x38
        u32 mSortId;  // offset: 0x3c
        u32 mMsgIndex;  // offset: 0x40
        u32 mNum;  // offset: 0x44
        u32 mMax;  // offset: 0x48
        s32 mTrophyFrame;  // offset: 0x4c
        u8 mRewardType;  // offset: 0x50
        bool mIsLoading;  // offset: 0x51
        bool mIsReceived;  // offset: 0x52
        bool mIsReceiveEnable;  // offset: 0x53
        static MyDTI DTI;
    };
public:
    struct stCateList
    {
    public:
        stCateList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        uGUIAchievement::cCateItem mHeader[2];  // offset: 0x8
        uGUIAchievement::cCateItem mList[7];  // offset: 0xd8
        uGUIBase::cScrollList mListCtrl;  // offset: 0x3b0
        s32 mListHeight;  // offset: 0x660
        s32 mHeadHeight;  // offset: 0x664
        s32 mListToHead;  // offset: 0x668
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIObjMessage* mpObjMsgNotice;  // offset: 0x0
        cGUIObjPolygon* mpObjPolyMaskTop;  // offset: 0x8
        cGUIObjPolygon* mpObjPolyMaskCenter;  // offset: 0x10
        cGUIObjPolygon* mpObjPolyMaskBottom;  // offset: 0x18
        uGUIAchievement::cListItem mList[8];  // offset: 0x20
        uGUIBase::cScrollList mListCtrl;  // offset: 0x1320
        MtVector2 mPointerPos;  // offset: 0x15d0
        f32 mListTop;  // offset: 0x15d8
        f32 mListOffset;  // offset: 0x15dc
        MtTypedArray<uGUIBase::cTexArcLoader> mWallPaperTexLoader;  // offset: 0x15e0
        static const u32 list_num = 8;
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
    uGUIAchievement();
    virtual ~uGUIAchievement();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void updatePtr();  // vtable slot 17
    virtual void kill();  // vtable slot 16
    void setRewardMode();
private:
    void setFlowId(u32 flow_id, bool is_create_list, bool is_keep_pos);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void init();
    void setupCate();
    void setupCateHeader(u32 index, MT_CTSTR pName, s32& top_pos, s32& list_pos);
    void setupCateItem(u32 index, MT_CTSTR pName, s32& top_pos, s32& list_pos, bool isReceiveEnable);
    void adjustCateCursor();
    void decideCate(bool is_create_list);
    void cancelCate();
    void clearList();
    void createList(bool is_keep_pos);
    const CAchievementProgress* getAchieveProgress(const CAchievementIdentifier& identifier);
    s32 getTrophyFrame(u32 trophy);
    void adjustListCursor();
    void decideList();
    void cancelList();
    void setupCateItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideCateItem(uGUIBase::cScrollListItemBase* pItemBase);
    cCateInfo* getCateInfo(u32 index);
    cCateInfo* getCateInfo();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    void setupFilter();
    void updateFilter();
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    bool isCompleteRequest();
    void requestNext();
    void requestServer(u32 next_flow_id, bool is_init);
    bool requestGetProgressList();
    void callbackGetProgressList();
    bool requestGetRewardList();
    void callbackGetRewardList();
    bool requestGetFurnitureRewardList();
    void callbackGetFurnitureRewardList();
    bool requestGetReceiveableRewardList();
    void callbackGetReceiveableRewardList();
    bool requestReceiveReward();
    void callbackReceiveReward();
    void setupReceiveEnableList(const AchieveRewardCommonVec& list);
    bool isReceiveEnable(const AchieveRewardCommonVec& list, u32 id);
    void eventDecide();
    void eventMenu();
    void eventCancel();
    void eventStart();
    void eventClose();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlMenu(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlStart(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    bool evCtrlListClick(cControl::Message* msg);
    void setCtrlFocus(cControl* pCtrl, bool isFocus);
    s32 getCtrlPos(cControl*);
    s32 getCtrlLocate(uGUIBase::cVerticalList*);
    void setObjFrame(cGUIObject* pObj, f32 frame);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getMenuCmnMsg(u32 index);
    MT_CTSTR getInfoMsg(u32 id);
    MT_CTSTR getCateMsg(u32 index);
    MT_CTSTR getCmnMsg(u32);
    MT_CTSTR getWallPaperName(u32 index);
    MT_CTSTR getWallPaperInfo(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    rGUIMessage* mpGMDMenuCmn;  // offset: 0x8d8
    rGUIMessage* mpGMDInfoRes;  // offset: 0x8e0
    rGUIMessage* mpGMDCateRes;  // offset: 0x8e8
    rGUIMessage* mpGMDWallPaperNameRes;  // offset: 0x8f0
    rGUIMessage* mpGMDWallPaperInfoRes;  // offset: 0x8f8
    cGUIInstNull* mpInstNull;  // offset: 0x900
    u32 mFilter;  // offset: 0x908
    u32 mMode;  // offset: 0x90c
    u32 mRequestFlag;  // offset: 0x910
    u32 mFlowId;  // offset: 0x914
    u32 mNextFlowId;  // offset: 0x918
    bool mIsNextInit;  // offset: 0x91c
    stMain mMain;  // offset: 0x920
    stCateList mCate;  // offset: 0xa60
    stList mList;  // offset: 0x10d0
    cControl* mpDecideCtrl;  // offset: 0x26d0
    cControl* mpMenuCtrl;  // offset: 0x26d8
    cControl* mpCancelCtrl;  // offset: 0x26e0
    AchieveRewardCommonVec mReceiveEnableWallPaperList;  // offset: 0x26e8
    AchieveRewardCommonVec mReceiveEnableFurnitureList;  // offset: 0x2708
    AchieveRewardCommonVec mReceiveList;  // offset: 0x2728
    MtStringEx<256> mTempStr;  // offset: 0x2748
    uGUISystemMsg* mpSystemMsg;  // offset: 0x2850
public:
    static MyDTI DTI;
};

inline void* uGUIAchievement::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIAchievement::cCateItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIAchievement::cCateItem::cCateItem() {
    this->mpObjMsg = nullptr;
    this->mpInstAnimGetIcon = nullptr;
}

inline void* uGUIAchievement::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIAchievement::cCateInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIAchievement::cCateInfo::cCateInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mpName = nullptr;
    this->mIsReceiveEnable = false;
}

inline void* uGUIAchievement::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIAchievement::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mRewardType = 0;
    this->mIsLoading = false;
    this->mIsReceived = false;
    this->mIsReceiveEnable = false;
    this->mMax = 0;
    this->mTrophyFrame = 0;
    this->mMsgIndex = 0;
    this->mNum = 0;
    this->mItemId = 0;
    this->mSortId = 0;
    this->mCategory = 0;
    this->mRewardId = 0;
    this->mpLoader = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline uGUIAchievement::cListItem::cListItem() : mpInstAnimIcon(nullptr), mpInstAnimIconRef(nullptr), mpInstAnimGauge(nullptr), mpInstAnimMsg(nullptr), mpInstAnimGetIcon(nullptr), mpInstAnimGetStatus(nullptr), mpObjMsgName(nullptr), mpObjMsgExp(nullptr), mpObjMsgNum(nullptr), mpObjMsgGetStatus(nullptr), mpObjTexIcon00(nullptr), mpObjTexIcon01(nullptr), mpObjTexIconLight(nullptr), mpObjColIcon00(nullptr), mpObjColIcon01(nullptr), mpObjTexGauge(nullptr), mpObjTexRewardIcon(nullptr) {
    // unproven
}

__attribute__((used)) inline uGUIAchievement::stList::stList() : mpObjMsgNotice(nullptr), mpObjPolyMaskTop(nullptr), mpObjPolyMaskCenter(nullptr), mpObjPolyMaskBottom(nullptr), mPointerPos(MtVector2::Zero), mListTop(0.0f), mListOffset(0.0f) {
    // unproven
        mWallPaperTexLoader.setAutoDelete(true);
}

inline void uGUIAchievement::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIAchievement::DTI)->memFree(p_addr);
}

inline void uGUIAchievement::clearList() {
    this->mList.mListCtrl.::uGUIBase::cScrollList::clearInfo();
    this->mList.mListCtrl.::uGUIBase::cScrollList::clear();
}

inline void* uGUIAchievement::cCateItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cCateItem::DTI)->memAlloc(sz, align, ::uGUIAchievement::cCateItem::DTI.::MtDTI::getID());
}

inline void uGUIAchievement::cCateItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cCateItem::DTI)->memFree(p_addr);
}

inline void uGUIAchievement::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIAchievement::cCateInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cCateInfo::DTI)->memAlloc(sz, align, ::uGUIAchievement::cCateInfo::DTI.::MtDTI::getID());
}

inline void uGUIAchievement::cCateInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cCateInfo::DTI)->memFree(p_addr);
}

inline void* uGUIAchievement::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cListInfo::DTI)->memAlloc(sz, align, ::uGUIAchievement::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIAchievement::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIAchievement::cListInfo::DTI)->memFree(p_addr);
}
