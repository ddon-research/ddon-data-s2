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

const MtDTI& uGUIQuestList::getDTI() const {
    return uGUIQuestList::DTI;
}

void* uGUIQuestList::operator new(size_t sz, u32 align) {
    return uGUIQuestList::getAllocator()->memAlloc(sz, align, uGUIQuestList::DTI.getID());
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

__attribute__((weak)) void uGUIQuestList::setFlowId(u32 flow_id) {
    DDON_STUB("uGUIQuestList::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::moveInput() {
    DDON_STUB("uGUIQuestList::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::moveEvent() {
    DDON_STUB("uGUIQuestList::moveEvent")
    /* stub */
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

__attribute__((weak)) void uGUIQuestList::updateMove() {
    DDON_STUB("uGUIQuestList::updateMove")
    /* stub */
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

__attribute__((weak)) void uGUIQuestList::setActiveQuest(bool isActive) {
    DDON_STUB("uGUIQuestList::setActiveQuest")
    /* stub */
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

__attribute__((weak)) u32 uGUIQuestList::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlDecide")
    return {};
}

u32 uGUIQuestList::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(67u);
    return 1;
}

u32 uGUIQuestList::evCtrlClose(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(68u);
    return 1;
}

u32 uGUIQuestList::evCtrlStart(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    this->uGUIBase::setInputEvent(69u);
    return 1;
}

__attribute__((weak)) u32 uGUIQuestList::evCtrlCheck(cControl::Message* msg) {
    DDON_STUB("uGUIQuestList::evCtrlCheck")
    return {};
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

__attribute__((weak)) bool uGUIQuestList::isReleaseAnyTask() {
    DDON_STUB("uGUIQuestList::isReleaseAnyTask")
    return {};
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

__attribute__((weak)) void uGUIQuestList::createMyList() {
    DDON_STUB("uGUIQuestList::createMyList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createPartyList() {
    DDON_STUB("uGUIQuestList::createPartyList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createListAfter() {
    DDON_STUB("uGUIQuestList::createListAfter")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::createPartyMemberList(const cContextInstHm* pContext, s32& list_pos, u32& header_count, u32& quest_count, u32 schedule_id) {
    DDON_STUB("uGUIQuestList::createPartyMemberList")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateQuestActive() {
    DDON_STUB("uGUIQuestList::updateQuestActive")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::adjustListCursor() {
    DDON_STUB("uGUIQuestList::adjustListCursor")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIQuestList::setupListItem")
    /* stub */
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

__attribute__((weak)) void uGUIQuestList::updateInfoWait() {
    DDON_STUB("uGUIQuestList::updateInfoWait")
    /* stub */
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

__attribute__((weak)) void uGUIQuestList::initInfo() {
    DDON_STUB("uGUIQuestList::initInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setupInfo() {
    DDON_STUB("uGUIQuestList::setupInfo")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::updateEnableChangeActive(bool isInit) {
    DDON_STUB("uGUIQuestList::updateEnableChangeActive")
    /* stub */
}

__attribute__((weak)) void uGUIQuestList::setPurposeMsg(cGUIObjMessage* pObjMsg, MT_CTSTR pMsg, nQuest::SCHEDULE_ID schedule_id) {
    DDON_STUB("uGUIQuestList::setPurposeMsg")
    /* stub */
}

void uGUIQuestList::setupItemIcon(u32& count, u32 id, u32 num, bool isRandom, u32 boxNo) {
    // Approximate from the ELF
    u32 t0 = count;
    if (t0 <= 4u) {
        if (t0 != 0) {
            cGUIInstNull* t1 = mInfo.mReward.mItem[0].mpInstNull;
            if (t1 != nullptr) {
                f32 t2 = t1->mPosition.x;
                cGUIInstNull* t3 = mInfo.mReward.mItem[t0].mpInstNull;
                if (t3 != nullptr) {
                    s32 t4 = mVar.param_selectreward;
                    s32 t5 = mVar.param_spacing_reward;
                    t3->setPositionX(t2 + static_cast<float>((boxNo * t5) + (t0 * t4)));
                    if (isRandom) {
                        mInfo.mReward.mItem[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                        u32 t14 = count;
                        count = t14 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t15 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t15->getItemParam(id);
                                mInfo.mReward.mItem[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t18 = pParam->mCategory;
                                    if (t18 != 3) {
                                        mInfo.mReward.mItem[t0].mIcon.setNum(num);
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    } else {
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    }
                                } else {
                                    cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                    cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                    setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                    u32 t14 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                } else {
                    if (isRandom) {
                        mInfo.mReward.mItem[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                        u32 t14 = count;
                        count = t14 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t15 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t15->getItemParam(id);
                                mInfo.mReward.mItem[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t18 = pParam->mCategory;
                                    if (t18 != 3) {
                                        mInfo.mReward.mItem[t0].mIcon.setNum(num);
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    } else {
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    }
                                } else {
                                    cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                    cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                    setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                    u32 t14 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                }
            } else {
                cGUIInstNull* t3 = mInfo.mReward.mItem[t0].mpInstNull;
                if (t3 != nullptr) {
                    s32 t4 = mVar.param_selectreward;
                    s32 t5 = mVar.param_spacing_reward;
                    t3->setPositionX(0.0f + static_cast<float>((boxNo * t5) + (t0 * t4)));
                    if (isRandom) {
                        mInfo.mReward.mItem[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                        u32 t14 = count;
                        count = t14 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t15 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t15->getItemParam(id);
                                mInfo.mReward.mItem[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t18 = pParam->mCategory;
                                    if (t18 != 3) {
                                        mInfo.mReward.mItem[t0].mIcon.setNum(num);
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    } else {
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    }
                                } else {
                                    cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                    cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                    setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                    u32 t14 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                } else {
                    if (isRandom) {
                        mInfo.mReward.mItem[t0].mIcon.setUnknown(false);
                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                        u32 t14 = count;
                        count = t14 + 1u;
                    } else {
                        if (id != 0) {
                            if (num != 0) {
                                sItemManager* t15 = sItemManager::getInstance();
                                rItemList::rItemParam* pParam = t15->getItemParam(id);
                                mInfo.mReward.mItem[t0].mIcon.setIconFromId(id);
                                if (pParam != nullptr) {
                                    u8 t18 = pParam->mCategory;
                                    if (t18 != 3) {
                                        mInfo.mReward.mItem[t0].mIcon.setNum(num);
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    } else {
                                        cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                        setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                        cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                        setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                        u32 t14 = count;
                                    }
                                } else {
                                    cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                    setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                    cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                    setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                    u32 t14 = count;
                                }
                                count = (count) + 1u;
                            }
                        }
                    }
                }
            }
        } else {
            if (isRandom) {
                mInfo.mReward.mItem[t0].mIcon.setUnknown(false);
                cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                u32 t14 = count;
                count = t14 + 1u;
            } else {
                if (id != 0) {
                    if (num != 0) {
                        sItemManager* t15 = sItemManager::getInstance();
                        rItemList::rItemParam* pParam = t15->getItemParam(id);
                        mInfo.mReward.mItem[t0].mIcon.setIconFromId(id);
                        if (pParam != nullptr) {
                            u8 t18 = pParam->mCategory;
                            if (t18 != 3) {
                                mInfo.mReward.mItem[t0].mIcon.setNum(num);
                                cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                u32 t14 = count;
                            } else {
                                cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                                setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                                cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                                setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                                u32 t14 = count;
                            }
                        } else {
                            cGUIInstNull* t9 = mInfo.mReward.mItem[t0].mpInstNull;
                            setInstanceVisible(static_cast<cGUIInstance*>(t9), true);
                            cGUIInstAnimation* t11 = mInfo.mReward.mItem[t0].mIcon.getInstance();
                            setInstanceVisible(static_cast<cGUIInstance*>(t11), true);
                            u32 t14 = count;
                        }
                        count = (count) + 1u;
                    }
                }
            }
        }
    }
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

__attribute__((weak)) void uGUIQuestList::adjustInfoCursor() {
    DDON_STUB("uGUIQuestList::adjustInfoCursor")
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

__attribute__((weak)) void uGUIQuestList::setupMap() {
    DDON_STUB("uGUIQuestList::setupMap")
    /* stub */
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

MtObject* uGUIQuestList::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList;
}

uGUIQuestList::stList::stList() {
    DDON_STUB("uGUIQuestList::stList::stList")
    /* stub */
}

const MtDTI& uGUIQuestList::cListItem::getDTI() const {
    return uGUIQuestList::cListItem::DTI;
}

MtObject* uGUIQuestList::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListItem;
}

uGUIQuestList::stInfo::stInfo() {
    DDON_STUB("uGUIQuestList::stInfo::stInfo")
    /* stub */
}

const MtDTI& uGUIQuestList::cListInfo::getDTI() const {
    return uGUIQuestList::cListInfo::DTI;
}

MtObject* uGUIQuestList::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cListInfo;
}

const MtDTI& uGUIQuestList::cDetailInfo::getDTI() const {
    return uGUIQuestList::cDetailInfo::DTI;
}

MtObject* uGUIQuestList::cDetailInfo::MyDTI::newInstance() const {
    return new (16u) uGUIQuestList::cDetailInfo;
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

