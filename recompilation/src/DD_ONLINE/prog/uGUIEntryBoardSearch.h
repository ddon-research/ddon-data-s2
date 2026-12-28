#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cControl.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIInstAnimation;
class cGUIInstNull;
class cGUIObjMessage;
class rGUI;

// Declarations
class uGUIEntryBoardSearch;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIEntryBoardSearch : public uGUIsMenuBase
{
public:
    enum PR
    {
        PR_TEST = 0,
        PR_MAX = 1,
    };
    enum STATE
    {
        STATE_DEFAULT = 0,
        STATE_CHANGE = 1,
    };
    enum TEXTBOX_ID
    {
        TEXTBOX_NAME_FIRST = 0,
        TEXTBOX_NAME_LAST = 1,
        TEXTBOX_NUM = 2,
    };
    enum EBS_GUIDE_BIT
    {
        EBS_INP_NUM = 1,
        EBS_BIT_MAX = 1,
    };
    enum
    {
        TAB_L = 0,
        TAB_R = 1,
        TAB_MAX = 2,
    };
    enum CHECK_TYPE
    {
        CHECK_FRIEND_SEARCH = 0,
        CHECK_CLAN_SEARCH = 1,
        CHECK_PARTY_SEARCH = 2,
        CHECK_GROUP_SEARCH = 3,
        CHECK_LEVEL_SEARCH = 4,
        CHECK_ALL = 5,
        CHECK_PASS_SEARCH = 6,
        CHECK_IR = 7,
        CHECK_MAX = 8,
    };
    enum IR
    {
        IR_LV_MIN = 0,
        IR_LV_MAX = 1,
        IR_LV_NUM = 2,
    };
    enum SW
    {
        SW_TEST = 0,
    };
    enum
    {
        INPUTEVENT_DECIDE = 66,
        INPUTEVENT_V_MOVE = 67,
        INPUTEVENT_CURSOR_LEFT = 68,
        INPUTEVENT_CURSOR_RIGHT = 69,
        INPUTEVENT_START = 70,
        INPUTEVENT_TAB = 71,
    };
public:
    class MyDTI;
    struct guiInst;
    struct guiObj;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct guiInst
    {
    public:
        cGUIInstAnimation* msg_top;  // offset: 0x0
        cGUIInstAnimation* close_btn;  // offset: 0x8
        cGUIInstAnimation* msg_btn00;  // offset: 0x10
        cGUIInstAnimation* msg_btn01;  // offset: 0x18
        cGUIInstAnimation* msg_header00;  // offset: 0x20
        cGUIInstAnimation* checkbox00;  // offset: 0x28
        cGUIInstAnimation* msg_header01;  // offset: 0x30
        cGUIInstAnimation* msg_checkbox00;  // offset: 0x38
        cGUIInstAnimation* checkbox01;  // offset: 0x40
        cGUIInstAnimation* msg_checkbox01;  // offset: 0x48
        cGUIInstAnimation* icon_address;  // offset: 0x50
        cGUIInstAnimation* msg_textbox00;  // offset: 0x58
        cGUIInstAnimation* msg_textbox01;  // offset: 0x60
        cGUIInstAnimation* seach_base01;  // offset: 0x68
        cGUIInstNull* Null_lvlimit;  // offset: 0x70
        cGUIInstAnimation* checkbox02;  // offset: 0x78
        cGUIInstAnimation* checkbox010;  // offset: 0x80
        cGUIInstAnimation* msg_numbox00;  // offset: 0x88
        cGUIInstAnimation* msg_numbox01;  // offset: 0x90
        cGUIInstAnimation* fix_job00;  // offset: 0x98
        cGUIInstAnimation* fix_job01;  // offset: 0xa0
        cGUIInstAnimation* fix_job02;  // offset: 0xa8
        cGUIInstAnimation* fix_job03;  // offset: 0xb0
        cGUIInstAnimation* fix_job04;  // offset: 0xb8
        cGUIInstAnimation* fix_job05;  // offset: 0xc0
        cGUIInstAnimation* fix_job06;  // offset: 0xc8
        cGUIInstAnimation* fix_job07;  // offset: 0xd0
        cGUIInstAnimation* fix_job08;  // offset: 0xd8
        cGUIInstAnimation* fix_job09;  // offset: 0xe0
        cGUIInstAnimation* checkbox000;  // offset: 0xe8
        cGUIInstAnimation* msg_checkbox000;  // offset: 0xf0
        cGUIInstAnimation* icon_default;  // offset: 0xf8
        cGUIInstAnimation* msg_txt00;  // offset: 0x100
        cGUIInstAnimation* msg_txt01;  // offset: 0x108
        cGUIInstNull* Null_checklist10;  // offset: 0x110
        cGUIInstAnimation* checkbox10;  // offset: 0x118
        cGUIInstAnimation* msg_checkbox10;  // offset: 0x120
        cGUIInstNull* Null_checklist11;  // offset: 0x128
        cGUIInstAnimation* checkbox11;  // offset: 0x130
        cGUIInstAnimation* msg_checkbox11;  // offset: 0x138
        cGUIInstAnimation* checkbox03;  // offset: 0x140
        cGUIInstAnimation* msg_numbox02;  // offset: 0x148
        cGUIInstAnimation* msg_numbox03;  // offset: 0x150
    };
public:
    struct guiObj
    {
    public:
        cGUIObjMessage* msg_top_m_top00;  // offset: 0x0
        cGUIObjMessage* msg_header_m_header00[5];  // offset: 0x8
        cGUIObjMessage* msg_checkbox_m_checkbox[8];  // offset: 0x30
        cGUIObjMessage* msg_txt_m_txt[5];  // offset: 0x70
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
    uGUIEntryBoardSearch();
    virtual ~uGUIEntryBoardSearch();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    bool setProc(PR proc, bool force);
private:
    virtual void updateInit();  // vtable slot 93
    void updateWait();
    void updateExit();
    cGUIInstAnimation* getJobInst(s32 idx);
    virtual s32 getSMenuCursorX();  // vtable slot 70
    virtual s32 getSMenuCursorY();  // vtable slot 72
    bool isExistEditTextBox();
    bool isExistEditNumBox();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    void itemSizeReset();
    void onCloseTextBox(u32 textboxId);
    void onChangeLevelMin();
    void onChangeLevelMax();
    void onChangeIrMin();
    void onChangeIrMax();
    void evDecide();
    void evVMove();
    void evCursorLeft();
    void evCursorRight();
    void evStart();
    void evTab();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlCancel(cControl::Message* msg);
    u32 evCtrlVMove(cControl::Message* msg);
    u32 evCtrlCursorLeft(cControl::Message* msg);
    u32 evCtrlCursorRight(cControl::Message* msg);
    u32 evCtrlClick(cControl::Message* msg);
    u32 evCtrlOver(cControl::Message* msg);
    u32 evCtrlStart(cControl::Message* msg);
    u32 evCtrlTab(cControl::Message* msg);
private:
    guiInst mDataInst;  // offset: 0x958
    guiObj mDataObj;  // offset: 0xab0
    rGUI* mpGUIRes;  // offset: 0xb48
    PR mProc;  // offset: 0xb50
    STATE mState;  // offset: 0xb54
    s32 mLevelOffset;  // offset: 0xb58
    TEXTBOX_ID mTextBoxId;  // offset: 0xb5c
    u32 mTabType;  // offset: 0xb60
    nDDOUtility::cArray<uGUIBase::cReferenceUINumBox, 2> mRefNumBoxs;  // offset: 0xb68
    nDDOUtility::cArray<uGUIBase::cReferenceUINumBox, 2> mRefNumBoxs2;  // offset: 0xd98
    nDDOUtility::cArray<uGUIBase::cReferenceUITextBox, 2> mRefTextBoxs;  // offset: 0xfc8
    nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mRefButtons;  // offset: 0x1298
    nDDOUtility::cArray<uGUIBase::cReferenceUICheckbox, 8> mRefCheckBoxs;  // offset: 0x15b8
    nDDOUtility::cArray<uGUIBase::cReferenceUIIconButton, 10> mRefIconJobs;  // offset: 0x1838
    uGUIBase::cReferenceUIIconButton mRefIconJob;  // offset: 0x1ce8
    uGUIBase::cReferenceUIIconButton mRefIconJobInit;  // offset: 0x1d60
    uGUIBase::cReferenceUITab mTab;  // offset: 0x1de0
    cControl* mpButtonCtrl;  // offset: 0x1e90
    uGUIBase::cVerticalList* mpVCtrl;  // offset: 0x1e98
    uGUIBase::cHorizontalList* mpHCtrl;  // offset: 0x1ea0
    uGUIBase::cVerticalList* mpClickCtrk;  // offset: 0x1ea8
    uGUIBase::cHorizontalList* mpTabCtrl;  // offset: 0x1eb0
    uGUIBase::cReferenceUIBtnGuide mGuide;  // offset: 0x1eb8
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[1];  // offset: 0x1f50
public:
    static MyDTI DTI;
};

inline void* uGUIEntryBoardSearch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sMenu.h"

inline cGUIInstAnimation* uGUIEntryBoardSearch::getJobInst(s32 idx) {
    switch (idx) {
    case 0: return mDataInst.fix_job00;
    case 1: return mDataInst.fix_job01;
    case 2: return mDataInst.fix_job02;
    case 3: return mDataInst.fix_job03;
    case 4: return mDataInst.fix_job04;
    case 5: return mDataInst.fix_job05;
    case 6: return mDataInst.fix_job06;
    case 7: return mDataInst.fix_job07;
    case 8: return mDataInst.fix_job08;
    case 9: return mDataInst.fix_job09;
    default: return nullptr;
    }
}

inline bool uGUIEntryBoardSearch::isExistEditNumBox() {
    for (u32 i = 0; i < 2; i++) {
        if (mRefNumBoxs[i].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            return true;
        }
    }
    for (u32 i = 0; i < 2; i++) {
        if (mRefNumBoxs2[i].mMode == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            return true;
        }
    }
    return false;
}

inline bool uGUIEntryBoardSearch::isExistEditTextBox() {
    for (u32 i = 0; i < 2; i++) {
        uGUIBase::cReferenceUITextBox& textBox = mRefTextBoxs[i];
        if (textBox.isWakeupKeyboard()) {
            return true;
        }
    }
    return false;
}

inline void uGUIEntryBoardSearch::onChangeIrMax() {
    cCharacterData::stSearchFilterSetting &info = *sMenu::getInstance()->mSearchFilter.getSetting();
    const s32 ir_max = mRefNumBoxs2[1].getNum();
    info.mItemRankMax = ir_max;
    uGUIBase::cReferenceUINumBox &numbox_min = mRefNumBoxs2[0];
    const s32 ir_min = numbox_min.getNum();
    if (ir_min > ir_max) {
        numbox_min.setNum(ir_max);
        info.mItemRankMin = ir_max;
    }
}

inline void uGUIEntryBoardSearch::onChangeIrMin() {
    cCharacterData::stSearchFilterSetting &info = *sMenu::getInstance()->mSearchFilter.getSetting();
    const s32 ir_min = mRefNumBoxs2[0].getNum();
    info.mItemRankMin = ir_min;
    uGUIBase::cReferenceUINumBox &numbox_max = mRefNumBoxs2[1];
    const s32 ir_max = numbox_max.getNum();
    if (ir_max < ir_min) {
        numbox_max.setNum(ir_min);
        info.mItemRankMax = ir_min;
    }
}

inline void uGUIEntryBoardSearch::onChangeLevelMax() {
    cCharacterData::stSearchFilterSetting &info = *sMenu::getInstance()->mSearchFilter.getSetting();
    const s32 level_max = mRefNumBoxs[1].getNum();
    info.mRankMax = level_max;
    uGUIBase::cReferenceUINumBox &numbox_min = mRefNumBoxs[0];
    const s32 level_min = numbox_min.getNum();
    if (level_min > level_max) {
        numbox_min.setNum(level_max);
        info.mRankMin = level_max;
    }
}

inline void uGUIEntryBoardSearch::onChangeLevelMin() {
    cCharacterData::stSearchFilterSetting &info = *sMenu::getInstance()->mSearchFilter.getSetting();
    const s32 level_min = mRefNumBoxs[0].getNum();
    info.mRankMin = level_min;
    uGUIBase::cReferenceUINumBox &numbox_max = mRefNumBoxs[1];
    const s32 level_max = numbox_max.getNum();
    if (level_max < level_min) {
        numbox_max.setNum(level_min);
        info.mRankMax = level_min;
    }
}

inline void uGUIEntryBoardSearch::onCloseTextBox(u32 textboxId) {
    cCharacterData::stSearchFilterSetting* const setting = sMenu::getInstance()->mSearchFilter.getSetting();
    if (setting == nullptr) {
        return;
    }
    uGUIBase::cReferenceUITextBox& textbox = mRefTextBoxs[textboxId];
    switch (textboxId) {
        case TEXTBOX_NAME_FIRST:
            setting->mCharacterName.setFirstName(textbox.getMessage());
            break;
        case TEXTBOX_NAME_LAST:
            setting->mCharacterName.setLastName(textbox.getMessage());
            break;
        default:
            break;
    }
}

inline bool uGUIEntryBoardSearch::setProc(uGUIEntryBoardSearch::PR proc, bool force) {
    bool same = mProc == proc;
    setNextFunc(&uGUIEntryBoardSearch::updateInit);
    if (same) {
        reserveFlow(0, true);
    }
    return true;
}

inline void* uGUIEntryBoardSearch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIEntryBoardSearch::DTI)->memAlloc(sz, align, ::uGUIEntryBoardSearch::DTI.::MtDTI::getID());
}

inline void uGUIEntryBoardSearch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIEntryBoardSearch::DTI)->memFree(p_addr);
}
