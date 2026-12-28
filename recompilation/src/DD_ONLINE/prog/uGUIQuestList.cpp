// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "cNetGameServer.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIMap.h"
#include "uGUIPopDetail01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nGUIExt {
static const u32 QUEST_TYPE_MSG_ID[5] = {
    20,
    21,
    22,
    22,
    22,
};
}

MtObject* uGUIQuestList::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList;
}

void* uGUIQuestList::operator new(size_t sz, u32 align) {
    return uGUIQuestList::getAllocator()->memAlloc(sz, align, uGUIQuestList::DTI.getID());
}

MtObject* uGUIQuestList::cDetailInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cDetailInfo;
}

MtObject* uGUIQuestList::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListItem;
}

MtObject* uGUIQuestList::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListInfo;
}

uGUIQuestList::uGUIQuestList() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mFlowId(FLOW_NONE), mCmdResult(CMD_NONE), mRequestScheduleId(nQuest::INVALID_SCHEDULE_ID), mIsAutoOpen(false), mIsOpenPartyList(false), mDrawItemId(0u), mSelectItemId(0u), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpListCtrl(nullptr), mpTabCtrl(nullptr), mpInfoUDCtrl(nullptr), mpInfoMenuCtrl(nullptr), mpInfoRewardCtrl(nullptr), mUpdateTimer(0.0f), mpSystemMsg(nullptr), mpPopDetail(nullptr), mpMap(nullptr), mGuideBit(GUIDE_DECIDE), mIsFirstSetup(false) {
    for (u32 i = 0; i < QUEST_UI_DISP_TYPE_LIST_NUM; i++) {
        mIndexList[i].setAutoDelete(true);
    }
    memset(mTblGuide, 0, sizeof(mTblGuide));
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(10u, 1u);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestList"), 0u, false);
    setOpenSE(34u);
}

uGUIQuestList::~uGUIQuestList() {
    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(0u, 0u);
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFlowId", &mFlowId, 1u, 0u);
}

bool uGUIQuestList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_QUEST_LOG_GUI"), 129u, 1466062348l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIQuestList::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->kill();
        mpSystemMsg = nullptr;
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->kill();
        mpPopDetail = nullptr;
    }
    if (mpMap != nullptr) {
        mpMap->kill();
        mpMap = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUIQuestList::updatePtr() {
    if (mpSystemMsg != nullptr) {
        if (!mpSystemMsg->isEnable()) {
            mpSystemMsg = nullptr;
        }
    }
    if (mpPopDetail != nullptr) {
        if (!mpPopDetail->isEnable()) {
            mpPopDetail = nullptr;
        }
    }
    if (mpMap == nullptr) {
        return;
    }
    if (mpMap->isEnable()) {
        return;
    }
    mpMap = nullptr;
}

void uGUIQuestList::setup() {
    uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11), true);
    setPlay(true);
    mVar.param_questlist = getVariableInitParamS32FromId(1);
    mVar.param_questheader = getVariableInitParamS32FromId(2);
    mVar.param_scroll = getVariableInitParamS32FromId(9);
    mVar.param_bonusicon = getVariableInitParamS32FromId(10);
    mVar.param_selectreward = getVariableInitParamS32FromId(12);
    mVar.param_goal = getVariableInitParamS32FromId(14);
    mVar.param_cr_list_x = getVariableInitParamS32FromId(16);
    mVar.param_tab = getVariableInitParamS32FromId(17);
    mVar.param_size_questimg = getVariableInitParamS32FromId(19);
    mVar.param_size_goalbase = getVariableInitParamS32FromId(20);
    mVar.param_ofst_goalbase = getVariableInitParamS32FromId(21);
    mVar.param_size_caption = getVariableInitParamS32FromId(22);
    mVar.param_ofst_caption = getVariableInitParamS32FromId(23);
    mVar.param_size_progress = getVariableInitParamS32FromId(24);
    mVar.param_size_rewardheadr = getVariableInitParamS32FromId(25);
    mVar.param_size_reward = getVariableInitParamS32FromId(26);
    mVar.param_size_reward0 = getVariableInitParamS32FromId(27);
    mVar.param_spacing_reward = getVariableInitParamS32FromId(28);
    mVar.param_size_goalbase01 = getVariableInitParamS32FromId(29);
    mVar.param_size_progress01 = getVariableInitParamS32FromId(30);
    mVar.param_size_questlv = getVariableInitParamS32FromId(31);
    mVar.param_size_selectreward = getVariableInitParamS32FromId(32);
    mVar.param_bonus_list_y = getVariableInitParamS32FromId(33);
    mVar.param_bonus_title_y = getVariableInitParamS32FromId(35);
    mVar.param_bonus_line_y = getVariableInitParamS32FromId(36);
    mVar.param_bonus_margin = getVariableInitParamS32FromId(37);
    mVar.param_charges_size_x = getVariableInitParamS32FromId(38);
    cGUIInstance* pInst;
    setVisible(false);
    mIsFirstSetup = true;
    applyCast(mMain.mpInstNull, getInstance(260, false));
    applyCast(mMain.mpInstAnimWindowFrame, getInstance(39, false));
    pInst = getInstance(6, false);
    applyCast(mMain.mpObjMsgTitle, getObjectFromId(pInst, 2));
    applyCast(mMain.mpObjMsgSubTitle, getObjectFromId(pInst, 10));
    setInstanceVisible(321, false);
    static_cast<sGUIExt*>(sGUI::getInstance())->addDataChargesHUD(7, 8, nullptr);
    mMain.mGuide.setup(this, getInstance(8, false), 0.0f);
    mMain.mClose.setup(this, getInstance(265, false), static_cast<uGUIBase::cReferenceUICloseBtn::CloseFunc>(&uGUIQuestList::evCtrlClose));
    const uGUIBase::cReferenceUIBtnGuide::stGuideBtnData guide[5] = {
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_DECIDE),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getMsg(13), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(nKeyCustom::KEY_CUSTOM_UI_X, false, getMsg(33), "", nGUIExt::ICONTAGKB_2WAY),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU),
        uGUIBase::cReferenceUIBtnGuide::stGuideBtnData(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_TOGGLE),
    };
    for (u32 i = 0; i < 5; i++) {
        mTblGuide[i].copy(guide[i]);
    }
    mMain.mGuide.setGuideTable(mTblGuide);
    pInst = getInstance(267, false);
    applyCast(mList.mpObjMsgOrder, getObjectFromId(pInst, 3));
    applyCast(mList.mpObjMsgOrderNum, getObjectFromId(pInst, 2));
    mList.mOrderNumDefColor = cGUIUtility::getColor(mList.mpObjMsgOrderNum);
    applyCast(mList.mpInstAnimMask, getInstance(15, false));
    mList.mHeadHeight = mVar.param_questheader - mVar.param_questlist;
    mList.mListHeight = mVar.param_questlist;
    {
        cGUIInstNull* pInstOrigin = static_cast<cGUIInstNull*>(getInstance(353, false));
        for (u32 i = 0; i < 10; i++) {
            stListHead& head = mList.mHead[i];
            if (i == 0) {
                applyCast(head.mpInstNull, pInstOrigin);
                applyCast(head.mpInstAnim, getInstance(16, false));
                head.mCharge.setup(this, getInstance(322, false), 0);
            } else {
                applyCast(head.mpInstNull, pInstOrigin != nullptr ? ManageDuplicateAuto(pInstOrigin) : nullptr);
                if (head.mpInstNull != nullptr) {
                    setInstanceExecuteTree(head.mpInstNull, true);
                    applyCast(head.mpInstAnim, head.mpInstNull->getDuplicateInstanceFromId(16));
                    head.mCharge.setup(this, head.mpInstNull->getDuplicateInstanceFromId(322), 0);
                }
            }
            applyCast(head.mpObjMsg, getObjectFromId(head.mpInstAnim, 2));
        }
    }
    {
        cGUIInstNull* pInstOrigin = static_cast<cGUIInstNull*>(getInstance(19, false));
        for (u32 i = 0; i < 20; i++) {
            cListItem& item = mList.mListItem[i];
            if (i == 0) {
                applyCast(item.mpInstBase, pInstOrigin);
                applyCast(item.mpInstFocus, getInstance(11, false));
                item.mQuestIcon.setup(this, getInstance(283, false));
                applyCast(item.mpInstAnimIconClear, getInstance(355, false));
            } else {
                applyCast(item.mpInstBase, pInstOrigin != nullptr ? ManageDuplicateAuto(pInstOrigin) : nullptr);
                if (item.mpInstBase != nullptr) {
                    setInstanceExecuteTree(item.mpInstBase, true);
                    applyCast(item.mpInstFocus, item.mpInstBase->getDuplicateInstanceFromId(11));
                    item.mQuestIcon.setup(this, item.mpInstBase->getDuplicateInstanceFromId(283));
                    applyCast(item.mpInstAnimIconClear, item.mpInstBase->getDuplicateInstanceFromId(355));
                }
            }
            applyCast(item.mpObjMsgLv, getObjectFromId(item.mpInstFocus, 10));
            applyCast(item.mpObjMsgLvVal, getObjectFromId(item.mpInstFocus, 11));
            applyCast(item.mpObjMsgTitle, getObjectFromId(item.mpInstFocus, 2));
            item.mQuestIcon.setSize(uGUIBase::cReferenceUIIconQuest::SIZE_SMALL);
            item.mQuestIcon.setVisible(false);
            cGUIUtility::setVisible(item.mpInstAnimIconClear, false);
            item.mpInstMouseCollision = item.mpInstFocus;
            item.setFocusInstance(item.mpInstFocus, 1, 4, 5, 7);
            mList.mListCtrl.addItem(&item);
        }
    }
    mList.mToggle.setup(this, getInstance(268, false), 0, 2, 1, getMsg(18));
    cControl* pCtrl = mList.mToggle.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIQuestList::evCtrlToggle, nGUIExt::MOUSE_LCLICK, nullptr);
        pCtrl->setMessageEvent(&uGUIQuestList::evCtrlToggle, nGUIExt::TRG_DECIDE, nullptr);
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge()) {
        if (mList.mToggle.getCtrl() != nullptr) {
            mList.mToggle.getCtrl()->setFocus(false);
        }
    }
    const MtFloat2 size(mVar.param_cr_list_x, mVar.param_questlist);
    mList.mCursor.setup(this, getInstance(169, false), size, size.y);
    mList.mCursor.setPosPointerReqAuto(false);
    {
        cGUIInstance* pInstScrollBar = getInstance(4, false);
        cGUIInstance* pInstNullScroll = getInstance(17, false);
        cGUIObject* pObjWheelArea = getObjectFromId(mList.mpInstAnimMask, 2);
        mList.mListCtrl.mpOwner = this;
        mList.mListCtrl.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIQuestList::setupListItem);
        mList.mListCtrl.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIQuestList::hideListItem);
        mList.mListCtrl.uGUIBase::cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
        if (pInstScrollBar != nullptr) {
            pInstScrollBar->setVisible(false);
        }
    }
    applyCast(mInfo.mpInstNullInfo, getInstance(313, false));
    applyCast(mInfo.mpInstNullBns, getInstance(213, false));
    applyCast(mInfo.mpInstNullDetail, getInstance(214, false));
    applyCast(mInfo.mpInstNullCmd, getInstance(138, false));
    applyCast(mInfo.mpInstNullImage, getInstance(300, false));
    applyCast(mInfo.mpInstNullRecommend, getInstance(296, false));
    applyCast(mInfo.mpInstNullAdvance, getInstance(207, false));
    applyCast(mInfo.mpInstNullCaption, getInstance(301, false));
    applyCast(mInfo.mpInstNullProgress, getInstance(262, false));
    applyCast(mInfo.mpInstNullPointHeader, getInstance(304, false));
    applyCast(mInfo.mpInstNullPoint, getInstance(106, false));
    applyCast(mInfo.mpInstNullAreaPoint, getInstance(271, false));
    applyCast(mInfo.mpInstNullReward, getInstance(206, false));
    applyCast(mInfo.mpInstNullBonus, getInstance(318, false));
    applyCast(mInfo.mpObjPolyMask, getObjectFromId(44, 2));
    applyCast(mInfo.mpObjMsgTitle, getObjectFromId(46, 2));
    applyCast(mInfo.mpInstAnimEmblem, getInstance(145, false));
    applyCast(mInfo.mpInstNullClanPoint, mInfo.mpInstNullAreaPoint != nullptr ? ManageDuplicateAuto(mInfo.mpInstNullAreaPoint) : nullptr);
    applyCast(mInfo.mpInstNullClanClearNum, mInfo.mpInstNullProgress != nullptr ? ManageDuplicateAuto(mInfo.mpInstNullProgress) : nullptr);
    applyCast(mInfo.mpInstAnimIconClear, getInstance(356, false));
    cGUIUtility::setVisible(mInfo.mpInstAnimIconClear, false);
    setupMenuItem(mInfo.mMenu[0], getInstance(146, false), 0.0f);
    setupMenuItem(mInfo.mMenu[1], getInstance(315, false), 1.0f);
    setupMenuItem(mInfo.mMenu[2], getInstance(314, false), 2.0f);
    applyCast(mInfo.mRecom.mpInstAnim, getInstance(47, false));
    applyCast(mInfo.mRecom.mpObjMsg, getObjectFromId(mInfo.mRecom.mpInstAnim, 5));
    applyCast(mInfo.mRecom.mpObjMsgLv, getObjectFromId(mInfo.mRecom.mpInstAnim, 6));
    applyCast(mInfo.mRecom.mpObjMsgLvVal, getObjectFromId(mInfo.mRecom.mpInstAnim, 7));
    applyCast(mInfo.mpObjMsgId, getObjectFromId(48, 2));
    applyCast(mInfo.mpObjMsgNotice, getObjectFromId(311, 3));
    pInst = getInstance(49, false);
    applyCast(mInfo.mpObjMsgPeriod, getObjectFromId(pInst, 2));
    applyCast(mInfo.mpObjTexPeriod, getObjectFromId(pInst, 4));
    mInfo.mTab.setup(this, getInstance(259, false), 2, mVar.param_tab, uGUIBase::cReferenceUITab::ALIGN_CENTER);
    {
        cGUIInstance* pInstScrollBar = getInstance(147, false);
        cGUIInstance* pInstNullScroll = getInstance(57, false);
        cGUIObject* pObjWheelArea = mInfo.mpObjPolyMask;
        mInfo.mScrollCtrl.mpOwner = this;
        mInfo.mScrollCtrl.mpSetupFunc = static_cast<uGUIBase::cScrollList::SetupFunc>(&uGUIQuestList::setupDetailItem);
        mInfo.mScrollCtrl.mpHideFunc = static_cast<uGUIBase::cScrollList::HideFunc>(&uGUIQuestList::hideDetailItem);
        mInfo.mScrollCtrl.uGUIBase::cScrollCtrl::setup(this, pInstScrollBar, pInstNullScroll, pObjWheelArea);
        if (pInstScrollBar != nullptr) {
            pInstScrollBar->setVisible(false);
        }
    }
    for (u32 i = 0; i < 20; i++) {
        mInfo.mScrollCtrl.addItem(&mInfo.mListItem[i]);
    }
    applyCast(mInfo.mImage.mpInstAnim, getInstance(166, false));
    applyCast(mInfo.mImage.mpObjTex, getObjectFromId(mInfo.mImage.mpInstAnim, 2));
    applyCast(mInfo.mCaption.mpInstAnim, getInstance(52, false));
    applyCast(mInfo.mCaption.mpObjMsgClient, getObjectFromId(mInfo.mCaption.mpInstAnim, 4));
    applyCast(mInfo.mCaption.mpObjMsg, getObjectFromId(mInfo.mCaption.mpInstAnim, 2));
    applyCast(mInfo.mCaption.mpObjTexBg, getObjectFromId(mInfo.mCaption.mpInstAnim, 9));
    applyCast(mInfo.mCaption.mpObjTexBottom, getObjectFromId(mInfo.mCaption.mpInstAnim, 12));
    applyCast(mInfo.mCaption.mpObjNull, getObjectFromId(mInfo.mCaption.mpInstAnim, 10));
    mInfo.mCaption.mDefaultBgSize = cGUIUtility::getSize(mInfo.mCaption.mpObjTexBg).y;
    mInfo.mCaption.mDefaultBottomPos = cGUIUtility::getPosY(mInfo.mCaption.mpObjTexBottom);
    setupProgressItem(mInfo.mAdvance, getInstance(55, false), getInstance(302, false));
    setupProgressItem(mInfo.mNowProgress, getInstance(263, false), getInstance(303, false));
    for (u32 i = 0; i < 10; i++) {
        stProgress& progress = mInfo.mProgress[i];
        if (i == 0) {
            setupProgressItem(progress, mInfo.mNowProgress.mpInstAnim, nullptr);
        } else {
            setupProgressItem(progress, mInfo.mNowProgress.mpInstAnim != nullptr ? ManageDuplicateAuto(mInfo.mNowProgress.mpInstAnim) : nullptr, nullptr);
            setInstAddPosY(progress.mpInstAnim, mVar.param_size_progress01 * i);
        }
    }
    stReward& reward = mInfo.mReward;
    pInst = getInstance(279, false);
    applyCast(reward.mpObjTexIcon, getObjectFromId(pInst, 3));
    applyCast(reward.mpObjMsgHeader, getObjectFromId(pInst, 2));
    pInst = getInstance(104, false);
    applyCast(reward.mpObjMsgXP, getObjectFromId(pInst, 14));
    applyCast(reward.mpObjMsgXPVal, getObjectFromId(pInst, 13));
    applyCast(reward.mpObjMsgGold, getObjectFromId(pInst, 11));
    applyCast(reward.mpObjMsgGoldVal, getObjectFromId(pInst, 10));
    applyCast(reward.mpObjMsgRim, getObjectFromId(pInst, 7));
    applyCast(reward.mpObjMsgRimVal, getObjectFromId(pInst, 4));
    pInst = getInstance(280, false);
    applyCast(reward.mpObjMsgAreaName, getObjectFromId(pInst, 15));
    applyCast(reward.mpObjMsgAreaPt, getObjectFromId(pInst, 14));
    applyCast(reward.mpObjMsgAreaPtVal, getObjectFromId(pInst, 13));
    setInstanceExecuteTree(mInfo.mpInstNullClanPoint, true);
    setInstanceExecuteTree(mInfo.mpInstNullClanClearNum, true);
    pInst = mInfo.mpInstNullClanPoint->getDuplicateInstanceFromId(280);
    applyCast(reward.mpObjMsgClanPtLabel, getObjectFromId(pInst, 15));
    applyCast(reward.mpObjMsgClanPt, getObjectFromId(pInst, 14));
    applyCast(reward.mpObjMsgClanPtVal, getObjectFromId(pInst, 13));
    pInst = mInfo.mpInstNullClanClearNum->getDuplicateInstanceFromId(303);
    applyCast(reward.mpObjMsgClanClearNum, getObjectFromId(pInst, 2));
    applyCast(reward.mpObjTexIconClanClearNum, getObjectFromId(pInst, 3));
    pInst = mInfo.mpInstNullClanClearNum->getDuplicateInstanceFromId(263);
    applyCast(reward.mpObjMsgClanClearHeader, getObjectFromId(pInst, 7));
    applyCast(reward.mpInstAnimSelectBox[0], getInstance(148, false));
    applyCast(reward.mpObjMsgSelectReward, getObjectFromId(reward.mpInstAnimSelectBox[0], 12));
    applyCast(reward.mpInstAnimSelectBox[1], reward.mpInstAnimSelectBox[0] != nullptr ? ManageDuplicateAuto(reward.mpInstAnimSelectBox[0]) : nullptr);
    applyCast(reward.mpObjMsgRandomReward, getObjectFromId(reward.mpInstAnimSelectBox[1], 12));
    applyCast(reward.mpInstAnimSelectBox[2], reward.mpInstAnimSelectBox[0] != nullptr ? ManageDuplicateAuto(reward.mpInstAnimSelectBox[0]) : nullptr);
    applyCast(reward.mpObjMsgRandomReward, getObjectFromId(reward.mpInstAnimSelectBox[2], 12));
    setInstanceExecuteTree(reward.mpInstAnimSelectBox[1], true);
    setInstanceExecuteTree(reward.mpInstAnimSelectBox[2], true);
    for (u32 i = 0; i < 5; i++) {
        stRewardItem& item = reward.mItem[i];
        if (i == 0) {
            applyCast(item.mpInstNull, getInstance(185, false));
            item.mIcon.setup(this, getInstance(189, false), getInstance(188, false), getInstance(190, false));
        } else {
            applyCast(item.mpInstNull, reward.mItem[0].mpInstNull != nullptr ? ManageDuplicateAuto(reward.mItem[0].mpInstNull) : nullptr);
            if (item.mpInstNull != nullptr) {
                setInstanceExecuteTree(item.mpInstNull, true);
                item.mIcon.setup(this, item.mpInstNull->getDuplicateInstanceFromId(189), item.mpInstNull->getDuplicateInstanceFromId(188), item.mpInstNull->getDuplicateInstanceFromId(190));
            }
        }
        item.mIcon.setPosPointerReqAuto(false);
    }
    setInstanceVisible(305, false);
    pInst = getInstance(319, false);
    applyCast(mInfo.mBonus.mpObjTexIcon, getObjectFromId(pInst, 3));
    applyCast(mInfo.mBonus.mpObjMsgHeader, getObjectFromId(pInst, 2));
    {
        cGUIInstNull* pInstOrigin = static_cast<cGUIInstNull*>(getInstance(320, false));
        const f32 base_pos = cGUIUtility::getPosY(pInstOrigin);
        for (s32 i = 0; i < 10; i++) {
            stBonusItem& bonus = mInfo.mBonus.mBonus[i];
            if (i == 0) {
                applyCast(bonus.mpInstNull, pInstOrigin);
                pInst = getInstance(317, false);
                bonus.mCharge.setup(this, getInstance(354, false), 0);
            } else {
                applyCast(bonus.mpInstNull, pInstOrigin != nullptr ? ManageDuplicateAuto(pInstOrigin) : nullptr);
                if (bonus.mpInstNull != nullptr) {
                    setInstanceExecuteTree(bonus.mpInstNull, true);
                    cGUIUtility::setPosY(bonus.mpInstNull, base_pos + mVar.param_bonus_list_y * i);
                    pInst = bonus.mpInstNull->getDuplicateInstanceFromId(317);
                    bonus.mCharge.setup(this, bonus.mpInstNull->getDuplicateInstanceFromId(354), 0);
                }
            }
            setInstanceVisible(pInst, true);
            applyCast(bonus.mpObjMsgTitle, getObjectFromId(pInst, 3));
            applyCast(bonus.mpObjMsgCaption, getObjectFromId(pInst, 4));
            applyCast(bonus.mpObjMsgLimit, getObjectFromId(pInst, 5));
            applyCast(bonus.mpObjPolyLine, getObjectFromId(pInst, 6));
            bonus.mCharge.setSizeWFix(mVar.param_charges_size_x);
        }
    }
    mTexLoader.setup(this, getObjectFromId(166, 2), 14);
    mpDecideCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->setMessageEvent(&uGUIQuestList::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        mpDecideCtrl->setMessageEvent(&uGUIQuestList::evCtrlCheck, nGUIExt::TRG_CHKOUT, nullptr);
        mpDecideCtrl->setFocus(true);
        mpDecideCtrl->setUsePresetSE(true);
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpCancelCtrl = createControl<cControl>(1, nullptr, 1);
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->setMessageEvent(&uGUIQuestList::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        mpCancelCtrl->setMessageEvent(&uGUIQuestList::evCtrlStart, nGUIExt::TRG_START, nullptr);
        mpCancelCtrl->setFocus(true);
        mpCancelCtrl->setUsePresetSE(true);
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpListCtrl = createControl<uGUIBase::cVerticalList>(2, nullptr, 2);
    if (mpListCtrl != nullptr) {
        mpListCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        mpListCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        mpListCtrl->setTrgLoop(true);
        mpListCtrl->setFocus(true);
        mpListCtrl->setUsePresetSE(true);
        if (mpListCtrl != nullptr) {
            mpListCtrl->setCurrentPos(1, false);
        }
        if (mpListCtrl != nullptr) {
            mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpTabCtrl = createControl<uGUIBase::cHorizontalList>(2, nullptr, 2);
    if (mpTabCtrl != nullptr) {
        mInfo.mTab.setupMouseTouchList(mpTabCtrl, -1);
        mpTabCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustTab, nGUIExt::MOUSE_LCLICK, nullptr);
        mpTabCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustTab, nGUIExt::TRG_LB, nullptr);
        mpTabCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustTab, nGUIExt::TRG_RB, nullptr);
        mpTabCtrl->setTrgLoop(true);
        mpTabCtrl->setFocus(true);
        mpTabCtrl->setTabType(true);
        mpTabCtrl->setUsePresetSE(true);
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpInfoUDCtrl = createControl<uGUIBase::cVerticalList>(1, nullptr, 1);
    if (mpInfoUDCtrl != nullptr) {
        mpInfoUDCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_UP, nullptr);
        mpInfoUDCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_DOWN, nullptr);
        mpInfoUDCtrl->setTrgLoop(true);
        mpInfoUDCtrl->setFocus(true);
        mpInfoUDCtrl->setUsePresetSE(true);
        if (mpInfoUDCtrl != nullptr) {
            mpInfoUDCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpInfoMenuCtrl = createControl<uGUIBase::cHorizontalList>(3, nullptr, 3);
    if (mpInfoMenuCtrl != nullptr) {
        for (u32 i = 0; i < 3; i++) {
            mpInfoMenuCtrl->addMouseTouchListLight(mInfo.mMenu[i].mpInstAnim, mInfo.mMenu[i].mpObjPolyMouseCollision, i, -1);
        }
        mpInfoMenuCtrl->setMessageEvent(&uGUIQuestList::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        mpInfoMenuCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_LEFT, nullptr);
        mpInfoMenuCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_RIGHT, nullptr);
        mpInfoMenuCtrl->setTrgLoop(true);
        mpInfoMenuCtrl->setFocus(true);
        mpInfoMenuCtrl->setUsePresetSE(true);
        if (mpInfoMenuCtrl != nullptr) {
            mpInfoMenuCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    mpInfoRewardCtrl = createControl<uGUIBase::cHorizontalList>(5, nullptr, 5);
    if (mpInfoRewardCtrl != nullptr) {
        for (u32 i = 0; i < 5; i++) {
            mInfo.mReward.mItem[i].mIcon.addMouseTouchListDefault(mpInfoRewardCtrl, i, -1);
        }
        mpInfoRewardCtrl->setMessageEvent(&uGUIQuestList::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        mpInfoRewardCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_LEFT, nullptr);
        mpInfoRewardCtrl->setMessageEvent(&uGUIQuestList::evCtrlAdjustCursor, nGUIExt::TRG_RIGHT, nullptr);
        mpInfoRewardCtrl->setTrgLoop(true);
        mpInfoRewardCtrl->setFocus(false);
        mpInfoRewardCtrl->setUsePresetSE(true);
        if (mpInfoRewardCtrl != nullptr) {
            mpInfoRewardCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    }
    setObjectMessage(mMain.mpObjMsgTitle, getMsg(11), 0, false);
    setObjectMessage(mMain.mpObjMsgSubTitle, getMsg(12), 0, false);
    mInfo.mTab.setTabMessage(0, getMsg(16));
    mInfo.mTab.setTabMessage(1, getMsg(4));
    mInfo.mTab.setFocus(0, false, true);
    mpPopDetail = new (16u) uGUIPopDetail01(this, false);
    if (mpPopDetail != nullptr) {
        mpPopDetail->setItemParam(nullptr, nullptr, nCharacterData::EQUIP_SLOT_TYPE_START);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpPopDetail, getUnitGroup());
        mpPopDetail->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
    if (!cQuestSvRequestManager::canRequest(true)) {
        setNextFunc(&uGUIQuestList::updateExit);
        return;
    }
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetQuestListInfo::DTI);
    if (pReq != nullptr) {
        pReq->setFromClass(this).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&uGUIQuestList::initCallback));
    }
}

u32 uGUIQuestList::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(68u);
    return 1;
}

u32 uGUIQuestList::evCtrlToggle(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(0, false);
    }
    adjustListCursor();
    this->uGUIBase::setInputEvent(72u);
    return evCtrlcReferenceUIToggleBtnSwitch(msg);
}

void uGUIQuestList::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mBottomPos - static_cast<f32>(mList.mListHeight));
    if (pInfo->mpData == nullptr) {
        return;
    }
    setObjectMessage(pItem->mpObjMsgTitle, pInfo->mpData->getQuestName(), 0, false);
    setObjectMessage(pItem->mpObjMsgLv, getCmnMsg(21), 0, false);
    mTempStr.format("%d", pInfo->mpData->getBaseLevel());
    setObjectMessage(pItem->mpObjMsgLvVal, mTempStr.ptr(), 0, false);
    if (pInfo->mIsMyQuest) {
        pInfo->mIsActive = sQuestManagerExt::getInstance()->isActiveQuest(pInfo->mpData->getScheduleId(), nullptr, 0) && !pInfo->mIsWaitOrder;
    } else {
        pInfo->mIsActive = sQuestManagerExt::getInstance()->isActiveQuest(pInfo->mpData->getScheduleId(), nullptr, 1) && !pInfo->mIsWaitOrder;
    }
    const bool isMyList = mList.mToggle.mValue;
    if (!isMyList) {
        pItem->mQuestIcon.setSdlId(pInfo->mpData->getScheduleId().toU32(), 2, nullptr);
    } else {
        pItem->mQuestIcon.setSdlId(pInfo->mpData->getScheduleId().toU32(), 1, nullptr);
    }
    pItem->mQuestIcon.setVisible(true);
    if (isClanMission(pInfo->mpData)) {
        const bool isCleared = isClanClear(pInfo->mpData);
        cGUIUtility::setVisible(pItem->mpInstAnimIconClear, isCleared);
    } else {
        cGUIUtility::setVisible(pItem->mpInstAnimIconClear, false);
    }
}

void uGUIQuestList::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    uGUIQuestList::cListItem* pItem = static_cast<uGUIQuestList::cListItem*>(pItemBase);
    if (pItem != nullptr) {
        this->setObjectMessage(pItem->mpObjMsgTitle, "", 0u, false);
        this->setObjectMessage(pItem->mpObjMsgLv, "", 0u, false);
        this->setObjectMessage(pItem->mpObjMsgLvVal, "", 0u, false);
        pItem->mQuestIcon.setVisible(false);
    }
}

void uGUIQuestList::setupMenuItem(uGUIQuestList::stMenuIcon& menu, cGUIInstance* pInst, f32 frame) {
    menu.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
    menu.mpObjTex = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 2u));
    menu.mpObjTexFocus = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 8u));
    menu.mpObjPolyMouseCollision = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 7u));
    menu.mpObjNullPointer = static_cast<cGUIObjNull*>(getObjectFromId(pInst, 6u));
    if (menu.mpInstAnim == nullptr) {
        return;
    }
    menu.mpInstAnim->setCurrentFrame(frame, true);
    menu.mpInstAnim->setColorControl(0u);
}

void uGUIQuestList::setupDetailItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cDetailInfo* pInfo = static_cast<cDetailInfo*>(pInfoBase);
    pItemBase->mpObjPointerTarget = pInfo->mpObjPointerTarget;
    pItemBase->mpInstPointerTarget = pInfo->mpInstPointerTarget;
}

void uGUIQuestList::hideDetailItem(uGUIBase::cScrollListItemBase* pItemBase) {
}

void uGUIQuestList::setupProgressItem(uGUIQuestList::stProgress& progress, cGUIInstance* pInst, cGUIInstance* pInstHeader) {
    if (pInst != nullptr) {
        progress.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
        setInstanceExecuteTree(pInst, true);
        setInstanceVisible(static_cast<cGUIInstance*>(progress.mpInstAnim), false);
        progress.mpObjMsg = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 7u));
        progress.mpObjMsgAdvance = static_cast<cGUIObjMessage*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 10u));
        progress.mpObjNull = static_cast<cGUIObjNull*>(getObjectFromId(static_cast<cGUIInstance*>(progress.mpInstAnim), 21u));
        progress.mDefaultAdvanceColor.rgba = ((progress.mpObjMsgAdvance == nullptr) ? (&sGUIExt::FONT_COLOR_DEFAULT) : (&progress.mpObjMsgAdvance->mColor))->rgba;
    }
    if (pInstHeader == nullptr) {
        return;
    }
    progress.mpObjMsgHeader = static_cast<cGUIObjMessage*>(getObjectFromId(pInstHeader, 2u));
    progress.mpObjTexIcon = static_cast<cGUIObjTexture*>(getObjectFromId(pInstHeader, 3u));
}

u32 uGUIQuestList::evCtrlDecide(cControl::Message* msg) {
    if (mFlowId >= 6 && mFlowId < 9) {
        if (mpInfoUDCtrl != nullptr && mpInfoUDCtrl->getCurrentPos() != 0) {
            return false;
        }
        const u32 lr_pos = mpInfoMenuCtrl != nullptr ? mpInfoMenuCtrl->getCurrentPos() : 0;
        bool isDecide = false;
        if (lr_pos < 3) {
            if (mInfo.mMenu[lr_pos].mIsEnable) {
                if (lr_pos == 0) {
                    setFlowId(14);
                    isDecide = true;
                } else if (lr_pos == 1) {
                    if (isWaitOrderQuest()) {
                        setFlowId(12);
                        if (msg != nullptr) { msg->changeSE = 4; }
                        isDecide = true;
                    } else if (sQuestManagerExt::getInstance()->isEnableRequestActiveQuest()) {
                        cListInfo* pInfo = getListInfo();
                        if (pInfo != nullptr) {
                            nQuest::SCHEDULE_ID schedule_id = pInfo->mpData != nullptr ? pInfo->mpData->getScheduleId() : nQuest::INVALID_SCHEDULE_ID;
                            if (schedule_id != nQuest::INVALID_SCHEDULE_ID) {
                              if (pInfo->mIsActive == sQuestManagerExt::getInstance()->isActiveQuest(schedule_id, nullptr, 0)) {
                                if (pInfo->mIsActive) {
                                    if (msg != nullptr) { msg->changeSE = 5; }
                                    isDecide = true;
                                } else if (sQuestManagerExt::getInstance()->isEnableRequestAutoActiveQuest()) {
                                    if (msg != nullptr) { msg->changeSE = 140; }
                                    isDecide = true;
                                }
                              }
                            }
                        }
                    }
                } else if (lr_pos == 2) {
                    if (msg != nullptr) { msg->changeSE = 4; }
                    isDecide = true;
                }
            } else {
                const bool isMyList = mList.mToggle.getValue();
                if (lr_pos == 1) {
                    if (isWaitOrderQuest()) {
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                            if (sQuestManagerExt::getInstance()->getQuestOrderNowNum() < sQuestManagerExt::getInstance()->getQuestOrderMaxNum()) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 300), 1, nullptr, nullptr, 0, 0, true);
                            } else {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 301), 1, nullptr, nullptr, 0, 0, true);
                            }
                        } else {
                            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 367), 1, nullptr, nullptr, 0, 0, true);
                        }
                    } else if (!isMyList) {
                        cListInfo* pInfo = getListInfo();
                        if (pInfo != nullptr && !pInfo->mIsActive) {
                            const nQuest::SCHEDULE_ID schedule_id = pInfo->mpData != nullptr ? pInfo->mpData->getScheduleId() : nQuest::INVALID_SCHEDULE_ID;
                            if (schedule_id != nQuest::INVALID_SCHEDULE_ID) {
                              if (!sQuestManagerExt::getInstance()->isActiveQuest(schedule_id, nullptr, 0)) {
                               if (!sQuestManagerExt::getInstance()->isEnableRequestAutoActiveQuest()) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 359), 1, nullptr, nullptr, 0, 0, true);
                               }
                              }
                            }
                        }
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(80), 1, nullptr, nullptr, 0, 0, true);
                    }
                } else if (lr_pos == 2) {
                    if (isMyList) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(80), 1, nullptr, nullptr, 0, 0, true);
                    } else if (isWaitOrderQuest()) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 367), 1, nullptr, nullptr, 0, 0, true);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 302), 1, nullptr, nullptr, 0, 0, true);
                    }
                }
            }
        }
        if (!isDecide) {
            if (msg != nullptr) { msg->changeSE = 20; }
            setInputEvent(uGUIBase::INPUTEVENT_NOT_SELECT);
            return false;
        }
    } else if (mFlowId == 2 || mFlowId == 4) {
        if (mpListCtrl == nullptr || mpListCtrl->getCurrentPos() == 0) {
            return false;
        }
        if (msg != nullptr) { msg->changeSE = 4; }
    }
    setInputEvent(uGUIBase::INPUTEVENT_START);
    return true;
}

u32 uGUIQuestList::evCtrlCheck(cControl::Message* msg) {
    if (msg) {
        msg->changeSE = 0;
    }
    if (sQuestManagerExt::getInstance()->isEnableRequestActiveQuest() && mFlowId == FLOW_MY_LIST) {
        cListInfo* pInfo = getListInfo();
        if (pInfo && !pInfo->mIsWaitOrder) {
            const nQuest::SCHEDULE_ID schedule_id = pInfo->mpData ? pInfo->mpData->getScheduleId() : nQuest::INVALID_SCHEDULE_ID;
            if (schedule_id != nQuest::INVALID_SCHEDULE_ID) {
              if (pInfo->mIsActive == sQuestManagerExt::getInstance()->isActiveQuest(schedule_id, nullptr, 0)) {
                if (pInfo->mIsActive) {
                    if (msg) {
                        msg->changeSE = 5;
                    }
                    setInputEvent(INPUTEVENT_CHECK_OFF);
                    return true;
                } else if (sQuestManagerExt::getInstance()->isEnableRequestAutoActiveQuest()) {
                    if (msg) {
                        msg->changeSE = 140;
                    }
                    setInputEvent(INPUTEVENT_CHECK_ON);
                    return true;
                }
              }
            }
        }
    }
    return false;
}

u32 uGUIQuestList::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(67u);
    return 1;
}

u32 uGUIQuestList::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(69u);
    return 1;
}

u32 uGUIQuestList::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr && (mFlowId == FLOW_MY_LIST || mFlowId == FLOW_PARTY_LIST)) {
            if (msg->pSender == mpListCtrl) {
                uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
                if (list_ctrl.getInfoNum() > 0) {
                    uGUIBase::cVerticalList* pCtrl = list_ctrl.getCtrl();
                    if (msg->reason == 0) {
                        if (pCtrl != nullptr) {
                            pCtrl->setCurrentPos(pCtrl->getItemNum() - 1, false);
                        }
                    } else {
                        if (pCtrl != nullptr) {
                            pCtrl->setCurrentPos(0, false);
                        }
                    }
                    list_ctrl.setListPos(false);
                    cListInfo* pInfo = getListInfo();
                    if (pInfo != nullptr) {
                        setListCursorPos(pInfo, true);
                        mList.mCursor.setVisible(true);
                    }
                }
            }
        }
        msg->changeSE = 2;
    }
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    return 0;
}

u32 uGUIQuestList::evCtrlAdjustTab(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 3;
    }
    this->uGUIBase::setInputEvent(74u);
    return 0;
}

u32 uGUIQuestList::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId <= 8u) {
            if (((468u >> (mFlowId & 31u)) & 1u) != 0) {
                if (msg->pSender != mpInfoMenuCtrl) {
                    if (msg->pSender == mpInfoRewardCtrl) {
                        if (mFlowId != 2) {
                            if (mFlowId == 4) {
                                if (mpTabCtrl != nullptr) {
                                    if (mpTabCtrl->mCurrentPos != 1) {
                                        setFlowId(6u);
                                    } else {
                                        setFlowId(7u);
                                    }
                                } else {
                                    setFlowId(6u);
                                }
                            }
                        } else {
                            if (mpTabCtrl != nullptr) {
                                if (mpTabCtrl->mCurrentPos != 1) {
                                    setFlowId(6u);
                                } else {
                                    setFlowId(7u);
                                }
                            } else {
                                setFlowId(6u);
                            }
                        }
                        if (mpInfoUDCtrl != nullptr) {
                            mpInfoUDCtrl->setCurrentPos(static_cast<s32>(mInfo.mRewardPos + 1u), false);
                        }
                        evCtrlAdjustCursor(msg);
                    }
                    return 0;
                } else {
                    if (mFlowId != 2) {
                        if (mFlowId == 4) {
                            if (mpTabCtrl != nullptr) {
                                if (mpTabCtrl->mCurrentPos != 1) {
                                    setFlowId(6u);
                                } else {
                                    setFlowId(7u);
                                }
                            } else {
                                setFlowId(6u);
                            }
                        }
                    } else {
                        if (mpTabCtrl != nullptr) {
                            if (mpTabCtrl->mCurrentPos != 1) {
                                setFlowId(6u);
                            } else {
                                setFlowId(7u);
                            }
                        } else {
                            setFlowId(6u);
                        }
                    }
                    if (mpInfoUDCtrl != nullptr) {
                        mpInfoUDCtrl->setCurrentPos(0, false);
                    }
                    adjustInfoCursor();
                    return evCtrlDecide(msg);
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

void uGUIQuestList::updateExit() {
    end();
}

void uGUIQuestList::initCallback(u32 ErrorCode) {
    if (ErrorCode != 0) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateExit);
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateInit);
        if (mFlowId <= 15u) {
            if (((43009u >> (mFlowId & 31u)) & 1u) == 0) {
                if (((5120u >> (mFlowId & 31u)) & 1u) != 0) {
                    if (mpSystemMsg != nullptr) {
                        if (!mpSystemMsg->mIsWindowActive) {
                            mpSystemMsg->setWindowActive(true);
                        }
                    }
                } else {
                    if (mFlowId == 14) {
                        if (mpMap != nullptr) {
                            if (!mpMap->mIsWindowActive) {
                                mpMap->setWindowActive(true);
                            }
                        }
                    } else {
                        setWindowActive(true);
                    }
                }
            }
        } else {
            setWindowActive(true);
        }
    }
}

void uGUIQuestList::updateInit() {
    if (mIsOpenPartyList) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isPartyLarge()) {
            mRequestScheduleId.mScheduleId = nQuest::INVALID_SCHEDULE_ID.mScheduleId;
            mIsOpenPartyList = false;
            setFlowId(1u);
        } else {
            if (mIsOpenPartyList) {
                mList.mToggle.setValue(static_cast<u8>(1));
                setFlowId(3u);
            } else {
                setFlowId(1u);
            }
        }
    } else {
        setFlowId(1u);
    }
    mIsOpenPartyList = false;
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestList::updateMove);
}

void uGUIQuestList::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpInfoUDCtrl != nullptr) {
        mpInfoUDCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpInfoMenuCtrl != nullptr) {
        mpInfoMenuCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpInfoRewardCtrl != nullptr) {
        mpInfoRewardCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    
    mList.mListCtrl.setEnableKey(false);
    mList.mCursor.setPosPointerReqAuto(false);
    mInfo.mScrollCtrl.setAutoDispPointer(false);
    
    mMain.mGuide.clearGuide();
    mGuideBit = 0;
    
    switch (mFlowId) {
    case FLOW_MY_LIST_WAIT:
    case FLOW_MY_LIST:
    case FLOW_PARTY_LIST_WAIT:
    case FLOW_PARTY_LIST:
        mList.mListCtrl.setDecide(false);
        break;
    case FLOW_INFO_WAIT:
    case FLOW_DETAIL:
    case FLOW_REWARD:
    case FLOW_PROGRESS:
    case FLOW_PRIO:
    case FLOW_DESTROY:
    case FLOW_DESTROY_WAIT:
    case FLOW_ORDER:
    case FLOW_ORDER_WAIT:
    case FLOW_MAP:
        mList.mListCtrl.setDecide(true);
        break;
    default:
        break;
    }
    
    switch (mFlowId) {
    case FLOW_MY_LIST_WAIT:
        setupMyListWait();
        break;
    case FLOW_MY_LIST:
        adjustListCursor();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case FLOW_PARTY_LIST_WAIT:
        setupPartyListWait();
        break;
    case FLOW_PARTY_LIST:
        adjustListCursor();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case FLOW_INFO_WAIT:
        break;
    case FLOW_DETAIL:
        setupDetail();
        adjustInfoCursor();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpInfoUDCtrl != nullptr) {
            mpInfoUDCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case FLOW_REWARD:
        setupReward();
        adjustInfoCursor();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpInfoUDCtrl != nullptr) {
            mpInfoUDCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case FLOW_PROGRESS:
        adjustInfoCursor();
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpInfoUDCtrl != nullptr) {
            mpInfoUDCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case FLOW_PRIO:
        break;
    case FLOW_DESTROY:
        setupDestroy();
        break;
    case FLOW_DESTROY_WAIT:
        break;
    case FLOW_ORDER:
        setupOrder();
        break;
    case FLOW_ORDER_WAIT:
        break;
    case FLOW_MAP:
        setupMap();
        break;
    case FLOW_END:
        setDraw(false);
        setNextFunc(&uGUIQuestList::updateExit);
        break;
    default:
        break;
    }
    
    setupWindowActive();
}

void uGUIQuestList::updateMove() {
    if (mFlowId == FLOW_MY_LIST_WAIT || mFlowId == FLOW_PARTY_LIST_WAIT) {
        if (!cQuestSvRequestManager::canRequest(true)) {
            setFlowId(FLOW_END);
            return;
        }
    }
    if (mFlowId == FLOW_MY_LIST || mFlowId == FLOW_PARTY_LIST || mFlowId == FLOW_INFO_WAIT) {
        updateInfoReq();
    }
    switch (mFlowId) {
    case FLOW_MY_LIST_WAIT:
        updateMyListWait();
        break;
    case FLOW_PARTY_LIST_WAIT:
        updatePartyListWait();
        break;
    case FLOW_MY_LIST:
    case FLOW_PARTY_LIST:
        updateQuestActive();
        break;
    case FLOW_INFO_WAIT:
        updateInfoWait();
        break;
    case FLOW_DETAIL:
    case FLOW_REWARD:
    case FLOW_PROGRESS:
        updateQuestActive();
        updatePointerGuide();
        break;
    case FLOW_DESTROY:
        updateDestroy();
        break;
    case FLOW_DESTROY_WAIT:
        updateDestroyWait();
        break;
    case FLOW_ORDER:
        updateOrder();
        break;
    case FLOW_ORDER_WAIT:
        updateOrderWait();
        break;
    case FLOW_MAP:
        updateMap();
        break;
    default:
        break;
    }
    if (mFlowId == FLOW_DETAIL || mFlowId == FLOW_REWARD || mFlowId == FLOW_PROGRESS || mFlowId == FLOW_PRIO || mFlowId == FLOW_DESTROY || mFlowId == FLOW_ORDER) {
        if (!mInfo.mScrollCtrl.isAutoDispPointer()) {
            callPointer(getBasePointerPriority());
        }
    }
    if (mFlowId == FLOW_MY_LIST || mFlowId == FLOW_PARTY_LIST || mFlowId == FLOW_REWARD) {
        updateDetail();
    }
    mList.mCursor.update();
    for (u32 i = 0; i < stList::head_num; i++) {
        mList.mHead[i].mCharge.update();
    }
    for (u32 i = 0; i < stReward::item_num; i++) {
        mInfo.mReward.mItem[i].mIcon.update();
    }
    for (u32 i = 0; i < stBonus::bonus_num; i++) {
        mInfo.mBonus.mBonus[i].mCharge.update();
    }
    mMain.mClose.update();
    mList.mToggle.update();
    mInfo.mTab.update();
    const f32 delta_time = getDeltaTime();
    mList.mListCtrl.update(delta_time);
    mInfo.mScrollCtrl.update(delta_time);
    mTexLoader.update(delta_time);
    mMain.mGuide.setDispBit(mGuideBit);
}

void uGUIQuestList::updateQuestActive() {
    updateEnableChangeActive(false);
    mList.mActiveUpdateTimer -= mDeltaTime;
    if (mList.mActiveUpdateTimer <= 0.0f) {
        mList.mActiveUpdateTimer = 10.0f;
        const u32 select = mList.mListCtrl.getListPos();
        for (u32 i = 0; i < mList.mListCtrl.length(); i++) {
            cListInfo* pInfo = getListInfo(i);
            if (pInfo != nullptr && pInfo->mpData != nullptr && !pInfo->mIsWaitOrder) {
                cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
                if (pItem != nullptr) {
                    const nQuest::SCHEDULE_ID schedule_id = pInfo->mpData->getScheduleId();
                    const bool isMyList = mList.mToggle.getValue();
                    pItem->mQuestIcon.setSdlId(schedule_id.toU32(), isMyList ? 1 : 2, nullptr);
                    if (select == i) {
                        const f32 frame = pInfo->mIsActive ? 3.0f : 1.0f;
                        cGUIUtility::setCurrentFrame(mInfo.mMenu[1].mpInstAnim, frame, true);
                    }
                }
            }
        }
    }
}

void uGUIQuestList::updateInfoWait() {
    if (!isLoadingInfo()) {
        setupInfo();
        setFlowId(getSelectInfoFlowId());
    }
}

void uGUIQuestList::updateDestroy() {
    if (mpSystemMsg != nullptr && mpSystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    const s32 select = mpSystemMsg != nullptr ? mpSystemMsg->getChoicePos(-1) : -1;
    if (select == 0) {
        sQuestManagerExt::getInstance()->cancelQuest(getIndexData());
        clearList();
        setFlowId(FLOW_DESTROY_WAIT);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    } else {
        setFlowId(getSelectInfoFlowId());
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

void uGUIQuestList::updateOrder() {
    if (mpSystemMsg != nullptr && mpSystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    const s32 select = mpSystemMsg != nullptr ? mpSystemMsg->getChoicePos(-1) : -1;
    if (select == 0) {
        const nQuest::cGUIListData* pData = getIndexData();
        if (pData != nullptr) {
            sQuestManagerExt::getInstance()->requestOrderWaitOrderQuest(pData->getScheduleId());
        }
        clearList();
        setFlowId(FLOW_ORDER_WAIT);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
    } else {
        setFlowId(getSelectInfoFlowId());
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
    }
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->exitGUI();
    }
    mpSystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

void uGUIQuestList::updateDetail() {
    bool isMouseOver = false;
    if (mpInfoRewardCtrl != nullptr && mpInfoRewardCtrl->isMouseOver()) {
        const s32 pos = mpInfoRewardCtrl->getMouseOverPos();
        if (pos >= 0 && pos < stReward::item_num) {
            const u32 item_id = mInfo.mReward.mItem[pos].mIcon.getItemId();
            if (item_id != mDrawItemId) {
                setDispDetail(item_id);
            }
            isMouseOver = true;
        }
    }
    if (!isMouseOver) {
        if (mSelectItemId != 0) {
            if (mDrawItemId != mSelectItemId) {
                setDispDetail(mSelectItemId);
            }
        } else {
            hideDetail();
        }
    }
    if (mpPopDetail != nullptr) {
        const MtVector2 pos = getInstanceScreenPos(mInfo.mpInstNullDetail, getPos());
        mpPopDetail->setPos(MtVector3(pos.x - 32.0f, pos.y, 0.0f));
        if (mpPopDetail->isDraw() && mpPopDetail->getMaxPageNum() >= 2) {
            mGuideBit |= 1u << GUIDE_CHANGE_INFO;
        } else {
            mGuideBit &= ~(1u << GUIDE_CHANGE_INFO);
        }
    }
}

void uGUIQuestList::adjustListCursor() {
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpListCtrl != nullptr) {
        mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mList.mListCtrl.setEnableKey(false);
    mList.mToggle.setFocus(false);
    mList.mCursor.setVisible(false);
    mList.mCursor.setPosPointerReqAuto(false);
    for (u32 i = 0; i < MENU_NUM; ++i) {
        cGUIUtility::setVisible(mInfo.mMenu[i].mpObjTexFocus, false);
    }
    for (u32 i = 0; i < stReward::item_num; ++i) {
        mInfo.mReward.mItem[i].mIcon.setFocus(false);
    }
    const bool isToggle = mpListCtrl == nullptr || mpListCtrl->getCurrentPos() == 0;
    if (isToggle) {
        mList.mToggle.setFocus(true);
        mList.mCursor.setPosTargetY(0.0f, true);
        if (mpListCtrl != nullptr) {
            mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
    } else {
        mList.mListCtrl.setListPos(false);
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            setListCursorPos(pInfo, false);
            mList.mCursor.setVisible(true);
            mList.mCursor.setPosPointerReqAuto(true);
        }
        initInfo();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mList.mListCtrl.setEnableKey(true);
    }
    updateListGuide();
}

void uGUIQuestList::adjustInfoCursor() {
    const u32 ud_pos = mpInfoUDCtrl != nullptr ? mpInfoUDCtrl->getCurrentPos() : 0;
    if (mpDecideCtrl != nullptr) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpInfoMenuCtrl != nullptr) { mpInfoMenuCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpInfoRewardCtrl != nullptr) { mpInfoRewardCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    hideDetail();
    mInfo.mScrollCtrl.setAutoDispPointer(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    mGuideBit = 0;
    for (u32 i = 0; i < 3; ++i) {
        cGUIUtility::setVisible(mInfo.mMenu[i].mpObjTexFocus, false);
    }
    for (u32 i = 0; i < stReward::item_num; ++i) {
        mInfo.mReward.mItem[i].mIcon.setFocus(false);
    }
    if (ud_pos == 0) {
        const u32 lr_pos = mpInfoMenuCtrl != nullptr ? mpInfoMenuCtrl->getCurrentPos() : 0;
        if (lr_pos < 3) {
            cGUIUtility::setVisible(mInfo.mMenu[lr_pos].mpObjTexFocus, true);
            mPointerPos = getObjectScreenPos(mInfo.mMenu[lr_pos].mpObjNullPointer, getPos());
            if (lr_pos == 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(getMsg(36), 0, false, nKeyCustom::KEY_CUSTOM_NOTHING);
            } else if (lr_pos == 1) {
                if (isWaitOrderQuest()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(getMsg(69), 0, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                } else {
                    cListInfo* pInfo = getListInfo();
                    if (pInfo != nullptr && pInfo->mIsActive) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(getMsg(33), 0, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(getMsg(34), 0, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    }
                }
            } else if (lr_pos == 2) {
                static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(getMsg(35), 0, false, nKeyCustom::KEY_CUSTOM_NOTHING);
            }
        }
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpInfoMenuCtrl != nullptr) { mpInfoMenuCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
    } else {
        const u32 lr_pos = mpInfoRewardCtrl != nullptr ? mpInfoRewardCtrl->getCurrentPos() : 0;
        const u32 index = ud_pos - 1;
        if (index < mInfo.mScrollCtrl.getInfoNum()) {
            mInfo.mScrollCtrl.setListPos(index, false);
            cDetailInfo* pInfo = static_cast<cDetailInfo*>(mInfo.mScrollCtrl.getInfo(index));
            if (pInfo != nullptr && pInfo->mIsReward && pInfo->mpItem != nullptr && lr_pos < stReward::item_num) {
                uGUIBase::cReferenceUIIconItem& item = mInfo.mReward.mItem[lr_pos].mIcon;
                item.setFocus(true);
                pInfo->mpItem->mpObjPointerTarget = item.getObjPointer();
                MtString str;
                cGUIUtility::makeItemName(str, item.getItemId(), 0);
                static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(str.ptr(), 1, true, nKeyCustom::KEY_CUSTOM_NOTHING);
                mSelectItemId = item.getItemId();
                setDispDetail(mSelectItemId);
            }
            mInfo.mScrollCtrl.resetPointerPos();
            mInfo.mScrollCtrl.setAutoDispPointer(true);
        }
        if (mpInfoRewardCtrl != nullptr) { mpInfoRewardCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
    }
}

void uGUIQuestList::setupDestroy() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 67u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 67u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIQuestList::setupOrder() {
    if (mpSystemMsg != nullptr) {
        mpSystemMsg->mEndType = 0;
        mpSystemMsg->end();
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    } else {
        mpSystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpSystemMsg = t0;
        t0->mMode = 2;
        t0->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 68u), -1);
        uGUISystemMsg* t1 = mpSystemMsg;
        t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
        uGUISystemMsg* t2 = mpSystemMsg;
        t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
        mpSystemMsg->setDefaultChoicePos(1, -1);
        mpSystemMsg->setCancelChoicePos(1, -1);
        sUnit* t3 = sUnit::getInstance();
        t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpSystemMsg), getUnitGroup());
    }
    mpSystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUIQuestList::setupMap() {
    mpMap = new (16u) uGUIMap();
    if (mpMap == nullptr) {
        return;
    }
    const nQuest::cGUIListData* pData = getIndexData();
    if (pData != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setQuestFocus(pData->getScheduleId(), false);
        s32 sStageNo = getStageNoQuestMap(pData->getScheduleId());
        mpMap->setLandType(sGame::getInstance()->getLandIdFromStage(sStageNo));
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setFollowPlPos(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setMapMapType(sGUIExt::cMap::MAPTYPE_FIELD, 0);
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.setCtrlMap(true);
    mpMap->setCtrlType(uGUIMap::CTRLTYPE_QUESTLOG);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpMap, getUnitGroup());
    mpMap->setBasePointerPriority(getNextBasePointerPriority(), 0);
    setDraw(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(mpMap);
}

void uGUIQuestList::moveInput() {
    switch (mFlowId) {
    case FLOW_MY_LIST:
    case FLOW_PARTY_LIST:
    case FLOW_DETAIL:
    case FLOW_REWARD:
    case FLOW_PROGRESS:
        if (mList.mListCtrl.length() != 0) {
            mList.mListCtrl.executeCtrl();
            if (mpListCtrl != nullptr) { mpListCtrl->execute(); }
            if (mpTabCtrl != nullptr) { mpTabCtrl->execute(); }
            if (mpInfoUDCtrl != nullptr) { mpInfoUDCtrl->execute(); }
            if (mpInfoMenuCtrl != nullptr) { mpInfoMenuCtrl->execute(); }
            if (mpInfoRewardCtrl != nullptr) { mpInfoRewardCtrl->execute(); }
        }
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->execute(); }
        if (mpCancelCtrl != nullptr) { mpCancelCtrl->execute(); }
        mMain.mClose.execute();
        mList.mToggle.execute();
        break;
    }
    switch (mFlowId) {
    case FLOW_MY_LIST:
    case FLOW_PARTY_LIST:
        mUpdateTimer -= mDeltaTime;
        if (mUpdateTimer <= 0.0f) {
            if (isUpdateAnyList() || isReleaseAnyTask()) {
                setFlowId(mList.mToggle.getValue() ? FLOW_PARTY_LIST_WAIT : FLOW_MY_LIST_WAIT);
            }
            mUpdateTimer = 90.0f;
        }
        break;
    }
}

bool uGUIQuestList::isReleaseAnyTask() {
    bool isAnyRelease = false;
    for (u32 i = 0; i < mList.mListCtrl.length(); i++) {
        cListInfo* pInfo = getListInfo(i);
        if (pInfo != nullptr && pInfo->mpData != nullptr && !pInfo->mIsWaitOrder) {
            cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
            if (pItem != nullptr) {
                const nQuest::SCHEDULE_ID schedule_id = pInfo->mpData->getScheduleId();
                if (sQuestManagerExt::getInstance()->getQuestTask(schedule_id) == nullptr) {
                    isAnyRelease = true;
                    break;
                }
            }
        }
    }
    return isAnyRelease;
}

bool uGUIQuestList::evCtrlScrl(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            nGUIExt::MSG_REASON t0 = msg->reason;
            if (static_cast<unsigned int>(t0 - 37) <= 1) {
                u32 t1 = mFlowId;
                if (mpListCtrl != nullptr) {
                    mpListCtrl->setCurrentPos(1, false);
                }
                if (t1 != 2) {
                    if (t1 != 4) {
                        if (mList.mToggle.mValue != 1) {
                            setFlowId(2u);
                        } else {
                            setFlowId(4u);
                        }
                        if (t0 == nGUIExt::MOUSE_LCLICK) {
                            if (msg->pSender != nullptr) {
                                if (msg->pSender->getCurrentPos() != msg->pSender->mOldPos) {
                                    adjustListCursor();
                                    evCtrlDecide(msg);
                                } else {
                                    evCtrlAdjustCursor(msg);
                                }
                            } else {
                                evCtrlAdjustCursor(msg);
                            }
                        } else {
                            evCtrlAdjustCursor(msg);
                        }
                        return false;
                    }
                }
                return true;
            } else {
                if (t0 == nGUIExt::TRG_DOWN) {
                    if (msg->pSender->mCurrentPos == 0) {
                        msg->pSender->setCurrentPos(msg->pSender->getOldPos(), false);
                        if (mpListCtrl != nullptr) {
                            mpListCtrl->setCurrentPos(0, false);
                        }
                    }
                    evCtrlAdjustCursor(msg);
                    return false;
                } else {
                    if (t0 == nGUIExt::BTN_START) {
                        if (msg->pSender->mCurrentPos == (msg->pSender->mItemNum - 1)) {
                            msg->pSender->setCurrentPos(msg->pSender->getOldPos(), false);
                            if (mpListCtrl != nullptr) {
                                mpListCtrl->setCurrentPos(0, false);
                            }
                        }
                        evCtrlAdjustCursor(msg);
                        return false;
                    } else {
                        return true;
                    }
                }
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

void uGUIQuestList::moveEvent() {
    if (mList.mListCtrl.moveEvent()) {
        adjustListCursor();
        if (mList.mListCtrl.getInputEvent() == INPUTEVENT_SCROLLLIST_MOUSE_DECIDE) {
            eventDecide();
        }
    } else {
        switch (getInputEvent()) {
        case INPUTEVENT_DECIDE:
            eventDecide();
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_CLOSE:
        case INPUTEVENT_START:
            setFlowId(FLOW_END);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            break;
        case INPUTEVENT_CHECK_ON:
            eventCheckOn();
            break;
        case INPUTEVENT_CHECK_OFF:
            eventCheckOff();
            break;
        case INPUTEVENT_TOGGLE:
            eventToggle();
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        case INPUTEVENT_ADJUST_TAB:
            eventAdjustTab();
            break;
        }
    }
}

void uGUIQuestList::eventAdjustTab() {
    if (mList.mListCtrl.mInfoArray.mLength != 0) {
        if ((mFlowId - 6u) <= 2u) {
            if (mpTabCtrl != nullptr) {
                if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    initInfo();
                }
            } else {
                mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                initInfo();
            }
            setFlowId(5u);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
        } else {
            if (mFlowId != 2) {
                if (mFlowId == 4) {
                    if (mpTabCtrl != nullptr) {
                        if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                            mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            initInfo();
                        }
                    } else {
                        mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        initInfo();
                    }
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
                }
            } else {
                if (mpTabCtrl != nullptr) {
                    if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 1) {
                        mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        initInfo();
                    }
                } else {
                    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    initInfo();
                }
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 3u);
            }
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 20u);
    }
}

void uGUIQuestList::decideMenuBtn() {
    const u32 lr_pos = mpInfoMenuCtrl != nullptr ? mpInfoMenuCtrl->getCurrentPos() : 0;
    switch (lr_pos) {
    case 0:
        setFlowId(FLOW_MAP);
        break;
    case 1:
        if (isWaitOrderQuest()) {
            setFlowId(FLOW_ORDER);
        } else {
            cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr) {
                setActiveQuest(!pInfo->mIsActive);
            }
            setFlowId(getSelectInfoFlowId());
        }
        break;
    case 2:
        setFlowId(FLOW_DESTROY);
        break;
    }
}

void uGUIQuestList::setActiveQuest(bool isActive) {
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr && pInfo->mpData != nullptr) {
        if (isActive) {
            for (u32 i = 0; i < nQuest::ACTIVE_QUEST_SAVE_NUM; i++) {
                if (sQuestManagerExt::getInstance()->getActiveQuest(nQuest::ACTIVE_QUEST_TYPE_MYSELF, i) == nQuest::INVALID_SCHEDULE_ID) {
                    sQuestManagerExt::getInstance()->setActiveQuest(pInfo->mpData->getScheduleId());
                    pInfo->mIsActive = true;
                    break;
                }
            }
        } else {
            sQuestManagerExt::getInstance()->cancelActiveQuest(pInfo->mpData->getScheduleId());
            pInfo->mIsActive = false;
        }
    }
}

void uGUIQuestList::clearList() {
    for (u32 i = 0; i < 6; i++) {
        mIndexList[i].deleteAll(true);
    }
    for (u32 i = 0; i < 10; i++) {
        stListHead& head = mList.mHead[i];
        setInstanceVisible(head.mpInstNull, false);
        setObjectMessage(head.mpObjMsg, "", 0, false);
        head.mCharge.deleteData();
    }
    setObjectMessage(mList.mpObjMsgOrder, "", 0, false);
    setObjectMessage(mList.mpObjMsgOrderNum, "", 0, false);
    setInstanceVisible(mInfo.mpInstNullInfo, false);
    setObjectMessage(mInfo.mpObjMsgNotice, "", 0, false);
    mList.mCursor.setVisible(false);
    mList.mListCtrl.clear();
    mList.mListCtrl.clearInfo();
    clearInfo();
}

void uGUIQuestList::createMyList() {
    s32 list_pos = 0;
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    list_ctrl.clearInfo();
    for (u32 i = 0; i < 6; i++) {
        nQuest::GUIListDataArray& list = mIndexList[i];
        list.deleteAll(-1);
        if (i == nQuest::QUEST_UI_DISP_TYPE_TUTORIAL || i == nQuest::QUEST_UI_DISP_TYPE_PAWN) {
            continue;
        }
        const bool isWaitOrderQuest = i == nQuest::QUEST_UI_DISP_TYPE_INVALID;
        bool isLightQuest = false;
        if (isWaitOrderQuest) {
            sQuestManagerExt::getInstance()->getWaitOrderQuestListDataList(list);
        } else {
            sQuestManagerExt::getInstance()->getOrderQuestListDataList(nQuest::getQuestType(static_cast<nQuest::QUEST_UI_DISP_TYPE>(i)), list);
            if (i == nQuest::QUEST_UI_DISP_TYPE_LIGHT) {
                sQuestManagerExt::getInstance()->getOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_TUTORIAL), list);
                sQuestManagerExt::getInstance()->getOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_PAWN), list);
                isLightQuest = true;
            }
            list.sort(this, static_cast<bool (MtObject::*)(const nQuest::cGUIListData*, const nQuest::cGUIListData*, u32)>(&uGUIQuestList::questListSort), 0);
        }
        const u32 num = list.length();
        for (u32 j = 0; j < num; j++) {
            cListInfo* pInfo = new (16u) cListInfo;
            pInfo->mTopPos = static_cast<f32>(list_pos);
            pInfo->mBottomPos = pInfo->mTopPos + static_cast<f32>(mList.mListHeight);
            if (list[j] != nullptr) {
                list[j]->setupRepeatBonusMsg(mpGMDRes);
            }
            pInfo->mpData = list[j];
            pInfo->mIsMyQuest = true;
            pInfo->mIsWaitOrder = isWaitOrderQuest;
            if (j == 0) {
                stListHead& head = mList.mHead[i];
                setInstanceVisible(head.mpInstNull, true);
                cGUIUtility::setPosY(head.mpInstNull, static_cast<f32>(list_pos));
                setSequenceId(head.mpInstAnim, 1, false);
                const u32 msg_index = isWaitOrderQuest ? 57 : nGUIExt::QUEST_TYPE_MSG_ID[i];
                setObjectMessage(head.mpObjMsg, getMsg(msg_index), 0, false);
                const u32 flag = 9;
                if (i == nQuest::QUEST_UI_DISP_TYPE_SET) {
                    head.mCharge.addAttribute(0x200000, flag);
                } else if (isLightQuest) {
                    head.mCharge.addAttribute(0x400000, flag);
                }
                pInfo->mBottomPos += static_cast<f32>(mList.mHeadHeight);
            }
            list_ctrl.addInfo(pInfo);
            list_pos = static_cast<s32>(pInfo->mBottomPos);
        }
    }
    createListAfter();
}

void uGUIQuestList::createPartyList() {
    u32 header_count = 0;
    s32 list_pos = 0;
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    list_ctrl.clearInfo();
    mIndexList[0].deleteAll(true);
    if (sGame::getInstance()->isParty()) {
        for (u32 i = 0; i < 8; i++) {
            const cContextInstHm* pContext = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
            if (pContext && cContextInterface::isPartyLeader(pContext)) {
            const s32 member_index = cContextInterface::getMemberIndex(pContext);
            if (member_index >= 0) {
                u32 count = 0;
                nQuest::GUIListDataArray list;
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                    sQuestManagerExt::getInstance()->getOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_MAIN), list);
                } else {
                    sQuestManagerExt::getInstance()->getLeaderOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_MAIN), list);
                }
                for (u32 j = 0; j < list.length(); j++) {
                    createPartyMemberList(pContext, list_pos, header_count, count, list[j]->getScheduleId().toU32());
                }
                list.deleteAll(true);
                count = 0;
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
                    sQuestManagerExt::getInstance()->getOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_SET), list);
                } else {
                    sQuestManagerExt::getInstance()->getLeaderOrderQuestListDataList(nQuest::getQuestType(nQuest::QUEST_UI_DISP_TYPE_SET), list);
                }
                list.sort(this, static_cast<bool (MtObject::*)(const nQuest::cGUIListData*, const nQuest::cGUIListData*, u32)>(&uGUIQuestList::questListSort), 0);
                for (u32 j = 0; j < list.length(); j++) {
                    createPartyMemberList(pContext, list_pos, header_count, count, list[j]->getScheduleId().toU32());
                }
                list.deleteAll(true);
            }
            break;
            }
        }
    }
    createListAfter();
}

void uGUIQuestList::clearInfo() {
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(0, false);
    }
    mInfo.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
    setInstanceVisible(static_cast<cGUIInstance*>(mInfo.mpInstAnimEmblem), false);
    setInstanceVisible(static_cast<cGUIInstance*>(mInfo.mRecom.mpInstAnim), false);
    if (mInfo.mScrollCtrl.mBar.mpInstance != nullptr) {
        mInfo.mScrollCtrl.mBar.mpInstance->setVisible(false);
    }
    if (mpPopDetail != nullptr) {
        mpPopDetail->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
    }
    mDrawItemId = 0;
    mSelectItemId = 0;
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgPeriod), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(mInfo.mpObjMsgId), "", 0u, false);
    if (mpInfoRewardCtrl == nullptr) {
        return;
    }
    mpInfoRewardCtrl->setFocus(false);
}

bool uGUIQuestList::questListSort(const nQuest::cGUIListData* pA, const nQuest::cGUIListData* pB, u32 param) {
    u32 t0 = pA->getBaseLevel();
    if (t0 == pB->getBaseLevel()) {
        nQuest::SCHEDULE_ID frame72(pA->getScheduleId());
        u32 t2 = frame72.toU32();
        nQuest::SCHEDULE_ID frame88(pB->getScheduleId());
        u32 t3 = frame88.toU32();
        return t3 < t2;
    } else {
        u32 t4 = pA->getBaseLevel();
        return pB->getBaseLevel() < t4;
    }
}

void uGUIQuestList::createListAfter() {
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    
    list_ctrl.setupList(mList.mpInstAnimMask, 4, 2, 3, 0, 0.0f, true);
    list_ctrl.setMsgEventFunc(&uGUIQuestList::evCtrlScrl);
    
    const bool isAnyQuest = list_ctrl.length() > 0;
    list_ctrl.setEnableKey(isAnyQuest);
    if (!isAnyQuest && mpListCtrl != nullptr) {
        mpListCtrl->setCurrentPos(0, false);
    }
    if (mpListCtrl != nullptr) {
        if (isAnyQuest) {
            mpListCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        } else {
            mpListCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mpListCtrl->setFocus(isAnyQuest);
    }
    
    if (isAnyQuest) {
        cListInfo* pFirstInfo = getListInfo();
        if (pFirstInfo != nullptr) {
            setListCursorPos(pFirstInfo, true);
        }
    
        if (mRequestScheduleId != nQuest::INVALID_SCHEDULE_ID) {
            for (u32 i = 0; i < list_ctrl.length(); i++) {
                cListInfo* pInfo = getListInfo(i);
                if (pInfo != nullptr && pInfo->mpData != nullptr && pInfo->mpData->getScheduleId() == mRequestScheduleId) {
                    list_ctrl.setListPos(i, false);
                    mIsAutoOpen = true;
                    break;
                }
            }
        }
    }
    
    mRequestScheduleId = nQuest::INVALID_SCHEDULE_ID;
    setInstanceVisible(mInfo.mpInstNullInfo, isAnyQuest);
    if (isAnyQuest) {
        setObjectMessage(mInfo.mpObjMsgNotice, "", 0, false);
        initInfo();
    } else {
        setObjectMessage(mInfo.mpObjMsgNotice, getMsg(60), 0, false);
    }
    
    setupQuestOrderNum();
    
    if (mIsFirstSetup && !isVisible()) {
        setVisible(true);
        mIsFirstSetup = false;
    }
}

void uGUIQuestList::createPartyMemberList(const cContextInstHm* pContext, s32& list_pos, u32& header_count, u32& quest_count, u32 schedule_id) {
    if (pContext == nullptr) {
        return;
    }
    MtString str;
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(nQuest::SCHEDULE_ID(schedule_id));
    if (pTask == nullptr) {
        return;
    }
    bool isFinishedLoading = sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(pTask->getQuestId());
    if (!isFinishedLoading) {
        return;
    }
    cListInfo* pInfo = new (16u) cListInfo;
    pInfo->mTopPos = static_cast<f32>(list_pos);
    pInfo->mBottomPos = pInfo->mTopPos + static_cast<f32>(mList.mListHeight);
    pInfo->mIsMyQuest = (sContextManager::getInstance()->getContextMyPlayer() == pContext);
    pInfo->mMemberIndex = cContextInterface::getMemberIndex(pContext);
    if (quest_count == 0) {
        if (header_count == 0) {
            stListHead& head = mList.mHead[header_count++];
            cGUIUtility::makeCharName(str, pContext, nGUIExt::NAME_TYPE_FULL_FULL);
            setupPartyListHeader(head, list_pos, str.ptr());
            list_pos += mList.mHeadHeight;
            pInfo->mBottomPos += static_cast<f32>(mList.mHeadHeight);
        }
        stListHead& head = mList.mHead[header_count++];
        setInstanceVisible(head.mpInstNull, true);
        cGUIUtility::setPosY(head.mpInstNull, static_cast<f32>(list_pos));
        setSequenceId(head.mpInstAnim, 1, false);
        const nQuest::QUEST_UI_DISP_TYPE quest_ui_type = nQuest::getQuestLogDispType(pTask->getQuestType());
        const u32 msg_index = nGUIExt::QUEST_TYPE_MSG_ID[quest_ui_type];
        setObjectMessage(head.mpObjMsg, getMsg(msg_index), 0, false);
        pInfo->mBottomPos += static_cast<f32>(mList.mHeadHeight);
    }
    nQuest::cGUIListData* pData = new (16u) nQuest::cGUIListData(pTask->getScheduleId());
    mIndexList[0].add(pData);
    pData->setupRepeatBonusMsg(mpGMDRes);
    pInfo->mpData = pData;
    list_pos = static_cast<s32>(pInfo->mBottomPos);
    mList.mListCtrl.addInfo(pInfo);
    quest_count++;
}

void uGUIQuestList::initInfo() {
    static const f32 frame[5] = {0, 1, 2, 2, 2};
    if (mpTabCtrl == nullptr || mpTabCtrl->getCurrentPos() == TAB_DETAIL) {
        setPlayingFlow(getFlow(FLOW_PARTY_LIST_WAIT), true);
    } else if (mpTabCtrl->getCurrentPos() == TAB_REWARD) {
        setPlayingFlow(getFlow(FLOW_DETAIL), true);
    }
    play(0.0f);
    const nQuest::cGUIListData* pIndex = getIndexData();
    if (pIndex != nullptr) {
        setObjectMessage(mInfo.mpObjMsgTitle, sQuestManagerExt::getInstance()->getQuestName(pIndex->getQuestId()), 0, false);
        setObjectMessage(mInfo.mpObjMsgPeriod, "", 0, false);
        const nQuest::QUEST_UI_DISP_TYPE quest_type = nQuest::getQuestLogDispType(pIndex->getQuestType());
        const bool isMainQuest = quest_type == nQuest::QUEST_UI_DISP_TYPE_MAIN;
        const bool isTutorialQuest = quest_type == nQuest::QUEST_UI_DISP_TYPE_TUTORIAL;
        const bool isPawnQuest = quest_type == nQuest::QUEST_UI_DISP_TYPE_PAWN;
        if (!isMainQuest && !isTutorialQuest && !isPawnQuest && pIndex->getEndDistributionData() != nullptr) {
            const t64 time = pIndex->getEndDistributionData()->getTime();
            cGUIObjMessage* pMsg = mInfo.mpObjMsgPeriod;
            if (pMsg != nullptr) {
                MtString str;
                MtString timelimit;
                cGUIUtility::makeFutureTimeLimit(time, timelimit);
                str.format("%s%s", getMsg(91), timelimit.ptr());
                setObjectMessage(pMsg, str.ptr(), 0, false);
                pMsg->setVisible(true);
            }
        } else {
            cGUIUtility::setVisible(mInfo.mpObjMsgPeriod, false);
        }
        mTempStr.format("%d", pIndex->getBaseLevel());
        setObjectMessage(mInfo.mRecom.mpObjMsg, getMsg(0), 0, false);
        setObjectMessage(mInfo.mRecom.mpObjMsgLv, getCmnMsg(21), 0, false);
        setObjectMessage(mInfo.mRecom.mpObjMsgLvVal, mTempStr.ptr(), 0, false);
        const nQuest::QUEST_UI_DISP_TYPE quest_ui_type = nQuest::getQuestLogDispType(pIndex->getQuestType());
        if (quest_ui_type < nQuest::QUEST_UI_DISP_TYPE_NUM) {
            cGUIUtility::setCurrentFrame(mInfo.mpInstAnimEmblem, frame[quest_ui_type], true);
            cGUIUtility::setCurrentFrame(mInfo.mRecom.mpInstAnim, frame[quest_ui_type], true);
            setInstanceVisible(mInfo.mpInstAnimEmblem, true);
            setInstanceVisible(mInfo.mRecom.mpInstAnim, true);
        }
        if (isMainQuest) {
            mTexLoader.request(pIndex->getQuestIdU32(), false);
        }
    }
    for (u32 i = 0; i < 3; i++) {
        cGUIUtility::setColorScale(mInfo.mMenu[i].mpInstAnim, MtVector4::One);
    }
    cGUIUtility::setVisible(mInfo.mpInstNullImage, false);
    cGUIUtility::setVisible(mInfo.mpInstNullRecommend, false);
    cGUIUtility::setVisible(mInfo.mpInstNullAdvance, false);
    cGUIUtility::setVisible(mInfo.mpInstNullCaption, false);
    cGUIUtility::setVisible(mInfo.mpInstNullProgress, false);
    cGUIUtility::setVisible(mInfo.mpInstNullPointHeader, false);
    cGUIUtility::setVisible(mInfo.mpInstNullPoint, false);
    cGUIUtility::setVisible(mInfo.mpInstNullAreaPoint, false);
    cGUIUtility::setVisible(mInfo.mpInstNullReward, false);
    cGUIUtility::setVisible(mInfo.mpInstNullBonus, false);
    cGUIUtility::setVisible(mInfo.mpInstNullClanPoint, false);
    cGUIUtility::setVisible(mInfo.mpInstNullClanClearNum, false);
    for (u32 i = 0; i < 10; i++) {
        setInstanceVisible(mInfo.mBonus.mBonus[i].mpInstNull, false);
    }
    for (u32 i = 0; i < 10; i++) {
        setInstanceVisible(mInfo.mProgress[i].mpInstAnim, false);
    }
    mInfo.mScrollCtrl.getBar().setVisible(false);
    setObjectMessage(mInfo.mpObjMsgId, "", 0, false);
    hideDetail();
    mInfo.mIsInfoReq = true;
}

void uGUIQuestList::setupQuestOrderNum() {
    if (mList.mToggle.getValue() == 0) {
        const u32 now_num = sQuestManagerExt::getInstance()->getQuestOrderNowNum();
        const u32 max_num = sQuestManagerExt::getInstance()->getQuestOrderMaxNum();
        const bool isMax = now_num >= max_num;
        const bool isCharge = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_QUEST_ORDER_LIST_EXTEND);
        const MtColor color = isMax ? sGUIExt::FONT_COLOR_ERROR : isCharge ? sGUIExt::FONT_COLOR_CHARGE_COURSE : mList.mOrderNumDefColor;
    
        setObjectMessage(mList.mpObjMsgOrder, getMsg(14u), 0u, false);
        mTempStr.format("%d/%d", now_num, max_num);
        setObjectMessageColor(mList.mpObjMsgOrderNum, mTempStr.ptr(), color, 0u, false);
    }
}

void uGUIQuestList::updateEnableChangeActive(bool isInit) {
    if (mInfo.mIsInfoReq) {
        return;
    }
    
    stMenuIcon& menu = mInfo.mMenu[MENU_PRIO];
    const bool isEnableOld = menu.mIsEnable;
    
    cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsWaitOrder) {
            const bool can_request = pInfo->mpData != nullptr && sQuestManagerExt::getInstance()->canRequestOrderWaitOrderQuest(pInfo->mpData->getScheduleId());
            menu.mIsEnable = sQuestManagerExt::getInstance()->isBlankMyOrder() && can_request && static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader();
            cGUIUtility::setCurrentFrame(menu.mpInstAnim, 1.0f, true);
        } else {
            if (mList.mToggle.getValue() == TOGGLE_MY_LIST && sQuestManagerExt::getInstance()->isEnableRequestActiveQuest()) {
                if (pInfo->mIsActive) {
                    menu.mIsEnable = true;
                } else {
                    menu.mIsEnable = sQuestManagerExt::getInstance()->isEnableRequestAutoActiveQuest();
                }
            } else {
                menu.mIsEnable = false;
            }
            const f32 frame = pInfo->mIsActive ? 3.0f : 1.0f;
            cGUIUtility::setCurrentFrame(menu.mpInstAnim, frame, true);
        }
    }
    
    if (menu.mIsEnable == isEnableOld) {
        if (!isInit) {
            return;
        }
    }
    const f32 scale = menu.mIsEnable ? 1.0f : 120.0f / 255.0f;
    const MtVector4 color_scale(scale, scale, scale, 1.0f);
    cGUIUtility::setColorScale(menu.mpInstAnim, color_scale);
    updateListGuide();
}

__attribute__((weak)) void uGUIQuestList::setupInfo() {
    DDON_STUB("uGUIQuestList::setupInfo")
    /* stub */
}

void uGUIQuestList::addInfo(cGUIInstance* pInst, cGUIObject* pObj, s32& list_pos, s32& length, bool isReward) {
    uGUIQuestList::cDetailInfo* t0 = new (16u) uGUIQuestList::cDetailInfo;
    s32 t1 = list_pos;
    t0->mTopPos = static_cast<float>(t1);
    t0->mBottomPos = static_cast<float>(t1 + (length));
    t0->mpInstPointerTarget = pInst;
    t0->mpObjPointerTarget = pObj;
    t0->mIsReward = isReward;
    if (isReward) {
        mInfo.mRewardPos = mInfo.mScrollCtrl.length();
    }
    if (t0 != nullptr) {
        u32 t2 = mInfo.mScrollCtrl.mInfoArray.mLength;
        u32 t3 = mInfo.mScrollCtrl.mInfoArray.mBufsiz;
        if (t2 < t3) {
            mInfo.mScrollCtrl.mInfoArray.mLength = t2 + 1u;
            mInfo.mScrollCtrl.mInfoArray.mpArray[t2] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        } else {
            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
            memcpy(t4, static_cast<const void*>(mInfo.mScrollCtrl.mInfoArray.mpArray), static_cast<size_t>(mInfo.mScrollCtrl.mInfoArray.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mInfo.mScrollCtrl.mInfoArray.mpArray));
            mInfo.mScrollCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t4);
            mInfo.mScrollCtrl.mInfoArray.mBufsiz = t3 + 32u;
            u32 t5 = mInfo.mScrollCtrl.mInfoArray.mLength;
            mInfo.mScrollCtrl.mInfoArray.mLength = t5 + 1u;
            mInfo.mScrollCtrl.mInfoArray.mpArray[t5] = static_cast<MtObject*>(t0);
            list_pos = (length) + (list_pos);
            length = 0;
        }
    } else {
        list_pos = (length) + (list_pos);
        length = 0;
    }
}

void uGUIQuestList::setPurposeMsg(cGUIObjMessage* pObjMsg, MT_CTSTR pMsg, nQuest::SCHEDULE_ID schedule_id) {
    setMsgAnalyzerScheduleId(schedule_id.toU32());
    setMsgAnalyzerAutoColor(false);
    cLightQuestManager::cLightQuestInfo* pLightQuestInfo = static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestInfo(schedule_id);
    if (pLightQuestInfo) {
        setMsgAnalyzerWork(0, static_cast<cLightQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_LIGHT))->getLightQuestTargetNumNow(schedule_id));
        setMsgAnalyzerWork(1, pLightQuestInfo->mNum);
    }
    setObjectMessage(pObjMsg, pMsg, 0, false);
}

void uGUIQuestList::setupItemIcon(u32& count, u32 id, u32 num, bool isRandom, u32 boxNo) {
    if (count > 4) {
        return;
    }
    stRewardItem& item = mInfo.mReward.mItem[count];
    if (count != 0) {
        const f32 base_pos = cGUIUtility::getPosX(mInfo.mReward.mItem[0].mpInstNull);
        const f32 offset = static_cast<f32>(count * mVar.param_selectreward + boxNo * mVar.param_spacing_reward);
        cGUIUtility::setPosX(item.mpInstNull, base_pos + offset);
    }
    if (isRandom) {
        item.mIcon.setUnknown(false);
    } else {
        if (id == 0 || num == 0) {
            return;
        }
        rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(id);
        item.mIcon.setIconFromId(id);
        if (pParam != nullptr && pParam->mCategory != rItemList::CATEGORY_ARMS) {
            item.mIcon.setNum(num);
        }
    }
    setInstanceVisible(item.mpInstNull, true);
    setInstanceVisible(item.mIcon.getInstance(), true);
    ++count;
}

void uGUIQuestList::setupBonusPos(uGUIQuestList::stBonusItem& bonus, s32& bonus_pos, s32& list_pos, s32& length) {
    u32 j0;
    setInstanceVisible(static_cast<cGUIInstance*>(bonus.mpInstNull), true);
    if (bonus.mpInstNull != nullptr) {
        bonus.mpInstNull->setPositionY(static_cast<float>(bonus_pos));
    }
    if (bonus.mpObjMsgCaption != nullptr) {
        const u32 line_num = bonus.mpObjMsgCaption->getLineNum(0u);
        j0 = line_num;
    } else {
        j0 = 0;
    }
    s32 t0 = mVar.param_bonus_line_y;
    const u32 bonus_length = mVar.param_bonus_title_y;
    bonus_pos = static_cast<s32>((bonus_length + (bonus_pos)) + (j0 * t0));
    list_pos = static_cast<s32>((bonus_length + (list_pos)) + (j0 * t0));
    if (bonus.mpObjPolyLine != nullptr) {
        bonus.mpObjPolyLine->setPositionY(static_cast<float>(bonus_length + (j0 * t0)));
    }
    addInfo(static_cast<cGUIInstance*>(bonus.mpInstNull), static_cast<cGUIObject*>(nullptr), list_pos, length, false);
    bonus_pos = mVar.param_bonus_margin + (bonus_pos);
    list_pos = mVar.param_bonus_margin + (list_pos);
}

const MtDTI& uGUIQuestList::getDTI() const {
    return uGUIQuestList::DTI;
}

uGUIQuestList::stInfo::stInfo() : mpInstNullInfo(nullptr), mpInstNullBns(nullptr), mpInstNullDetail(nullptr), mpInstNullCmd(nullptr), mpInstNullImage(nullptr), mpInstNullRecommend(nullptr), mpInstNullAdvance(nullptr), mpInstNullCaption(nullptr), mpInstNullProgress(nullptr), mpInstNullPointHeader(nullptr), mpInstNullPoint(nullptr), mpInstNullAreaPoint(nullptr), mpInstNullReward(nullptr), mpInstNullBonus(nullptr), mpInstAnimEmblem(nullptr), mpObjMsgTitle(nullptr), mpObjMsgId(nullptr), mpObjMsgNotice(nullptr), mpObjMsgPeriod(nullptr), mpObjTexPeriod(nullptr), mpObjTexMenu(nullptr), mpObjPolyMask(nullptr), mRewardPos(0u), mIsInfoReq(false), mpInstAnimIconClear(nullptr), mpInstNullClanPoint(nullptr), mpInstNullClanClearNum(nullptr) {
}

uGUIQuestList::stList::stList() : mpInstAnimMask(nullptr), mpObjMsgOrder(nullptr), mpObjMsgOrderNum(nullptr), mHeadHeight(0), mListHeight(0), mActiveUpdateTimer(0.0f) {
}

const MtDTI& uGUIQuestList::cListInfo::getDTI() const {
    return uGUIQuestList::cListInfo::DTI;
}

const MtDTI& uGUIQuestList::cListItem::getDTI() const {
    return uGUIQuestList::cListItem::DTI;
}

const MtDTI& uGUIQuestList::cDetailInfo::getDTI() const {
    return uGUIQuestList::cDetailInfo::DTI;
}

inline uGUIQuestList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::MyDTI uGUIQuestList::DTI("uGUIQuestList", &::uGUIBase::DTI, 25200ul, 0u, 0u);

inline uGUIQuestList::cDetailInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cDetailInfo::MyDTI uGUIQuestList::cDetailInfo::DTI("uGUIQuestList::cDetailInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUIQuestList::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cListItem::MyDTI uGUIQuestList::cListItem::DTI("uGUIQuestList::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 352ul, 0u, 0u);

inline uGUIQuestList::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestList::cListInfo::MyDTI uGUIQuestList::cListInfo::DTI("uGUIQuestList::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

template MtTypedArray<nQuest::cGUIListData>::~MtTypedArray();

