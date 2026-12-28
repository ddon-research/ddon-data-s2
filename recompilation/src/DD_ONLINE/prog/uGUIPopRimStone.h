#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "nDDOUtility.h"
#include "uGUIBase.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class cControl;
class cGUIControlMgr;
class cGUIInstAnimation;
class cGUIInstNull;
class rGUI;

// Declarations
class uGUIPopRimStone;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uGUIPopRimStone : public uGUIBase
{
public:
    enum PR
    {
        PR_MAIN = 0,
        PR_PULLDOWN = 1,
        PR_PULLDOWN_END = 2,
        PR_TEXTBOX = 3,
        PR_NAMELIST = 4,
        PR_NUM = 5,
    };
    enum TEXTBOX_ID
    {
        TEXTBOX_OWNER_FIRST = 0,
        TEXTBOX_OWNER_LAST = 1,
        TEXTBOX_NUM = 2,
    };
    enum PULLDOWN_ID
    {
        PULLDOWN_GENDER = 0,
        PULLDOWN_NUM = 1,
    };
    enum VPOS
    {
        VPOS_CHECKBOX = 0,
        VPOS_OWNER_NAME = 1,
        VPOS_GENDER = 2,
        VPOS_JOB_ALL = 3,
        VPOS_JOB = 4,
        VPOS_JOB_LEVEL = 5,
        VPOS_JOB_LEVEL_LOW = 6,
        VPOS_JOB_LEVEL_HIGH = 7,
        VPOS_ITEM_RANK = 8,
        VPOS_ITEM_RANK_LOW = 9,
        VPOS_ITEM_RANK_HIGH = 10,
        VPOS_CRAFT_SKILL_01 = 11,
        VPOS_CRAFT_SKILL_02 = 12,
        VPOS_CRAFT_SKILL_03 = 13,
        VPOS_CRAFT_SKILL_04 = 14,
        VPOS_CRAFT_SKILL_05 = 15,
        VPOS_BUTTON = 16,
        VPOS_NUM = 17,
        VPOS_INVALID = -1,
    };
    enum CHECKBOX_ID
    {
        CHECKBOX_JOB_SEARCH = 0,
        CHECKBOX_CRAFT_SKILL_SEARCH = 1,
        CHECKBOX_JOB_ALL = 2,
        CHECKBOX_JOB_LEVEL = 3,
        CHECKBOX_ITEM_RANK = 4,
        CHECKBOX_NUM = 5,
    };
    enum NUMBOX_ID
    {
        NUMBOX_JOB_LEVEL_LOW = 0,
        NUMBOX_JOB_LEVEL_HIGH = 1,
        NUMBOX_ITEM_RANK_LOW = 2,
        NUMBOX_ITEM_RANK_HIGH = 3,
        NUMBOX_CRAFT_SKILL_01 = 4,
        NUMBOX_CRAFT_SKILL_02 = 5,
        NUMBOX_CRAFT_SKILL_03 = 6,
        NUMBOX_CRAFT_SKILL_04 = 7,
        NUMBOX_CRAFT_SKILL_05 = 8,
        NUMBOX_NUM = 9,
    };
    enum PRS_GUIDE_BIT
    {
        PRS_INP_NUM = 1,
        PRS_BIT_MAX = 1,
    };
    enum CONTROL_ID
    {
        CONTROL_TAB = 0,
        CONTROL_VPOS = 1,
        CONTROL_CHECKBOX = 2,
        CONTROL_OWNER = 3,
        CONTROL_JOB = 4,
        CONTROL_BUTTON = 5,
        CONTROL_NUM = 6,
    };
    enum HPOS_OWNER
    {
        HPOS_OWNER_LIST = 0,
        HPOS_OWNER_FIRST = 1,
        HPOS_OWNER_LAST = 2,
        HPOS_OWNER_NUM = 3,
    };
    enum BUTTON_ID
    {
        BUTTON_SEARCH = 0,
        BUTTON_CANCEL = 1,
        BUTTON_NUM = 2,
    };
    enum CONTROL_CATEGORY
    {
        CONTROL_CATEGORY_DEFAULT = 0,
    };
    enum TABPOS
    {
        TABPOS_JOB = 0,
        TABPOS_CRAFT = 1,
        TABPOS_NUM = 2,
    };
    enum HPOS_CHECKBOX
    {
        HPOS_CHECKBOX_JOB_SERACH = 0,
        HPOS_CHECKBOX_CRAFT_SKILL_SERACH = 1,
        HPOS_CHECKBOX_NUM = 2,
    };
    enum
    {
        INPUTEVENT_MOVE_TAB = 66,
        INPUTEVENT_MOVE = 67,
        INPUTEVENT_MOVE_NUMBOX_L = 68,
        INPUTEVENT_MOVE_NUMBOX_R = 69,
        INPUTEVENT_DECIDE = 70,
    };
public:
    class MyDTI;
    struct PullDown;
    class VPosList;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PullDown
    {
    public:
        PullDown();
        ~PullDown();
        void setup(uGUIBase* guiBase, cGUIInstNull* pINST_Null, cGUIInstNull* pINST_duplicated, cGUIInstNull* pINST_Null_Position);
    public:
        uGUIBase::cDupliInstNull mInst;  // offset: 0x0
        cGUIInstAnimation* mpINST_msg_pulldown;  // offset: 0x28
        cGUIInstAnimation* mpINST_mask_pulldown;  // offset: 0x30
        cGUIInstNull* mpINST_Null_pull_scroll;  // offset: 0x38
        cGUIInstNull* mpINST_Null_scroll01;  // offset: 0x40
        cGUIInstAnimation* mpINST_scr_bar;  // offset: 0x48
        cGUIInstAnimation* mpINST_window;  // offset: 0x50
        cGUIInstAnimation* mpINST_cursor;  // offset: 0x58
        cGUIInstAnimation* mpINST_mask_pulldownlist;  // offset: 0x60
        cGUIInstAnimation* mpINST_msg_list;  // offset: 0x68
        uGUIBase::cReferenceUIPullDown mPullDown;  // offset: 0x70
    };
public:
    class VPosList : public nDDOUtility::cArray<uGUIPopRimStone::VPOS, 17>
    {
        friend class uGUIPopRimStone;
    public:
        VPosList();
        void empty();
        void add(uGUIPopRimStone::VPOS vpos);
        void add(const uGUIPopRimStone::VPOS* vPos, u32 vPosNum);
        u32 getNum() const;
        uGUIPopRimStone::VPOS getVPos(s32 cursorPos) const;
        s32 getCursorPos(uGUIPopRimStone::VPOS vpos) const;
        template <unsigned int N> void add(const uGUIPopRimStone::VPOS(&vPos)[N]);
    private:
        u32 mNum;  // offset: 0x44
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
    uGUIPopRimStone();
    virtual ~uGUIPopRimStone();
    virtual bool loadResource();  // vtable slot 76
    virtual void setup();  // vtable slot 6
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    virtual s32 getSMenuCursorY();  // vtable slot 72
    bool setProc(PR proc, bool force);
private:
    void updateInit();
    void updateWait();
    void updateExit();
    void setupControls();
    void updateFocus();
    virtual void moveInput();  // vtable slot 87
    virtual void moveEvent();  // vtable slot 88
    u32 evCtrlMoveTab(cControl::Message* msg);
    void evMoveTab();
    u32 evCtrlMove(cControl::Message* msg);
    void evMove();
    u32 evCtrlMoveNumBoxL(cControl::Message* msg);
    void evMoveNumBoxL();
    u32 evCtrlMoveNumBoxR(cControl::Message* msg);
    void evMoveNumBoxR();
    u32 evCtrlDecide(cControl::Message* msg);
    u32 evCtrlNumboxDecide(cControl::Message* msg);
    void evDecide();
    u32 evCtrlCancel(cControl::Message* msg);
    cCharacterData::stSearchFilterSetting* getSetting();
    u32 getNumBoxIdFromPosV(s32 posV) const;
    void onChangeNumBox(u32 numboxId);
    void onChangeNumBox(u32 numboxId, u32 lowNumboxId, u32 highNumboxId);
    void onCloseTextBox(u32 textboxId);
    void applyTab();
    void applySetting();
    void setupInstancesAndObjects();
    void setJobSearchSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob);
    void setJobLevelSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob);
    void setItemRankSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob);
    void setCraftSkillSearchSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableCraft);
    void updateVPosList();
    void addCheckboxMouseTouchList(cControl* controlVPos, VPOS vpos, CHECKBOX_ID checkboxId);
    void addNumboxMouseTouchList(cControl* controlVPos, VPOS vpos, NUMBOX_ID numboxId);
    void resetItemNumV();
    VPOS getVPos() const;
private:
    rGUI* mpGUIRes;  // offset: 0x8c8
    PR mProc;  // offset: 0x8d0
    cGUIInstNull* mpINST_Null_character;  // offset: 0x8d8
    cGUIInstNull* mpINST_Null_craft;  // offset: 0x8e0
    cGUIInstAnimation* mpINST_msg_character;  // offset: 0x8e8
    cGUIInstAnimation* mpINST_msg_skill;  // offset: 0x8f0
    TEXTBOX_ID mTextBoxId;  // offset: 0x8f8
    PULLDOWN_ID mPullDownId;  // offset: 0x8fc
    cControl* mpButtonCtrl;  // offset: 0x900
    cGUIControlMgr mControlMgr;  // offset: 0x908
    u32 mLimitJobLevel;  // offset: 0xdb8
    u32 mLimitItemRank;  // offset: 0xdbc
    u32 mLimitCraftSkillLevel;  // offset: 0xdc0
    cCharacterData::stSearchFilterSetting mSetting;  // offset: 0xdc4
    uGUIBase::cReferenceUITab mTab;  // offset: 0xef0
    uGUIBase::cReferenceUIBtnGuide mButtonGuide;  // offset: 0xfa0
    uGUIBase::cReferenceUIBtnGuide::stGuideBtnData mTblGuide[1];  // offset: 0x1038
    nDDOUtility::cArray<uGUIBase::cReferenceUIIconButton, 10> mIconButtonJobs;  // offset: 0x1060
    uGUIBase::cReferenceUIIconButton mIconButtonList;  // offset: 0x1510
    nDDOUtility::cArray<uGUIBase::cReferenceUIButton, 2> mButtons;  // offset: 0x1588
    nDDOUtility::cArray<uGUIBase::cReferenceUICheckbox, 5> mCheckBoxes;  // offset: 0x18a8
    nDDOUtility::cArray<uGUIBase::cReferenceUITextBox, 2> mTextBoxes;  // offset: 0x1a38
    nDDOUtility::cArray<uGUIBase::cReferenceUINumBox, 9> mNumBoxes;  // offset: 0x1d08
    nDDOUtility::cArray<PullDown, 1> mPullDowns;  // offset: 0x26e0
    VPosList mVPosList;  // offset: 0x2d60
public:
    static MyDTI DTI;
};

inline void* uGUIPopRimStone::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "sMenu.h"

template <unsigned int N>
void uGUIPopRimStone::VPosList::add(const uGUIPopRimStone::VPOS(&vPos)[N]) {
    add(vPos, N);
}

inline u32 uGUIPopRimStone::getNumBoxIdFromPosV(s32 posV) const {
    u32 numbox_id = NUMBOX_NUM;
    switch (posV) {
    case VPOS_JOB_LEVEL_LOW:
        numbox_id = NUMBOX_JOB_LEVEL_LOW;
        break;
    case VPOS_JOB_LEVEL_HIGH:
        numbox_id = NUMBOX_JOB_LEVEL_HIGH;
        break;
    case VPOS_ITEM_RANK_LOW:
        numbox_id = NUMBOX_ITEM_RANK_LOW;
        break;
    case VPOS_ITEM_RANK_HIGH:
        numbox_id = NUMBOX_ITEM_RANK_HIGH;
        break;
    case VPOS_CRAFT_SKILL_01:
        numbox_id = NUMBOX_CRAFT_SKILL_01;
        break;
    case VPOS_CRAFT_SKILL_02:
        numbox_id = NUMBOX_CRAFT_SKILL_02;
        break;
    case VPOS_CRAFT_SKILL_03:
        numbox_id = NUMBOX_CRAFT_SKILL_03;
        break;
    case VPOS_CRAFT_SKILL_04:
        numbox_id = NUMBOX_CRAFT_SKILL_04;
        break;
    case VPOS_CRAFT_SKILL_05:
        numbox_id = NUMBOX_CRAFT_SKILL_05;
        break;
    }
    return numbox_id;
}

inline cCharacterData::stSearchFilterSetting* uGUIPopRimStone::getSetting() {
    cCharacterData::stSearchFilterSetting *setting = nullptr;
    cMenuSearchFilter *const s_menu_search_filter = &sMenu::getInstance()->mSearchFilter;
    if (s_menu_search_filter->isMove()) { setting = s_menu_search_filter->getSetting(); }
    if (!setting) { setting = &mSetting; }
    return setting;
}

inline uGUIPopRimStone::VPOS uGUIPopRimStone::getVPos() const {
    const s32 cursor_pos = mControlMgr.getCurrentPos(1);
    return mVPosList.getVPos(cursor_pos);
}

inline void uGUIPopRimStone::onChangeNumBox(u32 numboxId, u32 lowNumboxId, u32 highNumboxId) {
    if (numboxId != lowNumboxId && numboxId != highNumboxId) {
        return;
    }
    uGUIBase::cReferenceUINumBox &numbox_low = mNumBoxes[lowNumboxId];
    uGUIBase::cReferenceUINumBox &numbox_high = mNumBoxes[highNumboxId];
    const s32 low = numbox_low.getNum();
    const s32 high = numbox_high.getNum();
    if (numboxId == lowNumboxId) {
        if (low > high) {
            numbox_high.setNum(low);
        }
    } else {
        if (low > high) {
            numbox_low.setNum(high);
        }
    }
}

inline void uGUIPopRimStone::onCloseTextBox(u32 textboxId) {
    cCharacterData::stSearchFilterSetting *const setting = getSetting();
    uGUIBase::cReferenceUITextBox &textbox = mTextBoxes[textboxId];
    if (textboxId == TEXTBOX_OWNER_FIRST) { setting->mCharacterName.setFirstName(textbox.getMessage()); }
    else if (textboxId == TEXTBOX_OWNER_LAST) { setting->mCharacterName.setLastName(textbox.getMessage()); }
}

inline void uGUIPopRimStone::setItemRankSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob) {
    uGUIBase::cReferenceUICheckbox& checkbox_item_rank = mCheckBoxes[CHECKBOX_ITEM_RANK];
    const bool is_check_item_rank = checkbox_item_rank.isCheck();
    checkbox_item_rank.setForbid(!isEnableJob, is_check_item_rank);
    const bool is_enable_item_rank = isEnableJob && is_check_item_rank;
    mNumBoxes[NUMBOX_ITEM_RANK_LOW].setEnable(is_enable_item_rank);
    mNumBoxes[NUMBOX_ITEM_RANK_HIGH].setEnable(is_enable_item_rank);
    if (setting != nullptr) {
        setting->mItemRankSetting = is_enable_item_rank;
    }
}

inline void uGUIPopRimStone::setJobLevelSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob) {
    uGUIBase::cReferenceUICheckbox& checkbox_job_level = mCheckBoxes[CHECKBOX_JOB_LEVEL];
    const bool is_check_job_level = checkbox_job_level.isCheck();
    checkbox_job_level.setForbid(!isEnableJob, is_check_job_level);
    const bool is_eneble_job_level = isEnableJob && is_check_job_level;
    mNumBoxes[NUMBOX_JOB_LEVEL_LOW].setEnable(is_eneble_job_level);
    mNumBoxes[NUMBOX_JOB_LEVEL_HIGH].setEnable(is_eneble_job_level);
    if (setting != nullptr) {
        setting->mRankSetting = is_eneble_job_level;
    }
}

inline bool uGUIPopRimStone::setProc(uGUIPopRimStone::PR proc, bool force) {
    if (mProc == proc && !force) { return false; }
    mProc = proc;
    return true;
}

inline uGUIPopRimStone::PullDown::PullDown() : mpINST_msg_pulldown(nullptr), mpINST_mask_pulldown(nullptr), mpINST_Null_pull_scroll(nullptr), mpINST_Null_scroll01(nullptr), mpINST_scr_bar(nullptr), mpINST_window(nullptr), mpINST_cursor(nullptr), mpINST_mask_pulldownlist(nullptr), mpINST_msg_list(nullptr) {
}

inline uGUIPopRimStone::PullDown::~PullDown() {
    // unproven
}

inline uGUIPopRimStone::VPosList::VPosList() {
    empty();
}

inline void uGUIPopRimStone::VPosList::add(uGUIPopRimStone::VPOS vpos) {
    const u32 n = mNum;
    if (n < VPOS_NUM) {
        (*this)[n] = vpos;
        mNum = n + 1;
    }
}

inline void uGUIPopRimStone::VPosList::add(const uGUIPopRimStone::VPOS* vPos, u32 vPosNum) {
    const u32 n = mNum;
    const u32 empty_num = VPOS_NUM - n;
    const u32 add_num = empty_num < vPosNum ? empty_num : vPosNum;
    for (u32 i = 0; i < add_num; i++) {
        add(vPos[i]);
    }
}

inline void uGUIPopRimStone::VPosList::empty() {
    fill(VPOS_INVALID);
    mNum = 0;
}

inline uGUIPopRimStone::VPOS uGUIPopRimStone::VPosList::getVPos(s32 cursorPos) const {
    uGUIPopRimStone::VPOS vpos = VPOS_INVALID;
    if (cursorPos >= 0 && cursorPos < static_cast<s32>(mNum)) {
        vpos = (*this)[cursorPos];
    }
    return vpos;
}

inline void* uGUIPopRimStone::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uGUIPopRimStone::DTI)->memAlloc(sz, align, ::uGUIPopRimStone::DTI.::MtDTI::getID());
}

inline void uGUIPopRimStone::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uGUIPopRimStone::DTI)->memFree(p_addr);
}
