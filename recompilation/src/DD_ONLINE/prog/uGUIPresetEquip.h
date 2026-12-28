#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "nCharacterData.h"
#include "uGUIBase.h"

// Forward declarations
class CDataChangeEquipJobItem;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class MtString;
class cContextInstHm;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class cGUIObjPolygon;
class cGUIObjTexture;
class cItemParam;
class rGUI;
class rGUIMessage;
class uGUIPopCmd01;

// Declarations
class uGUIPresetEquip;

// Type aliases from DWARF
using ChangeEquipJobItemVec = MtTypedArray<CDataChangeEquipJobItem>;
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPresetEquip : public uGUIBase
{
public:
    enum
    {
        FLOW_NONE = 0,
        FLOW_SERVER_WAIT = 1,
        FLOW_LIST = 2,
        FLOW_CMD = 3,
        FLOW_RENAME = 4,
        FLOW_RENAME_INPUT = 5,
        FLOW_CHANGE_WAIT = 6,
        FLOW_EQUIP_JOB_ITEM_WAIT = 7,
        FLOW_CHANGE_COMPLETE = 8,
        FLOW_END = 9,
    };
    enum
    {
        CMD_NONE = 0,
        CMD_00 = 1,
        CMD_01 = 2,
        CMD_02 = 3,
    };
    enum
    {
        PRESET_RESULT_NONE = 0,
        PRESET_RESULT_CHANGE = 1,
        PRESET_RESULT_NO_CHANGE = 2,
    };
    enum
    {
        BTN_YES = 0,
        BTN_NO = 1,
        BTN_NUM = 2,
    };
    enum
    {
        REQ_FLAG_SET_PRESET_EQUIP = 0,
        REQ_FLAG_SET_PRESET_NAME = 1,
        REQ_FLAG_SET_EQUIP_JOB_ITEM = 2,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_CANCEL = 67,
        INPUTEVENT_ADJUST_CURSOR = 68,
    };
public:
    class MyDTI;
    struct stMain;
    struct stList;
    class cListItem;
    struct stEquip;
    struct stEquipItem;
    struct stName;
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
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIInstAnimation* mpInstAnimFrame;  // offset: 0x8
        cGUIObjMessage* mpObjMsgTitle;  // offset: 0x10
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
        cGUIObjMessage* mpObjMsgNum;  // offset: 0x58
        cGUIObjMessage* mpObjMsgName;  // offset: 0x60
        static MyDTI DTI;
    };
public:
    struct stEquipItem
    {
    public:
        stEquipItem();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        uGUIBase::cReferenceUIIconEquip mIcon;  // offset: 0x10
    };
public:
    struct stName
    {
    public:
        stName();
    public:
        cGUIInstNull* mpInstNull;  // offset: 0x0
        cGUIObjMessage* mpObjMsg;  // offset: 0x8
        uGUIBase::cReferenceUITextBox mTextBox;  // offset: 0x10
        uGUIBase::cReferenceUIButton mButton[2];  // offset: 0x178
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
        u32 mPresetNo;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    struct stList
    {
    public:
        stList();
    public:
        cGUIInstAnimation* mpInstAnimMask;  // offset: 0x0
        uGUIPresetEquip::cListItem mList[10];  // offset: 0x8
        uGUIBase::cScrollList mListCtrl;  // offset: 0x420
        s32 mListOffset;  // offset: 0x6d0
        static const u32 list_num = 10;
    };
public:
    struct stEquip
    {
    public:
        stEquip();
    public:
        cGUIInstAnimation* mpInstAnimLoadIcon;  // offset: 0x0
        cGUIObjMessage* mpObjMsgTall;  // offset: 0x8
        cGUIObjMessage* mpObjMsgWeight;  // offset: 0x10
        cGUIObjMessage* mpObjMsgWeightRank;  // offset: 0x18
        cGUIObjTexture* mpObjTexMockup;  // offset: 0x20
        cGUIObjTexture* mpObjTexSex;  // offset: 0x28
        cGUIObjPolygon* mpObjPolyGauge;  // offset: 0x30
        uGUIPresetEquip::stEquipItem mItem[17];  // offset: 0x40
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
    uGUIPresetEquip();
    virtual ~uGUIPresetEquip();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void updatePtr();  // vtable slot 17
    void setData(const cContextInstHm* pContext, u32 pawn_id, u32 sex, f32 height, bool is_mirage);
    u32 getPresetResult();
    bool isMoveList();
    void resetMoveList();
    s32 getPresetNo();
    void setLoading(bool isLoading);
private:
    void setFlowId(u32 flow_id, bool isInit);
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void updateMove();
    void updateExit();
    void setupList();
    void adjustListCursor();
    void setupEquipList();
    void setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index);
    void hideListItem(uGUIBase::cScrollListItemBase* pItemBase);
    cListInfo* getListInfo(u32 index);
    cListInfo* getListInfo();
    void setupCmd();
    void updateCmd();
    void initRename();
    void setupRename();
    void adjustRenameCursor();
    void setupRenameInput();
    void updateRenameInput();
    void changeEquip();
    u32 getBoxEmpty(bool isBoxEx);
    cItemParam* getJobItemParam(u32 item_id);
    cItemParam* getItemParamFromBox(MT_CTSTR uid, nCharacterData::ITEM_BAG_TYPE& bag_type);
    void updateChangeWait();
    u32 callbackCmd00(MtObject* pCaller, MtObject* pDummy);
    u32 callbackCmd01(MtObject* pCaller, MtObject* pDummy);
    u32 callbackCmd02(MtObject* pCaller, MtObject* pDummy);
    void eventDecide();
    void eventCancel();
    void eventAdjustCursor();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlAdjustCursor(cControl::Message* msg);
    u32 evCtrlMouseClick(cControl::Message* msg);
    void setCtrlFocus(cControl*, bool);
    s32 getCtrlPos(cControl* pCtrl);
    void setCtrlPos(cControl* pCtrl, s32 pos);
    bool isRequest(u32 flag);
    void setRequest(u32 flag);
    void clearRequest(u32 flag);
    void requestServer(u32 next_flow_id);
    bool requestSetPresetEquip();
    void callbackSetPresetEquip();
    bool requestSetPresetName();
    void callbackSetPresetname();
    bool requestSetEquipJobItem();
    void callbackSetEquipJobItem();
    const cContextInstHm* getContext();
    bool isEquipEnable(u32 preset_no);
    bool isEnableItem(u32 slot, MT_CTSTR UID);
    bool isEnableItem(u32 slot, cItemParam* pParam);
    MT_CTSTR getMsg(u32 index);
    MT_CTSTR getMenuCmnMsg(u32 index);
    MT_CTSTR getCmnMsg(u32 index);
private:
    cGUIInstNull* mpInstNull;  // offset: 0x8c8
    rGUI* mpGUIRes;  // offset: 0x8d0
    rGUIMessage* mpGMDRes;  // offset: 0x8d8
    rGUIMessage* mpGMDMenuCmn;  // offset: 0x8e0
    u32 mFlowId;  // offset: 0x8e8
    u32 mNextFlowId;  // offset: 0x8ec
    u32 mCmdResult;  // offset: 0x8f0
    u32 mRequestFlag;  // offset: 0x8f4
    u32 mPresetResult;  // offset: 0x8f8
    s32 mPresetNo;  // offset: 0x8fc
    s32 mPawnId;  // offset: 0x900
    u32 mSex;  // offset: 0x904
    f32 mHeight;  // offset: 0x908
    MtString mPresetName;  // offset: 0x910
    bool mIsMirage;  // offset: 0x918
    bool mIsChange;  // offset: 0x919
    bool mIsMoveList;  // offset: 0x91a
    bool mIsLoading;  // offset: 0x91b
    bool mIsDrawMockup;  // offset: 0x91c
    bool mIsInitList;  // offset: 0x91d
    stMain mMain;  // offset: 0x920
    stList mList;  // offset: 0xa30
    stEquip mEquip;  // offset: 0x1110
    stName mName;  // offset: 0x2cf0
    cControl* mpDecideCtrl;  // offset: 0x3188
    cControl* mpCancelCtrl;  // offset: 0x3190
    uGUIBase::cVerticalList* mpRenameCtrl;  // offset: 0x3198
    uGUIBase::cHorizontalList* mpButtonCtrl;  // offset: 0x31a0
    uGUIPopCmd01* mpGUIPopCmd;  // offset: 0x31a8
    const cContextInstHm* mpContext;  // offset: 0x31b0
    ChangeEquipJobItemVec mEquipJobItem;  // offset: 0x31b8
    MtStringEx<64> mTempStr;  // offset: 0x31d8
public:
    static MyDTI DTI;
};

inline void* uGUIPresetEquip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uGUIPresetEquip::getPresetResult() {
    return this->mPresetResult;
}

inline void uGUIPresetEquip::resetMoveList() {
    this->mIsMoveList = false;
}

inline s32 uGUIPresetEquip::getPresetNo() {
    return this->mPresetNo;
}

inline const cContextInstHm* uGUIPresetEquip::getContext() {
    return this->mpContext;
}

inline void* uGUIPresetEquip::cListItem::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPresetEquip::cListItem::cListItem() {
    this->mpObjMsgName = nullptr;
    this->mpObjMsgNum = nullptr;
}

inline uGUIPresetEquip::stName::stName() : mpObjMsg(static_cast<cGUIObjMessage*>(nullptr)), mpInstNull(static_cast<cGUIInstNull*>(nullptr)) {
}

inline void* uGUIPresetEquip::cListInfo::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uGUIPresetEquip::cListInfo::cListInfo() : uGUIBase::cScrollListInfoBase(0.0f, 0.0f) {
    this->mPresetNo = 0;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uGUIPresetEquip::adjustListCursor() {
    mList.mListCtrl.setEnableKey(true);
    mList.mListCtrl.setAutoDispCursorPointer(true);
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        mPresetNo = pInfo->mPresetNo;
        mIsDrawMockup = static_cast<sGUIExt*>(sGUI::getInstance())->getPresetEquipInfo(mPresetNo).JobId != 0;
    }
    setupEquipList();
    mIsMoveList = true;
}

inline void uGUIPresetEquip::adjustRenameCursor() {
    mName.mTextBox.setFocus(false);
    mName.mButton[BTN_YES].setFocus(false);
    mName.mButton[BTN_NO].setFocus(false);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (getCtrlPos(mpRenameCtrl) == 0) {
        mName.mTextBox.setFocus(true);
    } else {
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (getCtrlPos(mpButtonCtrl) == BTN_YES) {
            mName.mButton[BTN_YES].setFocus(true);
        } else {
            mName.mButton[BTN_NO].setFocus(true);
        }
    }
}

inline void uGUIPresetEquip::clearRequest(u32 flag) {
    mRequestFlag &= ~(1u << flag);
}

inline s32 uGUIPresetEquip::getCtrlPos(cControl* pCtrl) {
    return pCtrl != nullptr ? pCtrl->getCurrentPos() : 0;
}

inline uGUIPresetEquip::cListInfo* uGUIPresetEquip::getListInfo(u32 index) {
    return static_cast<cListInfo*>(mList.mListCtrl.getInfo(index));
}

inline uGUIPresetEquip::cListInfo* uGUIPresetEquip::getListInfo() {
    return getListInfo(mList.mListCtrl.getListPos());
}

inline MT_CTSTR uGUIPresetEquip::getMsg(u32 index) {
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, index);
}

inline bool uGUIPresetEquip::isEquipEnable(u32 preset_no) {
    const cContextInstHm* pContext = mpContext;
    if (pContext == nullptr) {
        return false;
    }
    const cGUIExtNetMgr::PresetEquipInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getPresetEquipInfo(preset_no);
    return info.JobId != 0;
}

inline bool uGUIPresetEquip::isMoveList() {
    return mIsMoveList;
}

inline bool uGUIPresetEquip::isRequest(u32 flag) {
    return (mRequestFlag & (1u << flag)) != 0;
}

inline void uGUIPresetEquip::setLoading(bool isLoading) {
    mIsLoading = isLoading;
}

inline void uGUIPresetEquip::setRequest(u32 flag) {
    mRequestFlag |= 1 << flag;
}

inline void uGUIPresetEquip::setupRename() {
    const cGUIExtNetMgr::PresetEquipInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getPresetEquipInfo(mPresetNo);
    const bool isChange = mPresetName != info.Name;
    mName.mButton[BTN_YES].setEnable(isChange);
}

inline void uGUIPresetEquip::setupRenameInput() {
    mName.mTextBox.wakeupKeyboard(2, mPresetName.ptr());
}

inline void uGUIPresetEquip::updateChangeWait() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList == nullptr) {
        setFlowId(FLOW_EQUIP_JOB_ITEM_WAIT, true);
    }
}

inline void uGUIPresetEquip::updateCmd() {
    if (mpGUIPopCmd != nullptr) {
        return;
    }
    switch (mCmdResult) {
    case CMD_NONE:
        setFlowId(FLOW_LIST, true);
        break;
    case CMD_00:
        changeEquip();
        break;
    case CMD_01:
        setRequest(REQ_FLAG_SET_PRESET_EQUIP);
        requestServer(FLOW_LIST);
        break;
    case CMD_02:
        setFlowId(FLOW_RENAME, true);
        break;
    }
}

inline uGUIPresetEquip::stEquipItem::stEquipItem() : mpInstNull(nullptr) {
}

__attribute__((used)) inline uGUIPresetEquip::stList::stList() : mpInstAnimMask(nullptr) {
    // unproven
    mListOffset = 0;
}

inline uGUIPresetEquip::stMain::stMain() : mpInstNull(nullptr), mpInstAnimFrame(nullptr), mpObjMsgTitle(nullptr) {
}

inline MtAllocator* uGUIPresetEquip::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::DTI);
}

inline void uGUIPresetEquip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::DTI)->memFree(p_addr);
}

inline void* uGUIPresetEquip::cListItem::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::cListItem::DTI)->memAlloc(sz, align, ::uGUIPresetEquip::cListItem::DTI.::MtDTI::getID());
}

inline void uGUIPresetEquip::cListItem::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::cListItem::DTI)->memFree(p_addr);
}

inline void* uGUIPresetEquip::cListInfo::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::cListInfo::DTI)->memAlloc(sz, align, ::uGUIPresetEquip::cListInfo::DTI.::MtDTI::getID());
}

inline void uGUIPresetEquip::cListInfo::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPresetEquip::cListInfo::DTI)->memFree(p_addr);
}
