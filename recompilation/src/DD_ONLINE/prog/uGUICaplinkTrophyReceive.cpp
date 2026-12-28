// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkTrophyReceive.h"
#include "Protocol/PacketData/Common.h"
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
#include "cNetGameServer.h"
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
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUICaplinkTrophyReceive::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyReceive;
}

void* uGUICaplinkTrophyReceive::operator new(size_t sz, u32 align) {
    return uGUICaplinkTrophyReceive::getAllocator()->memAlloc(sz, align, uGUICaplinkTrophyReceive::DTI.getID());
}

MtObject* uGUICaplinkTrophyReceive::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyReceive::cListInfo;
}

MtObject* uGUICaplinkTrophyReceive::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkTrophyReceive::cListItem;
}

uGUICaplinkTrophyReceive::uGUICaplinkTrophyReceive() : uGUIBase(0u, false), mpGUIRes(nullptr), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mRequestFlag(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpButtonCtrl(nullptr), mpOwner(nullptr), mpSystemMsg(nullptr) {
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICaplinkTrophyReceive"), 0, false);
}

uGUICaplinkTrophyReceive::~uGUICaplinkTrophyReceive() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUICaplinkTrophyReceive::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkTrophyReceive::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_TROPHY_DETAIL_GUI"), 129u, 1456988741l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

void uGUICaplinkTrophyReceive::kill() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    this->uGUIBase::kill();
}

void uGUICaplinkTrophyReceive::move() {
    this->uGUIBase::move();
}

void uGUICaplinkTrophyReceive::updatePtr() {
    if (mpSystemMsg == nullptr) {
        return;
    }
    if (mpSystemMsg->isEnable()) {
        return;
    }
    mpSystemMsg = nullptr;
}

__attribute__((weak)) void uGUICaplinkTrophyReceive::setup() {
    DDON_STUB("uGUICaplinkTrophyReceive::setup")
    /* stub */
}

u32 uGUICaplinkTrophyReceive::evCtrlClose(cControl::Message* msg) {
    if ((mFlowId & 0xFFFFFFFEu) == 2) {
        setInputEvent(68u);
    }
    return 0;
}

void uGUICaplinkTrophyReceive::setupListItem(uGUIBase::cScrollListItemBase* pListItem, uGUIBase::cScrollListInfoBase* pListInfo, u32 index) {
    if (pListItem == nullptr || pListInfo == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    cListInfo* pInfo = static_cast<cListInfo*>(pListInfo);
    cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
    const cCaptrophyRelationData* pData = mpOwner->getCaptrophyRelationData(mContentId.ptr(), pInfo->mId);
    if (pData == nullptr) {
        return;
    }
    const cCaptrophyData& trophy = pData->mTrophy;
    setObjectMessage(pItem->mpObjMsgTrophyName, trophy.mName.ptr(), 0, false);
    const u32 msg_index = trophy.mComplete ? (trophy.mReceive ? 224 : 223) : 222;
    const MtColor color = trophy.mComplete ? (trophy.mReceive ? MtColor(141, 166, 91) : MtColor(163, 154, 114)) : MtColor(100, 100, 100);
    setObjectMessageColor(pItem->mpObjMsgStatus, getGMDMsg(msg_index, 0), color, 0, false);
    const bool isVisibleIcon = trophy.mComplete == true && !trophy.mReceive;
    cGUIUtility::setVisible(pItem->mpInstAnimStatusIcon, isVisibleIcon);
    const MtTypedArray<cCaptrophyRewardData>& reward_list = pData->mReward;
    for (u32 i = 0; i < 3; i++) {
        uGUIBase::cReferenceUIIconItem& icon = pItem->mItemIcon[i];
        const bool isDisp = i < reward_list.length();
        icon.setVisible(isDisp);
        if (isDisp) {
            const cCaptrophyRewardData* pReward = reward_list[i];
            if (pReward != nullptr) {
                icon.setIconFromId(getItemId(pReward->mRewardType, pReward->mRewardId));
                switch (pReward->mRewardType) {
                    case 1:
                    case 2:
                        icon.setNum(pReward->mRewardNum);
                        break;
                    case 3:
                        icon.clearNum();
                        break;
                    default:
                        break;
                }
            }
        }
    }
}

void uGUICaplinkTrophyReceive::hideListItem(uGUIBase::cScrollListItemBase* pListItem) {
    if (pListItem == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pListItem);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTrophyName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgStatus), "", 0u, false);
    if (pItem->mpInstAnimStatusIcon != nullptr) {
        pItem->mpInstAnimStatusIcon->setVisible(false);
    }
    (&pItem->mItemIcon[0])->setVisible(false);
    (&pItem->mItemIcon[1])->setVisible(false);
    (&pItem->mItemIcon[2])->setVisible(false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pListItem->mpInstBase), false);
}

u32 uGUICaplinkTrophyReceive::evCtrlDecide(cControl::Message* msg) {
    if (mpOwner != nullptr) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                const cCaptrophyRelationData* pData = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], pInfo->mId);
                if (pData != nullptr) {
                    if (mFlowId == 3) {
                        if (pData->mTrophy.mComplete == 1) {
                            setInputEvent(66u);
                            return 1;
                        }
                    } else {
                        if (mFlowId == 2) {
                            if (pData->mTrophy.mReceive == 0) {
                                setInputEvent(66u);
                                return 1;
                            }
                        }
                    }
                }
                return 0;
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

u32 uGUICaplinkTrophyReceive::evCtrlCancel(cControl::Message* msg) {
    if ((mFlowId & 0xFFFFFFFEu) == 2) {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUICaplinkTrophyReceive::evCtrlButton(cControl::Message* msg) {
    if (mFlowId != 3) {
        if (mFlowId == 2) {
            setFlowId(3u, false);
            if (mpOwner != nullptr) {
                if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                    if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                        cCaptrophyRelationData* t0 = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)));
                        if (t0 != nullptr) {
                            if (mFlowId == 3) {
                                if (t0->mTrophy.mComplete == 1) {
                                    setInputEvent(66u);
                                    return 1;
                                }
                            } else {
                                if (mFlowId == 2) {
                                    if (t0->mTrophy.mReceive == 0) {
                                        setInputEvent(66u);
                                        return 1;
                                    }
                                }
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    } else {
        if (mpOwner != nullptr) {
            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                    cCaptrophyRelationData* t0 = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)));
                    if (t0 != nullptr) {
                        if (mFlowId == 3) {
                            if (t0->mTrophy.mComplete == 1) {
                                setInputEvent(66u);
                                return 1;
                            }
                        } else {
                            if (mFlowId == 2) {
                                if (t0->mTrophy.mReceive == 0) {
                                    setInputEvent(66u);
                                    return 1;
                                }
                            }
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}

void uGUICaplinkTrophyReceive::setupCompleteNum() {
    if (mpOwner != nullptr) {
        const cCaptrophyContentData* pData = mpOwner->getCaptrophyContentData(mContentId.mStr);
        u32 total = 0;
        u32 num = 0;
        u32 receive = 0;
        mpOwner->getCaptrophyCompleteNum(pData, num, total, receive);
        mTempStr.format("%d/%d", num, total);
        setObjectMessage(mMain.mpObjMsgCompleteNum, mTempStr.mStr, 0, false);
        f32 frame = receive < num ? 1.0f : num < total ? 0.0f : 2.0f;
        cGUIUtility::setCurrentFrame(mMain.mpInstAnimStatusIcon, frame, true);
        cGUIUtility::setVisible(mMain.mpInstAnimStatusIcon, true);
    }
}

void uGUICaplinkTrophyReceive::setFlowId(u32 flow_id, bool is_init) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->mCtrlF = mpButtonCtrl->mCtrlF | 8u;
    }
    mList.mListCtrl.setEnableKey(false);
    (&mDetail.mButton)->setFocus(false);
    switch (mFlowId - 2u) {
        case 0:
        {
            if (mpDecideCtrl == nullptr) {
                if (mpCancelCtrl == nullptr) {
                    mList.mListCtrl.setEnableKey(true);
                    mList.mListCtrl.mIsDecide = false;
                    mList.mListCtrl.setListFocus(false);
                    if (!is_init) {
                        setupDetail();
                    } else {
                        setupList();
                        setupDetail();
                    }
                } else {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.setEnableKey(true);
                    mList.mListCtrl.mIsDecide = false;
                    mList.mListCtrl.setListFocus(false);
                    if (!is_init) {
                        setupDetail();
                    } else {
                        setupList();
                        setupDetail();
                    }
                }
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                if (mpCancelCtrl == nullptr) {
                    mList.mListCtrl.setEnableKey(true);
                    mList.mListCtrl.mIsDecide = false;
                    mList.mListCtrl.setListFocus(false);
                    if (!is_init) {
                        setupDetail();
                    } else {
                        setupList();
                        setupDetail();
                    }
                } else {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.setEnableKey(true);
                    mList.mListCtrl.mIsDecide = false;
                    mList.mListCtrl.setListFocus(false);
                    if (!is_init) {
                        setupDetail();
                    } else {
                        setupList();
                        setupDetail();
                    }
                }
            }
            break;
        }
        case 1:
        {
            if (mpDecideCtrl == nullptr) {
                if (mpCancelCtrl == nullptr) {
                    mList.mListCtrl.mIsDecide = true;
                    mList.mListCtrl.setListFocus(false);
                    (&mDetail.mButton)->setFocus(true);
                } else {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.mIsDecide = true;
                    mList.mListCtrl.setListFocus(false);
                    (&mDetail.mButton)->setFocus(true);
                }
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                if (mpCancelCtrl == nullptr) {
                    mList.mListCtrl.mIsDecide = true;
                    mList.mListCtrl.setListFocus(false);
                    (&mDetail.mButton)->setFocus(true);
                } else {
                    mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                    mList.mListCtrl.mIsDecide = true;
                    mList.mListCtrl.setListFocus(false);
                    (&mDetail.mButton)->setFocus(true);
                }
            }
            break;
        }
        case 2:
        {
            setupConfirm();
            break;
        }
        case 3:
        {
            setupNotice();
            break;
        }
        case 4:
        {
            unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
            if ((t0 & 18439u) != 18434) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyReceive::updateExit);
            } else {
                callbackChangeVisibleTrueToFalse();
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkTrophyReceive::updateExit);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICaplinkTrophyReceive::updateMove() {
    if (mFlowId == FLOW_CONFIRM) {
        updateConfirm();
    } else if (mFlowId == FLOW_NOTICE) {
        updateNotice();
    }
    mMain.mIcon.update();
    mMain.mClose.update();
    mList.mListCtrl.update(getDeltaTime());
    for (u32 i = 0; i < stList::item_num; ++i) {
        for (u32 j = 0; j < cListItem::reward_num; ++j) {
            mList.mList[i].mItemIcon[j].update();
        }
    }
    mDetail.mButton.update();
    for (u32 i = 0; i < stDetail::reward_num; ++i) {
        mDetail.mReward[i].mIcon.update();
    }
}

void uGUICaplinkTrophyReceive::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkTrophyReceive::updateConfirm() {
    DDON_STUB("uGUICaplinkTrophyReceive::updateConfirm")
    /* stub */
}

void uGUICaplinkTrophyReceive::setupList() {
    mList.mListCtrl.clearInfo();
    s32 list_pos = 0;
    if (mpOwner != nullptr) {
        const cCaptrophyContentData* pData = mpOwner->getCaptrophyContentData(mContentId.ptr());
        if (pData != nullptr) {
            const MtTypedArray<cCaptrophyRelationData>& list = pData->mTrophy;
            for (u32 i = 0; i < list.length(); i++) {
                const cCaptrophyRelationData* pList = list[i];
                if (pList != nullptr) {
                    cListInfo* pInfo = new (16u) cListInfo;
                    pInfo->mTopPos = static_cast<f32>(list_pos);
                    pInfo->mBottomPos = static_cast<f32>(list_pos + mVar.mParam_ofst_list_y);
                    pInfo->mId = pList->mTrophy.mId;
                    mList.mListCtrl.addInfo(pInfo);
                    list_pos += mVar.mParam_ofst_list_y;
                }
            }
        }
    }
    const u32 select_pos = mList.mListCtrl.getListPos();
    const f32 scroll_pos = mList.mListCtrl.getSliderPos();
    mList.mListCtrl.setupList(mList.mpInstAnimMask, 4, 2, 3, select_pos, scroll_pos, true);
    mList.mListCtrl.setMsgEventFunc(&uGUICaplinkTrophyReceive::evCtrlScrl);
}

void uGUICaplinkTrophyReceive::setupDetail() {
    if (mpOwner == nullptr) {
        return;
    }
    cListInfo* pInfo = getListInfo();
    if (pInfo == nullptr) {
        return;
    }
    const cCaptrophyRelationData* pData = mpOwner->getCaptrophyRelationData(mContentId.ptr(), pInfo->mId);
    if (pData == nullptr) {
        return;
    }
    const cCaptrophyData& trophy = pData->mTrophy;
    setObjectMessage(mDetail.mpObjMsgTrophyName, trophy.mName.ptr(), 0, false);
    cGUIUtility::setVisible(mDetail.mpInstAnimStamp, trophy.mComplete == 1 && trophy.mReceive == 1);
    setObjectMessage(mDetail.mpObjMsgDifficulty, getGMDMsg(226, 0), 0, false);
    for (s32 i = 0; i < 10; i++) {
        const bool isDisp = i < trophy.mDifficulty;
        cGUIInstAnimation* pInstAnim = mDetail.mpInstAnimStar[i];
        cGUIUtility::setExecuteTree(pInstAnim, isDisp);
        cGUIUtility::setVisible(pInstAnim, isDisp);
    }
    setObjectMessage(mDetail.mpObjMsgCaptionTitle, getGMDMsg(227, 0), 0, false);
    setObjectMessage(mDetail.mpObjMsgCaption, trophy.mText.ptr(), 0, false);
    const s32 line_num = cGUIUtility::getMsgLineNum(mDetail.mpObjMsgCaption);
    const f32 dist = static_cast<f32>((line_num - 1) * mVar.mParam_ofst_caption_y);
    cGUIUtility::setSizeY(mDetail.mpObjTexCaptionBG, mDetail.mCaptionBGDefaultSize + dist);
    cGUIUtility::setPosY(mDetail.mpObjTexCaptionBottom, mDetail.mCaptionBottomDefaultPos + dist);
    setObjectMessage(mDetail.mpObjMsgReward, getGMDMsg(228, 0), 0, false);
    const f32 pos = mDetail.mTopOffset + mVar.mParam_size_difficulty_y + mVar.mParam_size_caption_y + line_num * mVar.mParam_ofst_caption_y;
    cGUIUtility::setPosY(mDetail.mpInstNullReward, pos);
    const MtTypedArray<cCaptrophyRewardData>& reward_list = pData->mReward;
    for (u32 i = 0; i < 3; i++) {
        stReward& reward = mDetail.mReward[i];
        const bool isDisp = i < reward_list.length();
        cGUIUtility::setExecuteTree(reward.mpInstNull, isDisp);
        cGUIUtility::setVisible(reward.mpInstNull, isDisp);
        if (!isDisp) {
            continue;
        }
        const cCaptrophyRewardData* pReward = reward_list[i];
        if (pReward == nullptr) {
            continue;
        }
        const u32 item_id = getItemId(pReward->mRewardType, pReward->mRewardId);
        reward.mIcon.setIconFromId(item_id);
        switch (pReward->mRewardType) {
        case 1:
            if (pReward->mRewardId == 1 || pReward->mRewardId == 2 || pReward->mRewardId == 3 || pReward->mRewardId == 5) {
                MtString str;
                cGUIUtility::makePointString(pReward->mRewardNum, pReward->mRewardId, str, false);
                setObjectMessage(reward.mpObjMsg, str.ptr(), 0, false);
                break;
            }
        case 2: {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
            if (pParam != nullptr) {
                mTempStr.format("%s %s %d", pParam->getItemName(), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 109), pReward->mRewardNum);
                setObjectMessage(reward.mpObjMsg, mTempStr.ptr(), 0, false);
            }
            break;
        }
        case 3: {
            MT_CTSTR name = cGUIUtility::GetChargeCourseName(pReward->mRewardId);
            if (pReward->mRewardNum == 0) {
                mTempStr = name;
            } else {
                const s32 days = pReward->mRewardNum / 24;
                if (pReward->mRewardNum < 24 && pReward->mRewardNum > -24) {
                    mTempStr.format("%s %s%d%s%s", name, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 34), pReward->mRewardNum, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 60), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 35));
                } else {
                    mTempStr.format("%s %s%d%s%s", name, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 34), days, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 61), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 35));
                }
            }
            setObjectMessage(reward.mpObjMsg, mTempStr.ptr(), 0, false);
            break;
        }
        }
    }
    if (trophy.mReceive == 0) {
        mDetail.mButton.setMessage(getGMDMsg(225, 0));
        mDetail.mButton.setEnable(trophy.mComplete == 1);
        mDetail.mButton.setVisible(true);
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->setFocus(true);
        }
    } else {
        setObjectMessage(mDetail.mpObjMsgPeriod, "", 0, false);
        mDetail.mButton.setVisible(false);
        if (mpButtonCtrl != nullptr) {
            mpButtonCtrl->setFocus(false);
        }
    }
}

void uGUICaplinkTrophyReceive::setupConfirm() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 230u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(0, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 230u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(0, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUICaplinkTrophyReceive::setupNotice() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    
    mpSystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(mpSystemMsg) + 0x1d64) = 0;
    mpSystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 220u), -1);
    
    sUnit* t1 = sUnit::getInstance();
    MOVE_LINE t2 = static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine()));
    t1->addBottom(t2, mpSystemMsg, getUnitGroup());
    uGUISystemMsg* t3 = mpSystemMsg;
    t3->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
    setupCompleteNum();
}

void uGUICaplinkTrophyReceive::moveInput() {
    if ((mFlowId & 0xFFFFFFFEu) != 2) {
        return;
    }
    mMain.mClose.execute();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mList.mListCtrl.executeCtrl();
}

void uGUICaplinkTrophyReceive::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        if (mFlowId == 2) {
            setupDetail();
        }
    } else {
        if (getInputEvent() != 68) {
            if (getInputEvent() == 67) {
                if (mFlowId == 3) {
                    setFlowId(2u, false);
                } else {
                    if (mFlowId == 2) {
                        setFlowId(6u, false);
                    }
                }
            } else {
                if (getInputEvent() == 66) {
                    if (mFlowId == 3) {
                        setFlowId(4u, false);
                    } else {
                        if (mFlowId == 2) {
                            setFlowId(3u, false);
                        }
                    }
                }
            }
        } else {
            setFlowId(6u, false);
        }
    }
}

bool uGUICaplinkTrophyReceive::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->reason == nGUIExt::MOUSE_MCLICK) {
            if (mFlowId == 3) {
                setFlowId(2u, false);
            }
            return true;
        } else {
            if (msg->reason == nGUIExt::MOUSE_LCLICK) {
                if (mFlowId == 3) {
                    setFlowId(2u, false);
                    mList.mListCtrl.setListPos(false);
                    if (mFlowId == 2) {
                        setupDetail();
                    }
                    if (mpOwner != nullptr) {
                        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                            if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                                cCaptrophyRelationData* t0 = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)));
                                if (t0 != nullptr) {
                                    if (mFlowId == 3) {
                                        if (t0->mTrophy.mComplete == 1) {
                                            setInputEvent(66u);
                                        }
                                    } else {
                                        if (mFlowId == 2) {
                                            if (t0->mTrophy.mReceive == 0) {
                                                setInputEvent(66u);
                                            }
                                        }
                                    }
                                }
                                return false;
                            }
                        }
                    }
                    return false;
                } else {
                    if (mFlowId == 2) {
                        mList.mListCtrl.setListPos(false);
                        if (mFlowId == 2) {
                            setupDetail();
                        }
                        if (mpOwner != nullptr) {
                            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                                    cCaptrophyRelationData* t1 = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 40)));
                                    if (t1 != nullptr) {
                                        if (mFlowId == 3) {
                                            if (t1->mTrophy.mComplete == 1) {
                                                setInputEvent(66u);
                                            }
                                        } else {
                                            if (mFlowId == 2) {
                                                if (t1->mTrophy.mReceive == 0) {
                                                    setInputEvent(66u);
                                                }
                                            }
                                        }
                                    }
                                    return false;
                                }
                            }
                        }
                        return false;
                    } else {
                        return true;
                    }
                }
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

bool uGUICaplinkTrophyReceive::requestReceiveReward() {
    bool ret = false;
    if (mpOwner) {
        cListInfo* pInfo = getListInfo();
        if (pInfo) {
            MtTypedArray<CDataCommonU32> req_list;
            req_list.add(new (16u) CDataCommonU32(pInfo->mId));
            ret = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqGetCaplinkAchieveReward(mContentId.ptr(), req_list);
            req_list.deleteAll(true);
        }
    }
    return ret;
}

void uGUICaplinkTrophyReceive::callbackReceiveReward() {
    if (mpOwner != nullptr) {
        if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
            cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
            if (pInfo != nullptr) {
                cCaptrophyRelationData* pData = mpOwner->getCaptrophyRelationData(&mContentId.mStr[0], pInfo->mId);
                if (pData != nullptr) {
                    pData->mTrophy.mReceive = 1;
                }
                mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
                setFlowId(mFlowIdNext, false);
            } else {
                mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
                setFlowId(mFlowIdNext, false);
            }
        } else {
            mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
            setFlowId(mFlowIdNext, false);
        }
    } else {
        mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
        setFlowId(mFlowIdNext, false);
    }
}

const MtDTI& uGUICaplinkTrophyReceive::getDTI() const {
    return uGUICaplinkTrophyReceive::DTI;
}

const MtDTI& uGUICaplinkTrophyReceive::cListItem::getDTI() const {
    return uGUICaplinkTrophyReceive::cListItem::DTI;
}

const MtDTI& uGUICaplinkTrophyReceive::cListInfo::getDTI() const {
    return uGUICaplinkTrophyReceive::cListInfo::DTI;
}

inline uGUICaplinkTrophyReceive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyReceive::MyDTI uGUICaplinkTrophyReceive::DTI("uGUICaplinkTrophyReceive", &::uGUIBase::DTI, 16864ul, 0u, 0u);

inline uGUICaplinkTrophyReceive::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyReceive::cListInfo::MyDTI uGUICaplinkTrophyReceive::cListInfo::DTI("uGUICaplinkTrophyReceive::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUICaplinkTrophyReceive::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkTrophyReceive::cListItem::MyDTI uGUICaplinkTrophyReceive::cListItem::DTI("uGUICaplinkTrophyReceive::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 1280ul, 0u, 0u);

