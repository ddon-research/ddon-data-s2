// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkFilter.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkFriendTagFree.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkFilter::getDTI() const {
    return uGUICaplinkFilter::DTI;
}

void* uGUICaplinkFilter::operator new(size_t sz, u32 align) {
    return uGUICaplinkFilter::getAllocator()->memAlloc(sz, align, uGUICaplinkFilter::DTI.getID());
}

__attribute__((noinline)) uGUICaplinkFilter::~uGUICaplinkFilter() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkFilter::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkFilter::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_FILTER_GUI"), 129u, 1433827923l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkFilter::setup() {
    DDON_STUB("uGUICaplinkFilter::setup")
    /* stub */
}

void uGUICaplinkFilter::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkFilter::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUICaplinkFilter::updatePtr() {
}

void uGUICaplinkFilter::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkFilter::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkFilter::setFlowId")
    /* stub */
}

void uGUICaplinkFilter::moveInput() {
    if ((mFlowId | 2u) != 3) {
        return;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->execute();
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mMain.mListCtrl.executeCtrl();
    if (mpDecideCtrl == nullptr) {
        return;
    }
    mpDecideCtrl->execute();
}

void uGUICaplinkFilter::moveEvent() {
    if (mMain.mListCtrl.moveEvent()) {
        eventAdjustCursor();
        if (mMain.mListCtrl.getInputEvent() == 14) {
            eventDecide();
        }
    } else {
        if (getInputEvent() != 68) {
            if (getInputEvent() == 67) {
                setFlowId(4u, false);
            } else {
                if (getInputEvent() == 66) {
                    eventDecide();
                }
            }
        } else {
            eventAdjustCursor();
        }
    }
}

void uGUICaplinkFilter::updateMove() {
    // Approximate from the ELF
    if (mFlowId != 1) {
        if (mFlowId == 2) {
            updateReq();
        } else {
            if (mFlowId == 3) {
                mMain.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
                (&mMain.mButton[0])->update();
                (&mMain.mButton[1])->update();
                mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
                mMain.mList[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[5].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[6].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[7].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[8].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[9].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[10].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[11].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[12].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[13].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[14].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[15].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[16].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[17].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[18].mCheck.uGUIBase::cReferenceUICheckbox::update();
                mMain.mList[19].mCheck.uGUIBase::cReferenceUICheckbox::update();
            }
        }
    } else {
        mMain.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        (&mMain.mButton[0])->update();
        (&mMain.mButton[1])->update();
        mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
        mMain.mList[0].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[1].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[2].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[3].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[4].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[5].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[6].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[7].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[8].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[9].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[10].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[11].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[12].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[13].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[14].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[15].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[16].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[17].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[18].mCheck.uGUIBase::cReferenceUICheckbox::update();
        mMain.mList[19].mCheck.uGUIBase::cReferenceUICheckbox::update();
    }
}

void uGUICaplinkFilter::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkFilter::setupList() {
    DDON_STUB("uGUICaplinkFilter::setupList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::addList(s32& pos, u8 category, u32 index, bool isCheck, bool isTop) {
    DDON_STUB("uGUICaplinkFilter::addList")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICaplinkFilter::setupListItem")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    DDON_STUB("uGUICaplinkFilter::hideListItem")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::setupReq() {
    DDON_STUB("uGUICaplinkFilter::setupReq")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::updateReq() {
    DDON_STUB("uGUICaplinkFilter::updateReq")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::applyFilter() {
    DDON_STUB("uGUICaplinkFilter::applyFilter")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::eventDecide() {
    DDON_STUB("uGUICaplinkFilter::eventDecide")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkFilter::eventAdjustCursor() {
    DDON_STUB("uGUICaplinkFilter::eventAdjustCursor")
    /* stub */
}

u32 uGUICaplinkFilter::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlStart(cControl::Message* msg) {
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(1, false);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkFilter::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpListCtrl) {
                if (mpListCtrl->mCurrentPos != 0) {
                    if (mMain.mListCtrl.getCtrl() != nullptr) {
                        if (msg->reason == nGUIExt::TRG_DOWN) {
                            if (mMain.mListCtrl.getCtrl()->mCurrentPos != (mMain.mListCtrl.getCtrl()->mItemNum - 1)) {
                                mpListCtrl->setCurrentPos(0, false);
                                setInputEvent(0u);
                            } else {
                                setInputEvent(68u);
                            }
                        } else {
                            if (msg->reason == nGUIExt::BTN_START) {
                                if (mMain.mListCtrl.getCtrl()->isTopLimit()) {
                                    mpListCtrl->setCurrentPos(0, false);
                                    setInputEvent(0u);
                                } else {
                                    setInputEvent(68u);
                                }
                            } else {
                                setInputEvent(68u);
                            }
                        }
                    } else {
                        setInputEvent(68u);
                    }
                } else {
                    if (msg->reason != nGUIExt::BTN_START) {
                        mMain.mListCtrl.setListPos(0u, false);
                    } else {
                        mMain.mListCtrl.setListPos(mMain.mListCtrl.length() - 1u, false);
                    }
                    setInputEvent(68u);
                }
            } else {
                setInputEvent(68u);
            }
        } else {
            setInputEvent(68u);
        }
    } else {
        setInputEvent(68u);
    }
    return 0;
}

u32 uGUICaplinkFilter::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pSender == mpButtonCtrl) {
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(1, false);
                }
                eventAdjustCursor();
                msg->changeSE = 4;
                setInputEvent(66u);
                return 1;
            }
        }
    }
    return 0;
}

inline uGUICaplinkFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::MyDTI uGUICaplinkFilter::DTI("uGUICaplinkFilter", &::uGUIBase::DTI, 7632ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkFilter::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFilter;
}

const MtDTI& uGUICaplinkFilter::cListItem::getDTI() const {
    return uGUICaplinkFilter::cListItem::DTI;
}

inline uGUICaplinkFilter::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::cListItem::MyDTI uGUICaplinkFilter::cListItem::DTI("uGUICaplinkFilter::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 176ul, 0u, 0u);

MtObject* uGUICaplinkFilter::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkFilter::cListItem;
}

const MtDTI& uGUICaplinkFilter::cListInfo::getDTI() const {
    return uGUICaplinkFilter::cListInfo::DTI;
}

__attribute__((weak)) void uGUICaplinkFilter::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(mpItem);
    if (pItem == nullptr) {
        return;
    }
    pCtrl->addMouseTouchListLight(pItem->mCheck.getInstance(), pItem->mCheck.getMouseOverObject(), pos, 0);
    pCtrl->addMouseTouchListLight(pItem->mpInstMouseCollision, pItem->mpObjMouseCollision, pos, 1);
}

inline uGUICaplinkFilter::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkFilter::cListInfo::MyDTI uGUICaplinkFilter::cListInfo::DTI("uGUICaplinkFilter::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkFilter::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkFilter::cListInfo::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<nCaplink::cFreeTagAliveInfo>::~MtTypedArray();

