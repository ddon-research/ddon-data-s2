// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIEntryBoardPopRecruit.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "../../XFramework/cResource.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/uCoord.h"
#include "uGUIBase.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIEntryBoardPopRecruit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIEntryBoardPopRecruit::MyDTI uGUIEntryBoardPopRecruit::DTI("uGUIEntryBoardPopRecruit", &::uGUIsMenuBase::DTI, 4720ul, 0u, 0u);

MtObject* uGUIEntryBoardPopRecruit::MyDTI::newInstance() const {
    return new (16u) uGUIEntryBoardPopRecruit;
}

uGUIEntryBoardPopRecruit::uGUIEntryBoardPopRecruit() : uGUIsMenuBase(4u, false) {
    memset(static_cast<void*>(&mDataInst), 0, 180ul);
    mBtnSize = 0.0f;
    mpClickCtrk = nullptr;
    mpLevelCtrl = nullptr;
    mpHCtrl = nullptr;
    mpVCtrl = nullptr;
    mpButtonCtrl = nullptr;
    mbCtrlValid = true;
    mCheckId = 0;
    mDecideId = 0;
    mCancelId = 0;
    mEndType = 0;
    setArcTag(rArchiveListArray::convTagId("uGUIEntryBoardPopRecruit"), 0u, false);
}

uGUIEntryBoardPopRecruit::~uGUIEntryBoardPopRecruit() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIEntryBoardPopRecruit::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ENTRYBOARD_POP_RECRUIT_GUI"), 129u, 1465176837l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(rArchiveListArray::convTagId("uGUIEntryBoard"), "RES_ID_ENTRY_BOARD_GMD", 0u);
}

void uGUIEntryBoardPopRecruit::setup() {
    uGUIBase::setup();
    if (mIsEndLoadResource) {
        setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
        setPlay(true);
        getCastInstance<cGUIInstNull*>(mDataInst.Null, 2);
        getCastInstance<cGUIInstNull*>(mDataInst.Null_all, 3);
        getCastInstance<cGUIInstNull*>(mDataInst.Null_select_job, 98);
        getCastInstance<cGUIInstAnimation*>(mDataInst.msg_checkbox03, 99);
        getCastInstance<cGUIInstAnimation*>(mDataInst.checkbox03, 100);
        getCastInstance<cGUIInstAnimation*>(mDataInst.window01, 102);
        getCastInstance<cGUIInstNull*>(mDataInst.Null_checkbox03, 103);
        getCastInstance<cGUIInstNull*>(mDataInst.Null_icon_list01, 104);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[0], 105);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[1], 106);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[2], 107);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[3], 108);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[4], 109);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[5], 110);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[6], 111);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[7], 112);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[8], 113);
        getCastInstance<cGUIInstAnimation*>(mDataInst.fix_job[9], 118);
        getCastInstance<cGUIInstAnimation*>(mDataInst.msg_btn02, 114);
        getCastInstance<cGUIInstAnimation*>(mDataInst.msg_btn03, 115);
        getCastObjectMessage<cGUIObjMessage*>(mDataObj.msg_checkbox_m_checkbox, 99, 2, getGMDMsg(22, 0));
        mBtnSize = static_cast<f32>(getVariableInitParamS32FromId(2));
        mRefButtons.elems[0].setup(this, mDataInst.msg_btn02, getGMDMsg(23, 0), -1.0f);
        mRefButtons.elems[0].setBtnSize(mBtnSize, true);
        mRefButtons.elems[1].setup(this, mDataInst.msg_btn03, getGMDMsg(24, 0), -1.0f);
        mRefButtons.elems[1].setBtnSize(mBtnSize, true);
        mRefCheckBox.setup(this, mDataInst.checkbox03);
        for (u8 i = 0; i < 10; i++) {
            if (i < cGUIUtility::GetValidJobNum()) {
                mRefIconButtonsPopup.elems[i].setup(this, mDataInst.fix_job[i], uGUIBase::cReferenceUIIconButton::SHAPE_QUAD);
                mRefIconButtonsPopup.elems[i].setJobId(cGUIUtility::GetValidJobId(i));
            } else {
                mRefIconButtonsPopup.elems[i].setup(this, mDataInst.fix_job[i], uGUIBase::cReferenceUIIconButton::SHAPE_QUAD);
                mRefIconButtonsPopup.elems[i].setJobId(0);
                cGUIUtility::setVisible(mDataInst.fix_job[i], false);
            }
        }
        setPos(mPos = sMenu::getInstance()->mMenuEntryBoardItem.mPopRecruitPos);
        {
            cControl * pCtrl = createControl<cControl>(1, nullptr, 1);
            mpButtonCtrl = pCtrl;
            if (pCtrl != nullptr) {
                pCtrl->setMessageEvent<uGUIEntryBoardPopRecruit>(&uGUIEntryBoardPopRecruit::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
                pCtrl->setMessageEvent<uGUIEntryBoardPopRecruit>(&uGUIEntryBoardPopRecruit::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
                pCtrl->setFocus(true);
            }
        }
        {
            uGUIBase::cVerticalList * pCtrl = createControl<uGUIBase::cVerticalList>(4, nullptr, 4);
            mpVCtrl = pCtrl;
            if (pCtrl != nullptr) {
                pCtrl->setUsePresetSE(true);
                pCtrl->setMessageEvent<uGUIBase>(&uGUIBase::evCtrlDummy, nGUIExt::BTN_START, nullptr);
                pCtrl->setMessageEvent<uGUIEntryBoardPopRecruit>(&uGUIEntryBoardPopRecruit::evCtrlDown, nGUIExt::TRG_DOWN, nullptr);
                pCtrl->setTrgLoop(true);
                pCtrl->setFocus(true);
            }
        }
        {
            uGUIBase::cHorizontalList * pCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
            mpHCtrl = pCtrl;
            if (pCtrl != nullptr) {
                pCtrl->setUsePresetSE(true);
                pCtrl->setMessageEvent<uGUIBase>(&uGUIBase::evCtrlDummy, nGUIExt::TRG_LEFT, nullptr);
                pCtrl->setMessageEvent<uGUIBase>(&uGUIBase::evCtrlDummy, nGUIExt::TRG_RIGHT, nullptr);
                pCtrl->setTrgLoop(true);
                pCtrl->setFocus(true);
            }
        }
        {
            uGUIBase::cHorizontalList * pCtrl = createControl<uGUIBase::cHorizontalList>(1, nullptr, 1);
            mpLevelCtrl = pCtrl;
            if (pCtrl != nullptr) {
                pCtrl->setUsePresetSE(true);
                pCtrl->setTrgLoop(true);
                pCtrl->setFocus(true);
            }
        }
        {
            uGUIBase::cVerticalList * pCtrl = createControl<uGUIBase::cVerticalList>(15, nullptr, 15);
            mpClickCtrk = pCtrl;
            if (pCtrl != nullptr) {
                pCtrl->setCtrlF(8);
                pCtrl->setMessageEvent<uGUIEntryBoardPopRecruit>(&uGUIEntryBoardPopRecruit::evCtrlClick, nGUIExt::MOUSE_LCLICK, nullptr);
                u32 i;
                mCheckId = 0;
                mRefCheckBox.addMouseTouchListDefault(pCtrl, 0, -1);
                for (u32 j = 0; j < 10; j++) {
                    mRefIconButtonsPopup.elems[j].addMouseTouchListDefault(pCtrl, j + 1, -1);
                }
                mDecideId = 11;
                mRefButtons.elems[0].addMouseTouchList(pCtrl, 11, -1, true);
                mCancelId = 12;
                mRefButtons.elems[1].addMouseTouchList(pCtrl, 12, -1, true);
                pCtrl->setTrgLoop(true);
                pCtrl->setFocus(true);
            }
        }
        setNextFunc<uGUIEntryBoardPopRecruit>(&uGUIEntryBoardPopRecruit::updateInit);
    }
}

u32 uGUIEntryBoardPopRecruit::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(4u);
    return 0;
}

u32 uGUIEntryBoardPopRecruit::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

u32 uGUIEntryBoardPopRecruit::evCtrlDown(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpHCtrl != nullptr) {
            if (mpVCtrl->getCurrentPos() == 3) {
                mpHCtrl->setCurrentPos(0, false);
            } else {
                if (mpVCtrl->getCurrentPos() == 2) {
                    if (static_cast<unsigned int>(mpHCtrl->getCurrentPos() + 6) > 9) {
                        mpVCtrl->setCurrentPos(3, false);
                        if (mpHCtrl != nullptr) {
                            mpHCtrl->setCurrentPos(0, false);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIEntryBoardPopRecruit::evCtrlClick(cControl::Message* msg) {
    if (msg->mouse_hit_id == mCheckId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(0, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(0, false);
        }
    } else if (msg->mouse_hit_id == mDecideId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(3, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(0, false);
        }
    } else if (msg->mouse_hit_id == mCancelId) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(3, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(1, false);
        }
    } else if (msg->mouse_hit_id < 7) {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(1, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->mouse_hit_id - 1, false);
        }
    } else {
        if (mpVCtrl != nullptr) {
            mpVCtrl->setCurrentPos(2, false);
        }
        calcItemNum();
        if (mpHCtrl != nullptr) {
            mpHCtrl->setCurrentPos(msg->mouse_hit_id - 7, false);
        }
    }
    return evCtrlDecide(msg);
}

void uGUIEntryBoardPopRecruit::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIEntryBoardPopRecruit::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIEntryBoardPopRecruit::updateWait);
}

__attribute__((weak)) void uGUIEntryBoardPopRecruit::updateWait() {
    DDON_STUB("uGUIEntryBoardPopRecruit::updateWait")
    /* stub */
}

void uGUIEntryBoardPopRecruit::clearCtrl() {
    if (mpVCtrl != nullptr) {
        mpVCtrl->setCurrentPos(4, false);
    }
    if (mpHCtrl != nullptr) {
        mpHCtrl->setCurrentPos(1, false);
    }
    if (mRefrenceUIArray.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            static_cast<cReferenceUIBase*>(mRefrenceUIArray.getBuffer()[static_cast<int>(i0_3)])->setFocus(false);
            if ((i0_3 + 1u) < mRefrenceUIArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUIEntryBoardPopRecruit::calcItemNum() {
    s32 currentPos = mpVCtrl->getCurrentPos();
    switch (currentPos) {
        case 0:
            resetItemNum(mpHCtrl, 1, -1);
            break;
        case 1: {
            s32 num = 6;
            if (cGUIUtility::GetValidJobNum() < 6) {
                num = cGUIUtility::GetValidJobNum();
            }
            resetItemNum(mpHCtrl, num, -1);
            break;
        }
        case 2: {
            if (cGUIUtility::GetValidJobNum() <= 6) {
                mpVCtrl->setCurrentPos(mpVCtrl->getOldPos() > 1 ? 1 : 3, false);
                calcItemNum();
                return;
            }
            s32 num = cGUIUtility::GetValidJobNum() - 6;
            if (cGUIUtility::GetValidJobNum() > 10) {
                num = 4;
            }
            resetItemNum(mpHCtrl, num, -1);
            break;
        }
        case 3:
            resetItemNum(mpHCtrl, 2, -1);
            break;
        default:
            break;
    }
}

void uGUIEntryBoardPopRecruit::moveInput() {
    if (!this->mbCtrlValid) {
        return;
    }
    this->setWindowActive(true);
    if (this->mpVCtrl == nullptr || this->mpHCtrl == nullptr || this->mpButtonCtrl == nullptr) {
        return;
    }
    this->mpButtonCtrl->execute();
    this->mpClickCtrk->execute();
    this->mpVCtrl->execute();
    for (u32 i = 0; i < this->mRefrenceUIArray.length(); i++) {
        this->mRefrenceUIArray[i]->setFocus(false);
    }
    this->calcItemNum();
    this->mpHCtrl->execute();
    switch (this->mpVCtrl->getCurrentPos()) {
    case 0:
        this->mRefCheckBox.setFocus(true);
        break;
    case 1:
        this->mRefIconButtonsPopup[this->mpHCtrl->getCurrentPos()].setFocus(true);
        break;
    case 2:
        this->mRefIconButtonsPopup[this->mpHCtrl->getCurrentPos() + 6].setFocus(true);
        break;
    case 3:
        this->mRefButtons[this->mpHCtrl->getCurrentPos()].setFocus(true);
        break;
    default:
        break;
    }
    for (u32 i = 0; i < this->mRefrenceUIArray.length(); i++) {
        if (this->mRefrenceUIArray[i]->isFocus()) {
            this->setPointerPosReq(this->mRefrenceUIArray[i]->getPointerPos());
        }
    }
}

void uGUIEntryBoardPopRecruit::moveEvent() {
}

s32 uGUIEntryBoardPopRecruit::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIEntryBoardPopRecruit::getSMenuCursorY() {
    if (mpVCtrl == nullptr || mpHCtrl == nullptr) {
        return uGUIBase::DISABLE_IDX;
    }
    s32 ret = 13;
    const s32 idxH = mpHCtrl->getCurrentPos();
    switch (mpVCtrl->getCurrentPos()) {
        case 0: {
            ret = 1;
            break;
        }
        case 1: {
            ret = mRefIconButtonsPopup[idxH].getJobId() + 1;
            break;
        }
        case 2: {
            ret = mRefIconButtonsPopup[idxH + 6].getJobId() + 1;
            break;
        }
        case 3: {
            ret = (idxH == 0) ? 12 : 13;
            break;
        }
    }
    return sMenu::getInstance()->mMenuSetJob.getConvertCursorIdx(ret);
}

const MtDTI& uGUIEntryBoardPopRecruit::getDTI() const {
    return uGUIEntryBoardPopRecruit::DTI;
}

