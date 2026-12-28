// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestReward.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUIQuestReward::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward(0u);
}

void* uGUIQuestReward::operator new(size_t sz, u32 align) {
    return uGUIQuestReward::getAllocator()->memAlloc(sz, align, uGUIQuestReward::DTI.getID());
}

MtObject* uGUIQuestReward::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cListItem;
}

MtObject* uGUIQuestReward::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cListInfo;
}

MtObject* uGUIQuestReward::cRewardItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cRewardItem;
}

MtObject* uGUIQuestReward::cRewardInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestReward::cRewardInfo;
}

uGUIQuestReward::uGUIQuestReward(u32 mode) : uGUIBase(1u, false), mpGUIRes(nullptr), mpSeRes(nullptr), mpInstNull(nullptr), mMode(mode), mFlowId(FLOW_NONE), mDrawItemId(0u), mSelectItemId(0u), mIsSellAll(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpRewardUDCtrl(nullptr), mpRewardLRCtrl(nullptr), mpButtonCtrl(nullptr), mpSystemMsg(nullptr), mpPopDetail(nullptr) {
    for (u32 i = 0; i < QR_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestReward"), 0, false);
}

uGUIQuestReward::~uGUIQuestReward() {
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (sQuestManagerExt::getInstance() == nullptr) {
        return;
    }
    sQuestManagerExt::getInstance()->releaseRewardBox();
}

void uGUIQuestReward::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIQuestReward::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_REWARD_GUI"), 129u, 1450340137l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_QUEST_RES_GMD", 1u)) {
                    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_REWARD_SRQR"), 129u, 0l))) == nullptr)) {
                        return false;
                    }
                    return true;
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_QUEST_RES_GMD", 1u)) {
                if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_REWARD_SRQR"), 129u, 0l))) == nullptr)) {
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) void uGUIQuestReward::setup() {
    DDON_STUB("uGUIQuestReward::setup")
    /* stub */
}

u32 uGUIQuestReward::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(68u);
    return 0;
}

void uGUIQuestReward::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    cGUIUtility::setPosY(pItem->mpInstBase, mList.mListItemTopPos + pInfo->mTopPos);
    const CDataRewardBoxRecord* pData = getData(pInfo);
    nQuest::QUEST_ID quest_id = pData ? nQuest::QUEST_ID(pData->m_unQuestId) : nQuest::INVALID_QUEST_ID;
    pItem->mIcon.setSize(cReferenceUIIconQuest::SIZE_SMALL);
    pItem->mIcon.setDispFromQuestType(sQuestManagerExt::getInstance()->getQuestType(quest_id), cReferenceUIIconQuest::STATE_CLEARED);
    setObjectMessage(pItem->mpObjMsg, sQuestManagerExt::getInstance()->getRewardBoxQuestName(quest_id), 0, false);
    pItem->mCharge.deleteData();
    if (isChargeReward(pInfo)) {
        pItem->mCharge.addData(0, cReferenceUIChargesInfo::DISPF_ICON | cReferenceUIChargesInfo::DISPF_COURSE | cReferenceUIChargesInfo::DISPF_NO_FADE, nullptr);
    }
}

void uGUIQuestReward::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
}

void uGUIQuestReward::setupRewardItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cRewardItem* pItem = static_cast<cRewardItem*>(pItemBase);
    cRewardInfo* pInfo = static_cast<cRewardInfo*>(pInfoBase);
    const bool isFocus = (mpRewardUDCtrl != nullptr ? mpRewardUDCtrl->getCurrentPos() : 0) == index;
    const bool isSelectReward = mFlowId == FLOW_REWARD;
    bool isOffset = false;
    for (u32 i = 0; i < pInfo->mNum && i < 7; i++) {
        cRewardItemSub& item = pItem->mItem[i];
        cRewardInfoSub& info = pInfo->mInfo[i];
        info.mpItem = &item;
        setInstanceVisible(item.mpInstNull, true);
        cGUIUtility::setPosY(item.mpInstNull, pInfo->mIconPosY);
        const f32 offset = isOffset && !info.mIsChoice ? static_cast<f32>(mReward.mChoiceOffsetX) : 0.0f;
        cGUIUtility::setPosX(item.mpInstNull, mReward.mItemOffset * i + offset);
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(info.mItemId);
        if (pParam != nullptr) {
            if (info.mIsHide) {
                item.mIcon.setUnknown(pParam);
            } else {
                item.mIcon.setIconFromParam(pParam);
                if (pParam->mCategory != rItemList::CATEGORY_ARMS) {
                    item.mIcon.setNum(info.mNum);
                }
            }
        }
        item.mIcon.setCheck(!info.mIsHide && info.mIsCheck);
        const bool isSelect = i == pInfo->mSelect;
        if (isSelect) {
            pItemBase->mpObjPointerTarget = item.mIcon.getObjPointer();
        }
        item.mIcon.setFocus(isFocus && isSelectReward && isSelect);
        if (info.mIsChoice) {
            isOffset = true;
        }
    }
}

void uGUIQuestReward::hideRewardItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cRewardItem* pItem = static_cast<cRewardItem*>(pItemBase);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[0].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[0].mpInstAnimFlash), false);
    pItem->mItem[0].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[0].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[1].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[1].mpInstAnimFlash), false);
    pItem->mItem[1].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[1].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[2].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[2].mpInstAnimFlash), false);
    pItem->mItem[2].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[2].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[3].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[3].mpInstAnimFlash), false);
    pItem->mItem[3].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[3].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[4].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[4].mpInstAnimFlash), false);
    pItem->mItem[4].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[4].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[5].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[5].mpInstAnimFlash), false);
    pItem->mItem[5].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[5].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[6].mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mItem[6].mpInstAnimFlash), false);
    pItem->mItem[6].mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    pItem->mItem[6].mIcon.uGUIBase::cReferenceUIIconItem::setFocus(false);
}

u32 uGUIQuestReward::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId != 2) {
        if (mFlowId != 3) {
            return 0;
        } else {
            if (msg != nullptr) {
                msg->changeSE = 20;
            }
            MT_CTSTR v3_0;
            sGUI* v3_9;
            s32 v7_0;
            if (mpRewardUDCtrl == nullptr) {
                v7_0 = 0;
                goto region_c0c46f;
            } else {
                if (static_cast<unsigned int>(mpRewardUDCtrl->getCurrentPos()) < static_cast<unsigned int>(mpRewardUDCtrl->getItemNum() - 1)) {
                    v7_0 = mpRewardUDCtrl->getCurrentPos();
                    goto region_c0c46f;
                } else {
                    if (mpButtonCtrl != nullptr) {
                        if (mpButtonCtrl->mCurrentPos != 0) {
                            if (!isBoxFull(false)) {
                                goto region_c0c608;
                            } else {
                                sGUI* t0 = sGUI::getInstance();
                                v3_0 = static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
                                v3_9 = t0;
                                goto region_c0c55b;
                            }
                        }
                    }
                }
            }
            if (isBoxFull(true)) {
                sGUI* t1 = sGUI::getInstance();
                v3_0 = static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 11u);
                v3_9 = t1;
                goto region_c0c55b;
            } else {
                if (mReward.mChoiceNum == 0) {
                    goto region_c0c608;
                } else {
                    u32 v4_0 = mReward.mInfo.mLength;
                    if (v4_0 != 0) {
                        MtObject* * v4_1 = mReward.mInfo.getBuffer();
                        for (unsigned int i4_2 = 0;;) {
                            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_1[static_cast<int>(i4_2)]) + 32)) != 0) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v4_1[static_cast<int>(i4_2)]) + 33)) != 0) {
                                    goto region_c0c608;
                                }
                            }
                            if ((i4_2 + 1u) < v4_0) {
                                i4_2 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
            sGUI* t2;
            t2 = sGUI::getInstance();
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 12u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            return 0;
            region_c0c55b:;
            static_cast<sGUIExt*>(v3_9)->requestAnnounce(v3_0, 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            if (msg != nullptr) {
                msg->changeSE = 211;
            }
            return 0;
            region_c0c46f:;
            s32 v8_0;
            if (mpRewardLRCtrl == nullptr) {
                v8_0 = 0;
            } else {
                v8_0 = mpRewardLRCtrl->getCurrentPos();
            }
            if (static_cast<unsigned int>(v7_0) < mReward.mListCtrl.mInfoArray.mLength) {
                cRewardInfo* pInfo = static_cast<cRewardInfo*>(mReward.mListCtrl.mInfoArray.mpArray[v7_0]);
                if (pInfo != nullptr) {
                    if (static_cast<unsigned int>(v8_0) < pInfo->mNum) {
                        if (static_cast<unsigned int>(v8_0) > 6) {
                            return 0;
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
        }
    }
    region_c0c608:;
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUIQuestReward::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIQuestReward::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    setInputEvent(69u);
    return 0;
}

u32 uGUIQuestReward::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if ((mFlowId & 0xFFFFFFFEu) == 2) {
            if (mFlowId == 2) {
                if (!mReward.mIsFlash) {
                    setFlowId(3u);
                }
            }
            if (mpRewardUDCtrl != nullptr) {
                mpRewardUDCtrl->setCurrentPos(mpRewardUDCtrl->getItemNum() - 1, false);
            }
            adjustRewardCursor();
            return evCtrlDecide(msg);
        }
    }
    return 0;
}

void uGUIQuestReward::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpRewardUDCtrl != nullptr) {
        mpRewardUDCtrl->mCtrlF = mpRewardUDCtrl->mCtrlF | 8u;
    }
    if (mpRewardLRCtrl != nullptr) {
        mpRewardLRCtrl->mCtrlF = mpRewardLRCtrl->mCtrlF | 8u;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    mList.mListCtrl.setEnableKey(false);
    mReward.mListCtrl.setEnableKey(false);
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(false, mList.mListCtrl.mpOwner->getBasePointerPriority());
    u32 v5_0;
    if (mReward.mListCtrl.mpOwner == nullptr) {
        v5_0 = 10;
    } else {
        v5_0 = mReward.mListCtrl.mpOwner->getBasePointerPriority();
    }
    mReward.mListCtrl.mIsAutoDispPointer = false;
    mReward.mListCtrl.mPointerPrio = v5_0;
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    if (mpPopDetail != nullptr) {
        mpPopDetail->mIsDraw = false;
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    u32 v16_0;
    switch (mFlowId - 1u) {
        case 0:
        {
            if (mMode != 0) {
                sQuestManagerExt::getInstance()->requestGetCycleContentsRewardList();
                goto region_c0c9d1;
            } else {
                sQuestManagerExt::getInstance()->requestGetRewardBoxList();
                goto region_c0c9d1;
            }
            break;
        }
        case 1:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_c0c899;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_c0c899;
            }
            break;
        }
        case 2:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_c0c94d;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_c0c94d;
            }
            break;
        }
        case 4:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 5:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 6:
        {
            setupDialog();
            goto region_c0c9d1;
        }
        case 8:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 9:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 10:
        {
            setupNotice();
            goto region_c0c9d1;
        }
        case 11:
        {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) == 18434) {
                callbackChangeVisibleTrueToFalse();
            }
            break;
        }
        default:
        {
            v16_0 = mFlowId;
            goto region_c0c9d7;
        }
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestReward::updateExit);
    goto region_c0c9d1;
    region_c0c94d:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpRewardUDCtrl != nullptr) {
        mpRewardUDCtrl->mCtrlF = mpRewardUDCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mReward.mListCtrl.setEnableKey(true);
    adjustRewardCursor();
    goto region_c0c9d1;
    region_c0c899:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mList.mListCtrl.setEnableKey(true);
    (&mReward.mButton[0])->setFocus(false);
    (&mReward.mButton[1])->setFocus(false);
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->setCurrentPos(0, false);
    }
    if (mList.mListCtrl.mCursor.mpInstance != nullptr) {
        mList.mListCtrl.mCursor.mpInstance->setVisible(true);
    }
    (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, mList.mListCtrl.mpOwner->getBasePointerPriority());
    createRewardList();
    region_c0c9d1:;
    v16_0 = mFlowId;
    region_c0c9d7:;
    if (v16_0 <= 12u) {
        if (((4103u >> (v16_0 & 31u)) & 1u) != 0) {
            mList.mListCtrl.mIsDecide = false;
            goto region_c0c9f6;
        }
    }
    mList.mListCtrl.mIsDecide = true;
    region_c0c9f6:;
    mList.mListCtrl.setListFocus(false);
}

void uGUIQuestReward::updateMove() {
    u32 dispBit = 0;
    mMain.mClose.update();
    if (mFlowId == FLOW_LIST) {
        if (mReward.mListCtrl.length() != 0) {
            dispBit |= QR_DECIDE;
        }
    } else if (mFlowId == FLOW_REWARD) {
        if (mpPopDetail && mpPopDetail->getMaxPageNum() >= 2 && mpPopDetail->isDraw()) {
            dispBit |= QR_DETAIL;
        }
    }
    switch (mFlowId) {
    case FLOW_DIALOG_RECEIVE:
    case FLOW_DIALOG_ALL_RECEIVE:
    case FLOW_DIALOG_CANCEL:
        updateDialog();
        break;
    case FLOW_NOTICE_TOTAL_SCORE:
    case FLOW_NOTICE_RANKING_SCORE:
    case FLOW_NOTICE:
        updateNotice();
        break;
    case FLOW_LIST_INIT:
        updateListInit();
        break;
    case FLOW_FLASH:
        updateFlash();
        break;
    case FLOW_RECEIVE_WAIT:
        updateReceiveWait();
        break;
    }
    u32 flow = mFlowId;
    if (flow == FLOW_LIST || flow == FLOW_REWARD) {
        updateItemDetail();
        flow = mFlowId;
    }
    if (flow == FLOW_REWARD) {
        for (u32 i = 0; i < mReward.mListCtrl.length(); i++) {
            cRewardInfo* pInfo = getRewardInfo(i);
            if (pInfo) {
                for (u32 j = 0; j < pInfo->mNum; j++) {
                    if (pInfo->mInfo[j].mpItem) {
                        pInfo->mInfo[j].mpItem->mIcon.setAutoDispName(pInfo->mIsMouseCheck, true);
                    }
                }
            }
        }
    }
    mReward.mListCtrl.update(getDeltaTime());
    mList.mListCtrl.update(getDeltaTime());
    for (u32 i = 0; i < 6; i++) {
        mReward.mHeader[i].mCharge.update();
    }
    for (u32 i = 0; i < 7; i++) {
        for (u32 j = 0; j < 7; j++) {
            mReward.mItem[i].mItem[j].mIcon.update();
        }
    }
    for (u32 i = 0; i < 17; i++) {
        mList.mList[i].mCharge.update();
    }
    mReward.mButton[0].update();
    mReward.mButton[1].update();
    mMain.mGuide.setDispBit(dispBit);
}

void uGUIQuestReward::kill() {
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestReward::updatePtr() {
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

void uGUIQuestReward::adjustScale() {
    const f32 fScaleRate = getScaleForDefaultResolution(1.0f);
    setInstanceScale(mpInstNullBase, fScaleRate);
    if (mpPopDetail != nullptr) {
        cGUIInstNull* pInstNull = static_cast<cGUIInstNull*>(getInstance(195, false));
        setInstanceScale(pInstNull, fScaleRate);
        MtVector2 pos = getInstanceScreenPos(pInstNull, getPos());
        mpPopDetail->setPos(MtVector3(pos, 0.0f));
    }
}

void uGUIQuestReward::updateDialog() {
    if (mpSystemMsg != nullptr) {
        if (mpSystemMsg->mResult == RESULT_EXIT) {
            const s32 select = mpSystemMsg->getChoicePos(-1);
            if (mpSystemMsg != nullptr) {
                mpSystemMsg->kill();
                mpSystemMsg = nullptr;
            }
            if (select == 0) {
                if (mFlowId == 5) {
                    receiveItem();
                    setFlowId(8);
                } else if (mFlowId == 6) {
                    for (u32 i = 0; i < mReward.mInfo.length(); i++) {
                        if (!mReward.mInfo[i]->mIsChoice) {
                            mReward.mInfo[i]->mIsCheck = true;
                        }
                    }
                    receiveItem();
                    setFlowId(8);
                } else if (mFlowId == 7) {
                    rewardCancel();
                }
            } else {
                setFlowId(3);
            }
        }
    } else {
        setFlowId(3);
    }
}

void uGUIQuestReward::updateNotice() {
    if (mpSystemMsg && !mpSystemMsg->isWindowActive()) {
        mpSystemMsg->setWindowActive(true);
    }
    if (mpSystemMsg && mpSystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    if (mpSystemMsg) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    u32 next_flow = FLOW_LIST_INIT;
    if (mMode == MODE_CYCLE_CONTENTS) {
        const u32 com_id = cNetGameServer::COM_GET_CYCLE_CONTENTS_REWARD_ITEM;
        bool isSuccess = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(com_id) == sNetworkExt::NET_STAT_SUCCESS;
        if (isSuccess) {
            if (mFlowId == FLOW_NOTICE) {
                if (checkCycleContentsAddReward(1)) {
                    next_flow = FLOW_NOTICE_TOTAL_SCORE;
                } else if (checkCycleContentsAddReward(2)) {
                    next_flow = FLOW_NOTICE_RANKING_SCORE;
                }
            } else if (mFlowId == FLOW_NOTICE_TOTAL_SCORE) {
                if (checkCycleContentsAddReward(2)) {
                    next_flow = FLOW_NOTICE_RANKING_SCORE;
                }
            }
        }
    }
    setFlowId(next_flow);
}

void uGUIQuestReward::updateItemDetail() {
    cVerticalList* t0 = mReward.mListCtrl.getCtrl();
    if (t0 != nullptr) {
        if (t0->isMouseOver()) {
            const s32 vol = t0->getMouseOverClickVol();
            if (vol > -1) {
                if (static_cast<unsigned int>(vol) <= 6) {
                    s32 t1 = t0->getMouseOverPos();
                    if (static_cast<unsigned int>(t1) < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 38504))) {
                        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) != 0) {
                            if (static_cast<unsigned int>(vol) < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 380))) {
                                if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + (static_cast<long>(vol) * 48)) + 74)) == 0) {
                                    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 8)) != 0) {
                                        unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 38520)) + (static_cast<long>(t1) * 8)) + 0)) + 8)) + (static_cast<long>(vol) * 416)) + 432);
                                        if (t2 != mDrawItemId) {
                                            uGUIPopDetail01* t4 = mpPopDetail;
                                            if (t4 != nullptr) {
                                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t2), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                mpPopDetail->mIsDraw = true;
                                                mDrawItemId = t2;
                                            }
                                        }
                                    } else {
                                        u32 t3 = mSelectItemId;
                                        if (t3 != 0) {
                                            if (t3 != mDrawItemId) {
                                                uGUIPopDetail01* t4 = mpPopDetail;
                                                if (t4 != nullptr) {
                                                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                    mpPopDetail->mIsDraw = true;
                                                    mDrawItemId = t3;
                                                }
                                            }
                                        } else {
                                            if (mpPopDetail != nullptr) {
                                                mpPopDetail->mIsDraw = false;
                                            }
                                            mDrawItemId = 0;
                                            mSelectItemId = 0;
                                        }
                                    }
                                } else {
                                    u32 t3 = mSelectItemId;
                                    if (t3 != 0) {
                                        if (t3 != mDrawItemId) {
                                            uGUIPopDetail01* t4 = mpPopDetail;
                                            if (t4 != nullptr) {
                                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                                mpPopDetail->mIsDraw = true;
                                                mDrawItemId = t3;
                                            }
                                        }
                                    } else {
                                        if (mpPopDetail != nullptr) {
                                            mpPopDetail->mIsDraw = false;
                                        }
                                        mDrawItemId = 0;
                                        mSelectItemId = 0;
                                    }
                                }
                            } else {
                                u32 t3 = mSelectItemId;
                                if (t3 != 0) {
                                    if (t3 != mDrawItemId) {
                                        uGUIPopDetail01* t4 = mpPopDetail;
                                        if (t4 != nullptr) {
                                            t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                            mpPopDetail->mIsDraw = true;
                                            mDrawItemId = t3;
                                        }
                                    }
                                } else {
                                    if (mpPopDetail != nullptr) {
                                        mpPopDetail->mIsDraw = false;
                                    }
                                    mDrawItemId = 0;
                                    mSelectItemId = 0;
                                }
                            }
                        } else {
                            u32 t3 = mSelectItemId;
                            if (t3 != 0) {
                                if (t3 != mDrawItemId) {
                                    uGUIPopDetail01* t4 = mpPopDetail;
                                    if (t4 != nullptr) {
                                        t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpPopDetail->mIsDraw = true;
                                        mDrawItemId = t3;
                                    }
                                }
                            } else {
                                if (mpPopDetail != nullptr) {
                                    mpPopDetail->mIsDraw = false;
                                }
                                mDrawItemId = 0;
                                mSelectItemId = 0;
                            }
                        }
                    } else {
                        u32 t3 = mSelectItemId;
                        if (t3 != 0) {
                            if (t3 != mDrawItemId) {
                                uGUIPopDetail01* t4 = mpPopDetail;
                                if (t4 != nullptr) {
                                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                    mpPopDetail->mIsDraw = true;
                                    mDrawItemId = t3;
                                }
                            }
                        } else {
                            if (mpPopDetail != nullptr) {
                                mpPopDetail->mIsDraw = false;
                            }
                            mDrawItemId = 0;
                            mSelectItemId = 0;
                        }
                    }
                } else {
                    u32 t3 = mSelectItemId;
                    if (t3 != 0) {
                        if (t3 != mDrawItemId) {
                            uGUIPopDetail01* t4 = mpPopDetail;
                            if (t4 != nullptr) {
                                t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpPopDetail->mIsDraw = true;
                                mDrawItemId = t3;
                            }
                        }
                    } else {
                        if (mpPopDetail != nullptr) {
                            mpPopDetail->mIsDraw = false;
                        }
                        mDrawItemId = 0;
                        mSelectItemId = 0;
                    }
                }
            } else {
                u32 t3 = mSelectItemId;
                if (t3 != 0) {
                    if (t3 != mDrawItemId) {
                        uGUIPopDetail01* t4 = mpPopDetail;
                        if (t4 != nullptr) {
                            t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                            mpPopDetail->mIsDraw = true;
                            mDrawItemId = t3;
                        }
                    }
                } else {
                    if (mpPopDetail != nullptr) {
                        mpPopDetail->mIsDraw = false;
                    }
                    mDrawItemId = 0;
                    mSelectItemId = 0;
                }
            }
        } else {
            u32 t3 = mSelectItemId;
            if (t3 != 0) {
                if (t3 != mDrawItemId) {
                    uGUIPopDetail01* t4 = mpPopDetail;
                    if (t4 != nullptr) {
                        t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                        mpPopDetail->mIsDraw = true;
                        mDrawItemId = t3;
                    }
                }
            } else {
                if (mpPopDetail != nullptr) {
                    mpPopDetail->mIsDraw = false;
                }
                mDrawItemId = 0;
                mSelectItemId = 0;
            }
        }
    } else {
        u32 t3 = mSelectItemId;
        if (t3 != 0) {
            if (t3 != mDrawItemId) {
                uGUIPopDetail01* t4 = mpPopDetail;
                if (t4 != nullptr) {
                    t4->setItemParam(static_cast<cItemParam*>(nullptr), sItemManager::getInstance()->getItemParam(t3), nCharacterData::EQUIP_SLOT_TYPE_START);
                    mpPopDetail->mIsDraw = true;
                    mDrawItemId = t3;
                }
            }
        } else {
            if (mpPopDetail != nullptr) {
                mpPopDetail->mIsDraw = false;
            }
            mDrawItemId = 0;
            mSelectItemId = 0;
        }
    }
}

bool uGUIQuestReward::isLoadListComplete() {
    const bool isCompleteRequest = mMode ? sQuestManagerExt::getInstance()->isGetCycleContentsRewardList() : sQuestManagerExt::getInstance()->isGetRewardBoxList();
    if (!isCompleteRequest) {
        return false;
    }
    bool ret = true;
    const RewardBoxRecordVec& list = getRewardVec();
    for (u32 i = 0; i < list.length(); i++) {
        const CDataRewardBoxRecord* pReward = list[i];
        if (pReward) {
            nQuest::QUEST_ID quest_id(pReward->m_unQuestId);
            if (!sQuestManagerExt::getInstance()->isFinishedLoadingQuestResourceRewardBox(quest_id)) {
                sQuestManagerExt::getInstance()->loadQuestResourceRewardBox(quest_id);
                ret = false;
            }
        }
    }
    return ret;
}

void uGUIQuestReward::createList() {
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    const u32 old_pos = list_ctrl.getListPos();
    list_ctrl.clearInfo();
    const s32 quest_height = getVariableInitParamS32FromId(1);
    MtTypedArray<cListInfo> sort_list;
    const RewardBoxRecordVec& rewardList = getRewardVec();
    for (u32 i = 0; i < rewardList.length(); i++) {
        const CDataRewardBoxRecord* pData = rewardList[i];
        if (!pData) {
            continue;
        }
            const CCycleContentsRewardRecord* pCycleData = getCycleContentsData(i);
            const MtTypedArray<CDataRewardBoxItem>& reward = pData->m_RewardItemList;
            if (!reward.length() && (!pCycleData || !pCycleData->m_bIsExistExtraReward)) {
                continue;
            }
                cListInfo* pInfo = new (16u) cListInfo;
                pInfo->mDataIndex = i;
                pInfo->mSortId = pCycleData ? pCycleData->m_ullRecvMaxDate : i;
                sort_list.add(pInfo);
    }
    for (u32 i = 0; i < sort_list.length(); i++) {
        cListInfo* pInfo = sort_list[i];
        if (pInfo) {
            pInfo->mTopPos = static_cast<f32>(list_ctrl.length() * quest_height);
            pInfo->mBottomPos = pInfo->mTopPos + static_cast<f32>(quest_height);
            list_ctrl.addInfo(pInfo);
        }
    }
    const u32 list_num = list_ctrl.length();
    const u32 pos = list_num ? (old_pos < list_num - 1 ? old_pos : list_num - 1) : 0;
    const f32 scroll_pos = -cGUIUtility::getPosY(list_ctrl.getInstNullScroll());
    list_ctrl.setupList(mList.mpInstAnimMask, 4, 2, 3, pos, scroll_pos, true);
    list_ctrl.setMsgEventFunc(&uGUIQuestReward::evCtrlListScrl);
    if (list_ctrl.length()) {
        setObjectMessage(mMain.mpObjMsgNothing, "", 0, false);
    } else {
        setObjectMessage(mMain.mpObjMsgNothing, getMsg(37), 0, false);
        mReward.mInfo.clear(true);
        mReward.mListCtrl.clear();
        mReward.mListCtrl.clearInfo();
    }
    updateBoxNum();
    const MtColor color = list_ctrl.length() >= 80 ? sGUIExt::FONT_COLOR_ERROR : mMain.mRewardNumDefaultColor;
    mTempStr.format("%d", list_ctrl.length());
    setObjectMessageColor(mMain.mpObjMsgNowNum, mTempStr.ptr(), color, 0, false);
    mTempStr.format("/%d", sQuestManagerExt::getInstance()->getQuestRewardBoxMaxNum());
    setObjectMessage(mMain.mpObjMsgMaxNum, mTempStr.ptr(), 0, false);
}

void uGUIQuestReward::updateExit() {
    end();
}

void uGUIQuestReward::adjustRewardCursor() {
    if (mpRewardLRCtrl != nullptr) {
        mpRewardLRCtrl->orCtrlF(8);
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->orCtrlF(8);
    }
    mReward.mListCtrl.setAutoDispPointer(false);
    const u32 ud_pos = mpRewardUDCtrl != nullptr ? mpRewardUDCtrl->getCurrentPos() : 0;
    const u32 lr_pos = mpRewardLRCtrl != nullptr ? mpRewardLRCtrl->getCurrentPos() : 0;
    mReward.mButton[0].setFocus(false);
    mReward.mButton[1].setFocus(false);
    clearRewardFocus();
    hideItemDetail();
    if (ud_pos < (mpRewardUDCtrl != nullptr ? mpRewardUDCtrl->getItemNum() - 1 : -1)) {
        const u32 reward_ud_pos = ud_pos;
        setupRewardLRNum(reward_ud_pos);
        mReward.mListCtrl.setListPos(reward_ud_pos, false);
        cRewardInfo* pInfo = getRewardInfo(reward_ud_pos);
        if (pInfo != nullptr && pInfo->mSelect < 7) {
            cRewardItem* pItem = static_cast<cRewardItem*>(pInfo->mpItem);
            if (pItem != nullptr) {
                cRewardItemSub& item = pItem->mItem[pInfo->mSelect];
                item.mIcon.setFocus(true);
                pItem->mpObjPointerTarget = item.mIcon.getObjPointer();
            }
            mSelectItemId = pInfo->mInfo[pInfo->mSelect].mItemId;
            setupItemDetail(mSelectItemId);
        }
        mReward.mListCtrl.setAutoDispPointer(true);
        if (mpRewardLRCtrl != nullptr) {
            mpRewardLRCtrl->clrCtrlF(8);
        }
    } else {
        const u32 button = mpButtonCtrl != nullptr ? mpButtonCtrl->getCurrentPos() : 0;
        if (button < 2) {
            mReward.mButton[button].setFocus(true);
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->clrCtrlF(8);
        }
    }
}

void uGUIQuestReward::setupDialog() {
    if (mpSystemMsg) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpSystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    if (mpSystemMsg) {
        s32 default_pos = 0;
        switch (mFlowId) {
        case 5:
            if (isSellAnything()) {
                mpSystemMsg->setMsgAnalyzerAutoClear(false);
                mpSystemMsg->setMsgAnalyzerWork(0, getSellPrice());
                mpSystemMsg->setText(getMsg(33), -1);
                default_pos = 1;
            } else {
                mpSystemMsg->setText(getMsg(19), -1);
            }
            break;
        case 6:
            mpSystemMsg->setText(getMsg(19), -1);
            break;
        case 7:
            mpSystemMsg->setText(getMsg(21), -1);
            break;
        }
        mpSystemMsg->setMode(2);
        mpSystemMsg->addChoiceInfo(getCmnMsg(1), 0, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->addChoiceInfo(getCmnMsg(2), 0, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(default_pos, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpSystemMsg, getUnitGroup());
        mpSystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
}

void uGUIQuestReward::setupNotice() {
    if (mpSystemMsg) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpSystemMsg = new (16u) uGUISystemMsg(0, 0, false);
    mpSystemMsg->setMode(0);
    const u32 com_id = mMode == 0 ? cNetGameServer::COM_GET_REWARD_BOX_ITEM : cNetGameServer::COM_GET_CYCLE_CONTENTS_REWARD_ITEM;
    bool isSuccess = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(com_id) == sNetworkExt::NET_STAT_SUCCESS;
    if (isSuccess) {
        switch (mFlowId) {
        case FLOW_NOTICE:
            if (mIsSellAll) {
                mpSystemMsg->setText(getMsg(38), -1);
            } else {
                mpSystemMsg->setText(getMsg(25), -1);
            }
            break;
        case FLOW_NOTICE_TOTAL_SCORE:
            mpSystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 412), -1);
            addCycleContentsAddRewardText(mpSystemMsg, 1);
            break;
        case FLOW_NOTICE_RANKING_SCORE:
            mpSystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 414), -1);
            addCycleContentsAddRewardText(mpSystemMsg, 2);
            break;
        default:
            break;
        }
    } else {
        mpSystemMsg->setText(getMsg(24), -1);
    }
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpSystemMsg, getUnitGroup());
    mpSystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUIQuestReward::moveInput() {
    if (mFlowId == 3) {
        mMain.mClose.execute();
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        if (mpRewardUDCtrl != nullptr) {
            mpRewardUDCtrl->execute();
        }
        if (mpRewardLRCtrl != nullptr) {
            mpRewardLRCtrl->execute();
        }
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        mReward.mListCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
    } else {
        if (mFlowId == 2) {
            mMain.mClose.execute();
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->execute();
            }
            if (mList.mListCtrl.mInfoArray.mLength != 0) {
                if (mpRewardUDCtrl != nullptr) {
                    mpRewardUDCtrl->execute();
                }
                if (mpButtonCtrl != nullptr) {
                    mpButtonCtrl->execute();
                }
                mList.mListCtrl.executeCtrl();
                mReward.mListCtrl.executeCtrl();
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->execute();
                }
            }
        }
    }
}

void uGUIQuestReward::moveEvent() {
    const u32 input_event = getInputEvent();
    if (mList.mListCtrl.moveEvent()) {
        cGUIInstAnimation* t1 = mList.mListCtrl.mCursor.mpInstance;
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUIBase* t3 = mList.mListCtrl.mpOwner;
            unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
            u32 t5 = t3->getBasePointerPriority();
            (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t5);
            createRewardList();
            u32 t8 = mList.mListCtrl.getInputEvent();
            if (t8 == 14) {
                u32 t12 = mFlowId;
                if (t12 == 3) {
                    rewardDecide();
                } else {
                    if (t12 == 2) {
                        listDecide();
                    }
                }
            }
        } else {
            uGUIBase* t3 = mList.mListCtrl.mpOwner;
            unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
            u32 t5 = t3->getBasePointerPriority();
            (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t5);
            createRewardList();
            u32 t8 = mList.mListCtrl.getInputEvent();
            if (t8 == 14) {
                u32 t12 = mFlowId;
                if (t12 == 3) {
                    rewardDecide();
                } else {
                    if (t12 == 2) {
                        listDecide();
                    }
                }
            }
        }
    } else {
        bool t10 = mReward.mListCtrl.moveEvent();
        if (!t10) {
            switch (input_event - 66u) {
                case 0:
                {
                    u32 t12 = mFlowId;
                    if (t12 == 3) {
                        rewardDecide();
                    } else {
                        if (t12 == 2) {
                            listDecide();
                        }
                    }
                    break;
                }
                case 1:
                {
                    u32 t13 = mFlowId;
                    if (t13 == 3) {
                        createRewardList();
                        setFlowId(2u);
                    } else {
                        if (t13 == 2) {
                            setFlowId(12u);
                        }
                    }
                    break;
                }
                case 2:
                {
                    u32 t15 = mFlowId;
                    if ((mFlowId & 0xFFFFFFFEu) == 2) {
                        setFlowId(12u);
                    }
                    break;
                }
                case 3:
                {
                    u32 t16 = mFlowId;
                    if (t16 == 3) {
                        adjustRewardCursor();
                    } else {
                        if (t16 == 2) {
                            cGUIInstAnimation* t17 = mList.mListCtrl.mCursor.mpInstance;
                            if (t17 != nullptr) {
                                t17->setVisible(true);
                                uGUIBase* t19 = mList.mListCtrl.mpOwner;
                                unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
                                u32 t21 = t19->getBasePointerPriority();
                                (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t21);
                                createRewardList();
                            } else {
                                uGUIBase* t19 = mList.mListCtrl.mpOwner;
                                unsigned long t20 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 14576);
                                u32 t21 = t19->getBasePointerPriority();
                                (&mList.mListCtrl.mCursor)->setPosPointerReqAuto(true, t21);
                                createRewardList();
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
            adjustRewardCursor();
        }
    }
}

bool uGUIQuestReward::isBoxFull(bool isAllSelect) {
    bool isEmpty = false;
    MtTypedArray<sItemManager::cItemList> list;
    MtTypedArray<sItemManager::cItemList> dummy;
    list.setAutoDelete(true);
    dummy.setAutoDelete(true);
    createItemList(list, isAllSelect);
    isEmpty = sItemManager::getInstance()->isEmptyItemAdd(nCharacterData::ITEM_BAG_TYPE_STORAGE, list, dummy);
    return !isEmpty;
}

void uGUIQuestReward::listDecide() {
    MtObject* v0_2;
    if (mList.mListCtrl.mListPos >= mList.mListCtrl.mInfoArray.mLength) {
        v0_2 = nullptr;
    } else {
        v0_2 = mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)];
    }
    const MtTypedArray<CDataRewardBoxRecord>* v1_0;
    if (mMode == 1) {
        v1_0 = &sQuestManagerExt::getInstance()->getCycleContentsRewardData();
    } else {
        v1_0 = &sQuestManagerExt::getInstance()->getRewardBoxData();
    }
    if (v0_2 != nullptr) {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 40)) < v1_0->mLength) {
            if (v1_0->mpArray[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2) + 40)] != nullptr) {
                if (!beginFlash()) {
                    setFlowId(3u);
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 34u);
                    return;
                } else {
                    setFlowId(4u);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1u, reinterpret_cast<uintptr>(this), 0u, static_cast<sSound::CALLBACK_FUNC>(nullptr), static_cast<void*>(nullptr));
                }
            }
        }
    }
}

void uGUIQuestReward::rewardDecide() {
    const u32 ud_pos = mpRewardUDCtrl ? mpRewardUDCtrl->getCurrentPos() : 0;
    if (mpRewardUDCtrl && ud_pos >= mpRewardUDCtrl->getItemNum() - 1) {
        if (mpButtonCtrl && mpButtonCtrl->getCurrentPos() != 0) {
            setFlowId(5);
        } else {
            setFlowId(6);
        }
        return;
    }
    const u32 reward_ud_pos = ud_pos;
    const u32 lr_pos = mpRewardLRCtrl ? mpRewardLRCtrl->getCurrentPos() : 0;
    cRewardInfo* pInfo = getRewardInfo(reward_ud_pos);
    if (pInfo && lr_pos < 7) {
        cRewardInfoSub& info = pInfo->mInfo[lr_pos];
        if (!info.mIsForceCheck) {
            info.mIsCheck ^= 1;
            if (info.mIsChoice) {
                for (u32 i = 0; i < mReward.mInfo.length(); i++) {
                    cRewardInfoSub* pInfoSub = mReward.mInfo[i];
                    if ((pInfoSub->mPosX != lr_pos || pInfoSub->mPosY != reward_ud_pos) && pInfoSub->mIsChoice) {
                        pInfoSub->mIsCheck = false;
                    }
                }
            }
        }
        mReward.mListCtrl.setupAllItem();
        adjustRewardCursor();
        updateBoxNum();
        return;
    }
    return;
}

bool uGUIQuestReward::evCtrlListScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            nGUIExt::MSG_REASON t0 = msg->reason;
            if (static_cast<unsigned int>(t0 - 37) <= 1) {
                if (mFlowId != 2) {
                    mList.mListCtrl.setListPos(false);
                    setFlowId(2u);
                    if (t0 == nGUIExt::MOUSE_LCLICK) {
                        if (msg->pSender != nullptr) {
                            if (msg->pSender->getCurrentPos() == msg->pSender->mOldPos) {
                                msg->changeSE = 2;
                                setInputEvent(69u);
                            } else {
                                evCtrlDecide(msg);
                            }
                        } else {
                            msg->changeSE = 2;
                            setInputEvent(69u);
                        }
                    } else {
                        msg->changeSE = 2;
                        setInputEvent(69u);
                    }
                    return false;
                }
            }
            return true;
        }
    }
    return true;
}

__attribute__((weak)) bool uGUIQuestReward::evCtrlRewardScrl(cControl::Message* msg) {
    DDON_STUB("uGUIQuestReward::evCtrlRewardScrl")
    return {};
}

__attribute__((weak)) void uGUIQuestReward::createRewardList() {
    DDON_STUB("uGUIQuestReward::createRewardList")
    /* stub */
}

bool uGUIQuestReward::beginFlash() {
    mReward.mpInstAnimFlash = nullptr;
    for (u32 i = 0; i < mReward.mListCtrl.length(); i++) {
        cRewardInfo* pInfo = getRewardInfo(i);
        if (pInfo) {
            for (u32 j = 0; j < pInfo->mNum && j < 7; j++) {
                if (pInfo->mInfo[j].mIsHide) {
                    cRewardItem* pItem = static_cast<cRewardItem*>(pInfo->mpItem);
                    if (pItem) {
                        cGUIInstAnimation* pInstFlash = pItem->mItem[j].mpInstAnimFlash;
                        setSequenceId(pInstFlash, 1000003, true);
                        setInstanceVisible(pInstFlash, true);
                        mReward.mpInstAnimFlash = pInstFlash;
                    }
                    pInfo->mInfo[j].mIsHide = false;
                }
            }
        }
    }
    mReward.mListCtrl.setupAllItem();
    clearRewardFocus();
    return mReward.mpInstAnimFlash != nullptr;
}

void uGUIQuestReward::updateBoxNum() {
    const u32 use = getUseSlotNum();
    const u32 max = getMaxSlotNum();
    const MtColor color = use > max ? sGUIExt::FONT_COLOR_ERROR : mMain.mBoxNumDefaultColor;
    mTempStr.format("%d", use);
    setObjectMessageColor(mMain.mpObjMsgBoxNowNum, mTempStr.ptr(), color, 0, false);
    mTempStr.format("/%d", max);
    setObjectMessage(mMain.mpObjMsgBoxMaxNum, mTempStr.ptr(), 0, false);
}

__attribute__((weak)) u32 uGUIQuestReward::getUseSlotNum() {
    DDON_STUB("uGUIQuestReward::getUseSlotNum")
    return {};
}

__attribute__((weak)) void uGUIQuestReward::createItemList(MtTypedArray<sItemManager::cItemList>& list, bool isAll) {
    DDON_STUB("uGUIQuestReward::createItemList")
    /* stub */
}

u32 uGUIQuestReward::getNeedEmptySlotNum(sItemManager::cItemBag* pBox, sItemManager::cItemBag* pExBox, MtTypedArray<sItemManager::cItemList>& list) {
    u32 need_slot = 0;
    for (u32 i = 0; i < list.length(); i++) {
        sItemManager::cItemList* pItem = list[i];
        if (pItem) {
            const u32 item_id = pItem->getItemNo();
            u32 item_num = pItem->getItemNum();
            if (pExBox) {
                const u32 add_max = pExBox->getItemAddMaxInExistSlot(item_id);
                if (item_num <= add_max) {
                    item_num = 0;
                } else {
                    item_num -= add_max;
                }
            }
            if (item_num && pBox) {
                const u32 add_max = pBox->getItemAddMaxInExistSlot(item_id);
                if (item_num <= add_max) {
                    item_num = 0;
                } else {
                    item_num -= add_max;
                }
            }
            if (item_num) {
                rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
                if (pParam) {
                    u32 stackMax = pParam->getStackMax(nCharacterData::ITEM_BAG_TYPE_STORAGE);
                    need_slot += item_num / stackMax;
                    if (item_num % stackMax) {
                        need_slot++;
                    }
                }
            }
        }
    }
    return need_slot;
}

void uGUIQuestReward::clearRewardFocus() {
    for (u32 i = 0; i < stReward::list_num; ++i) {
        for (u32 j = 0; j < reward_num_x; ++j) {
            mReward.mItem[i].mItem[j].mIcon.setFocus(false);
        }
    }
}

void uGUIQuestReward::setupHeader(u32& header_num, s32& list_pos, MT_CTSTR msg, u32 charge_type) {
    u32 t0 = header_num;
    if (t0 <= 5u) {
        header_num = t0 + 1u;
        setInstanceVisible(static_cast<cGUIInstance*>(mReward.mHeader[t0].mpInstNull), true);
        if (mReward.mHeader[t0].mpInstNull != nullptr) {
            mReward.mHeader[t0].mpInstNull->setPositionY(static_cast<float>(list_pos));
        }
        setObjectMessage(static_cast<cGUIObject*>(mReward.mHeader[t0].mpObjMsg), msg, 0u, false);
        if (charge_type == 2) {
            if (mReward.mQuestType == nQuest::QUEST_TYPE_END_CONTENTS) {
                mReward.mHeader[t0].mCharge.addData(41u, 96u, static_cast<MT_CTSTR>(nullptr));
            } else {
                mReward.mHeader[t0].mCharge.addData(13u, 96u, static_cast<MT_CTSTR>(nullptr));
            }
        } else {
            if (charge_type == 1) {
                mReward.mHeader[t0].mCharge.addData(12u, 96u, static_cast<MT_CTSTR>(nullptr));
            }
        }
        list_pos = mReward.mHeaderOffset + (list_pos);
    }
}

void uGUIQuestReward::addRewardInfo(u32& count, const CRewardBoxItem* pReward, s32& top_pos, s32& list_pos) {
    const u32 pos_x = count % 7;
    const bool isNewInfo = mReward.mListCtrl.length() == 0 || pos_x == 0;
    if (isNewInfo) {
        cRewardInfo* pInfo = new (16u) cRewardInfo();
        const s32 height = pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_SELECT ? mReward.mItemOffset + mReward.mChoiceOffsetY : mReward.mItemOffset;
        pInfo->mTopPos = top_pos;
        pInfo->mBottomPos = list_pos + height;
        pInfo->mMouseTopPos = list_pos;
        pInfo->mMouseBottomPos = list_pos + mReward.mItemOffset;
        pInfo->mIconPosY = list_pos;
        mReward.mListCtrl.addInfo(pInfo);
        list_pos += height;
        top_pos = list_pos;
    }
    const u32 pos_y = mReward.mListCtrl.length() - 1;
    cRewardInfo* pInfo = getRewardInfo(pos_y);
    if (pInfo != nullptr) {
        cRewardInfoSub& info = pInfo->mInfo[pos_x];
        info.mItemId = pReward->m_unItemId;
        info.mNum = pReward->m_usNum;
        info.mUID = pReward->m_wstrUID;
        info.mIsHide = pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_RANDOM || pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_REPEAT || pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_CHARGE;
        info.mIsChoice = pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_SELECT;
        info.mPosX = pos_x;
        info.mPosY = pos_y;
        if (!info.mIsChoice) {
            rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(info.mItemId);
            if (pItemParam != nullptr && !(pItemParam->mFlag & 1)) {
                info.mIsCheck = true;
                info.mIsForceCheck = true;
            }
        }
        if (mReward.mQuestType == nQuest::QUEST_TYPE_END_CONTENTS && pReward->m_ucType == nQuest::QUEST_REWARD_TYPE_CHARGE) {
            info.mIsHide = false;
        } else if (info.mIsHide) {
            mReward.mIsFlash = true;
        }
        mReward.mInfo.add(&info);
        ++pInfo->mNum;
        ++count;
    }
}

void uGUIQuestReward::receiveItem() {
    const CDataRewardBoxRecord* pData = getData();
    CDataGetRewardBoxItem* pItem;
    GetRewardBoxItemVec& rewardVec = static_cast<sGUIExt*>(sGUI::getInstance())->getRewardItemVec();
    rewardVec.deleteAll(true);
    bool isSellAll = mReward.mInfo.length() != 0;
    mIsSellAll = isSellAll;
    if (pData) {
        for (u32 i = 0; i < mReward.mInfo.length(); i++) {
            cRewardInfoSub* pInfo = mReward.mInfo[i];
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(pInfo->mItemId);
            if (pInfo->mIsCheck || (!pInfo->mIsChoice && pParam && !(pParam->mFlag & (1 << rItemList::rItemParam::FLAG_TYPE_SELL)))) {
                pItem = new (16u) CDataGetRewardBoxItem(pInfo->mUID);
                rewardVec.add(pItem);
                mIsSellAll = false;
            }
        }
        sItemManager::cItemBag* pItemBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        if (pItemBag) {
            u32 type = mMode != 0;
            pItemBag->getRewardBoxItemsReq(pData->m_unListNo, rewardVec, type, &sGUIExt::callbackRewardReceive, static_cast<sGUIExt*>(sGUI::getInstance()));
            static_cast<sGUIExt*>(sGUI::getInstance())->orItemCBF(256);
        }
        isSellAll = mIsSellAll;
    }
    if (isSellAll) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 183);
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 210);
    }
}

void uGUIQuestReward::addCycleContentsAddRewardText(uGUISystemMsg* pSystemMsg, u32 reward_type) {
    if (pSystemMsg == nullptr) {
        return;
    }
    MtStringEx<128> str;
    MT_CTSTR get_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x19a);
    nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCycleContentsRewardItemPacket();
    if (pData == nullptr) {
        return;
    }
    const MtTypedArray<CDataCycleContentsExtraReward>& list = pData->m_CycleContentsExtraRewardList;
    for (u32 i = 0; i < list.length(); i++) {
        const CDataCycleContentsExtraReward* pList = list[i];
        if (pList != nullptr && pList->m_ucType == reward_type) {
            const MtTypedArray<CDataRewardAbility>& ability = pList->m_RewardAbilityList;
            for (u32 j = 0; j < ability.length(); j++) {
                const CDataRewardAbility* pAbility = ability[j];
                if (pAbility != nullptr) {
                    str.format("\n%s %s", static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pAbility->m_unAbilityNo), get_text);
                    pSystemMsg->addText(str.ptr(), -1);
                }
            }
        }
    }
}

const MtDTI& uGUIQuestReward::getDTI() const {
    return uGUIQuestReward::DTI;
}

const MtDTI& uGUIQuestReward::cListItem::getDTI() const {
    return uGUIQuestReward::cListItem::DTI;
}

const MtDTI& uGUIQuestReward::cRewardItem::getDTI() const {
    return uGUIQuestReward::cRewardItem::DTI;
}

uGUIQuestReward::stReward::stReward() : mpInstNull(nullptr), mpInstAnimMask(nullptr), mpInstAnimFlash(nullptr), mpInstAnimTitle(nullptr), mpInstAnimChoiceWindow(nullptr), mpObjMsgTitle(nullptr), mpObjMsgChoice(nullptr), mpObjMsgLimit(nullptr), mpObjMsgNotice(nullptr), mQuestType(nQuest::QUEST_TYPE_MAIN), mChoiceNum(0), mHeaderOffset(0), mItemOffset(0), mChoiceOffsetX(0), mChoiceOffsetY(0), mRewardOffset(0), mIsFlash(false) {
    mInfo.setAutoDelete(false);
}

const MtDTI& uGUIQuestReward::cRewardInfo::getDTI() const {
    return uGUIQuestReward::cRewardInfo::DTI;
}

__attribute__((weak)) void uGUIQuestReward::cRewardInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    DDON_STUB("uGUIQuestReward::cRewardInfo::addMouseTouchList")
    /* stub */
}

const MtDTI& uGUIQuestReward::cListInfo::getDTI() const {
    return uGUIQuestReward::cListInfo::DTI;
}

inline uGUIQuestReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::MyDTI uGUIQuestReward::DTI("uGUIQuestReward", &::uGUIBase::DTI, 40048ul, 0u, 0u);

inline uGUIQuestReward::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cListItem::MyDTI uGUIQuestReward::cListItem::DTI("uGUIQuestReward::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 664ul, 0u, 0u);

inline uGUIQuestReward::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cListInfo::MyDTI uGUIQuestReward::cListInfo::DTI("uGUIQuestReward::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

inline uGUIQuestReward::cRewardItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cRewardItem::MyDTI uGUIQuestReward::cRewardItem::DTI("uGUIQuestReward::cRewardItem", &::uGUIBase::cScrollListItemBase::DTI, 3008ul, 0u, 0u);

inline uGUIQuestReward::cRewardInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestReward::cRewardInfo::MyDTI uGUIQuestReward::cRewardInfo::DTI("uGUIQuestReward::cRewardInfo", &::uGUIBase::cScrollListInfoBase::DTI, 392ul, 0u, 0u);

template MtTypedArray<uGUIQuestReward::cRewardInfoSub>::~MtTypedArray();

template sItemManager::stRequest* sItemManager::cItemBag::getRewardBoxItemsReq<sGUIExt>(unsigned int, MtTypedArray<CDataGetRewardBoxItem>&, unsigned int, void(sGUIExt::*)(void*), void*);

