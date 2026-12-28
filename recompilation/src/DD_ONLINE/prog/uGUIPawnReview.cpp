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

inline uGUIPawnReview::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnReview::MyDTI uGUIPawnReview::DTI("uGUIPawnReview", &::uGUIBase::DTI, 5104ul, 0u, 0u);

MtObject* uGUIPawnReview::MyDTI::newInstance() const {
    return new (16u) uGUIPawnReview;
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

void uGUIPawnReview::feedbackItemSetup() {
    for (u8 feedback_type = 0; feedback_type < 3; feedback_type++) {
        FeedbackItem& feedback_item = mFeedbackItems[feedback_type];
        getCastInstance(feedback_item.mpINST_Null_reviewlist, FeedbackItemNullInstanceIds[feedback_type]);
        const u32 inst_fix_stars_id = FeedbackItemStarsInstanceIds[feedback_type];
        getCastInstance(feedback_item.mpINST_fix_star, inst_fix_stars_id);
        for (u8 star_index = 0; star_index < 5; star_index++) {
            getCastObject(feedback_item.mpOBJ_fix_star_f_stars[star_index], inst_fix_stars_id, star_index == 0 ? 2 : star_index + 3);
        }
        const u32 inst_msg_review_id = FeedbackItemMessagesInstanceIds[feedback_type];
        getCastObject(feedback_item.mpOBJ_msg_review_m_review, inst_msg_review_id, 16);
        getCastObjectMessage(feedback_item.mpOBJ_msg_review_m_header, inst_msg_review_id, 17, getGMDMsg(REVIEW_TITLE_MSG_IDS[feedback_type], 0));
        if (feedback_type != 0) {
            getCastObjectMessage(feedback_item.mpOBJ_msg_review_m_use, inst_msg_review_id, 18, getGMDMsg(COUNT_TITLE_MSG_IDS[feedback_type], 0));
        }
        getCastObject(feedback_item.mpOBJ_msg_review_m_num, inst_msg_review_id, 19);
    }
}

u32 uGUIPawnReview::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUIPawnReview::updateInit() {
    if (sMenu::getInstance()->mPawnManager.isMove()) {
        const nNet::stPawnFeedback& pawn_feedback = sMenu::getInstance()->mPawnReturn.mPawnFeedback;
        const u32 pawn_id = sMenu::getInstance()->mPawnReturn.mPawnId;
        const cPawnListParam* const pawn_param = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnListParamRentalPawn(pawn_id);
        if (pawn_param != nullptr) {
            mPawnParam.mName = pawn_param->m_wstrName;
            mPawnParam.mJobId = pawn_param->m_PawnListData.m_ucJob;
            mPawnParam.mJobLv = pawn_param->m_PawnListData.m_unLevel;
            mPawnParam.mCraftRank = pawn_param->m_PawnListData.m_unCraftRank;
            for (u8 feedback_type = 0; feedback_type < 3; feedback_type++) {
                const nNet::stFeedbackData& feedback_data = pawn_feedback.mFeedbackData[feedback_type];
                PawnFeedbackParam& pawn_feedback_param = mPawnParam.mFeedbackParams[feedback_type];
                if (feedback_data.mIsValid) {
                    pawn_feedback_param.mStarNum = feedback_data.mRank;
                    pawn_feedback_param.mCommentNo = feedback_data.mComment;
                } else {
                    pawn_feedback_param.mStarNum = 0;
                    pawn_feedback_param.mCommentNo = 0;
                }
                pawn_feedback_param.mCount = 0;
                pawn_feedback_param.mCountMax = 0;
            }
            const nUserSession::CPacket_S2C_GET_RENTED_PAWN_DATA_RES* const rented_cache_data = pawn_param->mpRentedCacheData;
            if (rented_cache_data != nullptr) {
                const CPawnInfo& pawn_info = rented_cache_data->m_PawnInfo;
                {
                    PawnFeedbackParam& pawn_feedback_param = mPawnParam.mFeedbackParams[1];
                    const u8 count_max = pawn_info.m_ucMaxAdventureCount;
                    const u8 count_rest = pawn_info.m_ucAdventureCount;
                    if (count_max > count_rest) {
                        pawn_feedback_param.mCount = count_max - count_rest;
                    } else {
                        pawn_feedback_param.mStarNum = 0xff;
                        pawn_feedback_param.mCommentNo = 0;
                    }
                    pawn_feedback_param.mCountMax = count_max;
                }
                {
                    PawnFeedbackParam& pawn_feedback_param = mPawnParam.mFeedbackParams[2];
                    const u8 count_max = pawn_info.m_ucMaxCraftCount;
                    const u8 count_rest = pawn_info.m_ucCraftCount;
                    if (count_max > count_rest) {
                        pawn_feedback_param.mCount = count_max - count_rest;
                    } else {
                        pawn_feedback_param.mStarNum = 0xff;
                        pawn_feedback_param.mCommentNo = 0;
                    }
                    pawn_feedback_param.mCountMax = count_max;
                }
            }
        }
    }
    applyPawnParam();
    setupControls();
    cGUIUtility::setVisible(mData.mpINST_Null_all, true);
    updateWait();
    setNextFunc(&uGUIPawnReview::updateWait);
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

s32 uGUIPawnReview::getSMenuCursorY() {
    s32 cursor_y = 4;
    if (cmpCurrentFunc(&uGUIPawnReview::updateWait)) {
        const s32 pos_v_index = mControlMgr.getCurrentPos(CONTROL_V);
        const POS_V pos_v = mValidPosVs[pos_v_index];
        switch (pos_v) {
        case POS_V_BUTTON: {
            const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
            switch (button_id) {
            case BUTTON_ID_DECIDE:
                cursor_y = 3;
                break;
            case BUTTON_ID_CANCEL:
                cursor_y = 4;
                break;
            }
            break;
        }
        default:
            if (pos_v >= POS_V_FEEDBACK_START && pos_v <= POS_V_FEEDBACK_END) {
                cursor_y = pos_v;
            }
            break;
        }
    }
    return cursor_y;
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

bool uGUIPawnReview::show() {
    if (mIsSetup) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPawnReview::updateInit);
        return true;
    } else {
        return false;
    }
}

void uGUIPawnReview::updateFeedback(nNet::FEEDBACK_TYPE feedbackType, const nNet::stFeedbackData* feedbackData) {
    if (!mIsSetup || feedbackData == nullptr) {
        return;
    }
    PawnFeedbackParam& pawn_feedback_param = mPawnParam.mFeedbackParams[feedbackType];
    if (feedbackData->mIsValid) {
        pawn_feedback_param.mStarNum = feedbackData->mRank;
        pawn_feedback_param.mCommentNo = feedbackData->mComment;
    } else {
        pawn_feedback_param.mStarNum = 0;
        pawn_feedback_param.mCommentNo = 0;
    }
    feedbackItemSetStarNum(feedbackType, pawn_feedback_param.mStarNum);
    feedbackItemSetComment(feedbackType, pawn_feedback_param.mStarNum, pawn_feedback_param.mCommentNo);
}

__attribute__((weak)) void uGUIPawnReview::applyPawnParam() {
    DDON_STUB("uGUIPawnReview::applyPawnParam")
    /* stub */
}

void uGUIPawnReview::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, 0, 0, mValidPosVNum, 0);
    mControlMgr.setEvent<uGUIPawnReview>(0, &uGUIPawnReview::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(0, &uGUIPawnReview::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(0, &uGUIPawnReview::evCtrlMoveFocus, nGUIExt::BTN_START, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(0, &uGUIPawnReview::evCtrlMoveFocus, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(0, &uGUIPawnReview::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    cControl *const control_v = mControlMgr.getControl(0);
    if (control_v != nullptr && mValidPosVNum > 0) {
        for (s32 i = 0; i < mValidPosVNum; i++) {
            const s32 pos_v = mValidPosVs[i];
            if (static_cast<u32>(pos_v) <= POS_V_FEEDBACK_END) {
                const s32 edit_button_index = pos_v - POS_V_FEEDBACK_START;
                uGUIBase::cReferenceUIEditBtn & edit_button = mEditButtons[edit_button_index];
                edit_button.addMouseTouchListDefault(control_v, i, -1);
            }
        }
    }
    const s32 button_pos = mValidPosVNum - 1;
    mControlMgr.addChildControl(0, button_pos, 0, cGUIControlMgr::KIND_HLIST, 1, 2, 0);
    mControlMgr.setEvent<uGUIPawnReview>(1, &uGUIPawnReview::evCtrlMoveFocus, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(1, &uGUIPawnReview::evCtrlMoveFocus, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent<uGUIPawnReview>(1, &uGUIPawnReview::evCtrlDecide, nGUIExt::MOUSE_LCLICK, nullptr);
    cControl *const control_button = mControlMgr.getControl(1);
    if (control_button != nullptr) {
        for (u32 i = 0; i < 2; i++) {
            uGUIBase::cReferenceUIButton & button = mButtons[i];
            button.addMouseTouchList(control_button, i, button_pos, false);
        }
    }
    mControlMgr.setCategoryFocus(0, true);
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

u32 uGUIPawnReview::evCtrlMoveFocus(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

const MtDTI& uGUIPawnReview::getDTI() const {
    return uGUIPawnReview::DTI;
}

