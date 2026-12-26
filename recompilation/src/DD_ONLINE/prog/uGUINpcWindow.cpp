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

const MtDTI& uGUINpcWindow::getDTI() const {
    return uGUINpcWindow::DTI;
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

__attribute__((weak)) void uGUINpcWindow::setup() {
    DDON_STUB("uGUINpcWindow::setup")
    /* stub */
}

void uGUINpcWindow::kill() {
    this->uGUISystemMsg::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUINpcWindow::draw(cDraw* pDraw) {
    if (!mIsDraw) {
        return;
    }
    this->uGUIBase::draw(pDraw);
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

void uGUINpcWindow::setNpcName(MT_CTSTR name) {
    // Approximate from the ELF
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    u32 v0_10;
    if (name != nullptr) {
        if (name != (&mNpcName.mStr[0])) {
            size_t t0 = strlen(name);
            mNpcName.mLength = (static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u;
            if (((static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u) != 0) {
                memcpy(static_cast<void*>(&mNpcName.mStr[0]), static_cast<const void*>(name), (static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u);
                mNpcName.mStr[(static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u] = 0;
                u32 t3 = mNpcName.mLength;
                cGUIInstance* t4 = mpInstNameNpc;
                if (t4 != nullptr) {
                    t4->setVisible(t3 != 0);
                }
                cGUIInstance* t6 = mpInstWindowFrm;
                if (t6 == nullptr) {
                    cGUIObject* t12 = mpObjName;
                    setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
                    return;
                }
                const MtDTI& t0_ = t6->getDTI();
                v0_1 = cGUIInstAnimation::DTI.mName;
                v0_0 = &t0_;
                v0_10 = t3;
            } else {
                mNpcName.mStr[0] = 0;
                cGUIInstance* t4 = mpInstNameNpc;
                if (t4 != nullptr) {
                    t4->setVisible(((static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u) != 0);
                }
                cGUIInstance* t6 = mpInstWindowFrm;
                if (t6 == nullptr) {
                    cGUIObject* t12 = mpObjName;
                    setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
                    return;
                }
                const MtDTI& t0_ = t6->getDTI();
                v0_1 = cGUIInstAnimation::DTI.mName;
                v0_0 = &t0_;
                v0_10 = (static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u;
            }
        } else {
            u32 t3 = mNpcName.mLength;
            cGUIInstance* t4 = mpInstNameNpc;
            if (t4 != nullptr) {
                t4->setVisible(t3 != 0);
            }
            cGUIInstance* t6 = mpInstWindowFrm;
            if (t6 == nullptr) {
                cGUIObject* t12 = mpObjName;
                setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
                return;
            }
            const MtDTI& t0_ = t6->getDTI();
            v0_1 = cGUIInstAnimation::DTI.mName;
            v0_0 = &t0_;
            v0_10 = t3;
        }
    } else {
        mNpcName.mStr[0] = 0;
        mNpcName.mLength = 0;
        cGUIInstance* t4 = mpInstNameNpc;
        if (t4 != nullptr) {
            t4->setVisible(false);
        }
        cGUIInstance* t6 = mpInstWindowFrm;
        if (t6 == nullptr) {
            cGUIObject* t12 = mpObjName;
            setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
            return;
        }
        const MtDTI& t0_ = t6->getDTI();
        v0_1 = cGUIInstAnimation::DTI.mName;
        v0_0 = &t0_;
        v0_10 = 0;
    }
    for (;;) {
        const MT_CTSTR t7 = v0_0->mName;
        if (v0_1 != t7) {
            MtDTI* t8 = v0_0->mpParent;
            if (t8 != nullptr) {
                v0_0 = t8;
            } else {
                break;
            }
        } else {
            cGUIInstance* t9 = mpInstWindowFrm;
            if (v0_10 == 0) {
                float t10 = 1.0f;
                static_cast<cGUIInstAnimation*>(t9)->setCurrentFrame(t10, true);
            } else {
                static_cast<cGUIInstAnimation*>(t9)->setCurrentFrame(0.0f, true);
            }
            cGUIObject* t12 = mpObjName;
            setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
            return;
        }
    }
    cGUIObject* t12 = mpObjName;
    setObjectMessage(t12, &mNpcName.mStr[0], 0u, false);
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

bool uGUINpcWindow::isMessageWait() {
    return mIsMessageWait;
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

__attribute__((weak)) void uGUINpcWindow::updateDisp(bool bInit) {
    DDON_STUB("uGUINpcWindow::updateDisp")
    /* stub */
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

void uGUINpcWindow::updateIn() {
    mIsMessageWaitTemp = true;
    if (!mIsFlowEnd) {
        return;
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUINpcWindow::updateWait);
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

void uGUINpcWindow::updateOut() {
    mIsFinish = true;
    mIsDraw = false;
}

void uGUINpcWindow::updateEnd() {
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

__attribute__((weak)) void uGUINpcWindow::updateScrollList() {
    DDON_STUB("uGUINpcWindow::updateScrollList")
    /* stub */
}

__attribute__((weak)) void uGUINpcWindow::updateQuestGuide() {
    DDON_STUB("uGUINpcWindow::updateQuestGuide")
    /* stub */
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

inline uGUINpcWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUINpcWindow::MyDTI uGUINpcWindow::DTI("uGUINpcWindow", &::uGUISystemMsg::DTI, 13600ul, 0u, 0u);

MtObject* uGUINpcWindow::MyDTI::newInstance() const {
    return new (16u) uGUINpcWindow;
}

