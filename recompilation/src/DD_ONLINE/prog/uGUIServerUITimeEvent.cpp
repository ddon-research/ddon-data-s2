// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIServerUITimeEvent.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/ServerUI.h"
#include "cControl.h"
#include "cGUIControlMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUIServerUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIServerUITimeEvent::getDTI() const {
    return uGUIServerUITimeEvent::DTI;
}

void* uGUIServerUITimeEvent::operator new(size_t sz, u32 align) {
    return uGUIServerUITimeEvent::getAllocator()->memAlloc(sz, align, uGUIServerUITimeEvent::DTI.getID());
}

bool uGUIServerUITimeEvent::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TIME_EVENT_GUI"), 129u, 1469153249l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TIME_EVENT_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIServerUITimeEvent::setup() {
    if (!setupBase()) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    mTimeEventControl.setup(static_cast<uGUIBase*>(this));
    initTimeEvent();
    setPlayingFlow(getFlow(6u), true);
    play(0.0f);
    setupTimeEvent();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIServerUITimeEvent::updateTimeEvent);
}

void uGUIServerUITimeEvent::kill() {
    this->uGUIBase::kill();
}

__attribute__((noinline)) uGUIServerUITimeEvent::~uGUIServerUITimeEvent() {
    DDON_STUB("uGUIServerUITimeEvent::~uGUIServerUITimeEvent")
    /* stub */
}

void uGUIServerUITimeEvent::moveInput() {
    if (!isEnableServerUI()) {
        return;
    }
    mTimeEventControl.moveInput();
    mClose.execute();
}

__attribute__((weak)) void uGUIServerUITimeEvent::moveEvent() {
    DDON_STUB("uGUIServerUITimeEvent::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::initTimeEvent() {
    DDON_STUB("uGUIServerUITimeEvent::initTimeEvent")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::setupTimeEvent() {
    DDON_STUB("uGUIServerUITimeEvent::setupTimeEvent")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::updateTimeEvent() {
    DDON_STUB("uGUIServerUITimeEvent::updateTimeEvent")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::updateTimeEventInfo() {
    DDON_STUB("uGUIServerUITimeEvent::updateTimeEventInfo")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::shiftMenu() {
    DDON_STUB("uGUIServerUITimeEvent::shiftMenu")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::shiftInfo() {
    DDON_STUB("uGUIServerUITimeEvent::shiftInfo")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::setupInfo(s32 index) {
    DDON_STUB("uGUIServerUITimeEvent::setupInfo")
    /* stub */
}

__attribute__((weak)) void uGUIServerUITimeEvent::updateItemDetail() {
    DDON_STUB("uGUIServerUITimeEvent::updateItemDetail")
    /* stub */
}

void uGUIServerUITimeEvent::updateGuide() {
    mGuide.clearGuide();
    if (mState == 1) {
        mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_RETURN);
        s32 t0 = mTimeEventControl.getCurrentPos(1u);
        if (t0 > 0) {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(mRewardData[t0 - 1].mItemId);
            if (pParam != nullptr) {
                if (pParam->mCategory == 3) {
                    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
                }
            }
        }
    } else {
        if (mState == 0) {
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE);
            mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CLOSE);
        }
    }
}

void uGUIServerUITimeEvent::updateScrollMenuListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr) {
        return;
    }
    if (pListItem == nullptr) {
        return;
    }
    cScrollMenuDispList* pdisp = static_cast<cScrollMenuDispList*>(pDispItem);
    pdisp->mIndex = static_cast<s32>(Index);
    if (Index < mMenuListNum) {
        MtObject* t0 = mElementList.getBuffer()[static_cast<int>(Index)];
        if (t0 != nullptr) {
            if (pdisp->mInst.pNull != nullptr) {
                setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), true);
                pdisp->mInst.pNull->setPositionY(mMenuBaseY + (mVAR_MenuOfsY * static_cast<float>(Index)));
            }
            if (pdisp->mInst.pName != nullptr) {
                setObjectMessage(static_cast<cGUIObject*>(pdisp->mInst.pName), static_cast<CDataUIListElement*>(t0)->m_wstrText1.ptr(), 0u, false);
            }
            if (pdisp->mInst.pStamp != nullptr) {
                if ((static_cast<CDataUIListElement*>(t0)->m_unArgNum1 / static_cast<CDataUIListElement*>(t0)->m_unArgNum2) != 0) {
                    pdisp->mInst.pStamp->setVisible(true);
                } else {
                    pdisp->mInst.pStamp->setVisible(false);
                }
            }
            if (Index == static_cast<unsigned int>(mTimeEventControl.getCurrentPos(0u))) {
                if (pdisp->mInst.pInst != nullptr) {
                    if (mState == 0) {
                        pdisp->mInst.pInst->setSequenceId(4u);
                    } else {
                        if (mState == 1) {
                            pdisp->mInst.pInst->setSequenceId(5u);
                        }
                    }
                }
            } else {
                pdisp->mInst.pInst->setSequenceId(1u);
            }
        }
    }
}

void uGUIServerUITimeEvent::updateScrollMenuListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollMenuDispList* pdisp = static_cast<cScrollMenuDispList*>(pDispItem);
    if (pdisp->mInst.pNull == nullptr) {
        return;
    }
    setInstanceVisibleTree(static_cast<cGUIInstance*>(pdisp->mInst.pNull), false);
    pdisp->mIndex = -1;
}

void uGUIServerUITimeEvent::updateScrollInfoListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
}

void uGUIServerUITimeEvent::updateScrollInfoListHide(uGUIBase::cScrollListItemBase* pDispItem) {
}

u32 uGUIServerUITimeEvent::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlMenuDecide(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlMenuMouseClick(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlInfoCancel(cControl::Message* pMsg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlInfoCursorUD(cControl::Message* pMsg) {
    setInputEvent(69u);
    return 1;
}

MtObject* uGUIServerUITimeEvent::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent;
}

const MtDTI& uGUIServerUITimeEvent::cScrollMenuDispList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollMenuDispList::DTI;
}

MtObject* uGUIServerUITimeEvent::cScrollMenuDispList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollMenuDispList;
}

const MtDTI& uGUIServerUITimeEvent::cScrollMenuItemList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollMenuItemList::DTI;
}

MtObject* uGUIServerUITimeEvent::cScrollMenuItemList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollMenuItemList;
}

const MtDTI& uGUIServerUITimeEvent::cScrollInfoItemList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollInfoItemList::DTI;
}

MtObject* uGUIServerUITimeEvent::cScrollInfoItemList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollInfoItemList;
}

const MtDTI& uGUIServerUITimeEvent::cScrollInfoDispList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollInfoDispList::DTI;
}

MtObject* uGUIServerUITimeEvent::cScrollInfoDispList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollInfoDispList;
}

inline uGUIServerUITimeEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUITimeEvent::MyDTI uGUIServerUITimeEvent::DTI("uGUIServerUITimeEvent", &::uGUIServerUIBase::DTI, 16688ul, 0u, 0u);

inline uGUIServerUITimeEvent::cScrollMenuItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUITimeEvent::cScrollMenuItemList::MyDTI uGUIServerUITimeEvent::cScrollMenuItemList::DTI("uGUIServerUITimeEvent::cScrollMenuItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIServerUITimeEvent::cScrollMenuDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUITimeEvent::cScrollMenuDispList::MyDTI uGUIServerUITimeEvent::cScrollMenuDispList::DTI("uGUIServerUITimeEvent::cScrollMenuDispList", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

inline uGUIServerUITimeEvent::cScrollInfoItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUITimeEvent::cScrollInfoItemList::MyDTI uGUIServerUITimeEvent::cScrollInfoItemList::DTI("uGUIServerUITimeEvent::cScrollInfoItemList", &::uGUIBase::cScrollListInfoBase::DTI, 40ul, 0u, 0u);

inline uGUIServerUITimeEvent::cScrollInfoDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIServerUITimeEvent::cScrollInfoDispList::MyDTI uGUIServerUITimeEvent::cScrollInfoDispList::DTI("uGUIServerUITimeEvent::cScrollInfoDispList", &::uGUIBase::cScrollListItemBase::DTI, 96ul, 0u, 0u);

