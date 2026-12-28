// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTrophyList.h"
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
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUICaplinkTrophyList::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyList;
}

void* uGUICaplinkTrophyList::operator new(size_t sz, u32 align) {
    return uGUICaplinkTrophyList::getAllocator()->memAlloc(sz, align, uGUICaplinkTrophyList::DTI.getID());
}

MtObject* uGUICaplinkTrophyList::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyList::cListInfo;
}

MtObject* uGUICaplinkTrophyList::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyList::cListItem;
}

uGUICaplinkTrophyList::uGUICaplinkTrophyList() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mpCancelCtrl(nullptr), mpOwner(nullptr) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkTrophyList"), 0, false);
}

uGUICaplinkTrophyList::~uGUICaplinkTrophyList() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTrophyList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTrophyList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TROPHY_DDON_GUI"), 129u, 1456988760l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkTrophyList::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkTrophyList::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUICaplinkTrophyList::setup() {
    DDON_STUB("uGUICaplinkTrophyList::setup")
    /* stub */
}

u32 uGUICaplinkTrophyList::evCtrlCancel(cControl::Message* msg) {
    if (mFlowId == 1) {
        setInputEvent(66u);
    }
    return 0;
}

void uGUICaplinkTrophyList::setupListItem(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    if (pListItem != nullptr && pListInfo != nullptr) {
        cListItem* pItem = static_cast<cListItem*>(pListItem);
        cListInfo* pInfo = static_cast<cListInfo*>(pListInfo);
        cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
        cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
        if (mpOwner != nullptr) {
            cCaptrophyData* pData = mpOwner->getCaptrophyData(pInfo->mId);
            if (pData != nullptr) {
                setObjectMessage(pItem->mpObjMsgTrophyName, pData->mName.ptr(), 0, false);
                const u32 msg_index = pData->mComplete ? 221 : 222;
                const MtColor color(pData->mComplete ? 0xFF5BA68D : 0xFF646464);
                setObjectMessageColor(pItem->mpObjMsgStatus, getGMDMsg(msg_index, 0), color, 0, false);
            }
        }
    }
}

void uGUICaplinkTrophyList::hideListItem(uGUIBase::cScrollListItemBase* pListItem) {
    if (pListItem == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTrophyName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgStatus), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
}

void uGUICaplinkTrophyList::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    mList.mListCtrl.setEnableKey(false);
    if (mFlowId == 2) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyList::updateExit);
    } else {
        if (mFlowId == 1) {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            mList.mListCtrl.setEnableKey(true);
            setupList();
            setupDetail();
        }
    }
}

void uGUICaplinkTrophyList::updateMove() {
    if (mFlowId != 1) {
        return;
    }
    mList.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
    mMain.mIcon.update();
    mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
}

void uGUICaplinkTrophyList::updateExit() {
    end();
}

void uGUICaplinkTrophyList::setupList() {
    mList.mListCtrl.clearInfo();
    s32 list_pos = 0;
    if (mpOwner != nullptr) {
        const MtTypedArray<cCaptrophyData>& list = mpOwner->mCaptrophyData;
        for (u32 i = 0; i < list.length(); i++) {
            const cCaptrophyData* pList = list[i];
            if (pList == nullptr) {
                continue;
            }
            cListInfo* pInfo = new (16u) cListInfo();
            pInfo->mTopPos = static_cast<f32>(list_pos);
            pInfo->mBottomPos = static_cast<f32>(list_pos + mVar.mParam_ofst_list_y);
            pInfo->mId = pList->mId;
            mList.mListCtrl.addInfo(pInfo);
            list_pos += mVar.mParam_ofst_list_y;
        }
    }
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
}

void uGUICaplinkTrophyList::setupDetail() {
    if (mpOwner == nullptr) {
        return;
    }
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return;
    }
    const cCaptrophyData* pData = mpOwner->getCaptrophyData(pInfo->mId);
    if (pData == nullptr) {
        return;
    }
    setObjectMessage(mDetail.mpObjMsgTrophyName, pData->mName.ptr(), 0, false);
    cGUIUtility::setVisible(mDetail.mpInstAnimStamp, pData->mComplete == 1);
    setObjectMessage(mDetail.mpObjMsgDifficulty, getGMDMsg(226, 0), 0, false);
    for (s32 i = 0; i < 10; i++) {
        const bool isDisp = i < pData->mDifficulty;
        cGUIInstAnimation* pInstAnim = mDetail.mpInstAnimStar[i];
        cGUIUtility::setExecuteTree(pInstAnim, isDisp);
        cGUIUtility::setVisible(pInstAnim, isDisp);
    }
    setObjectMessage(mDetail.mpObjMsgCaptionTitle, getGMDMsg(227, 0), 0, false);
    setObjectMessage(mDetail.mpObjMsgCaption, pData->mText.ptr(), 0, false);
    const s32 line_num = cGUIUtility::getMsgLineNum(mDetail.mpObjMsgCaption) - 1;
    const f32 dist = line_num * mVar.mParam_ofst_caption_y;
    cGUIUtility::setSizeY(mDetail.mpObjTexCaptionBG, mDetail.mCaptionBGDefaultSize + dist);
    cGUIUtility::setPosY(mDetail.mpObjTexCaptionBottom, mDetail.mCaptionBottomDefaultPos + dist);
}

void uGUICaplinkTrophyList::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    mMain.mClose.execute();
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
}

void uGUICaplinkTrophyList::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        setupDetail();
    } else {
        if (mInputEventId == 66) {
            setFlowId(2u);
        }
    }
}

const MtDTI& uGUICaplinkTrophyList::getDTI() const {
    return uGUICaplinkTrophyList::DTI;
}

const MtDTI& uGUICaplinkTrophyList::cListItem::getDTI() const {
    return uGUICaplinkTrophyList::cListItem::DTI;
}

const MtDTI& uGUICaplinkTrophyList::cListInfo::getDTI() const {
    return uGUICaplinkTrophyList::cListInfo::DTI;
}

inline uGUICaplinkTrophyList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyList::MyDTI uGUICaplinkTrophyList::DTI("uGUICaplinkTrophyList", &::uGUIBase::DTI, 5584ul, 0u, 0u);

inline uGUICaplinkTrophyList::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyList::cListInfo::MyDTI uGUICaplinkTrophyList::cListInfo::DTI("uGUICaplinkTrophyList::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUICaplinkTrophyList::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyList::cListItem::MyDTI uGUICaplinkTrophyList::cListItem::DTI("uGUICaplinkTrophyList::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 112ul, 0u, 0u);

