// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUISkill.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Skill.h"
#include "cAcquirementData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cPlayPointInfo.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "sDialogBase.h"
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
#include "uGUIPopCmd01.h"
#include "uGUIPopSkillInfo.h"
#include "uGUIPopTopSel.h"
#include "uGUISkillLvUp.h"
#include "uGUISystemMsg.h"
#include "uUIMockUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUISkill::MyDTI::newInstance() const {
    return new (16u) uGUISkill;
}

MtObject* uGUISkill::cListItem::MyDTI::newInstance() const {
    return new (16u) cListItem;
}

MtObject* uGUISkill::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUISkill::cListInfo;
}

MtObject* uGUISkill::cJobData::MyDTI::newInstance() const {
    return new (16u) uGUISkill::cJobData;
}

void uGUISkill::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    cListItem* pItem = static_cast<cListItem*>(mpItem);
    if (pCtrl == nullptr || pItem == nullptr) {
        return;
    }
    if (mItemType == 0) {
        pCtrl->addMouseTouchListLight(pItem->mpInstMouseCollision, pItem->mpObjMouseCollision, pos, -1);
    } else if (mItemType == 1) {
        const s32 lr_pos = mPosX * 2;
        pItem->mIcon.addMouseTouchListDefault(pCtrl, pos, lr_pos);
        if (!mIsMaxLv) {
            pCtrl->addMouseTouchListLight(pItem->mButton.mpInstAnim, pItem->mButton.mpObjPolyMouseCollision, pos, lr_pos + 1);
        }
    } else {
        pItem->mIcon.addMouseTouchListDefault(pCtrl, pos, 0);
        if (!mIsMaxLv) {
            pCtrl->addMouseTouchListLight(pItem->mButton.mpInstAnim, pItem->mButton.mpObjPolyMouseCollision, pos, 1);
        }
    }
}

uGUISkill::uGUISkill() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGMDMenuCmn(nullptr), mpGMDAbilityCategory(nullptr), mpGMDJobInfo(nullptr), mpGMDParameter(nullptr), mpSeRes(nullptr), mpAbilityAddData(nullptr), mpInstNull(nullptr), mpInstNullDetail(nullptr), mpInstNullInfo(nullptr), mpInstNullDialog(nullptr), mFlowId(FLOW_NONE), mFlowIdNext(FLOW_NONE), mMenuType(0u), mRequestFlag(0u), mRequestFlagNow(0u), mPawnId(0u), mNowReqPawnId(0u), mpDrawSkillInfo(nullptr), mpSelectSkillInfo(nullptr), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpSubMenuCtrl(nullptr), mpShortCutCtrl(nullptr), mpPPModeCtrl(nullptr), mpListUDCtrl(nullptr), mpListLRCtrl(nullptr), mpSetCtrl(nullptr), mpTabCtrl(nullptr), mpDialogCtrl(nullptr), mpPresetCtrl(nullptr), mpPullDownCtrl(nullptr), mpNameEditCtrl(nullptr), mpSearchCtrl(nullptr), mpSearchJobCtrl(nullptr), mpSearchCostCtrl(nullptr), mpSearchLearnCtrl(nullptr), mpSearchKindCtrl(nullptr), mCostNow(0u), mCostMax(0u), mPresetNo(0u), mJobId(1u), mJobLevelMax(0u), mSkillGroup(0u), mSlotNo(0u), mSkillIndex(0u), mSkillIndexNext(0u), mSkillLv(0u), mAbilityCost(0u), mSkillId(0u), mSkillIconId(0u), mDialogHandle(0xffffffffu), mpGUIPopTopSel(nullptr), mpGUISystemMsg(nullptr), mpGUIPopCmd(nullptr), mpGUIPopSkillInfo(nullptr), mpGUISkillLvUp(nullptr), mpUIMockUp(nullptr), mBlankSlot(0u), mTexJobId(0u), mPPModeBit(0u), mIsSetDraw(false) {
    mSetList.setAutoDelete(true);
    mJobList.setAutoDelete(true);
    for (u32 i = 0; i < SKL_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUISkill"), 0u, true);
}

uGUISkill::~uGUISkill() {
    if (mpAbilityAddData != nullptr) {
        mpAbilityAddData->release();
        mpAbilityAddData = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGMDParameter != nullptr) {
        mpGMDParameter->release();
        mpGMDParameter = nullptr;
    }
    if (mpGMDJobInfo != nullptr) {
        mpGMDJobInfo->release();
        mpGMDJobInfo = nullptr;
    }
    if (mpGMDAbilityCategory != nullptr) {
        mpGMDAbilityCategory->release();
        mpGMDAbilityCategory = nullptr;
    }
    if (mpGMDMenuCmn != nullptr) {
        mpGMDMenuCmn->release();
        mpGMDMenuCmn = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

bool uGUISkill::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_SKILL_GUI"), 129u, 1473214131l))) == nullptr) {
            mpGUIRes;
            return false;
        }
    }
    if (mpGMDParameter == nullptr) {
        if ((mpGMDParameter = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARAMETER_GMD"), 129u, 0l))) == nullptr) {
            mpGMDParameter;
            return false;
        }
    }
    if (mpGMDJobInfo == nullptr) {
        if ((mpGMDJobInfo = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_INFO_GMD"), 129u, 0l))) == nullptr) {
            mpGMDJobInfo;
            return false;
        }
    }
    if (mpGMDAbilityCategory == nullptr) {
        if ((mpGMDAbilityCategory = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ABILITY_CATEGORY_GMD"), 129u, 0l))) == nullptr) {
            mpGMDAbilityCategory;
            return false;
        }
    }
    if (mpGMDMenuCmn == nullptr) {
        if ((mpGMDMenuCmn = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr) {
            mpGMDMenuCmn;
            return false;
        }
    }
    if (mpGMDRes == nullptr) {
        if ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr) {
            mpGMDRes;
            return false;
        }
    }
    if (mpSeRes == nullptr) {
        if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_JOB_SRQR"), 129u, 0l))) == nullptr) {
            mpSeRes;
            return false;
        }
    }
    if (mpAbilityAddData == nullptr) {
        if ((mpAbilityAddData = static_cast<rAcquirement::rAbilityAddData*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ABILITY_ADD_DATA_AAD"), 129u, 0l))) == nullptr) {
            mpAbilityAddData;
            return false;
        }
    }
    return true;
}

void uGUISkill::kill() {
    if (mpUIMockUp != nullptr) {
        mpUIMockUp->kill();
        mpUIMockUp = nullptr;
    }
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopTopSel != nullptr) {
        mpGUIPopTopSel->kill();
        mpGUIPopTopSel = nullptr;
    }
    if (mpGUIPopSkillInfo != nullptr) {
        mpGUIPopSkillInfo->kill();
        mpGUIPopSkillInfo = nullptr;
    }
    if (mpGUISkillLvUp != nullptr) {
        mpGUISkillLvUp->kill();
        mpGUISkillLvUp = nullptr;
    }
    this->uGUIBase::kill();
    static_cast<sGUIExt*>(sGUI::getInstance())->releasePointerItem();
    static_cast<sGUIExt*>(sGUI::getInstance())->updateFKeyPaletteGuide();
}

void uGUISkill::updatePtr() {
    if (mpGUIPopTopSel != nullptr) {
        if (!mpGUIPopTopSel->cUnit::isEnable()) {
            mpGUIPopTopSel = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIPopCmd != nullptr) {
        if (!mpGUIPopCmd->isEnable()) {
            mpGUIPopCmd = nullptr;
        }
    }
    if (mpGUIPopSkillInfo != nullptr) {
        if (!mpGUIPopSkillInfo->isEnable()) {
            mpGUIPopSkillInfo = nullptr;
        }
    }
    if (mpGUISkillLvUp != nullptr) {
        if (!mpGUISkillLvUp->isEnable()) {
            mpGUISkillLvUp = nullptr;
        }
    }
    if (mpUIMockUp != nullptr) {
        if (!mpUIMockUp->isEnable()) {
            mpUIMockUp = nullptr;
        }
    }
}

__attribute__((weak)) void uGUISkill::setup() {
    DDON_STUB("uGUISkill::setup")
    /* stub */
}

u32 uGUISkill::evCtrlClose(cControl::Message* msg) {
    if (mFlowId <= 19u) {
        if (((0xC8C20u >> (mFlowId & 31u)) & 1u) != 0) {
            this->uGUIBase::setInputEvent(68u);
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            return 1;
        }
    }
    return 0;
}

void uGUISkill::setupListMsg(uGUISkill::stListMsg& msg, cGUIInstance* pInst) {
    msg.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
    msg.mpObjMsgName = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 2u));
    msg.mpObjMsgNext = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 28u));
    msg.mpObjMsgLv = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 13u));
    msg.mpObjMsgLvVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 36u));
    msg.mpObjMsgNeedLv = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 41u));
    msg.mpObjMsgJp = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 15u));
    msg.mpObjMsgJpVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 22u));
    msg.mpObjMsgPP = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 45u));
    msg.mpObjMsgPPVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 44u));
    msg.mpObjMsgPointMode = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 48u));
    msg.mpObjMsgCost = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 33u));
    msg.mpObjMsgCostVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 24u));
    msg.mpObjMsgPreset = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 26u));
    msg.mpObjCARBase = static_cast<cGUIObjChildAnimationRoot*>(getObjectFromId(pInst, 30u));
    msg.mpObjNullPointer = static_cast<cGUIObjNull*>(getObjectFromId(pInst, 38u));
    msg.mpObjTexCostIcon = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 27u));
    msg.mpObjTexArrow = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 29u));
    msg.mpObjPolyMouseCollision = static_cast<cGUIObjPolygon*>(getObjectFromId(pInst, 25u));
}

void uGUISkill::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstNull), true);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstNull), true);
    switch (pInfoBase->mItemType) {
        case 0:
        {
            setupJobItem(pItem, static_cast<cListInfo*>(pInfoBase), index);
            break;
        }
        case 1:
        {
            setupNormalItem(pItem, static_cast<cListInfo*>(pInfoBase), index);
            break;
        }
        case 2:
        {
            setupCustomItem(pItem, static_cast<cListInfo*>(pInfoBase), index);
            break;
        }
        case 3:
        {
            setupAbilityItem(pItem, static_cast<cListInfo*>(pInfoBase), index);
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUISkill::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgXp), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgXpVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgNext), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgLv), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgLvVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgNeedLv), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgJp), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgJpVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgPP), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgPPVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgPointMode), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgCost), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgCostVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mMsg.mpObjMsgPreset), "", 0u, false);
    setInstanceExecuteTree(static_cast<cGUIInstance*>(pItem->mpInstNull), false);
    setInstanceVisible(static_cast<cGUIInstance*>(pItem->mpInstNull), false);
    if (pItem->mMsg.mpObjTexArrow != nullptr) {
        pItem->mMsg.mpObjTexArrow->setVisible(false);
    }
    pItemBase->mpObjPointerTarget = nullptr;
    pItemBase->mpInstPointerTarget = nullptr;
    pItemBase->mpRefUIFocus = nullptr;
    pItem->mIcon.setEmpty();
    pItemBase->mIsVisible = false;
}

void uGUISkill::setupSubSet(uGUISkill::stSubSet& sub, cGUIInstance* pInst) {
    sub.mpInstAnim = static_cast<cGUIInstAnimation*>(pInst);
    sub.mpObjMsgTitle = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 2u));
    sub.mpObjMsgPresetTitle = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 43u));
    sub.mpObjMsgCost = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 24u));
    sub.mpObjMsgCostVal = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 34u));
    sub.mpObjMsgCostMax = static_cast<cGUIObjMessage*>(getObjectFromId(pInst, 28u));
    sub.mpObjTexGauge = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 25u));
    sub.mpObjTexGaugeUp = static_cast<cGUIObjTexture*>(getObjectFromId(pInst, 26u));
    if (sub.mpObjMsgPresetTitle == nullptr) {
        return;
    }
    sub.mpObjMsgPresetTitle->mMsgAttr = sub.mpObjMsgPresetTitle->mMsgAttr & 0xFFFFFFF7u;
}

u32 uGUISkill::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        if (mFlowId <= 28u) {
            if (((0x1EFFFC60u >> (mFlowId & 31u)) & 1u) != 0) {
                this->uGUIBase::setInputEvent(67u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUISkill::evCtrlDecide(cControl::Message* msg) {
    bool isDecide = false;
    switch (mFlowId) {
    case FLOW_JOB: {
        const u8 job_id_now = cContextInterface::getJob(getContext());
        const u8 job_id = getChangeJobId();
        if (job_id_now != job_id) {
            isDecide = true;
        }
        break;
    }
    case FLOW_JOB_CONFIRM:
        if ((mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == BUTTON_NO && msg != nullptr) {
            msg->changeSE = 5;
        }
        isDecide = true;
        break;
    case FLOW_CUSTOM_SELECT:
        if ((mpPullDownCtrl != nullptr ? mpPullDownCtrl->getCurrentPos() : 0) == 0) {
            isDecide = true;
            break;
        }
        switch (mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0) {
        case 0: {
            const cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr && pInfo->mId != 0 && pInfo->mLv != 0) {
                isDecide = true;
                mMouse.mIcon.setType(cReferenceUIIconSkill::TYPE_SKILL);
                mMouse.mIcon.setImage(pInfo->mIconId);
                mMouse.mIcon.setLevel(pInfo->mLv);
                mMouse.mIcon.update();
            }
            break;
        }
        case 1: {
            const cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr && pInfo->mIsNext) {
                if (!pInfo->mIsEnableLv && !pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(21), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableLv) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(19), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(20), 1, nullptr, nullptr, 0, 0, true);
                } else {
                    isDecide = true;
                }
            }
            break;
        }
        case 2: {
            const u32 set_select = (mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0);
            if (set_select < 4 && mSet.mCustom[set_select].mpInfo != nullptr) {
                isDecide = true;
            }
            break;
        }
        }
        break;
    case FLOW_CUSTOM_JOB:
        isDecide = true;
        break;
    case FLOW_CUSTOM_SET: {
        const u32 select = (mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0);
        if (select < 4) {
            if (mSet.mCustom[select].mpInfo != nullptr && mSet.mCustom[select].mpInfo->mId == mSkillId) {
                break;
            }
            isDecide = true;
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        }
        break;
    }
    case FLOW_NORMAL_SELECT: {
        if ((mpPullDownCtrl != nullptr ? mpPullDownCtrl->getCurrentPos() : 0) == 0) {
            isDecide = true;
            break;
        }
        const u32 pos_x = (mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0);
        switch (pos_x) {
        case 1:
        case 3: {
            const cListInfo* pInfo = getNormalListInfo();
            if (pInfo != nullptr && pInfo->mIsNext) {
                if (!pInfo->mIsEnableLv && !pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(21), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableLv) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(19), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(20), 1, nullptr, nullptr, 0, 0, true);
                } else {
                    isDecide = true;
                }
            }
            break;
        }
        }
        break;
    }
    case FLOW_NORMAL_JOB:
        isDecide = true;
        break;
    case FLOW_CUSTOM_LVUP:
        if ((mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == BUTTON_NO && msg != nullptr) {
            msg->changeSE = 5;
        }
        isDecide = true;
        break;
    case FLOW_NORMAL_LVUP:
        if ((mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == BUTTON_NO && msg != nullptr) {
            msg->changeSE = 5;
        }
        isDecide = true;
        break;
    case FLOW_ABILITY_SELECT: {
        if ((mpPullDownCtrl != nullptr ? mpPullDownCtrl->getCurrentPos() : 0) == 0) {
            isDecide = true;
            break;
        }
        const u32 pos_x = (mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0);
        switch (pos_x) {
        case 0: {
            const cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr && pInfo->mId != 0 && pInfo->mLv != 0) {
                if (pInfo->mSlot == 0) {
                    isDecide = true;
                    mMouse.mIcon.setType(cReferenceUIIconSkill::TYPE_ABILITY);
                    mMouse.mIcon.setImage(pInfo->mIconId);
                    mMouse.mIcon.setLevel(pInfo->mLv);
                    mMouse.mIcon.update();
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(35), 1, nullptr, nullptr, 0, 0, true);
                }
            }
            break;
        }
        case 1: {
            const cListInfo* pInfo = getListInfo();
            if (pInfo != nullptr && pInfo->mIsNext) {
                if (!pInfo->mIsEnableLv && !pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(21), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableLv) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(19), 1, nullptr, nullptr, 0, 0, true);
                } else if (!pInfo->mIsEnableJp) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(20), 1, nullptr, nullptr, 0, 0, true);
                } else {
                    isDecide = true;
                }
            }
            break;
        }
        case 2: {
            const u32 select = (mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0);
            if (select < mSetList.length()) {
                const cListInfo* pParam = mSetList[select];
                if (pParam != nullptr && pParam->mSlot != mBlankSlot) {
                    mSlotNo = pParam->mSlot;
                    isDecide = true;
                }
            }
            break;
        }
        }
        break;
    }
    case FLOW_ABILITY_JOB:
        isDecide = true;
        break;
    case FLOW_ABILITY_SET: {
        const u32 select = (mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0);
        if (select < mSetList.length()) {
            const cListInfo* pParam = nullptr;
            u32 cost = mCostNow + mAbilityCost;
            pParam = mSetList[select];
            if (pParam != nullptr) {
                mSlotNo = pParam->mSlot;
                cost -= pParam->mCost;
            }
            if (cost <= mCostMax) {
                isDecide = true;
                if (msg != nullptr) {
                    msg->changeSE = 0;
                }
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(34), 1, nullptr, nullptr, 0, 0, true);
            }
        }
        break;
    }
    case FLOW_ABILITY_LVUP:
        if ((mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == BUTTON_NO && msg != nullptr) {
            msg->changeSE = 5;
        }
        isDecide = true;
        break;
    case FLOW_ABILITY_SEARCH: {
        const u32 pos_y = (mpSearchCtrl != nullptr ? mpSearchCtrl->getCurrentPos() : 0);
        switch (pos_y) {
        case SEARCH_JOB_ALL:
        case SEARCH_JOB:
        case SEARCH_LEARN:
        case SEARCH_KIND_ALL:
        case SEARCH_KIND_00:
        case SEARCH_KIND_01:
        case SEARCH_KIND_02:
        case SEARCH_KIND_03:
        case SEARCH_KIND_04:
        case SEARCH_KIND_05:
            isDecide = true;
            if (msg != nullptr) {
                msg->changeSE = 2;
            }
            break;
        case SEARCH_COST_OVER:
        case SEARCH_COST_UNDER:
            if (msg->pSender == mpSearchCostCtrl) {
                isDecide = true;
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
            }
            break;
        case SEARCH_BUTTON:
            switch (mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) {
            case BUTTON_YES:
                if (mSearch.mButton[BUTTON_YES].isEnable()) {
                    isDecide = true;
                }
                break;
            case BUTTON_NO:
                isDecide = true;
                if (msg != nullptr) {
                    msg->changeSE = 5;
                }
                break;
            }
            break;
        }
        break;
    }
    case FLOW_PRESET_SELECT:
        isDecide = true;
        break;
    case FLOW_PRESET_RENAME:
        if ((mpNameEditCtrl != nullptr ? mpNameEditCtrl->getCurrentPos() : 0) == 1 && (mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0) == BUTTON_NO && msg != nullptr) {
            msg->changeSE = 5;
        }
        isDecide = true;
        break;
    }
    if (isDecide) {
        setInputEvent(INPUTEVENT_DECIDE);
        return 1;
    }
    return 0;
}

u32 uGUISkill::evCtrlSubMenu(cControl::Message* msg) {
    if (mFlowId != FLOW_CUSTOM_SELECT && mFlowId != FLOW_CUSTOM_SET) {
        if (mFlowId != FLOW_ABILITY_SELECT) {
            return 0;
        }
        setInputEvent(INPUTEVENT_SUBMENU);
        return 1;
    }
    if (mPawnId == 0) {
        if (msg != nullptr) {
            msg->changeSE = 184;
        }
        setInputEvent(INPUTEVENT_CHANGE_GROUP);
        return 1;
    }
    return 0;
}

u32 uGUISkill::evCtrlShortCut(cControl::Message* msg) {
    if (mpPullDownCtrl != nullptr) {
        if (mpPullDownCtrl->mCurrentPos != 0) {
            if ((mpListLRCtrl != nullptr) && (mpListLRCtrl->mCurrentPos != 0)) {
                return 0;
            }
            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                const cListInfo* pInfo = static_cast<const cListInfo*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]);
                if (pInfo != nullptr) {
                    if (pInfo->mLv != 0) {
                        if (pInfo->mSlot == 0) {
                            if (mBlankSlot != 0) {
                                if (static_cast<int>(mCostMax) < (mCostNow + pInfo->mCost)) {
                                    sGUI* t0 = sGUI::getInstance();
                                    static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(mpGMDRes, 34u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                                    return 0;
                                } else {
                                    this->uGUIBase::setInputEvent(71u);
                                    if (msg != nullptr) {
                                        msg->changeSE = 0;
                                    }
                                    return 1;
                                }
                            } else {
                                return 0;
                            }
                        } else {
                            this->uGUIBase::setInputEvent(71u);
                            if (msg != nullptr) {
                                msg->changeSE = 0;
                            }
                            return 1;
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
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUISkill::evCtrlPPMode(cControl::Message* msg) {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            if (pInfo->mIsPPRelease) {
                this->uGUIBase::setInputEvent(72u);
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                return 1;
            }
        }
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
        return 0;
    } else {
        if (msg != nullptr) {
            msg->changeSE = 0;
        }
        return 0;
    }
}

u32 uGUISkill::evCtrlAdjustTab(cControl::Message* msg) {
    if (mFlowId <= 18u) {
        if (((0x48400u >> (mFlowId & 31u)) & 1u) != 0) {
            this->uGUIBase::setInputEvent(74u);
            return 1;
        }
    }
    return 0;
}

u32 uGUISkill::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            const bool isUp = msg->reason == nGUIExt::TRG_UP;
            const bool isLeft = msg->reason == nGUIExt::TRG_LEFT;
            const bool isRight = msg->reason == nGUIExt::TRG_RIGHT;
            const bool isSelectPullDown = mpPullDownCtrl == nullptr || mpPullDownCtrl->getCurrentPos() == 0;
            if (mpPullDownCtrl != nullptr && msg->pSender == mpPullDownCtrl && !isSelectPullDown) {
                const u32 select = mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0;
                switch (mFlowId) {
                case FLOW_CUSTOM_SELECT:
                    if (select <= 1) {
                        if (isUp) {
                            mList.mListCtrl.setListPos(mList.mListCtrl.length() - 1, false);
                        } else {
                            mList.mListCtrl.setListPos(0, false);
                        }
                    } else {
                        if (isUp) {
                            if (mpSetCtrl != nullptr) {
                                mpSetCtrl->setCurrentPos(mpSetCtrl->getItemNum() - 1, false);
                            }
                        } else if (mpSetCtrl != nullptr) {
                            mpSetCtrl->setCurrentPos(0, false);
                        }
                    }
                    break;
                case FLOW_NORMAL_SELECT:
                    if (isUp) {
                        if (mpListUDCtrl != nullptr) {
                            mpListUDCtrl->setCurrentPos(mpListUDCtrl->getItemNum() - 1, false);
                        }
                    } else if (mpListUDCtrl != nullptr) {
                        mpListUDCtrl->setCurrentPos(0, false);
                    }
                    break;
                case FLOW_ABILITY_SELECT:
                    if (select <= 1) {
                        if (isUp) {
                            mList.mListCtrl.setListPos(mList.mListCtrl.length() - 1, false);
                        } else {
                            mList.mListCtrl.setListPos(0, false);
                        }
                    } else if (mpSetCtrl != nullptr) {
                        const s32 col = mpSetCtrl->getCurrentColumn();
                        if (isUp) {
                            const s32 num = mpSetCtrl->getItemNum();
                            const s32 minus = num % 2 == 1 && col == 1 ? 2 : 1;
                            mpSetCtrl->setCurrentPos(num - minus, false);
                        } else {
                            mpSetCtrl->setCurrentPos(col, false);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            if (msg->pSender == mpSearchCostCtrl) {
                const bool isOver = mpSearchCtrl != nullptr && mpSearchCtrl->getCurrentPos() == SEARCH_COST_OVER;
                uGUIBase::cReferenceUINumBox& num_box = isOver ? mSearch.mCostOver : mSearch.mCostUnder;
                const bool isLeft = msg->reason == nGUIExt::TRG_LEFT;
                const bool isRight = msg->reason == nGUIExt::TRG_RIGHT;
                if (isLeft || isRight) {
                    if (isLeft && num_box.getNum() != num_box.getMin()) {
                        num_box.pushLArrow(-1);
                    } else if (isRight && num_box.getNum() != num_box.getMax()) {
                        num_box.pushRArrow(1);
                    } else {
                        msg->changeSE = 20;
                        setInputEvent(INPUTEVENT_NOT_SELECT);
                        return 1;
                    }
                    adjustSearchCost(isOver);
                    msg->changeSE = 2;
                    return 1;
                }
            }
            if (!isSelectPullDown) {
                if (mFlowId == FLOW_CUSTOM_SELECT) {
                    if (mpListLRCtrl != nullptr && mpListLRCtrl->getCurrentPos() == 1) {
                        cListInfo* pInfo = getListInfo();
                        if (pInfo == nullptr || !pInfo->isFocusEnable()) {
                            if (isRight) {
                                mpListLRCtrl->setCurrentPos(2, false);
                            } else {
                                mpListLRCtrl->setCurrentPos(0, false);
                            }
                        }
                    }
                } else if (mFlowId == FLOW_NORMAL_SELECT) {
                    u32 pos_x = mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0;
                    if (mpListLRCtrl != nullptr && (pos_x == 1 || pos_x == 3)) {
                        cListInfo* pInfo = getNormalListInfo();
                        if (pInfo != nullptr && !pInfo->isFocusEnable()) {
                            pos_x = isRight ? 2 : isLeft ? 0 : pos_x - 1;
                            mpListLRCtrl->setCurrentPos(pos_x, false);
                        }
                    }
                    if (getNormalListInfo() == nullptr && pos_x >= 2) {
                        if (mpListLRCtrl != nullptr) {
                            mpListLRCtrl->setCurrentPos(1, false);
                        }
                        cListInfo* pInfo = getNormalListInfo();
                        if (pInfo != nullptr && !pInfo->isFocusEnable() && mpListLRCtrl != nullptr) {
                            mpListLRCtrl->setCurrentPos(0, false);
                        }
                    }
                } else if (mFlowId == FLOW_ABILITY_SELECT) {
                    if (mpListLRCtrl != nullptr && mpListLRCtrl->getCurrentPos() == 1) {
                        cListInfo* pInfo = getListInfo();
                        if (pInfo == nullptr || !pInfo->isFocusEnable()) {
                            if (isRight && mSetList.length() != 0) {
                                mpListLRCtrl->setCurrentPos(2, false);
                            } else {
                                mpListLRCtrl->setCurrentPos(0, false);
                            }
                        }
                    }
                }
            }
            if (msg->reason == nGUIExt::MOUSE_OVER && msg->pSender == mpSetCtrl && (mFlowId == FLOW_CUSTOM_SET || mFlowId == FLOW_ABILITY_SET)) {
                if (mpSetCtrl != nullptr) {
                    mpSetCtrl->setCurrentPos(msg->mouse_hit_id, false);
                }
            }
            if (msg->pSender == nullptr || msg->pSender->getCurrentPos() == msg->pSender->getOldPos()) {
                msg->changeSE = 0;
                return 0;
            }
        }
        else {
            msg->changeSE = 0;
            return 0;
        }
    }
    setInputEvent(INPUTEVENT_ADJUST_CURSOR);
    return 1;
}

__attribute__((weak)) u32 uGUISkill::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUISkill::evCtrlMouseClick")
    return {};
}

u32 uGUISkill::evCtrlMouseDrop(cControl::Message* msg) {
    u32 v0_0 = mFlowId;
    if (v0_0 != 11) {
        if (v0_0 != 19) {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
            return 0;
        }
    }
    if (msg != nullptr) {
        u32 v1_0;
        if (msg->mouse_hit_id != -1) {
            u32 t0 = evCtrlDecide(msg);
            if (t0 != 0) {
                return t0;
            }
            v1_0 = mFlowId;
        } else {
            v1_0 = v0_0;
        }
        if (v1_0 <= 28u) {
            if (((0x1EFFFC60u >> (v1_0 & 31u)) & 1u) != 0) {
                this->uGUIBase::setInputEvent(67u);
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

__attribute__((weak)) void uGUISkill::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUISkill::requestServer")
    /* stub */
}

__attribute__((weak)) void uGUISkill::updateMove() {
    DDON_STUB("uGUISkill::updateMove")
    /* stub */
}

void uGUISkill::setupWindowActive() {
    if (static_cast<int>(mFlowId) <= 2) {
        if (mFlowId != 0) {
            setWindowActive(true);
        }
    } else {
        if (static_cast<int>(mFlowId) <= 29) {
            switch (mFlowId - 3u) {
                case 0:
                {
                    break;
                }
                case 1:
                {
                    if (mpGUIPopTopSel != nullptr) {
                        if (!mpGUIPopTopSel->mIsWindowActive) {
                            mpGUIPopTopSel->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 3:
                {
                    if (mpGUISystemMsg != nullptr) {
                        if (!mpGUISystemMsg->mIsWindowActive) {
                            mpGUISystemMsg->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 9:
                {
                    if (mpGUIPopCmd != nullptr) {
                        if (!mpGUIPopCmd->mIsWindowActive) {
                            mpGUIPopCmd->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 11:
                {
                    if (mpGUISystemMsg != nullptr) {
                        if (!mpGUISystemMsg->mIsWindowActive) {
                            mpGUISystemMsg->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 14:
                {
                    if (mpGUISystemMsg != nullptr) {
                        if (!mpGUISystemMsg->mIsWindowActive) {
                            mpGUISystemMsg->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 17:
                {
                    if (mpGUIPopCmd != nullptr) {
                        if (!mpGUIPopCmd->mIsWindowActive) {
                            mpGUIPopCmd->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 18:
                {
                    if (mpGUIPopCmd != nullptr) {
                        if (!mpGUIPopCmd->mIsWindowActive) {
                            mpGUIPopCmd->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 22:
                {
                    if (mpGUISystemMsg != nullptr) {
                        if (!mpGUISystemMsg->mIsWindowActive) {
                            mpGUISystemMsg->setWindowActive(true);
                        }
                    }
                    break;
                }
                case 24:
                {
                    if (mpGUIPopCmd != nullptr) {
                        if (!mpGUIPopCmd->mIsWindowActive) {
                            mpGUIPopCmd->setWindowActive(true);
                        }
                    }
                    break;
                }
                default:
                {
                    setWindowActive(true);
                    break;
                }
            }
        } else {
            if (mFlowId != 30) {
                setWindowActive(true);
            }
        }
    }
}

void uGUISkill::moveInput() {
    switch (mFlowId) {
    case FLOW_JOB:
    case FLOW_CUSTOM_SELECT:
    case FLOW_CUSTOM_SET:
    case FLOW_NORMAL_SELECT:
    case FLOW_ABILITY_SELECT:
    case FLOW_ABILITY_SET:
        mTop.mClose.execute();
        break;
    }
    mPullDown.mPullDown.execute();
    switch (mFlowId) {
    case FLOW_TOP:
        if (mpGUIPopTopSel != nullptr) {
            if (mpGUIPopTopSel->isCancel()) {
                setInputEvent(INPUTEVENT_CANCEL);
            } else if (mpGUIPopTopSel->isDecide()) {
                setInputEvent(INPUTEVENT_DECIDE);
            }
        } else {
            setFlowId(FLOW_TOP);
        }
        break;
    case FLOW_JOB:
        if (mpPPModeCtrl != nullptr) {
            mpPPModeCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        break;
    case FLOW_CUSTOM_SELECT:
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpSubMenuCtrl != nullptr) {
            mpSubMenuCtrl->execute();
        }
        if (mpPullDownCtrl != nullptr) {
            mpPullDownCtrl->execute();
        }
        if (mpListLRCtrl != nullptr) {
            mpListLRCtrl->execute();
        }
        if (mpSetCtrl != nullptr) {
            mpSetCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        break;
    case FLOW_CUSTOM_SET:
        if (mpSetCtrl != nullptr) {
            mpSetCtrl->execute();
        }
        if (mpSubMenuCtrl != nullptr) {
            mpSubMenuCtrl->execute();
        }
        break;
    case FLOW_NORMAL_SELECT:
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpPullDownCtrl != nullptr) {
            mpPullDownCtrl->execute();
        }
        if (mpListLRCtrl != nullptr) {
            mpListLRCtrl->execute();
        }
        if (mpListUDCtrl != nullptr) {
            mpListUDCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        break;
    case FLOW_ABILITY_SELECT:
        if (mpTabCtrl != nullptr) {
            mpTabCtrl->execute();
        }
        if (mpSubMenuCtrl != nullptr) {
            mpSubMenuCtrl->execute();
        }
        if (mpPullDownCtrl != nullptr) {
            mpPullDownCtrl->execute();
        }
        if (mpListLRCtrl != nullptr) {
            mpListLRCtrl->execute();
        }
        if (mpSetCtrl != nullptr) {
            mpSetCtrl->execute();
        }
        if (mpShortCutCtrl != nullptr) {
            mpShortCutCtrl->execute();
        }
        mList.mListCtrl.executeCtrl();
        break;
    case FLOW_ABILITY_SET:
        if (mpSetCtrl != nullptr) {
            mpSetCtrl->execute();
        }
        break;
    case FLOW_ABILITY_SEARCH:
        if (mpSearchCtrl != nullptr) {
            mpSearchCtrl->execute();
        }
        if (mpSearchJobCtrl != nullptr) {
            mpSearchJobCtrl->execute();
        }
        if (mpSearchCostCtrl != nullptr) {
            mpSearchCostCtrl->execute();
        }
        if (mpSearchLearnCtrl != nullptr) {
            mpSearchLearnCtrl->execute();
        }
        if (mpSearchKindCtrl != nullptr) {
            mpSearchKindCtrl->execute();
        }
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->execute();
        }
        break;
    case FLOW_ABILITY_SEARCH_SUB:
        if (mpSearchCtrl != nullptr && mpSearchCtrl->getCurrentPos() == 2) {
            mSearch.mCostOver.moveInput();
        } else {
            mSearch.mCostUnder.moveInput();
        }
        break;
    case FLOW_PRESET_SELECT:
        mPresetL.mClose.execute();
        if (mpPresetCtrl != nullptr) {
            mpPresetCtrl->execute();
        }
        break;
    case FLOW_PRESET_RENAME:
        if (mpNameEditCtrl != nullptr) {
            mpNameEditCtrl->execute();
        }
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->execute();
        }
        break;
    case FLOW_PRESET_RENAME_EXEC:
        mNameEdit.mTextBox.execute();
        break;
    case FLOW_CUSTOM_CMD:
    case FLOW_ABILITY_CMD:
    case FLOW_ABILITY_SET_CMD:
    case FLOW_PRESET_CMD:
        if (mpGUIPopCmd == nullptr && mInputEventId == 0) {
            setInputEvent(INPUTEVENT_CANCEL);
        }
        break;
    case FLOW_CUSTOM_JOB:
    case FLOW_NORMAL_JOB:
    case FLOW_ABILITY_JOB:
        if (mPullDown.mPullDown.mState == 0) {
            if (mPullDown.mPullDown.isDecide()) {
                setInputEvent(INPUTEVENT_DECIDE);
            } else {
                setInputEvent(INPUTEVENT_CANCEL);
            }
        } else if (mPullDown.mPullDown.isDecide()) {
            const u32 index = mPullDown.mPullDown.mCursorIdx;
            if (index < mJobList.length() && mJobList[index] != nullptr) {
                mPullDown.mJobIcon.setWithSecret(mJobList[index]->mId);
            }
        }
        break;
    case FLOW_JOB_CONFIRM:
    case FLOW_CUSTOM_LVUP:
    case FLOW_NORMAL_LVUP:
    case FLOW_ABILITY_LVUP:
        updateDialog();
        break;
    }
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

__attribute__((weak)) void uGUISkill::setFlowId(u32 flow_id) {
    DDON_STUB("uGUISkill::setFlowId")
    /* stub */
}

void uGUISkill::updateDialog() {
    if (mpGUISystemMsg != nullptr && mpGUISystemMsg->getResult() != RESULT_EXIT) {
        return;
    }
    const s32 select = mpGUISystemMsg != nullptr ? mpGUISystemMsg->getChoicePos(-1) : 1;
    if (select == 0) {
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->setCurrentPos(0, false);
        }
        setInputEvent(INPUTEVENT_DECIDE);
    } else {
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->setCurrentPos(1, false);
        }
        setInputEvent(INPUTEVENT_CANCEL);
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
}

__attribute__((weak)) void uGUISkill::moveEvent() {
    DDON_STUB("uGUISkill::moveEvent")
    /* stub */
}

void uGUISkill::setupJobInfo() {
    setInstanceVisible(mInfo.mpInstNull, true);
    const u32 job_id = getChangeJobId();
    setObjectMessage(mInfo.mpObjMsgTitle, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), 0, false);
    setObjectMessage(mInfo.mpObjMsgCaptionTitle, getMsg(28), 0, false);
    setObjectMessage(mInfo.mpObjMsgArmsTitle, getMsg(29), 0, false);
    const nGUIExt::JobParam* const job_param = cGUIUtility::GetJobParamFromJobId(job_id);
    if (job_param != nullptr) {
        setObjectMessage(mInfo.mpObjMsgCaption, cGUIUtility::GetJobInfoMsg(mpGMDJobInfo, job_id), 0, false);
        setObjectMessage(mInfo.mpObjMsgArms00, static_cast<sGUIExt*>(sGUI::getInstance())->getWeaponCtgrName(job_param->mMainWeaponCategory), 0, false);
        setObjectMessage(mInfo.mpObjMsgArms01, static_cast<sGUIExt*>(sGUI::getInstance())->getWeaponCtgrName(job_param->mSubWeaponCategory), 0, false);
    }
    requestJobTex(job_id, false);
    setupMockUp(job_id);
}

void uGUISkill::adjustJobCursor(bool isImmediate) {
    mList.mCursor.setVisible(false);
    mTop.mGuide.setDispBit(0);
    const u32 select = mList.mListCtrl.getListPos();
    if (select < mList.mListCtrl.getInfoNum()) {
        mList.mCursor.setCtrlPos(select, isImmediate);
        mList.mCursor.setVisible(true);
        mList.mListCtrl.setListPos(select, false);
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr && pInfo->mIsPPRelease) {
            mTop.mGuide.setDispBit(SKL_CHANGE_PP_MODE);
        }
        setupJobInfo();
    }
}

__attribute__((weak)) void uGUISkill::adjustCustomCursor() {
    DDON_STUB("uGUISkill::adjustCustomCursor")
    /* stub */
}

void uGUISkill::setupAbilitySetList() {
    const u32 list_num = mSetList.length();
    const uGUISkill::cListInfo* pParam = nullptr;
    for (u32 i = 0; i < stSet::ability_num; i++) {
        uGUISkill::stSetItem& item = mSet.mAbility[i];
        if (item.mpInstNull == nullptr) {
            continue;
        }
        pParam = nullptr;
        if (i < list_num) {
            pParam = mSetList[i];
        }
        const bool isVisible = (pParam != nullptr);
        setInstanceExecuteTree(item.mpInstNull, isVisible);
        setInstanceVisibleTree(item.mpInstNull, isVisible);
        if (pParam == nullptr) {
            continue;
        }
        setSequenceId(item.mMsg.mpInstAnim, 0xf4244, false);
        if (pParam->mId != 0) {
            setObjectMessage(item.mMsg.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pParam->mId), 0, false);
            const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityParam(pParam->mId);
            item.mIcon.setImage(info.mIconId);
            item.mIcon.setLevel(pParam->mLv);
            mTempStr.format("%d", pParam->mCost);
            setObjectMessage(item.mMsg.mpObjMsgCostVal, mTempStr.ptr(), 0, false);
            cGUIUtility::setVisible(item.mMsg.mpObjTexCostIcon, true);
            mTempStr.format("%d", pParam->mLv);
            setObjectMessage(item.mMsg.mpObjMsgLv, getCmnMsg(21), 0, false);
            setObjectMessage(item.mMsg.mpObjMsgLvVal, mTempStr.ptr(), 0, false);
        } else {
            setObjectMessage(item.mMsg.mpObjMsgName, "", 0, false);
            setObjectMessage(item.mMsg.mpObjMsgCostVal, "", 0, false);
            setObjectMessage(item.mMsg.mpObjMsgLv, "", 0, false);
            setObjectMessage(item.mMsg.mpObjMsgLvVal, "", 0, false);
            cGUIUtility::setVisible(item.mMsg.mpObjTexCostIcon, false);
            item.mIcon.setEmpty();
        }
    }
    for (u32 i = 0; i < stSet::custom_num; i++) {
        setInstanceVisible(mSet.mCustom[i].mpInstNull, false);
    }
    setObjectMessage(mSet.mSub.mpObjMsgCost, getMenuCmnMsg(10), 0, false);
    mTempStr.format("%d", mCostNow);
    setObjectMessage(mSet.mSub.mpObjMsgCostVal, mTempStr.ptr(), 0, false);
    mTempStr.format("%s%d", getMenuCmnMsg(19), mCostMax);
    setObjectMessage(mSet.mSub.mpObjMsgCostMax, mTempStr.ptr(), 0, false);
    setMessageHorizontalInterval(mSet.mSub.mpObjMsgCostVal, mSet.mSub.mpObjMsgCostMax, 0.0f, false);
    setStatusGauge(mSet.mSub.mpObjTexGauge, nullptr, static_cast<f32>(mCostNow), static_cast<f32>(mCostMax), false);
    setStatusGauge(mSet.mSub.mpObjTexGaugeUp, nullptr, static_cast<f32>(mCostNow), static_cast<f32>(mCostMax), false);
}

void uGUISkill::adjustAbilityCursor() {
    u32 dispBit = 0;
    if (mpListLRCtrl != nullptr) { mpListLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpPullDownCtrl != nullptr) { mpPullDownCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpSetCtrl != nullptr) { mpSetCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpShortCutCtrl != nullptr) { mpShortCutCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    mList.mListCtrl.setEnableKey(false);
    adjustCursorInit();
    if (mFlowId == FLOW_ABILITY_SELECT && mpListLRCtrl != nullptr && mpListLRCtrl->getCurrentPos() >= 2) {
        const s32 list_num = mSetList.length();
        if (list_num == 0) { mpListLRCtrl->setCurrentPos(0, false); }
        else if ((mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0) >= list_num && mpSetCtrl != nullptr) { mpSetCtrl->setCurrentPos(list_num - 1, false); }
    }
    if (mpPullDownCtrl == nullptr || mpPullDownCtrl->getCurrentPos() == 0) {
        if (mpPullDownCtrl != nullptr) { mpPullDownCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); mpPullDownCtrl->setTrgLoop(true); }
        mPullDown.mPullDown.setFocus(true);
    } else {
        u32 lr_pos = mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0;
        if (lr_pos <= 1) {
            if (mList.mListCtrl.getListPos() == 0) { mpPullDownCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); mpPullDownCtrl->setTrgLoop(false); }
            if (lr_pos == 0 && mpShortCutCtrl != nullptr) { mpShortCutCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            if (mpListLRCtrl != nullptr) { mpListLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            mList.mListCtrl.setEnableKey(true);
            const cListInfo* pInfo = getListInfo();
            mpSelectSkillInfo = pInfo;
            setupCustomInfo(pInfo);
            setSelectInfo(mpSelectSkillInfo);
            if (pInfo != nullptr) {
                if (lr_pos == 1 && !pInfo->isFocusEnable()) {
                    lr_pos = 0;
                    if (mpListLRCtrl != nullptr) { mpListLRCtrl->setCurrentPos(0, false); }
                }
                const bool isIcon = lr_pos == 0;
                cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
                if (pItem != nullptr) {
                    pItem->mpObjPointerTarget = nullptr;
                    pItem->mpInstPointerTarget = nullptr;
                    if (isIcon) {
                        pItem->mpObjPointerTarget = pItem->mIcon.getObjPointer();
                        pItem->mIcon.setFocus(true);
                    } else {
                        pItem->mpObjPointerTarget = pItem->mButton.mpObjPointerPos;
                        cGUIUtility::setVisible(pItem->mButton.mpObjTexFocus, true);
                    }
                }
                dispBit = isIcon ? 35 : 4;
                setStatusGauge(mSet.mSub.mpObjTexGaugeUp, nullptr, mCostNow + pInfo->mCost, mCostMax, false);
            }
            mList.mListCtrl.resetPointerPos();
            mList.mListCtrl.setAutoDispPointer(true);
        } else if (lr_pos == 2) {
            if (mpSetCtrl != nullptr && mpSetCtrl->getCurrentRow() == 0) { mpPullDownCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); mpPullDownCtrl->setTrgLoop(false); }
            if (mList.mListCtrl.length() != 0 && mpSetCtrl != nullptr && mpSetCtrl->getCurrentColumn() == 0 && mpListLRCtrl != nullptr) { mpListLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            if (mpSetCtrl != nullptr) { mpSetCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
            const u32 select = mpSetCtrl != nullptr ? mpSetCtrl->getCurrentPos() : 0;
            if (select < stSet::ability_num) { stSetItem& item = mSet.mAbility[select]; item.mIcon.setFocus(true); }
            if (select < mSetList.length()) {
                mpSelectSkillInfo = mSetList[select];
                setupCustomInfo(mpSelectSkillInfo);
                if (mFlowId == FLOW_ABILITY_SELECT) { setSelectInfo(mpSelectSkillInfo); }
            }
            dispBit = mpSelectSkillInfo != nullptr ? 16 : 8;
            if (mFlowId != FLOW_ABILITY_SET) { setStatusGauge(mSet.mSub.mpObjTexGaugeUp, nullptr, mCostNow, mCostMax, false); }
        }
    }
    if (mFlowId == FLOW_ABILITY_SELECT && mpListLRCtrl != nullptr && mpListLRCtrl->getCurrentPos() == 2) { mTop.mGuide.setDispBit(0); }
    else { mTop.mGuide.setDispBit(dispBit); }
}

void uGUISkill::eventDecide() {
    switch (mFlowId) {
    case FLOW_TOP:
        if (mpGUIPopTopSel != nullptr) {
            mPawnId = mpGUIPopTopSel->getPawnId();
            mJobId = cContextInterface::getJob(getContext());
            mSkillGroup = 0;
            if (mpUIMockUp != nullptr) {
                if (mPawnId == 0) {
                    mpUIMockUp->setupPlayerModelContext(getContext());
                } else {
                    mpUIMockUp->setupPawnModelContext(getContext());
                }
            }
            requestJobTex(mJobId, true);
            mPPModeBit = 0;
            for (u32 i = 1; i < 11; i++) {
                if (isPPMode(i)) {
                    mPPModeBit |= 1 << i;
                }
            }
            if (mMenuType == 0) {
                switch (mpGUIPopTopSel->getSelectPos()) {
                case 1: setFlowId(FLOW_JOB); break;
                case 2: requestSkillData(); requestAbilityData(); requestPawnData(); requestServer(FLOW_CUSTOM_SELECT); break;
                case 3: requestSkillData(); requestAbilityData(); requestPawnData(); requestServer(FLOW_ABILITY_SELECT); break;
                }
            } else {
                switch (mpGUIPopTopSel->getSelectPos()) {
                case 1: requestSkillData(); requestAbilityData(); requestPawnData(); requestServer(FLOW_CUSTOM_SELECT); break;
                case 2: requestSkillData(); requestAbilityData(); requestPawnData(); requestServer(FLOW_ABILITY_SELECT); break;
                }
            }
            mSearch.mIsSearch = false;
        }
        break;
    case FLOW_JOB: decideJob(); break;
    case FLOW_JOB_CONFIRM: decideJobConfirm(); break;
    case FLOW_CUSTOM_SELECT: decideCustomSelect(); break;
    case FLOW_CUSTOM_JOB: decideCustomJob(); break;
    case FLOW_CUSTOM_SET: decideCustomSet(); break;
    case FLOW_NORMAL_SELECT: decideNormalSelect(); break;
    case FLOW_NORMAL_JOB: decideNormalJob(); break;
    case FLOW_CUSTOM_LVUP: decideCustomLvUp(); break;
    case FLOW_NORMAL_LVUP: decideNormalLvUp(); break;
    case FLOW_ABILITY_SELECT: decideAbilitySelect(); break;
    case FLOW_ABILITY_JOB: decideAbilityJob(); break;
    case FLOW_ABILITY_SET: decideAbilitySet(); break;
    case FLOW_ABILITY_LVUP: decideAbilityLvUp(); break;
    case FLOW_ABILITY_SEARCH: decideAbilitySearch(); break;
    case FLOW_PRESET_SELECT: setFlowId(FLOW_PRESET_CMD); break;
    case FLOW_PRESET_RENAME: decidePresetRename(); break;
    }
}

__attribute__((weak)) void uGUISkill::eventCancel() {
    DDON_STUB("uGUISkill::eventCancel")
    /* stub */
}

__attribute__((weak)) void uGUISkill::eventChangeGroup() {
    DDON_STUB("uGUISkill::eventChangeGroup")
    /* stub */
}

void uGUISkill::eventAdjustCursor() {
    if (static_cast<int>(mFlowId) <= 9) {
        if (mFlowId == 5) {
            setupJobInfo();
            adjustJobCursor(false);
        }
    } else {
        switch (mFlowId - 10u) {
            case 0:
            {
                adjustCustomCursor();
                break;
            }
            case 1:
            {
                adjustCustomCursor();
                break;
            }
            case 5:
            {
                adjustNormalCursor();
                break;
            }
            case 8:
            {
                setupAbilitySetList();
                adjustAbilityCursor();
                break;
            }
            case 9:
            {
                setupAbilitySetList();
                adjustAbilityCursor();
                break;
            }
            case 13:
            {
                adjustSearchCursor();
                break;
            }
            case 16:
            {
                setupPresetList();
                setupPresetSetList();
                if (mpPresetCtrl != nullptr) {
                    mPresetL.mCursor.setCtrlPos(mpPresetCtrl->getCurrentPos(), false);
                } else {
                    mPresetL.mCursor.setCtrlPos(0, false);
                }
                break;
            }
            case 18:
            {
                adjustRenameCursor();
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

void uGUISkill::eventSel00() {
    if (static_cast<int>(mFlowId) <= 19) {
        if (mFlowId == 12) {
            if (mpSetCtrl != nullptr) {
                if (static_cast<unsigned int>(mpSetCtrl->getCurrentPos()) <= 3) {
                    nHuman::CSGroupConvertInfo2CSMsg(mSkillGroup, static_cast<unsigned char>(mpSetCtrl->getCurrentPos() + 1), mSlotNo);
                    mRequestFlag = mRequestFlag | 1024u;
                    requestServer(10u);
                    mList.mIsKeepSelect = true;
                }
            } else {
                nHuman::CSGroupConvertInfo2CSMsg(mSkillGroup, static_cast<u8>(1), mSlotNo);
                mRequestFlag = mRequestFlag | 1024u;
                requestServer(10u);
                mList.mIsKeepSelect = true;
            }
        }
    } else {
        if (mFlowId != 20) {
            if (mFlowId == 21) {
                mRequestFlag = mRequestFlag | 2048u;
                requestServer(18u);
                mList.mIsKeepSelect = true;
            } else {
                if (mFlowId == 27) {
                    mRequestFlag = mRequestFlag | 512u;
                    requestServer(18u);
                }
            }
        } else {
            setFlowId(23u);
        }
    }
}

void uGUISkill::requestSkillData() {
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetCustomSkillParam(mJobId, false));
    if (mPawnId != 0) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetCustomSkill(mPawnId, mJobId, false));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetCustomSkill(mJobId, false));
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(mJobId);
    static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(mJobId);
}

void uGUISkill::requestAbilityData() {
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(1u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(2u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(3u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(4u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(5u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(6u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(7u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(8u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(9u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(10u, false));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetAbilityParam(0u, false));
}

void uGUISkill::requestPawnData() {
    if (mPawnId == 0) {
        return;
    }
    if (mPawnId == mNowReqPawnId) {
        return;
    }
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedCustomSkill(mPawnId, true));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedNormalSkill(mPawnId, true));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedAbility(mPawnId, true));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true));
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnAbilityCost(mPawnId, true));
    mNowReqPawnId = mPawnId;
}

__attribute__((weak)) void uGUISkill::decideAbilitySearch() {
    DDON_STUB("uGUISkill::decideAbilitySearch")
    /* stub */
}

void uGUISkill::setCustomListGrayOut(bool isGrayOut) {
    const u32 select = mList.mListCtrl.getListPos();
    uGUISkill::cListInfo* pInfo;
    for (u32 i = 0; i < mList.mListCtrl.getInfoNum(); i++) {
        pInfo = static_cast<uGUISkill::cListInfo*>(mList.mListCtrl.getInfo(i));
        if (pInfo != nullptr && pInfo->mpItem != nullptr) {
            const bool isFocus = i == select;
            uGUISkill::cListItem* pItem = static_cast<uGUISkill::cListItem*>(pInfo->mpItem);
            const bool isInstGrayOut = isGrayOut && !isFocus;
            cGUIInstNull* pInst = pItem->mpInstNull;
            if (pInst != nullptr) {
                MtVector4 color(isInstGrayOut ? nGUIExt::COLSCL_ITEMICON_GRAYOUT : MtVector4::One);
                pInst->setColorControl(0);
                pInst->setColorScale(color);
            }
            if (isFocus) {
                if (isGrayOut) {
                    pItem->mIcon.setEmpty();
                } else {
                    pItem->mIcon.setImage(pInfo->mIconId);
                    pItem->mIcon.setLevel(pInfo->mLv);
                    pItem->mIcon.setEnable(pInfo->mIsUseEnable);
                    const bool isSet = pInfo->mSlot != 0;
                    pItem->mIcon.setSetIcon(isSet);
                }
            }
        }
    }
}

__attribute__((weak)) void uGUISkill::setupCustomSetList() {
    DDON_STUB("uGUISkill::setupCustomSetList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustNormalCursor() {
    DDON_STUB("uGUISkill::adjustNormalCursor")
    /* stub */
}

void uGUISkill::adjustSearchCursor() {
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSearchJobCtrl != nullptr) {
        mpSearchJobCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSearchCostCtrl != nullptr) {
        mpSearchCostCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSearchLearnCtrl != nullptr) {
        mpSearchLearnCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpSearchKindCtrl != nullptr) {
        mpSearchKindCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    
    mSearch.mButton[0].setFocus(false);
    mSearch.mButton[1].setFocus(false);
    mSearch.mJobAllCheck.mCheckBox.setFocus(false);
    mSearch.mKindAllCheck.mCheckBox.setFocus(false);
    mSearch.mCostOver.setFocus(false);
    mSearch.mCostUnder.setFocus(false);
    for (u32 i = 0; i < stSearch::icon_num; ++i) {
        mSearch.mJobIcon[i].setFocus(false);
    }
    mSearch.mLearnCheck.mCheckBox.setFocus(false);
    mSearch.mNotLearnCheck.mCheckBox.setFocus(false);
    for (u32 i = 0; i < stSearch::kind_num; ++i) {
        mSearch.mKindCheck[i].mCheckBox.setFocus(false);
    }
    mSearch.mGuide.clearGuide();
    
    const u32 pos_y = mpSearchCtrl != nullptr ? mpSearchCtrl->getCurrentPos() : 0;
    switch (pos_y) {
    case SEARCH_JOB_ALL:
        mSearch.mJobAllCheck.mCheckBox.setFocus(true);
        break;
    case SEARCH_JOB: {
        if (mpSearchJobCtrl != nullptr) {
            mpSearchJobCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 select = mpSearchJobCtrl != nullptr ? mpSearchJobCtrl->getCurrentPos() : 0;
        if (select < stSearch::icon_num) {
            mSearch.mJobIcon[select].setFocus(true);
        }
        break;
    }
    case SEARCH_COST_OVER:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpSearchCostCtrl != nullptr) {
            mpSearchCostCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mSearch.mCostOver.setFocus(true);
        mSearch.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM);
        break;
    case SEARCH_COST_UNDER:
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if (mpSearchCostCtrl != nullptr) {
            mpSearchCostCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mSearch.mCostUnder.setFocus(true);
        mSearch.mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_INPUT_NUM);
        break;
    case SEARCH_LEARN:
        if (mpSearchLearnCtrl != nullptr) {
            mpSearchLearnCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        if ((mpSearchLearnCtrl != nullptr ? mpSearchLearnCtrl->getCurrentPos() : 0) == 0) {
            mSearch.mLearnCheck.mCheckBox.setFocus(true);
        } else {
            mSearch.mNotLearnCheck.mCheckBox.setFocus(true);
        }
        break;
    case SEARCH_KIND_ALL:
        mSearch.mKindAllCheck.mCheckBox.setFocus(true);
        break;
    case SEARCH_KIND_00:
    case SEARCH_KIND_01:
    case SEARCH_KIND_02:
    case SEARCH_KIND_03:
    case SEARCH_KIND_04:
    case SEARCH_KIND_05: {
        if (mpSearchKindCtrl != nullptr) {
            mpSearchKindCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 select = (pos_y - SEARCH_KIND_00) * 2 + (mpSearchKindCtrl != nullptr ? mpSearchKindCtrl->getCurrentPos() : 0);
        if (select < stSearch::kind_num) {
            mSearch.mKindCheck[select].mCheckBox.setFocus(true);
        }
        break;
    }
    case SEARCH_BUTTON: {
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        const u32 button = mpDialogCtrl != nullptr ? mpDialogCtrl->getCurrentPos() : 0;
        mSearch.mButton[button].setFocus(true);
        break;
    }
    default:
        break;
    }
}

void uGUISkill::setupPresetList() {
    setInstanceVisible(mPresetL.mpInstNull, true);
    const CPresetAbilityParam* pParam;
    for (u32 i = 0; i < 10; i++) {
        stListMsg& item = mPresetL.mList[i];
        const u32 preset_no = i + 1;
        setInstanceVisible(item.mpInstAnim, true);
        mTempStr.format("%d", preset_no);
        setObjectMessage(item.mpObjMsgPreset, mTempStr.ptr(), 0, false);
        pParam = getPresetParam(preset_no);
        if (pParam != nullptr) {
            if (pParam->m_wstrPresetName.length() != 0) {
                setObjectMessage(item.mpObjMsgName, pParam->m_wstrPresetName, 0, false);
            } else {
                mTempStr.format("%s%d", getMsg(50), preset_no);
                setObjectMessage(item.mpObjMsgName, mTempStr.ptr(), 0, false);
            }
        } else {
            setObjectMessage(item.mpObjMsgName, getMsg(51), 0, false);
        }
    }
}

void uGUISkill::setupPresetSetList() {
    setInstanceVisible(mPresetR.mpInstNull, true);
    
    const CPresetAbilityParam* pParam = nullptr;
    const CDataSetAcquirementParam* pPresetParam = nullptr;
    const u32 select = (mpPresetCtrl != nullptr) ? mpPresetCtrl->getCurrentPos() : 0;
    
    u32 cost_count = 0;
    const u32 preset_no = select + 1;
    
    pParam = getPresetParam(preset_no);
    if (pParam != nullptr) {
        const SetAcquirementParamVec& ability_list = pParam->m_AbilityList;
    
        for (u32 i = 0; i < stPresetRight::list_num; i++) {
            stSetItem& item = mPresetR.mList[i];
    
            pPresetParam = (i < ability_list.length()) ? ability_list[i] : nullptr;
            const u32 id = (pPresetParam != nullptr) ? pPresetParam->m_unAcquirementNo : 0;
    
            const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityParam(id);
    
            const bool isVisible = info.isEnable();
    
            setInstanceExecuteTree(item.mpInstNull, isVisible);
            setInstanceVisibleTree(item.mpInstNull, isVisible);
    
            if (isVisible) {
                const cGUIExtNetMgr::BasicAbilityInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityParam(id);
                item.mIcon.setImage(info.mIconId);
    
                setObjectMessage(item.mMsg.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(id), 0, false);
    
                mTempStr.format("%d", info.mCost);
                setObjectMessage(item.mMsg.mpObjMsgCostVal, mTempStr.ptr(), 0, false);
    
                setObjectMessage(item.mMsg.mpObjMsgLvVal, "", 0, false);
                setObjectMessage(item.mMsg.mpObjMsgLv, "", 0, false);
    
                cost_count += info.mCost;
            }
        }
    
        if (pParam->m_wstrPresetName.length() != 0) {
            setObjectMessage(mPresetR.mSub.mpObjMsgPresetTitle, pParam->m_wstrPresetName.ptr(), 0, false);
        } else {
            mTempStr.format("%s%d", getMsg(50), preset_no);
            setObjectMessage(mPresetR.mSub.mpObjMsgPresetTitle, mTempStr.ptr(), 0, false);
        }
    
        setObjectMessage(mPresetR.mSub.mpObjMsgCost, getMenuCmnMsg(10), 0, false);
        mTempStr.format("%d", cost_count);
        setObjectMessage(mPresetR.mSub.mpObjMsgCostMax, mTempStr.ptr(), 0, false);
    } else {
        setInstanceVisible(mPresetR.mpInstNull, false);
        for (u32 i = 0; i < stPresetRight::list_num; i++) {
            setInstanceVisibleTree(mPresetR.mList[i].mpInstNull, false);
        }
    }
}

void uGUISkill::adjustRenameCursor() {
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpNameEditCtrl == nullptr || mpNameEditCtrl->getCurrentPos() == 0) {
        mNameEdit.mTextBox.setFocus(true);
        mNameEdit.mButton[BUTTON_YES].setFocus(false);
        mNameEdit.mButton[BUTTON_NO].setFocus(false);
    } else {
        if (mpDialogCtrl != nullptr) {
            mpDialogCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mNameEdit.mTextBox.setFocus(false);
        const bool isYes = mpDialogCtrl == nullptr || mpDialogCtrl->getCurrentPos() == BUTTON_YES;
        mNameEdit.mButton[BUTTON_YES].setFocus(isYes);
        mNameEdit.mButton[BUTTON_NO].setFocus(!isYes);
    }
}

void uGUISkill::adjustCursorInit() {
    mList.mListCtrl.setAutoDispPointer(false);
    mPullDown.mPullDown.setFocus(false);
    for (u32 i = 0; i < stList::list_num; i++) {
        mList.mList[i].mIcon.setFocus(false);
        cGUIUtility::setVisible(mList.mList[i].mButton.mpObjTexFocus, false);
    }
    for (u32 i = 0; i < stSet::custom_num; i++) {
        cGUIUtility::setCurrentFrame(mSet.mCustom[i].mMsg.mpObjCARBase, 0.0f);
    }
    for (u32 i = 0; i < stSet::ability_num; i++) {
        mSet.mAbility[i].mIcon.setFocus(false);
    }
    mPointerPos = MtVector2::Zero;
    hideCustomInfo();
}

void uGUISkill::setupCustomInfo(const uGUISkill::cListInfo* pInfo) {
    const bool isDraw = pInfo != nullptr && (pInfo->mId != 0 || pInfo->mIndex != 0);
    if (isDraw) {
        if (mpGUIPopSkillInfo != nullptr) {
            const bool isPlayer = mPawnId == 0;
            switch (pInfo->mItemType) {
            case TYPE_NORMAL:
                mpGUIPopSkillInfo->setupInfo(uGUIPopSkillInfo::TYPE_NORMAL, pInfo->mJobId, pInfo->mIndex, pInfo->mLv, isPlayer, pInfo->mLvUpJobLv, getJobLevel(pInfo->mJobId), pInfo->mLvUpPoint, getJobPoint(pInfo->mJobId));
                break;
            case TYPE_CUSTOM:
                mpGUIPopSkillInfo->setupInfo(uGUIPopSkillInfo::TYPE_CUSTOM, pInfo->mJobId, pInfo->mId, pInfo->mLv, isPlayer, pInfo->mLvUpJobLv, getJobLevel(pInfo->mJobId), pInfo->mLvUpPoint, getJobPoint(pInfo->mJobId));
                break;
            case TYPE_ABILITY:
                mpGUIPopSkillInfo->setupInfo(uGUIPopSkillInfo::TYPE_ABILITY, pInfo->mJobId, pInfo->mId, pInfo->mLv, isPlayer, pInfo->mLvUpJobLv, getJobLevel(pInfo->mJobId), pInfo->mLvUpPoint, getJobPoint(pInfo->mJobId));
                break;
            }
            mpDrawSkillInfo = pInfo;
        }
    } else if (mpSelectSkillInfo == pInfo) {
        mpSelectSkillInfo = nullptr;
    }
}

u32 uGUISkill::evCtrlMouseDrag(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    switch (mFlowId) {
    case FLOW_ABILITY_SELECT:
    case FLOW_CUSTOM_SELECT:
        if (msg != nullptr && msg->click_vol == 0) {
            if (mpPullDownCtrl != nullptr) {
                mpPullDownCtrl->setCurrentPos(1, false);
            }
            if (mpListLRCtrl != nullptr) {
                mpListLRCtrl->setCurrentPos(msg->click_vol, false);
            }
            mList.mListCtrl.setListPos(msg->mouse_hit_id, false);
            eventAdjustCursor();
            return evCtrlDecide(msg);
        }
        break;
    }
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

void uGUISkill::updateExit() {
    end();
}

void uGUISkill::updateServerWait() {
    switch (mRequestFlagNow) {
    case REQ_FLAG_GUIEXT:
        if (static_cast<sGUIExt*>(sGUI::getInstance())->isCompleteMaintenanceRequest()) {
            requestNext();
        }
        break;
    case REQ_FLAG_JOB_CHANGE:
        if (!(static_cast<sGUIExt*>(sGUI::getInstance())->mItemCBF & sGUIExt::ITEMCBF_JOB) &&
            sQuestManagerExt::getInstance()->isEmptyRequestQueue()) {
            const u8 old_job_id = mJobId;
            const u8 job_id = cContextInterface::getJob(getContext());
            if (job_id != 0 && job_id != 0xff && job_id != old_job_id) {
                mJobId = job_id;
                static_cast<sGUIExt*>(sGUI::getInstance())->loadCustomSkillData(mJobId);
                createLvUp(TYPE_JOB, mJobId, 0, 0, 0);
                static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 1, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
                setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetJobChangeList(true));
                if (mPawnId == 0) {
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedCustomSkill(true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedNormalSkill(true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedAbility(true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetCustomSkill(mJobId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetAbility(true));
                } else {
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedCustomSkill(mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedNormalSkill(mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedAbility(mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetCustomSkill(mPawnId, mJobId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true));
                }
                mList.mListCtrl.setupAllItem();
            }
            requestNext();
        }
        break;
    }
}

void uGUISkill::updatePresetRenameExec() {
    if (!mNameEdit.mTextBox.isEndKeyboard()) {
        return;
    }
    if ((&mPresetName.mStr[0]) != mNameEdit.mTextBox.mMsg.ptr()) {
        if (strcmp(&mPresetName.mStr[0], mNameEdit.mTextBox.mMsg.ptr()) != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
            MtString::STRING* t0 = mNameEdit.mTextBox.mMsg.value;
            if ((&mPresetName.mStr[0]) != mNameEdit.mTextBox.mMsg.ptr()) {
                size_t t1 = strlen(mNameEdit.mTextBox.mMsg.ptr());
                mPresetName.mLength = (static_cast<int>(t1) <= 63) ? static_cast<unsigned int>(t1) : 63u;
                if (((static_cast<int>(t1) <= 63) ? static_cast<unsigned int>(t1) : 63u) != 0) {
                    memcpy(static_cast<void*>(&mPresetName.mStr[0]), static_cast<const void*>(mNameEdit.mTextBox.mMsg.ptr()), (static_cast<int>(t1) <= 63) ? static_cast<unsigned int>(t1) : 63u);
                    mPresetName.mStr[(static_cast<int>(t1) <= 63) ? static_cast<unsigned int>(t1) : 63u] = '\0';
                } else {
                    mPresetName.mStr[0] = '\0';
                }
                setFlowId(28u);
            } else {
                setFlowId(28u);
            }
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
            setFlowId(28u);
        }
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
        setFlowId(28u);
    }
}

void uGUISkill::updateCustomInfo() {
    const cListInfo* pInfo = nullptr;
    
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        pInfo = getListInfo(pCtrl->getMouseOverPos());
    }
    
    if (mpSetCtrl != nullptr && mpSetCtrl->isMouseOver()) {
        const s32 pos = mpSetCtrl->getMouseOverPos();
        switch (mFlowId) {
        case FLOW_CUSTOM_SELECT:
        case FLOW_CUSTOM_SET:
            if (pos >= 0 && pos < 4) {
                pInfo = mSet.mCustom[pos].mpInfo;
            }
            break;
        case FLOW_ABILITY_SELECT:
        case FLOW_ABILITY_SET:
            if (pos >= 0 && static_cast<u32>(pos) < mSetList.length()) {
                pInfo = mSetList[pos];
            }
            break;
        }
    }
    
    if (pInfo != nullptr && (pInfo->mId != 0 || pInfo->mIndex != 0)) {
        setupCustomInfo(pInfo);
    } else {
        if (mpSelectSkillInfo != nullptr) {
            if (mpDrawSkillInfo != mpSelectSkillInfo) {
                setupCustomInfo(mpSelectSkillInfo);
            }
        } else {
            hideCustomInfo();
        }
    }
    
    if (mpGUIPopSkillInfo != nullptr) {
        const MtVector2 null_pos = getInstanceScreenPos(mpInstNullDetail, MtVector3::Zero);
        const MtVector3 pos = MtVector3(null_pos.x, null_pos.y, 0.0f) + mPos;
        mpGUIPopSkillInfo->setPos(pos);
    }
}

__attribute__((weak)) void uGUISkill::setupTopMenu() {
    DDON_STUB("uGUISkill::setupTopMenu")
    /* stub */
}

void uGUISkill::setupJob() {
    for (u32 i = 0; i < 3; i++) {
        cGUIUtility::setVisible(mList.mHeader[i].mpInstNull, false);
    }
    setObjectMessage(mTop.mpObjMsgTitle, getMenuCmnMsg(15), 0, false);
    setObjectMessage(mTop.mpObjMsgSubTitle, getMsg(2), 0, false);
    setMessageHorizontalInterval(mTop.mpObjMsgTitle, mTop.mpObjMsgSubTitle, 8.0f, true);
    {
        MtString name;
        cGUIUtility::makeCharName(name, getContext(), nGUIExt::NAME_TYPE_FULL_FULL);
        setObjectMessage(mTop.mProf.mpObjMsgName, name.ptr(), 0, false);
        setSequenceId(mTop.mProf.mpInstAnim, 1000001, true);
        const f32 frame = mPawnId != 0 ? 1.0f : 0.0f;
        cGUIUtility::setCurrentFrame(mTop.mProf.mpObjTexEmblem, frame, true);
        setObjectMessage(mTop.mHeader.mpObjMsg00, "", 0, false);
    }
    mList.mListCtrl.clearInfo();
    clearList();
    {
        u32 index = 0;
        u32 total_level = 0;
        JobChangeInfoVec list;
        static_cast<sGUIExt*>(sGUI::getInstance())->getMargeJobChangeList(mPawnId, list);
        for (s32 i = 0; i < cGUIUtility::GetValidJobNum(); i++) {
            const CJobChangeInfo* const pJobChangeInfo = cGUIUtility::GetJobChangeInfo(list, i);
            if (pJobChangeInfo == nullptr) {
                continue;
            }
            cListInfo* const pInfo = new (16u) cListInfo();
            pInfo->mTopPos = mVar.param_spacing_job * mList.mListCtrl.length();
            pInfo->mBottomPos = pInfo->mTopPos + mVar.param_spacing_job;
            pInfo->mItemType = 0;
            pInfo->mJobId = pJobChangeInfo->m_ucJobID;
            pInfo->mIsPPMode = (mPPModeBit & (1 << pInfo->mJobId)) != 0;
            if (isReleasedJob(pInfo->mJobId)) {
                const nJobParam::cJobInfo* pJobInfo = getJobInfo(pInfo->mJobId);
                if (pJobInfo != nullptr) {
                    pInfo->mIsPPRelease = isPPRelease(pJobInfo->getLv());
                    total_level += pJobInfo->getLv();
                }
            }
            if (pJobChangeInfo->m_ucJobID == mJobId) {
                index = i;
            }
            mList.mListCtrl.addInfo(pInfo);
        }
        mList.mCursor.setPosInit(cGUIUtility::getPos(mList.mCursor.getInstance()));
        initList(index);
        setMsgAnalyzerWork(0, total_level);
        setObjectMessage(mTop.mpObjMsgTotalJobLv, getMsg(60), 0, false);
    }
    setInstanceVisible(mTop.mpInstAnimLoad, false);
}

void uGUISkill::setupJobConfirm() {
    setupDialog(getMsg(22), static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(getChangeJobId()), nullptr, getCmnMsg(1), getCmnMsg(2), true);
}

void uGUISkill::setupJobChangeNoticeWait() {
    const u32 com_id = mPawnId == 0 ? cNetGameServer::COM_CHANGE_JOB : cNetGameServer::COM_CHANGE_PAWN_JOB;
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(com_id) == sNetworkExt::NET_STAT_SUCCESS) {
        const cContextInstHm* pContext = getContext();
        if (pContext != nullptr) {
            const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
            if (pPlInfo != nullptr) {
                const u32 ability_top = nAbility::ABILITY_SLOT_01;
                nAbility::ABILITY_ID dummy_id = nAbility::ABILITY_ID_NONE;
                s32 dummy_lv = 0;
                for (u32 i = 0; i < nAbility::ABILITY_SLOT_NUM; i++) {
                    const nAbility::ABILITY_SLOT slot = static_cast<nAbility::ABILITY_SLOT>(ability_top + i);
                    if (pPlInfo->getAbility(slot, dummy_id, dummy_lv)) {
                        setFlowId(FLOW_JOB);
                        break;
                    }
                }
                return;
            }
        }
    }
    setFlowId(FLOW_JOB);
}

void uGUISkill::setupJobAbilityNotice() {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = ENDTYPE_KILL;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    
    mpGUISystemMsg = new (16u) uGUISystemMsg(uGUISystemMsg::ERRTYPE_NONE, 0u, false);
    mpGUISystemMsg->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 61u), -1);
    
    sUnit* t1 = sUnit::getInstance();
    MOVE_LINE t2 = static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine()));
    t1->addBottom(t2, mpGUISystemMsg, getUnitGroup());
    
    uGUISystemMsg* t3 = mpGUISystemMsg;
    t3->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUISkill::setupCustomSkill() {
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(TAB_CUSTOM, false);
    }
    setObjectMessage(mTop.mHeader.mpObjMsg00, getMsg(31), 0, false);
    setObjectMessage(mSet.mSub.mpObjMsgTitle, getMsg(12), 0, false);
    mTempStr.format("%d", getJobPoint(mJobId));
    setObjectMessage(mTop.mpObjMsgJpVal, mTempStr.ptr(), 0, false);
    setObjectMessage(mTop.mpObjMsgJp, getCmnMsg(15), 0, false);
    mList.mCursor.setVisible(false);
    for (u32 i = 0; i < 3; i++) {
        cGUIUtility::setVisible(mList.mHeader[i].mpInstNull, false);
    }
}

void uGUISkill::setupMainWindow() {
    mTop.mTab.setTabMessage(0, getMsg(7));
    mTop.mTab.setTabMessage(1, getMsg(6));
    mTop.mTab.setTabMessage(2, getMsg(8));
    setObjectMessage(mTop.mpObjMsgTitle, getMsg(37), 0, false);
    setObjectMessage(mTop.mpObjMsgSubTitle, getMsg(5), 0, false);
    MtString name;
    cGUIUtility::makeCharName(name, getContext(), nGUIExt::NAME_TYPE_FULL_FULL);
    setObjectMessage(mTop.mProf.mpObjMsgName, name.ptr(), 0, false);
    const f32 frame = mPawnId != 0 ? 1.0f : 0.0f;
    cGUIUtility::setCurrentFrame(mTop.mProf.mpObjTexEmblem, frame, true);
}

__attribute__((weak)) void uGUISkill::setupPullDown() {
    DDON_STUB("uGUISkill::setupPullDown")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createCustomSkillList() {
    DDON_STUB("uGUISkill::createCustomSkillList")
    /* stub */
}

void uGUISkill::setupCustomDialog() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        const cListInfo* pInfo = static_cast<const cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            mTempStr.format("%d", pInfo->mLvUpPoint);
            if (pInfo->mLv != 0) {
                MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 24u);
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                setupDialog(t0, &mTempStr.mStr[0], static_cast<MT_CTSTR>(nullptr), t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), true);
            } else {
                MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 23u);
                MT_CTSTR t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u);
                setupDialog(t0, &mTempStr.mStr[0], static_cast<MT_CTSTR>(nullptr), t1, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), true);
            }
        }
    }
}

void uGUISkill::setupNormalSkill() {
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(TAB_NORMAL, false);
    }
    setObjectMessage(mTop.mHeader.mpObjMsg00, getMsg(30), 0, false);
    mTempStr.format("%d", getJobPoint(mJobId));
    setObjectMessage(mTop.mpObjMsgJpVal, mTempStr.ptr(), 0, false);
    setObjectMessage(mTop.mpObjMsgJp, getCmnMsg(15), 0, false);
}

__attribute__((weak)) void uGUISkill::createNormalSkillList() {
    DDON_STUB("uGUISkill::createNormalSkillList")
    /* stub */
}

void uGUISkill::setupNormalDialog() {
    const cListInfo* pInfo = getNormalListInfo();
    if (pInfo != nullptr) {
        mTempStr.format("%d", pInfo->mLvUpPoint);
        const u32 msg_index = pInfo->mLv == 0 ? 23 : 24;
        setupDialog(getMsg(msg_index), mTempStr.ptr(), nullptr, getCmnMsg(1), getCmnMsg(2), true);
    }
}

void uGUISkill::setupAbility() {
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->setCurrentPos(TAB_ABILITY, false);
    }
    setObjectMessage(mTop.mHeader.mpObjMsg00, getMsg(32), 0, false);
    setObjectMessage(mSet.mSub.mpObjMsgTitle, getMsg(13), 0, false);
    mTempStr.format("%d", getJobPoint(mJobId));
    setObjectMessage(mTop.mpObjMsgJpVal, mTempStr.ptr(), 0, false);
    setObjectMessage(mTop.mpObjMsgJp, getCmnMsg(15), 0, false);
    mList.mCursor.setVisible(false);
    for (u32 i = 0; i < 3; i++) {
        cGUIUtility::setVisible(mList.mHeader[i].mpInstNull, false);
    }
}

__attribute__((weak)) void uGUISkill::createAbilityList() {
    DDON_STUB("uGUISkill::createAbilityList")
    /* stub */
}

void uGUISkill::createAbilitySetList() {
    mSetList.deleteAll(true);
    const u32 ability_set_max = 10;
    cListInfo* pInfo = nullptr;
    mCostNow = 0;
    const SetAcquirementParamVec& list = (mPawnId != 0)
        ? static_cast<sGUIExt*>(sGUI::getInstance())->getPawnSetAbility()
        : static_cast<sGUIExt*>(sGUI::getInstance())->getSetAbility();
    for (u32 i = 0; i < list.length(); i++) {
        CDataSetAcquirementParam* pParam = list[i];
        if (pParam != nullptr && pParam->m_ucSlotNo != 0) {
            cListInfo* pInfo = createAbilityListInfo(pParam->m_unAcquirementNo);
            if (pInfo != nullptr) {
                mCostNow += pInfo->mCost;
                mSetList.add(pInfo);
                if (mSetList.length() == ability_set_max) {
                    break;
                }
            }
        }
    }
    mBlankSlot = 0;
    if (mSetList.length() < ability_set_max) {
        mBlankSlot = 1;
        if (mSetList.length() > 0) {
            struct stSort {
                static bool sort(const cListInfo* pA, const cListInfo* pB, u32) {
                    return pA->mSlot > pB->mSlot;
                }
            };
            mSetList.sort(stSort::sort, 0);
        }
        for (u32 i = 0; i < mSetList.length(); i++) {
            pInfo = mSetList[i];
            if (pInfo != nullptr && pInfo->mSlot != mBlankSlot) {
                break;
            }
            mBlankSlot++;
        }
        pInfo = new (16u) cListInfo();
        pInfo->mSlot = mBlankSlot;
        mSetList.add(pInfo);
    }
    const u32 list_num = mSetList.length();
    if (mpSetCtrl != nullptr) {
        mpSetCtrl->clearMouseTouchList();
        if (list_num > 0) {
            const u32 current_old = mpSetCtrl->getCurrentPos();
            mpSetCtrl->resetItemNum(list_num, 2, nullptr, 0, 0);
            if (mList.mIsKeepSelect) {
                const u32 pos = (current_old < list_num) ? current_old : (list_num - 1);
                mpSetCtrl->setCurrentPos(pos, false);
            }
            for (u32 i = 0; i < list_num; i++) {
                mSet.mAbility[i].mIcon.addMouseTouchListDefault(mpSetCtrl, i, i);
            }
        }
    }
    mSet.mScrollBar.setVisible(false);
}

void uGUISkill::setupAbilityDialog() {
    const cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        mTempStr.format("%d", pInfo->mLvUpPoint);
        const u32 msg_index = pInfo->mLv == 0 ? 66 : 67;
        const u8 job_id = mJobId != 0 ? mJobId : cContextInterface::getJob(getContext());
        setupDialog(getMsg(msg_index), static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), mTempStr.ptr(), getCmnMsg(1), getCmnMsg(2), true);
    }
}

void uGUISkill::setupAbilityCmd() {
    uGUIPopCmd01* t0 = createPopCmd01(false);
    if ((mpGUIPopCmd = t0) == nullptr) {
        return;
    }
    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 7u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUISkill::callbackPopSel00), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
    uGUIPopCmd01* t1 = mpGUIPopCmd;
    t1->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 15u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUISkill::callbackPopSel01), static_cast<MtObject*>(this), uGUIPopBase::MODE_DEFAULT, -1);
    if (!mMouse.mIsDecide) {
        return;
    }
    f32 t2 = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mPos.y;
    f32 t3 = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mPos.z;
    mpGUIPopCmd->mPosReserve.x = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.mPos.x;
    mpGUIPopCmd->mPosReserve.y = t2;
    mpGUIPopCmd->mPosReserve.z = t3;
    mpGUIPopCmd->mPosReserve.pad_ = 0.0f;
}

void uGUISkill::setupAbilitySearch() {
    setObjectMessage(mSearch.mpObjMsgTitle, getMsg(14), 0, false);
    setObjectMessageAdjustSize(mSearch.mJobAllCheck.mpObjMsg, getMsg(42), 0, false);
    setObjectMessageAdjustSize(mSearch.mKindAllCheck.mpObjMsg, getMsg(42), 0, false);
    setObjectMessageAdjustSize(mSearch.mLearnCheck.mpObjMsg, getMsg(68), 0, false);
    setObjectMessageAdjustSize(mSearch.mNotLearnCheck.mpObjMsg, getMsg(69), 0, false);
    setObjectMessage(mSearch.mHeader.mpObjMsg02, getMsg(56), 0, false);
    setObjectMessage(mSearch.mHeader.mpObjMsg01, getMsg(57), 0, false);
    setObjectMessage(mSearch.mHeader.mpObjMsg03, getMsg(70), 0, false);
    setObjectMessage(mSearch.mpObjMsgOver, getMsg(71), 0, false);
    setObjectMessage(mSearch.mpObjMsgUnder, getMsg(72), 0, false);
    mSearch.mButton[0].setMessage(getCmnMsg(7));
    mSearch.mButton[1].setMessage(getCmnMsg(4));
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->clearMouseTouchList();
        mSearch.mButton[0].addMouseTouchList(mpDialogCtrl, 0, -1, true);
        mSearch.mButton[1].addMouseTouchList(mpDialogCtrl, 1, -1, true);
    }
    const u32 job_num = mJobList.length() - 1;
    if (mpSearchCtrl != nullptr) {
        mpSearchCtrl->resetItemNum(13, nullptr, 0);
    }
    if (mpSearchJobCtrl != nullptr) {
        mpSearchJobCtrl->resetItemNum(job_num, nullptr, 0);
    }
    if (mpSearchLearnCtrl != nullptr) {
        mpSearchLearnCtrl->resetItemNum(2, nullptr, 0);
    }
    if (mpSearchKindCtrl != nullptr) {
        mpSearchKindCtrl->resetItemNum(2, nullptr, 0);
    }
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->setCurrentPos(0, false);
    }
    bool isAllSelect = true;
    bool isNothingSelect = true;
    for (u32 i = 0; i < stSearch::icon_num; i++) {
        uGUIBase::cReferenceUIIconButton& icon = mSearch.mJobIcon[i];
        const bool isVisible = i < job_num;
        icon.setVisible(isVisible);
        if (isVisible) {
            icon.setJobId(mJobList[i]->mId);
            icon.setFocus(false);
            const bool isSelect = (mSearch.mJobBit & (1 << mJobList[i]->mId)) != 0;
            icon.setSelected(isSelect);
            if (isSelect) {
                isNothingSelect = false;
            } else {
                isAllSelect = false;
            }
        }
    }
    mSearch.mJobAllCheck.mCheckBox.setCheck(isAllSelect);
    mSearch.mIsAllJob = isAllSelect || isNothingSelect;
    mSearch.mCostOver.setNum(mSearch.mCostOverVal);
    mSearch.mCostUnder.setNum(mSearch.mCostUnderVal);
    mSearch.mLearnCheck.mCheckBox.setCheck(mSearch.mIsLearn);
    mSearch.mNotLearnCheck.mCheckBox.setCheck(mSearch.mIsNotLearn);
    bool isAllCheck = true;
    bool isNothingCheck = true;
    for (u32 i = 0; i < stSearch::kind_num; i++) {
        const bool isCheck = (mSearch.mKindBit & (1 << i)) != 0;
        mSearch.mKindCheck[i].mCheckBox.setCheck(isCheck);
        if (isCheck) {
            isNothingCheck = false;
        } else {
            isAllCheck = false;
        }
    }
    mSearch.mKindAllCheck.mCheckBox.setCheck(isAllCheck);
    mSearch.mIsAllKind = isAllCheck || isNothingCheck;
    if (mpGMDAbilityCategory != nullptr) {
        const u32 msg_num = mpGMDAbilityCategory->getMessageNum();
        for (u32 i = 0; i < stSearch::kind_num; i++) {
            if (i < msg_num) {
                setObjectMessageAdjustSize(mSearch.mKindCheck[i].mpObjMsg, mpGMDAbilityCategory->getMessage(i), 0, false);
            }
        }
    }
}

void uGUISkill::setupPreset() {
    mPresetL.mPresetNum = 10;
    if (mpPresetCtrl != nullptr) {
        mpPresetCtrl->resetItemNum(10, static_cast<const u32*>(nullptr), 0);
        mpPresetCtrl->mVisibleSize = 10;
        cGUIObjMessage* t0 = mPresetL.mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 43u), 0u, false);
        mPresetL.mCursor.mPosTarget = mPresetL.mCursor.mPosInit;
        if (mPresetL.mCursor.mpInstance != nullptr) {
            mPresetL.mCursor.mpInstance->setPosition(mPresetL.mCursor.mPosInit);
        }
        mPresetL.mCursor.mFrmMove = 0.0f;
        (&mPresetL.mCursor)->setPosPointerReqAuto(true);
    } else {
        cGUIObjMessage* t0 = mPresetL.mpObjMsgTitle;
        setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 43u), 0u, false);
        mPresetL.mCursor.mPosTarget = mPresetL.mCursor.mPosInit;
        if (mPresetL.mCursor.mpInstance != nullptr) {
            mPresetL.mCursor.mpInstance->setPosition(mPresetL.mCursor.mPosInit);
        }
        mPresetL.mCursor.mFrmMove = 0.0f;
        (&mPresetL.mCursor)->setPosPointerReqAuto(true);
    }
    mPresetL.mScrollBar.setSize(static_cast<float>(mPresetL.mPresetNum * mVar.param_spacing_preset), static_cast<float>(mPresetL.mPresetNum * mVar.param_spacing_preset), static_cast<float>(mPresetL.mPresetNum * mVar.param_spacing_preset), true);
}

void uGUISkill::setupPresetCmd() {
    setInstanceVisible(mPresetL.mpInstNull, true);
    
    mPresetNo = mpPresetCtrl != nullptr ? mpPresetCtrl->getCurrentPos() + 1 : 1;
    const CPresetAbilityParam* pParam = getPresetParam(mPresetNo);
    
    const bool isVisibleAbilityList = pParam != nullptr;
    setInstanceVisible(mPresetR.mpInstNull, isVisibleAbilityList);
    
    mpGUIPopCmd = createPopCmd01(false);
    if (mpGUIPopCmd != nullptr) {
        uGUIPopBase::MODE mode = pParam != nullptr ? uGUIPopBase::MODE_DEFAULT : uGUIPopBase::MODE_DISABLE;
    
        mpGUIPopCmd->addItem(this, getMsg(16), &uGUISkill::callbackPopSel00, this, mode, -1);
        mpGUIPopCmd->addItem(this, getMsg(17), &uGUISkill::callbackPopSel01, this, uGUIPopBase::MODE_DEFAULT, -1);
        mpGUIPopCmd->addItem(this, getMsg(18), &uGUISkill::callbackPopSel02, this, mode, -1);
    }
    
    if (pParam != nullptr && pParam->m_wstrPresetName.length() > 0) {
        mPresetName = pParam->m_wstrPresetName;
    } else {
        mPresetName.format("%s%d", getMsg(50), mPresetNo);
    }
}

void uGUISkill::setupPresetRename() {
    cGUIObjMessage* t0 = mNameEdit.mpObjMsgTitle;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 18u), 0u, false);
    mNameEdit.mTextBox.setMessage(&mPresetName.mStr[0]);
    mNameEdit.mButton[0].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3u));
    mNameEdit.mButton[1].setMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u));
    if (mpDialogCtrl != nullptr) {
        mpDialogCtrl->clearMouseTouchList();
        mNameEdit.mButton[0].addMouseTouchList(static_cast<cControl*>(mpDialogCtrl), 0, -1, true);
        mNameEdit.mButton[1].addMouseTouchList(static_cast<cControl*>(mpDialogCtrl), 1, -1, true);
    }
    if (mpNameEditCtrl != nullptr) {
        mpNameEditCtrl->setCurrentPos(0, false);
    }
    if (mpDialogCtrl == nullptr) {
        return;
    }
    mpDialogCtrl->setCurrentPos(0, false);
}

void uGUISkill::clearList() {
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[0]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[1]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[2]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[3]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[4]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[5]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[6]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[7]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[8]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[9]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[10]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[11]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[12]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[13]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[14]));
    hideListItem(static_cast<cScrollListItemBase*>(&mList.mList[15]));
}

void uGUISkill::initList(s32 list_pos) {
    u32 j0;
    if (mList.mListCtrl.mpOwner != nullptr) {
        u32 t0 = mList.mListCtrl.mpOwner->getBasePointerPriority();
        j0 = t0;
    } else {
        j0 = 10;
    }
    mList.mListCtrl.mIsAutoDispPointer = false;
    mList.mListCtrl.mPointerPrio = j0;
    if (mList.mIsKeepSelect) {
        const s32 old_pos = mList.mListCtrl.getListPos();
        f32 t1 = mList.mListCtrl.mPosCtrl.getPos();
        setupScrollList(old_pos);
        mList.mListCtrl.setListPos(static_cast<u32>(old_pos), true);
        mList.mListCtrl.setSliderPos(t1, true);
        mList.mListCtrl.updateListItem();
    } else {
        setupScrollList(list_pos);
    }
    if (mList.mListCtrl.mInfoArray.mLength == 0) {
        return;
    }
    if (mpPullDownCtrl == nullptr) {
        return;
    }
    mpPullDownCtrl->setCurrentPos(1, false);
}

void uGUISkill::setupDialog(MT_CTSTR msg_notice, MT_CTSTR analyze0, MT_CTSTR analyze1, MT_CTSTR msg_ok, MT_CTSTR msg_cancel, bool isDefOk) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->exitGUI();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    mpGUISystemMsg = new (16u) uGUISystemMsg(uGUISystemMsg::ERRTYPE_NONE, 0, false);
    mpGUISystemMsg->setMode(uGUISystemMsg::MODE_YON);
    u32 analyze_index = 0;
    mpGUISystemMsg->setMsgAnalyzerAutoClear(false);
    if (analyze0 != nullptr) {
        mpGUISystemMsg->setMsgAnalyzerWork(analyze_index++, analyze0);
    }
    if (analyze1 != nullptr) {
        mpGUISystemMsg->setMsgAnalyzerWork(analyze_index++, analyze1);
    }
    mpGUISystemMsg->setText(msg_notice, -1);
    mpGUISystemMsg->addChoiceInfo(msg_ok, 0, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->addChoiceInfo(msg_cancel, 0, nHuman::JOB_ID_NONE, -1, true);
    mpGUISystemMsg->setDefaultChoicePos(isDefOk ? 0 : 1, -1);
    mpGUISystemMsg->setCancelChoicePos(1, -1);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
    mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

__attribute__((weak)) void uGUISkill::setupMockUp(u32 job_id) {
    DDON_STUB("uGUISkill::setupMockUp")
    /* stub */
}

u32 uGUISkill::callbackPopSel00(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(75u);
    }
    return 0;
}

__attribute__((weak)) uGUISkill::cListInfo* uGUISkill::createAbilityListInfo(u32 id) {
    DDON_STUB("uGUISkill::createAbilityListInfo")
    return nullptr;
}

bool uGUISkill::abilityListSort(const uGUISkill::cListInfo* pA, const uGUISkill::cListInfo* pB, u32 param) {
    if (pA->mCategory == pB->mCategory) {
        if (pA->mJobId == pB->mJobId) {
            return pB->mSortNo < pA->mSortNo;
        } else {
            return pB->mJobId < pA->mJobId;
        }
    } else {
        return pB->mCategory < pA->mCategory;
    }
}

u32 uGUISkill::callbackPopSel01(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(76u);
    }
    return 0;
}

u32 uGUISkill::callbackPopSel02(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(77u);
    }
    return 0;
}

void uGUISkill::createLvUp(u32 type, u32 job_id, u32 id, u32 icon_id, u32 lv) {
    if (mpGUISkillLvUp != nullptr) {
        mpGUISkillLvUp->kill();
        mpGUISkillLvUp = nullptr;
    }
    
    mpGUISkillLvUp = new (16u) uGUISkillLvUp;
    mpGUISkillLvUp->setLvUpInfo(type, job_id, id, icon_id, lv);
    
    sUnit* t1 = sUnit::getInstance();
    MOVE_LINE t2 = static_cast<MOVE_LINE>(t1->getNextMoveLineId(getMoveLine()));
    t1->addBottom(t2, mpGUISkillLvUp, getUnitGroup());
    
    uGUISkillLvUp* t3 = mpGUISkillLvUp;
    t3->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUISkill::setupScrollList(s32 list_pos) {
    const f32 disp_range = cGUIUtility::getSize(getObjPolyMask(3)).y;
    const f32 visible_top = -cGUIUtility::getSize(getObjPolyMask(2)).y;
    const f32 visible_bottom = disp_range + cGUIUtility::getSize(getObjPolyMask(4)).y;
    const bool isJobChange = mFlowId == FLOW_JOB;
    const f32 bar_length = isJobChange ? disp_range : mVar.param_scroll_size_y;
    mList.mListCtrl.setupList(bar_length, disp_range, visible_top, visible_bottom, list_pos, 0.0f, false);
    uGUIBase::cVerticalList* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUISkill::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        pCtrl->setMessageEvent(&uGUISkill::evCtrlMouseDrag, nGUIExt::MOUSE_LDRAG, nullptr);
    }
}

void uGUISkill::setupJobItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    const nJobParam::cJobInfo* pJobInfo = getJobInfo(pInfo->mJobId);
    if (pJobInfo != nullptr) {
        nJobParam::cJobInfo job_info = *pJobInfo;
        if (job_info.getLv() == 0) {
            job_info.setLv(1);
            job_info.setJobPoint(0);
        }
        applyListOriginal(pItem);
        cGUIUtility::setPosY(pItem->mpInstNull, static_cast<f32>(index * mVar.param_spacing_job));
        const u32 seq_id = pInfo->mIsPPRelease ? (pInfo->mIsPPMode ? 1000036 : 1000035) : 1000001;
        cGUIUtility::setSequenceId(pItem->mMsg.mpInstAnim, seq_id, true);
        pItem->mJobIcon.set(pInfo->mJobId);
        pItem->mpRefUIFocus = &pItem->mJobIcon;
        setObjectMessage(pItem->mMsg.mpObjMsgLv, getCmnMsg(21), 0, false);
        if (isReleasedJob(pInfo->mJobId)) {
            mTempStr.format("%d", job_info.getLv());
        } else {
            mTempStr = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 41);
        }
        setObjectMessage(pItem->mMsg.mpObjMsgLvVal, mTempStr.ptr(), 0, false);
        if (pInfo->mIsPPRelease) {
            mTempStr.format("%d", getPP(pInfo->mJobId));
            setObjectMessage(pItem->mMsg.mpObjMsgPPVal, mTempStr.ptr(), 0, false);
            setObjectMessage(pItem->mMsg.mpObjMsgPP, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
            const u32 unit_msg_id = pInfo->mIsPPMode ? 118 : 14;
            setObjectMessage(pItem->mMsg.mpObjMsgPointMode, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), unit_msg_id), 0, false);
        }
        setObjectMessage(pItem->mpObjMsgXp, getCmnMsg(14), 0, false);
        setExpGauge(pItem->mpObjTexGauge, pItem->mpObjMsgXpVal, &job_info, false);
        setObjectMessage(pItem->mMsg.mpObjMsgJp, getCmnMsg(15), 0, false);
        mTempStr.format("%d", job_info.getJobPoint());
        setObjectMessage(pItem->mMsg.mpObjMsgJpVal, mTempStr.ptr(), 0, false);
    }
    pItem->mpInstPointerTarget = pItem->mJobIcon.getInstance();
    setInstanceVisible(pItem->mpInstAnimGauge, true);
    pItem->mJobIcon.setVisible(true);
    setInstanceVisible(pItem->mButton.mpInstAnim, false);
    pItem->mIcon.setVisible(false);
}

void uGUISkill::setupNormalItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    if (pItem == nullptr) {
        return;
    }
    if (pInfo == nullptr) {
        return;
    }
    
    applyListOriginal(pItem);
    cGUIInstNull* t1 = pItem->mpInstNull;
    if (t1 != nullptr) {
        t1->setPositionY(pInfo->mBottomPos - static_cast<f32>(mVar.param_spacing_list00_y));
        t1 = pItem->mpInstNull;
    }
    const u32 pos_x = pInfo->mPosX != 0 ? mVar.param_spacing_list00_x : 0;
    if (t1 != nullptr) {
        t1->setPositionX(static_cast<f32>(static_cast<s32>(pos_x)));
    }
    setObjectMessage(pItem->mMsg.mpObjMsgName,
                     static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillName(mJobId, pInfo->mIndex),
                     0, false);
    *reinterpret_cast<cReferenceUIIconSkill::TYPE*>(reinterpret_cast<u8*>(&pItem->mIcon) + 0x4c) = cReferenceUIIconSkill::TYPE_SKILL;
    
    const bool isFocus = mpPullDownCtrl != nullptr && mpPullDownCtrl->getCurrentPos() != 0
                         && mList.mListCtrl.getListPos() == index;
    const bool isLeft = mpListLRCtrl == nullptr || (mpListLRCtrl->getCurrentPos() & ~2) == 0;
    u32 t2;
    setupItemCommon(pItem, pInfo, t2, isFocus, isLeft);
}

void uGUISkill::setupCustomItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    
    applyListOriginal(pItem);
    
    cGUIUtility::setPosY(pItem->mpInstNull, static_cast<f32>(mVar.param_spacing_list00_y * index));
    
    setObjectMessage(pItem->mMsg.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(mJobId, pInfo->mId), 0, false);
    
    setObjectMessage(pItem->mMsg.mpObjMsgLv, getCmnMsg(21), 0, false);
    mTempStr.format("%d", pInfo->mLv);
    setObjectMessage(pItem->mMsg.mpObjMsgLvVal, mTempStr.ptr(), 0, false);
    
    pItem->mIcon.setType(uGUIBase::cReferenceUIIconSkill::TYPE_SKILL);
    
    const bool isFocus = (mpPullDownCtrl != nullptr && mpPullDownCtrl->mCurrentPos != 0)
        && (mpListLRCtrl == nullptr || mpListLRCtrl->mCurrentPos < 2)
        && (index == mList.mListCtrl.mListPos);
    const bool isLeft = (mpListLRCtrl == nullptr || mpListLRCtrl->mCurrentPos == 0);
    setupItemCommon(pItem, pInfo, isFocus, isFocus, isLeft);
}

void uGUISkill::setupAbilityItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    if (pItem == nullptr || pInfo == nullptr) {
        return;
    }
    
    applyListOriginal(pItem);
    
    cGUIUtility::setPosY(pItem->mpInstNull, mVar.param_spacing_list00_y * index);
    
    setObjectMessage(pItem->mMsg.mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pInfo->mId), 0, false);
    
    setObjectMessage(pItem->mMsg.mpObjMsgCost, getMenuCmnMsg(10), 0, false);
    mTempStr.format("%d", pInfo->mCost);
    setObjectMessage(pItem->mMsg.mpObjMsgCostVal, mTempStr.ptr(), 0, false);
    
    setObjectMessage(pItem->mMsg.mpObjMsgLv, getCmnMsg(21), 0, false);
    mTempStr.format("%d", pInfo->mLv);
    setObjectMessage(pItem->mMsg.mpObjMsgLvVal, mTempStr.ptr(), 0, false);
    
    pItem->mIcon.setType(uGUIBase::cReferenceUIIconSkill::TYPE_ABILITY);
    
    const bool isFocus = (mpPullDownCtrl != nullptr && mpPullDownCtrl->mCurrentPos != 0) &&
                         (mpListLRCtrl == nullptr || mpListLRCtrl->mCurrentPos <= 1) &&
                         (index == mList.mListCtrl.mListPos);
    const bool isLeft = (mpListLRCtrl == nullptr || mpListLRCtrl->mCurrentPos == 0);
    setupItemCommon(pItem, pInfo, isFocus, isFocus, isLeft);
}

void uGUISkill::applyListOriginal(uGUISkill::cListItem* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cListItem& origin = mList.mList[0];
    setInstanceVisible(pItem->mMsg.mpInstAnim, true);
    setSequenceId(pItem->mMsg.mpInstAnim, cGUIUtility::getSequenceId(origin.mMsg.mpInstAnim), true);
    cGUIUtility::setPos(pItem->mpInstNull, cGUIUtility::getPos(origin.mpInstNull));
    cGUIUtility::setPos(pItem->mButton.mpInstAnim, cGUIUtility::getPos(origin.mButton.mpInstAnim));
    cGUIUtility::setPos(pItem->mMsg.mpInstAnim, cGUIUtility::getPos(origin.mMsg.mpInstAnim));
    pItem->mpObjPointerTarget = nullptr;
    pItem->mpInstPointerTarget = nullptr;
}

void uGUISkill::setupItemCommon(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index, bool isFocus, bool isLeft) {
    pItem->mIcon.setImage(pInfo->mIconId);
    pItem->mIcon.setLevel(pInfo->mLv);
    pItem->mIcon.setEnable(pInfo->mIsUseEnable);
    setObjectMessage(pItem->mMsg.mpObjMsgNeedLv, "", 0, false);
    setInstanceVisible(pItem->mButton.mpInstAnim, true);
    const bool isEnable = pInfo->mIsEnableJp && pInfo->mIsEnableLv;
    if (pInfo->mIsGetSpecial) {
        setSequenceId(pItem->mButton.mpInstAnim, 1000032, false);
        setInstanceVisible(pItem->mButton.mpInstAnim, false);
        pItem->clearNextLv();
        setObjectMessage(pItem->mMsg.mpObjMsgLv, "", 0, false);
        setObjectMessage(pItem->mMsg.mpObjMsgLvVal, "", 0, false);
        setObjectMessageColor(pItem->mMsg.mpObjMsgNeedLv, getMsg(62), sGUIExt::FONT_COLOR_ERROR, 0, false);
    } else if (pInfo->mIsNext) {
        setObjectMessage(pItem->mMsg.mpObjMsgJp, getCmnMsg(15), 0, false);
        mTempStr.format("%d", pInfo->mLvUpPoint);
        MtColor color = pInfo->mIsEnableJp ? sGUIExt::FONT_COLOR_DEFAULT : sGUIExt::FONT_COLOR_ERROR;
        setObjectMessageColor(pItem->mMsg.mpObjMsgJpVal, mTempStr.ptr(), color, 0, false);
        if (pInfo->mLv == 0) {
            const u32 seq_id = isEnable ? 1000020 : 1000032;
            setSequenceId(pItem->mButton.mpInstAnim, seq_id, false);
            setMsgAnalyzerWork(0, pInfo->mLvUpJobLv);
            MtColor color = pInfo->mIsEnableLv ? sGUIExt::FONT_COLOR_UNFOCUS : sGUIExt::FONT_COLOR_ERROR;
            setObjectMessageColor(pItem->mMsg.mpObjMsgNeedLv, getMsg(44), color, 0, false);
            if (!pInfo->mIsEnableLv) {
                setInstanceVisible(pItem->mButton.mpInstAnim, false);
                pItem->clearNextLv();
            }
            setObjectMessage(pItem->mMsg.mpObjMsgLv, "", 0, false);
            setObjectMessage(pItem->mMsg.mpObjMsgLvVal, "", 0, false);
        } else {
            const u32 seq_id = isEnable ? 1000031 : 1000033;
            setSequenceId(pItem->mButton.mpInstAnim, seq_id, false);
        }
    } else {
        pItem->clearNextLv();
        if (pInfo->mItemType == 1) {
            if (pInfo->mId != 0) {
                setSequenceId(pItem->mButton.mpInstAnim, 1000019, false);
            } else {
                setInstanceVisible(pItem->mButton.mpInstAnim, false);
            }
        } else {
            const u32 seq_id = pInfo->mIsMaxLv ? 1000019 : 1000033;
            setSequenceId(pItem->mButton.mpInstAnim, seq_id, false);
        }
    }
    if (isLeft) {
        pItem->mpInstPointerTarget = pItem->mIcon.getInstance();
    } else {
        pItem->mpObjPointerTarget = pItem->mButton.mpObjPointerPos;
    }
    pItem->mIcon.setVisible(true);
    pItem->mIcon.setFocus(false);
    cGUIUtility::setVisible(pItem->mButton.mpObjTexFocus, false);
    if (isFocus) {
        if (isLeft) {
            pItem->mIcon.setFocus(true);
        } else {
            cGUIUtility::setVisible(pItem->mButton.mpObjTexFocus, true);
        }
    }
    const bool isSet = pInfo->mSlot != 0;
    pItem->mIcon.setSetIcon(isSet);
    setInstanceVisible(pItem->mpInstAnimGauge, false);
    pItem->mJobIcon.setVisible(false);
    cGUIUtility::setVisible(pItem->mMsg.mpObjTexArrow, false);
}

bool uGUISkill::requestLearnCustomSkill() {
    mRequestFlagNow = 2;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnPawnSkill(mPawnId, mJobId, mSkillId, mSkillLv);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnSkill(mJobId, static_cast<u8>(0), mSkillId, mSkillLv);
    }
}

void uGUISkill::callbackLearnCustomSkill() {
    createLvUp(6u, mJobId, mSkillId, mSkillIconId, mSkillLv);
    
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 4u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    
    u32 t1;
    if (mPawnId != 0) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedCustomSkill(mPawnId, true));
        t1 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetCustomSkill(mPawnId, mJobId, true);
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedCustomSkill(true));
        t1 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetCustomSkill(mJobId, true);
    }
    setUseIGUIExtNetFunc(t1);
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestLearnNormalSkill() {
    mRequestFlagNow = 3;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnPawnNormalSkill(mPawnId, mJobId, mSkillId);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnNormalSkill(mJobId, static_cast<u8>(0), mSkillId);
    }
}

void uGUISkill::callbackLearnNormalSkill() {
    createLvUp(5u, mJobId, mSkillIndexNext, mSkillIconId, mSkillLv);
    
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 4u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    
    u32 t1;
    if (mPawnId != 0) {
        t1 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedNormalSkill(mPawnId, true);
    } else {
        t1 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedNormalSkill(true);
    }
    setUseIGUIExtNetFunc(t1);
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestLearnAbility() {
    mRequestFlagNow = 4;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnPawnAbility(mPawnId, mSkillId, mSkillLv);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnAbility(mJobId, static_cast<u8>(0), mSkillId, mSkillLv);
    }
}

void uGUISkill::callbackLearnAbility() {
    createLvUp(7, mJobId, mSkillId, mSkillIconId, mSkillLv);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 4, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    if (mPawnId != 0) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedAbility(mPawnId, true));
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedAbility(true));
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetAbility(true));
    }
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPresetAbility(true));
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestSetSkill() {
    mRequestFlagNow = 5;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPawnSkill(mPawnId, mJobId, mSlotNo, mSkillId, mSkillLv);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setSkill(mJobId, mSlotNo, static_cast<u8>(0), mSkillId, mSkillLv);
    }
}

void uGUISkill::callbackSetSkill() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    if (mPawnId != 0) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetCustomSkill(mPawnId, mJobId, true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetCustomSkill(mJobId, true));
    }
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestSetAbility() {
    mRequestFlagNow = 6;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPawnAbility(mPawnId, mSlotNo, mSkillId, mSkillLv);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setAbility(mJobId, mSlotNo, static_cast<u8>(0), mSkillId, mSkillLv);
    }
}

void uGUISkill::callbackSetAbility() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 2, reinterpret_cast<u64>(this), 0, 0, 0);
    
    setUseIGUIExtNetFunc(
        mPawnId != 0
            ? static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true)
            : static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetAbility(true));
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestRegistPreset() {
    mRequestFlagNow = 7;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->registerPawnPresetAbility(mPawnId, mPresetNo);
}

void uGUISkill::callbackRegistPreset() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPresetAbility(true));
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestRegistPresetName() {
    mRequestFlagNow = 8;
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPresetAbilityName(mPresetNo, &mPresetName.mStr[0]);
}

void uGUISkill::callbackRegistPresetName() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 2u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    
    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPresetAbility(true));
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestSetPreset() {
    mRequestFlagNow = 9;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPawnPresetAbilityList(mPawnId, mPresetNo);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setPresetAbilityList(mPresetNo);
    }
}

void uGUISkill::callbackSetPreset() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
        mpSeRes, 2, reinterpret_cast<u64>(this), 0, 0, 0);
    
    setUseIGUIExtNetFunc(
        mPawnId != 0
            ? static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true)
            : static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetAbility(true));
    mRequestFlag &= ~(1u << mRequestFlagNow);
    requestServer(mFlowIdNext);
}

bool uGUISkill::requestSetOffSkill() {
    mRequestFlagNow = 10;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffPawnSkill(mPawnId, mJobId, mSlotNo);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffSkill(mJobId, mSlotNo);
    }
}

void uGUISkill::callbackSetOffSkill() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 3u, reinterpret_cast<uintptr>(this), 0u, nullptr, nullptr);
    if (mPawnId != 0) {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetCustomSkill(mPawnId, mJobId, true));
    } else {
        setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetCustomSkill(mJobId, true));
    }
    requestNext();
}

bool uGUISkill::requestSetOffAbility() {
    mRequestFlagNow = 11;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffPawnAbility(mPawnId, mSlotNo);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffAbility(mSlotNo);
    }
}

void uGUISkill::callbackSetOffAbility() {
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(mpSeRes, 3, reinterpret_cast<uintptr>(this), 0, nullptr, nullptr);
    u32 t0;
    if (mPawnId != 0) {
        t0 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnSetAbility(mPawnId, true);
    } else {
        t0 = static_cast<sGUIExt*>(sGUI::getInstance())->requestGetSetAbility(true);
    }
    setUseIGUIExtNetFunc(t0);
    requestNext();
}

bool uGUISkill::requestChangePPMode() {
    mRequestFlagNow = 12;
    mPPModeList.mAutoDelete = false;
    sNetwork* t0 = sNetwork::getInstance();
    cNetGameServer* t1 = static_cast<sNetworkExt*>(t0)->getGameServer();
    bool t2 = t1->reqUpdateExpMode(mPPModeList);
    u32 t4 = mPPModeList.mLength;
    bool b0_10;
    u32 v2_0;
    if (t4 == 0) {
        v2_0 = t4;
        b0_10 = t2;
    } else {
        u32 v0_0 = t4;
        unsigned int i0_3 = 0;
        b0_10 = t2;
        u32 v1_0;
        for (;;) {
            MtObject* * t5 = mPPModeList.mpArray;
            MtObject* t6 = t5[i0_3];
            if (t6 == nullptr) {
                v1_0 = v0_0;
            } else {
                delete t6;
                u32 t8 = mPPModeList.mLength;
                v1_0 = t8;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                v2_0 = v1_0;
                break;
            }
        }
    }
    MtObject* * t9 = mPPModeList.mpArray;
    if (t9 != nullptr) {
        MtAllocator* t10 = MtMemoryAllocator::getAllocator(MtArray::DTI);
        unsigned long t12 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t10) + 0);
        MtObject* * t13 = mPPModeList.mpArray;
        t10->memFree(static_cast<void*>(t13));
    }
    mPPModeList.mpArray = nullptr;
    mPPModeList.mBufsiz = 0;
    mPPModeList.mLength = 0;
    return b0_10;
}

void uGUISkill::callbackChangePPMode() {
    requestNext();
}

void uGUISkill::setServerErrorEnd(u32 ErrorCode) {
    switch (mRequestFlagNow) {
    case REQ_FLAG_GUIEXT:
    case REQ_FLAG_JOB_CHANGE:
    case REQ_FLAG_LEARN_CUSTOM_SKILL:
    case REQ_FLAG_LEARN_NORMAL_SKILL:
    case REQ_FLAG_LEARN_ABILITY:
    case REQ_FLAG_SET_SKILL:
    case REQ_FLAG_SET_ABILITY:
    case REQ_FLAG_REGIST_PRESET:
    case REQ_FLAG_REGIST_PRESET_NAME:
        mDialogHandle = sDialogBase::getInstance()->request(nDialog::MSG_NO_FREE, nDialog::DLOG_TYPE_OK, nDialog::DLOG_ATTR_NONE, nDialog::DLOG_PRIO_NORMAL, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
        if (mDialogHandle != -1) {
            sDialogBase::getInstance()->setFreeMessage(mDialogHandle, mErrorMessage);
            setFlowId(FLOW_ERROR_DIALOG);
        } else {
            sDialogBase::getInstance()->closeDialog(mDialogHandle);
            requestNext();
        }
        break;
    default:
        uGUIBase::setServerErrorEnd(ErrorCode);
        break;
    }
}

const MtDTI& uGUISkill::cListInfo::getDTI() const {
    return uGUISkill::cListInfo::DTI;
}

const MtDTI& uGUISkill::getDTI() const {
    return uGUISkill::DTI;
}

const MtDTI& uGUISkill::cListItem::getDTI() const {
    return uGUISkill::cListItem::DTI;
}

uGUISkill::stSearch::stSearch() : mpInstNull(nullptr), mpInstAnimWindowFrame(nullptr), mpObjMsgTitle(nullptr), mpObjMsgOver(nullptr), mpObjMsgUnder(nullptr), mJobBit(0u), mKindBit(0u), mCostOverVal(0u), mCostUnderVal(0u), mAbilityCostMax(0u), mIsLearn(false), mIsNotLearn(false), mIsAllJob(false), mIsAllKind(false), mIsSearch(false), mIsAnnounce(false) {
}

uGUISkill::stPresetRight::stPresetRight() : mpInstNull(nullptr), mpInstNullScroll(nullptr) {
}

uGUISkill::stSet::stSet() : mpInstNull(nullptr), mpInstNullScroll(nullptr), mpInstNullCustom(nullptr), mpObjMsgCustomGroup(nullptr) {
}

const MtDTI& uGUISkill::cJobData::getDTI() const {
    return uGUISkill::cJobData::DTI;
}

inline uGUISkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::MyDTI uGUISkill::DTI("uGUISkill", &::uGUIBase::DTI, 36368ul, 0u, 0u);

inline uGUISkill::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cListItem::MyDTI uGUISkill::cListItem::DTI("uGUISkill::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 600ul, 0u, 0u);

inline uGUISkill::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cListInfo::MyDTI uGUISkill::cListInfo::DTI("uGUISkill::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

inline uGUISkill::cJobData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cJobData::MyDTI uGUISkill::cJobData::DTI("uGUISkill::cJobData", &::cUIObject::DTI, 24ul, 0u, 0u);

template MtTypedArray<CDataJobExpMode>::~MtTypedArray();

template MtTypedArray<uGUISkill::cJobData>::~MtTypedArray();

template MtTypedArray<uGUISkill::cListInfo>::~MtTypedArray();

template sItemManager::stRequest* sItemManager::cItemBag::changeJobReq<sGUIExt>(sItemManager::cChangeJob*, void(sGUIExt::*)(void*), void*);

