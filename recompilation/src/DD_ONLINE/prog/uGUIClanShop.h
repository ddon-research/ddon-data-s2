#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class CDataClanShopInfo;
class CDataCommonU32;
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class cTalkStateClanBaseManage;
class rGUI;
class uGUISystemMsg;

// Declarations
class uGUIClanShop;

// Type aliases from DWARF
using CClanShopInfo = CDataClanShopInfo;
using CommonU32Vec = MtTypedArray<CDataCommonU32>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIClanShop : public uGUIBase
{
    friend class cTalkStateClanBaseManage;
public:
    enum
    {
        MODE_FUNCTION = 0,
        MODE_BUFF = 1,
        MODE_CHANGE_MANAGER = 2,
    };
    enum
    {
        FLOW_NONE = 0,
        FLOW_WAIT_SERVER = 1,
        FLOW_LIST = 2,
        FLOW_CONFIRM = 3,
        FLOW_NOTICE = 4,
        FLOW_END = 5,
    };
    enum
    {
        REQ_FLAG_GET_FUNCTION_ITEM_LIST = 0,
        REQ_FLAG_GET_BUFF_ITEM_LIST = 1,
        REQ_FLAG_BUY_FUNCTION_ITEM = 2,
        REQ_FLAG_BUY_BUFF_ITEM = 3,
        REQ_FLAG_GET_CONCIERGE_LIST = 4,
        REQ_FLAG_CHANGE_CONCIERGE = 5,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_CLOSE = 68,
        INPUTEVENT_ADJUST_CURSOR = 69,
        INPUTEVENT_MOUSE_CLICK = 70,
    };
public:
    class MyDTI;
    struct stVariable;
    struct stMain;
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
    struct stVariable
    {
    public:
        stVariable();
    public:
        s32 mParam_list_y;  // offset: 0x0
    };
public:
    struct stMain
    {
    public:
        stMain();
    public:
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x0
        cGUIObjMessage* mpObjMsgSubTitle;  // offset: 0x8
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x10
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x68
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
        cGUIObjMessage* mpObjMsgCaution;  // offset: 0x68
        cGUIObjMessage* mpObjMsgCpVal;  // offset: 0x70
        cGUIObjMessage* mpObjMsgCpUnit;  // offset: 0x78
        static MyDTI DTI;
    };
public:
    struct stDetail
    {
    public:
        stDetail();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimIcon;  // offset: 0x8
        cGUIObjMessage* mpObjMsgCategory;  // offset: 0x10
        cGUIObjMessage* mpObjMsgName;  // offset: 0x18
        cGUIObjMessage* mpObjMsgHeaderDetail;  // offset: 0x20
        cGUIObjMessage* mpObjMsgDetail;  // offset: 0x28
        cGUIObjMessage* mpObjMsgHeaderRequire;  // offset: 0x30
        cGUIObjMessage* mpObjMsgRequire[3];  // offset: 0x38
        u32 mListSelectIndex;  // offset: 0x50
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x58
        MtColor mDefaultRequireColor;  // offset: 0xf0
        static const u32 require_num = 3;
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
        const CommonU32Vec* mpRequireLineupId;  // offset: 0x28
        MT_CTSTR mpName;  // offset: 0x30
        u32 mLineupId;  // offset: 0x38
        u32 mIconId;  // offset: 0x3c
        u32 mPrice;  // offset: 0x40
        u32 mNeedLevel;  // offset: 0x44
        bool mIsPermission;  // offset: 0x48
        bool mIsEnoughCondition;  // offset: 0x49
        bool mIsEnoughCP;  // offset: 0x4a
        bool mIsBought;  // offset: 0x4b
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIObjMessage* mpObjMsgHeaderItem;  // offset: 0x0
        cGUIObjMessage* mpObjMsgHeaderPrice;  // offset: 0x8
        cGUIObjPolygon* mpObjPolyMaskCenter;  // offset: 0x10
        uGUIBase::cScrollList mListCtrl;  // offset: 0x20
        uGUIClanShop::cListItem mList[17];  // offset: 0x2d0
        static const u32 list_num = 17;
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
    uGUIClanShop();
    virtual ~uGUIClanShop();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual void updatePtr();  // vtable slot 17
    void setMode(u32 mode);
    bool isChangeConcierge();
private:
    void setFlowId(u32 flow_id, bool is_init);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupList();
    bool isEnoughCondition(const cListInfo* pInfo);
    void adjustListCursor(bool is_immediate);
    void updateDetail();
    void setupListItem(uGUIBase::cScrollListItemBase* pItem, uGUIBase::cScrollListInfoBase* pInfo, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItem);
    u32 getClanLevel();
    bool isHaveLineup(u32 lineup_id);
    const CClanShopInfo* getShopInfo();
    MT_CTSTR getCategoryName(cListInfo* pInfo);
    s32 getIconFrame(cListInfo* pInfo);
    cListInfo* getListInfo();
    cListInfo* getListInfo(u32 index);
    void setupConfirm();
    void updateConfirm();
    void setupNotice();
    void updateNotice();
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestNext();
    void requestServer(u32 next_flow_id);
    bool requestGetFunctionItemList();
    void callbackGetFunctionItemList();
    bool requestGetBuffItemList();
    void callbackGetBuffItemList();
    bool requestBuyFunctionItem();
    void callbackBuyFunctionItem();
    bool requestBuyBuffItem();
    void callbackBuyBuffItem();
    bool requestGetConciergeList();
    void callbackGetConciergeList();
    bool requestChangeConcierge();
    void callbackChangeConcierge();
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
    u32 mMode;  // offset: 0x8d0
    u32 mFlowId;  // offset: 0x8d4
    u32 mNextFlowId;  // offset: 0x8d8
    u32 mRequestFlag;  // offset: 0x8dc
    bool mIsChangeConcierge;  // offset: 0x8e0
    stVariable mVar;  // offset: 0x8e4
    stMain mMain;  // offset: 0x8e8
    stList mList;  // offset: 0x9f0
    stDetail mDetail;  // offset: 0x1540
    cControl* mpDecideCtrl;  // offset: 0x1638
    cControl* mpCancelCtrl;  // offset: 0x1640
    uGUISystemMsg* mpGUISystemMsg;  // offset: 0x1648
    MtStringEx<128> mTempStr;  // offset: 0x1650
public:
    static MyDTI DTI;
};

inline void* uGUIClanShop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uGUIClanShop::isChangeConcierge() {
    return this->mIsChangeConcierge;
}

inline void* uGUIClanShop::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanShop::cListItem::cListItem() {
    this->mpObjMsgCpUnit = nullptr;
    this->mpObjMsgCpVal = nullptr;
    this->mpObjMsgCaution = nullptr;
    this->mpObjMsgName = nullptr;
    this->mpInstAnimIcon = nullptr;
}

inline uGUIClanShop::stDetail::stDetail() : mListSelectIndex(0u), mpObjMsgHeaderRequire(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgDetail(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgHeaderDetail(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgName(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgCategory(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimIcon(static_cast<cGUIInstAnimation*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)) {
    this->mpObjMsgRequire[2] = nullptr;
    this->mpObjMsgRequire[1] = nullptr;
    this->mpObjMsgRequire[0] = nullptr;
}

inline void* uGUIClanShop::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIClanShop::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mIsPermission = false;
    this->mIsEnoughCondition = false;
    this->mIsEnoughCP = false;
    this->mIsBought = false;
    this->mPrice = 0;
    this->mNeedLevel = 0;
    this->mLineupId = 0;
    this->mIconId = 0;
    this->mpName = nullptr;
    this->mpRequireLineupId = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cNetGameServer.h"

inline void uGUIClanShop::adjustListCursor(bool is_immediate) {
    mDetail.mListSelectIndex = mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0;
    mList.mListCtrl.setListPos(mDetail.mListSelectIndex, is_immediate);
    const f32 frame = mMode == MODE_FUNCTION ? 0.0f : (mMode == MODE_BUFF ? 1.0f : 2.0f);
    for (u32 i = 0; i < stList::list_num; ++i) {
        cGUIUtility::setCurrentFrame(mList.mList[i].mpInstFocus, frame, true);
    }
}

inline void uGUIClanShop::eventAdjustCursor() {
    if (mFlowId == FLOW_LIST) {
        adjustListCursor(false);
    }
}

inline void uGUIClanShop::eventDecide() {
    if (mFlowId == FLOW_LIST) {
        setFlowId(FLOW_CONFIRM, true);
    }
}

inline u32 uGUIClanShop::getClanLevel() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyClanParamRef().m_ClanServerParam.m_usLv;
}

inline s32 uGUIClanShop::getIconFrame(uGUIClanShop::cListInfo* pInfo) {
    switch (pInfo->mIconId) {
    case 1:
        return 0;
    case 2:
        return 20;
    case 3:
        return 40;
    case 4:
        return 1;
    }
    return 0;
}

inline uGUIClanShop::cListInfo* uGUIClanShop::getListInfo() {
    return getListInfo(mList.mListCtrl.getCtrl() != nullptr ? mList.mListCtrl.getCtrl()->getCurrentPos() : 0);
}

inline uGUIClanShop::cListInfo* uGUIClanShop::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline const CClanShopInfo* uGUIClanShop::getShopInfo() {
    if (mMode == 0) {
        const nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanShopGetFunctionItemListPacket();
        if (pPacket) {
            return &pPacket->ShopInfo();
        }
    } else {
        const nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES* pPacket = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanShopGetBuffItemListPacket();
        if (pPacket) {
            return &pPacket->ShopInfo();
        }
    }
    return nullptr;
}

inline bool uGUIClanShop::isHaveLineup(u32 lineup_id) {
    const CClanShopInfo* pShopInfo = getShopInfo();
    if (!pShopInfo) {
        return false;
    }
    for (u32 i = 0; i < pShopInfo->m_CurrentFunctionList.length(); i++) {
        const CDataCommonU32* pLineupId = pShopInfo->m_CurrentFunctionList[i];
        if (pLineupId && pLineupId->m_unvalue == lineup_id) {
            return true;
        }
    }
    for (u32 i = 0; i < pShopInfo->m_CurrentBuffList.length(); i++) {
        const CDataCommonU32* pLineupId = pShopInfo->m_CurrentBuffList[i];
        if (pLineupId && pLineupId->m_unvalue == lineup_id) {
            return true;
        }
    }
    return false;
}

inline bool uGUIClanShop::isRequest(u32 flag) {
    return (mRequestFlag & (1u << flag)) != 0;
}

inline void uGUIClanShop::requestServer(u32 next_flow_id) {
    mNextFlowId = next_flow_id;
    if (mFlowId != 1) {
        setFlowId(1, true);
        requestNext();
    }
}

inline void uGUIClanShop::setRequest(u32 flag) {
    mRequestFlag |= 1 << flag;
}

inline uGUIClanShop::stList::stList() : mpObjMsgHeaderItem(nullptr), mpObjMsgHeaderPrice(nullptr), mpObjPolyMaskCenter(nullptr) {
}

inline uGUIClanShop::stMain::stMain() : mpObjMsgTitle(nullptr), mpObjMsgSubTitle(nullptr) {
}

inline uGUIClanShop::stVariable::stVariable() : mParam_list_y(0) {
}

inline MtAllocator* uGUIClanShop::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanShop::DTI);
}

inline void uGUIClanShop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanShop::DTI)->memFree(p_addr);
}

inline void* uGUIClanShop::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanShop::cListItem::DTI)->memAlloc(sz, align, ::uGUIClanShop::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIClanShop::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanShop::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIClanShop::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIClanShop::cListInfo::DTI)->memAlloc(sz, align, ::uGUIClanShop::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIClanShop::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIClanShop::cListInfo::DTI)->memFree(p_addr);
}
