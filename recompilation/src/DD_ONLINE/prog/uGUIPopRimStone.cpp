// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uGUIPopRimStone.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sMenu.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

// Type aliases from DWARF
using u8 = unsigned char;

static const u8 GENDER_FLAGS[3] = {
    3,
    1,
    2,
};

inline uGUIPopRimStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopRimStone::MyDTI uGUIPopRimStone::DTI("uGUIPopRimStone", &::uGUIBase::DTI, 11696ul, 0u, 0u);

MtObject* uGUIPopRimStone::MyDTI::newInstance() const {
    return new (16u) uGUIPopRimStone;
}

uGUIPopRimStone::uGUIPopRimStone() : uGUIBase(1u, false) {
    mpGUIRes = nullptr;
    mProc = PR_MAIN;
    
    mpINST_Null_character = nullptr;
    mpINST_Null_craft = nullptr;
    mpINST_msg_character = nullptr;
    mpINST_msg_skill = nullptr;
    
    mTextBoxId = TEXTBOX_NUM;
    mPullDownId = PULLDOWN_NUM;
    
    mpButtonCtrl = nullptr;
    
    mLimitJobLevel = 1;
    mLimitItemRank = 1;
    mLimitCraftSkillLevel = 1;
    
    mSetting.setDefaultData();
    
    for (u32 i = 0; i < PRS_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(8, 1);
    
    setArcTag(rArchiveListArray::convTagId("uGUIPopRimStone"), 0, false);
}

uGUIPopRimStone::~uGUIPopRimStone() {
    if (mpGUIRes) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPopRimStone::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_RIMSTONE_GUI"), 129u, 1474955114l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_POPRIMSTONE_RES_GMD", 0u);
}

void uGUIPopRimStone::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    mLimitJobLevel = sGame::getInstance()->mLimitJobLevel;
    mLimitItemRank = 999;
    mLimitCraftSkillLevel = sGame::getInstance()->mLimitCraftSkillLevel;
    setupInstancesAndObjects();
    setupControls();
    s32 t0 = mControlMgr.getCurrentPos(0u);
    if (mpINST_Null_character != nullptr) {
        mpINST_Null_character->setVisible(t0 == 0);
    }
    if (mpINST_Null_craft != nullptr) {
        mpINST_Null_craft->setVisible(t0 == 1);
    }
    applySetting();
    mProc = PR_MAIN;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopRimStone::updateInit);
}

__attribute__((weak)) void uGUIPopRimStone::setupInstancesAndObjects() {
    DDON_STUB("uGUIPopRimStone::setupInstancesAndObjects")
    /* stub */
}

void uGUIPopRimStone::setupControls() {
    const s32 valid_job_num = cGUIUtility::GetValidJobNum();
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_TAB, CONTROL_TAB, CONTROL_CATEGORY_DEFAULT, TABPOS_NUM, TABPOS_JOB);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIPopRimStone::evCtrlMoveTab, nGUIExt::TRG_LB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIPopRimStone::evCtrlMoveTab, nGUIExt::TRG_RB, nullptr);
    mControlMgr.setEvent(CONTROL_TAB, &uGUIPopRimStone::evCtrlMoveTab, nGUIExt::MOUSE_LCLICK, 4);
    cControl* const control_tab = mControlMgr.getControl(CONTROL_TAB);
    if (control_tab != nullptr) {
        mTab.setupMouseTouchList(control_tab, -1);
    }
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_VPOS, CONTROL_CATEGORY_DEFAULT, VPOS_NUM, VPOS_CHECKBOX);
    mControlMgr.setEvent(CONTROL_VPOS, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_UP, nullptr);
    mControlMgr.setEvent(CONTROL_VPOS, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent(CONTROL_VPOS, &uGUIPopRimStone::evCtrlMoveNumBoxL, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_VPOS, &uGUIPopRimStone::evCtrlMoveNumBoxR, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_VPOS, &uGUIPopRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    mControlMgr.addChildControl(CONTROL_VPOS, VPOS_CHECKBOX, 0, cGUIControlMgr::KIND_HLIST, CONTROL_CHECKBOX, HPOS_CHECKBOX_NUM, HPOS_CHECKBOX_JOB_SERACH);
    mControlMgr.setEvent(CONTROL_CHECKBOX, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_CHECKBOX, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_CHECKBOX, &uGUIPopRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    mControlMgr.addChildControl(CONTROL_VPOS, VPOS_OWNER_NAME, 0, cGUIControlMgr::KIND_HLIST, CONTROL_OWNER, HPOS_OWNER_NUM, HPOS_OWNER_LIST);
    mControlMgr.setEvent(CONTROL_OWNER, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_OWNER, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_OWNER, &uGUIPopRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    mControlMgr.addChildControl(CONTROL_VPOS, VPOS_JOB, 0, cGUIControlMgr::KIND_HLIST, CONTROL_JOB, cGUIUtility::GetValidJobNum(), 0);
    mControlMgr.setEvent(CONTROL_JOB, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_JOB, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_JOB, &uGUIPopRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    mControlMgr.addChildControl(CONTROL_VPOS, VPOS_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, BUTTON_SEARCH);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopRimStone::evCtrlMove, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopRimStone::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
    cControl* pCtrl = createControl<cControl>(1, nullptr, 1);
    mpButtonCtrl = pCtrl;
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIPopRimStone::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        pCtrl->setMessageEvent(&uGUIPopRimStone::evCtrlNumboxDecide, nGUIExt::TRG_START, nullptr);
        pCtrl->setMessageEvent(&uGUIPopRimStone::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        pCtrl->setUsePresetSE(true);
        pCtrl->setFocus(true);
    }
}

void uGUIPopRimStone::applySetting() {
    cCharacterData::stSearchFilterSetting *const setting = getSetting();
    if (setting->mJobSetting) {
        mCheckBoxes[CHECKBOX_JOB_SEARCH].setCheck(true);
    }
    if (setting->mRankSetting) {
        mCheckBoxes[CHECKBOX_JOB_LEVEL].setCheck(true);
    }
    if (setting->mItemRankSetting) {
        mCheckBoxes[CHECKBOX_ITEM_RANK].setCheck(true);
    }
    if (setting->mCraftRankSetting) {
        mCheckBoxes[CHECKBOX_CRAFT_SKILL_SEARCH].setCheck(true);
    }
    if (setting->mJob == static_cast<u32>(-1)) {
        mCheckBoxes[CHECKBOX_JOB_ALL].setCheck(true);
    }
    for (s32 job_index = 0; job_index < cGUIUtility::GetValidJobNum(); job_index++) {
        const nHuman::JOB_ENUM job_id = cGUIUtility::GetValidJobId(job_index);
        const bool is_selected = setting->getJobSetting(job_id);
        mIconButtonJobs[job_index].setSelected(is_selected);
    }
    const u32 numbox_values[9] = {
        setting->mRankMin, setting->mRankMax, setting->mItemRankMin, setting->mItemRankMax,
        setting->mCraftSkillMin[0], setting->mCraftSkillMin[1], setting->mCraftSkillMin[2],
        setting->mCraftSkillMin[3], setting->mCraftSkillMin[4]
    };
    for (u32 i = 0; i < NUMBOX_NUM; i++) {
        mNumBoxes[i].setNum(numbox_values[i]);
    }
    s32 gender_index = 0;
    for (s32 i = 0; i < 3u; i++) {
        if (GENDER_FLAGS[i] == setting->mSex) {
            gender_index = i;
            break;
        }
    }
    mPullDowns[PULLDOWN_GENDER].mPullDown.setIdx(gender_index);
    const MT_CTSTR names[2] = { setting->mCharacterName.getFirstName(), setting->mCharacterName.getLastName() };
    for (u32 i = 0; i < TEXTBOX_NUM; i++) {
        mTextBoxes[i].setMessage(names[i]);
    }
    setJobSearchSetting(setting, mCheckBoxes[CHECKBOX_JOB_SEARCH].isCheck());
    setCraftSkillSearchSetting(setting, mCheckBoxes[CHECKBOX_CRAFT_SKILL_SEARCH].isCheck());
}

void uGUIPopRimStone::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopRimStone::updateWait);
}

void uGUIPopRimStone::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopRimStone::move() {
    this->uGUIBase::move();
}

void uGUIPopRimStone::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    resetItemNumV();
    bool is_pulldown_busy = false;
    for (u32 i = 0; i < PULLDOWN_NUM; i++) {
        uGUIBase::cReferenceUIPullDown& pulldown = mPullDowns[i].mPullDown;
        pulldown.execute();
        if (pulldown.getState() != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
            is_pulldown_busy = true;
        }
    }
    if (is_pulldown_busy) {
        return;
    }
    bool is_numbox_busy = false;
    for (u32 i = 0; i < NUMBOX_NUM; i++) {
        uGUIBase::cReferenceUINumBox& numbox = mNumBoxes[i];
        if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_EDIT) {
            is_numbox_busy = true;
        }
        numbox.moveInput();
    }
    if (is_numbox_busy) {
        return;
    }
    bool is_textbox_busy = false;
    for (u32 i = 0; i < TEXTBOX_NUM; i++) {
        uGUIBase::cReferenceUITextBox& textbox = mTextBoxes[i];
        if (textbox.isWakeupKeyboard()) {
            textbox.execute();
            is_textbox_busy = true;
            break;
        }
    }
    if (is_textbox_busy) {
        return;
    }
    mControlMgr.moveInput();
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
}

__attribute__((weak)) void uGUIPopRimStone::resetItemNumV() {
    DDON_STUB("uGUIPopRimStone::resetItemNumV")
    /* stub */
}

void uGUIPopRimStone::moveEvent() {
    mPullDowns.elems[0].mPullDown.moveEvent();
    mNumBoxes.elems[0].moveEvent();
    mNumBoxes.elems[1].moveEvent();
    mNumBoxes.elems[2].moveEvent();
    mNumBoxes.elems[3].moveEvent();
    mNumBoxes.elems[4].moveEvent();
    mNumBoxes.elems[5].moveEvent();
    mNumBoxes.elems[6].moveEvent();
    mNumBoxes.elems[7].moveEvent();
    mNumBoxes.elems[8].moveEvent();
    switch (getInputEvent() - 66u) {
        case 0:
        {
            mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mControlMgr.getCurrentPos(0u)), true, true);
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (mpINST_Null_character != nullptr) {
                mpINST_Null_character->setVisible(t0 == 0);
                if (mpINST_Null_craft != nullptr) {
                    mpINST_Null_craft->setVisible(t0 == 1);
                }
            } else {
                if (mpINST_Null_craft != nullptr) {
                    mpINST_Null_craft->setVisible(t0 == 1);
                }
            }
            break;
        }
        case 2:
        {
            evMoveNumBoxL();
            break;
        }
        case 3:
        {
            evMoveNumBoxR();
            break;
        }
        case 4:
        {
            evDecide();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIPopRimStone::evMoveNumBoxL() {
    const VPOS vpos = getVPos();
    const u32 numbox_id = getNumBoxIdFromPosV(vpos);
    if (numbox_id != NUMBOX_NUM) {
        uGUIBase::cReferenceUINumBox& numbox = mNumBoxes[numbox_id];
        numbox.pushLArrow(-1);
        if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            onChangeNumBox(numbox_id);
        } else {
            numbox.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
        }
    }
}

void uGUIPopRimStone::evMoveNumBoxR() {
    const VPOS vpos = getVPos();
    const u32 numbox_id = getNumBoxIdFromPosV(vpos);
    if (numbox_id != NUMBOX_NUM) {
        uGUIBase::cReferenceUINumBox& numbox = mNumBoxes[numbox_id];
        numbox.pushRArrow(1);
        if (numbox.getMode() == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            onChangeNumBox(numbox_id);
        } else {
            numbox.setMode(uGUIBase::cReferenceUINumBox::MODE_DEFAULT);
        }
    }
}

__attribute__((weak)) void uGUIPopRimStone::evDecide() {
    DDON_STUB("uGUIPopRimStone::evDecide")
    /* stub */
}

s32 uGUIPopRimStone::getSMenuCursorY() {
    sMenu* t0 = sMenu::getInstance();
    if (t0->mSearchFilter.isMove()) {
        s32 t1 = mControlMgr.getCurrentPos(1u);
        if (t1 > -1) {
            if (t1 < static_cast<int>(mVPosList.mNum)) {
                const VPOS vpos = mVPosList.elems[(static_cast<unsigned int>(t1) <= 16) ? static_cast<unsigned int>(t1) : 0u];
                if (vpos == VPOS_BUTTON) {
                    const s32 button_id = mControlMgr.getCurrentPos(5u);
                    return t0->mSearchFilter.getConvertCursorIdx(static_cast<s32>(static_cast<unsigned long>(button_id != 0) | 42));
                } else {
                    if (vpos == VPOS_OWNER_NAME) {
                        const s32 h_owner_pos = mControlMgr.getCurrentPos(3u);
                        return t0->mSearchFilter.getConvertCursorIdx((h_owner_pos == 0) ? 32 : 43);
                    } else {
                        return t0->mSearchFilter.getConvertCursorIdx(43);
                    }
                }
            } else {
                return t0->mSearchFilter.getConvertCursorIdx(43);
            }
        } else {
            return t0->mSearchFilter.getConvertCursorIdx(43);
        }
    } else {
        return 0;
    }
}

void uGUIPopRimStone::updateWait() {
    cCharacterData::stSearchFilterSetting *const setting = getSetting();
    updateFocus();
    for (u32 i = 0; i < 9; i++) {
        uGUIBase::cReferenceUINumBox &numbox = mNumBoxes[i];
        const uGUIBase::cReferenceUINumBox::MODE numbox_mode = numbox.getMode();
        if (numbox_mode != numbox.getModeOld() && numbox_mode == uGUIBase::cReferenceUINumBox::MODE_DEFAULT) {
            onChangeNumBox(i);
        }
    }
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    for (u32 i = 0; i < PULLDOWN_NUM; i++) {
        PullDown &pulldown = mPullDowns[i];
        const u32 priority = pulldown.mPullDown.isWakeup();
        pulldown.mInst.setRefPriority(priority);
    }
    for (u32 i = 0; i < TEXTBOX_NUM; i++) {
        uGUIBase::cReferenceUITextBox &textbox = mTextBoxes[i];
        if (textbox.isWakeupKeyboard() && !textbox.isFocus()) {
            textbox.closeKeyboard(true);
            onCloseTextBox(mTextBoxId);
        }
    }
    switch (mProc) {
    case PR_MAIN: {
        cMenuSearchFilter *const s_menu_search_filter = &sMenu::getInstance()->mSearchFilter;
        const s32 base_rno = s_menu_search_filter->mMenuRno[0];
        if (base_rno == 10) { setProc(PR_NAMELIST, false); }
        break;
    }
    case PR_PULLDOWN: {
        if (mPullDownId == PULLDOWN_GENDER) {
            uGUIBase::cReferenceUIPullDown &pulldown = mPullDowns[mPullDownId].mPullDown;
            pulldown.update();
            if (pulldown.isDecide() || pulldown.isCancel()) {
                if (pulldown.isDecide() && mPullDownId == PULLDOWN_GENDER) {
                    const s32 gender_index = pulldown.getIdx();
                    if (gender_index >= 0 && gender_index < 3u) { setting->mSex = GENDER_FLAGS[gender_index]; }
                }
                setProc(PR_PULLDOWN_END, false);
            }
        }
        break;
    }
    case PR_PULLDOWN_END: {
        if (mPullDownId == PULLDOWN_GENDER) {
            uGUIBase::cReferenceUIPullDown &pulldown = mPullDowns[mPullDownId].mPullDown;
            pulldown.update();
            if (!pulldown.isWakeup()) { mPullDownId = PULLDOWN_NUM; setProc(PR_MAIN, false); }
        }
        break;
    }
    case PR_TEXTBOX: {
        if (static_cast<u32>(mTextBoxId) < static_cast<u32>(TEXTBOX_NUM)) {
            uGUIBase::cReferenceUITextBox &textbox = mTextBoxes[mTextBoxId];
            if (textbox.isEndKeyboard()) { onCloseTextBox(mTextBoxId); mTextBoxId = TEXTBOX_NUM; setProc(PR_MAIN, false); }
        }
        break;
    }
    case PR_NAMELIST: {
        cMenuSearchFilter *const s_menu_search_filter = &sMenu::getInstance()->mSearchFilter;
        if (s_menu_search_filter->isMove()) {
            const s32 base_rno = s_menu_search_filter->mMenuRno[0];
            if (base_rno == 1) {
                mTextBoxes[TEXTBOX_OWNER_FIRST].setMessage(setting->mCharacterName.getFirstName());
                mTextBoxes[TEXTBOX_OWNER_LAST].setMessage(setting->mCharacterName.getLastName());
                setProc(PR_MAIN, false);
            }
        }
        break;
    }
    default: { break; }
    }
}

void uGUIPopRimStone::updateFocus() {
    u32 dispBit = 0;
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    const VPOS vpos = getVPos();
    switch (vpos) {
    case VPOS_CHECKBOX: {
        const s32 h_checkbox_pos = mControlMgr.getCurrentPos(CONTROL_CHECKBOX);
        if (h_checkbox_pos == HPOS_CHECKBOX_JOB_SERACH) {
            mCheckBoxes[CHECKBOX_JOB_SEARCH].setFocus(true);
        } else if (h_checkbox_pos == HPOS_CHECKBOX_CRAFT_SKILL_SERACH) {
            mCheckBoxes[CHECKBOX_CRAFT_SKILL_SEARCH].setFocus(true);
        }
        break;
    }
    case VPOS_OWNER_NAME: {
        const s32 h_owner_pos = mControlMgr.getCurrentPos(CONTROL_OWNER);
        if (h_owner_pos == HPOS_OWNER_LIST) {
            mIconButtonList.setFocus(true);
        } else if (h_owner_pos == HPOS_OWNER_FIRST) {
            mTextBoxes[TEXTBOX_OWNER_FIRST].setFocus(true);
        } else if (h_owner_pos == HPOS_OWNER_LAST) {
            mTextBoxes[TEXTBOX_OWNER_LAST].setFocus(true);
        }
        break;
    }
    case VPOS_JOB_ALL:
        mCheckBoxes[CHECKBOX_JOB_ALL].setFocus(true);
        break;
    case VPOS_JOB: {
        const s32 pos_job = mControlMgr.getCurrentPos(CONTROL_JOB);
        mIconButtonJobs[pos_job].setFocus(true);
        break;
    }
    case VPOS_GENDER:
        mPullDowns[PULLDOWN_GENDER].mPullDown.setFocus(true);
        break;
    case VPOS_JOB_LEVEL:
        mCheckBoxes[CHECKBOX_JOB_LEVEL].setFocus(true);
        break;
    case VPOS_ITEM_RANK:
        mCheckBoxes[CHECKBOX_ITEM_RANK].setFocus(true);
        break;
    case VPOS_JOB_LEVEL_LOW:
    case VPOS_JOB_LEVEL_HIGH:
    case VPOS_ITEM_RANK_LOW:
    case VPOS_ITEM_RANK_HIGH:
    case VPOS_CRAFT_SKILL_01:
    case VPOS_CRAFT_SKILL_02:
    case VPOS_CRAFT_SKILL_03:
    case VPOS_CRAFT_SKILL_04:
    case VPOS_CRAFT_SKILL_05: {
        const u32 numbox_id = getNumBoxIdFromPosV(vpos);
        mNumBoxes[numbox_id].setFocus(true);
        dispBit |= PRS_INP_NUM;
        break;
    }
    case VPOS_BUTTON: {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
        mButtons[button_id].setFocus(true);
        break;
    }
    default:
        break;
    }
    mButtonGuide.setDispBit(dispBit);
}

void uGUIPopRimStone::onChangeNumBox(u32 numboxId) {
    switch (numboxId) {
    case NUMBOX_JOB_LEVEL_LOW:
    case NUMBOX_JOB_LEVEL_HIGH:
        onChangeNumBox(numboxId, NUMBOX_JOB_LEVEL_LOW, NUMBOX_JOB_LEVEL_HIGH);
        break;
    case NUMBOX_ITEM_RANK_LOW:
    case NUMBOX_ITEM_RANK_HIGH:
        onChangeNumBox(numboxId, NUMBOX_ITEM_RANK_LOW, NUMBOX_ITEM_RANK_HIGH);
        break;
    default:
        break;
    }
    if (numboxId >= NUMBOX_NUM) {
        return;
    }
    cCharacterData::stSearchFilterSetting *const setting = getSetting();
    uGUIBase::cReferenceUINumBox &numbox = mNumBoxes[numboxId];
    switch (numboxId) {
    case NUMBOX_JOB_LEVEL_LOW:
        setting->mRankMin = numbox.getNum();
        setting->mRankMax = mNumBoxes[NUMBOX_JOB_LEVEL_HIGH].getNum();
        break;
    case NUMBOX_JOB_LEVEL_HIGH:
        setting->mRankMin = mNumBoxes[NUMBOX_JOB_LEVEL_LOW].getNum();
        setting->mRankMax = numbox.getNum();
        break;
    case NUMBOX_ITEM_RANK_LOW:
        setting->mItemRankMin = numbox.getNum();
        setting->mItemRankMax = mNumBoxes[NUMBOX_ITEM_RANK_HIGH].getNum();
        break;
    case NUMBOX_ITEM_RANK_HIGH:
        setting->mItemRankMin = mNumBoxes[NUMBOX_ITEM_RANK_LOW].getNum();
        setting->mItemRankMax = numbox.getNum();
        break;
    case NUMBOX_CRAFT_SKILL_01:
        setting->mCraftSkillMin[0] = numbox.getNum();
        break;
    case NUMBOX_CRAFT_SKILL_02:
        setting->mCraftSkillMin[1] = numbox.getNum();
        break;
    case NUMBOX_CRAFT_SKILL_03:
        setting->mCraftSkillMin[2] = numbox.getNum();
        break;
    case NUMBOX_CRAFT_SKILL_04:
        setting->mCraftSkillMin[3] = numbox.getNum();
        break;
    case NUMBOX_CRAFT_SKILL_05:
        setting->mCraftSkillMin[4] = numbox.getNum();
        break;
    }
}

u32 uGUIPopRimStone::evCtrlMoveTab(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPopRimStone::evCtrlMove(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPopRimStone::evCtrlMoveNumBoxL(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current > -1) {
            if (msg->current < static_cast<int>(mVPosList.mNum)) {
                if (static_cast<unsigned int>(mVPosList.elems[static_cast<unsigned int>((static_cast<unsigned int>(msg->current) <= 16) ? msg->current : 0)]) <= 15) {
                    if (((65216u >> (mVPosList.elems[static_cast<unsigned int>((static_cast<unsigned int>(msg->current) <= 16) ? msg->current : 0)] & 31)) & 1u) != 0) {
                        setInputEvent(68u);
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIPopRimStone::evCtrlMoveNumBoxR(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->current > -1) {
            if (msg->current < static_cast<int>(mVPosList.mNum)) {
                if (static_cast<unsigned int>(mVPosList.elems[static_cast<unsigned int>((static_cast<unsigned int>(msg->current) <= 16) ? msg->current : 0)]) <= 15) {
                    if (((65216u >> (mVPosList.elems[static_cast<unsigned int>((static_cast<unsigned int>(msg->current) <= 16) ? msg->current : 0)] & 31)) & 1u) != 0) {
                        setInputEvent(69u);
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIPopRimStone::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr && msg->reason == nGUIExt::MOUSE_DECIDE) {
        const s32 click_vol = msg->click_vol;
        if (msg->pSender == mControlMgr.getControl(1)) {
            const VPOS vpos = getVPos();
            switch (vpos) {
            case VPOS_JOB_LEVEL_LOW:
            case VPOS_JOB_LEVEL_HIGH:
            case VPOS_ITEM_RANK_LOW:
            case VPOS_ITEM_RANK_HIGH:
            case VPOS_CRAFT_SKILL_01:
            case VPOS_CRAFT_SKILL_02:
            case VPOS_CRAFT_SKILL_03:
            case VPOS_CRAFT_SKILL_04:
            case VPOS_CRAFT_SKILL_05:
                switch (click_vol) {
                case 0:
                    msg->changeSE = 0;
                    setInputEvent(INPUTEVENT_MOVE_NUMBOX_L);
                    return 0;
                case 1:
                    msg->changeSE = 0;
                    setInputEvent(INPUTEVENT_MOVE_NUMBOX_R);
                    return 0;
                case 2:
                    setInputEvent(INPUTEVENT_DECIDE);
                    return 0;
                }
                break;
            }
        } else if (click_vol >= 0) {
            mControlMgr.setCurrentPos(1, click_vol);
        }
    }
    cMenuSearchFilter* const s_menu_search_filter = sMenu::getInstance()->getMenuSearchFilter();
    const VPOS vpos = getVPos();
    switch (vpos) {
    case VPOS_JOB_LEVEL_LOW:
    case VPOS_JOB_LEVEL_HIGH:
    case VPOS_ITEM_RANK_LOW:
    case VPOS_ITEM_RANK_HIGH:
    case VPOS_CRAFT_SKILL_01:
    case VPOS_CRAFT_SKILL_02:
    case VPOS_CRAFT_SKILL_03:
    case VPOS_CRAFT_SKILL_04:
    case VPOS_CRAFT_SKILL_05:
        break;
    case VPOS_OWNER_NAME: {
        const s32 h_owner_pos = mControlMgr.getCurrentPos(3);
        if (h_owner_pos == 0) {
            if (s_menu_search_filter->isMove()) {
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
            }
        } else {
            setInputEvent(INPUTEVENT_DECIDE);
        }
        break;
    }
    case VPOS_BUTTON:
        if (s_menu_search_filter->isMove()) {
            const s32 button_id = mControlMgr.getCurrentPos(5);
            switch (button_id) {
            case 0:
                setInputEvent(INPUTEVENT_SMENU_DECIDE);
                break;
            case 1:
                setInputEvent(INPUTEVENT_SMENU_CANCEL);
                break;
            }
        }
        break;
    default:
        setInputEvent(INPUTEVENT_DECIDE);
        break;
    }
    return 0;
}

u32 uGUIPopRimStone::evCtrlNumboxDecide(cControl::Message* msg) {
    s32 t0 = mControlMgr.getCurrentPos(1u);
    if (t0 > -1) {
        if (t0 < static_cast<int>(mVPosList.mNum)) {
            const VPOS vpos = mVPosList.elems[(static_cast<unsigned int>(t0) <= 16) ? static_cast<unsigned int>(t0) : 0u];
            if (static_cast<unsigned int>(vpos) <= 15) {
                if (((65216u >> (vpos & 31)) & 1u) != 0) {
                    setInputEvent(70u);
                }
            }
            return 0;
        }
    }
    return 0;
}

u32 uGUIPopRimStone::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mSearchFilter.isMove()) {
        setInputEvent(5u);
    }
    return 0;
}

void uGUIPopRimStone::setJobSearchSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob) {
    const u32 seq_id = isEnableJob ? 1 : 7;
    cGUIUtility::setSequenceId(mpINST_msg_character, seq_id, true);
    uGUIBase::cReferenceUICheckbox& checkbox_job_all = mCheckBoxes[CHECKBOX_JOB_ALL];
    checkbox_job_all.setForbid(!isEnableJob, checkbox_job_all.isCheck());
    for (u32 i = 0; i < mIconButtonJobs.size(); i++) {
        mIconButtonJobs[i].setEnable(isEnableJob);
    }
    setJobLevelSetting(setting, isEnableJob);
    setItemRankSetting(setting, isEnableJob);
    if (setting != nullptr) {
        setting->mJobSetting = isEnableJob;
    }
}

void uGUIPopRimStone::setCraftSkillSearchSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableCraft) {
    cGUIInstAnimation* t0 = mpINST_msg_skill;
    if (t0 != nullptr) {
        t0->setSequenceId(1u);
        t0->setSequenceId(!isEnableCraft ? 7u : 1u);
    }
    if (setting != nullptr) {
        setting->mCraftRankSetting = isEnableCraft;
    }
    mNumBoxes.elems[4].setEnable(isEnableCraft);
    mNumBoxes.elems[5].setEnable(isEnableCraft);
    mNumBoxes.elems[6].setEnable(isEnableCraft);
    mNumBoxes.elems[7].setEnable(isEnableCraft);
    mNumBoxes.elems[8].setEnable(isEnableCraft);
}

__attribute__((weak)) void uGUIPopRimStone::PullDown::setup(uGUIBase* guiBase, cGUIInstNull* pINST_Null, cGUIInstNull* pINST_duplicated, cGUIInstNull* pINST_Null_Position) {
    DDON_STUB("uGUIPopRimStone::PullDown::setup")
    /* stub */
}

void uGUIPopRimStone::updateVPosList() {
    mVPosList.empty();
    const VPOS vpos_top_commons[] = {VPOS_CHECKBOX, VPOS_OWNER_NAME, VPOS_GENDER};
    mVPosList.add(vpos_top_commons);
    const s32 tab_pos = mControlMgr.getCurrentPos(0);
    if (tab_pos == 0) {
        const bool is_job_search = mCheckBoxes[0].isCheck();
        if (is_job_search) {
            static const VPOS vpos_job_search1[] = {VPOS_JOB_ALL, VPOS_JOB, VPOS_JOB_LEVEL};
            mVPosList.add(vpos_job_search1);
            const bool is_job_level = mCheckBoxes[3].isCheck();
            if (is_job_level) {
                static const VPOS vpos_job_levels[] = {VPOS_JOB_LEVEL_LOW, VPOS_JOB_LEVEL_HIGH};
                mVPosList.add(vpos_job_levels);
            }
            const VPOS vpos_job_search2[] = {VPOS_ITEM_RANK};
            mVPosList.add(vpos_job_search2);
            const bool is_item_rank = mCheckBoxes[4].isCheck();
            if (is_item_rank) {
                static const VPOS vpos_item_ranks[] = {VPOS_ITEM_RANK_LOW, VPOS_ITEM_RANK_HIGH};
                mVPosList.add(vpos_item_ranks);
            }
        }
    } else if (tab_pos == 1) {
        const bool is_craft_skill_search = mCheckBoxes[1].isCheck();
        if (is_craft_skill_search) {
            static const VPOS vpos_craft_skills[] = {VPOS_CRAFT_SKILL_01, VPOS_CRAFT_SKILL_02, VPOS_CRAFT_SKILL_03, VPOS_CRAFT_SKILL_04, VPOS_CRAFT_SKILL_05};
            mVPosList.add(vpos_craft_skills);
        }
    }
    const VPOS vpos_bottom_commons[] = {VPOS_BUTTON};
    mVPosList.add(vpos_bottom_commons);
}

const MtDTI& uGUIPopRimStone::getDTI() const {
    return uGUIPopRimStone::DTI;
}

