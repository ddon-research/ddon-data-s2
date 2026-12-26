// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPawnReview.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "uGUIBase.h"
#include "uUIMockUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 FeedbackItemNullInstanceIds[3] = {
    49,
    50,
    51,
};

static const u32 FeedbackItemStarsInstanceIds[3] = {
    52,
    53,
    54,
};

static const u32 FeedbackItemMessagesInstanceIds[3] = {
    10,
    11,
    12,
};

static const u32 REVIEW_TITLE_MSG_IDS[3] = {
    2,
    3,
    4,
};

static const u32 COUNT_TITLE_MSG_IDS[3] = {
    0,
    5,
    6,
};

static const char COUNT_FORMAT[6] = {
    37,
    117,
    47,
    37,
    117,
    0,
};

const MtDTI& uGUIPawnReview::getDTI() const {
    return uGUIPawnReview::DTI;
}

uGUIPawnReview::uGUIPawnReview() : uGUIBase(1u, false), mpGUIRes(nullptr), mValidPosVNum(0), mpMockUp(nullptr) {
    mValidPosVs.fill(POS_V_FEEDBACK_START);
    memset(&mData, 0, sizeof(mData));
    mIsSetup = false;
    
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(8, 1);
    
    setArcTag(rArchiveListArray::convTagId("uGUIPawnReview"), 0, false);
}

uGUIPawnReview::~uGUIPawnReview() {
    if (mpMockUp != nullptr) {
        mpMockUp->kill();
        mpMockUp = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPawnReview::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PAWNREVIEW_GUI"), 129u, 1436162091l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PAWNREVIEW_RES_GMD", 0u);
}

void uGUIPawnReview::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    initMockUp();
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(12), true);
    setPlay(true);
    mData.mpINST_Null = static_cast<cGUIInstNull*>(getInstance(5, false));
    setInstNull(mData.mpINST_Null, true);
    mData.mpINST_Null_all = static_cast<cGUIInstNull*>(getInstance(6, false));
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
    mData.mpINST_msg_loadicon_root = static_cast<cGUIInstAnimation*>(getInstance(0x3b, false));
    if (mData.mpINST_msg_loadicon_root != nullptr) {
        cGUIInstance* const inst_msg_loadicon = mData.mpINST_msg_loadicon_root->getInstanceFromId(0x2d);
        if (inst_msg_loadicon != nullptr) {
            mData.mpINST_msg_loadicon = static_cast<cGUIInstAnimation*>(inst_msg_loadicon);
        }
    }
    MT_CTSTR t0 = getGMDMsg(0, 0);
    mData.mpOBJ_msg_top_m_top00 = static_cast<cGUIObjMessage*>(getObjectFromId(4, 2));
    setObjectMessage(mData.mpOBJ_msg_top_m_top00, t0, 0, false);
    MT_CTSTR t1 = getGMDMsg(1, 0);
    mData.mpOBJ_msg_top_m_top01 = static_cast<cGUIObjMessage*>(getObjectFromId(4, 3));
    setObjectMessage(mData.mpOBJ_msg_top_m_top01, t1, 0, false);
    const MT_CTSTR msg_lv = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 0x15);
    mData.mpOBJ_msg_prof_m_name = static_cast<cGUIObjMessage*>(getObjectFromId(7, 2));
    mData.mpOBJ_msg_prof_m_lv00 = static_cast<cGUIObjMessage*>(getObjectFromId(7, 4));
    setObjectMessage(mData.mpOBJ_msg_prof_m_lv00, msg_lv, 0, false);
    mData.mpOBJ_msg_prof_m_num00 = static_cast<cGUIObjMessage*>(getObjectFromId(7, 5));
    mData.mpOBJ_msg_prof_m_lv01 = static_cast<cGUIObjMessage*>(getObjectFromId(7, 14));
    setObjectMessage(mData.mpOBJ_msg_prof_m_lv01, msg_lv, 0, false);
    mData.mpOBJ_msg_prof_m_num01 = static_cast<cGUIObjMessage*>(getObjectFromId(7, 15));
    cGUIInstance* inst = getInstance(16, false);
    if (inst != nullptr) {
        mIconJob.setup(this, inst);
    }
    feedbackItemSetup();
    mEditButtons.elems[0].setup(this, 13);
    mEditButtons.elems[1].setup(this, 17);
    mEditButtons.elems[2].setup(this, 18);
    inst = getInstance(14, false);
    if (inst != nullptr) {
        mButtons.elems[0].setup(this, inst, getGMDMsg(7, 0), -1.0f);
    }
    inst = getInstance(21, false);
    if (inst != nullptr) {
        mButtons.elems[1].setup(this, inst, getGMDMsg(8, 0), -1.0f);
    }
    mCloseButton.setup(this, getInstance(0x2c, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIPawnReview::evCtrlCancel));
    mIsSetup = true;
    if (!sMenu::getInstance()->mPawnManager.isMove()) {
        mpCurrentFunc = static_cast<void (uGUIBase::*)()>(&uGUIPawnReview::updateInit);
    }
}

void uGUIPawnReview::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPawnReview::move() {
    this->uGUIBase::move();
}

void uGUIPawnReview::updatePtr() {
    if (mpMockUp == nullptr) {
        return;
    }
    if (mpMockUp->isEnable()) {
        return;
    }
    mpMockUp = nullptr;
}

__attribute__((weak)) s32 uGUIPawnReview::getSMenuCursorY() {
    DDON_STUB("uGUIPawnReview::getSMenuCursorY")
    return {};
}

bool uGUIPawnReview::show() {
    if (mIsSetup) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPawnReview::updateInit);
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUIPawnReview::updateFeedback(nNet::FEEDBACK_TYPE feedbackType, const nNet::stFeedbackData* feedbackData) {
    DDON_STUB("uGUIPawnReview::updateFeedback")
    /* stub */
}

__attribute__((weak)) void uGUIPawnReview::updateInit() {
    DDON_STUB("uGUIPawnReview::updateInit")
    /* stub */
}

void uGUIPawnReview::updateWait() {
    if (mData.mpINST_msg_loadicon_root != nullptr) {
        if ((mData.mpINST_msg_loadicon_root->mAttr & 1u) != 0) {
            if (mpMockUp != nullptr) {
                if (mpMockUp->isComplete()) {
                    mpMockUp->setDisp(true);
                    if (mData.mpINST_msg_loadicon_root != nullptr) {
                        mData.mpINST_msg_loadicon_root->setVisible(false);
                    }
                }
            }
        }
    }
    updateFocus();
    if (mRefrenceUIArray.mLength == 0) {
        return;
    }
    u32 i = 0;
    do {
        static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i)])->update();
        i += 1u;
    } while (i < mRefrenceUIArray.mLength);
}

void uGUIPawnReview::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    if (!sMenu::getInstance()->mPawnManager.isMove()) {
        return;
    }
    if (!sMenu::getInstance()->mPawnReturn.isUpdateCursor()) {
        return;
    }
    mControlMgr.moveInput();
    mCloseButton.execute();
}

void uGUIPawnReview::moveEvent() {
}

__attribute__((weak)) void uGUIPawnReview::setupControls() {
    DDON_STUB("uGUIPawnReview::setupControls")
    /* stub */
}

void uGUIPawnReview::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    const s32 pos_index = mControlMgr.getCurrentPos(0);
    const POS_V pos_v = mValidPosVs[pos_index];
    if (pos_v == POS_V_BUTTON) {
        const s32 button_id = mControlMgr.getCurrentPos(1);
        mButtons[button_id].setFocus(true);
    } else if (pos_v >= POS_V_FEEDBACK_START && pos_v <= POS_V_FEEDBACK_END) {
        const s32 edit_button_index = pos_v - POS_V_FEEDBACK_START;
        mEditButtons[edit_button_index].setFocus(true);
    }
}

u32 uGUIPawnReview::evCtrlMoveFocus(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPawnReview::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                mControlMgr.setCurrentPos(0u, msg->click_vol);
            }
        }
    }
    setInputEvent(4u);
    return 0;
}

u32 uGUIPawnReview::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIPawnReview::initMockUp() {
    if (!sMenu::getInstance()->mPawnManager.isMove()) {
        return;
    }
    if ((mpMockUp = new (16u) uUIMockUp) == nullptr) {
        return;
    }
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpMockUp), getUnitGroup());
    if (mpGUIRes != nullptr) {
        nGUI::TEXTURE* const tex = mpGUIRes->getTextureFromId(4u);
        if (tex != nullptr) {
            mpMockUp->setRenderTargetTexture(static_cast<rRenderTargetTexture*>(tex->pTexture));
        }
        mpMockUp->mCamDistDef = 300.0f;
        mpMockUp->mCamYOfsDef = 105.0f;
        mpMockUp->mIsHideEnable = true;
    } else {
        mpMockUp->mCamDistDef = 300.0f;
        mpMockUp->mCamYOfsDef = 105.0f;
        mpMockUp->mIsHideEnable = true;
    }
}

__attribute__((weak)) void uGUIPawnReview::applyPawnParam() {
    DDON_STUB("uGUIPawnReview::applyPawnParam")
    /* stub */
}

__attribute__((weak)) void uGUIPawnReview::feedbackItemSetup() {
    DDON_STUB("uGUIPawnReview::feedbackItemSetup")
    /* stub */
}

inline uGUIPawnReview::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnReview::MyDTI uGUIPawnReview::DTI("uGUIPawnReview", &::uGUIBase::DTI, 5104ul, 0u, 0u);

MtObject* uGUIPawnReview::MyDTI::newInstance() const {
    return new (16u) uGUIPawnReview;
}

