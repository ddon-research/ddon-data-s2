#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "nCharacterData.h"
#include "rItemList.h"
#include "sItemManager.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cControl;
class cEquipData;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cItemParam;
class rGUI;
class rGUIMessage;

// Declarations
class uGUIPopItemSelect;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPopItemSelect : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_LIST = 1,
        FLOW_END = 2,
    };
    enum
    {
        SELECT_NONE = 0,
        SELECT_DECIDE = 1,
        SELECT_CANCEL = 2,
    };
    enum
    {
        TYPE_BAG = 0,
        TYPE_BOX = 1,
        TYPE_MAX = 2,
    };
    enum
    {
        GUIDE_ITEM_DETAIL = 0,
        GUIDE_NUM = 1,
        GUIDE_ITEM_DETAIL_BIT = 1,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_ADJUST_CURSOR = 68,
        INPUTEVENT_TOGGLE = 69,
    };
public:
    class MyDTI;
    struct stMain;
    struct stList;
    class cListItem;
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
        uGUIBase::cReferenceUIToggleBtn mToggle;  // offset: 0x8
        uGUIBase::cReferenceUICloseBtn mClose;  // offset: 0xb8
        uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x110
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
        virtual ~cListItem();
    public:
        cGUIInstNull* mpInstNullIcon;  // offset: 0x58
        uGUIBase::cReferenceUIIconItem mIcon;  // offset: 0x60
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
        cListInfo(cItemParam* pParam, nCharacterData::ITEM_BAG_TYPE bag_type, bool isEnable);
        virtual void addMouseTouchList(cControl* pCtrl, s32 pos);  // vtable slot 6
    public:
        cItemParam* mpParam;  // offset: 0x28
        nCharacterData::ITEM_BAG_TYPE mBagType;  // offset: 0x30
        bool mIsEnable;  // offset: 0x34
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        uGUIPopItemSelect::cListItem mList[30];  // offset: 0x10
        uGUIBase::cScrollList mListCtrl;  // offset: 0x3850
        s32 mOffset;  // offset: 0x3b00
        static const s32 num_x = 5;
        static const s32 num_y = 4;
        static const s32 num_in_page = 20;
        static const s32 list_num = 30;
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
    uGUIPopItemSelect();
    virtual ~uGUIPopItemSelect();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    void setData(u32 bag_type, u32 job_id, u32 lv, u32 sex_type, cEquipData* pEqData, u32 slot_no, u32 sub_ctgr, bool is_mirage);
    u32 getSelectResult();
    cItemParam* getSelectedItem();
    cItemParam* getMouseOverItem();
    nCharacterData::ITEM_BAG_TYPE getBagType();
    nCharacterData::ITEM_BAG_TYPE getSelectBagType();
    void setGuideItemDetail(bool isDisp);
private:
    void begin();
    void setFlowId(u32 flow_id);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateInit();
    void updateMove();
    void updateExit();
    void setupList();
    void addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE bag_type);
    void addInfo(cItemParam* pParam, nCharacterData::ITEM_BAG_TYPE bag_type, bool isJobItem);
    void addInfo(cListInfo* pInfo);
    void addBlank();
    sItemManager::cItemBag::ITEM_CATEGORY getItemCategory(nCharacterData::ITEM_BAG_TYPE bag_type);
    sItemManager::cItemBag::ITEM_CATEGORY getJobItemCategory(nCharacterData::ITEM_BAG_TYPE bag_type);
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    void eventDecide();
    void eventCancel();
    void eventAdjustCursor();
    void eventToggle();
    bool isStoragePossible(cItemParam* pParam);
    u32 getStorageEmptyNum();
    const cItemParam* getNowEquipItem();
    u32 getNowEquipItemNo();
    void adjustListCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlToggle(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    void addInstPosX(cGUIInstNull*, f32);
    void addInstPosY(cGUIInstNull*, f32);
    MT_CTSTR getMsg(u32 index);
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    rGUIMessage* mpGMDRes;  // offset: 0x8d0
    u32 mFlowId;  // offset: 0x8d8
    u32 mSelectResult;  // offset: 0x8dc
    cEquipData* mpEquipData;  // offset: 0x8e0
    nCharacterData::EQUIP_SLOT_TYPE mSlotNo;  // offset: 0x8e8
    rItemList::rItemParam::EQUIP_SUB_CATEGORY mEquipSubCtgr;  // offset: 0x8ec
    u32 mType;  // offset: 0x8f0
    nCharacterData::ITEM_BAG_TYPE mBagType;  // offset: 0x8f4
    u32 mJobId;  // offset: 0x8f8
    u32 mLv;  // offset: 0x8fc
    u32 mSexType;  // offset: 0x900
    bool mIsEnableOff;  // offset: 0x904
    bool mIsMirage;  // offset: 0x905
    stMain mMain;  // offset: 0x908
    stList mList;  // offset: 0xab0
    cControl* mpDecideCtrl;  // offset: 0x45c0
    cControl* mpCancelCtrl;  // offset: 0x45c8
    uGUIBase::cVerticalList* mpToggleCtrl;  // offset: 0x45d0
    uGUIBase::cMatrix* mpMatrixCtrl;  // offset: 0x45d8
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mGuideTable[1];  // offset: 0x45e0
public:
    static MyDTI DTI;
};

inline void* uGUIPopItemSelect::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uGUIPopItemSelect::getSelectResult() {
    return this->mSelectResult;
}

inline uGUIPopItemSelect::stMain::stMain() : mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)) {
}

inline void* uGUIPopItemSelect::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPopItemSelect::cListItem::cListItem() : mpInstNullIcon(static_cast<cGUIInstNull*>(nullptr)) {
}

inline uGUIPopItemSelect::cListItem::~cListItem() {
}

inline void* uGUIPopItemSelect::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPopItemSelect::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mpParam = nullptr;
    this->mBagType = static_cast<nCharacterData::ITEM_BAG_TYPE>(1);
    this->mIsEnable = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIPopItemSelect::addBlank() {
    addInfo(new (16u) cListInfo());
}

inline sItemManager::cItemBag::ITEM_CATEGORY uGUIPopItemSelect::getItemCategory(nCharacterData::ITEM_BAG_TYPE bag_type) {
    return bag_type == nCharacterData::ITEM_BAG_TYPE_PL ? sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM : sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
}

inline sItemManager::cItemBag::ITEM_CATEGORY uGUIPopItemSelect::getJobItemCategory(nCharacterData::ITEM_BAG_TYPE bag_type) {
    return bag_type == nCharacterData::ITEM_BAG_TYPE_PL ? sItemManager::cItemBag::ITEM_CATEGORY_JOB_ITEM : sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM;
}

inline uGUIPopItemSelect::cListInfo* uGUIPopItemSelect::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline uGUIPopItemSelect::cListInfo* uGUIPopItemSelect::getListInfo() {
    return getListInfo(mList.mListCtrl.getListPos());
}

inline MT_CTSTR uGUIPopItemSelect::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline uGUIPopItemSelect::cListInfo::cListInfo(cItemParam* pParam, nCharacterData::ITEM_BAG_TYPE bag_type, bool isEnable) : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    mpParam = pParam;
    mBagType = bag_type;
    mIsEnable = isEnable;
}

inline MtAllocator* uGUIPopItemSelect::cListInfo::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline uGUIPopItemSelect::stList::stList() : mpInstAnimMask(nullptr), mOffset(0) {
}

inline MtAllocator* uGUIPopItemSelect::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::DTI);
}

inline void uGUIPopItemSelect::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::DTI)->memFree(p_addr);
}

inline void* uGUIPopItemSelect::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::cListItem::DTI)->memAlloc(sz, align, ::uGUIPopItemSelect::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIPopItemSelect::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIPopItemSelect::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::cListInfo::DTI)->memAlloc(sz, align, ::uGUIPopItemSelect::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIPopItemSelect::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopItemSelect::cListInfo::DTI)->memFree(p_addr);
}
