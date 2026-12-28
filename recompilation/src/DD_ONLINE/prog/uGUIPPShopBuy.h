#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cGUIObjMessage;
class rGUI;
class rGUIMessage;
class uGUISystemMsg;

// Declarations
class uGUIPPShopBuy;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uGUIPPShopBuy : public uGUIBase
{
public:
    enum
    {
        LIST_V_BUY_MYBAG = 0,
        LIST_V_BUY_BOX = 1,
        LIST_V_BUY_BUTTON = 2,
        LIST_V_BUY_NUM = 3,
    };
    enum
    {
        BUTTON_POS_OK = 0,
        BUTTON_POS_NG = 1,
    };
    enum
    {
        GUIDE_INP_NUM = 1,
        GUIDE_BIT_MAX = 1,
    };
    enum
    {
        CLICK_OK = 0,
        CLICK_NG = 1,
    };
    enum
    {
        INPUTEVENT_END = 66,
        INPUTEVENT_PUSH0_LARROW = 67,
        INPUTEVENT_PUSH0_RARROW = 68,
        INPUTEVENT_PUSH1_LARROW = 69,
        INPUTEVENT_PUSH1_RARROW = 70,
        INPUTEVENT_UPDATECURSOR = 71,
        INPUTEVENT_DECIDE = 72,
        INPUTEVENT_BUY = 73,
        INPUTEVENT_SELL = 74,
        INPUTEVENT_DENY = 75,
        INPUTEVENT_UPDATEDISP = 76,
        INPUTEVENT_STARTEDIT = 77,
    };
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
    uGUIPPShopBuy();
    virtual ~uGUIPPShopBuy();
    virtual bool loadResource();  // vtable slot 76
    virtual void updatePtr();  // vtable slot 17
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    bool isDecide();
    bool isCancel();
    bool isActiveBuy();
    u32 getBagNum();
    u32 getStorageNum();
    u32 getItemNum();
    u64 getItemPrice();
    void beginBuy(u32 itemId, u64 price, u64 savePrice, s32 limit);
    void endBuy();
private:
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void initBuy();
    void setupBuy();
    void updateInit();
    void updateWait();
    void updateMove();
    void openDialog();
    void setFocusBuy(bool isFocus);
    void updateItem();
    void updateCursor();
    bool isBuyCheck();
    void calcBagHaveNum();
    u32 evCtrlCancel(cControl::Message* pMsg);
    u32 evCtrlDecide(cControl::Message* pMsg);
    u32 evCtrlStartNumEdit(cControl::Message* pMsg);
    u32 evCtrlMouseClick(cControl::Message* pMsg);
    u32 evCtrlCursorUD(cControl::Message* pMsg);
    u32 evCtrlCursorLR(cControl::Message* pMsg);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    uGUIBase::cVerticalList* mpCtrl;  // offset: 0x8d8
    uGUIBase::cReferenceUIButton mDecide;  // offset: 0x8e0
    uGUIBase::cReferenceUIButton mCancel;  // offset: 0xa70
    uGUIBase::cReferenceUINumBox mBagBox;  // offset: 0xc00
    uGUIBase::cReferenceUINumBox mStorageBox;  // offset: 0xd18
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0xe30
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[1];  // offset: 0xec8
    uGUISystemMsg* mpDialog;  // offset: 0xef0
    cGUIObjMessage* mpMoney;  // offset: 0xef8
    u32 mItemId;  // offset: 0xf00
    u64 mItemPrice;  // offset: 0xf08
    u64 mSavePrice;  // offset: 0xf10
    u32 mBuyLimit;  // offset: 0xf18
    u32 mBagNum;  // offset: 0xf1c
    u64 mBagPrice;  // offset: 0xf20
    u32 mStorageNum;  // offset: 0xf28
    u64 mStoragePrice;  // offset: 0xf30
    u32 mLimit[7];  // offset: 0xf38
    bool mIsDecide;  // offset: 0xf54
    bool mIsCancel;  // offset: 0xf55
    bool mIsFocus;  // offset: 0xf56
    bool mIsActive;  // offset: 0xf57
    u32 mButtonPos;  // offset: 0xf58
public:
    static MyDTI DTI;
};

inline void* uGUIPPShopBuy::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uGUIPPShopBuy::getBagNum() {
    return this->mBagNum;
}

inline u32 uGUIPPShopBuy::getStorageNum() {
    return this->mStorageNum;
}

inline u32 uGUIPPShopBuy::getItemNum() {
    return this->mStorageNum;
}

inline u64 uGUIPPShopBuy::getItemPrice() {
    return this->mItemPrice;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool uGUIPPShopBuy::isActiveBuy() {
    return mIsActive;
}

inline bool uGUIPPShopBuy::isBuyCheck() {
    if ((mBagNum + getItemNum()) != 0) {
        if (mSavePrice >= (getItemPrice() * (mBagNum + getItemNum()))) {
            return true;
        }
    }
    return false;
}

inline bool uGUIPPShopBuy::isCancel() {
    return mIsCancel;
}

inline bool uGUIPPShopBuy::isDecide() {
    return mIsDecide;
}

inline void uGUIPPShopBuy::setFocusBuy(bool isFocus) {
    mIsFocus = isFocus;
    if (mpCtrl != nullptr) {
        if (isFocus) {
            mpCtrl->clrCtrlF(8u);
        }
        mpCtrl->setFocus(isFocus);
    }
    setWindowActive(isFocus);
}

inline MtAllocator* uGUIPPShopBuy::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPPShopBuy::DTI);
}

inline void uGUIPPShopBuy::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPPShopBuy::DTI)->memFree(p_addr);
}
