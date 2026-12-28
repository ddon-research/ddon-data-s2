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

MtObject* uGUIServerUITimeEvent::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent;
}

void* uGUIServerUITimeEvent::operator new(size_t sz, u32 align) {
    return uGUIServerUITimeEvent::getAllocator()->memAlloc(sz, align, uGUIServerUITimeEvent::DTI.getID());
}

MtObject* uGUIServerUITimeEvent::cScrollMenuItemList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollMenuItemList;
}

MtObject* uGUIServerUITimeEvent::cScrollMenuDispList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollMenuDispList;
}

MtObject* uGUIServerUITimeEvent::cScrollInfoItemList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollInfoItemList;
}

MtObject* uGUIServerUITimeEvent::cScrollInfoDispList::MyDTI::newInstance() const {
    return new (16u) uGUIServerUITimeEvent::cScrollInfoDispList;
}

uGUIServerUITimeEvent::uGUIServerUITimeEvent() : uGUIServerUIBase(0u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpPopDetail(nullptr), mMenuBaseY(0.0f), mMenuListNum(0u), mMenuIndex(0), mVAR_MenuCursorOfsX(0.0f), mVAR_MenuOfsY(0.0f), mVAR_CaptionOfsY(0.0f), mVAR_CaptionMsgOfsY(0.0f), mVAR_AchieveOfsY(0.0f), mVAR_RewardIconOfsY(0.0f), mVAR_MouseCollision(0.0f), mVAR_RewardOfsY(0.0f), mpTitleEng(nullptr), mpTitleJp(nullptr), mpLoadIcon(nullptr), mpEventNone(nullptr), mpEventPeriod(nullptr), mInfoRewardNum(0u), mState(TIME_EVENT_STATE_MENU), mPopIndex(-1) {
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUITimeEvent"), 0, false);
    mInfoData.clear();
}

uGUIServerUITimeEvent::~uGUIServerUITimeEvent() {
    this->mMenuScrollbar.clearInfo();
    this->mInfoScrollbar.clearInfo();
    if (this->mpPopDetail != nullptr) {
        this->mpPopDetail->exitGUI();
    }
    this->mpPopDetail = nullptr;
    if (this->mpGMDRes != nullptr) {
        this->mpGMDRes->release();
        this->mpGMDRes = nullptr;
    }
    if (this->mpGUIRes != nullptr) {
        this->mpGUIRes->release();
        this->mpGUIRes = nullptr;
    }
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

__attribute__((weak)) void uGUIServerUITimeEvent::initTimeEvent() {
    DDON_STUB("uGUIServerUITimeEvent::initTimeEvent")
    /* stub */
}

void uGUIServerUITimeEvent::kill() {
    this->uGUIBase::kill();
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

void uGUIServerUITimeEvent::moveInput() {
    if (!isEnableServerUI()) {
        return;
    }
    mTimeEventControl.moveInput();
    mClose.execute();
}

void uGUIServerUITimeEvent::moveEvent() {
    if (mMenuScrollbar.moveEvent()) {
        updateMenuCursor(true);
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_END:
        end();
        break;
    case INPUTEVENT_SHIFT_MENU:
        shiftMenu();
        break;
    case INPUTEVENT_SHIFT_INFO:
        shiftInfo();
        updateGuide();
        break;
    case INPUTEVENT_CURSOR_UD_INFO:
        updateInfoCursor(true);
        updateGuide();
        break;
    }
}

void uGUIServerUITimeEvent::shiftMenu() {
    setupState(TIME_EVENT_STATE_MENU);
    mTimeEventControl.setCurrentPos(MGR_ID_MENU, mTimeEventControl.getCurrentPos(MGR_ID_MENU));
    updateMenuCursor(true);
    updateGuide();
}

void uGUIServerUITimeEvent::shiftInfo() {
    updateMenuCursor(true);
    s32 idx = getMenuListInstNo();
    if (idx >= 0) {
        mMenuList[idx].mInst.pInst->setSequenceId(5);
    }
    setupState(TIME_EVENT_STATE_INFO);
    mTimeEventControl.setCurrentPos(MGR_ID_INFO, 0);
    mInfoScrollbar.setListPos(0, false);
    updateGuide();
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

u32 uGUIServerUITimeEvent::evCtrlMenuDecide(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlMenuMouseClick(cControl::Message* pMsg) {
    setInputEvent(68u);
    return 1;
}

u32 uGUIServerUITimeEvent::evCtrlMenuCancel(cControl::Message* pMsg) {
    setInputEvent(66u);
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

u32 uGUIServerUITimeEvent::evCtrlClose(cControl::Message* pMsg) {
    setInputEvent(66u);
    return 1;
}

void uGUIServerUITimeEvent::setupTimeEvent() {
    setupState(TIME_EVENT_STATE_MENU);
    updateMenuCursor(true);
    setupInfo(0);
    updateGuide();
}

void uGUIServerUITimeEvent::updateTimeEvent() {
    for (u32 i = 0; i < INFO_REWARD_MAX; i++) {
        mRewardData[i].mItemIcon.update();
    }
    
    mClose.update();
    
    mMenuScrollbar.update(getDeltaTime());
    mInfoScrollbar.update(getDeltaTime());
    
    updateItemDetail();
    
    switch (mState) {
    case TIME_EVENT_STATE_MENU:
        updateTimeEventMenu();
        break;
    case TIME_EVENT_STATE_INFO:
        updateTimeEventInfo();
        break;
    default:
        break;
    }
    
    f32 scale = getScaleForDefaultResolution(1.0f);
    f32 top = getObjectScreenPos(mInfoData.pMaskTop, MtVector3::Zero).y + (mVAR_RewardIconOfsY * scale) * 0.5f;
    f32 bottom = top + mInfoData.pMaskCenter->getSize().x * scale - (mVAR_RewardIconOfsY * scale) * 2.0f;
    cControl* pCtrl = mTimeEventControl.getControl(MGR_ID_INFO);
    for (u32 i = 0; i < mInfoRewardNum; i++) {
        MtVector2 pos = getInstanceScreenPos(mRewardData[i].pIconBase, MtVector3::Zero);
        if (top > pos.y || bottom < pos.y) {
            pCtrl->setMouseTouchListFlg(i, cControl::cMouseExecution::cMouseTouchInfo::MTIF_DISABLE);
        } else {
            pCtrl->setMouseTouchListFlg(i, cControl::cMouseExecution::cMouseTouchInfo::MTIF_INMASK);
        }
    }
}

void uGUIServerUITimeEvent::setupInfo(s32 index) {
    if (index < 0 || index >= static_cast<s32>(mMenuListNum)) {
        if (mInfoData.pRoot != nullptr) {
            setInstanceVisibleTree(mInfoData.pRoot, false);
        }
        return;
    }
    if (index == mMenuIndex) {
        return;
    }
    mMenuIndex = index;
    CDataUIListElement* pElement = mElementList.at(index);
    if (pElement == nullptr) {
        return;
    }
    if (mInfoData.pName != nullptr) {
        setObjectMessage(mInfoData.pName, pElement->m_wstrText1, 0, false);
    }
    if (mInfoData.pStamp != nullptr) {
        if (pElement->m_unArgNum1 / pElement->m_unArgNum2 != 0) {
            mInfoData.pStamp->setVisible(true);
        } else {
            mInfoData.pStamp->setVisible(false);
        }
    }
    if (mInfoData.pPeriod != nullptr) {
        if (pElement->m_ullTime == 0) {
            setObjectMessage(mInfoData.pPeriod, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 6), 0, false);
        } else {
            MtString str;
            cGUIUtility::makeFutureTimeLimit(pElement->m_ullTime, str);
            setObjectMessage(mInfoData.pPeriod, str, 0, false);
        }
    }
    mInfoScrollbar.clearInfo();
    f32 top = 0.0f;
    f32 ofs = 0.0f;
    cScrollInfoItemList* plist;
    if (mInfoData.pCaption != nullptr) {
        mInfoData.pCaption->setVisible(false);
    }
    if (mInfoData.pAchieveGauge != nullptr) {
        mInfoData.pAchieveGauge->setCurrentFrame(static_cast<f32>(pElement->m_unArgNum1) / static_cast<f32>(pElement->m_unArgNum2) * 99.0f, true);
    }
    if (mInfoData.pAchieveMsg != nullptr) {
        MtString str;
        str.format("%d/%d", pElement->m_unArgNum1, pElement->m_unArgNum2);
        setObjectMessage(mInfoData.pAchieveMsg, str, 0, false);
    }
    if (mInfoData.pAchieve != nullptr) {
        mInfoData.pAchieve->setPositionY(ofs);
        top = ofs + mVAR_AchieveOfsY;
        plist = new (16u) cScrollInfoItemList(ofs, top);
        mInfoScrollbar.addInfo(plist);
        ofs = top;
    }
    mInfoRewardNum = pElement->m_List.length();
    if (mInfoData.pReward != nullptr) {
        mInfoData.pReward->setPositionY(ofs);
    }
    top = ofs + (mVAR_RewardOfsY + mRewardData[0].pNull->getPosition().y - 4.0f);
    ofs = mVAR_RewardIconOfsY;
    for (u32 i = 0; i < mInfoRewardNum; i++) {
        CDataUIListElementChild* pInfo = pElement->m_List[i];
        if (pInfo != nullptr) {
            mRewardData[i].pNull->setVisible(true);
            mRewardData[i].mItemId = pInfo->m_unArgNum1;
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(mRewardData[i].mItemId);
            mRewardData[i].mItemIcon.setIconFromParam(pParam);
            mRewardData[i].mItemIcon.setVisible(true);
            mRewardData[i].mItemIcon.update();
            mRewardData[i].mItemIcon.setFocus(false);
            setObjectMessage(mRewardData[i].pName, pInfo->m_wstrText1, 0, false);
            plist = new (16u) cScrollInfoItemList(top, top + ofs);
            mInfoScrollbar.addInfo(plist);
            top += ofs;
        }
    }
    for (u32 i = mInfoRewardNum; i < 18; i++) {
        mRewardData[i].pNull->setVisible(false);
    }
    f32 size = 100.0f;
    if (mInfoData.pMaskCenter != nullptr) {
        size = mInfoData.pMaskCenter->getSize().y;
    }
    mInfoScrollbar.setupList(size, size, 0.0f, size, 0, 0.0f, true);
    mTimeEventControl.resetItemNum(MGR_ID_INFO, mInfoRewardNum + 1, 0);
}

void uGUIServerUITimeEvent::updateItemDetail() {
    if (mpPopDetail == nullptr) {
        return;
    }
    s32 idx;
    cControl* pCtrl = mTimeEventControl.getControl(MGR_ID_INFO);
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        idx = pCtrl->getMouseOverClickVol();
    } else {
        idx = mTimeEventControl.getCurrentPos(MGR_ID_INFO);
        idx--;
    }
    if (idx >= 0) {
        if (mPopIndex != idx) {
            mPopIndex = idx;
            u32 itemId = mRewardData[idx].mItemId;
            setupItemDetail(itemId);
        }
    } else {
        mPopIndex = -1;
        mpPopDetail->setDraw(false);
    }
}

void uGUIServerUITimeEvent::updateTimeEventInfo() {
    s32 idx = mTimeEventControl.getCurrentPos(MGR_ID_INFO);
    MtVector2 pos;
    if (idx == INFO_LIST_CATEGORY_ACHIEVE) {
        pos = getObjectScreenPos(mInfoData.pAchievePointer, mPos);
    } else {
        pos = getObjectScreenPos(mRewardData[idx - INFO_LIST_CATEGORY_NUM].mItemIcon.getObjPointer(), MtVector3::Zero);
    }
    f32 top = getObjectScreenPos(mInfoData.pMaskTop, mPos).y;
    f32 bottom = top + mInfoData.pMaskCenter->getSize().x * getScaleForDefaultResolution(1.0f);
    if (top > pos.y) {
        pos.y = top;
    }
    if (pos.y > bottom) {
        pos.y = bottom;
    }
    setPointerPosReq(pos, getNextBasePointerPriority());
}

const MtDTI& uGUIServerUITimeEvent::getDTI() const {
    return uGUIServerUITimeEvent::DTI;
}

const MtDTI& uGUIServerUITimeEvent::cScrollInfoItemList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollInfoItemList::DTI;
}

const MtDTI& uGUIServerUITimeEvent::cScrollMenuItemList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollMenuItemList::DTI;
}

const MtDTI& uGUIServerUITimeEvent::cScrollInfoDispList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollInfoDispList::DTI;
}

const MtDTI& uGUIServerUITimeEvent::cScrollMenuDispList::getDTI() const {
    return uGUIServerUITimeEvent::cScrollMenuDispList::DTI;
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

