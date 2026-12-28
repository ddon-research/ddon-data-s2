#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "uGUIBase.h"
#include "uGUIServerUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjNull;
class cGUIObjPolygon;
class cGUIObjTexture;
class cGUIObjTextureSet;
class rGUI;
class rGUIMessage;
class uGUIPopDetail01;

// Declarations
class uGUIServerUITimeEvent;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using b8 = bool;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIServerUITimeEvent : public uGUIServerUIBase
{
public:
    enum
    {
        MENU_LIST_DISP_MAX = 21,
        MENU_LIST_MAX = 23,
        INFO_REWARD_MAX = 18,
    };
    enum
    {
        MGR_ID_MENU = 0,
        MGR_ID_INFO = 1,
        MGR_ID_CLOSE = 2,
    };
    enum
    {
        CONTROL_CATEGORY_TIME_EVENT = 0,
    };
    enum
    {
        INFO_LIST_CATEGORY_ACHIEVE = 0,
        INFO_LIST_CATEGORY_NUM = 1,
    };
    enum
    {
        TIME_EVENT_STATE_MENU = 0,
        TIME_EVENT_STATE_INFO = 1,
    };
    enum
    {
        TIME_EVENT_LIST_MENU = 0,
        TIME_EVENT_LIST_INFO = 1,
        TIME_EVENT_LIST_NUM = 2,
    };
    enum
    {
        INPUTEVENT_END = 66,
        INPUTEVENT_SHIFT_MENU = 67,
        INPUTEVENT_SHIFT_INFO = 68,
        INPUTEVENT_CURSOR_UD_INFO = 69,
    };
public:
    class MyDTI;
    class cScrollMenuDispList;
    struct MenuList;
    struct InfoData;
    struct RewardData;
    class cScrollMenuItemList;
    class cScrollInfoItemList;
    class cScrollInfoDispList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct MenuList
    {
    public:
        void clear();
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIInstAnimation* pInst;  // offset: 0x8
        cGUIObjNull* pPointer;  // offset: 0x10
        cGUIObjMessage* pName;  // offset: 0x18
        cGUIInstAnimation* pStamp;  // offset: 0x20
    };
public:
    struct InfoData
    {
    public:
        void clear();
    public:
        cGUIInstNull* pRoot;  // offset: 0x0
        cGUIObjMessage* pName;  // offset: 0x8
        cGUIInstAnimation* pStamp;  // offset: 0x10
        cGUIObjMessage* pPeriod;  // offset: 0x18
        cGUIInstNull* pCaption;  // offset: 0x20
        cGUIObjNull* pCaptionPointer;  // offset: 0x28
        cGUIObjMessage* pCaptionMsg;  // offset: 0x30
        cGUIObjTexture* pCaptionBg;  // offset: 0x38
        cGUIObjTextureSet* pCaptionBottom;  // offset: 0x40
        f32 CaptionBgSizeY;  // offset: 0x48
        f32 CaptionBottomY;  // offset: 0x4c
        cGUIInstNull* pAchieve;  // offset: 0x50
        cGUIObjNull* pAchievePointer;  // offset: 0x58
        cGUIObjMessage* pAchieveMsg;  // offset: 0x60
        cGUIObjTexture* pAchieveGauge;  // offset: 0x68
        cGUIInstNull* pReward;  // offset: 0x70
        cGUIObjPolygon* pMaskTop;  // offset: 0x78
        cGUIObjPolygon* pMaskCenter;  // offset: 0x80
        cGUIObjPolygon* pMaskBottom;  // offset: 0x88
    };
public:
    struct RewardData
    {
    public:
        void clear();
    public:
        cGUIInstNull* pNull;  // offset: 0x0
        cGUIObjMessage* pName;  // offset: 0x8
        cGUIObjNull* pPointer;  // offset: 0x10
        cGUIInstAnimation* pIconBase;  // offset: 0x18
        cGUIInstAnimation* pIcon;  // offset: 0x20
        cGUIInstAnimation* pIconInfo;  // offset: 0x28
        u32 mItemId;  // offset: 0x30
        uGUIBase::cReferenceUIIconItem mItemIcon;  // offset: 0x40
    };
public:
    class cScrollMenuItemList : public uGUIBase::cScrollListInfoBase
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
        cScrollMenuItemList();
        cScrollMenuItemList(f32 Top, f32 Bottom);
        virtual ~cScrollMenuItemList() {}
    public:
        static MyDTI DTI;
    };
public:
    class cScrollInfoItemList : public uGUIBase::cScrollListInfoBase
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
        cScrollInfoItemList();
        cScrollInfoItemList(f32 Top, f32 Bottom);
        virtual ~cScrollInfoItemList() {}
    public:
        static MyDTI DTI;
    };
public:
    class cScrollInfoDispList : public uGUIBase::cScrollListItemBase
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
        cScrollInfoDispList();
        virtual ~cScrollInfoDispList() {}
    public:
        cGUIInstNull* mpNull;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    class cScrollMenuDispList : public uGUIBase::cScrollListItemBase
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
        cScrollMenuDispList();
        virtual ~cScrollMenuDispList() {}
    public:
        uGUIServerUITimeEvent::MenuList mInst;  // offset: 0x58
        s32 mIndex;  // offset: 0x80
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
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    uGUIServerUITimeEvent();
    virtual ~uGUIServerUITimeEvent();
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void initTimeEvent();
    void startTimeEvent();
    void setupTimeEvent();
    void updateTimeEvent();
    void updateTimeEventMenu();
    void updateTimeEventInfo();
    void setupState(u32 state);
    void shiftMenu();
    void shiftInfo();
    void setupInfo(s32 index);
    void updateMenuCursor(b8 isOperate);
    void updateInfoCursor(b8 isOperate);
    s32 getMenuListInstNo();
    void setupItemDetail(u32 ItemId);
    void updateItemDetail();
    void updateGuide();
    void updateScrollMenuListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index);
    void updateScrollMenuListHide(uGUIBase::cScrollListItemBase* pDispItem);
    void updateScrollInfoListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index);
    void updateScrollInfoListHide(uGUIBase::cScrollListItemBase* pDispItem);
    u32 evCtrlClose(cControl::Message* pMsg);
    u32 evCtrlMenuDecide(cControl::Message* pMsg);
    u32 evCtrlMenuCancel(cControl::Message* pMsg);
    u32 evCtrlMenuMouseClick(cControl::Message* pMsg);
    u32 evCtrlInfoCancel(cControl::Message* pMsg);
    u32 evCtrlInfoCursorUD(cControl::Message* pMsg);
private:
    rGUI* mpGUIRes;  // offset: 0x960
    rGUIMessage* mpGMDRes;  // offset: 0x968
    cGUIControlMgr mTimeEventControl;  // offset: 0x970
    uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0xe20
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0xe78
    uGUIPopDetail01* mpPopDetail;  // offset: 0xf10
    uGUIBase::cScrollList mMenuScrollbar;  // offset: 0xf20
    f32 mMenuBaseY;  // offset: 0x11d0
    u32 mMenuListNum;  // offset: 0x11d4
    s32 mMenuIndex;  // offset: 0x11d8
    uGUIBase::cScrollList mInfoScrollbar;  // offset: 0x11e0
    f32 mVAR_MenuCursorOfsX;  // offset: 0x1490
    f32 mVAR_MenuOfsY;  // offset: 0x1494
    f32 mVAR_CaptionOfsY;  // offset: 0x1498
    f32 mVAR_CaptionMsgOfsY;  // offset: 0x149c
    f32 mVAR_AchieveOfsY;  // offset: 0x14a0
    f32 mVAR_RewardIconOfsY;  // offset: 0x14a4
    f32 mVAR_MouseCollision;  // offset: 0x14a8
    f32 mVAR_RewardOfsY;  // offset: 0x14ac
    cGUIObjMessage* mpTitleEng;  // offset: 0x14b0
    cGUIObjMessage* mpTitleJp;  // offset: 0x14b8
    cGUIInstAnimation* mpLoadIcon;  // offset: 0x14c0
    cGUIObjMessage* mpEventNone;  // offset: 0x14c8
    cGUIObjMessage* mpEventPeriod;  // offset: 0x14d0
    cScrollMenuDispList mMenuList[23];  // offset: 0x14d8
    InfoData mInfoData;  // offset: 0x2110
    RewardData mRewardData[18];  // offset: 0x21a0
    u32 mInfoRewardNum;  // offset: 0x4120
    u32 mState;  // offset: 0x4124
    s32 mPopIndex;  // offset: 0x4128
public:
    static MyDTI DTI;
};

inline void* uGUIServerUITimeEvent::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIServerUITimeEvent::cScrollMenuDispList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIServerUITimeEvent::cScrollMenuItemList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIServerUITimeEvent::cScrollMenuItemList::cScrollMenuItemList() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
}

inline void* uGUIServerUITimeEvent::cScrollInfoItemList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIServerUITimeEvent::cScrollInfoItemList::cScrollInfoItemList() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
}

inline void* uGUIServerUITimeEvent::cScrollInfoDispList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIServerUITimeEvent::cScrollInfoDispList::cScrollInfoDispList() {
    this->mpNull = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sItemManager.h"
#include "uGUIPopDetail01.h"

#include <string.h>
inline s32 uGUIServerUITimeEvent::getMenuListInstNo() {
    for (u32 i = 0; i < MENU_LIST_MAX; i++) {
        if (mMenuList[i].mIndex == mTimeEventControl.getCurrentPos(MGR_ID_MENU)) {
            return i;
        }
    }
    return -1;
}

inline void uGUIServerUITimeEvent::setupItemDetail(u32 ItemId) {
    if (mpPopDetail != nullptr) {
        mpPopDetail->setItemParam(nullptr, nullptr, nCharacterData::EQUIP_SLOT_TYPE_START);
        mpPopDetail->setDraw(false);
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(ItemId);
        if (pParam != nullptr) {
            mpPopDetail->setItemParam(nullptr, pParam, nCharacterData::EQUIP_SLOT_TYPE_START);
            mpPopDetail->setDraw(true);
        }
    }
}

inline void uGUIServerUITimeEvent::setupState(u32 state) {
    switch (state) {
    case TIME_EVENT_STATE_MENU:
        mState = TIME_EVENT_STATE_MENU;
        mTimeEventControl.enablePadControl(MGR_ID_MENU);
        mTimeEventControl.enablePadControl(MGR_ID_CLOSE);
        mTimeEventControl.disablePadControl(MGR_ID_INFO);
        mTimeEventControl.setFocus(MGR_ID_MENU, true);
        mTimeEventControl.setFocus(MGR_ID_INFO, true);
        mTimeEventControl.setFocus(MGR_ID_CLOSE, true);
        mMenuScrollbar.setFocusCursor(true);
        break;
    case TIME_EVENT_STATE_INFO:
        mState = TIME_EVENT_STATE_INFO;
        mTimeEventControl.enablePadControl(MGR_ID_INFO);
        mTimeEventControl.disablePadControl(MGR_ID_CLOSE);
        mTimeEventControl.disablePadControl(MGR_ID_MENU);
        mTimeEventControl.setFocus(MGR_ID_MENU, true);
        mTimeEventControl.setFocus(MGR_ID_INFO, true);
        mTimeEventControl.setFocus(MGR_ID_CLOSE, true);
        mMenuScrollbar.setFocusCursor(false);
        break;
    }
}

inline void uGUIServerUITimeEvent::updateInfoCursor(b8 isOperate) {
    s32 idx = mTimeEventControl.getCurrentPos(MGR_ID_INFO);
    mInfoScrollbar.setListPos(idx, false);
}

inline void uGUIServerUITimeEvent::updateMenuCursor(b8 isOperate) {
    for (u32 i = 0; i < MENU_LIST_MAX; i++) {
        if (mMenuList[i].mInst.pInst != nullptr) {
            mMenuList[i].mInst.pInst->setSequenceId(1);
        }
    }
    s32 idx = getMenuListInstNo();
    if (idx >= 0) {
        if (mMenuList[idx].mInst.pInst != nullptr) {
            mMenuList[idx].mInst.pInst->setSequenceId(4);
            mMenuScrollbar.setFocusCursor(true);
        }
    }
}

inline void uGUIServerUITimeEvent::updateTimeEventMenu() {
    cControl* pCtrl = mTimeEventControl.getControl(MGR_ID_MENU);
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        s32 idx = pCtrl->getMouseOverPos();
        if (idx >= 0) {
            setupInfo(idx);
        }
    } else {
        s32 idx = mTimeEventControl.getCurrentPos(MGR_ID_MENU);
        if (idx >= 0) {
            setupInfo(idx);
        }
    }
}

inline void uGUIServerUITimeEvent::InfoData::clear() {
    memset(this, 0, sizeof(*this));
}

inline void uGUIServerUITimeEvent::MenuList::clear() {
    memset(this, 0, sizeof(*this));
}

inline uGUIServerUITimeEvent::cScrollInfoItemList::cScrollInfoItemList(f32 Top, f32 Bottom) : uGUIBase::cScrollListInfoBase(Top, Bottom) {
}

inline MtAllocator* uGUIServerUITimeEvent::cScrollInfoItemList::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIServerUITimeEvent::cScrollMenuDispList::cScrollMenuDispList() : mIndex(-1) {
    mInst.clear();
}

inline MtAllocator* uGUIServerUITimeEvent::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::DTI);
}

inline void uGUIServerUITimeEvent::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::DTI)->memFree(p_addr);
}

inline void* uGUIServerUITimeEvent::cScrollMenuDispList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollMenuDispList::DTI)->memAlloc(sz, align, ::uGUIServerUITimeEvent::cScrollMenuDispList::DTI.::MtDTI::getID());
}

inline void uGUIServerUITimeEvent::cScrollMenuDispList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollMenuDispList::DTI)->memFree(p_addr);
}

inline void* uGUIServerUITimeEvent::cScrollMenuItemList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollMenuItemList::DTI)->memAlloc(sz, align, ::uGUIServerUITimeEvent::cScrollMenuItemList::DTI.::MtDTI::getID());
}

inline void uGUIServerUITimeEvent::cScrollMenuItemList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollMenuItemList::DTI)->memFree(p_addr);
}

inline void* uGUIServerUITimeEvent::cScrollInfoItemList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollInfoItemList::DTI)->memAlloc(sz, align, ::uGUIServerUITimeEvent::cScrollInfoItemList::DTI.::MtDTI::getID());
}

inline void uGUIServerUITimeEvent::cScrollInfoItemList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollInfoItemList::DTI)->memFree(p_addr);
}

inline void* uGUIServerUITimeEvent::cScrollInfoDispList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollInfoDispList::DTI)->memAlloc(sz, align, ::uGUIServerUITimeEvent::cScrollInfoDispList::DTI.::MtDTI::getID());
}

inline void uGUIServerUITimeEvent::cScrollInfoDispList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIServerUITimeEvent::cScrollInfoDispList::DTI)->memFree(p_addr);
}
