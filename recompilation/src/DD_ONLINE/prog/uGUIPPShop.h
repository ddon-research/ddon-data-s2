#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "cUIObject.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class rArchive;
class rGUI;
class rGUIMessage;
class uGUIPPShopBuy;
class uGUIPopDetail01;
class uGUISystemMsg;

// Declarations
class uGUIPPShop;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIPPShop : public uGUIBase
{
public:
    enum
    {
        UI_FOCUS_NONE = 0,
        UI_FOCUS_JOB = 1,
        UI_FOCUS_ITEM = 2,
        UI_FOCUS_DIALOG = 3,
    };
    enum
    {
        JOB_LIST_DISP_MAX = 10,
        JOB_LIST_INST_MAX = 12,
        ITEM_LIST_DISP_MAX = 12,
        ITEM_LIST_INST_MAX = 14,
    };
    enum
    {
        JOB_NUM = 10,
        ITEM_LIST_SYNC_MAX = 10,
        ITEM_LIST_JOB_MAX = 50,
        ITEM_LIST_TOTAL_MAX = 1000,
    };
    enum
    {
        INPUTEVENT_END = 66,
        INPUTEVENT_JOB_DECIDE = 67,
        INPUTEVENT_JOB_DENY = 68,
        INPUTEVENT_JOB_CANCEL = 69,
        INPUTEVENT_JOB_LCLICK = 70,
        INPUTEVENT_ITEM_DECIDE = 71,
        INPUTEVENT_ITEM_DENY = 72,
        INPUTEVENT_ITEM_CANCEL = 73,
        INPUTEVENT_ITEM_LCLICK = 74,
    };
public:
    class MyDTI;
    struct Variable;
    class cScrollJobDispList;
    struct JobInst;
    class cScrollItemDispList;
    struct ItemInst;
    class cJobInfo;
    class cItemInfo;
    class cItemListSync;
    class cBuyInfo;
    class cScrollItemInfoList;
    class cScrollJobInfoList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct Variable
    {
    public:
        Variable();
    public:
        f32 ItemListOfsY;  // offset: 0x0
        f32 JobListOfsY;  // offset: 0x4
        f32 JobCursorX;  // offset: 0x8
        f32 ItemCursorX;  // offset: 0xc
        f32 MouseCollisionX;  // offset: 0x10
    };
public:
    struct JobInst
    {
    public:
        JobInst();
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIInstAnimation* pInst;  // offset: 0x8
        cGUIObjMessage* pLevelNum;  // offset: 0x10
        cGUIObjMessage* pPPNum;  // offset: 0x18
        cGUIObjMessage* pPP;  // offset: 0x20
        uGUIBase::cReferenceUIIconJob mJobIcon;  // offset: 0x28
    };
public:
    struct ItemInst
    {
    public:
        ItemInst();
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIInstAnimation* pInst;  // offset: 0x8
        cGUIObjMessage* pName;  // offset: 0x10
        cGUIObjMessage* pPrice;  // offset: 0x18
        cGUIObjMessage* pStock;  // offset: 0x20
        uGUIBase::cReferenceUIIconItem mItemIcon;  // offset: 0x30
    };
public:
    class cJobInfo : public cUIObject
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
        cJobInfo(u8 id, u8 idx, u32 pp, u32 level);
        cJobInfo();
    public:
        u8 mId;  // offset: 0x8
        u8 mIdx;  // offset: 0x9
        u32 mPp;  // offset: 0xc
        u32 mLevel;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class cItemInfo : public cUIObject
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
        cItemInfo(u32 lineupId, u32 itemId, u32 price, b8 isLimit, b8 isSelect, u32 reason);
        cItemInfo();
    public:
        u32 mLineupId;  // offset: 0x8
        u32 mItemId;  // offset: 0xc
        u32 mPrice;  // offset: 0x10
        b8 mIsCountLimit;  // offset: 0x14
        b8 mIsSelectStorage;  // offset: 0x15
        u32 mUnableReason;  // offset: 0x18
        static MyDTI DTI;
    };
public:
    class cItemListSync : public cUIObject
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
        cItemListSync(u8 idx, MtTypedArray<uGUIPPShop::cItemInfo>* plist);
    private:
        cItemListSync();
    public:
        u8 mIdx;  // offset: 0x8
        MtTypedArray<uGUIPPShop::cItemInfo>* mpList;  // offset: 0x10
        static MyDTI DTI;
    };
public:
    class cBuyInfo : public cUIObject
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
        cBuyInfo(u8 jobId, u32 lineupId, u8 num, u8 storageType, u32 price);
        cBuyInfo();
    public:
        u8 mJobId;  // offset: 0x8
        u32 mLineupId;  // offset: 0xc
        u8 mNum;  // offset: 0x10
        u8 mStorageType;  // offset: 0x11
        u32 mPrice;  // offset: 0x14
        static MyDTI DTI;
    };
public:
    class cScrollItemInfoList : public uGUIBase::cScrollListInfoBase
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
        cScrollItemInfoList();
        cScrollItemInfoList(f32 Top, f32 Bottom);
        virtual ~cScrollItemInfoList() {}
    public:
        uGUIPPShop::cItemInfo* mpItemInfo;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    class cScrollJobInfoList : public uGUIBase::cScrollListInfoBase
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
        cScrollJobInfoList();
        cScrollJobInfoList(f32 Top, f32 Bottom);
        virtual ~cScrollJobInfoList() {}
    public:
        uGUIPPShop::cJobInfo* mpJobInfo;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    class cScrollJobDispList : public uGUIBase::cScrollListItemBase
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
        cScrollJobDispList();
        virtual ~cScrollJobDispList() {}
    public:
        s32 mIndex;  // offset: 0x58
        uGUIPPShop::JobInst mInst;  // offset: 0x60
        static MyDTI DTI;
    };
public:
    class cScrollItemDispList : public uGUIBase::cScrollListItemBase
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
        cScrollItemDispList();
        virtual ~cScrollItemDispList();
    public:
        s32 mIndex;  // offset: 0x58
        uGUIPPShop::ItemInst mInst;  // offset: 0x60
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
    virtual bool loadResource();  // vtable slot 76
    virtual void updatePtr();  // vtable slot 17
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void adjustScale();  // vtable slot 84
    uGUIPPShop();
    virtual ~uGUIPPShop();
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void initPPShop();
    void setupPPShop();
    void setupJobList(u8 idx);
    void setupItemList(u8 idx);
    void setupContextJobInfo();
    cJobInfo* getJobInfo(u8 jobId);
    cJobInfo* getCurrentJobInfo();
    void reloadJobPlayPoint();
    void reloadJobPlayPointInst();
    void setupShopLineup(u8 idx);
    void reloadShopLineup();
    void setupScrollItemDisp(cScrollItemDispList* pDisp, cScrollItemInfoList* pInfo);
    cItemInfo* getCurrentItemInfo();
    bool isBuyCheck();
    void updateWait();
    void updateMove();
    void updateEnd();
    void updateJobList();
    void updateItemList();
    void setupFocus(s32 focus);
    void shiftJobList();
    void shiftItemList();
    void shiftBuyDialog();
    bool requestPlayPoint();
    void callbackPlayPoint();
    bool requestShopLineup();
    void callbackShopLineup();
    void startBuyRequest();
    void addBuyRequest(cJobInfo* pJob, cItemInfo* pItem, u8 num, u8 storageType);
    bool requestShopBuy();
    void callbackShopBuy();
    void updateJobListCursor(b8 isOperate);
    void updateItemListCursor(b8 isOperate);
    void updateScrollJobListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index);
    void updateScrollJobListHide(uGUIBase::cScrollListItemBase* pDispItem);
    void updateScrollItemListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index);
    void updateScrollItemListHide(uGUIBase::cScrollListItemBase* pDispItem);
    s32 getJobListInstNo();
    s32 getItemListInstNo();
    void updateDialog();
    bool isMoveDialog();
    void setupItemDetail(u32 ItemId);
    void updateItemDetail();
    void clearItemListSync();
    void eraseItemListSync(u8 idx);
    bool isItemListSync(u8 idx);
    u32 getItemListSyncNum(u8 idx);
    void reqBuyAnnounce();
    void reqNoBuyAnnounce();
    void updateGuide();
    void updateIndicator();
    u32 evCtrlClose(cControl::Message* pMsg);
    u32 evCtrlJobDecide(cControl::Message* pMsg);
    u32 evCtrlJobCancel(cControl::Message* pMsg);
    u32 evCtrlJobLClick(cControl::Message* pMsg);
    u32 evCtrlItemDecide(cControl::Message* pMsg);
    u32 evCtrlItemCancel(cControl::Message* pMsg);
    u32 evCtrlItemLClick(cControl::Message* pMsg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    rArchive* mpShopBuyRes;  // offset: 0x8d8
    rArchive* mpItem01Res;  // offset: 0x8e0
    cControl* mpJobControl;  // offset: 0x8e8
    cControl* mpItemControl;  // offset: 0x8f0
    uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x8f8
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x950
    uGUIPPShopBuy* mpBuyDialog;  // offset: 0x9e8
    uGUISystemMsg* mpConfirmDialog;  // offset: 0x9f0
    uGUISystemMsg* mpEndDialog;  // offset: 0x9f8
    uGUIPopDetail01* mpPopDetail;  // offset: 0xa00
    uGUIBase::cScrollList mJobScrollbar;  // offset: 0xa10
    uGUIBase::cScrollList mItemScrollbar;  // offset: 0xcc0
    Variable mVariableList;  // offset: 0xf70
    cGUIInstNull* mpJobScroll;  // offset: 0xf88
    cGUIInstNull* mpItemScroll;  // offset: 0xf90
    cGUIInstNull* mpDialogNull;  // offset: 0xf98
    cGUIInstNull* mpDetailNull;  // offset: 0xfa0
    cGUIObjPolygon* mpJobListCollision;  // offset: 0xfa8
    cGUIObjPolygon* mpItemListCollision;  // offset: 0xfb0
    cScrollJobDispList mJobInst[12];  // offset: 0xfb8
    cScrollItemDispList mItemInst[14];  // offset: 0x1a40
    MtTypedArray<cJobInfo> mJobInfo;  // offset: 0x3720
    MtTypedArray<cItemInfo> mItemInfo[10];  // offset: 0x3740
    MtTypedArray<cItemListSync> mItemSyncList;  // offset: 0x3880
    cItemListSync* mpCurrentSync;  // offset: 0x38a0
    u32 mRequestJobId;  // offset: 0x38a8
    MtTypedArray<cBuyInfo> mBuyList;  // offset: 0x38b0
    cJobInfo* mpCurrentJob;  // offset: 0x38d0
    s32 mFocus;  // offset: 0x38d8
    u8 mJobIdx;  // offset: 0x38dc
    u32 mJobListNum;  // offset: 0x38e0
    u32 mItemListNum;  // offset: 0x38e4
    f32 mJobListBaseY;  // offset: 0x38e8
    f32 mItemListBaseY;  // offset: 0x38ec
    u32 mJobLevelCap;  // offset: 0x38f0
public:
    static MyDTI DTI;
};

inline void* uGUIPPShop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::Variable::Variable() {
    this->MouseCollisionX = 0.0f;
    this->JobCursorX = 0.0f;
    this->ItemCursorX = 0.0f;
    this->ItemListOfsY = 0.0f;
    this->JobListOfsY = 0.0f;
}

inline void* uGUIPPShop::cScrollJobDispList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cScrollJobDispList::cScrollJobDispList() : mIndex(0) {
}

inline void* uGUIPPShop::cScrollItemDispList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cScrollItemDispList::cScrollItemDispList() : mIndex(0) {
}

inline uGUIPPShop::cScrollItemDispList::~cScrollItemDispList() {
}

inline void* uGUIPPShop::cJobInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cJobInfo::cJobInfo() {
    this->mId = 0;
    this->mIdx = 0;
    this->mPp = 0;
    this->mLevel = 0;
}

inline void* uGUIPPShop::cItemInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cItemInfo::cItemInfo() {
    this->mUnableReason = 0;
    this->mIsCountLimit = false;
    this->mIsSelectStorage = false;
    this->mPrice = 0;
    this->mLineupId = 0;
    this->mItemId = 0;
}

inline void* uGUIPPShop::cItemListSync::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cItemListSync::cItemListSync() {
    this->mIdx = 0;
    this->mpList = nullptr;
}

inline void* uGUIPPShop::cBuyInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cBuyInfo::cBuyInfo() {
    this->mJobId = 0;
    this->mLineupId = 0;
    this->mNum = 0;
    this->mStorageType = 0;
    this->mPrice = 0;
}

inline void* uGUIPPShop::cScrollItemInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cScrollItemInfoList::cScrollItemInfoList() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mpItemInfo = nullptr;
}

inline void* uGUIPPShop::cScrollJobInfoList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPPShop::cScrollJobInfoList::cScrollJobInfoList() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mpJobInfo = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "cPlayPointInfo.h"
#include "uGUIPopDetail01.h"

inline uGUIPPShop::cItemInfo* uGUIPPShop::getCurrentItemInfo() {
    if (mpItemControl != nullptr) {
        cScrollItemInfoList* pInfo = static_cast<cScrollItemInfoList*>(mItemScrollbar.getInfo(mpItemControl->getCurrentPos()));
        if (pInfo != nullptr) {
            return pInfo->mpItemInfo;
        }
    }
    return nullptr;
}

inline uGUIPPShop::cJobInfo* uGUIPPShop::getCurrentJobInfo() {
    if (mpJobControl != nullptr) {
        cScrollJobInfoList* pInfo = static_cast<cScrollJobInfoList*>(mJobScrollbar.getInfo(mpJobControl->getCurrentPos()));
        if (pInfo != nullptr) {
            return pInfo->mpJobInfo;
        }
    }
    return nullptr;
}

inline s32 uGUIPPShop::getItemListInstNo() {
    s32 pos = mpItemControl != nullptr ? mpItemControl->getCurrentPos() : 0;
    for (u32 i = 0; i < ITEM_LIST_INST_MAX; i++) {
        if (mItemInst[i].mIndex == pos) {
            return i;
        }
    }
    return -1;
}

inline u32 uGUIPPShop::getItemListSyncNum(u8 idx) {
    for (u32 i = 0; i < mItemSyncList.length(); i++) {
        if (mItemSyncList[i]->mIdx == idx) {
            return mItemSyncList[i]->mpList->length();
        }
    }
    return 0;
}

inline uGUIPPShop::cJobInfo* uGUIPPShop::getJobInfo(u8 jobId) {
    for (u8 i = 0; i < mJobInfo.length(); i++) {
        cJobInfo* pInfo = mJobInfo[i];
        if (pInfo != nullptr && pInfo->mId == jobId) {
            return pInfo;
        }
    }
    return nullptr;
}

inline s32 uGUIPPShop::getJobListInstNo() {
    s32 pos = mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0;
    for (u32 i = 0; i < JOB_LIST_INST_MAX; i++) {
        if (mJobInst[i].mIndex == pos) {
            return i;
        }
    }
    return -1;
}

inline bool uGUIPPShop::isBuyCheck() {
    cItemInfo* pItem = getCurrentItemInfo();
    if (pItem == nullptr) {
        return false;
    }
    cJobInfo* pJob = getCurrentJobInfo();
    if (pJob == nullptr) {
        return false;
    }
    if (pJob->mLevel < mJobLevelCap) {
        return false;
    }
    if (pItem->mUnableReason != 0) {
        return false;
    }
    if (pJob->mPp < pItem->mPrice) {
        return false;
    }
    return true;
}

inline bool uGUIPPShop::isItemListSync(u8 idx) {
    for (u32 i = 0; i < mItemSyncList.length(); i++) {
        if (mItemSyncList[i]->mIdx == idx) {
            return true;
        }
    }
    return false;
}

inline void uGUIPPShop::reloadJobPlayPoint() {
    cPlayPointInfo* pPP = sGame::getInstance()->getPlayPointInfo();
    if (pPP == nullptr) {
        return;
    }
    MtTypedArray<cPlayPointInfo::cPlayPoint>& list = pPP->getPlayPointList();
    for (u32 i = 0; i < list.length(); i++) {
        cJobInfo* pInfo = getJobInfo(list[i]->mJobId);
        if (pInfo != nullptr) {
            pInfo->mPp = list[i]->mPlayPoint;
        }
    }
}

inline void uGUIPPShop::reloadShopLineup() {
    for (u32 i = 0; i < 14; i++) {
        if (mItemInst[i].mIndex >= 0 && mItemInst[i].mIndex < mItemScrollbar.length()) {
            cScrollItemInfoList* pInfo = static_cast<cScrollItemInfoList*>(mItemScrollbar.getInfo(mItemInst[i].mIndex));
            setupScrollItemDisp(&mItemInst[i], pInfo);
        }
    }
}

inline void uGUIPPShop::setupFocus(s32 focus) {
    mFocus = focus;
    switch (focus) {
    case UI_FOCUS_JOB:
        if (mpJobControl != nullptr) { mpJobControl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpItemControl != nullptr) { mpItemControl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpJobControl != nullptr) { mpJobControl->setFocus(true); }
        if (mpItemControl != nullptr) { mpItemControl->setFocus(true); }
        break;
    case UI_FOCUS_ITEM:
        if (mpJobControl != nullptr) { mpJobControl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpItemControl != nullptr) { mpItemControl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpJobControl != nullptr) { mpJobControl->setFocus(true); }
        if (mpItemControl != nullptr) { mpItemControl->setFocus(true); }
        break;
    case UI_FOCUS_DIALOG:
        if (mpJobControl != nullptr) { mpJobControl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpItemControl != nullptr) { mpItemControl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpJobControl != nullptr) { mpJobControl->setFocus(false); }
        if (mpItemControl != nullptr) { mpItemControl->setFocus(false); }
        break;
    }
}

inline void uGUIPPShop::setupItemDetail(u32 ItemId) {
    if (mpPopDetail == nullptr) {
        return;
    }
    mpPopDetail->setDraw(false);
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(ItemId);
    if (pParam != nullptr) {
        mpPopDetail->setItemParam(nullptr, pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
        mpPopDetail->setDraw(true);
    }
}

inline void uGUIPPShop::startBuyRequest() {
    if (mBuyList.length() != 0) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIPPShop::requestShopBuy);
            mServerCommandStatusRsv = cNetGameServer::COM_PLAY_POINT_SHOP_BUY;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIPPShop::callbackShopBuy);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIPPShop::requestShopBuy);
            mServerCommandStatus = cNetGameServer::COM_PLAY_POINT_SHOP_BUY;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIPPShop::callbackShopBuy);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    }
}

inline void uGUIPPShop::updateIndicator() {
    if (isRequestServerMove()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
    }
}

inline void uGUIPPShop::updateItemList() {
    uGUIBase::cReferenceUIVlCursor* pCur = mJobScrollbar.getCursor();
    if (pCur->getPosition() != pCur->getPosTarget()) {
        pCur->update();
    }
}

inline void uGUIPPShop::updateItemListCursor(b8 isOperate) {
    uGUIBase::cReferenceUIVlCursor* pCur = mItemScrollbar.getCursor();
    if (isOperate) {
        s32 idx = getItemListInstNo();
        if (idx >= 0) {
            pCur->setCtrlPos(mpItemControl != nullptr ? mpItemControl->getCurrentPos() : 0, false);
            if (mItemInst[idx].mInst.pInst != nullptr) {
                mItemScrollbar.setFocusCursor(true);
            }
        }
    } else {
        mItemScrollbar.setFocusCursor(false);
    }
}

inline void uGUIPPShop::updateJobList() {
    uGUIBase::cReferenceUIVlCursor* pCur = mItemScrollbar.getCursor();
    if (pCur->getPosition() != pCur->getPosTarget()) {
        pCur->update();
    }
}

inline void uGUIPPShop::updateJobListCursor(b8 isOperate) {
    uGUIBase::cReferenceUIVlCursor* pCur = mJobScrollbar.getCursor();
    if (isOperate) {
        s32 idx = getJobListInstNo();
        if (idx >= 0) {
            pCur->setCtrlPos(mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0, false);
            if (mJobInst[idx].mInst.pInst != nullptr) {
                mJobScrollbar.setFocusCursor(true);
            }
        }
    } else {
        mJobScrollbar.setFocusCursor(false);
        s32 idx = getJobListInstNo();
        if (idx >= 0) {
            pCur->setCtrlPos(mpJobControl != nullptr ? mpJobControl->getCurrentPos() : 0, false);
            pCur->setVisible(true);
        }
    }
}

inline uGUIPPShop::ItemInst::ItemInst() : pNull(nullptr), pInst(nullptr), pName(nullptr), pPrice(nullptr), pStock(nullptr) {
}

inline uGUIPPShop::JobInst::JobInst() : pNull(nullptr), pInst(nullptr), pLevelNum(nullptr), pPPNum(nullptr), pPP(nullptr) {
}

inline uGUIPPShop::cBuyInfo::cBuyInfo(u8 jobId, u32 lineupId, u8 num, u8 storageType, u32 price) : mJobId(jobId), mLineupId(lineupId), mNum(num), mStorageType(storageType), mPrice(price) {
}

inline MtAllocator* uGUIPPShop::cBuyInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIPPShop::cItemInfo::cItemInfo(u32 lineupId, u32 itemId, u32 price, b8 isLimit, b8 isSelect, u32 reason) : mLineupId(lineupId), mItemId(itemId), mPrice(price), mIsCountLimit(isLimit), mIsSelectStorage(isSelect), mUnableReason(reason) {
}

inline MtAllocator* uGUIPPShop::cItemInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIPPShop::cItemListSync::cItemListSync(u8 idx, MtTypedArray<uGUIPPShop::cItemInfo>* plist) : mIdx(idx), mpList(plist) {
}

inline uGUIPPShop::cJobInfo::cJobInfo(u8 id, u8 idx, u32 pp, u32 level) : mId(id), mIdx(idx), mPp(pp), mLevel(level) {
}

inline MtAllocator* uGUIPPShop::cJobInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIPPShop::cScrollItemInfoList::cScrollItemInfoList(f32 Top, f32 Bottom) : uGUIBase::cScrollListInfoBase(Top, Bottom) {
    mpItemInfo = nullptr;
}

inline MtAllocator* uGUIPPShop::cScrollItemInfoList::getAllocator() {
    
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIPPShop::cScrollJobInfoList::cScrollJobInfoList(f32 Top, f32 Bottom) : uGUIBase::cScrollListInfoBase(Top, Bottom) {
    mpJobInfo = nullptr;
}

inline MtAllocator* uGUIPPShop::cScrollJobInfoList::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* uGUIPPShop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::DTI)->memAlloc(sz, align, ::uGUIPPShop::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cScrollJobDispList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollJobDispList::DTI)->memAlloc(sz, align, ::uGUIPPShop::cScrollJobDispList::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cScrollJobDispList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollJobDispList::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cScrollItemDispList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollItemDispList::DTI)->memAlloc(sz, align, ::uGUIPPShop::cScrollItemDispList::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cScrollItemDispList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollItemDispList::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cJobInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cJobInfo::DTI)->memAlloc(sz, align, ::uGUIPPShop::cJobInfo::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cJobInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cJobInfo::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cItemInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cItemInfo::DTI)->memAlloc(sz, align, ::uGUIPPShop::cItemInfo::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cItemInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cItemInfo::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cItemListSync::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cItemListSync::DTI)->memAlloc(sz, align, ::uGUIPPShop::cItemListSync::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cItemListSync::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cItemListSync::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cBuyInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cBuyInfo::DTI)->memAlloc(sz, align, ::uGUIPPShop::cBuyInfo::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cBuyInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cBuyInfo::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cScrollItemInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollItemInfoList::DTI)->memAlloc(sz, align, ::uGUIPPShop::cScrollItemInfoList::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cScrollItemInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollItemInfoList::DTI)->memFree(p_addr);
}

inline void* uGUIPPShop::cScrollJobInfoList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollJobInfoList::DTI)->memAlloc(sz, align, ::uGUIPPShop::cScrollJobInfoList::DTI.::MtDTI::getID());
}

inline void uGUIPPShop::cScrollJobInfoList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShop::cScrollJobInfoList::DTI)->memFree(p_addr);
}
