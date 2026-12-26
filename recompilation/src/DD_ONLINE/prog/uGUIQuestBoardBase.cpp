// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestBoardBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIQuestBoardBase::getDTI() const {
    return uGUIQuestBoardBase::DTI;
}

uGUIQuestBoardBase::uGUIQuestBoardBase(u32 initFlags) : uGUIBase(initFlags | 1u, false), mpGUIRes(nullptr), mpGMDQuest(nullptr), mpInstNull(nullptr), mVar() {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestBoard"), 0u, false);
}

uGUIQuestBoardBase::~uGUIQuestBoardBase() {
    if (mpGMDQuest != nullptr) {
        mpGMDQuest->release();
        mpGMDQuest = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestBoardBase::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIQuestBoardBase::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_BOARD_GUI"), 129u, 1472628100l))) == nullptr)) {
        return false;
    }
    if ((mpGMDQuest == nullptr) && ((mpGMDQuest = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIQuestBoardBase::setup() {
    DDON_STUB("uGUIQuestBoardBase::setup")
    /* stub */
}

void uGUIQuestBoardBase::kill() {
    this->uGUIBase::kill();
}

void uGUIQuestBoardBase::updateExit() {
    end();
}

void uGUIQuestBoardBase::clearItem() {
    for (u32 i = 0; i < 9; i++) {
        hideHeader(&mList.mHeader[i]);
    }
    for (u32 i = 0; i < 18; i++) {
        hideItem(&mList.mList[i]);
    }
}

void uGUIQuestBoardBase::hideHeader(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListHeader* pHeader = static_cast<cListHeader*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pHeader->mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pHeader->mpInstNullBase), false);
    setObjectMessage(static_cast<cGUIObject*>(pHeader->mpObjMsgTitle), "", 0u, false);
    pItemBase->mIsVisible = false;
}

void uGUIQuestBoardBase::hideItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstNull), false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLv), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLvVal), "", 0u, false);
    pItemBase->mIsVisible = false;
}

void uGUIQuestBoardBase::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 1) {
        hideItem(pItemBase);
    } else {
        if (pItemBase->mItemType == 0) {
            hideHeader(pItemBase);
        }
    }
}

void uGUIQuestBoardBase::setupQuestOrderNum() {
    const u32 now_num = sQuestManagerExt::getInstance()->getQuestOrderNowNum();
    const u32 max_num = sQuestManagerExt::getInstance()->getQuestOrderMaxNum();
    const bool isMax = now_num >= max_num;
    const bool isCharge = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_QUEST_ORDER_LIST_EXTEND);
    const MtColor color = isMax ? sGUIExt::FONT_COLOR_ERROR : isCharge ? sGUIExt::FONT_COLOR_CHARGE_COURSE : mMain.mMaxDefColor;
    
    mTempStr.format("%d/%d", now_num, max_num);
    setObjectMessageColor(mMain.mpObjMsgOrderVal, mTempStr.ptr(), color, 0u, false);
}

u32 uGUIQuestBoardBase::evCtrlClose(cControl::Message* msg) {
    setInputEvent(86u);
    return 1;
}

inline uGUIQuestBoardBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoardBase::MyDTI uGUIQuestBoardBase::DTI("uGUIQuestBoardBase", &::uGUIBase::DTI, 8064ul, 0u, 0u);

MtObject* uGUIQuestBoardBase::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoardBase(0u);
}

uGUIQuestBoardBase::stList::stList() : mpObjPolyMaskTop(nullptr), mpObjPolyMaskCenter(nullptr), mpObjPolyMaskBottom(nullptr) {
    mItemBasePos = 0.0f;
    mCursorBasePos = 0.0f;
    mHeaderBasePos = 0.0f;
    mHeaderBaseBasePos = 0.0f;
}

const MtDTI& uGUIQuestBoardBase::cListHeader::getDTI() const {
    return uGUIQuestBoardBase::cListHeader::DTI;
}

inline uGUIQuestBoardBase::cListHeader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoardBase::cListHeader::MyDTI uGUIQuestBoardBase::cListHeader::DTI("uGUIQuestBoardBase::cListHeader", &::uGUIBase::cScrollListItemBase::DTI, 136ul, 0u, 0u);

MtObject* uGUIQuestBoardBase::cListHeader::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoardBase::cListHeader;
}

const MtDTI& uGUIQuestBoardBase::cListItem::getDTI() const {
    return uGUIQuestBoardBase::cListItem::DTI;
}

inline uGUIQuestBoardBase::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestBoardBase::cListItem::MyDTI uGUIQuestBoardBase::cListItem::DTI("uGUIQuestBoardBase::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 144ul, 0u, 0u);

MtObject* uGUIQuestBoardBase::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestBoardBase::cListItem;
}

