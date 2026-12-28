// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTrophyTop.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContentAchievementListGet.h"
#include "../../XFramework/cCaplinkContentAchievementRelationGet.h"
#include "../../XFramework/cCaplinkContext.h"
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
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void uGUICaplinkTrophyTop::eventCancel() {
    if (mpOwner == nullptr) {
        return;
    }
    if ("" == (&mpOwner->mContentId.mStr[0])) {
        return;
    }
    mpOwner->mContentId.mLength = 0;
    mpOwner->mContentId.mStr[0] = 0;
}

MtObject* uGUICaplinkTrophyTop::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyTop;
}

void* uGUICaplinkTrophyTop::operator new(size_t sz, u32 align) {
    return uGUICaplinkTrophyTop::getAllocator()->memAlloc(sz, align, uGUICaplinkTrophyTop::DTI.getID());
}

MtObject* uGUICaplinkTrophyTop::cListInfo::MyDTI::newInstance() const {
    return new (16u) cListInfo;
}

MtObject* uGUICaplinkTrophyTop::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyTop::cListItem;
}

uGUICaplinkTrophyTop::uGUICaplinkTrophyTop() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpOwner(nullptr), mRequestOffset(0), mRequestCount(30) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkTrophyTop"), 0, false);
}

uGUICaplinkTrophyTop::~uGUICaplinkTrophyTop() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTrophyTop::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTrophyTop::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TROPHY_TOP_GUI"), 129u, 1475461726l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkTrophyTop::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkTrophyTop::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTrophyTop::updatePtr() {
}

void uGUICaplinkTrophyTop::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    setPlayingFlow(getFlow(8), true);
    play(0.0f);
    mVar.mParam_spacing_trophylist = getVariableInitParamS32FromId(19);
    cGUIInstance* pInst = getInstance(6, false);
    applyCast(mMain.mpObjMsgTitle, getObjectFromId(pInst, 2));
    applyCast(mMain.mpObjMsgSubTitle, getObjectFromId(pInst, 3));
    mMain.mClose.setup(this, getInstance(69, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUICaplinkTrophyTop::evCtrlCancel));
    for (u32 i = 0; i < stList::list_num; i++) {
        cListItem& list = mList.mList[i];
        if (i == 0) {
            applyCast(list.mpInstBase, getInstance(133, false));
            applyCast(list.mpInstFocus, getInstance(187, false));
            applyCast(list.mpInstAnimStamp, getInstance(191, false));
            applyCast(list.mpInstAnimLoading, getInstance(180, false));
        } else {
            applyCast(list.mpInstBase, ManageDuplicateAuto(mList.mList[0].mpInstBase));
            if (list.mpInstBase != nullptr) {
                applyCast(list.mpInstFocus, list.mpInstBase->getDuplicateInstanceFromId(187));
                applyCast(list.mpInstAnimStamp, list.mpInstBase->getDuplicateInstanceFromId(191));
                applyCast(list.mpInstAnimLoading, list.mpInstBase->getDuplicateInstanceFromId(180));
            }
        }
        applyCast(list.mpObjMsgTitle, getObjectFromId(list.mpInstFocus, 2));
        applyCast(list.mpObjMsgComment, getObjectFromId(list.mpInstFocus, 46));
        applyCast(list.mpObjMsgNum, getObjectFromId(list.mpInstFocus, 48));
        list.mIcon.setup(getObjectFromId(list.mpInstFocus, 51));
        applyCast(list.mpObjPointerTarget, getObjectFromId(list.mpInstFocus, 33));
        list.mpInstMouseCollision = list.mpInstFocus;
        applyCast(list.mpObjMouseCollision, getObjectFromId(list.mpInstFocus, 43));
        applyCast(list.mpObjPointerTarget, getObjectFromId(list.mpInstFocus, 33));
        cGUIUtility::setExecuteTree(list.mpInstBase, false);
        cGUIUtility::setVisible(list.mpInstAnimLoading, false);
        mList.mListCtrl.addItem(&list);
    }
    applyCast(mList.mpInstAnimMask, getInstance(72, false));
    mList.mListCtrl.setup(this, getInstance(122, false), getInstance(73, false), getObjectFromId(mList.mpInstAnimMask, 3), &uGUICaplinkTrophyTop::setupListItem, &uGUICaplinkTrophyTop::hideListItem);
    mList.mListCtrl.setAutoDispPointer(true);
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setMessageEvent(&uGUICaplinkTrophyTop::evCtrlDecide, static_cast<nGUIExt::MSG_REASON>(4), nullptr);
        mpDecideCtrl->setFocus(true);
    }
    mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setMessageEvent(&uGUICaplinkTrophyTop::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCancelCtrl->setFocus(true);
    }
    setObjectMessage(mMain.mpObjMsgTitle, getGMDMsg(219, 0), 0, false);
    setObjectMessage(mMain.mpObjMsgSubTitle, getGMDMsg(5, 0), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgSubTitle, 8.0f, true);
    u32 next_flow = FLOW_LIST;
    if (mpOwner != nullptr) {
        next_flow = mpOwner->getCaptrophyData().length() != 0 ? FLOW_LIST : FLOW_GET_ACHIEVE_LIST;
    }
    setFlowId(next_flow);
    setNextFunc(&uGUICaplinkTrophyTop::updateMove);
}

u32 uGUICaplinkTrophyTop::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUICaplinkTrophyTop::setupListItem(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    if (pListItem == nullptr || pListInfo == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    cListInfo* pInfo = static_cast<cListInfo*>(pListInfo);
    cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
    if (mpOwner == nullptr) {
        return;
    }
    MtStringEx<32> str;
    u32 total = 0;
    u32 num = 0;
    u32 receive = 0;
    cCaptrophyContentData* pData = mpOwner->getCaptrophyContentData(pInfo->mContentId.ptr());
    if (pData != nullptr) {
        setObjectMessage(pItem->mpObjMsgTitle, pData->mContentFullName.ptr(), 0, false);
        pItem->mIcon.request(pData->mIconUrl.ptr());
        mpOwner->getCaptrophyCompleteNum(pData, num, total, receive);
    } else if (pInfo->mContentId.compare(sCaplinkManager::getInstance()->getContentId()) == 0) {
        setObjectMessage(pItem->mpObjMsgTitle, getGMDMsg(232, 0), 0, false);
        setObjectMessage(pItem->mpObjMsgComment, getGMDMsg(233, 0), 0, false);
        pItem->mIcon.request(mpOwner->getDDOIconUrl());
        mpOwner->getCaptrophyCompleteNum(num, total);
        receive = num;
    }
    str.format("%d/%d", num, total);
    setObjectMessage(pItem->mpObjMsgNum, str.ptr(), 0, false);
    const f32 frame = (receive < num) ? 1.0f : ((num >= total) ? 2.0f : 0.0f);
    cGUIUtility::setCurrentFrame(pItem->mpInstAnimStamp, frame, true);
    cGUIUtility::setVisible(pItem->mpInstAnimStamp, true);
}

void uGUICaplinkTrophyTop::hideListItem(uGUIBase::cScrollListItemBase* pListItem) {
    if (pListItem == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgComment), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgNum), "", 0u, false);
    if (pItem->mpInstAnimStamp != nullptr) {
        pItem->mpInstAnimStamp->setVisible(false);
    }
    if (pItem->mpInstAnimLoading != nullptr) {
        pItem->mpInstAnimLoading->setVisible(false);
    }
    pItem->mIcon.clear();
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
}

u32 uGUICaplinkTrophyTop::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(66u);
    return 0;
}

void uGUICaplinkTrophyTop::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    switch (mFlowId) {
    case FLOW_GET_ACHIEVE_LIST:
        mRequestOffset = 0;
        setupGetAchieveList();
        break;
    case FLOW_GET_ACHIEVE_RELATION:
        mRequestOffset = 0;
        setupGetAchieveRelation();
        break;
    case FLOW_GET_ACHIEVE:
        setupGetAchieve();
        break;
    case FLOW_LOAD_ICON:
        setupLoadIcon();
        break;
    case FLOW_LIST:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(true);
        setupList();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUICaplinkTrophyTop::updateExit);
        break;
    }
}

__attribute__((weak)) void uGUICaplinkTrophyTop::updateMove() {
    DDON_STUB("uGUICaplinkTrophyTop::updateMove")
    /* stub */
}

void uGUICaplinkTrophyTop::updateExit() {
    end();
}

void uGUICaplinkTrophyTop::updateGetAchieveList() {
    const nCaplink::ContentAchievementListGetAns& listener = sCaplinkManager::getInstance()->getContentAchievementListGetAns();
    switch (listener.getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH: {
        const s32 total = listener.getTotal();
        if (mpOwner != nullptr) {
            mpOwner->setupCaptrophyListInfo();
        }
        sCaplinkManager::getInstance()->initContentAchievementList();
        if (mRequestOffset + mRequestCount < total) {
            mRequestOffset += mRequestCount;
            setupGetAchieveList();
        } else {
            setFlowId(FLOW_GET_ACHIEVE_RELATION);
        }
        break;
    }
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_END);
        break;
    default:
        break;
    }
}

void uGUICaplinkTrophyTop::updateGetAchieveRelation() {
    const nCaplink::ContentAchievementRelationGetAns& listener = sCaplinkManager::getInstance()->getContentAchievementRelationGetAns();
    switch (listener.getStatus()) {
    case nCaplink::ContextListener::STATUS_FINISH: {
        const s32 total = listener.getTotal();
        if (mpOwner != nullptr) {
            mpOwner->setupCaptrophyRelationInfo();
        }
        sCaplinkManager::getInstance()->initContentAchievementRelation();
        if (mRequestOffset + mRequestCount < total) {
            mRequestOffset += mRequestCount;
            setupGetAchieveRelation();
        } else {
            setFlowId(FLOW_GET_ACHIEVE);
        }
        break;
    }
    case nCaplink::ContextListener::STATUS_NONE:
    case nCaplink::ContextListener::STATUS_ERROR:
        setFlowId(FLOW_END);
        break;
    default:
        break;
    }
}

void uGUICaplinkTrophyTop::setupList() {
    if (mpOwner == nullptr) {
        setFlowId(FLOW_END);
        return;
    }
    
    MT_CTSTR content_id = mpOwner->getContentId();
    
    s32 list_pos = 0;
    s32 cursor_pos = 0;
    
    const MtTypedArray<cCaptrophyContentData>& list = mpOwner->mCaptrophyContentData;
    {
        for (u32 i = 0; i < list.length(); i++) {
            const cCaptrophyContentData* pData = list[i];
            if (pData != nullptr) {
                cListInfo* pInfo = new (16u) cListInfo();
                pInfo->mTopPos = static_cast<f32>(list_pos);
                pInfo->mBottomPos = static_cast<f32>(list_pos + mVar.mParam_spacing_trophylist);
                pInfo->mContentId = pData->mContentId;
                if (pInfo->mContentId.compare(content_id) == 0) {
                    cursor_pos = mList.mListCtrl.getInfoNum();
                }
                mList.mListCtrl.addInfo(pInfo);
                list_pos += mVar.mParam_spacing_trophylist;
            }
        }
    }
    {
        cListInfo* pInfo = new (16u) cListInfo();
        pInfo->mTopPos = static_cast<f32>(list_pos);
        list_pos += mVar.mParam_spacing_trophylist;
        pInfo->mBottomPos = static_cast<f32>(list_pos);
        pInfo->mContentId = sCaplinkManager::getInstance()->getContentId();
        if (pInfo->mContentId.compare(content_id) == 0) {
            cursor_pos = mList.mListCtrl.getInfoNum();
        }
        mList.mListCtrl.addInfo(pInfo);
    }
    
    const f32 height = cGUIUtility::getSize<cGUIObjPolygon>(static_cast<cGUIObjPolygon*>(getObjectFromId(mList.mpInstAnimMask, 3))).y;
    mList.mListCtrl.setupList(height, height, 0.0f, height, cursor_pos, 0.0f, true);
    mList.mListCtrl.setMsgEventFunc(&uGUICaplinkTrophyTop::evCtrlScrl);
}

void uGUICaplinkTrophyTop::moveInput() {
    if (mFlowId != 5) {
        return;
    }
    mMain.mClose.execute();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
}

void uGUICaplinkTrophyTop::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        return;
    }
    switch (getInputEvent()) {
    case INPUTEVENT_DECIDE:
        if (uGUICaplinkTopMenu* t1 = mpOwner) {
            // workaround
            char* t2 = reinterpret_cast<char*>(&mList.mListCtrl);
            const u32 t3 = *reinterpret_cast<const u32*>(t2 + 0x26c);
            const cListInfo* t4 = static_cast<cListInfo*>(t3 < reinterpret_cast<MtTypedArray<cScrollListInfoBase>*>(t2 + 0x110)->length() ? (*reinterpret_cast<MtTypedArray<cScrollListInfoBase>*>(t2 + 0x110))[t3] : nullptr);
            if (t4 != nullptr) {
                const char* t5 = reinterpret_cast<const char*>(&t4->mContentId);
                char* t6 = reinterpret_cast<char*>(t1);
                // workaround
                t6 += 0xb9c;
                if (t6 != t5) {
                    MT_CTSTR t7 = reinterpret_cast<const char*>(t4) + (0x28 + 0x4);
                    char* t8 = t6 + 0x4;
                    const s32 t9 = static_cast<s32>(strlen(t7));
                    const u32 t10 = t9 <= 32 ? t9 : 32;
                    *reinterpret_cast<u32*>(t6) = t10;
                    if (t10 != 0) {
                        memcpy(t8, t7, t10);
                        t8[t10] = 0;
                    } else {
                        *t8 = 0;
                    }
                }
            }
        }
        setFlowId(FLOW_END);
        break;
    case INPUTEVENT_CANCEL:
        if (uGUICaplinkTopMenu* t11 = mpOwner) {
            char* t12 = reinterpret_cast<char*>(t11);
            // workaround
            t12 += 0xb9c;
            char* t13 = t12 + 0x4;
            if (t13 != static_cast<MT_CTSTR>("")) {
                *reinterpret_cast<u32*>(t12) = 0;
                *t13 = 0;
            }
        }
        setFlowId(FLOW_END);
        break;
    }
}

bool uGUICaplinkTrophyTop::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            mList.mListCtrl.setListPos(false);
            setInputEvent(66u);
            return false;
        }
    }
    return true;
}

const MtDTI& uGUICaplinkTrophyTop::getDTI() const {
    return uGUICaplinkTrophyTop::DTI;
}

const MtDTI& uGUICaplinkTrophyTop::cListItem::getDTI() const {
    return uGUICaplinkTrophyTop::cListItem::DTI;
}

const MtDTI& uGUICaplinkTrophyTop::cListInfo::getDTI() const {
    return uGUICaplinkTrophyTop::cListInfo::DTI;
}

inline uGUICaplinkTrophyTop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::MyDTI uGUICaplinkTrophyTop::DTI("uGUICaplinkTrophyTop", &::uGUIBase::DTI, 4544ul, 0u, 0u);

inline uGUICaplinkTrophyTop::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::cListInfo::MyDTI uGUICaplinkTrophyTop::cListInfo::DTI("uGUICaplinkTrophyTop::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUICaplinkTrophyTop::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyTop::cListItem::MyDTI uGUICaplinkTrophyTop::cListItem::DTI("uGUICaplinkTrophyTop::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 160ul, 0u, 0u);

