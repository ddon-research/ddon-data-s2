// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "uGUINpcWindow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUINpcWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINpcWindow::MyDTI uGUINpcWindow::DTI("uGUINpcWindow", &::uGUISystemMsg::DTI, 13600ul, 0u, 0u);

MtObject* uGUINpcWindow::MyDTI::newInstance() const {
    return new (16u) uGUINpcWindow;
}

void* uGUINpcWindow::operator new(size_t sz, u32 align) {
    return uGUINpcWindow::getAllocator()->memAlloc(sz, align, uGUINpcWindow::DTI.getID());
}

uGUINpcWindow::uGUINpcWindow() : uGUISystemMsg(0u, 0u, false) {
    mpGUIRes = nullptr;
    mpGUIMsg = nullptr;
    mpInstNull = nullptr;
    mpInstWindowFrm = nullptr;
    mpInstNameNpc = nullptr;
    mpInstNullChoice = nullptr;
    mpInstMask = nullptr;
    mpInstChoiceTitle = nullptr;
    mpInstChoiceNpcEnj = nullptr;
    mpInstScrBar = nullptr;
    mpInstScroll = nullptr;
    mpObjName = nullptr;
    mpObjTitle = nullptr;
    mpObjMsgNpcEnj = nullptr;
    mpObjNpcEnj = nullptr;
    mpObjLineNpcEnj = nullptr;
    mpObjMaskB = nullptr;
    mpObjMaskC = nullptr;
    mpObjMaskT = nullptr;
    mNpcGender = 0u;
    mNpcEnjDisp = false;
    mIsMessageWaitTemp = false;
    mRequestRestart = false;
    mIsMessageWait = false;
    mNpcEnj = 0u;
    mIsFinish = true;
    mIsDraw = false;
    mListOfs = 0.0f;
    mDistTitle = 0.0f;
    mDistNpcEnj = 0.0f;
    mCntSkipRevChk = -1.0f;
    mReqUpdateDisp = false;
    memset(mTextOld, 0, sizeof(mTextOld));
    mArrayPageInfo.deleteAll(true);
    mMTLIdxWindow = 0u;
    clrBaseF(BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUINpcWindow"), 0u, false);
}

uGUINpcWindow::~uGUINpcWindow() {
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUINpcWindow::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_NPCWINDOW04_GUI"), 129u, 1432186983l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsg == nullptr) && ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_NPCWINDOW_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUINpcWindow::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    if (mMode >= 2) {
        mMode = 0;
    }
    setPlay(true);
    mDistList = static_cast<f32>(getVariableInitParamS32FromId(3));
    f32 fCursorW = static_cast<f32>(getVariableInitParamS32FromId(4));
    f32 fCursorH = static_cast<f32>(getVariableInitParamS32FromId(5));
    getCastInstance(mpInstSkip, 13);
    getCastObject(mpObjText, 4, 2);
    mpInstNull = getInstance(2, false);
    if (mpInstNull != nullptr) {
        mpInstNull->setVisible(false);
    }
    mpInstWindowFrm = getInstance(18, false);
    mpInstNameNpc = getInstance(7, false);
    mpInstNullChoice = getInstance(15, false);
    mpInstChoiceTitle = getInstance(21, false);
    mpInstScrBar = getInstance(28, false);
    mpInstScroll = getInstance(30, false);
    mpObjName = getObjectFromId(mpInstNameNpc, 2);
    mpObjTitle = getObjectFromId(mpInstChoiceTitle, 2);
    if (mpObjTitle != nullptr && mpObjTitle->getDTI() == cGUIObjMessage::DTI) {
        mDistTitle = static_cast<cGUIObjMessage*>(mpObjTitle)->getSize().y;
    }
    mpInstMask = getInstance(27, false);
    mpObjMaskB = getObjectFromId(mpInstMask, 4);
    mpObjMaskC = getObjectFromId(mpInstMask, 3);
    mpObjMaskT = getObjectFromId(mpInstMask, 2);
    cGUIInstAnimation* pInstNullChoiceOrg;
    getCastInstance(pInstNullChoiceOrg, 22);
    if (pInstNullChoiceOrg != nullptr) {
        pInstNullChoiceOrg->setVisible(false);
        for (u32 i = 0; i < 12; i++) {
            cGUIInstAnimation* inst_choice;
            getCastDupliInstance(inst_choice, pInstNullChoiceOrg);
            if (inst_choice != nullptr) {
                mpInstAnimChoice[i] = inst_choice;
                setInstanceExecuteTree(inst_choice, true);
                setInstanceVisibleTree(inst_choice, false);
                getCastObject(mpObjMsgChoiceInfo[i], inst_choice, 2);
                getCastObject(mpObjPolyChoiceInfoMO[i], inst_choice, 4);
                cGUIInstance* pInstIconQuestDupli = inst_choice->getDuplicateInstanceFromId(32);
                if (pInstIconQuestDupli != nullptr) {
                    mIconQuest[i].setup(this, pInstIconQuestDupli);
                    mIconQuest[i].setSize(cReferenceUIIconQuest::SIZE_SMALL);
                }
                cGUIInstance* pInstIconJobDupli = inst_choice->getDuplicateInstanceFromId(33);
                if (pInstIconJobDupli != nullptr) {
                    mIconJob[i].setup(this, pInstIconJobDupli);
                }
            }
        }
    }
    initScrollList();
    mWindowOut.setup(this, getInstance(25, false), 3, 9, 6, 4, 11, 7, 5, 10, 8);
    mWindowFrm.setup(this, getInstance(26, false), 3, 9, 6, 4, static_cast<u32>(-1), 7, 5, 10, 8);
    mToolTip.setup(this, getInstance(34, false), "");
    mToolTip.setPositionX(mToolTip.getPositionX() - 29.0f);
    if (mpInstSkip != nullptr) {
        mpInstSkip->setPriority(11);
    }
    createListCtrl();
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(false);
    }
    mScrollList.setFocus(false);
    if (mpCtrl != nullptr) {
        mMTLIdxWindow = mpCtrl->addMouseTouchList(mpInstWindowFrm, 0, 1, 1);
        mpCtrl->setPresetSE(4, 8);
        mpCtrl->setPresetSE(0, 0);
        mpCtrl->setPresetSE(1, 0);
    }
    updateDisp(true);
    setPointerPriority(11);
    mpExitFunc = static_cast<void(uGUIBase::*)()>(&uGUINpcWindow::updateOutStart);
    setFlowAndInit(6, false);
    setNextFunc(&uGUINpcWindow::updateEnd);
}

void uGUINpcWindow::initScrollList() {
        mScrollList.clearInfo();
    cGUIInstance* pInstScrollBar = mpInstScrBar;
    cGUIInstance* pInstNullScroll = mpInstScroll;
    cGUIObject* pObjWheelArea = getObjectFromId(27, 3);
    mScrollList.mpOwner = this;
    mScrollList.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUINpcWindow::updateScrollListDisp);
    mScrollList.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUINpcWindow::updateScrollListHide);
    mScrollList.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < 12; idx++) {
        uGUIBase::cScrollListItemBase& item = mScrollDispList[idx];
        item.mpInstBase = mpInstAnimChoice[idx];
        item.setFocusInstance(mpInstAnimChoice[idx], 1, 4, 5, 7);
        item.mpInstMouseCollision = mpInstAnimChoice[idx];
        item.mpObjMouseCollision = mpObjPolyChoiceInfoMO[idx];
        mScrollList.addItem(&item);
    }
    mScrollList.setAutoDispPointer(true);
    f32 fCursorW = getVariableInitParamS32FromId(4);
    f32 fCursorH = getVariableInitParamS32FromId(5);
    const MtFloat2 Rect(fCursorW, fCursorH);
    mScrollList.setupCursor(getInstance(31, false), Rect, 0.0f);
}

void uGUINpcWindow::updateOutStart() {
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 10u);
    mIsFinish = true;
    setFlowAndInit(5u, false);
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(false);
    }
    mScrollList.setFocus(false);
    setObjectMessage(mpObjName, static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjText), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[0]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[1]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[2]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[3]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[4]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[5]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[6]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[7]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[8]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[9]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[10]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mpObjMsgChoiceInfo[11]), static_cast<MT_CTSTR>(nullptr), 0u, false);
    mToolTip.setMessage("");
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateOut);
}

void uGUINpcWindow::updateEnd() {
}

void uGUINpcWindow::kill() {
    this->uGUISystemMsg::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUINpcWindow::setNpcName(MT_CTSTR name) {
    mNpcName = name;
    
    bool bEnable = mNpcName.length() > 0;
    
    if (mpInstNameNpc != nullptr) {
        mpInstNameNpc->setVisible(bEnable);
    }
    if (mpInstWindowFrm != nullptr && mpInstWindowFrm->getDTI() == cGUIInstAnimation::DTI) {
        static_cast<cGUIInstAnimation*>(mpInstWindowFrm)->setCurrentFrame(bEnable ? 0.0f : 1.0f, true);
    }
    setObjectMessage(mpObjName, mNpcName, 0u, false);
}

MtVector2 uGUINpcWindow::getChoiceWindowPos() {
    MtVector2 vRet(0.0f, 0.0f);
    if (mpInstNullChoice != nullptr && mpInstNullChoice->getDTI() == cGUIInstNull::DTI) {
        vRet = MtVector2(static_cast<cGUIInstNull*>(mpInstNullChoice)->getPositionX(), static_cast<cGUIInstNull*>(mpInstNullChoice)->getPositionY());
        if (mpInstNull != nullptr && mpInstNull->getDTI() == cGUIInstNull::DTI) {
            vRet += MtVector2(static_cast<cGUIInstNull*>(mpInstNull)->getPositionX(), static_cast<cGUIInstNull*>(mpInstNull)->getPositionY());
            const MtVector2& alignmentPos = mAlignmentPosition[static_cast<cGUIInstNull*>(mpInstNull)->getAlignment()];
            vRet += alignmentPos;
        }
    }
    return vRet;
}

void uGUINpcWindow::move() {
    mIsMessageWaitTemp = false;
    if (mRequestRestart) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 7u);
        mRequestRestart = false;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateInit);
    }
    this->uGUISystemMsg::move();
    if (mReqUpdateDisp) {
        mReqUpdateDisp = false;
        updateDisp(false);
    }
    mIsMessageWait = mIsMessageWaitTemp;
}

void uGUINpcWindow::updateInit() {
    mIsMessageWaitTemp = true;
    mIsFinish = false;
    mIsDraw = true;
    mCurrentPage = 0;
    if (mArrayPageInfo.mLength != 0) {
        u32 v0_0 = mArrayPageInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArrayPageInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<uGUISystemMsg::cPageInfo*>(mArrayPageInfo.mpArray[i0_3])->initChoicePos();
                v1_0 = mArrayPageInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mToolTip.mpInstance != nullptr) {
        mToolTip.mpInstance->setVisible(false);
    }
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
    }
    mScrollList.setFocus(true);
    if (mpInstNull != nullptr) {
        mpInstNull->setVisible(true);
    }
    updateDisp(true);
    setFlowAndInit(4u, false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateIn);
}

void uGUINpcWindow::draw(cDraw* pDraw) {
    if (!mIsDraw) {
        return;
    }
    this->uGUIBase::draw(pDraw);
}

void uGUINpcWindow::moveInput() {
    this->uGUISystemMsg::moveInput();
}

void uGUINpcWindow::moveEvent() {
    if (mScrollList.moveEvent()) {
        updateQuestGuide();
        this->uGUISystemMsg::moveEvent();
    } else {
        if (mInputEventId == 68) {
            mScrollList.setListPos(false);
            updateQuestGuide();
        } else {
            this->uGUISystemMsg::moveEvent();
        }
    }
}

void uGUINpcWindow::updateQuestGuide() {
    mToolTip.setVisible(false);
    cPageInfo* pPage = mArrayPageInfo.at(mCurrentPage);
    if (pPage != nullptr && pPage->mArrayChoiceInfo.length() != 0) {
        cChoiceInfo* pChoiceInfo = pPage->mArrayChoiceInfo.at(mScrollList.getCurrentPos());
        if (pChoiceInfo != nullptr && pChoiceInfo->mIsDispLv && pChoiceInfo->mSdlId != 0) {
            MtString str;
            str.format("%s%s%d", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), sQuestManagerExt::getInstance()->getQuestBaseLevel(nQuest::SCHEDULE_ID(pChoiceInfo->mSdlId)));
            mToolTip.setVisible(true);
            mToolTip.setMessage(str.ptr());
            mToolTip.setPositionY(getGuideMsgPosY());
        }
    }
}

void uGUINpcWindow::updateDisp(bool bInit) {
    if (mpInstNullChoice == nullptr || mpInstNullChoice->getDTI() != cGUIInstNull::DTI) { return; }
    if (mpInstChoiceTitle == nullptr || mpInstChoiceTitle->getDTI() != cGUIInstAnimation::DTI) { return; }
    if (mpObjTitle == nullptr) { return; }
    if (mpObjName == nullptr || mpObjName->getDTI() != cGUIObjMessage::DTI) { return; }
    if (mpObjText == nullptr) { return; }
    if (mCurrentPage >= mArrayPageInfo.length()) { return; }
    cPageInfo* pPage = mArrayPageInfo.at(mCurrentPage);
    if (pPage == nullptr) { return; }
    setNpcName(mNpcName);
    snprintf(mTextOld, 0x7ff, pPage->mText);
    pPage->mMAWText.setObjectMessage(this, mpObjText, pPage->mText, mNpcGender, false);
    pPage->mMAWCTitle.setObjectMessage(this, mpObjTitle, pPage->mChoiceTitle, 0, false);
    u32 uChoiceInfoDispNum = pPage->mArrayChoiceInfo.length();
    if (uChoiceInfoDispNum >= 10) { uChoiceInfoDispNum = 10; }
    if (mMode == 0) {
        mpInstSkip->setVisible(true);
        mpInstNullChoice->setVisible(false);
        mScrollList.clearInfo();
    } else if (mMode == 1) {
        if (!bInit) { return; }
        if (uChoiceInfoDispNum == 0) {
            mpInstSkip->setVisible(true);
            mpInstNullChoice->setVisible(false);
            return;
        }
        mpInstSkip->setVisible(false);
        mpInstNullChoice->setVisible(true);
        MtSize sizeSum(0, 0);
        f32 fListSizeSum = 0.0f;
        for (u32 i = 0; i < uChoiceInfoDispNum - 1; ++i) { fListSizeSum += mDistList; }
        sizeSum.h += fListSizeSum;
        f32 fPosYAddNpcEnjDisp = 0.0f;
        if (mNpcEnjDisp) { fPosYAddNpcEnjDisp = mDistNpcEnj; }
        if (mpObjMaskB != nullptr && mpObjMaskB->getDTI() == cGUIObjPolygon::DTI &&
            mpObjMaskC != nullptr && mpObjMaskC->getDTI() == cGUIObjPolygon::DTI &&
            mpObjMaskT != nullptr && mpObjMaskT->getDTI() == cGUIObjPolygon::DTI) {
            f32 fMaskH = uChoiceInfoDispNum * mDistList;
            MtFloat2 sizeMask = static_cast<cGUIObjPolygon*>(mpObjMaskC)->getSize();
            sizeMask.y = fMaskH;
            static_cast<cGUIObjPolygon*>(mpObjMaskC)->setSize(sizeMask);
            f32 fPosYMaskOfs = 0.0f;
            static_cast<cGUIObjPolygon*>(mpObjMaskB)->setPositionY(fPosYMaskOfs);
            static_cast<cGUIObjPolygon*>(mpObjMaskC)->setPositionY(fPosYMaskOfs - static_cast<cGUIObjPolygon*>(mpObjMaskB)->getSize().y);
            static_cast<cGUIObjPolygon*>(mpObjMaskT)->setPositionY(static_cast<cGUIObjPolygon*>(mpObjMaskC)->getPositionY() - fMaskH);
            cGUIUtility::setPosY(static_cast<cGUIInstNull*>(mpInstScrBar), static_cast<cGUIObjPolygon*>(mpObjMaskT)->getPositionY() - static_cast<cGUIObjPolygon*>(mpObjMaskT)->getSize().y - 20.0f);
        }
        sizeSum.h += fPosYAddNpcEnjDisp;
        f32 fWndwPosY = static_cast<s32>(uChoiceInfoDispNum - 1) * mDistList * -0.5f;
        fWndwPosY += mNpcEnjDisp ? 0.0f : mDistNpcEnj * 0.5f;
        MtSize sizeWndwOut = mWindowOut.getCenterSize();
        sizeWndwOut.h = sizeSum.h;
        mWindowOut.setWindowSize(cAdjustableWindow::CELL_CC, sizeWndwOut, MtFloat2(0.0f, fWndwPosY), cAdjustableWindow::CELL_CC);
        MtSize sizeWndwFrm = mWindowFrm.getCenterSize();
        sizeWndwFrm.h = sizeSum.h;
        mWindowFrm.setWindowSize(cAdjustableWindow::CELL_CC, sizeWndwFrm, MtFloat2(0.0f, fWndwPosY), cAdjustableWindow::CELL_CC);
        f32 fPosYChoice = 0.0f;
        f32 fPosYListInit = -2.0f;
        f32 fPosYAddNpcEnjDisp2 = mNpcEnjDisp ? 0.0f : mDistNpcEnj;
        fPosYChoice = fPosYListInit + fPosYAddNpcEnjDisp2;
        mListOfs = fPosYChoice - uChoiceInfoDispNum * mDistList;
        static_cast<cGUIInstNull*>(mpInstChoiceTitle)->setPositionY(fPosYChoice - 104.0f);
        mpInstSkip->setVisible(false);
        updateScrollList();
    }
}

void uGUINpcWindow::updateScrollList() {
    mScrollList.clearInfo();
    s32 top = 0;
    cPageInfo* pPage = mArrayPageInfo.at(mCurrentPage);
    if (pPage != nullptr) {
        u32 uListNum = pPage->mArrayChoiceInfo.length();
        for (u32 idx = 0; idx < uListNum; ++idx) {
            cScrollListInfoBase* plist = new (16u) cScrollListInfoBase(static_cast<f32>(top), static_cast<f32>(top + getVariableInitParamS32FromId(5)));
            mScrollList.addInfo(plist);
            top += getVariableInitParamS32FromId(5);
        }
    }
    f32 bar_length;
    f32 disp_range = 100.0f;
    f32 visible_top = 0.0f;
    f32 visible_bottom = 100.0f;
    cGUIObjPolygon* ppoly;
    getCastObject(ppoly, mpInstMask, 3);
    if (ppoly != nullptr) {
        disp_range = ppoly->getSize().y;
        visible_bottom = disp_range;
    }
    bar_length = disp_range + 16.0f;
    mScrollList.setupList(bar_length, disp_range, visible_top, visible_bottom, 0, 0.0f, true);
    MtVector4 cursorPos = mScrollList.getCursor()->getPosInit();
    cursorPos.y = mListOfs;
    mScrollList.getCursor()->setPosInit(cursorPos);
    mScrollList.setListPos(false);
    updateQuestGuide();
}

void uGUINpcWindow::updateIn() {
    mIsMessageWaitTemp = true;
    if (!mIsFlowEnd) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateWait);
}

void uGUINpcWindow::updateWait() {
    mIsMessageWaitTemp = true;
    switch (mMode) {
    case 1:
        if (mpCtrl != nullptr) {
            mpCtrl->setPresetSE(4, 4);
        }
        mScrollList.update(getDeltaTime());
        break;
    case 0:
        if (mpInstSkip != nullptr && mpInstSkip->getDTI() == cGUIInstAnimation::DTI) {
            mpInstSkip->setVisible(true);
            if (mpInstSkip->getSequenceId() == 1000000 && mpInstSkip->isAnimationEnd()) {
                mpInstSkip->setSequenceId(1);
            }
        }
        if (mpCtrl != nullptr) {
            mpCtrl->setPresetSE(4, 8);
        }
        break;
    }
    mToolTip.update();
    if (mToolTip.isVisible()) {
        mToolTip.setPositionY(getGuideMsgPosY());
    }
    uGUISystemMsg::updateWait();
}

void uGUINpcWindow::updateOut() {
    mIsFinish = true;
    mIsDraw = false;
}

void uGUINpcWindow::restart() {
    mRequestRestart = true;
    mIsMessageWait = true;
    mMode = 0;
    if (mArrayPageInfo.mLength != 0) {
        u32 v0_0 = mArrayPageInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArrayPageInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArrayPageInfo.mpArray[i0_3];
                v1_0 = mArrayPageInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArrayPageInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArrayPageInfo.mpArray));
    }
    mArrayPageInfo.mpArray = nullptr;
    mArrayPageInfo.mBufsiz = 0;
    mArrayPageInfo.mLength = 0;
    mCurrentPage = 0;
    if (mpCtrl != nullptr) {
        mpCtrl->setPresetSE(4u, 8u);
    }
    mScrollList.clearInfo();
    setWindowActive(true);
}

void uGUINpcWindow::finish() {
    if (!mIsFinish) {
        mIsFinish = true;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateOutStart);
        setWindowActive(false);
    }
}

void uGUINpcWindow::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr || pListItem == nullptr) {
        return;
    }
    
    u32 dispIndex = mScrollList.getDispIndex(pDispItem);
    if (mpInstAnimChoice[dispIndex] == nullptr) {
        return;
    }
    
    cPageInfo* pPage = static_cast<const MtTypedArray<cPageInfo>&>(mArrayPageInfo)[mCurrentPage];
    if (pPage == nullptr) {
        return;
    }
    
    cChoiceInfo* pChoiceInfo = static_cast<const MtTypedArray<cChoiceInfo>&>(pPage->mArrayChoiceInfo)[Index];
    if (pChoiceInfo == nullptr) {
        return;
    }
    
    pDispItem->mpInstBase->setPositionY(pListItem->mTopPos + mListOfs);
    // workaround
    pChoiceInfo->mMAWMsg.setObjectMessage(this, mpObjMsgChoiceInfo[dispIndex],
                                         reinterpret_cast<MT_CTSTR>(pChoiceInfo) + 0xc0, 0u, false);
    
    if (mIconQuest[dispIndex].getInstance() != nullptr) {
        mIconQuest[dispIndex].getInstance()->setVisible(false);
    }
    if (mIconJob[dispIndex].getInstance() != nullptr) {
        mIconJob[dispIndex].getInstance()->setVisible(false);
    }
    
    if (pChoiceInfo->mSdlId != 0u) {
        mIconQuest[dispIndex].setSdlId(pChoiceInfo->mSdlId, cReferenceUIIconQuest::DISPMODE_CHOICE, nullptr);
    } else if (pChoiceInfo->mJobId != 0u && pChoiceInfo->mJobId != 0xffu) {
        mIconJob[dispIndex].set(pChoiceInfo->mJobId);
        if (mIconJob[dispIndex].getInstance() != nullptr) {
            mIconJob[dispIndex].getInstance()->setVisible(true);
        }
    }
}

void uGUINpcWindow::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

const MtDTI& uGUINpcWindow::getDTI() const {
    return uGUINpcWindow::DTI;
}

bool uGUINpcWindow::isMessageWait() {
    return mIsMessageWait;
}

