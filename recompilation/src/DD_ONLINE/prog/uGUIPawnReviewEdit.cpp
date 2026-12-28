// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPawnReviewEdit.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "Protocol/PacketData/Pawn.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const u32 RadioButtonInstanceIds[5] = {
    30,
    32,
    35,
    38,
    41,
};

static const u32 RadioButtonMessageInstanceIds[5] = {
    27,
    33,
    36,
    39,
    42,
};

static const u32 MENU_TITLE_MSG_IDS[3] = {
    0,
    1,
    2,
};

MtObject* uGUIPawnReviewEdit::RadioButton::MyDTI::newInstance() const {
    return new (16u) uGUIPawnReviewEdit::RadioButton;
}

MtObject* uGUIPawnReviewEdit::MyDTI::newInstance() const {
    return new (16u) uGUIPawnReviewEdit;
}

uGUIPawnReviewEdit::uGUIPawnReviewEdit() : uGUIBase(1u, false), mPawnFeedback(0u, 3u, 0u), mpGUIRes(nullptr), mIsStarSelecterFocus(false), mIsPushedArrowL(false), mIsPushedArrowR(false) {
    memset(&mData, 0, sizeof(mData));
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN);
    setEndType(ENDTYPE_KILL);
    setBasePointerPriority(7u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIPawnReviewEdit"), 0u, false);
}

uGUIPawnReviewEdit::~uGUIPawnReviewEdit() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPawnReviewEdit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PAWNVOTE_GUI"), 129u, 1418952286l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_PAWNREVIEWEDIT_RES_GMD", 0u);
}

void uGUIPawnReviewEdit::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_HIGH), true);
    setPlay(true);
    setFlowAndInit(4, false);
    getCastInstance(mData.mpINST_Null, 5);
    setInstNull(mData.mpINST_Null, true);
    getCastInstance(mData.mpINST_Null_all, 6);
    cGUIUtility::setVisible(mData.mpINST_Null_all, false);
    getCastInstance(mData.mpINST_Null_edit, 23);
    getCastObject(mData.mpOBJ_msg_header_m_header, 26, 2);
    getCastInstance(mData.mpINST_fix_starvote, 59);
    getCastObject(mData.mpOBJ_fix_starvote_f_arrow_l, 59, 21);
    getCastObject(mData.mpOBJ_fix_starvote_f_arrow_r, 59, 27);
    getCastObject(mData.mpOBJ_fix_starvote_center_center, 59, 11);
    getCastObject(mData.mpOBJ_fix_starvote_mouseover00, 59, 31);
    getCastObject(mData.mpOBJ_fix_starvote_mouseover01, 59, 32);
    getCastObject(mData.mpOBJ_fix_starvote_Null_pointer, 59, 33);
    getCastObject(mData.mpOBJ_fix_starvote_Null_move_l, 59, 29);
    getCastObject(mData.mpOBJ_fix_starvote_Null_move_r, 59, 30);
    getCastInstance(mData.mpINST_fix_star03, 29);
    for (u32 i = 0; i < 5; ++i) {
        getCastObject(mData.mpOBJ_fix_star_f_stars[i], 29, i == 0 ? 2 : i + 3);
        getCastObject(mData.mpOBJ_fix_star_mouseovers[i], 29, i + 11);
    }
    for (u32 i = 0; i < 5; ++i) {
        mRadioButtons[i].setup(this, RadioButtonInstanceIds[i], RadioButtonMessageInstanceIds[i]);
    }
    for (u32 i = 0; i < 2; ++i) {
        cGUIInstAnimation* inst;
        getCastInstance(inst, 43 + i * 4);
        if (inst != nullptr) {
            mButtons[i].setup(this, inst, getGMDMsg(3 + i, 0), -1.0f);
        }
    }
    setupControls();
    setNextFunc(&uGUIPawnReviewEdit::updateInit);
}

void uGUIPawnReviewEdit::setupControls() {
    mControlMgr.setup(this);
    mControlMgr.offChildPosTransfar();
    mControlMgr.addControl(cGUIControlMgr::KIND_VLIST, CONTROL_V, CONTROL_CATEGORY_DEFAULT, POS_V_NUM, POS_V_STAR);
    mControlMgr.setEvent(CONTROL_V, &uGUIPawnReviewEdit::evCtrlDecide, nGUIExt::TRG_DECIDE, 4);
    mControlMgr.setEvent(CONTROL_V, &uGUIPawnReviewEdit::evCtrlCancel, nGUIExt::TRG_CANCEL, 5);
    mControlMgr.setEvent(CONTROL_V, &uGUIPawnReviewEdit::evCtrlMoveFocus, nGUIExt::TRG_UP, nullptr);
    mControlMgr.setEvent(CONTROL_V, &uGUIPawnReviewEdit::evCtrlMoveFocus, nGUIExt::TRG_DOWN, nullptr);
    mControlMgr.setEvent(CONTROL_V, &uGUIPawnReviewEdit::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 2);
    cControl* const control_v = mControlMgr.getControl(CONTROL_V);
    if (control_v != nullptr) {
        control_v->addMouseTouchListLight(mData.mpINST_fix_starvote, mData.mpOBJ_fix_starvote_mouseover00, POS_V_STAR, MOUSE_COLLISION_ARROW_L);
        control_v->addMouseTouchListLight(mData.mpINST_fix_starvote, mData.mpOBJ_fix_starvote_mouseover01, POS_V_STAR, MOUSE_COLLISION_ARROW_R);
        for (u32 i = 0; i < 5; i++) {
            RadioButton& radio_button = mRadioButtons[i];
            radio_button.addMouseTouchList(control_v, POS_V_COMMENT_START + i, -1, true);
        }
    }
    mControlMgr.addChildControl(CONTROL_V, POS_V_STAR, 0, cGUIControlMgr::KIND_HLIST, CONTROL_STAR, 5, 0);
    mControlMgr.setEvent(CONTROL_STAR, &uGUIPawnReviewEdit::evCtrlPushAllowL, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_STAR, &uGUIPawnReviewEdit::evCtrlPushAllowR, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_STAR, &uGUIPawnReviewEdit::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 2);
    cControl* const control_star = mControlMgr.getControl(CONTROL_STAR);
    if (control_star != nullptr) {
        control_star->setTrgLoop(false);
        for (u32 i = 0; i < 5; i++) {
            control_star->addMouseTouchListLight(mData.mpINST_fix_star03, mData.mpOBJ_fix_star_mouseovers[i], i, POS_V_STAR);
        }
    }
    mControlMgr.addChildControl(CONTROL_V, POS_V_BUTTON, 0, cGUIControlMgr::KIND_HLIST, CONTROL_BUTTON, BUTTON_NUM, BUTTON_DECIDE);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPawnReviewEdit::evCtrlMoveFocus, nGUIExt::TRG_LEFT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPawnReviewEdit::evCtrlMoveFocus, nGUIExt::TRG_RIGHT, nullptr);
    mControlMgr.setEvent(CONTROL_BUTTON, &uGUIPawnReviewEdit::evCtrlDecide, nGUIExt::MOUSE_LCLICK, 4);
    cControl* const control_button = mControlMgr.getControl(CONTROL_BUTTON);
    if (control_button != nullptr) {
        for (u32 i = 0; i < BUTTON_NUM; i++) {
            uGUIBase::cReferenceUIButton& button = mButtons[i];
            button.addMouseTouchList(control_button, i, POS_V_BUTTON, false);
        }
    }
    mControlMgr.setCategoryFocus(CONTROL_CATEGORY_DEFAULT, true);
}

void uGUIPawnReviewEdit::updateInit() {
    if (!sMenu::getInstance()->getMenuPawnManager()->isMove()) {
        mPawnFeedback.m_ucType = MtRandom::getInstance().randomU32() % 3;
    }
    const u8 feedback_type = mPawnFeedback.m_ucType;
    if (feedback_type <= 2) {
        setObjectMessage(mData.mpOBJ_msg_header_m_header, getGMDMsg(MENU_TITLE_MSG_IDS[feedback_type], 0), 0, false);
    }
    u8 star_num = mPawnFeedback.m_ucValue;
    if (star_num < 1 || star_num > 5) {
        star_num = 3;
    }
    starSelectorSetStarNum(mPawnFeedback.m_ucValue, false);
    mControlMgr.setCurrentPos(CONTROL_STAR, star_num - 1);
    radioButtonSelect(mPawnFeedback.m_ucCommentNo);
    cGUIUtility::setVisible(mData.mpINST_Null_all, true);
    updateWait();
    setNextFunc(&uGUIPawnReviewEdit::updateWait);
}

void uGUIPawnReviewEdit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPawnReviewEdit::move() {
    this->uGUIBase::move();
}

s32 uGUIPawnReviewEdit::getSMenuCursorY() {
    if (mControlMgr.getCurrentPos(0u) == 6) {
        return static_cast<s32>(static_cast<unsigned long>(mControlMgr.getCurrentPos(2u) != 0) | 2);
    } else {
        return 3;
    }
}

void uGUIPawnReviewEdit::setPawnFeedback(nNet::FEEDBACK_TYPE feedbackType, const nNet::stFeedbackData& feedbackData) {
    mPawnFeedback.m_ucType = static_cast<u8>(feedbackType);
    if (feedbackData.mIsValid) {
        mPawnFeedback.m_ucValue = feedbackData.mRank;
        mPawnFeedback.m_ucCommentNo = feedbackData.mComment;
    } else {
        mPawnFeedback.m_ucValue = 3;
        mPawnFeedback.m_ucCommentNo = 0;
    }
}

void uGUIPawnReviewEdit::starSelectorSetStarNum(u32 starNum, bool isForce) {
    for (u32 i = 0; i < starNum; i++) {
        cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_star_f_stars[i], 0.0f, true);
    }
    for (u32 i = starNum; i < 5; i++) {
        cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_star_f_stars[i], 1.0f, true);
    }
    for (u32 i = 0; i < 5; i++) {
        const MT_CTSTR comment = cGUIUtility::GetPawnFeedbackComment(this, mPawnFeedback.m_ucType, starNum, i);
        mRadioButtons[i].setMessage(comment);
    }
}

void uGUIPawnReviewEdit::updateWait() {
    updateFocus();
    starSelectorUpdate();
    u8 t0 = mPawnFeedback.m_ucCommentNo;
    mRadioButtons.elems[0].setSelect(0, t0 == 0);
    mRadioButtons.elems[1].setSelect(0, t0 == 1);
    mRadioButtons.elems[2].setSelect(0, t0 == 2);
    mRadioButtons.elems[3].setSelect(0, t0 == 3);
    mRadioButtons.elems[4].setSelect(0, t0 == 4);
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->update();
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUIPawnReviewEdit::updateFocus() {
    for (u32 i = 0; i < mRefrenceUIArray.length(); i++) {
        mRefrenceUIArray[i]->setFocus(false);
    }
    mIsStarSelecterFocus = false;
    const s32 pos_v = mControlMgr.getCurrentPos(CONTROL_V);
    switch (pos_v) {
    case POS_V_STAR:
        mIsStarSelecterFocus = true;
        break;
    case POS_V_BUTTON: {
        const s32 button_id = mControlMgr.getCurrentPos(CONTROL_BUTTON);
        mButtons[button_id].setFocus(true);
        break;
    }
    default:
        if (pos_v >= POS_V_COMMENT_START && pos_v <= POS_V_COMMENT_END) {
            const s32 comment_no = pos_v - POS_V_COMMENT_START;
            mRadioButtons[comment_no].setFocus(true);
        }
        break;
    }
}

void uGUIPawnReviewEdit::starSelectorUpdate() {
    const u32 star_num = mPawnFeedback.m_ucValue;
    cGUIInstAnimation* const inst_fix_starvote = mData.mpINST_fix_starvote;
    const u32 seq_id = mIsStarSelecterFocus ? 4 : 1;
    cGUIUtility::setSequenceId(inst_fix_starvote, seq_id, false);
    const f32 null_move_l_frame = mIsPushedArrowL ? 1.0f : 0.0f;
    cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_starvote_Null_move_l, null_move_l_frame, true);
    const f32 null_move_r_frame = mIsPushedArrowR ? 1.0f : 0.0f;
    cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_starvote_Null_move_r, null_move_r_frame, true);
    f32 button_l_frame = 0.0f;
    if (star_num == 1) {
        button_l_frame = 1.0f;
    }
    cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_starvote_f_arrow_l, button_l_frame, true);
    f32 button_r_frame = 0.0f;
    if (star_num == 5) {
        button_r_frame = 1.0f;
    }
    cGUIUtility::setCurrentFrame(mData.mpOBJ_fix_starvote_f_arrow_r, button_r_frame, true);
    starSelectorSetStarNum(star_num, false);
    if (mIsStarSelecterFocus) {
        const MtVector2 pos_pointer = getObjectScreenPos(mData.mpOBJ_fix_starvote_Null_pointer, getPos());
        setPointerPosReq(pos_pointer, getBasePointerPriority());
    }
    mIsStarSelecterFocus = false;
    mIsPushedArrowL = false;
    mIsPushedArrowR = false;
}

void uGUIPawnReviewEdit::moveInput() {
    if (!isWindowActive()) {
        return;
    }
    mControlMgr.moveInput();
}

void uGUIPawnReviewEdit::moveEvent() {
    if (getInputEvent() != 69) {
        if (getInputEvent() == 68) {
            mIsPushedArrowR = true;
            s32 t0 = mControlMgr.getCurrentPos(0u);
            if (t0 != 0) {
                if (static_cast<unsigned int>(t0 - 1) <= 4) {
                    mPawnFeedback.m_ucCommentNo = static_cast<unsigned char>(t0 + 255);
                }
            } else {
                mPawnFeedback.m_ucValue = static_cast<unsigned char>(mControlMgr.getCurrentPos(1u) + 1);
            }
        } else {
            if (getInputEvent() == 67) {
                mIsPushedArrowL = true;
                s32 t0 = mControlMgr.getCurrentPos(0u);
                if (t0 != 0) {
                    if (static_cast<unsigned int>(t0 - 1) <= 4) {
                        mPawnFeedback.m_ucCommentNo = static_cast<unsigned char>(t0 + 255);
                    }
                } else {
                    mPawnFeedback.m_ucValue = static_cast<unsigned char>(mControlMgr.getCurrentPos(1u) + 1);
                }
            }
        }
    } else {
        s32 t0 = mControlMgr.getCurrentPos(0u);
        if (t0 != 0) {
            if (static_cast<unsigned int>(t0 - 1) <= 4) {
                mPawnFeedback.m_ucCommentNo = static_cast<unsigned char>(t0 + 255);
            }
        } else {
            mPawnFeedback.m_ucValue = static_cast<unsigned char>(mControlMgr.getCurrentPos(1u) + 1);
        }
    }
}

u32 uGUIPawnReviewEdit::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            if (msg->click_vol > -1) {
                if (msg->click_vol > 6) {
                    if (msg->click_vol == 8) {
                        mControlMgr.setCurrentPos(1u, mControlMgr.getCurrentPos(1u) + 1);
                        setInputEvent(68u);
                    } else {
                        if (msg->click_vol == 7) {
                            mControlMgr.setCurrentPos(1u, mControlMgr.getCurrentPos(1u) - 1);
                            setInputEvent(67u);
                        } else {
                            if (mControlMgr.getCurrentPos(0u) == 6) {
                                setInputEvent(4u);
                            } else {
                                setInputEvent(69u);
                            }
                        }
                    }
                } else {
                    mControlMgr.setCurrentPos(0u, msg->click_vol);
                    if (mControlMgr.getCurrentPos(0u) == 6) {
                        setInputEvent(4u);
                    } else {
                        setInputEvent(69u);
                    }
                }
            } else {
                if (mControlMgr.getCurrentPos(0u) == 6) {
                    setInputEvent(4u);
                } else {
                    setInputEvent(69u);
                }
            }
        } else {
            if (mControlMgr.getCurrentPos(0u) == 6) {
                setInputEvent(4u);
            } else {
                setInputEvent(69u);
            }
        }
    } else {
        if (mControlMgr.getCurrentPos(0u) == 6) {
            setInputEvent(4u);
        } else {
            setInputEvent(69u);
        }
    }
    return 0;
}

u32 uGUIPawnReviewEdit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIPawnReviewEdit::evCtrlMoveFocus(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

u32 uGUIPawnReviewEdit::evCtrlPushAllowL(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUIPawnReviewEdit::evCtrlPushAllowR(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

const MtDTI& uGUIPawnReviewEdit::getDTI() const {
    return uGUIPawnReviewEdit::DTI;
}

const MtDTI& uGUIPawnReviewEdit::RadioButton::getDTI() const {
    return uGUIPawnReviewEdit::RadioButton::DTI;
}

inline uGUIPawnReviewEdit::RadioButton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnReviewEdit::RadioButton::MyDTI uGUIPawnReviewEdit::RadioButton::DTI("uGUIPawnReviewEdit::RadioButton", &::uGUIBase::cReferenceUIRadioButton::DTI, 256ul, 0u, 0u);

inline uGUIPawnReviewEdit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPawnReviewEdit::MyDTI uGUIPawnReviewEdit::DTI("uGUIPawnReviewEdit", &::uGUIBase::DTI, 5760ul, 0u, 0u);

