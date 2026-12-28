#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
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
class cGUIObjPolygon;
class rGUI;
class uGUIAreaMaster;
class uGUIPopBuffBonus;

// Declarations
class uGUIPawnExpedition;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPawnExpedition : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_WAIT_SERVER = 1,
        FLOW_LIST = 2,
        FLOW_SELECT_SPOT = 3,
        FLOW_END = 4,
    };
    enum
    {
        REQ_FLAG_GET_SALLY_INFO = 0,
        REQ_FLAG_GET_BUFF_ITEM_LIST = 1,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_CURSOR = 69,
        INPUTEVENT_MOUSE_CLICK = 70,
    };
    enum
    {
        ITEM_TYPE_HEADER = 0,
        ITEM_TYPE_LIST = 1,
    };
public:
    class MyDTI;
    struct stVariable;
    struct stMain;
    struct stList;
    class cListItem;
    class cHeaderItem;
    class cListInfo;
    class cHeaderInfo;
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
        s32 mParam_cr_list00_y;  // offset: 0x4
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIInstNull* mpInstNullPop;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x8
        cGUIObjMessage* mpObjMsgSubTitle;  // offset: 0x10
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x18
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x70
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
        cGUIInstAnimation* mpInstAnimIcon;  // offset: 0x58
        cGUIObjMessage* mpObjMsgName;  // offset: 0x60
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x68
        static MyDTI DTI;
    };
public:
    class cHeaderItem : public uGUIBase::cScrollListItemBase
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
        cHeaderItem();
        virtual ~cHeaderItem() {}
    public:
        cGUIObjMessage* mpObjMsgName;  // offset: 0x58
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
        virtual ~cListInfo() {}
    public:
        u32 mLandId;  // offset: 0x28
        u32 mAreaId;  // offset: 0x2c
        u32 mAreaIndex;  // offset: 0x30
        u32 mSallyNum;  // offset: 0x34
        bool mIsHotSpotArea;  // offset: 0x38
        static MyDTI DTI;
    };
public:
    class cHeaderInfo : public uGUIBase::cScrollListInfoBase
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
        cHeaderInfo();
        virtual ~cHeaderInfo() {}
    public:
        u32 mLandId;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIObjMessage* mpObjMsgHeader00;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHeader01;  // offset: 0x8
        cGUIObjMessage* mpObjMsgHeader02;  // offset: 0x10
        cGUIObjPolygon* mpObjPolyMaskCenter;  // offset: 0x18
        uGUIBase::cScrollList mListCtrl;  // offset: 0x20
        uGUIPawnExpedition::cListItem mList[22];  // offset: 0x2d0
        uGUIPawnExpedition::cHeaderItem mHeader[11];  // offset: 0xc70
        static const u32 list_num = 22;
        static const u32 header_num = 11;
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
    uGUIPawnExpedition();
    virtual ~uGUIPawnExpedition();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    virtual void adjustScale();  // vtable slot 84
    bool isSally();
private:
    void setFlowId(u32 flow_id, bool is_init);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupList();
    bool isReleasedArea(u32 area_id);
    bool isHotSpotArea(u32 area_id);
    u32 getAreaSallyNum(u32 area_id);
    void adjustListCursor(bool is_immediate);
    void setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItem);
    cListInfo* getListInfo();
    cListInfo* getListInfo(u32 index);
    void setupSelectSpot();
    void updateSelectSpot();
    void setupBuffBonus();
    void hideBuffBonus();
    bool isRequest();
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestNext();
    void requestServer(u32 next_flow_id);
    bool requestGetSallyInfo();
    void callbackGetSallyInfo();
    bool requestGetBuffItemList();
    void callbackGetBuffItemList();
    void eventDecide();
    void eventCancel();
    void eventClose();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlClose(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    bool evCtrlScrl(cControl::Message* msg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    u32 mFlowId;  // offset: 0x8d0
    u32 mNextFlowId;  // offset: 0x8d4
    u32 mRequestFlag;  // offset: 0x8d8
    stVariable mVar;  // offset: 0x8dc
    stMain mMain;  // offset: 0x8e8
    stList mList;  // offset: 0x9f0
    cControl* mpDecideCtrl;  // offset: 0x1a80
    cControl* mpCancelCtrl;  // offset: 0x1a88
    uGUIAreaMaster* mpGUIAreaMaster;  // offset: 0x1a90
    uGUIPopBuffBonus* mpGUIPopBuffBonus;  // offset: 0x1a98
    bool mIsSally;  // offset: 0x1aa0
    bool mIsGetSallyInfo;  // offset: 0x1aa1
    MtStringEx<128> mTempStr;  // offset: 0x1aa4
public:
    static MyDTI DTI;
};

inline void* uGUIPawnExpedition::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uGUIPawnExpedition::isSally() {
    return this->mIsSally;
}

inline void* uGUIPawnExpedition::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPawnExpedition::cListItem::cListItem() {
    this->mpObjMsgNum = nullptr;
    this->mpObjMsgName = nullptr;
    this->mpInstAnimIcon = nullptr;
    this->::uGUIBase::cScrollListItemBase::mItemType = 1;
}

inline void* uGUIPawnExpedition::cHeaderItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPawnExpedition::cHeaderItem::cHeaderItem() {
    this->mpObjMsgName = nullptr;
    this->::uGUIBase::cScrollListItemBase::mItemType = 0;
}

inline void* uGUIPawnExpedition::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPawnExpedition::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsHotSpotArea = false;
    this->mAreaIndex = 0;
    this->mSallyNum = 0;
    this->mLandId = 0;
    this->mAreaId = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 1;
}

inline void* uGUIPawnExpedition::cHeaderInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPawnExpedition::cHeaderInfo::cHeaderInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mLandId = 0;
    this->::uGUIBase::cScrollListInfoBase::mItemType = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"
#include "uGUIAreaMaster.h"
#include "uGUIPopBuffBonus.h"

inline void uGUIPawnExpedition::adjustListCursor(bool is_immediate) {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        mList.mListCtrl.getCursor()->setPosTargetY(pInfo->mBottomPos - mVar.mParam_cr_list00_y, is_immediate);
    }
}

inline void uGUIPawnExpedition::eventAdjustCursor() {
    if (mFlowId == FLOW_LIST) {
        adjustListCursor(false);
    }
}

inline void uGUIPawnExpedition::eventCancel() {
    if (mFlowId == FLOW_LIST) {
        setFlowId(FLOW_END, true);
    }
}

inline void uGUIPawnExpedition::eventDecide() {
    if (mFlowId == FLOW_LIST) {
        setFlowId(FLOW_SELECT_SPOT, true);
    }
}

inline u32 uGUIPawnExpedition::getAreaSallyNum(u32 area_id) {
    u32 num = 0;
    const nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionSallyInfoPacket();
    if (pData == nullptr) {
        return num;
    }
    const MtTypedArray<CDataPawnExpeditionClanSallySpotInfo>& list = pData->m_ClanSallySpotInfoList;
    for (u32 i = 0; i < list.length(); i++) {
        const CDataPawnExpeditionClanSallySpotInfo* pList = list[i];
        if (pList != nullptr && pList->m_unAreaID == area_id) {
            num += pList->m_unSallyNum;
        }
    }
    return num;
}

inline uGUIPawnExpedition::cListInfo* uGUIPawnExpedition::getListInfo() {
    return getListInfo(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIPawnExpedition::cListInfo* uGUIPawnExpedition::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline void uGUIPawnExpedition::hideBuffBonus() {
    if (mpGUIPopBuffBonus != nullptr) {
        mpGUIPopBuffBonus->kill();
        mpGUIPopBuffBonus = nullptr;
    }
}

inline bool uGUIPawnExpedition::isHotSpotArea(u32 area_id) {
    const nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionSallyInfoPacket();
    if (pData == nullptr) {
        return false;
    }
    const MtTypedArray<CDataAreaSpotSet>& list = pData->m_HotSpotInfoList;
    for (u32 i = 0; i < list.length(); i++) {
        const CDataAreaSpotSet* pList = list[i];
        if (pList != nullptr && pList->m_unAreaId == area_id) {
            return true;
        }
    }
    return false;
}

inline bool uGUIPawnExpedition::isReleasedArea(u32 area_id) {
    const nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionSallyInfoPacket();
    if (pData == nullptr) {
        return false;
    }
    const MtTypedArray<CDataCommonU32>& list = pData->m_AreaIdList;
    for (u32 i = 0; i < list.length(); i++) {
        const CDataCommonU32* pList = list[i];
        if (pList != nullptr && pList->m_unvalue == area_id) {
            return true;
        }
    }
    return false;
}

inline void uGUIPawnExpedition::setupBuffBonus() {
    if (mpGUIPopBuffBonus == nullptr) {
        mpGUIPopBuffBonus = new (16u) uGUIPopBuffBonus;
        sUnit* pUnit = sUnit::getInstance();
        pUnit->addBottom(static_cast<MOVE_LINE>(pUnit->getNextMoveLineId(getMoveLine())), mpGUIPopBuffBonus, getUnitGroup());
        mpGUIPopBuffBonus->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
}

inline void uGUIPawnExpedition::updateSelectSpot() {
    if (mpGUIAreaMaster == nullptr || mpGUIAreaMaster->getResult() == RESULT_EXIT) {
        const bool isReqSuccess = mpGUIAreaMaster != nullptr ? mpGUIAreaMaster->isPawnExpeditionReqSuccess() : false;
        mIsSally = isReqSuccess ? mpGUIAreaMaster->isPawnExpeditionSally() : false;
        if (mpGUIAreaMaster != nullptr) {
            mpGUIAreaMaster->exitGUI();
        }
        mpGUIAreaMaster = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        if (!mIsSally && isReqSuccess) {
            setFlowId(FLOW_LIST, false);
        } else {
            setFlowId(FLOW_END, true);
        }
    }
}

inline MtAllocator* uGUIPawnExpedition::cHeaderInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cHeaderInfo::DTI);
}

inline MtAllocator* uGUIPawnExpedition::cListInfo::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cListInfo::DTI);
}

__attribute__((used)) inline uGUIPawnExpedition::stList::stList() : mpObjMsgHeader00(nullptr), mpObjMsgHeader01(nullptr), mpObjMsgHeader02(nullptr), mpObjPolyMaskCenter(nullptr) {
    // unproven
}

inline uGUIPawnExpedition::stMain::stMain() : mpInstNullPop(nullptr), mpObjMsgTitle(nullptr), mpObjMsgSubTitle(nullptr) {
}

inline uGUIPawnExpedition::stVariable::stVariable() : mParam_cr_list00_y(0), mParam_list_y(0) {
    // unproven
}

inline void* uGUIPawnExpedition::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::DTI)->memAlloc(sz, align, ::uGUIPawnExpedition::DTI.::MtDTI::getID());
}

inline void uGUIPawnExpedition::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::DTI)->memFree(p_addr);
}

inline void* uGUIPawnExpedition::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cListItem::DTI)->memAlloc(sz, align, ::uGUIPawnExpedition::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIPawnExpedition::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIPawnExpedition::cHeaderItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cHeaderItem::DTI)->memAlloc(sz, align, ::uGUIPawnExpedition::cHeaderItem::DTI.::MtDTI::getID());
}

inline void uGUIPawnExpedition::cHeaderItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cHeaderItem::DTI)->memFree(p_addr);
}

inline void* uGUIPawnExpedition::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cListInfo::DTI)->memAlloc(sz, align, ::uGUIPawnExpedition::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIPawnExpedition::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cListInfo::DTI)->memFree(p_addr);
}

inline void* uGUIPawnExpedition::cHeaderInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cHeaderInfo::DTI)->memAlloc(sz, align, ::uGUIPawnExpedition::cHeaderInfo::DTI.::MtDTI::getID());
}

inline void uGUIPawnExpedition::cHeaderInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPawnExpedition::cHeaderInfo::DTI)->memFree(p_addr);
}
