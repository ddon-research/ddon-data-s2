// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMenuTutorial.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sTutorialGuide.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUITutorialPop.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIMenuTutorial::getDTI() const {
    return uGUIMenuTutorial::DTI;
}

void* uGUIMenuTutorial::operator new(size_t sz, u32 align) {
    return uGUIMenuTutorial::getAllocator()->memAlloc(sz, align, uGUIMenuTutorial::DTI.getID());
}

uGUIMenuTutorial::~uGUIMenuTutorial() {
    mCaptionList.deleteAll(true);
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgCtgr != nullptr) {
        mpGUIMsgCtgr->release();
        mpGUIMsgCtgr = nullptr;
    }
    if (mpGUIMsg != nullptr) {
        mpGUIMsg->release();
        mpGUIMsg = nullptr;
    }
    if (mpGUITutorialPop != nullptr) {
        mpGUITutorialPop->kill();
        mpGUITutorialPop = nullptr;
    }
}

void uGUIMenuTutorial::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIMenuTutorial::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TUTORIAL_LIST_GUI"), 129u, 1436165014l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsgCtgr == nullptr) && ((mpGUIMsgCtgr = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GUIDE_CATEGORY_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpGUIMsg == nullptr) && ((mpGUIMsg = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TUTORIAL_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIMenuTutorial::setup() {
    DDON_STUB("uGUIMenuTutorial::setup")
    /* stub */
}

void uGUIMenuTutorial::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgCtgr != nullptr) {
        mpGUIMsgCtgr->release();
        mpGUIMsgCtgr = nullptr;
    }
    if (mpGUITutorialPop != nullptr) {
        mpGUITutorialPop->mEndType = 0;
        mpGUITutorialPop->end();
    }
    mpGUITutorialPop = nullptr;
}

void uGUIMenuTutorial::move() {
    this->uGUIBase::move();
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUIMenuTutorial::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr);
}

void uGUIMenuTutorial::updateWaitCtgr() {
    mScrollListCtgr.uGUIBase::cScrollList::update(getDeltaTime());
    mScrollListCaption.uGUIBase::cScrollList::update(getDeltaTime());
}

void uGUIMenuTutorial::updateWaitCaption() {
    if (mpGUITutorialPop != nullptr) {
        if (mpGUITutorialPop->mResult == RESULT_EXIT) {
            mpGUITutorialPop->mEndType = 0;
            mpGUITutorialPop->end();
            mpGUITutorialPop = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            mScrollListCaption.mIsDecide = false;
            mScrollListCaption.setListFocus(false);
        }
    } else {
        mScrollListCtgr.uGUIBase::cScrollList::update(getDeltaTime());
        mScrollListCaption.uGUIBase::cScrollList::update(getDeltaTime());
    }
}

void uGUIMenuTutorial::updateWaitDirectOpen() {
    if (mpGUITutorialPop == nullptr) {
        return;
    }
    if (mpGUITutorialPop->mResult != RESULT_EXIT) {
        return;
    }
    takeOverEndFlag(static_cast<uGUIBase*>(mpGUITutorialPop));
    if (mpGUITutorialPop != nullptr) {
        mpGUITutorialPop->mEndType = 0;
        mpGUITutorialPop->end();
    }
    mpGUITutorialPop = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    evEnd();
}

void uGUIMenuTutorial::updateExit() {
    end();
}

void uGUIMenuTutorial::moveInput() {
    if (mpGUITutorialPop != nullptr) {
        return;
    }
    mCloseBtn.execute();
    mScrollListCtgr.executeCtrl();
    mScrollListCaption.executeCtrl();
    if (cmpCurrentFunc(&uGUIMenuTutorial::updateWaitCtgr) && mpCtgrCtrl != nullptr) {
        mpCtgrCtrl->execute();
    }
    if (cmpCurrentFunc(&uGUIMenuTutorial::updateWaitCaption) && mpCaptionCtrl != nullptr) {
        mpCaptionCtrl->execute();
    }
}

void uGUIMenuTutorial::moveEvent() {
    if (mScrollListCtgr.moveEvent()) {
        if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCaption)) {
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr);
            mScrollListCtgr.mIsDecide = false;
            mScrollListCtgr.setListFocus(false);
            mScrollListCaption.clearCursorFocus();
            mScrollListCaption.setEnableKey(false);
            mScrollListCtgr.setEnableKey(true);
        }
        updateCaptionList();
        if (mScrollListCtgr.getInputEvent() == 14) {
            if (!(mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr))) {
                if ((mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCaption)) == true) {
                    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr);
                    mScrollListCtgr.mIsDecide = false;
                    mScrollListCtgr.setListFocus(false);
                    mScrollListCaption.clearCursorFocus();
                    mScrollListCaption.setEnableKey(false);
                    mScrollListCtgr.setEnableKey(true);
                }
            } else {
                evDecide();
            }
        }
    } else {
        if (mScrollListCaption.moveEvent()) {
            if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr)) {
                evDecide();
            }
            if (mScrollListCaption.getInputEvent() == 14) {
                evDecide();
            }
        } else {
            switch (getInputEvent() - 66u) {
                case 0:
                {
                    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr)) {
                        evEnd();
                    } else {
                        if ((mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCaption)) == true) {
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr);
                            mScrollListCtgr.mIsDecide = false;
                            mScrollListCtgr.setListFocus(false);
                            mScrollListCaption.clearCursorFocus();
                            mScrollListCaption.setEnableKey(false);
                            mScrollListCtgr.setEnableKey(true);
                        }
                    }
                    break;
                }
                case 1:
                {
                    evDecide();
                    break;
                }
                case 2:
                {
                    evEnd();
                    break;
                }
                case 3:
                {
                    evEnd();
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}

void uGUIMenuTutorial::evEnd() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateExit);
}

__attribute__((weak)) void uGUIMenuTutorial::evDecide() {
    DDON_STUB("uGUIMenuTutorial::evDecide")
    /* stub */
}

u32 uGUIMenuTutorial::evCtrlCancel(cControl::Message* msg) {
    if ((mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr)) || (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCaption))) {
        setInputEvent(66u);
    }
    return 0;
}

u32 uGUIMenuTutorial::evCtrlDecide(cControl::Message* msg) {
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCtgr)) {
        if (mCaptionList.mLength != 0) {
            setInputEvent(67u);
        }
    } else {
        if ((mpCurrentFunc == static_cast<void(uGUIBase::*)()>(&::uGUIMenuTutorial::updateWaitCaption)) != true) {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        } else {
            if (mScrollListCaption.mpVCtrl != nullptr) {
                if (mScrollListCaption.mpVCtrl->getCurrentPos() < static_cast<int>(mCaptionList.mLength)) {
                    setInputEvent(67u);
                }
            } else {
                if (static_cast<int>(mCaptionList.mLength) > 0) {
                    setInputEvent(67u);
                }
            }
        }
    }
    return 0;
}

u32 uGUIMenuTutorial::evCtrlStart(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMenuTutorial::evCtrlEnd(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) void uGUIMenuTutorial::updateCaptionList() {
    DDON_STUB("uGUIMenuTutorial::updateCaptionList")
    /* stub */
}

void uGUIMenuTutorial::initScrollListCtgr() {
    mScrollListCtgr.clearInfo();
    cGUIInstance* pInstScrollBar = getInstance(0x1a, false);
    cGUIInstance* pInstNullScroll = getInstance(0xf, false);
    cGUIObject* pObjWheelArea = getObjectFromId(0xe, 3);
    mScrollListCtgr.mpOwner = this;
    mScrollListCtgr.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIMenuTutorial::updateScrollListDispCtgr);
    mScrollListCtgr.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIMenuTutorial::updateScrollListHide);
    mScrollListCtgr.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < CTGRVISIBLE_NUM; ++idx) {
        mScrollDispListCtgr[idx].mpInstBase = mpInstListCtgr[idx];
        mScrollDispListCtgr[idx].mpInstMouseCollision = mpInstListCtgr[idx];
        mScrollDispListCtgr[idx].mpObjMouseCollision = getObjectFromId(mpInstListCtgr[idx], 4);
        mScrollDispListCtgr[idx].setFocusInstance(mpInstListCtgr[idx], 1, 4, 5, 7);
        mScrollListCtgr.addItem(&mScrollDispListCtgr[idx]);
    }
    mScrollListCtgr.setAutoDispPointer(true);
    const f32 fCsrCtgrW = getVariableInitParamS32FromId(2);
    const f32 fCsrH = getVariableInitParamS32FromId(1);
    const MtFloat2 Rect(fCsrCtgrW, fCsrH);
    mScrollListCtgr.setupCursor(getInstance(0x11, false), Rect, 0.0f);
}

void uGUIMenuTutorial::initScrollListCaption() {
    mScrollListCaption.clearInfo();
    cGUIInstance* pInstScrollBar = getInstance(0x19, false);
    cGUIInstance* pInstNullScroll = getInstance(0x15, false);
    cGUIObject* pObjWheelArea = getObjectFromId(0x14, 3);
    mScrollListCaption.mpOwner = this;
    mScrollListCaption.mpSetupFunc = static_cast<cScrollList::SetupFunc>(&uGUIMenuTutorial::updateScrollListDispCaption);
    mScrollListCaption.mpHideFunc = static_cast<cScrollList::HideFunc>(&uGUIMenuTutorial::updateScrollListHide);
    mScrollListCaption.cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
    if (pInstScrollBar != nullptr) {
        pInstScrollBar->setVisible(false);
    }
    for (u32 idx = 0; idx < CPTNVISIBLE_NUM; ++idx) {
        mScrollDispListCaption[idx].mpInstBase = mpInstListCptn[idx];
        mScrollDispListCaption[idx].mpInstMouseCollision = mpInstListCptn[idx];
        mScrollDispListCaption[idx].mpObjMouseCollision = getObjectFromId(mpInstListCptn[idx], 4);
        mScrollDispListCaption[idx].setFocusInstance(mpInstListCptn[idx], 1, 4, 5, 7);
        mScrollListCaption.addItem(&mScrollDispListCaption[idx]);
    }
    mScrollListCaption.setAutoDispPointer(true);
    const f32 fCsrCtgrW = getVariableInitParamS32FromId(3);
    const f32 fCsrH = getVariableInitParamS32FromId(1);
    const MtFloat2 Rect(fCsrCtgrW, fCsrH);
    mScrollListCaption.setupCursor(getInstance(0x16, false), Rect, 0.0f);
}

__attribute__((weak)) void uGUIMenuTutorial::updateScrollListCtgr() {
    DDON_STUB("uGUIMenuTutorial::updateScrollListCtgr")
    /* stub */
}

__attribute__((weak)) void uGUIMenuTutorial::updateScrollListCaption() {
    DDON_STUB("uGUIMenuTutorial::updateScrollListCaption")
    /* stub */
}

void uGUIMenuTutorial::updateScrollListDispCtgr(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pListItem == nullptr) {
        return;
    }
    u32 dispIndex = mScrollListCtgr.getDispIndex(pDispItem);
    cGUIObject* t0 = mpObjListCtgr[dispIndex];
    if (Index != 0) {
        setObjectMessage(t0, mpGUIMsgCtgr->getMessage(Index - 1u), 0u, false);
    } else {
        setObjectMessage(t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsg, 5u), 0u, false);
    }
}

void uGUIMenuTutorial::updateScrollListDispCaption(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pListItem == nullptr) {
        return;
    }
    u32 dispIndex = mScrollListCaption.getDispIndex(pDispItem);
    cGUIObject* t0 = mpObjListCptn[dispIndex];
    setObjectMessage(t0, sTutorialGuide::getInstance()->getGuideName(static_cast<cCaption*>(mCaptionList.getBuffer()[static_cast<int>(Index)])->mGuideNo), 0u, false);
}

void uGUIMenuTutorial::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

inline uGUIMenuTutorial::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuTutorial::MyDTI uGUIMenuTutorial::DTI("uGUIMenuTutorial", &::uGUIBase::DTI, 6352ul, 0u, 0u);

MtObject* uGUIMenuTutorial::MyDTI::newInstance() const {
    return new (16u) uGUIMenuTutorial;
}

const MtDTI& uGUIMenuTutorial::cCaption::getDTI() const {
    return uGUIMenuTutorial::cCaption::DTI;
}

inline uGUIMenuTutorial::cCaption::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMenuTutorial::cCaption::MyDTI uGUIMenuTutorial::cCaption::DTI("uGUIMenuTutorial::cCaption", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* uGUIMenuTutorial::cCaption::MyDTI::newInstance() const {
    return new (16u) uGUIMenuTutorial::cCaption;
}

template MtTypedArray<uGUIMenuTutorial::cCaption>::~MtTypedArray();

