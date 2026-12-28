#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cContextInstance.h"
#include "cControl.h"
#include "rItemList.h"
#include "sItemManager.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cContextInstHm;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cShopGoods;
class cTalkStateShop;
class rArchive;
class rGUI;
class rGUIMessage;
class uGUIPopDetail01;
class uGUIShopBuy;
class uGUIShopItem;
class uGUISystemMsg;

// Declarations
class uGUIShop;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIShop : public uGUIBase
{
    friend class cTalkStateShop;
public:
    enum SHOP_GUIDE_BIT
    {
        SHOP_TRY = 1,
        SHOP_SELL = 2,
        SHOP_DETAIL = 4,
        SHOP_BIT_MAX = 3,
    };
    enum
    {
        INPUTEVENT_INITLISTDISP = 66,
        INPUTEVENT_UPDATECURSOR = 67,
        INPUTEVENT_BUY = 68,
        INPUTEVENT_STARTMOCKUP = 69,
        INPUTEVENT_STARTITEMDETAIL = 70,
        INPUTEVENT_NODISPITEMDETAIL = 71,
        INPUTEVENT_STARTSELL = 72,
        INPUTEVENT_UPDATEDISP = 73,
        INPUTEVENT_END = 74,
        INPUTEVENT_ACTIVESHOP = 75,
    };
    enum
    {
        CURSOR_LIST_NUM = 11,
        CURSOR_NOTAB_LIST_NUM = 12,
        LIST_MAX = 14,
    };
public:
    class MyDTI;
    class cScrollDispList;
    class cScrollItemList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cScrollDispList : public uGUIBase::cScrollListItemBase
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
        cScrollDispList();
        virtual ~cScrollDispList();
    public:
        cGUIInstNull* mpInstance;  // offset: 0x58
        cGUIInstAnimation* mpNameInstance;  // offset: 0x60
        cGUIObjMessage* mpNameText;  // offset: 0x68
        cGUIObjMessage* mpPriceText;  // offset: 0x70
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x80
        u32 mInfoIndex;  // offset: 0x200
        static MyDTI DTI;
    };
public:
    class cScrollItemList : public uGUIBase::cScrollListInfoBase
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
        cScrollItemList();
        cScrollItemList(f32 Top, f32 Bottom, rItemList::rItemParam* pItem, u32 ItemId, u32 GoodsIndex, u32 Price);
        virtual ~cScrollItemList() {}
    public:
        rItemList::rItemParam* mpItemParam;  // offset: 0x28
        u32 mItemId;  // offset: 0x30
        u32 mGoodsIndex;  // offset: 0x34
        u32 mPrice;  // offset: 0x38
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
    uGUIShop();
    virtual ~uGUIShop();
    virtual bool loadResource();  // vtable slot 76
    virtual void updatePtr();  // vtable slot 17
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void adjustScale();  // vtable slot 84
    void setShopType(sItemManager::cShop::ShopType Type);
    void setShopID(u32 shopID);
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateWait();
    u32 evCtrlCancel(cControl::Message* pMsg);
    u32 evCtrlDecide(cControl::Message* pMsg);
    u32 evCtrlCursorUDMove(cControl::Message* pMsg);
    u32 evCtrlTabLRMove(cControl::Message* pMsg);
    u32 evCtrlStartMockUp(cControl::Message* pMsg);
    u32 evCtrlStartItemDetail(cControl::Message* pMsg);
    u32 evCtrlStartSell(cControl::Message* pMsg);
    u32 evCtrlMouseClick(cControl::Message* pMsg);
    void evBuy();
    void initCommon();
    void initItemList();
    void initScroll();
    void initBuy();
    void initItem();
    void initItemDetail();
    void initCallBack(void* pParam);
    void updateListDisp();
    void setupSell();
    bool getIsBuy(u64 Price);
    void nodispItemDetail();
    void dispItemDetail();
    bool isChangeMoney();
    void saveMoney();
    void updateGuide();
    void updateListInfoDisp();
    void setListNameSequence(cScrollDispList* pDisp, cScrollItemList* pInfo);
    cScrollItemList* getSelectedItemInfo();
    cScrollItemList* getDetailItemInfo();
    void initShopList();
    void updateListPage();
    void setupSellStatus();
    bool mgrOtherWindow();
    void reactive();
    bool isGoldType();
    void resetItemDetail();
    bool isDispItemDetail();
    void updateItemDetail();
    void endBuyCallBack();
    void endMockupCallBack();
    void endSellCallBack();
    void updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index);
    void updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    uGUIBase::cHorizontalList* mpCtrl;  // offset: 0x8d0
    rGUIMessage* mpGMDRes;  // offset: 0x8d8
    rArchive* mpShopBuyRes;  // offset: 0x8e0
    rArchive* mpItem01Res;  // offset: 0x8e8
    uGUIShopBuy* mpBuy;  // offset: 0x8f0
    uGUIPopDetail01* mpItemDetail;  // offset: 0x8f8
    uGUIShopItem* mpItem;  // offset: 0x900
    uGUISystemMsg* mpSystemMsg;  // offset: 0x908
    sItemManager::cShop::ShopType mType;  // offset: 0x910
    u32 mShopID;  // offset: 0x914
    u32 mCompPawnId;  // offset: 0x918
    cContextInstHm mPawnContext;  // offset: 0x920
    bool mIsUpdatePawnData;  // offset: 0x4ab0
    uGUIBase::cScrollList mList;  // offset: 0x4ac0
    cScrollDispList mDispList[14];  // offset: 0x4d70
    f32 mListBaseH;  // offset: 0x6a50
    f32 mListOfsH;  // offset: 0x6a54
    s32 mItemListNum;  // offset: 0x6a58
    MtTypedArray<cShopGoods>* mpGoods;  // offset: 0x6a60
    cGUIInstNull* mpDetailNull;  // offset: 0x6a68
    cGUIInstNull* mpItemDetailNull;  // offset: 0x6a70
    cGUIInstNull* mpDialogNull;  // offset: 0x6a78
    cGUIInstNull* mpItemNull;  // offset: 0x6a80
    cGUIInstAnimation* mpInstWindow;  // offset: 0x6a88
    bool mIsEndInit;  // offset: 0x6a90
    s32 mListCursorNum;  // offset: 0x6a94
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x6a98
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[3];  // offset: 0x6b30
    u64 mSaveMoney;  // offset: 0x6ba8
    uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0x6bb0
public:
    static MyDTI DTI;
};

inline void* uGUIShop::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void uGUIShop::setShopType(sItemManager::cShop::ShopType Type) {
    this->mType = Type;
}

inline void uGUIShop::setShopID(u32 shopID) {
    this->mShopID = shopID;
}

inline void* uGUIShop::cScrollDispList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIShop::cScrollDispList::cScrollDispList() : mpPriceText(static_cast<cGUIObjMessage*>(nullptr)), mpNameText(static_cast<cGUIObjMessage*>(nullptr)), mpNameInstance(static_cast<cGUIInstAnimation*>(nullptr)), mpInstance(static_cast<cGUIInstNull*>(nullptr)) {
    this->mInfoIndex = 0;
}

inline uGUIShop::cScrollDispList::~cScrollDispList() {
}

inline void* uGUIShop::cScrollItemList::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIShop::cScrollItemList::cScrollItemList() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mPrice = 0;
    this->mItemId = 0;
    this->mGoodsIndex = 0;
    this->mpItemParam = nullptr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "uGUIItem01.h"
#include "uGUIPopDetail01.h"
#include "uGUIShopBuy.h"

inline void uGUIShop::dispItemDetail() {
    if (!isWindowActive()) {
        if (mpItem != nullptr && mpItem->isFocus()) {
            return;
        }
    }
    if (mpItemDetail != nullptr) {
        mpItemDetail->setDraw(true);
    }
}

inline bool uGUIShop::getIsBuy(u64 Price) {
    if (!isGoldType()) {
        return sItemManager::getInstance()->getDogma() >= Price;
    } else {
        return sItemManager::getInstance()->getGold() >= Price;
    }
}

inline uGUIShop::cScrollItemList* uGUIShop::getSelectedItemInfo() {
    s32 idx = mList.getCurrentPos();
    if (idx < mItemListNum) {
        return static_cast<cScrollItemList*>(mList.getInfo(idx));
    }
    return nullptr;
}

inline void uGUIShop::initShopList() {
    sItemManager::cShop* pshop = sItemManager::getInstance()->getActiveShop();
    if (pshop != nullptr) {
        setUseIItemMangerNetFunc(pshop->getGoodsListReq(mShopID, &uGUIShop::initCallBack, this));
    }
}

inline bool uGUIShop::isChangeMoney() {
    if (!isGoldType()) {
        return sItemManager::getInstance()->getDogma() != mSaveMoney;
    } else {
        return sItemManager::getInstance()->getGold() != mSaveMoney;
    }
}

inline bool uGUIShop::isGoldType() {
    return mType < sItemManager::cShop::SHOP_TYPE_DOGMA01 || mType > sItemManager::cShop::SHOP_TYPE_DOGMA03;
}

inline bool uGUIShop::mgrOtherWindow() {
    if (mpBuy != nullptr) {
        if (mpBuy->isActive()) {
            return true;
        }
    }
    if (mpItem != nullptr) {
        if (mpItem->isFocus()) {
            if (mpItem->isSellWindowWakeup()) {
                setupSellStatus();
            }
            return mpItem->isFlag(uGUIShopItem::FLAG_OPEN_DIALOG);
        }
    }
    return mpSystemMsg != nullptr;
}

inline void uGUIShop::reactive() {
    if (mpItem != nullptr) {
        mpItem->setFocus(false);
        mpItem->setDetailVisible(false);
        mpItem->evCheckModeClear(nullptr);
    }
}

inline void uGUIShop::saveMoney() {
    if (isGoldType()) {
        mSaveMoney = sItemManager::getInstance()->getGold();
    } else {
        mSaveMoney = sItemManager::getInstance()->getDogma();
    }
}

inline void uGUIShop::setListNameSequence(uGUIShop::cScrollDispList* pDisp, uGUIShop::cScrollItemList* pInfo) {
    if (pInfo == nullptr) {
        return;
    }
    if (pDisp->mpNameInstance == nullptr) {
        return;
    }
    if (getIsBuy(pInfo->mPrice)) {
        pDisp->mpNameInstance->setSequenceId(1);
    } else {
        pDisp->mpNameInstance->setSequenceId(1000017);
    }
    if (isGoldType()) {
        pDisp->mpNameInstance->setCurrentFrame(0.0f, true);
    } else {
        pDisp->mpNameInstance->setCurrentFrame(1.0f, true);
    }
}

inline void uGUIShop::setupSell() {
    if (mpItem != nullptr) {
        mpItem->setFocus(true);
        setupSellStatus();
    }
}

inline void uGUIShop::updateGuide() {
    u32 dispBit = 0;
    if (mpItem != nullptr && mpBuy != nullptr && !mpBuy->isActive()) {
        if (!(mpItem != nullptr && mpItem->isFocus())) {
            dispBit = mType == sItemManager::cShop::SHOP_TYPE_ARMS ? SHOP_BIT_MAX : SHOP_SELL;
        }
    }
    if (mpItemDetail != nullptr && mpItemDetail->isVisible()) {
        if (mpItemDetail->getMaxPageNum() > 1) {
            dispBit |= SHOP_DETAIL;
        }
    }
    mGuide.setDispBit(dispBit);
}

inline void uGUIShop::updateListDisp() {
    mList.mCursor.setPosTargetY(mListBaseH + mList.getCurrentPos() * mListOfsH, false);
}

inline void uGUIShop::updateListPage() {
    saveMoney();
    updateListDisp();
    updateListInfoDisp();
    resetItemDetail();
}

inline uGUIShop::cScrollItemList::cScrollItemList(f32 Top, f32 Bottom, rItemList::rItemParam* pItem, u32 ItemId, u32 GoodsIndex, u32 Price) : uGUIBase::cScrollListInfoBase(Top, Bottom), mpItemParam(pItem), mItemId(ItemId), mGoodsIndex(GoodsIndex), mPrice(Price) {
}

inline MtAllocator* uGUIShop::cScrollItemList::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* uGUIShop::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIShop::DTI)->memAlloc(sz, align, ::uGUIShop::DTI.::MtDTI::getID());
}

inline void uGUIShop::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIShop::DTI)->memFree(p_addr);
}

inline void uGUIShop::nodispItemDetail() {
    if (this->mpItemDetail == nullptr) {
        return;
    }
    this->mpItemDetail->mIsDraw = false;
}

inline void* uGUIShop::cScrollDispList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIShop::cScrollDispList::DTI)->memAlloc(sz, align, ::uGUIShop::cScrollDispList::DTI.::MtDTI::getID());
}

inline void uGUIShop::cScrollDispList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIShop::cScrollDispList::DTI)->memFree(p_addr);
}

inline void* uGUIShop::cScrollItemList::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIShop::cScrollItemList::DTI)->memAlloc(sz, align, ::uGUIShop::cScrollItemList::DTI.::MtDTI::getID());
}

inline void uGUIShop::cScrollItemList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIShop::cScrollItemList::DTI)->memFree(p_addr);
}
