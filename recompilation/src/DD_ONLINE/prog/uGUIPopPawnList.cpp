// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIPopPawnList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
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
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sAIPawnTalkMgr.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 PawnMotionSituations[7] = {
    1,
    2,
    4,
    6,
    7,
    8,
    9,
};

inline uGUIPopPawnList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopPawnList::MyDTI uGUIPopPawnList::DTI("uGUIPopPawnList", &::uGUIBase::DTI, 23376ul, 0u, 0u);

MtObject* uGUIPopPawnList::MyDTI::newInstance() const {
    return new (16u) uGUIPopPawnList;
}

uGUIPopPawnList::~uGUIPopPawnList() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUIPopPawnList::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_PAWNLIST_GUI"), 129u, 1419224085l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_PAWN_REACTION_GMD", 0u)) {
                return loadGMDarc(getArcTag(0u), "RES_ID_EMOTE_TEXT_PAWN_GMD", 1u);
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_PAWN_REACTION_GMD", 0u)) {
            return loadGMDarc(getArcTag(0u), "RES_ID_EMOTE_TEXT_PAWN_GMD", 1u);
        }
    }
    return false;
}

void uGUIPopPawnList::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12u), true);
    setPlay(true);
    setupInstancesAndObjects();
    setupControls();
    if (sMenu::getInstance()->mMenuCustomize.isMove()) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopPawnList::updateInit);
}

void uGUIPopPawnList::setupInstancesAndObjects() {
    getCastInstance<cGUIInstNull*>(mData.mpINST_Null_all, 3);
    getCastInstance<cGUIInstNull*>(mData.mpINST_Null_pulldown, 271);
    getCastObjectMessage<cGUIObjMessage*>(mData.mpOBJ_msg_title_m_title01, 283, 8, getGMDMsg(8, 0));
    getCastObject<cGUIObjMessage*>(mData.mpOBJ_msg_pawn_m_pawn, 276, 2);
    getCastObjectMessage<cGUIObjMessage*>(mData.mpOBJ_msg_pawn_m_character, 276, 3, getGMDMsg(9, 0));
    getCastObject<cGUIObjMessage*>(mData.mpOBJ_msg_pawn_m_character00, 276, 5);
    for (u32 i = 0; i < BUTTON_NUM; i++) {
        cGUIInstAnimation* inst;
        getCastInstance<cGUIInstAnimation*>(inst, i == 0 ? 277 : 331);
        if (inst != nullptr) {
            mButtons[i].setup(this, inst, getGMDMsg(10 + i, 0), -1.0f);
        }
    }
    if (mData.mpINST_Null_pulldown != nullptr) {
        const s32 y_interval = getVariableInitParamS32FromId(4);
        for (int i = 0; i < PULLDOWN_NUM; i++) {
            cGUIInstNull* const null_duplicated = static_cast<cGUIInstNull*>(ManageDuplicateAuto(mData.mpINST_Null_pulldown));
            Pulldown& pulldown = mPulldowns[i];
            pulldown.setup(static_cast<f32>(i * y_interval), this, mData.mpINST_Null_pulldown, null_duplicated);
        }
        mData.mpINST_Null_pulldown->setVisible(false);
        mData.mpINST_Null_pulldown->setExecute(false);
    }
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
}

void uGUIPopPawnList::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_V, CONTROL_CATEGORY_DEFAULT, POS_V_NUM, POS_V_PULLDOWN_START);
    mControlMgr.setEvent(CONTROL_V, &uGUIPopPawnList::evCtrlDecide, nGUIExt::TRG_DECIDE, 4);
    mControlMgr.setEvent(CONTROL_V, &uGUIPopPawnList::evCtrlCancel, nGUIExt::TRG_CANCEL, 5);
    mControlMgr.setEvent(CONTROL_V, &uGUIPopPawnList::evCtrlMoveFocus, nGUIExt::TRG_UP, nullptr);
    mControlMgr.setEvent(CONTROL_V, &uGUIPopPawnList::evCtrlMoveFocus, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent(CONTROL_V, &uGUIPopPawnList::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 2);
    cControl* const control_v = mControlMgr.getControl(CONTROL_V);
    if (control_v != nullptr) {
        for (u32 i = 0; i < PULLDOWN_NUM; i++) {
            uGUIBase::cReferenceUIPullDown& pulldown = mPulldowns[i].mPulldown;
            pulldown.addMouseTouchList(control_v, POS_V_PULLDOWN_START + i, -1, false);
        }
    }
    mControlMgr.addChildControl(CONTROL_V, POS_V_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, BUTTON_ID_DECIDE);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopPawnList::evCtrlMoveFocus, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopPawnList::evCtrlMoveFocus, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPopPawnList::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    cControl* const control_button = mControlMgr.getControl(CONTROL_BUTTON);
    if (control_button != nullptr) {
        for (u32 i = 0; i < BUTTON_NUM; i++) {
            uGUIBase::cReferenceUIButton& button = mButtons[i];
            button.addMouseTouchList(control_button, i, POS_V_BUTTON, false);
        }
    }
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
}

void uGUIPopPawnList::updateInit() {
    initPulldownData(0);
    initPulldownData(1);
    initPulldownData(2);
    initPulldownData(3);
    initPulldownData(4);
    initPulldownData(5);
    initPulldownData(6);
    applySetting();
    mProc = PR_MAIN;
    setInstanceVisible(static_cast<cGUIInstance*>(mData.mpINST_Null_all), true);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopPawnList::updateWait);
}

void uGUIPopPawnList::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopPawnList::move() {
    this->uGUIBase::move();
}

void uGUIPopPawnList::show() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopPawnList::updateInit);
}

__attribute__((weak)) void uGUIPopPawnList::initPulldownData(s32 pulldownId) {
    DDON_STUB("uGUIPopPawnList::initPulldownData")
    /* stub */
}

void uGUIPopPawnList::applySetting() {
    cCharacterData::stPawnData& pawn_data = refPawnData();
    setObjectMessage(mData.mpOBJ_msg_pawn_m_pawn, pawn_data.getFirstName(), 0, false);
    const MT_CTSTR personality_text = cGUIUtility::GetPawnPersonalityStr(this, pawn_data.mCharacterEdit.mPersonality);
    setObjectMessage(mData.mpOBJ_msg_pawn_m_character00, personality_text, 0, false);
    for (s32 pulldown_id = 0; pulldown_id < PULLDOWN_NUM; pulldown_id++) {
        Pulldown& pulldown = mPulldowns[pulldown_id];
        const u32 situation = PawnMotionSituations[pulldown_id];
        u16 group = pawn_data.mAutoMotion[situation];
        if (group < 1 || group > 43) {
            group = 1;
        }
        for (u32 group_i = 0; group_i < pulldown.mVars.mMotionGroupNum; group_i++) {
            if (group == pulldown.mMotionGroupArray[group_i]) {
                pulldown.mPulldown.setIdx(group_i);
            }
        }
    }
}

void uGUIPopPawnList::updateWait() {
    updateFocus();
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->update();
    }
    for (u32 i = 0; i < PULLDOWN_NUM; i++) {
        Pulldown& pulldown = mPulldowns[i];
        const u32 priority = pulldown.mPulldown.isWakeup() ? 1 : 0;
        pulldown.mInst.setRefPriority(priority);
    }
    if (mProc == PR_PULLDOWN) {
        if (static_cast<size_t>(mPulldownId) < PULLDOWN_NUM) {
            Pulldown& pulldown = mPulldowns[mPulldownId];
            if (pulldown.mPulldown.isDecide()) {
                cCharacterData::stPawnData& pawn_data = refPawnData();
                const s32 group_index = pulldown.mPulldown.getIdx();
                const u16 group = pulldown.mMotionGroupArray[group_index];
                const u32 situation = PawnMotionSituations[mPulldownId];
                pawn_data.mAutoMotion[situation] = group;
                mProc = PR_PULLDOWN_END;
            } else if (pulldown.mPulldown.isCancel()) {
                mProc = PR_PULLDOWN_END;
            }
        }
    } else if (mProc == PR_PULLDOWN_END) {
        if (static_cast<size_t>(mPulldownId) < PULLDOWN_NUM) {
            Pulldown& pulldown = mPulldowns[mPulldownId];
            if (!pulldown.mPulldown.isWakeup()) {
                mPulldownId = PULLDOWN_NUM;
                mProc = PR_MAIN;
            }
        }
    }
}

void uGUIPopPawnList::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    mPulldowns.elems[0].mPulldown.execute();
    cReferenceUIPullDown::STATE t0 = mPulldowns.elems[0].mPulldown.mState;
    mPulldowns.elems[1].mPulldown.execute();
    cReferenceUIPullDown::STATE t1 = mPulldowns.elems[1].mPulldown.mState;
    mPulldowns.elems[2].mPulldown.execute();
    cReferenceUIPullDown::STATE t2 = mPulldowns.elems[2].mPulldown.mState;
    mPulldowns.elems[3].mPulldown.execute();
    cReferenceUIPullDown::STATE t3 = mPulldowns.elems[3].mPulldown.mState;
    mPulldowns.elems[4].mPulldown.execute();
    cReferenceUIPullDown::STATE t4 = mPulldowns.elems[4].mPulldown.mState;
    mPulldowns.elems[5].mPulldown.execute();
    cReferenceUIPullDown::STATE t5 = mPulldowns.elems[5].mPulldown.mState;
    mPulldowns.elems[6].mPulldown.execute();
    if (((((((t0 | t1) | t2) | t3) | t4) | t5) | mPulldowns.elems[6].mPulldown.mState) == 0) {
        mControlMgr.moveInput();
    }
}

void uGUIPopPawnList::moveEvent() {
    mPulldowns.elems[0].mPulldown.moveEvent();
    mPulldowns.elems[1].mPulldown.moveEvent();
    mPulldowns.elems[2].mPulldown.moveEvent();
    mPulldowns.elems[3].mPulldown.moveEvent();
    mPulldowns.elems[4].mPulldown.moveEvent();
    mPulldowns.elems[5].mPulldown.moveEvent();
    mPulldowns.elems[6].mPulldown.moveEvent();
    if (mInputEventId != 67) {
        return;
    }
    s32 t0 = mControlMgr.getCurrentPos(0u);
    if (static_cast<unsigned int>(t0) <= 6) {
        if (mPulldowns.elems[static_cast<unsigned int>(t0)].mPulldown.mIsForbid) {
            if (mPulldowns.elems[static_cast<unsigned int>(t0)].mPulldown.mState != uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                mPulldownId = static_cast<PULLDOWN_ID>(t0);
                mProc = PR_PULLDOWN;
            }
        } else {
            if (mPulldowns.elems[static_cast<unsigned int>(t0)].mPulldown.mState == uGUIBase::cReferenceUIPullDown::STATE_NONE) {
                mPulldowns.elems[static_cast<unsigned int>(t0)].mPulldown.mState = uGUIBase::cReferenceUIPullDown::STATE_OPEN_INIT;
            }
            mPulldownId = static_cast<PULLDOWN_ID>(t0);
            mProc = PR_PULLDOWN;
        }
    }
}

u32 uGUIPopPawnList::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    if (mControlMgr.getCurrentPos(0u) == 7) {
        setInputEvent(4u);
    } else {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUIPopPawnList::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuCustomize.isMove()) {
        mSMENUcancel = true;
        mProc = PR_STOP;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    return 0;
}

u32 uGUIPopPawnList::evCtrlMoveFocus(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

__attribute__((weak)) void uGUIPopPawnList::Pulldown::setup(f32 yOffset, uGUIBase* guiBase, cGUIInstNull* pINST_Null, cGUIInstNull* pINST_duplicated) {
    DDON_STUB("uGUIPopPawnList::Pulldown::setup")
    /* stub */
}

const MtDTI& uGUIPopPawnList::getDTI() const {
    return uGUIPopPawnList::DTI;
}

