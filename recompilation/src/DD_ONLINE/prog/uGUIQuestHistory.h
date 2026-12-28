#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtVector2;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
class cQuestHistoryData;
class rGUI;
class rGUIMessage;
class rQuestHistoryData;

// Declarations
class uGUIQuestHistory;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIQuestHistory : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_LOAD_WAIT = 1,
        FLOW_INIT = 2,
        FLOW_LIST = 3,
        FLOW_DETAIL = 4,
        FLOW_END = 5,
    };
    enum QH_GUIDE_BIT
    {
        QH_DECIDE = 1,
        QH_BIT_MAX = 1,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_CURSOR = 69,
    };
public:
    class MyDTI;
    struct stList;
    class cListItem;
    struct stDetail;
    class cListInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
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
        virtual ~cListItem() {}
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x58
        static MyDTI DTI;
    };
public:
    struct stDetail
    {
    public:
        stDetail();
    public:
        cGUIInstNull* mpInstNullPointer;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimText;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x10
        cGUIObjMessage* mpObjMsgText;  // offset: 0x18
        cGUIObjPolygon* mpObjPolyMask;  // offset: 0x20
        cGUIObjTexture* mpObjTexImage;  // offset: 0x28
        uGUIBase::cScrollCtrl mScrollCtrl;  // offset: 0x30
        u32 mScrollNum;  // offset: 0x118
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
        u32 mQuestId;  // offset: 0x28
        u32 mSortId;  // offset: 0x2c
        u32 mImageId;  // offset: 0x30
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAinmWindowFrame;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x10
        cGUIObjMessage* mpObjMsgTitleSub;  // offset: 0x18
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x20
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x78
        uGUIQuestHistory::cListItem mList[21];  // offset: 0x110
        uGUIBase::cScrollList mListCtrl;  // offset: 0x8f0
        f32 mItemBasePos;  // offset: 0xba0
        f32 mItemOffset;  // offset: 0xba4
        static const u32 list_num = 21;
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
    uGUIQuestHistory();
    virtual ~uGUIQuestHistory();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    bool questListSort(const cListInfo* pA, const cListInfo* pB, u32 param);
private:
    void setFlowId(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateLoadWait();
    void updateMove();
    void updateExit();
    void createList();
    void decideList();
    void cancelList();
    void adjustListCursor();
    void setupDetail();
    cQuestHistoryData* getHistoryData(u32 quest_id);
    void setQuestInfo(cGUIObjMessage* pObj, u32 quest_id);
    void setQuestName(cGUIObjMessage* pObj, u32 quest_id);
    void setupDetailCtrl();
    void cancelDetail();
    void adjustDetailScroll();
    void eventDecide();
    void eventCancel();
    void eventClose();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    bool evCtrlScrl(cControl::Message* msg);
    bool isCtrlPosMove(cControl*);
    MT_CTSTR getMsg(u32 index);
    void callPointer(u32 prio);
private:
    MtVector2 mPointerPos;  // offset: 0x8c8
    rGUI* mpGUIRes;  // offset: 0x8d0
    rGUIMessage* mpGMDRes;  // offset: 0x8d8
    u32 mHistoryNo;  // offset: 0x8e0
    rQuestHistoryData* mpHistoryData;  // offset: 0x8e8
    cGUIInstNull* mpInstNull;  // offset: 0x8f0
    u32 mFlowId;  // offset: 0x8f8
    stList mList;  // offset: 0x900
    stDetail mDetail;  // offset: 0x14b0
    cControl* mpDecideCtrl;  // offset: 0x15d0
    cControl* mpCancelCtrl;  // offset: 0x15d8
    uGUIBase::cVerticalList* mpDetailCtrl;  // offset: 0x15e0
    uGUIBase::cQuestTexLoader mTexLoader;  // offset: 0x15e8
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x1670
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[1];  // offset: 0x1708
public:
    static MyDTI DTI;
};

inline void* uGUIQuestHistory::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIQuestHistory::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestHistory::cListItem::cListItem() {
    this->mpObjMsgTitle = nullptr;
}

inline uGUIQuestHistory::stDetail::stDetail() : mpObjTexImage(static_cast<cGUIObjTexture*>(nullptr)), mpObjPolyMask(static_cast<cGUIObjPolygon*>(nullptr)), mpObjMsgText(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimText(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNullPointer(static_cast<cGUIInstNull*>(nullptr)) {
    this->mScrollNum = 0;
}

inline void* uGUIQuestHistory::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIQuestHistory::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mQuestId = 0;
    this->mSortId = 0;
    this->mImageId = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "rQuestHistoryData.h"

inline void uGUIQuestHistory::adjustDetailScroll() {
    mPointerPos = uGUIBase::getInstanceScreenPos(mDetail.mpInstNullPointer, MtVector3::Zero);
}

inline void uGUIQuestHistory::adjustListCursor() {
    mList.mListCtrl.setListPos(false);
    setupDetail();
}

inline void uGUIQuestHistory::callPointer(u32 prio) {
    const MtVector2 pos = MtVector2(mPos) + mPointerPos;
    setPointerPosReq(pos, prio);
}

inline cQuestHistoryData* uGUIQuestHistory::getHistoryData(u32 quest_id) {
    if (mpHistoryData == nullptr) {
        return nullptr;
    }
    cQuestHistoryData* pData = nullptr;
    const u32 list_num = mpHistoryData->getDataNum();
    for (u32 i = 0; i < list_num; i++) {
        pData = mpHistoryData->getData(i);
        if (pData != nullptr && pData->mQuestId == quest_id) {
            return pData;
        }
    }
    return nullptr;
}

inline MT_CTSTR uGUIQuestHistory::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline void uGUIQuestHistory::setupDetailCtrl() {
    if (mpDetailCtrl != nullptr) {
        const bool isEnable = mDetail.mScrollNum != 0;
        if (isEnable) {
            mpDetailCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        } else {
            mpDetailCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
}

inline MtAllocator* uGUIQuestHistory::cListInfo::getAllocator() {
    
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::cListInfo::DTI);
}

inline uGUIQuestHistory::stList::stList() : mpInstAinmWindowFrame(nullptr), mpInstAnimMask(nullptr), mpObjMsgTitle(nullptr), mpObjMsgTitleSub(nullptr), mItemBasePos(0.0f), mItemOffset(0.0f) {
}

inline void* uGUIQuestHistory::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::DTI)->memAlloc(sz, align, ::uGUIQuestHistory::DTI.::MtDTI::getID());
}

inline void uGUIQuestHistory::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::DTI)->memFree(p_addr);
}

inline void* uGUIQuestHistory::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::cListItem::DTI)->memAlloc(sz, align, ::uGUIQuestHistory::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIQuestHistory::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIQuestHistory::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::cListInfo::DTI)->memAlloc(sz, align, ::uGUIQuestHistory::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIQuestHistory::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIQuestHistory::cListInfo::DTI)->memFree(p_addr);
}
