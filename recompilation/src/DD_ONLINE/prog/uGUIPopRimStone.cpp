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

const MtDTI& uGUIPopRimStone::getDTI() const {
    return uGUIPopRimStone::DTI;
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

__attribute__((noinline)) uGUIPopRimStone::~uGUIPopRimStone() {
    DDON_STUB("uGUIPopRimStone::~uGUIPopRimStone")
    /* stub */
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

void uGUIPopRimStone::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopRimStone::updateWait);
}

__attribute__((weak)) void uGUIPopRimStone::updateWait() {
    DDON_STUB("uGUIPopRimStone::updateWait")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::setupControls() {
    DDON_STUB("uGUIPopRimStone::setupControls")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::updateFocus() {
    DDON_STUB("uGUIPopRimStone::updateFocus")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::moveInput() {
    DDON_STUB("uGUIPopRimStone::moveInput")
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

__attribute__((weak)) void uGUIPopRimStone::evMoveNumBoxL() {
    DDON_STUB("uGUIPopRimStone::evMoveNumBoxL")
    /* stub */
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

__attribute__((weak)) void uGUIPopRimStone::evMoveNumBoxR() {
    DDON_STUB("uGUIPopRimStone::evMoveNumBoxR")
    /* stub */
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

__attribute__((weak)) void uGUIPopRimStone::evDecide() {
    DDON_STUB("uGUIPopRimStone::evDecide")
    /* stub */
}

u32 uGUIPopRimStone::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mSearchFilter.isMove()) {
        setInputEvent(5u);
    }
    return 0;
}

__attribute__((weak)) void uGUIPopRimStone::onChangeNumBox(u32 numboxId) {
    DDON_STUB("uGUIPopRimStone::onChangeNumBox")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::applySetting() {
    DDON_STUB("uGUIPopRimStone::applySetting")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::setupInstancesAndObjects() {
    DDON_STUB("uGUIPopRimStone::setupInstancesAndObjects")
    /* stub */
}

void uGUIPopRimStone::setJobSearchSetting(cCharacterData::stSearchFilterSetting* setting, bool isEnableJob) {
    // Approximate from the ELF
    cGUIInstAnimation* t0 = mpINST_msg_character;
    if (t0 != nullptr) {
        t0->setSequenceId(1u);
        t0->setSequenceId(!isEnableJob ? 7u : 1u);
        mCheckBoxes.elems[2].mIsForbid = !isEnableJob;
        mCheckBoxes.elems[2]._update();
        mIconButtonJobs.elems[0].setEnable(isEnableJob);
        mIconButtonJobs.elems[1].setEnable(isEnableJob);
        mIconButtonJobs.elems[2].setEnable(isEnableJob);
        mIconButtonJobs.elems[3].setEnable(isEnableJob);
        mIconButtonJobs.elems[4].setEnable(isEnableJob);
        mIconButtonJobs.elems[5].setEnable(isEnableJob);
        mIconButtonJobs.elems[6].setEnable(isEnableJob);
        mIconButtonJobs.elems[7].setEnable(isEnableJob);
        mIconButtonJobs.elems[8].setEnable(isEnableJob);
        mIconButtonJobs.elems[9].setEnable(isEnableJob);
        bool t1 = mCheckBoxes.elems[3].isCheck();
        mCheckBoxes.elems[3].mIsForbid = !isEnableJob;
        mCheckBoxes.elems[3]._update();
        mNumBoxes.elems[0].setEnable(isEnableJob && t1);
        mNumBoxes.elems[1].setEnable(isEnableJob && t1);
        if (setting != nullptr) {
            setting->mRankSetting = isEnableJob && t1;
            bool t2 = mCheckBoxes.elems[4].isCheck();
            mCheckBoxes.elems[4].mIsForbid = !isEnableJob;
            mCheckBoxes.elems[4]._update();
            mNumBoxes.elems[2].setEnable(isEnableJob && t2);
            mNumBoxes.elems[3].setEnable(isEnableJob && t2);
            setting->mItemRankSetting = isEnableJob && t2;
            setting->mJobSetting = isEnableJob;
        } else {
            bool t2 = mCheckBoxes.elems[4].isCheck();
            mCheckBoxes.elems[4].mIsForbid = !isEnableJob;
            mCheckBoxes.elems[4]._update();
            mNumBoxes.elems[2].setEnable(isEnableJob && t2);
            mNumBoxes.elems[3].setEnable(isEnableJob && t2);
        }
    } else {
        mCheckBoxes.elems[2].mIsForbid = !isEnableJob;
        mCheckBoxes.elems[2]._update();
        mIconButtonJobs.elems[0].setEnable(isEnableJob);
        mIconButtonJobs.elems[1].setEnable(isEnableJob);
        mIconButtonJobs.elems[2].setEnable(isEnableJob);
        mIconButtonJobs.elems[3].setEnable(isEnableJob);
        mIconButtonJobs.elems[4].setEnable(isEnableJob);
        mIconButtonJobs.elems[5].setEnable(isEnableJob);
        mIconButtonJobs.elems[6].setEnable(isEnableJob);
        mIconButtonJobs.elems[7].setEnable(isEnableJob);
        mIconButtonJobs.elems[8].setEnable(isEnableJob);
        mIconButtonJobs.elems[9].setEnable(isEnableJob);
        bool t1 = mCheckBoxes.elems[3].isCheck();
        mCheckBoxes.elems[3].mIsForbid = !isEnableJob;
        mCheckBoxes.elems[3]._update();
        mNumBoxes.elems[0].setEnable(isEnableJob && t1);
        mNumBoxes.elems[1].setEnable(isEnableJob && t1);
        if (setting != nullptr) {
            setting->mRankSetting = isEnableJob && t1;
            bool t2 = mCheckBoxes.elems[4].isCheck();
            mCheckBoxes.elems[4].mIsForbid = !isEnableJob;
            mCheckBoxes.elems[4]._update();
            mNumBoxes.elems[2].setEnable(isEnableJob && t2);
            mNumBoxes.elems[3].setEnable(isEnableJob && t2);
            setting->mItemRankSetting = isEnableJob && t2;
            setting->mJobSetting = isEnableJob;
        } else {
            bool t2 = mCheckBoxes.elems[4].isCheck();
            mCheckBoxes.elems[4].mIsForbid = !isEnableJob;
            mCheckBoxes.elems[4]._update();
            mNumBoxes.elems[2].setEnable(isEnableJob && t2);
            mNumBoxes.elems[3].setEnable(isEnableJob && t2);
        }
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

__attribute__((weak)) void uGUIPopRimStone::updateVPosList() {
    DDON_STUB("uGUIPopRimStone::updateVPosList")
    /* stub */
}

__attribute__((weak)) void uGUIPopRimStone::resetItemNumV() {
    DDON_STUB("uGUIPopRimStone::resetItemNumV")
    /* stub */
}

inline uGUIPopRimStone::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopRimStone::MyDTI uGUIPopRimStone::DTI("uGUIPopRimStone", &::uGUIBase::DTI, 11696ul, 0u, 0u);

MtObject* uGUIPopRimStone::MyDTI::newInstance() const {
    return new (16u) uGUIPopRimStone;
}

__attribute__((weak)) void uGUIPopRimStone::PullDown::setup(uGUIBase* guiBase, cGUIInstNull* pINST_Null, cGUIInstNull* pINST_duplicated, cGUIInstNull* pINST_Null_Position) {
    DDON_STUB("uGUIPopRimStone::PullDown::setup")
    /* stub */
}

