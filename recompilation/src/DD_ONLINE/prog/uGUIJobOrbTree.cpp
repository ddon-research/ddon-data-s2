// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIJobOrbTree.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cAcquirementData.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIJobSelectCommon.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIJobOrbTree::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree;
}

MtObject* uGUIJobOrbTree::cSphereInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cSphereInfo;
}

MtObject* uGUIJobOrbTree::cSphereItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cSphereItem;
}

MtObject* uGUIJobOrbTree::cLineInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cLineInfo;
}

MtObject* uGUIJobOrbTree::cLineItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobOrbTree::cLineItem;
}

uGUIJobOrbTree::uGUIJobOrbTree() : uGUIBase(0u, false), mpGUIRes(nullptr), mpSoundRes(nullptr), mpEffectRes(nullptr), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mRequestFlag(0u), mRequestJobId(0u), mNextRequestJobId(0u), mElementId(0u), mIsLoading(false), mIsGetOrb(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpTreeCtrl(nullptr), mpJobSelect(nullptr), mpSystemMsg(nullptr) {
    setEndType(ENDTYPE_EXIT);
    for (u32 i = 0; i < 10; i++) {
        mElementList[i].setAutoDelete(true);
        mQuestIdList[i].setAutoDelete(true);
    }
    setArcTag(rArchiveListArray::convTagId("uGUIJobOrbTree"), 0, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setSpUIF(sGUIExt::SPUIF_DOGMAORB);
}

uGUIJobOrbTree::~uGUIJobOrbTree() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpSoundRes != nullptr) {
        mpSoundRes->release();
        mpSoundRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEffectHandle, 4u);
    static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF = static_cast<sGUIExt*>(sGUI::getInstance())->mSpecialUIF & 0xFFFFFFFEu;
}

void uGUIJobOrbTree::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIJobOrbTree::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_DOGMAORB_20_GUI"), 129u, 1461204400l))) != nullptr) {
            if (mpSoundRes == nullptr) {
                if ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) != nullptr) {
                    if (mpEffectRes == nullptr) {
                        if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                    if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                        return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                    }
                                }
                            }
                        }
                    } else {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                }
            } else {
                if (mpEffectRes == nullptr) {
                    if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                } else {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (mpSoundRes == nullptr) {
            if ((mpSoundRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_ORB_SRQR"), 129u, 0l))) != nullptr) {
                if (mpEffectRes == nullptr) {
                    if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                                if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                    return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                                }
                            }
                        }
                    }
                } else {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            }
        } else {
            if (mpEffectRes == nullptr) {
                if ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI002_EPV"), 129u, 0l))) != nullptr) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                            if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                                return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                            }
                        }
                    }
                }
            } else {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CONSECRATE_ORB_GMD", 0u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_GMD", 1u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_ORB_GAIN_PARAM_INFO_GMD", 2u)) {
                            return loadGMDarc(getArcTag(0u), "RES_ID_ABILITY_INFO_GMD", 3u);
                        }
                    }
                }
            }
        }
    }
    return false;
}

void uGUIJobOrbTree::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setChatAlpha(1.0f);
    if (mpJobSelect != nullptr) {
        mpJobSelect->kill();
        mpJobSelect = nullptr;
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEffectHandle, 4u);
    if (mIsGetOrb) {
        sQuestManagerExt::getInstance()->notifyDogmaOrb();
    }
    this->uGUIBase::kill();
}

void uGUIJobOrbTree::move() {
    this->uGUIBase::move();
}

void uGUIJobOrbTree::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpJobSelect);
    nDDOUtility::updateUnitPtr(&mpSystemMsg);
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEffectHandle);
}

void uGUIJobOrbTree::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

__attribute__((weak)) void uGUIJobOrbTree::setup() {
    DDON_STUB("uGUIJobOrbTree::setup")
    /* stub */
}

__attribute__((weak)) void uGUIJobOrbTree::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIJobOrbTree::setupListItem")
    /* stub */
}

void uGUIJobOrbTree::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    switch (pItemBase->mItemType) {
    case ITEM_TYPE_SPHERE:
        {
            cSphereItem* pItem = static_cast<cSphereItem*>(pItemBase);
            setObjectMessage(pItem->mpObjMsgOrbNum, "", 0, false);
            pItem->mQuestIcon.setVisible(false);
            cGUIUtility::setVisible(pItem->mpObjNullFocus, false);
            cGUIUtility::setVisible(pItem->mpInstBase, false);
            setInstanceExecuteTree(pItem->mpInstBase, false);
        }
        break;
    case ITEM_TYPE_LINE:
        {
            cLineItem* pItem = static_cast<cLineItem*>(pItemBase);
            for (u32 i = 0; i < cLineItem::vertical_num; ++i) {
                pItem->mUp[i].hide();
                pItem->mDown[i].hide();
            }
            for (u32 i = 0; i < cLineItem::horizon_num; ++i) {
                pItem->mLeft[i].hide();
                pItem->mRight[i].hide();
            }
            cGUIUtility::setVisible(pItem->mpInstBase, false);
            setInstanceExecuteTree(pItem->mpInstBase, false);
        }
        break;
    default:
        break;
    }
}

u32 uGUIJobOrbTree::evCtrlDecide(cControl::Message* msg) {
    setInputEvent(0u);
    if (mList.mListCtrl.isVisiblePos()) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                if (pInfo->mpData != nullptr) {
                    if (pInfo->mpData->m_bIsReleased) {
                        sGUI* t0 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 9u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        setInputEvent(2u);
                        return 0;
                    } else {
                        if (pInfo->mIsConnect) {
                            if (pInfo->mIsEnoughOrb) {
                                if (pInfo->mIsQuestClear) {
                                    setInputEvent(66u);
                                    return 1;
                                } else {
                                    sGUI* t3 = sGUI::getInstance();
                                    static_cast<sGUIExt*>(t3)->requestAnnounce(static_cast<sGUIExt*>(t3)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 28u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                    setInputEvent(2u);
                                    return 0;
                                }
                            } else {
                                sGUI* t2 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 15u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                setInputEvent(2u);
                                return 0;
                            }
                        } else {
                            sGUI* t1 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 27u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            setInputEvent(2u);
                            return 0;
                        }
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 3u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        setInputEvent(68u);
        return 1;
    }
}

u32 uGUIJobOrbTree::evCtrlCancel(cControl::Message* msg) {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 5u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
    setInputEvent(67u);
    return 0;
}

u32 uGUIJobOrbTree::evCtrlAdjustCursor(cControl::Message* msg) {
    setInputEvent(uGUIBase::INPUTEVENT_NONE);
    if (msg == nullptr) {
        return 0;
    }
    cSphereInfo* pCurrent = getCurrentInfo();
    if (pCurrent == nullptr) {
        return 0;
    }
    if (pCurrent->mIsVisible) {
        u32 index = mList.mListCtrl.getListPos();
        const u32 old_index = index;
        switch (msg->reason) {
        case nGUIExt::TRG_LEFT: {
            u32 temp_dist = 0;
            MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
            for (u32 i = 0; i < list.length(); i++) {
                cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
                if (pInfo == nullptr || pInfo == pCurrent) {
                    continue;
                }
                if (pInfo->mPosY == pCurrent->mPosY && pInfo->mPosX < pCurrent->mPosX) {
                    const u32 dist = pCurrent->mPosX - pInfo->mPosX;
                    if (temp_dist == 0 || dist < temp_dist) {
                        index = pInfo->mIndex;
                        temp_dist = dist;
                    }
                }
            }
            if (index == old_index) {
                bool found = false;
                for (u32 i = 0; i < pCurrent->mPrev.length() && !found; i++) {
                    cSphereInfo* pPrev = pCurrent->mPrev[i];
                    for (u32 j = 0; j < pPrev->mNext.length(); j++) {
                        if (pPrev->mNext[j] == pCurrent && j > 0) {
                            index = pPrev->mNext[j - 1]->mIndex;
                            found = true;
                            break;
                        }
                    }
                }
                if (!found) {
                    for (u32 i = 0; i < pCurrent->mNext.length() && !found; i++) {
                        cSphereInfo* pNext = pCurrent->mNext[i];
                        for (u32 j = 0; j < pNext->mPrev.length(); j++) {
                            if (pNext->mPrev[j] == pCurrent && j > 0) {
                                index = pNext->mPrev[j - 1]->mIndex;
                                found = true;
                                break;
                            }
                        }
                    }
                }
                if (!found) {
                    return 0;
                }
            }
            break;
        }
        case nGUIExt::TRG_RIGHT: {
            u32 temp_dist = 0;
            MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
            for (u32 i = 0; i < list.length(); i++) {
                cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
                if (pInfo == nullptr || pInfo == pCurrent) {
                    continue;
                }
                if (pInfo->mPosY == pCurrent->mPosY && pInfo->mPosX > pCurrent->mPosX) {
                    const u32 dist = pInfo->mPosX - pCurrent->mPosX;
                    if (temp_dist == 0 || dist < temp_dist) {
                        index = pInfo->mIndex;
                        temp_dist = dist;
                    }
                }
            }
            if (index == old_index) {
                bool found = false;
                for (u32 i = 0; i < pCurrent->mPrev.length() && !found; i++) {
                    cSphereInfo* pPrev = pCurrent->mPrev[i];
                    for (u32 j = 0; j < pPrev->mNext.length(); j++) {
                        if (pPrev->mNext[j] == pCurrent && j + 1 < pPrev->mNext.length()) {
                            index = pPrev->mNext[j + 1]->mIndex;
                            found = true;
                            break;
                        }
                    }
                }
                if (!found) {
                    for (u32 i = 0; i < pCurrent->mNext.length() && !found; i++) {
                        cSphereInfo* pNext = pCurrent->mNext[i];
                        for (u32 j = 0; j < pNext->mPrev.length(); j++) {
                            if (pNext->mPrev[j] == pCurrent && j + 1 < pNext->mPrev.length()) {
                                index = pNext->mPrev[j + 1]->mIndex;
                                found = true;
                                break;
                            }
                        }
                    }
                }
                if (!found) {
                    return 0;
                }
            }
            break;
        }
        case nGUIExt::TRG_UP: {
            bool found = false;
            for (u32 i = 0; i < pCurrent->mNext.length(); i++) {
                cSphereInfo* pNext = pCurrent->mNext[i];
                if (pNext->mPosX == pCurrent->mPosX) {
                    index = pNext->mIndex;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (pCurrent->mNext.length() > 0) {
                    index = pCurrent->mNext[0]->mIndex;
                } else {
                    u32 temp_dist = 0;
                    MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
                    for (u32 i = 0; i < list.length(); i++) {
                        cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
                        if (pInfo == nullptr || pInfo == pCurrent) {
                            continue;
                        }
                        if (pInfo->mPosX == pCurrent->mPosX && pInfo->mPosY < pCurrent->mPosY) {
                            const u32 dist = pCurrent->mPosY - pInfo->mPosY;
                            if (temp_dist == 0 || dist < temp_dist) {
                                index = pInfo->mIndex;
                                temp_dist = dist;
                            }
                        }
                    }
                }
            }
            break;
        }
        case nGUIExt::TRG_DOWN: {
            bool found = false;
            for (u32 i = 0; i < pCurrent->mPrev.length(); i++) {
                cSphereInfo* pPrev = pCurrent->mPrev[i];
                if (pPrev->mPosX == pCurrent->mPosX) {
                    index = pPrev->mIndex;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (pCurrent->mPrev.length() > 0) {
                    index = pCurrent->mPrev[0]->mIndex;
                } else {
                    u32 temp_dist = 0;
                    MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
                    for (u32 i = 0; i < list.length(); i++) {
                        cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
                        if (pInfo == nullptr || pInfo == pCurrent) {
                            continue;
                        }
                        if (pInfo->mPosX == pCurrent->mPosX && pInfo->mPosY > pCurrent->mPosY) {
                            const u32 dist = pInfo->mPosY - pCurrent->mPosY;
                            if (temp_dist == 0 || dist < temp_dist) {
                                index = pInfo->mIndex;
                                temp_dist = dist;
                            }
                        }
                    }
                }
            }
            break;
        }
        default:
            return 0;
        }
        if (index == old_index) {
            return 0;
        }
        mList.mListCtrl.setListPos(index, false);
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 3, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    return 0;
}

u32 uGUIJobOrbTree::evCtrlWarpCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (!mList.mListCtrl.isVisiblePos()) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 3u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
        setInputEvent(69u);
    }
    return 0;
}

void uGUIJobOrbTree::initJob(u32 job_id) {
    mJob.mJobId = job_id;
    cGUIObjMessage* t0 = mJob.mpObjMsgName;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), 0u, false);
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        cGUIObjMessage* t1 = mJob.mpObjMsgLvUnit;
        setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21u), 0u, false);
        const u32 job_lv = pPlInfo->getLevelJob(static_cast<unsigned char>(job_id));
        if (static_cast<unsigned short>(job_lv) != 0) {
            mTempStr.format("%d", static_cast<unsigned short>(job_lv));
            setObjectMessage(static_cast<cGUIObject*>(mJob.mpObjMsgLv), &mTempStr.mStr[0], 0u, false);
            mJob.mIcon.set(job_id);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
            setupPercent();
        } else {
            cGUIObjMessage* t3 = mJob.mpObjMsgLv;
            setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41u), 0u, false);
            mJob.mIcon.set(job_id);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
            setupPercent();
        }
    } else {
        mJob.mIcon.set(job_id);
        static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
        setupPercent();
    }
}

void uGUIJobOrbTree::hideExplain() {
    if (mExp.mpInstAnimOrb != nullptr) {
        mExp.mpInstAnimOrb->setVisible(false);
    }
    if (mExp.mpInstAnimExp != nullptr) {
        mExp.mpInstAnimExp->setVisible(false);
    }
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgOrb), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgExplain), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgTotalLevel00), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mExp.mpObjMsgTotalLevel01), "", 0u, false);
    mExp.mDispElementId = 0;
}

void uGUIJobOrbTree::updateMove() {
    const f32 scroll_dist = 120.0f;
    switch (mFlowId) {
    case FLOW_JOB_LIST:
        updateJobList();
        if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_RSTICK_UP, 0)) {
            mList.mListCtrl.setSliderPos(mList.mListCtrl.getSliderPos() - scroll_dist, false);
        } else if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_RSTICK_DOWN, 0)) {
            mList.mListCtrl.setSliderPos(mList.mListCtrl.getSliderPos() + scroll_dist, false);
        }
        break;
    case FLOW_SELECT_WAIT: {
        const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mJob.mJobId));
        if (mElementList[job_index].length() && isCompleteLoadQuestArchive(mJob.mJobId)) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJob.mJobId)) {
                setupTree();
                adjustTreeCursor();
                setFlowId(FLOW_SELECT);
            }
        }
        break;
    }
    case FLOW_SELECT: {
        if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_RSTICK_UP, 0)) {
            mList.mListCtrl.setSliderPos(mList.mListCtrl.getSliderPos() - scroll_dist, false);
        } else if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_RSTICK_DOWN, 0)) {
            mList.mListCtrl.setSliderPos(mList.mListCtrl.getSliderPos() + scroll_dist, false);
        }
        cControl* pCtrl = mList.mListCtrl.getCtrl();
        if (pCtrl && pCtrl->isMouseOver()) {
            setupExplain(getInfo(pCtrl->getMouseOverPos()));
        } else {
            setupExplain();
        }
        break;
    }
    case FLOW_CONFIRM:
        updateConfirm();
        break;
    case FLOW_GET_ANIMATION:
        updateGetAnimation();
        break;
    }
    mList.mListCtrl.update(getDeltaTime());
    mJob.mIcon.update();
}

void uGUIJobOrbTree::updateExit() {
    end();
}

void uGUIJobOrbTree::updateJobList() {
    if (mpJobSelect == nullptr) {
        setFlowId(7);
        return;
    }
    const u32 job_id = mpJobSelect->getJobId();
    if (job_id != mJob.mJobId) {
        initJob(job_id);
        loadQuestArchive(job_id);
        requestGetJobOrbTreeElementListEx(job_id);
    }
    if (mIsLoading && isCompleteLoadQuestArchive(job_id)) {
        setupTree();
        adjustTreeCursor();
    }
    if (mpJobSelect->getResult() == RESULT_EXIT) {
        const bool isDecide = mpJobSelect->isDecide();
        if (mpJobSelect != nullptr) {
            mpJobSelect->exitGUI();
        }
        mpJobSelect = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        if (isDecide) {
            setFlowId(3);
        } else {
            setFlowId(7);
        }
    }
}

void uGUIJobOrbTree::setupTree() {
    mList.mListCtrl.clearInfo();
    mList.mListCtrl.clear();
    const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mJob.mJobId));
    const MtTypedArray<CDataJobOrbDevoteElement>& element_list = mElementList[job_index];
    if (element_list.length() == 0) {
        return;
    }
    const bool isInit = mList.mSetupJobId != mJob.mJobId;
    mList.mSetupJobId = mJob.mJobId;
    if (isInit) {
        nGUI::FLOW* pFlow = getPlayingFlow();
        if (pFlow != nullptr && pFlow->id != 26) {
            setPlayingFlow(getFlow(27), true);
            play(0.0f);
        }
    }
    const s32 offset = mVar.mParam_ofst_list_y;
    u32 top = 0;
    u32 bottom = 10;
    u32 select = isInit ? 0 : mList.mListCtrl.getListPos();
    u32 select_pos_x = 0xffffffff;
    u32 select_pos_y = 0xffffffff;
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        for (u32 i = 0; i < element_list.length(); i++) {
            const CDataJobOrbDevoteElement* pList = element_list[i];
            if (pList != nullptr) {
                const u32 pos = pList->m_unPosY;
                if (top < pos) {
                    top = pos;
                }
                if (bottom > pos) {
                    bottom = pos;
                }
                if (isInit && !pList->m_bIsReleased) {
                    if (pos < select_pos_y || (pos == select_pos_y && pList->m_unPosX < select_pos_x)) {
                        select_pos_y = pos;
                        select_pos_x = pList->m_unPosX;
                        select = i;
                    }
                }
            }
        }
        for (u32 i = 0; i < element_list.length(); i++) {
            const CDataJobOrbDevoteElement* pList = element_list[i];
            if (pList != nullptr) {
                cSphereInfo* pInfo = new (16u) cSphereInfo;
                pInfo->mpData = pList;
                pInfo->mIndex = mList.mListCtrl.getInfoNum();
                pInfo->mPosX = pList->m_unPosX - 1;
                pInfo->mPosY = top - pList->m_unPosY;
                pInfo->mTopPos = static_cast<f32>(pInfo->mPosY * offset);
                pInfo->mBottomPos = pInfo->mTopPos + static_cast<f32>(offset);
                mList.mListCtrl.addInfo(pInfo);
            }
        }
        const u32 line_num = top - bottom;
        for (u32 i = 0; i < line_num; i++) {
            cLineInfo* pInfo = new (16u) cLineInfo;
            pInfo->mTopPos = static_cast<f32>(i * offset + offset / 2);
            pInfo->mBottomPos = pInfo->mTopPos + static_cast<f32>(offset);
            mList.mListCtrl.addVisualInfo(pInfo);
        }
    }
    MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.getListInfo();
    for (u32 i = 0; i < list.length(); i++) {
        cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
        if (pInfo != nullptr && pInfo->mpData != nullptr) {
            const MtTypedArray<CDataCommonU32>& prev_list = pInfo->mpData->m_RequireElementIDList;
            for (u32 j = 0; j < prev_list.length(); j++) {
                const CDataCommonU32* pPrev = prev_list[j];
                if (pPrev != nullptr) {
                    cSphereInfo* pPrevInfo = getInfoFromElementId(pPrev->m_unvalue);
                    if (pPrevInfo != nullptr) {
                        pPrevInfo->mNext.add(pInfo);
                        pInfo->mPrev.add(pPrevInfo);
                    }
                }
            }
        }
    }
    struct stSort {
        static bool sort(const cSphereInfo* pA, const cSphereInfo* pB, u32 param) {
            return pA->mPosX > pB->mPosX;
        }
    };
    for (u32 i = 0; i < list.length(); i++) {
        cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
        if (pInfo != nullptr) {
            pInfo->mNext.sort(stSort::sort, 0);
            pInfo->mPrev.sort(stSort::sort, 0);
        }
    }
    const f32 screen_size = mList.mpObjPolyMask != nullptr ? mList.mpObjPolyMask->getSize().y : 425.0f;
    const f32 default_scroll_range = screen_size - static_cast<f32>(offset);
    mList.mListCtrl.setNullDefaultPos(-default_scroll_range);
    mList.mListCtrl.setupList(static_cast<f32>(mVar.mParam_scrbar), screen_size, 0.0f, screen_size, select, 0.0f, true);
    mList.mListCtrl.setMsgEventFunc(&uGUIJobOrbTree::evCtrlScrl);
    mList.mListCtrl.setEnableKey(false);
    if (mpTreeCtrl != nullptr) {
        mpTreeCtrl->resetItemNum(mList.mListCtrl.getInfoNum(), nullptr, 0);
    }
    checkEnable();
    setupLine();
}

void uGUIJobOrbTree::adjustTreeCursor() {
    for (u32 i = 0; i < stList::sphere_num; ++i) {
        cGUIUtility::setVisible(mList.mSphere[i].mpObjNullFocus, false);
    }
    mList.mListCtrl.setListPos(false);
    cSphereInfo* pInfo = getCurrentInfo();
    if (pInfo != nullptr) {
        cGUIUtility::setPosX(mList.mpInstNullFocus, static_cast<f32>(pInfo->mPosX * mVar.mParam_ofst_list_x));
        cGUIUtility::setPosY(mList.mpInstNullFocus, static_cast<f32>(pInfo->mPosY * mVar.mParam_ofst_list_y));
        if (pInfo->mpItem != nullptr) {
            cGUIUtility::setVisible(static_cast<cSphereItem*>(pInfo->mpItem)->mpObjNullFocus, true);
        }
        setupExplain(pInfo);
    }
}

void uGUIJobOrbTree::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpTreeCtrl != nullptr) {
        mpTreeCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    mList.mListCtrl.setAutoDispPointer(false);
    switch (mFlowId) {
    case FLOW_JOB_LIST:
        setupJobList();
        break;
    case FLOW_SELECT:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpTreeCtrl != nullptr) {
            mpTreeCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setAutoDispPointer(true);
        break;
    case FLOW_CONFIRM:
        setupConfirm();
        break;
    case FLOW_GET_ANIMATION:
        setupGetAnimation();
        break;
    case FLOW_END:
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 35, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
        setNextFunc(&uGUIJobOrbTree::updateExit);
        break;
    default:
        break;
    }
}

void uGUIJobOrbTree::setupExplain(uGUIJobOrbTree::cSphereInfo* pInfo) {
    if (pInfo == nullptr) {
        return;
    }
    const CJobOrbDevoteElement* pData = pInfo->mpData;
    if (pData == nullptr || pData->m_unElementID == mExp.mDispElementId) {
        return;
    }
    mTempStr.format("%d", pData->m_unRequireOrb);
    setObjectMessage(mExp.mpObjMsgOrb, mTempStr.ptr(), 0, false);
    if (pData->m_ucOrbRewardType == 19 || pData->m_ucOrbRewardType == 26) {
        setObjectMessage(mExp.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID), 0, false);
        setObjectMessage(mExp.mpObjMsgExplain, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityExplain(getGMD(3), pData->m_unParamID), 0, false);
    } else if (pData->m_ucOrbRewardType == 27) {
        setObjectMessage(mExp.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJob.mJobId, pData->m_unParamID), 0, false);
        const cAcquirement::cCustomSkillData* pSkillData = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJob.mJobId);
        if (pSkillData != nullptr) {
            setObjectMessage(mExp.mpObjMsgExplain, pSkillData->getInfoMsg(pData->m_unParamID, pData->m_unParamValue), 0, false);
        }
    } else {
        const u32 msg_index = pData->m_ucOrbRewardType - 1;
        if (pData->m_unParamValue != 0) {
            setMsgAnalyzerWork(0, getGMDMsg(msg_index, 1));
            setMsgAnalyzerWork(1, pData->m_unParamValue);
            setObjectMessage(mExp.mpObjMsgName, getGMDMsg(22, 0), 0, false);
        } else {
            setObjectMessage(mExp.mpObjMsgName, getGMDMsg(msg_index, 1), 0, false);
        }
        setMsgAnalyzerWork(0, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(mJob.mJobId));
        setObjectMessage(mExp.mpObjMsgExplain, getGMDMsg(msg_index, 2), 0, false);
    }
    setObjectMessage(mExp.mpObjMsgTotalLevel00, "", 0, false);
    setObjectMessage(mExp.mpObjMsgTotalLevel01, "", 0, false);
    if (pData->m_RequireQuestList.length() > 0) {
        const CDataCommonU32* pQuestId = pData->m_RequireQuestList[0];
        if (pQuestId != nullptr) {
            setObjectMessage(mExp.mpObjMsgTotalLevel00, getGMDMsg(29, 0), 0, false);
            setObjectMessage(mExp.mpObjMsgTotalLevel01, sQuestManagerExt::getInstance()->getQuestName(nQuest::QUEST_ID(pQuestId->m_unvalue)), 0, false);
        }
    }
    mExp.mDispElementId = pData->m_unElementID;
    cGUIUtility::setVisible(mExp.mpInstAnimOrb, true);
    cGUIUtility::setVisible(mExp.mpInstAnimExp, true);
}

void uGUIJobOrbTree::updateConfirm() {
    bool isRequest = false;
    if (mpSystemMsg) {
        if (mpSystemMsg->getResult() != RESULT_EXIT) {
            return;
        }
        if (mpSystemMsg->getChoicePos(-1) == 0) {
            cSphereInfo* pInfo = getCurrentInfo();
            if (pInfo && pInfo->mpData) {
                mElementId = pInfo->mpData->m_unElementID;
                setRequest(REQ_FLAG_RELEASE_JOB_ORB_TREE_ELEMENT);
                requestServer(FLOW_GET_ANIMATION);
                isRequest = true;
            }
        }
        if (mpSystemMsg) {
            mpSystemMsg->exitGUI();
        }
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    }
    if (!isRequest) {
        setFlowId(FLOW_SELECT);
    }
}

void uGUIJobOrbTree::setupJobList() {
    if (mpJobSelect) {
        mpJobSelect->exitGUI();
    }
    mpJobSelect = nullptr;
    mpJobSelect = new (16u) uGUIJobSelectCommon();
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo) {
        const u32 list_num = cGUIUtility::GetJobParamNum();
        for (u32 i = 0; i < list_num; i++) {
            const nGUIExt::JobParam* pParam = cGUIUtility::GetJobParam(i);
            if (pParam) {
                const u32 job_id = pParam->mJobId;
                const CJobOrbTreeStatus* pJobInfo = static_cast<sGUIExt*>(sGUI::getInstance())->getJobOrbTreeInfo(job_id);
                if (pJobInfo) {
                    uGUIJobSelectCommon::cListInfo* pInfo = new (16u) uGUIJobSelectCommon::cListInfo();
                    if (pInfo) {
                        const u32 lv = pPlInfo->getLevelJob(job_id);
                        pInfo->mJobId = job_id;
                        pInfo->mLv = isReleasedJob(job_id) ? lv : 0;
                        pInfo->mValue = static_cast<u32>(pJobInfo->m_fRate * 100.0f);
                        pInfo->mIsEnable = pJobInfo->m_bIsReleased;
                        mpJobSelect->addListInfo(pInfo);
                    }
                }
            }
        }
    }
    mpJobSelect->setMode();
    mpJobSelect->setJobId(mJob.mJobId);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpJobSelect, getUnitGroup());
    mpJobSelect->setBasePointerPriority(getNextBasePointerPriority(), 0);
    initJob(mJob.mJobId);
}

void uGUIJobOrbTree::setupConfirm() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                const CJobOrbDevoteElement* pData = pInfo->mpData;
                if (pData != nullptr) {
                    t0->mMsgAnalyzeAutoClear = false;
                    if (pData->m_ucOrbRewardType != 19) {
                        if (pData->m_ucOrbRewardType == 27) {
                            t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJob.mJobId, pData->m_unParamID));
                            mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                            uGUISystemMsg* t1 = mpSystemMsg;
                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                            uGUISystemMsg* t2 = mpSystemMsg;
                            t2->mMode = 2;
                            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            uGUISystemMsg* t3 = mpSystemMsg;
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpSystemMsg->setDefaultChoicePos(1, -1);
                            mpSystemMsg->setCancelChoicePos(1, -1);
                            sUnit* t4 = sUnit::getInstance();
                            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                        } else {
                            if (pData->m_ucOrbRewardType == 26) {
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                                mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                uGUISystemMsg* t1 = mpSystemMsg;
                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                uGUISystemMsg* t2 = mpSystemMsg;
                                t2->mMode = 2;
                                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                uGUISystemMsg* t3 = mpSystemMsg;
                                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpSystemMsg->setDefaultChoicePos(1, -1);
                                mpSystemMsg->setCancelChoicePos(1, -1);
                                sUnit* t4 = sUnit::getInstance();
                                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                            } else {
                                const u32 t5 = pData->m_unParamValue;
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(pData->m_ucOrbRewardType - 1)));
                                if (t5 != 0) {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unParamValue));
                                    mpSystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t6 = mpSystemMsg;
                                    t6->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                } else {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t1 = mpSystemMsg;
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                }
                            }
                        }
                    } else {
                        t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                        mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                        uGUISystemMsg* t1 = mpSystemMsg;
                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                        uGUISystemMsg* t2 = mpSystemMsg;
                        t2->mMode = 2;
                        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t3 = mpSystemMsg;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpSystemMsg->setDefaultChoicePos(1, -1);
                        mpSystemMsg->setCancelChoicePos(1, -1);
                        sUnit* t4 = sUnit::getInstance();
                        t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                    }
                } else {
                    t0->mMode = 2;
                    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t3 = mpSystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpSystemMsg->setDefaultChoicePos(1, -1);
                    mpSystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t4 = sUnit::getInstance();
                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                }
            } else {
                t0->mMode = 2;
                t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t3 = mpSystemMsg;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpSystemMsg->setDefaultChoicePos(1, -1);
                mpSystemMsg->setCancelChoicePos(1, -1);
                sUnit* t4 = sUnit::getInstance();
                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            }
        } else {
            t0->mMode = 2;
            t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpSystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setDefaultChoicePos(1, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
        }
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cSphereInfo* pInfo = static_cast<cSphereInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                const CJobOrbDevoteElement* pData = pInfo->mpData;
                if (pData != nullptr) {
                    t0->mMsgAnalyzeAutoClear = false;
                    if (pData->m_ucOrbRewardType != 19) {
                        if (pData->m_ucOrbRewardType == 27) {
                            t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJob.mJobId, pData->m_unParamID));
                            mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                            uGUISystemMsg* t1 = mpSystemMsg;
                            t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                            uGUISystemMsg* t2 = mpSystemMsg;
                            t2->mMode = 2;
                            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            uGUISystemMsg* t3 = mpSystemMsg;
                            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                            mpSystemMsg->setDefaultChoicePos(1, -1);
                            mpSystemMsg->setCancelChoicePos(1, -1);
                            sUnit* t4 = sUnit::getInstance();
                            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                        } else {
                            if (pData->m_ucOrbRewardType == 26) {
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                                mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                uGUISystemMsg* t1 = mpSystemMsg;
                                t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                uGUISystemMsg* t2 = mpSystemMsg;
                                t2->mMode = 2;
                                t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                uGUISystemMsg* t3 = mpSystemMsg;
                                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                mpSystemMsg->setDefaultChoicePos(1, -1);
                                mpSystemMsg->setCancelChoicePos(1, -1);
                                sUnit* t4 = sUnit::getInstance();
                                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                            } else {
                                const u32 t5 = pData->m_unParamValue;
                                t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(pData->m_ucOrbRewardType - 1)));
                                if (t5 != 0) {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unParamValue));
                                    mpSystemMsg->setMsgAnalyzerWork(2u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t6 = mpSystemMsg;
                                    t6->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 1u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                } else {
                                    mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                                    uGUISystemMsg* t1 = mpSystemMsg;
                                    t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                                    uGUISystemMsg* t2 = mpSystemMsg;
                                    t2->mMode = 2;
                                    t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    uGUISystemMsg* t3 = mpSystemMsg;
                                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                                    mpSystemMsg->setDefaultChoicePos(1, -1);
                                    mpSystemMsg->setCancelChoicePos(1, -1);
                                    sUnit* t4 = sUnit::getInstance();
                                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                                }
                            }
                        }
                    } else {
                        t0->setMsgAnalyzerWork(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pData->m_unParamID));
                        mpSystemMsg->setMsgAnalyzerWork(1u, static_cast<s32>(pData->m_unRequireOrb));
                        uGUISystemMsg* t1 = mpSystemMsg;
                        t1->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 2u), -1);
                        uGUISystemMsg* t2 = mpSystemMsg;
                        t2->mMode = 2;
                        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        uGUISystemMsg* t3 = mpSystemMsg;
                        t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                        mpSystemMsg->setDefaultChoicePos(1, -1);
                        mpSystemMsg->setCancelChoicePos(1, -1);
                        sUnit* t4 = sUnit::getInstance();
                        t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                    }
                } else {
                    t0->mMode = 2;
                    t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    uGUISystemMsg* t3 = mpSystemMsg;
                    t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                    mpSystemMsg->setDefaultChoicePos(1, -1);
                    mpSystemMsg->setCancelChoicePos(1, -1);
                    sUnit* t4 = sUnit::getInstance();
                    t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
                }
            } else {
                t0->mMode = 2;
                t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
                uGUISystemMsg* t3 = mpSystemMsg;
                t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
                mpSystemMsg->setDefaultChoicePos(1, -1);
                mpSystemMsg->setCancelChoicePos(1, -1);
                sUnit* t4 = sUnit::getInstance();
                t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
            }
        } else {
            t0->mMode = 2;
            t0->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t3 = mpSystemMsg;
            t3->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpSystemMsg->setDefaultChoicePos(1, -1);
            mpSystemMsg->setCancelChoicePos(1, -1);
            sUnit* t4 = sUnit::getInstance();
            t4->addBottom(static_cast<MOVE_LINE>(t4->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
        }
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIJobOrbTree::setupGetAnimation() {
    setupHaveOrb();
    checkEnable();
    mList.mListCtrl.setupAllItem();
    setupLine();
    setupPercent();
    cGUIUtility::setSequenceId(mList.mpInstAnimFocus, 1000046, true);
    bool isGetAll = true;
    const MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
    for (u32 i = 0; i < list.length(); i++) {
        const cSphereInfo* pInfo = static_cast<const cSphereInfo*>(list[i]);
        if (pInfo != nullptr && pInfo->mpData != nullptr) {
            if (!pInfo->mpData->m_bIsReleased) {
                isGetAll = false;
                break;
            }
        }
    }
    if (isGetAll) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 21, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    } else {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSoundRes, 11, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    }
}

void uGUIJobOrbTree::moveInput() {
    if (mFlowId != 4) {
        return;
    }
    mList.mListCtrl.executeCtrl();
    if (mpTreeCtrl != nullptr) {
        mpTreeCtrl->execute();
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl == nullptr) {
        return;
    }
    mpCancelCtrl->execute();
}

void uGUIJobOrbTree::moveEvent() {
    if (!mList.mListCtrl.moveEvent()) {
        switch (getInputEvent() - 66u) {
            case 0:
            {
                setFlowId(5u);
                return;
            }
            case 1:
            {
                if (mFlowId == 4) {
                    setFlowId(2u);
                    return;
                }
                break;
            }
            case 2:
            {
                adjustTreeCursor();
                return;
            }
            case 3:
            {
                u32 v0_0 = mList.mListCtrl.mInfoArray.mLength;
                if (v0_0 != 0) {
                    MtObject* * v0_1 = mList.mListCtrl.mInfoArray.mpArray;
                    for (unsigned int i0_3 = 0;;) {
                        if (v0_1[i0_3] != nullptr) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_1[i0_3]) + 33)) != 0) {
                                mList.mListCtrl.setListPos(i0_3, false);
                                adjustTreeCursor();
                                return;
                            }
                        }
                        if ((i0_3 + 1u) < v0_0) {
                            i0_3 = i0_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        adjustTreeCursor();
        return;
    }
}

bool uGUIJobOrbTree::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_LCLICK) {
            adjustTreeCursor();
            evCtrlDecide(static_cast<cControl::Message*>(nullptr));
            return false;
        }
    }
    return true;
}

void uGUIJobOrbTree::setupPercent() {
    const CJobOrbTreeStatus* pJobInfo = static_cast<sGUIExt*>(sGUI::getInstance())->getJobOrbTreeInfo(mJob.mJobId);
    if (pJobInfo != nullptr) {
        mTempStr.format("%d", static_cast<s64>(pJobInfo->m_fRate * 100.0f));
        mTempStr += static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 0x68);
        setObjectMessage(mJob.mpObjMsgRate, mTempStr, 0, false);
    }
}

void uGUIJobOrbTree::checkEnable() {
    const u32 have_orb = sItemManager::getInstance()->getDogma();
    MtTypedArray<uGUIBase::cScrollListInfoBase>& list = mList.mListCtrl.mInfoArray;
    for (u32 i = 0; i < list.length(); i++) {
        cSphereInfo* pInfo = static_cast<cSphereInfo*>(list[i]);
        if (pInfo == nullptr || pInfo->mpData == nullptr) {
            continue;
        }
        const CJobOrbDevoteElement* pData = pInfo->mpData;
        pInfo->mIsConnect = isConnect(pInfo->mPrev);
        pInfo->mIsEnoughOrb = have_orb >= pData->m_unRequireOrb;
        pInfo->mIsQuestClear = true;
        for (u32 j = 0; j < pData->m_RequireQuestList.length(); j++) {
            const CDataCommonU32* pQuestId = pData->m_RequireQuestList[j];
            if (pQuestId != nullptr && !sQuestManagerExt::getInstance()->isClearedQuest(nQuest::QUEST_ID(pQuestId->m_unvalue))) {
                pInfo->mIsQuestClear = false;
                break;
            }
        }
    }
}

void uGUIJobOrbTree::setupLine() {
    MtTypedArray<uGUIBase::cScrollListInfoBase>& sphere_list = mList.mListCtrl.getListInfo();
    MtTypedArray<uGUIBase::cScrollListInfoBase>& line_list = mList.mListCtrl.getListVisualInfo();
    for (u32 i = 0; i < sphere_list.length(); i++) {
        cSphereInfo* pInfo = static_cast<cSphereInfo*>(sphere_list[i]);
        if (pInfo == nullptr) { continue; }
        if (pInfo->mPosY >= line_list.length() || pInfo->mPosX >= stList::x_max) { continue; }
        cLineInfo* pLine = static_cast<cLineInfo*>(line_list[pInfo->mPosY]);
        if (pLine == nullptr) { continue; }
        pLine->mUp[pInfo->mPosX].set(true, pInfo->mIsConnect);
        for (u32 j = 0; j < pInfo->mPrev.length(); j++) {
            cSphereInfo* pPrevInfo = pInfo->mPrev[j];
            if (pPrevInfo == nullptr || pPrevInfo->mPosX >= stList::x_max) { continue; }
            const bool isActive = pPrevInfo->mpData != nullptr && pPrevInfo->mpData->m_bIsReleased;
            const s32 offset_x = pPrevInfo->mPosX - pInfo->mPosX;
            const s32 offset_y = pPrevInfo->mPosY - pInfo->mPosY;
            const u32 dist_x = offset_x < 0 ? -offset_x : offset_x;
            const u32 dist_y = offset_y < 0 ? -offset_y : offset_y;
            u8 offset_x_index = pPrevInfo->mPosX;
            if (offset_x > 0) {
                for (u32 l = 0; l < dist_x; l++) {
                    const u32 index = pInfo->mPosX + l;
                    if (index < cLineInfo::horizon_num) { pLine->mLeft[index].set(true, isActive); }
                }
            } else if (offset_x < 0) {
                offset_x_index = pInfo->mPosX;
                for (u32 l = 0; l < dist_x; l++) {
                    const u32 index = pPrevInfo->mPosX + l;
                    if (index < cLineInfo::horizon_num) { pLine->mRight[index].set(true, isActive); }
                    offset_x_index = pPrevInfo->mPosX;
                }
            }
            pLine->mDown[offset_x_index].set(true, isActive);
            for (u32 l = 1; l < dist_y; l++) {
                const u32 index = pInfo->mPosY + l;
                if (index < line_list.length()) {
                    cLineInfo* pPrevLine = static_cast<cLineInfo*>(line_list[index]);
                    if (pPrevLine != nullptr) {
                        pPrevLine->mUp[offset_x_index].set(true, isActive);
                        pPrevLine->mDown[offset_x_index].set(true, isActive);
                    }
                }
            }
        }
    }
    mList.mListCtrl.setupAllItem();
}

void uGUIJobOrbTree::requestNotice() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            const CJobOrbDevoteElement* pData = reinterpret_cast<const CDataJobOrbDevoteElement*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40));
            if (pData != nullptr) {
                const u8 t0 = pData->m_ucOrbRewardType;
                if (t0 != 19) {
                    if (t0 == 27) {
                        MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                        sGUI* t2 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t2)->requestAnnounce(t1, 0u, static_cast<sGUIExt*>(t2)->getCustomSkillName(mJob.mJobId, pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                    } else {
                        if (t0 == 26) {
                            MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                            sGUI* t4 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t4)->requestAnnounce(t3, 0u, static_cast<sGUIExt*>(t4)->getAbilityName(pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                        } else {
                            if (pData->m_unParamValue != 0) {
                                MT_CTSTR t5 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 19u);
                                mTempStr.format("%d", pData->m_unParamValue);
                                sGUI* t7 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t7)->requestAnnounce(t5, 0u, static_cast<sGUIExt*>(t7)->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(t0 - 1)), &mTempStr.mStr[0], 0u, 0u, true);
                            } else {
                                MT_CTSTR t8 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                                sGUI* t9 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t9)->requestAnnounce(t8, 0u, static_cast<sGUIExt*>(t9)->getMsgFromIdxInfo(mpGUIMsgs.elems[1], static_cast<u32>(t0 - 1)), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                            }
                        }
                    }
                } else {
                    MT_CTSTR t3 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 20u);
                    sGUI* t4 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t4)->requestAnnounce(t3, 0u, static_cast<sGUIExt*>(t4)->getAbilityName(pData->m_unParamID), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
    }
}

void uGUIJobOrbTree::requestNext() {
    if (isRequest(REQ_FLAG_GET_JOB_ORB_TREE_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeList);
            mServerCommandStatus = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_GET_JOB_ORB_TREE_ELEMENT_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeElementList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_JOB_ORB_TREE_ELEMENT_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeElementList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestGetJobOrbTreeElementList);
            mServerCommandStatus = cNetGameServer::COM_GET_JOB_ORB_TREE_ELEMENT_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackGetJobOrbTreeElementList);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else if (isRequest(REQ_FLAG_RELEASE_JOB_ORB_TREE_ELEMENT)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestReleaseJobOrbTreeElement);
            mServerCommandStatusRsv = cNetGameServer::COM_RELEASE_JOB_ORB_TREE_ELEMENT;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackReleaseJobOrbTreeElement);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUIJobOrbTree::requestReleaseJobOrbTreeElement);
            mServerCommandStatus = cNetGameServer::COM_RELEASE_JOB_ORB_TREE_ELEMENT;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUIJobOrbTree::callbackReleaseJobOrbTreeElement);
            mpServerFailedFunc = nullptr;
            mServerRno = 0;
            mServerResult = 0;
        }
    } else {
        setFlowId(mFlowIdNext);
    }
}

bool uGUIJobOrbTree::requestGetJobOrbTreeList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobOrbTreeList();
}

void uGUIJobOrbTree::callbackGetJobOrbTreeList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestNext();
}

bool uGUIJobOrbTree::requestGetJobOrbTreeElementList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobOrbTreeElementList(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 17584));
}

void uGUIJobOrbTree::callbackGetJobOrbTreeElementList() {
    setupReceivedElementList();
    mRequestJobId = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetAllJobOrbElementListPacket();
    loadQuestArchive(mJob.mJobId);
    clearRequest(1);
    requestNext();
}

bool uGUIJobOrbTree::requestReleaseJobOrbTreeElement() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->releaseJobOrbTreeElement(mElementId);
}

void uGUIJobOrbTree::callbackReleaseJobOrbTreeElement() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)) + 40) = 1;
            }
        }
    }
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestNext();
    mIsGetOrb = true;
}

void uGUIJobOrbTree::setupReceivedElementList() {
    const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(mRequestJobId));
    MtTypedArray<CDataJobOrbDevoteElement>& element_list = mElementList[job_index];
    MtTypedArray<CDataCommonU32>& quest_list = mQuestIdList[job_index];
    element_list.deleteAll(true);
    quest_list.deleteAll(true);
    const nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetAllJobOrbElementListPacket();
    if (pData != nullptr) {
        const MtTypedArray<CDataJobOrbDevoteElement>& list = pData->m_ElementList;
        for (u32 i = 0; i < list.length(); i++) {
            const CJobOrbDevoteElement* pElement = list[i];
            if (pElement != nullptr) {
                CJobOrbDevoteElement* pAdd = new (16u) CJobOrbDevoteElement(*pElement);
                {
                    const MtTypedArray<CDataCommonU32>& require_list = pElement->m_RequireElementIDList;
                    MtTypedArray<CDataCommonU32>& add_list = pAdd->m_RequireElementIDList;
                    add_list.clear(true);
                    add_list.setAutoDelete(true);
                    for (u32 j = 0; j < require_list.length(); j++) {
                        const CDataCommonU32* pRequire = require_list[j];
                        if (pRequire != nullptr) {
                            add_list.add(new (16u) CDataCommonU32(*pRequire));
                        }
                    }
                }
                {
                    const MtTypedArray<CDataCommonU32>& require_list = pElement->m_RequireQuestList;
                    MtTypedArray<CDataCommonU32>& add_list = pAdd->m_RequireQuestList;
                    add_list.clear(true);
                    add_list.setAutoDelete(true);
                    for (u32 j = 0; j < require_list.length(); j++) {
                        const CDataCommonU32* pRequire = require_list[j];
                        if (pRequire != nullptr) {
                            add_list.add(new (16u) CDataCommonU32(*pRequire));
                            quest_list.add(new (16u) CDataCommonU32(*pRequire));
                        }
                    }
                }
                element_list.add(pAdd);
            }
        }
    }
}

void uGUIJobOrbTree::callbackGetJobOrbTreeElementListEx() {
    setupReceivedElementList();
    if (mRequestJobId == mJob.mJobId) {
        loadQuestArchive(mRequestJobId);
    }
    mRequestJobId = 0;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetAllJobOrbElementListPacket();
    requestGetJobOrbTreeElementListEx(mNextRequestJobId);
    mNextRequestJobId = 0;
}

const MtDTI& uGUIJobOrbTree::getDTI() const {
    return uGUIJobOrbTree::DTI;
}

const MtDTI& uGUIJobOrbTree::cLineItem::getDTI() const {
    return uGUIJobOrbTree::cLineItem::DTI;
}

const MtDTI& uGUIJobOrbTree::cLineInfo::getDTI() const {
    return uGUIJobOrbTree::cLineInfo::DTI;
}

const MtDTI& uGUIJobOrbTree::cSphereItem::getDTI() const {
    return uGUIJobOrbTree::cSphereItem::DTI;
}

const MtDTI& uGUIJobOrbTree::cSphereInfo::getDTI() const {
    return uGUIJobOrbTree::cSphereInfo::DTI;
}

inline uGUIJobOrbTree::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::MyDTI uGUIJobOrbTree::DTI("uGUIJobOrbTree", &::uGUIBase::DTI, 18800ul, 0u, 0u);

inline uGUIJobOrbTree::cSphereInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cSphereInfo::MyDTI uGUIJobOrbTree::cSphereInfo::DTI("uGUIJobOrbTree::cSphereInfo", &::uGUIBase::cScrollListInfoBase::DTI, 128ul, 0u, 0u);

inline uGUIJobOrbTree::cSphereItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cSphereItem::MyDTI uGUIJobOrbTree::cSphereItem::DTI("uGUIJobOrbTree::cSphereItem", &::uGUIBase::cScrollListItemBase::DTI, 352ul, 0u, 0u);

inline uGUIJobOrbTree::cLineInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cLineInfo::MyDTI uGUIJobOrbTree::cLineInfo::DTI("uGUIJobOrbTree::cLineInfo", &::uGUIBase::cScrollListInfoBase::DTI, 96ul, 0u, 0u);

inline uGUIJobOrbTree::cLineItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobOrbTree::cLineItem::MyDTI uGUIJobOrbTree::cLineItem::DTI("uGUIJobOrbTree::cLineItem", &::uGUIBase::cScrollListItemBase::DTI, 720ul, 0u, 0u);

template MtTypedArray<uGUIJobOrbTree::cSphereInfo>::~MtTypedArray();

