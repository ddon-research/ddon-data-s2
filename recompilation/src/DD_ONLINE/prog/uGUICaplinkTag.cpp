// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUICaplinkTag.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIDialogTextBox.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkTag::getDTI() const {
    return uGUICaplinkTag::DTI;
}

void* uGUICaplinkTag::operator new(size_t sz, u32 align) {
    return uGUICaplinkTag::getAllocator()->memAlloc(sz, align, uGUICaplinkTag::DTI.getID());
}

__attribute__((noinline)) uGUICaplinkTag::~uGUICaplinkTag() {
    // Approximate from the ELF
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTag::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTag::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TAG_GUI"), 129u, 1430136490l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkTag::setup() {
    DDON_STUB("uGUICaplinkTag::setup")
    /* stub */
}

void uGUICaplinkTag::kill() {
    // Approximate from the ELF
    if (mpGUITextBox != nullptr) {
        mpGUITextBox->mEndType = 0;
        mpGUITextBox->mpCheckExitGUIFunc = &::uGUIBase::forceExitFunc;
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUITextBox) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUITextBox) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            mpGUITextBox->callbackChangeVisibleTrueToFalse();
        }
        mpGUITextBox = nullptr;
        this->uGUIBase::kill();
    } else {
        mpGUITextBox = nullptr;
        this->uGUIBase::kill();
    }
}

void uGUICaplinkTag::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTag::updatePtr() {
    if (mpGUITextBox == nullptr) {
        return;
    }
    if (mpGUITextBox->isEnable()) {
        return;
    }
    mpGUITextBox = nullptr;
}

void uGUICaplinkTag::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUICaplinkTag::setFlowId(u32 flow_id, bool isInit) {
    DDON_STUB("uGUICaplinkTag::setFlowId")
    /* stub */
}

void uGUICaplinkTag::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    mMain.mClose.execute();
    mMain.mListCtrl.executeCtrl();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl == nullptr) {
        return;
    }
    mpCancelCtrl->execute();
}

void uGUICaplinkTag::moveEvent() {
    if (mMain.mListCtrl.moveEvent()) {
        if (mMain.mListCtrl.getCtrl() != nullptr) {
            mMain.mListCtrl.setListPos(static_cast<u32>(mMain.mListCtrl.getCtrl()->getCurrentPos()), false);
        } else {
            mMain.mListCtrl.setListPos(0u, false);
        }
        if (mMain.mListCtrl.getInputEvent() == 14) {
            setFlowId(2u, false);
        }
    } else {
        if (getInputEvent() != 68) {
            if (getInputEvent() == 67) {
                setFlowId(5u, false);
            } else {
                if (getInputEvent() == 66) {
                    setFlowId(2u, false);
                }
            }
        } else {
            if (mMain.mListCtrl.getCtrl() != nullptr) {
                mMain.mListCtrl.setListPos(static_cast<u32>(mMain.mListCtrl.getCtrl()->getCurrentPos()), false);
            } else {
                mMain.mListCtrl.setListPos(0u, false);
            }
        }
    }
}

void uGUICaplinkTag::updateMove() {
    switch (mFlowId - 1u) {
        case 0:
        {
            mMain.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
            mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
            break;
        }
        case 1:
        {
            updateInput();
            break;
        }
        case 2:
        {
            if (sCaplinkManager::getInstance()->mTagModifyAns.getStatus() != 0) {
                if (sCaplinkManager::getInstance()->mTagModifyAns.getStatus() != 3) {
                    if (sCaplinkManager::getInstance()->mTagModifyAns.getStatus() == 2) {
                        setFlowId(4u, false);
                    }
                } else {
                    setFlowId(1u, false);
                }
            } else {
                setFlowId(1u, false);
            }
            break;
        }
        case 3:
        {
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                if (sCaplinkManager::getInstance()->mListener.mLength == 0) {
                    if (sCaplinkManager::getInstance()->mUpdateFlag == 0) {
                        if (sCaplinkManager::getInstance()->mRnoMain == 16) {
                            mMain.mListCtrl.resetListItem();
                            setFlowId(1u, false);
                        }
                    }
                }
            } else {
                mMain.mListCtrl.resetListItem();
                setFlowId(1u, false);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICaplinkTag::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkTag::setupList() {
    DDON_STUB("uGUICaplinkTag::setupList")
    /* stub */
}

void uGUICaplinkTag::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    if (pItemBase->mpInstBase != nullptr) {
        pItemBase->mpInstBase->setPositionY(pInfoBase->mTopPos);
    }
    if (index <= 9u) {
        cListItem* pItem = static_cast<cListItem*>(pItemBase);
        setObjectMessageFit(pItem->mpObjMsg, &sCaplinkManager::getInstance()->mFreeTag[index].mTagName[0], 81ul);
    }
}

void uGUICaplinkTag::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
}

__attribute__((weak)) void uGUICaplinkTag::setupInput() {
    DDON_STUB("uGUICaplinkTag::setupInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTag::updateInput() {
    DDON_STUB("uGUICaplinkTag::updateInput")
    /* stub */
}

__attribute__((weak)) void uGUICaplinkTag::setupRenameReq() {
    DDON_STUB("uGUICaplinkTag::setupRenameReq")
    /* stub */
}

u32 uGUICaplinkTag::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkTag::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

inline uGUICaplinkTag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTag::MyDTI uGUICaplinkTag::DTI("uGUICaplinkTag", &::uGUIBase::DTI, 4240ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkTag::MyDTI::newInstance() const {
    DDON_STUB("uGUICaplinkTag::MyDTI::newInstance")
    return nullptr;
}

uGUICaplinkTag::stMain::stMain() : mpObjMsgTitleSub(static_cast<cGUIObjMessage*>(nullptr)), mpObjMsgTitle(static_cast<cGUIObjMessage*>(nullptr)), mpInstAnimMask(static_cast<cGUIInstAnimation*>(nullptr)) {
}

const MtDTI& uGUICaplinkTag::cListItem::getDTI() const {
    return uGUICaplinkTag::cListItem::DTI;
}

inline uGUICaplinkTag::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTag::cListItem::MyDTI uGUICaplinkTag::cListItem::DTI("uGUICaplinkTag::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

MtObject* uGUICaplinkTag::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTag::cListItem;
}

const MtDTI& uGUICaplinkTag::cListInfo::getDTI() const {
    return uGUICaplinkTag::cListInfo::DTI;
}

inline uGUICaplinkTag::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTag::cListInfo::MyDTI uGUICaplinkTag::cListInfo::DTI("uGUICaplinkTag::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICaplinkTag::cListInfo::MyDTI::newInstance() const {
    uGUICaplinkTag::cListInfo* t1 = static_cast<uGUICaplinkTag::cListInfo*>(
        MtMemoryAllocator::getAllocator(uGUICaplinkTag::cListInfo::DTI)->memAlloc(
            sizeof(uGUICaplinkTag::cListInfo), 16u, uGUICaplinkTag::cListInfo::DTI.getID()));
    t1->mIsMouseCheck = false;
    t1->mItemType = 0;
    t1->mIsVisible = false;
    t1->mMouseTopPos = 0.0f;
    t1->mMouseBottomPos = 0.0f;
    t1->mTopPos = 0.0f;
    t1->mBottomPos = 0.0f;
    t1->mpItem = nullptr;
    t1->mIsCheckScroll = true;
    t1->mIsDisable = false;
    new (t1) uGUICaplinkTag::cListInfo(*t1);
    return t1;
}

