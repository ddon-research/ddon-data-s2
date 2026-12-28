#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "cUIObject.h"
#include "nCharacterData.h"
#include "sItemManager.h"
#include "uGUIBase.h"
#include "uGUIPopBase.h"
#include "uGUIStorage.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
namespace nGUIItem { class cItem; }
class uGUIItemBase01;

// Declarations
class uGUIItemBaggageEx;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uGUIItemBaggageEx : public uGUIStorage
{
public:
    enum ACCESS_TYPE
    {
        ACCESS_TYPE_UNKNOWN = 0,
        ACCESS_TYPE_FREE = 1,
        ACCESS_TYPE_EX_ACCOUNTING = 2,
        ACCESS_TYPE_BAGGAGE_ACCOUNTIONG = 3,
        ACCESS_TYPE_POST = 4,
        ACCESS_TYPE_NUM = 5,
    };
    enum
    {
        INPUT_EVENT_BAGGAGE_EX_START = 74,
        INPUT_EVENT_BAGGAGE_EX_STORAGE_CHANGE = 75,
        INPUT_EVENT_BAGGAGE_EX_PULLDOWN = 76,
        INPUT_EVENT_BAGGAGE_EX_PULLDOWN_MOUSE = 77,
        INPUT_EVENT_BAGGAGE_EX_END = 78,
        INPUT_EVENT_BAGGAGE_EX_LR_STORAGE_CHANGE = 79,
    };
    enum
    {
        FLOW_WAIT_PULLDOWN = 13,
        FLOW_WAIT_SHARE_PULLDOWN = 14,
        FLOW_CHANGE_PULLDOWN = 15,
    };
    enum
    {
        EX_TYPE_BAG_USE = 0,
        EX_TYPE_BAG_MATERIAL = 1,
        EX_TYPE_BAG_EQUIP = 2,
        EX_TYPE_BAG_JOB = 3,
        EX_TYPE_BAG_ALL = 4,
        EX_TYPE_STORAGE = 5,
        EX_TYPE_STORAGE_EX = 6,
        EX_TYPE_BAGGAGE_FREE = 7,
        EX_TYPE_BAGGAGE_RENTAL = 8,
        EX_TYPE_POST = 9,
        EX_TYPE_NUM = 10,
    };
    enum ITM_GUIDE_BIT
    {
        ITM_CHECK = 1,
        ITM_TRANS_LEFT = 2,
        ITM_TRANS_RIGHT = 4,
        ITM_CHECK_ALL = 8,
        ITM_CHECK_ALL_CLEAR = 16,
        ITM_CATCH = 32,
        ITM_CHG_INF = 64,
        ITM_SCM = 128,
        ITM_BIT_MAX = 8,
    };
public:
    class MyDTI;
    class cStorageData;
public:
    typedef struct
    {
    public:
        nItem::E_STORAGE_TYPE mStorageType;  // offset: 0x0
        uGUIItemBaggageEx::ACCESS_TYPE mType;  // offset: 0x4
        u8 mMsgIndex;  // offset: 0x8
        u8 mMsgSubMenuIndex;  // offset: 0x9
    } STORAGE_DATA;
public:
    typedef struct
    {
    public:
        nItem::E_STORAGE_TYPE mStartStorageLeft;  // offset: 0x0
        nItem::E_STORAGE_TYPE mStartStorageRight;  // offset: 0x4
    } START_STORAGE_DATA;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class cStorageData : public cUIObject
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
        cStorageData();
        cStorageData(const uGUIItemBaggageEx::STORAGE_DATA* pData);
        virtual ~cStorageData() {}
        void init();
    public:
        uGUIItemBaggageEx::STORAGE_DATA mData;  // offset: 0x8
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
    uGUIItemBaggageEx();
    uGUIItemBaggageEx(const START_STORAGE_DATA* pStorage);
    uGUIItemBaggageEx(nCharacterData::ITEM_BAG_TYPE type);
    uGUIItemBaggageEx(nItem::E_STORAGE_TYPE type);
    virtual ~uGUIItemBaggageEx();
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    virtual void setFlowId(u32 flowId);  // vtable slot 124
    virtual sItemManager::cItemBag::ITEM_CATEGORY getTab2Category();  // vtable slot 164
    virtual void refresh();  // vtable slot 131
    nItem::E_STORAGE_TYPE getShareUnitServerStorageType();
    void setStorageErrAnounce(ACCESS_TYPE accessType, bool isSet);
    bool isStorageErrAnounce(ACCESS_TYPE accessType);
    virtual void evCancelFunc(cControl::Message* msg);  // vtable slot 146
    virtual u32 evSubMenu(cControl::Message* msg);  // vtable slot 185
    u32 evSendEx(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu1(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu2(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu3(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu4(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu5(MtObject* pCaller, MtObject* pData);
    u32 evSendExMenu6(MtObject* pCaller, MtObject* pData);
    u32 evSendNumEx(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu1(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu2(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu3(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu4(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu5(MtObject* pCaller, MtObject* pData);
    u32 evSendNumExMenu6(MtObject* pCaller, MtObject* pData);
    u32 evSendsEx(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu1(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu2(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu3(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu4(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu5(MtObject* pCaller, MtObject* pData);
    u32 evSendsExMenu6(MtObject* pCaller, MtObject* pData);
    u32 evStorageDesignationCore(MtObject* pCaller, MtObject* pData, bool isNum);
    u32 evStorageDesignation(MtObject* pCaller, MtObject* pData);
    u32 evStorageDesignationNum(MtObject* pCaller, MtObject* pData);
    u32 evSellsEx(MtObject* pCaller, MtObject* pData);
    u32 evCtrlPullDownDecide(cControl::Message* msg);
    u32 evCtrlStorage(cControl::Message* msg);
    virtual u32 evCtrlChangeBox(cControl::Message* msg);  // vtable slot 181
protected:
    virtual void createVlistCtrl();  // vtable slot 145
    virtual bool exchangeStorageCatchItem();  // vtable slot 143
    virtual bool exchangeCatchItem(nItem::E_STORAGE_TYPE* pTargetType, nItem::E_STORAGE_TYPE* pBaseType);  // vtable slot 144
    virtual void updateInit();  // vtable slot 93
    virtual void updateWait();  // vtable slot 112
    virtual void updateMoveItem();  // vtable slot 147
    virtual void updateExit();  // vtable slot 113
    void updatePullDown();
    void updateShareWaitPullDown();
    void updateSharePullDownChange();
    virtual void setTitle();  // vtable slot 141
    virtual void setupGuideBtn();  // vtable slot 169
    virtual void setGuideBtn();  // vtable slot 170
    virtual bool getVListChange();  // vtable slot 172
    void setServerStorageType(nItem::E_STORAGE_TYPE type);
    virtual void setWindowMouseOver();  // vtable slot 171
    virtual bool isMatrixHeightLimitOver();  // vtable slot 137
    virtual bool isChangeRow();  // vtable slot 188
    virtual bool isUseBaggage();  // vtable slot 195
private:
    virtual void loadItemEx();  // vtable slot 189
    virtual bool subMenuItemSpaceSetting(MtObject* p);  // vtable slot 157
    virtual bool subMenuItemSetting(MtObject* p);  // vtable slot 155
    virtual bool subMenuItemsSetting(MtObject* p);  // vtable slot 156
    void setToggleBtn();
    virtual u32 getToggleType();  // vtable slot 190
    virtual u32 getToggleSwitchMsg();  // vtable slot 191
    virtual uGUIItemBase01* createShareUnit();  // vtable slot 192
    virtual u8 getRowEx();  // vtable slot 193
    virtual void setShareUnitStorageChange(nGUIItem::cItem* pItem);  // vtable slot 194
    void setStorageType(nItem::E_STORAGE_TYPE storageType);
    const STORAGE_DATA* getStorageData(u32 index);
    virtual void createStorageListCore(nItem::E_STORAGE_TYPE exclusionStorage);  // vtable slot 196
    void createStorageList(nItem::E_STORAGE_TYPE exclusionStorage);
    cStorageData* getStorageData();
    void setupPullDown();
    void changePullDown();
    void setGuideWindowSize();
    void initialize();
    void getStorageAccessStatus(ACCESS_TYPE accessType, uGUIPopBase::MODE& mode, uGUIPopBase::MODE& onlineShopMenuMode, s32& errMsg, bool& isAccess, bool& isSell);
protected:
    MtTypedArray<cStorageData> mStorageList;  // offset: 0x1168
    nItem::E_STORAGE_TYPE mShareUnitStartStorage;  // offset: 0x1188
private:
    uGUIBase::cHorizontalList* mpCtrlStorage;  // offset: 0x1190
    uGUIBase::cReferenceUIPullDown mStoragePullDown;  // offset: 0x11a0
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuideSTO[7];  // offset: 0x17b0
    sItemManager::cItemBag::ITEM_CATEGORY mCategory;  // offset: 0x18c8
    bool mIsStorageErrAnaunce[5];  // offset: 0x18cc
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[8];  // offset: 0x18d8
    f32 mGuideWindowSize;  // offset: 0x1a18
    nItem::E_STORAGE_TYPE mMenuStorageTo[6];  // offset: 0x1a1c
public:
    static MyDTI DTI;
private:
    static const u32 STORAGE_SELECT_MENU_MAX = 6;
};

inline void* uGUIItemBaggageEx::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uGUIItemBaggageEx::cStorageData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

#include <string.h>
inline void uGUIItemBaggageEx::createStorageList(nItem::E_STORAGE_TYPE exclusionStorage) {
    createStorageListCore(exclusionStorage);
    if (mpCtrlStorage != nullptr) {
        mpCtrlStorage->resetItemNum(mStorageList.length(), nullptr, 0);
    }
}

inline void uGUIItemBaggageEx::getStorageAccessStatus(uGUIItemBaggageEx::ACCESS_TYPE accessType, uGUIPopBase::MODE& mode, uGUIPopBase::MODE& onlineShopMenuMode, s32& errMsg, bool& isAccess, bool& isSell) {
    mode = uGUIPopBase::MODE_DEFAULT;
    onlineShopMenuMode = uGUIPopBase::MODE_DISABLE;
    errMsg = -1;
    isAccess = true;
    isSell = true;
    switch (accessType) {
    case ACCESS_TYPE_EX_ACCOUNTING:
        if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
            mode = uGUIPopBase::MODE_DISABLE;
            onlineShopMenuMode = uGUIPopBase::MODE_DEFAULT;
            errMsg = 271;
            isAccess = false;
        }
        break;
    case ACCESS_TYPE_BAGGAGE_ACCOUNTIONG:
        if (!sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_BAGGAGE_RENTAL01)) {
            mode = uGUIPopBase::MODE_DISABLE;
            onlineShopMenuMode = uGUIPopBase::MODE_DEFAULT;
            errMsg = 271;
            isAccess = false;
        }
        break;
    case ACCESS_TYPE_POST:
        mode = uGUIPopBase::MODE_DISABLE;
        errMsg = 491;
        isAccess = false;
        isSell = false;
        break;
    case ACCESS_TYPE_UNKNOWN:
        mode = uGUIPopBase::MODE_DISABLE;
        errMsg = 271;
        isAccess = false;
        isSell = false;
        break;
    default:
        break;
    }
}

inline uGUIItemBaggageEx::cStorageData* uGUIItemBaggageEx::getStorageData() {
    if (mStoragePullDown.getIdx() >= 0 && mStorageList.length() > mStoragePullDown.getIdx()) {
        cStorageData* pData = mStorageList.at(mStoragePullDown.getIdx());
        if (pData != nullptr) {
            return pData;
        }
    }
    return nullptr;
}

inline void uGUIItemBaggageEx::initialize() {
    orBaseF(BASEF_WINDOW);
    mCtrlFocus = CF_VLIST;
    mCtrlFocusOld = CF_VLIST;
    for (u32 i = 0; i < STO_BIT_MAX; i++) {
        memset(&mTblGuideSTO[i], 0, sizeof(mTblGuideSTO[i]));
    }
    memset(mMenuStorageTo, 0, sizeof(mMenuStorageTo));
    mpCtrlStorage = nullptr;
    mPageTabNo = 0;
    mSwitch = SW_CHEST;
    mStorageType = nCharacterData::ITEM_BAG_TYPE_MAX;
    mStorageList.setAutoDelete(true);
    mShareUnitStartStorage = nItem::STORAGE_TYPE_INVALID;
    mGuideWindowSize = 0.0f;
    memset(mIsStorageErrAnaunce, 0, sizeof(mIsStorageErrAnaunce));
    mCategory = sItemManager::cItemBag::ITEM_CATEGORY_NONE;
}

inline void uGUIItemBaggageEx::setStorageErrAnounce(uGUIItemBaggageEx::ACCESS_TYPE accessType, bool isSet) {
    if (mIsShareSameUnit) {
        uGUIItemBaggageEx* pUnit = static_cast<uGUIItemBaggageEx*>(mpShareUnit);
        if (pUnit != nullptr) {
            pUnit->setStorageErrAnounce(accessType, isSet);
        }
    } else {
        mIsStorageErrAnaunce[accessType] = isSet;
    }
}

inline void uGUIItemBaggageEx::setStorageType(nItem::E_STORAGE_TYPE storageType) {
    mCategory = sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
    mStorageType = sItemManager::getInstance()->getItemBagTypeToServer(storageType);
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(storageType);
    if (pBag != nullptr) {
        mCategory = pBag->convServerSlotType(storageType);
    }
}

inline uGUIItemBaggageEx::cStorageData::cStorageData() {
    init();
}

inline void uGUIItemBaggageEx::cStorageData::init() {
    mData.mStorageType = nItem::STORAGE_TYPE_INVALID;
    mData.mType = ACCESS_TYPE_UNKNOWN;
    mData.mMsgIndex = 0;
    mData.mMsgSubMenuIndex = 0;
}

inline MtAllocator* uGUIItemBaggageEx::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemBaggageEx::DTI);
}

inline void uGUIItemBaggageEx::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemBaggageEx::DTI)->memFree(p_addr);
}

inline MtAllocator* uGUIItemBaggageEx::cStorageData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIItemBaggageEx::cStorageData::DTI);
}

inline void uGUIItemBaggageEx::cStorageData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIItemBaggageEx::cStorageData::DTI)->memFree(p_addr);
}
