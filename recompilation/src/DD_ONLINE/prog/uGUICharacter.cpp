// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICharacter.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Skill.h"
#include "aStage.h"
#include "cAcquirementData.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "cEditParam.h"
#include "cEquipData.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cPlayPointInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "rCraftElementExp.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "sCraftManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIPopCmd01.h"
#include "uGUIPopDetail01.h"
#include "uGUIPopItemSelect.h"
#include "uGUIPopSkillInfo.h"
#include "uGUIPresetEquip.h"
#include "uGUISystemMsg.h"
#include "uGUIWarehouseSelect.h"
#include "uStageMyRoom.h"
#include "uUIMockUp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static const rItemList::rItemParam::EQUIP_SUB_CATEGORY equip_sub_category_table[4] = {
    static_cast<const rItemList::rItemParam::EQUIP_SUB_CATEGORY>(2),
    static_cast<const rItemList::rItemParam::EQUIP_SUB_CATEGORY>(3),
    static_cast<const rItemList::rItemParam::EQUIP_SUB_CATEGORY>(4),
    static_cast<const rItemList::rItemParam::EQUIP_SUB_CATEGORY>(1),
};

namespace nGUIExt {
static const u32 EQUIP_SLOT_TABLE[17] = {
    1,
    3,
    4,
    6,
    7,
    5,
    8,
    9,
    15,
    2,
    17,
    18,
    10,
    11,
    12,
    13,
    14,
};
}

MtObject* uGUICharacter::MyDTI::newInstance() const {
    return new (16u) uGUICharacter;
}

MtObject* uGUICharacter::cSkillHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderItem;
}

MtObject* uGUICharacter::cSkillHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderInfo;
}

MtObject* uGUICharacter::cSkillItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillItem;
}

MtObject* uGUICharacter::cSkillInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillInfo;
}

MtObject* uGUICharacter::cJobItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobItem;
}

MtObject* uGUICharacter::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobInfo;
}

MtObject* uGUICharacter::cResistItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistItem;
}

MtObject* uGUICharacter::cResistInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistInfo;
}

uGUICharacter::uGUICharacter() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mpGMDParameter(nullptr), mpGMDJewelryCtgr(nullptr), mpGMDMenuCmn(nullptr), mpGMDOrbGain(nullptr), mpGMDCraft(nullptr), mpGMDArts(nullptr), mpGMDAbilityInfo(nullptr), mpAbilityAddData(nullptr), mpCraftExp(nullptr), mpInstNull(nullptr), mFlowId(FLOW_NONE), mMode(MODE_PLAYER), mBagType(1u), mCmdResult(CMD_NONE), mEquipSubCtgr(0u), mRequestFlag(0u), mFlowIdNext(FLOW_NONE), mpDrawSkillInfoPtr(nullptr), mpSelectSkillInfo(nullptr), mpSelectAbilityItem(nullptr), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpSubMenuCtrl(nullptr), mpMouseCtrl(nullptr), mpTabCtrl(nullptr), mpListUDCtrl(nullptr), mpListLRCtrl(nullptr), mpAbilityCtrl(nullptr), mpPageCtrl(nullptr), mpGUISystemMsg(nullptr), mpGUIPopCmd(nullptr), mpGUIPopDetail(nullptr), mpGUIPopItemSel(nullptr), mpGUIPopSkillInfo(nullptr), mpGUIPresetEquip(nullptr), mpUIMockUp(nullptr), mpSelectEquipPrev(nullptr), mIsGetPreset(false), mIsEnableSubMenu(false), mIsMirage(false), mIsEnableMirage(false), mIsUpdateWait(false) {
    mEquipJobItem.setAutoDelete(true);
    for (u32 i = 0; i < CHAR_BIT_MAX; i++) {
        memset(&mTblGuide[i], 0, sizeof(mTblGuide[i]));
    }
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_MENU_CMN | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUICharacter"), 0u, false);
    setArcTag(rArchiveListArray::convTagId("skill_icon_all"), 1u, true);
    setArcTag(rArchiveListArray::convTagId("ability_icon_all"), 2u, true);
    setBasePointerPriority(9u, 1u);
}

uGUICharacter::~uGUICharacter() {
    if (mpCraftExp != nullptr) {
        mpCraftExp->release();
        mpCraftExp = nullptr;
    }
    if (mpAbilityAddData != nullptr) {
        mpAbilityAddData->release();
        mpAbilityAddData = nullptr;
    }
    if (mpGMDAbilityInfo != nullptr) {
        mpGMDAbilityInfo->release();
        mpGMDAbilityInfo = nullptr;
    }
    if (mpGMDArts != nullptr) {
        mpGMDArts->release();
        mpGMDArts = nullptr;
    }
    if (mpGMDCraft != nullptr) {
        mpGMDCraft->release();
        mpGMDCraft = nullptr;
    }
    if (mpGMDOrbGain != nullptr) {
        mpGMDOrbGain->release();
        mpGMDOrbGain = nullptr;
    }
    if (mpGMDMenuCmn != nullptr) {
        mpGMDMenuCmn->release();
        mpGMDMenuCmn = nullptr;
    }
    if (mpGMDJewelryCtgr != nullptr) {
        mpGMDJewelryCtgr->release();
        mpGMDJewelryCtgr = nullptr;
    }
    if (mpGMDParameter != nullptr) {
        mpGMDParameter->release();
        mpGMDParameter = nullptr;
    }
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearGetPawnTotalScorePacket();
}

void uGUICharacter::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICharacter::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CHR_MENU02_GUI"), 129u, 1472805060l))) == nullptr) {
            mpGUIRes;
            return false;
        }
    }
    if (mpGMDAbilityInfo == nullptr) {
        if ((mpGMDAbilityInfo = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ABILITY_INFO_GMD"), 129u, 0l))) == nullptr) {
            mpGMDAbilityInfo;
            return false;
        }
    }
    if (mpGMDArts == nullptr) {
        if ((mpGMDArts = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_SKILL_MANAGER_GMD"), 129u, 0l))) == nullptr) {
            mpGMDArts;
            return false;
        }
    }
    if (mpGMDCraft == nullptr) {
        if ((mpGMDCraft = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CRAFT_RES_GMD"), 129u, 0l))) == nullptr) {
            mpGMDCraft;
            return false;
        }
    }
    if (mpGMDOrbGain == nullptr) {
        if ((mpGMDOrbGain = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ORB_GAIN_PARAM_GMD"), 129u, 0l))) == nullptr) {
            mpGMDOrbGain;
            return false;
        }
    }
    if (mpGMDMenuCmn == nullptr) {
        if ((mpGMDMenuCmn = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MENU_COMMON_GMD"), 129u, 0l))) == nullptr) {
            mpGMDMenuCmn;
            return false;
        }
    }
    if (mpGMDJewelryCtgr == nullptr) {
        if ((mpGMDJewelryCtgr = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JEWELRY_CTGR_GMD"), 129u, 0l))) == nullptr) {
            mpGMDJewelryCtgr;
            return false;
        }
    }
    if (mpGMDParameter == nullptr) {
        if ((mpGMDParameter = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PARAMETER_GMD"), 129u, 0l))) == nullptr) {
            mpGMDParameter;
            return false;
        }
    }
    if (mpGMDRes == nullptr) {
        if ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr) {
            mpGMDRes;
            return false;
        }
    }
    if (mpAbilityAddData == nullptr) {
        if ((mpAbilityAddData = static_cast<rAcquirement::rAbilityAddData*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ABILITY_ADD_DATA_AAD"), 129u, 0l))) == nullptr) {
            mpAbilityAddData;
            return false;
        }
    }
    if (mpCraftExp == nullptr) {
        if ((mpCraftExp = static_cast<rCraftElementExp*>(uiCreateResource(rArchiveListArray::convTagId("craft_common"), rArchiveListArray::convSearchId("RES_ID_CRAFT_EXP_CEE"), 129u, 0l))) == nullptr) {
            mpCraftExp;
            return false;
        }
    }
    return true;
}

void uGUICharacter::kill() {
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteDataChargesHUD();
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->kill();
        mpGUIPopDetail = nullptr;
    }
    if (mpGUIPopItemSel != nullptr) {
        mpGUIPopItemSel->kill();
        mpGUIPopItemSel = nullptr;
    }
    if (mpGUIPresetEquip != nullptr) {
        mpGUIPresetEquip->kill();
        mpGUIPresetEquip = nullptr;
    }
    if (mpGUIPopSkillInfo != nullptr) {
        mpGUIPopSkillInfo->kill();
        mpGUIPopSkillInfo = nullptr;
    }
    if (mpUIMockUp != nullptr) {
        if (mpUIMockUp->isEnable()) {
            mpUIMockUp->kill();
        }
    }
    this->uGUIBase::kill();
}

void uGUICharacter::updatePtr() {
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
    if (mpGUIPopDetail != nullptr) {
        if (!mpGUIPopDetail->isEnable()) {
            mpGUIPopDetail = nullptr;
        }
    }
    if (mpGUIPopItemSel != nullptr) {
        if (!mpGUIPopItemSel->isEnable()) {
            mpGUIPopItemSel = nullptr;
        }
    }
    if (mpGUIPresetEquip != nullptr) {
        if (!mpGUIPresetEquip->isEnable()) {
            mpGUIPresetEquip = nullptr;
        }
    }
    if (mpGUIPopSkillInfo != nullptr) {
        if (!mpGUIPopSkillInfo->isEnable()) {
            mpGUIPopSkillInfo = nullptr;
        }
    }
    if (mpUIMockUp != nullptr) {
        if (!mpUIMockUp->isEnable()) {
            mpUIMockUp = nullptr;
        }
    }
}

__attribute__((weak)) void uGUICharacter::setup() {
    DDON_STUB("uGUICharacter::setup")
    /* stub */
}

u32 uGUICharacter::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowId <= 14u) {
            if (((31760u >> (mFlowId & 31u)) & 1u) != 0) {
                msg->changeSE = 5;
                setInputEvent(67u);
                return 1;
            }
        }
    } else {
        if (mFlowId <= 14u) {
            if (((31760u >> (mFlowId & 31u)) & 1u) != 0) {
                setInputEvent(67u);
                return 1;
            }
        }
    }
    return 0;
}

void uGUICharacter::setupResistItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cResistItem* pItem = static_cast<cResistItem*>(pItemBase);
    cResistInfo* pInfo = static_cast<cResistInfo*>(pInfoBase);
    cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
    if (pInfo->mIsAbility) {
        mTempStr.format("%s %s%d", static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityName(pInfo->mId), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 21), pInfo->mVal);
        setObjectMessage(pItem->mpObjMsgName, mTempStr.ptr(), 0, false);
        setObjectMessage(pItem->mpObjMsgVal, "", 0, false);
    } else {
        setObjectMessage(pItem->mpObjMsgName, getParamMsg(pInfo->mMsgId), 0, false);
        mTempStr.format("%d", pInfo->mVal);
        setObjectMessage(pItem->mpObjMsgVal, mTempStr.ptr(), 0, false);
    }
}

void uGUICharacter::hideResistItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cResistItem* pItem = static_cast<cResistItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgVal), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
}

void uGUICharacter::setupJobItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    
    cJobItem* pItem = static_cast<cJobItem*>(pItemBase);
    cJobInfo* pInfo = static_cast<cJobInfo*>(pInfoBase);
    
    cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
    cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
    
    const u32 seq_id = pInfo->mIsPPRelease ? (pInfo->mIsPPMode ? 1000001 : 1000002) : 1;
    cGUIUtility::setSequenceId(pItem->mpInstAnim, seq_id, true);
    
    setObjectMessage(pItem->mpObjMsgLv, getCmnMsg(21), 0, false);
    mTempStr.format("%d", pInfo->mLv);
    setObjectMessage(pItem->mpObjMsgLvVal, mTempStr, 0, false);
    
    mTempStr.format("%llu", pInfo->mJp);
    setObjectMessage(pItem->mpObjMsgJpVal, mTempStr, 0, false);
    setObjectMessage(pItem->mpObjMsgJpUnit, getCmnMsg(15), 0, false);
    
    if (pInfo->mIsPPRelease) {
        mTempStr.format("%d", pInfo->mPP);
        setObjectMessage(pItem->mpObjMsgPPVal, mTempStr, 0, false);
        setObjectMessage(pItem->mpObjMsgPPUnit, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 118), 0, false);
        const u32 unit_msg_id = pInfo->mIsPPMode ? 118 : 14;
        setObjectMessage(pItem->mpObjMsgPointMode, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), unit_msg_id), 0, false);
    }
    
    if (pInfo->mLv < sGame::getInstance()->getPlayerLvMax()) {
        const u32 exp_base = (pInfo->mLv >= 2) ? cContextPlayerInfo::getNeedExp(pInfo->mLv - 1) : 0;
        const u32 exp_need = cContextPlayerInfo::getNeedExp(pInfo->mLv) - exp_base;
        const u32 exp_now_temp = (pInfo->mExp > exp_base) ? (pInfo->mExp - exp_base) : 0;
        const u32 exp_now = (exp_now_temp <= exp_need) ? exp_now_temp : exp_need;
    
        setStatusGauge(pItem->mpObjPolyGauge, nullptr, static_cast<f32>(exp_now), static_cast<f32>(exp_need), false);
    
        mTempStr.format("%d/%d", exp_now, exp_need);
        setObjectMessage(pItem->mpObjMsgXpVal, mTempStr, 0, false);
        setObjectMessage(pItem->mpObjMsgXpUnit, getCmnMsg(14), 0, false);
    } else {
        setStatusGauge(pItem->mpObjPolyGauge, nullptr, 1.0f, 1.0f, false);
        setObjectMessage(pItem->mpObjMsgXpVal, getMenuCmnMsg(13), 0, false);
        setObjectMessage(pItem->mpObjMsgXpUnit, "", 0, false);
    }
    
    pItem->mIcon.set(pInfo->mJobId);
}

void uGUICharacter::hideJobItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cJobItem* pItem = static_cast<cJobItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLv), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLvVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgJpVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgJpUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgXpVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgXpUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPPVal), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPPUnit), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgPointMode), "", 0u, false);
    cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
}

void uGUICharacter::setupSkillItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    const bool isPlayer = mMode == MODE_PLAYER;
    switch (pInfoBase->mItemType) {
    case ITEM_TYPE_SKILL_HEADER: {
        cSkillHeaderItem* pItem = static_cast<cSkillHeaderItem*>(pItemBase);
        cSkillHeaderInfo* pInfo = static_cast<cSkillHeaderInfo*>(pInfoBase);
        cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
        cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mTopPos);
        MtStringEx<64> title;
        switch (pInfo->mType) {
        case HEADER_CUSTOM_01:
            if (isPlayer) {
                title.format("%s %s", getArtsMsg(59), getCmnMsg(112));
            } else {
                title = getArtsMsg(59);
            }
            setObjectMessage(pItem->mpObjMsg, title.ptr(), 0, false);
            break;
        case HEADER_CUSTOM_02:
            title.format("%s %s", getArtsMsg(59), getCmnMsg(111));
            setObjectMessage(pItem->mpObjMsg, title.ptr(), 0, false);
            break;
        case HEADER_NORMAL:
            setObjectMessage(pItem->mpObjMsg, getArtsMsg(58), 0, false);
            break;
        }
        break;
    }
    case ITEM_TYPE_SKILL_ITEM: {
        cSkillItem* pItem = static_cast<cSkillItem*>(pItemBase);
        cSkillInfo* pInfo = static_cast<cSkillInfo*>(pInfoBase);
        cGUIUtility::setExecuteTree(pItem->mpInstBase, true);
        cGUIUtility::setVisible(pItem->mpObjTexArrow, false);
        const s32 offset = mVar.mParam_skilllist;
        cGUIUtility::setPosY(pItem->mpInstBase, pInfo->mBottomPos - offset);
        const u32 job_id = getJobId();
        if (pInfo->mIsCustom) {
            if (isPlayer && pInfo->mIndex < nGUIExt::CUSTOM_SKILL_PALLET_NUM) {
                const nGUIExt::CUSTOM_SKILL_PALLET pallet = static_cast<nGUIExt::CUSTOM_SKILL_PALLET>(pInfo->mIndex);
                nGUIExt::StringKeyCustomIconTag icon_tag;
                cGUIUtility::getCustomSkillIconTagForTrgBtn(icon_tag, pallet);
                setObjectMessage(pItem->mpObjMsgBtnL, icon_tag.ptr(), 0, false);
                cGUIUtility::getCustomSkillIconTagForBtn(icon_tag, pallet);
                setObjectMessage(pItem->mpObjMsgBtnR, icon_tag.ptr(), 0, false);
            }
            if (pInfo->mId != 0) {
                setObjectMessage(pItem->mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillName(job_id, pInfo->mId), 0, false);
                const cAcquirement::cCustomSkillData* pCustomData = static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(job_id);
                if (pCustomData != nullptr) {
                    pItem->mIcon.setImage(pCustomData->getIconId(pInfo->mId));
                    pItem->mIcon.setLevel(pInfo->mLv);
                }
                setObjectMessage(pItem->mpObjMsgLv, getCmnMsg(21), 0, false);
                mTempStr.format("%d", pInfo->mLv);
                setObjectMessage(pItem->mpObjMsgLvVal, mTempStr.ptr(), 0, false);
            } else {
                setObjectMessage(pItem->mpObjMsgName, getMsg(17), 0, false);
            }
        } else {
            setObjectMessage(pItem->mpObjMsgName, static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillName(job_id, pInfo->mIndex), 0, false);
            const cAcquirement::cNormalSkillData* pNormalData = static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(job_id);
            if (pNormalData != nullptr) {
                pItem->mIcon.setImage(pNormalData->getIconId(pInfo->mIndex));
            }
        }
        break;
    }
    }
}

void uGUICharacter::hideSkillItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pItemBase->mItemType == 1) {
        cSkillItem* pItem = static_cast<cSkillItem*>(pItemBase);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgName), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgBtnL), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgBtnR), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLv), "", 0u, false);
        setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgLvVal), "", 0u, false);
        if (pItem->mpObjTexArrow != nullptr) {
            pItem->mpObjTexArrow->cGUIObject::setVisible(false);
        }
        pItem->mIcon.uGUIBase::cReferenceUIIconSkill::setEmpty();
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
    } else {
        if (pItemBase->mItemType == 0) {
            cSkillHeaderItem* pItem = static_cast<cSkillHeaderItem*>(pItemBase);
            setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsg), "", 0u, false);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(pItemBase->mpInstBase), false);
        }
    }
}

u32 uGUICharacter::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowId == 4) {
            if (mMode != 0) {
                if (sContextManager::getInstance()->getMyPawnContext(mMain.mPawnId, 0u) == nullptr) {
                    if (mBagType != 1) {
                        if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                            if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                                msg->changeSE = 4;
                                setInputEvent(66u);
                                return 1;
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                        if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                            msg->changeSE = 4;
                            setInputEvent(66u);
                            return 1;
                        }
                    }
                }
            } else {
                if (sContextManager::getInstance()->getContextMyPlayer() == nullptr) {
                    if (mBagType != 1) {
                        if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                            if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                                msg->changeSE = 4;
                                setInputEvent(66u);
                                return 1;
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                        if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                            msg->changeSE = 4;
                            setInputEvent(66u);
                            return 1;
                        }
                    }
                }
            }
            msg->changeSE = 20;
            setInputEvent(2u);
        }
    } else {
        if (mFlowId == 4) {
            if (mMode != 0) {
                if (sContextManager::getInstance()->getMyPawnContext(mMain.mPawnId, 0u) == nullptr) {
                    if (mBagType != 1) {
                        if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                            if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                                setInputEvent(66u);
                                return 1;
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                        if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                            setInputEvent(66u);
                            return 1;
                        }
                    }
                }
            } else {
                if (sContextManager::getInstance()->getContextMyPlayer() == nullptr) {
                    if (mBagType != 1) {
                        if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                            if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                                setInputEvent(66u);
                                return 1;
                            }
                        }
                    }
                } else {
                    if (static_cast<unsigned long>(mEquip.mSelectPos) <= 16) {
                        if (mEquip.mEquip[mEquip.mSelectPos].mIsEnable) {
                            setInputEvent(66u);
                            return 1;
                        }
                    }
                }
            }
            setInputEvent(2u);
        }
    }
    return 0;
}

u32 uGUICharacter::evCtrlSubMenu(cControl::Message* msg) {
    if (mFlowId == 4) {
        setInputEvent(68u);
        return 1;
    } else {
        return 0;
    }
}

u32 uGUICharacter::evCtrlMouseClick(cControl::Message* msg) {
    if (msg) {
        switch (mFlowId) {
        case FLOW_EQUIP:
            if (msg->pSender == mpMouseCtrl) {
                const u32 select = msg->pSender ? msg->pSender->getCurrentPos() : 0;
                if (select < 8) {
                    if (mpListLRCtrl) {
                        mpListLRCtrl->setCurrentPos(0, false);
                    }
                    if (mpListUDCtrl) {
                        mpListUDCtrl->resetItemNum(8, nullptr, select);
                    }
                } else {
                    if (mpListLRCtrl) {
                        mpListLRCtrl->setCurrentPos(1, false);
                    }
                    if (mpListUDCtrl) {
                        mpListUDCtrl->resetItemNum(9, nullptr, select - 8);
                    }
                }
                eventAdjustCursor();
                return evCtrlDecide(msg);
            }
            break;
        case FLOW_SKILL:
            if (msg->pSender == mSkill.mSkillCtrl.mpVCtrl) {
                if (mpListLRCtrl) {
                    mpListLRCtrl->setCurrentPos(0, false);
                }
                mSkill.mSkillCtrl.setListPos(false);
            } else if (msg->pSender == mpAbilityCtrl) {
                if (mpListLRCtrl) {
                    mpListLRCtrl->setCurrentPos(1, false);
                }
            }
            return evCtrlAdjustCursor(msg);
        }
    }
    return 0;
}

u32 uGUICharacter::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(71u);
    return 1;
}

u32 uGUICharacter::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    switch (mFlowId) {
    case FLOW_EQUIP:
        if (msg != nullptr) {
            if (msg->pSender == mpListLRCtrl && mpListLRCtrl != nullptr && mpListUDCtrl != nullptr) {
                const s32 lr_pos = mpListLRCtrl->getCurrentPos();
                const s32 ud_pos = mpListUDCtrl->getCurrentPos();
                if (lr_pos != mpListLRCtrl->getOldPos()) {
                    if (lr_pos == 0) {
                        const s32 pos = (ud_pos < 2) ? 0 : (ud_pos - 1);
                        mpListUDCtrl->resetItemNum(8, nullptr, pos);
                    } else {
                        mpListUDCtrl->resetItemNum(9, nullptr, ud_pos + 1);
                    }
                }
            }
            msg->changeSE = 2;
        }
        setInputEvent(INPUTEVENT_ADJUST_CURSOR);
        return 1;
    case FLOW_SKILL:
        if (msg != nullptr && msg->pSender != nullptr && msg->pSender->getCurrentPos() != msg->pSender->getOldPos()) {
            msg->changeSE = 2;
            setInputEvent(INPUTEVENT_ADJUST_CURSOR);
            return 1;
        }
        break;
    default:
        break;
    }
    return 0;
}

u32 uGUICharacter::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(72u);
    return 1;
}

void uGUICharacter::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    mFlowIdNext = 0;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpSubMenuCtrl != nullptr) {
        mpSubMenuCtrl->mCtrlF = mpSubMenuCtrl->mCtrlF | 8u;
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF | 8u;
    }
    if (mpListUDCtrl != nullptr) {
        mpListUDCtrl->mCtrlF = mpListUDCtrl->mCtrlF | 8u;
    }
    if (mpListLRCtrl != nullptr) {
        mpListLRCtrl->mCtrlF = mpListLRCtrl->mCtrlF | 8u;
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->mCtrlF = mpPageCtrl->mCtrlF | 8u;
    }
    mSkill.mSkillCtrl.setEnableKey(false);
    mResist.mListCtrl.setEnableKey(false);
    mJob.mJobCtrl.setEnableKey(false);
    u32 v7_0;
    if (mSkill.mSkillCtrl.mpOwner == nullptr) {
        v7_0 = 10;
    } else {
        v7_0 = mSkill.mSkillCtrl.mpOwner->getBasePointerPriority();
    }
    mSkill.mSkillCtrl.mIsAutoDispPointer = false;
    mSkill.mSkillCtrl.mPointerPrio = v7_0;
    (&mResist.mListCtrl.mCursor)->setPosPointerReqAuto(false, mResist.mListCtrl.mpOwner->getBasePointerPriority());
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopDetail->setItemParam(static_cast<cItemParam*>(nullptr), static_cast<rItemList::rItemParam*>(nullptr), nCharacterData::EQUIP_SLOT_TYPE_START);
    }
    mSelectItemParam.init(0u);
    if (mpGUIPopSkillInfo != nullptr) {
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIPopSkillInfo) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpGUIPopSkillInfo) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            mpGUIPopSkillInfo->callbackChangeVisibleTrueToFalse();
        }
    }
    mpSelectAbilityItem = nullptr;
    mpSelectSkillInfo = nullptr;
    mpDrawSkillInfoPtr = nullptr;
    mMain.mGuide.setDispBit(0u);
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    mIsUpdateWait = false;
    switch (mFlowId - 4u) {
        case 0:
        {
            if (mpDecideCtrl == nullptr) {
                goto region_9efffd;
            } else {
                mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_9efffd;
            }
            break;
        }
        case 1:
        {
            setupEquipCmd();
            return;
        }
        case 2:
        {
            setupEquipSelect();
            return;
        }
        case 4:
        {
            setupEquipJewelryCtgr();
            return;
        }
        case 5:
        {
            setupPreset();
            return;
        }
        case 6:
        {
            if (mpCancelCtrl == nullptr) {
                goto region_9f00f8;
            } else {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_9f00f8;
            }
            break;
        }
        case 7:
        {
            if (mpCancelCtrl == nullptr) {
                goto region_9f01b0;
            } else {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_9f01b0;
            }
            break;
        }
        case 8:
        {
            if (mpCancelCtrl == nullptr) {
                goto region_9f0245;
            } else {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_9f0245;
            }
            break;
        }
        case 9:
        {
            if (mpCancelCtrl == nullptr) {
                goto region_9f02d1;
            } else {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
                goto region_9f02d1;
            }
            break;
        }
        case 10:
        {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            break;
        }
        case 11:
        {
            mBaseF = mBaseF | 4u;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICharacter::updateExit);
            return;
        }
        default:
        {
            return;
        }
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    setupCraft();
    return;
    region_9f02d1:;
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    setupMoney();
    return;
    region_9f0245:;
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpListLRCtrl != nullptr) {
        mpListLRCtrl->setTrgLoop(false);
    }
    setPlayingFlow(getFlow(10u), true);
    play(0.0f);
    setupSkill();
    adjustSkillCursor();
    return;
    region_9f01b0:;
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->mCtrlF = mpPageCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mJob.mJobCtrl.setEnableKey(true);
    setPlayingFlow(getFlow(9u), true);
    play(0.0f);
    setupJob();
    eventAdjustPage();
    return;
    region_9f00f8:;
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    mResist.mListCtrl.setEnableKey(true);
    (&mResist.mListCtrl.mCursor)->setPosPointerReqAuto(true, mResist.mListCtrl.mpOwner->getBasePointerPriority());
    setupResist();
    if (mResist.mListCtrl.mListPos < mResist.mListCtrl.mInfoArray.mLength) {
        if (mResist.mListCtrl.mInfoArray.mpArray[static_cast<int>(mResist.mListCtrl.mListPos)] == nullptr) {
            return;
        } else {
            cGUIObjMessage* v22_2 = mResist.mpObjMsgExp;
            MT_CTSTR v22_1;
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mResist.mListCtrl.mInfoArray.mpArray[static_cast<int>(mResist.mListCtrl.mListPos)]) + 52)) != 0) {
                v22_1 = static_cast<sGUIExt*>(sGUI::getInstance())->getAbilityExplain(mpGMDAbilityInfo, *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mResist.mListCtrl.mInfoArray.mpArray[static_cast<int>(mResist.mListCtrl.mListPos)]) + 40));
            } else {
                v22_1 = "";
            }
            setObjectMessage(static_cast<cGUIObject*>(v22_2), v22_1, 0u, false);
            return;
        }
    } else {
        return;
    }
    region_9efffd:;
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->mCtrlF = mpTabCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpListUDCtrl != nullptr) {
        mpListUDCtrl->mCtrlF = mpListUDCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    cHorizontalList* v27_3 = mpListLRCtrl;
    if (v27_3 != nullptr) {
        v27_3->mCtrlF = v27_3->mCtrlF & 0xFFFFFFF7u;
    }
    if (mpSubMenuCtrl != nullptr) {
        mpSubMenuCtrl->mCtrlF = mpSubMenuCtrl->mCtrlF & 0xFFFFFFF7u;
    }
    if (v27_3 != nullptr) {
        v27_3->setTrgLoop(true);
    }
    setupEquip();
    adjustEquipCursor();
}

__attribute__((weak)) void uGUICharacter::updateMove() {
    DDON_STUB("uGUICharacter::updateMove")
    /* stub */
}

void uGUICharacter::updateGuide() {
    if (mFlowId != 4) {
        mMain.mGuide.setDispBit(0u);
    } else {
        if (mMode != 0) {
            if (sContextManager::getInstance()->getMyPawnContext(mMain.mPawnId, 0u) != nullptr) {
                if (!mIsEnableSubMenu) {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(1u);
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(1u);
                        } else {
                            mMain.mGuide.setDispBit(5u);
                        }
                    }
                } else {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(3u);
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(3u);
                        } else {
                            mMain.mGuide.setDispBit(7u);
                        }
                    }
                }
            } else {
                if (!mIsEnableSubMenu) {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(static_cast<u32>(mBagType != 1));
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(static_cast<u32>(mBagType != 1));
                        } else {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 4));
                        }
                    }
                } else {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 2));
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 2));
                        } else {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 6));
                        }
                    }
                }
            }
        } else {
            if (sContextManager::getInstance()->getContextMyPlayer() != nullptr) {
                if (!mIsEnableSubMenu) {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(1u);
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(1u);
                        } else {
                            mMain.mGuide.setDispBit(5u);
                        }
                    }
                } else {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(3u);
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(3u);
                        } else {
                            mMain.mGuide.setDispBit(7u);
                        }
                    }
                }
            } else {
                if (!mIsEnableSubMenu) {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(static_cast<u32>(mBagType != 1));
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(static_cast<u32>(mBagType != 1));
                        } else {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 4));
                        }
                    }
                } else {
                    if (mpGUIPopDetail == nullptr) {
                        mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 2));
                    } else {
                        if (static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) <= 1) {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 2));
                        } else {
                            mMain.mGuide.setDispBit(static_cast<u32>(static_cast<unsigned long>(mBagType != 1) | 6));
                        }
                    }
                }
            }
        }
    }
    mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
    if (mFlowId != 6) {
        return;
    }
    if (mpGUIPopItemSel == nullptr) {
        return;
    }
    if (mpGUIPopDetail != nullptr) {
        mpGUIPopItemSel->setGuideItemDetail(static_cast<int>(mpGUIPopDetail->mRefPageDot.mDispPageNum) > 1);
    } else {
        mpGUIPopItemSel->setGuideItemDetail(false);
    }
}

void uGUICharacter::updateExit() {
    end();
}

void uGUICharacter::updateSMenuWait() {
    sGUI* v2_4;
    if (sMenu::getInstance()->mMenuDispStatus.mMenuRno[0] == 6) {
        if (sMenu::getInstance()->mMenuDispStatus.getContext() == nullptr) {
            setFlowId(15u);
            return;
        } else {
            u8 t0 = cContextInterface::getJob(sMenu::getInstance()->mMenuDispStatus.getContext());
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData((t0 <= 9) ? t0 : static_cast<u8>(10));
            static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData((t0 <= 9) ? t0 : static_cast<u8>(10));
            setupMainData();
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
            setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetCustomSkillParam((t0 <= 9) ? t0 : static_cast<u8>(10), false));
            sGUI* t1 = sGUI::getInstance();
            if (static_cast<sGUIExt*>(t1)->mJobOrbTreeInfoList[0].m_ucJobID == 0) {
                mRequestFlag = mRequestFlag | 256u;
            }
            if (mMode == 1) {
                if (mMain.mPawnId != 0) {
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(t1)->requestGetPawnAbilityCost(mMain.mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedCustomSkill(mMain.mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnLearnedNormalSkill(mMain.mPawnId, true));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetPawnDogmaOrb(mMain.mPawnId, true));
                    mRequestFlag = mRequestFlag | 132u;
                }
            } else {
                if (mMode == 0) {
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(t1)->requestGetAbilityCost(false));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedCustomSkill(false));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetLearnedNormalSkill(false));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetDogmaOrb(false));
                    setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetOrbGainExtendParam(false));
                }
            }
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu() == nullptr) {
                v2_4 = sGUI::getInstance();
            } else {
                const MtDTI& t2 = static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu()->getDTI();
                MT_CTSTR v0_1 = uGUIWarehouseSelect::DTI.mName;
                for (const MtDTI* v0_0 = &t2;;) {
                    if (v0_1 == v0_0->mName) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 1033u);
                        requestServer(3u);
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
                v2_4 = sGUI::getInstance();
            }
        }
    } else {
        return;
    }
    static_cast<sGUIExt*>(v2_4)->requestSE(0u, 33u);
    requestServer(3u);
}

void uGUICharacter::updateEquipCmd() {
    if (mpGUIPopCmd != nullptr) {
        return;
    }
    if (mCmdResult != 0) {
        if (mCmdResult == 1) {
            if (mIsGetPreset) {
                setFlowId(9u);
            } else {
                mRequestFlag = mRequestFlag | 512u;
                requestServer(9u);
            }
        } else {
            if (mCmdResult == 3) {
                setFlowId(4u);
            }
        }
    } else {
        bool t0 = mIsMirage;
        mIsMirage = !t0;
        if (mEquip.mpInstAnimMirage != nullptr) {
            if (t0) {
                mEquip.mpInstAnimMirage->setCurrentFrame(0.0f, true);
            } else {
                mEquip.mpInstAnimMirage->setCurrentFrame(1.0f, true);
            }
        }
        setFlowId(3u);
    }
}

void uGUICharacter::updatePreset() {
    if (mpGUIPresetEquip == nullptr) {
        if (mpGUIPresetEquip != nullptr) {
            mpGUIPresetEquip->exitGUI();
        }
        mpGUIPresetEquip = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        setFlowId(FLOW_END);
        return;
    }
    if (mpGUIPresetEquip->getResult() == uGUIBase::RESULT_EXIT) {
        switch (mpGUIPresetEquip->getPresetResult()) {
        case uGUIPresetEquip::PRESET_RESULT_CHANGE:
            if (mpGUIPresetEquip != nullptr) {
                mpGUIPresetEquip->exitGUI();
            }
            mpGUIPresetEquip = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            setFlowId(FLOW_EQUIP_WAIT);
            break;
        case uGUIPresetEquip::PRESET_RESULT_NO_CHANGE:
            if (mpGUIPresetEquip != nullptr) {
                mpGUIPresetEquip->exitGUI();
            }
            mpGUIPresetEquip = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            setFlowId(FLOW_EQUIP);
            break;
        }
    } else if (mpUIMockUp != nullptr && mpUIMockUp->isEnable()) {
        if (mpGUIPresetEquip->isMoveList()) {
            mpGUIPresetEquip->resetMoveList();
            const s32 preset_no = mpGUIPresetEquip->getPresetNo();
            const cGUIExtNetMgr::PresetEquipInfo& info = static_cast<sGUIExt*>(sGUI::getInstance())->getPresetEquipInfo(preset_no);
            for (u32 i = 0; i < 17; i++) {
                const u32 slot = nGUIExt::EQUIP_SLOT_TABLE[i];
                const cGUIExtNetMgr::PresetEquip& equip = info.Equip[i];
                if (slot == nCharacterData::EQUIP_SLOT_JOB_ITEM_A || slot == nCharacterData::EQUIP_SLOT_JOB_ITEM_B) {
                    if (equip.ItemId != 0) {
                        mpUIMockUp->changeEquip(equip.ItemId, -1, nullptr);
                    } else {
                        mpUIMockUp->removeEquip(slot);
                    }
                } else {
                    cItemParam* pParam = cGUIUtility::getItemParamFromUID(equip.UID.ptr(), sItemManager::STORAGE_FILLTER_TYPE_ALL);
                    if (pParam != nullptr) {
                        mpUIMockUp->changeEquip(pParam);
                    } else {
                        mpUIMockUp->removeEquip(slot);
                    }
                }
            }
        }
        mpGUIPresetEquip->setLoading(!mpUIMockUp->isComplete());
    }
}

void uGUICharacter::updateHpGauge() {
    const cContextInstHm* pContext = getContextOrigin();
    if (pContext == nullptr) {
        pContext = getContext();
    }
    const nJobParam::cHumanBaseInfo* pBaseInfo = getBaseInfo(pContext);
    if (pBaseInfo == nullptr) {
        return;
    }
    const f32 msg_interval = 8.0f;
    if (mEquip.mHp != pBaseInfo->getFinalMaxHP()) {
        const bool isCharge = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_HP_UP);
        const MtColor color = isCharge ? sGUIExt::FONT_COLOR_CHARGE_COURSE : mEquip.mGauge.mHpDefColor;
        const f32 hp_max = pBaseInfo->getFinalMaxHP();
        setObjectMessage(mEquip.mGauge.mpObjMsgHp, getMenuCmnMsg(11), 0, false);
        setStatusGauge(mEquip.mGauge.mpObjPolyHp, nullptr, hp_max, hp_max, true);
        mTempStr.format("%d", static_cast<s32>(hp_max));
        setObjectMessage(mEquip.mGauge.mpObjMsgHpVal, mTempStr.ptr(), 0, false);
        mTempStr.format("/%d", static_cast<s32>(hp_max));
        setObjectMessageColor(mEquip.mGauge.mpObjMsgHpMax, mTempStr.ptr(), color, 0, false);
        cGUIUtility::setVisible(mEquip.mGauge.mpObjPolyHpPain, false);
        setMessageHorizontalInterval(mEquip.mGauge.mpObjMsgHpVal, mEquip.mGauge.mpObjMsgHpMax, msg_interval, false);
        mEquip.mHp = hp_max;
    }
    if (mEquip.mStamina != pBaseInfo->getFinalMaxStamina()) {
        const bool isCharge = sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STAMINA_UP) || sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_PL_PAWN_STAMINA_UP);
        const MtColor color = isCharge ? sGUIExt::FONT_COLOR_CHARGE_COURSE : mEquip.mGauge.mHpDefColor;
        const f32 stamina_max = pBaseInfo->getFinalMaxStamina();
        setObjectMessage(mEquip.mGauge.mpObjMsgStamina, getMenuCmnMsg(12), 0, false);
        setStatusGauge(mEquip.mGauge.mpObjPolyStamina, nullptr, stamina_max, stamina_max, true);
        mTempStr.format("%d", static_cast<s32>(stamina_max));
        setObjectMessage(mEquip.mGauge.mpObjMsgStaminaVal, mTempStr.ptr(), 0, false);
        mTempStr.format("/%d", static_cast<s32>(stamina_max));
        setObjectMessageColor(mEquip.mGauge.mpObjMsgStaminaMax, mTempStr.ptr(), color, 0, false);
        setMessageHorizontalInterval(mEquip.mGauge.mpObjMsgStaminaVal, mEquip.mGauge.mpObjMsgStaminaMax, msg_interval, false);
        mEquip.mStamina = stamina_max;
    }
}

void uGUICharacter::updateEquipSelect() {
    if (mpGUIPopItemSel == nullptr) {
        setFlowId(FLOW_EQUIP);
        return;
    }
    const u32 result = mpGUIPopItemSel->getSelectResult();
    cItemParam* pParam = mpGUIPopItemSel->getSelectedItem();
    switch (result) {
    case uGUIPopItemSelect::SELECT_NONE: {
        mSelectItemParam.init(0);
        if (pParam != nullptr) {
            mSelectItemParam.copyParam(pParam);
        }
        const bool isCompare = !mIsMirage;
        setupItemDetail(&mSelectItemParam, mEquip.mSlotNo, isCompare);
        if (mpUIMockUp != nullptr && mpUIMockUp->isEnable()) {
            if (pParam != mpSelectEquipPrev) {
                mpUIMockUp->resetEquip();
                if (pParam != nullptr) {
                    mpUIMockUp->changeEquip(pParam);
                }
            }
            mpSelectEquipPrev = pParam;
        }
        break;
    }
    case uGUIPopItemSelect::SELECT_DECIDE:
        if (mEquip.mSelectPos < 17u) {
            setFlowId(FLOW_EQUIP_WAIT);
            if (pParam != nullptr) {
                setEquip(mpGUIPopItemSel->getBagType(), nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos], pParam, false);
            } else {
                const u32 slot_no = nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos];
                const u8 equip_type = getEquipType();
                const nCharacterData::ITEM_BAG_TYPE bag_type = mpGUIPopItemSel->getSelectBagType();
                sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bag_type);
                if (pBag != nullptr) {
                    setEquip(bag_type, slot_no, const_cast<cItemParam*>(mEquipData.getEquipParam(slot_no, equip_type, false)), true);
                }
            }
        }
        if (mpGUIPopItemSel != nullptr) {
            mpGUIPopItemSel->exitGUI();
        }
        mpGUIPopItemSel = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        break;
    case uGUIPopItemSelect::SELECT_CANCEL:
        if (mpGUIPopItemSel != nullptr) {
            mpGUIPopItemSel->exitGUI();
        }
        mpGUIPopItemSel = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        setFlowId(FLOW_EQUIP);
        break;
    }
}

void uGUICharacter::updateEquipWait() {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mpEquipList != nullptr) {
        return;
    }
    
    cEquipData* pEquipData = getEquipData();
    
    {
        EquipJobItemVec& list = (mMode == 0)
            ? static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangeEquipJobItemListRef()
            : static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangePawnEquipJobItemListRef();
        for (u32 i = 0; i < list.length(); i++) {
            const CDataEquipJobItem* pItem = list[i];
            if (pItem != nullptr) {
                pEquipData->setArrowEquip(static_cast<nCharacterData::ARROW_EQUIP>(pItem->m_ucEquipSlotNo), pItem->m_unJobItemID);
            }
        }
        list.deleteAll(true);
    }
    
    {
        S2CCharacterEquipInfoVec& list = (mMode == 0)
            ? static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangeEquipListRef()
            : static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getChangePawnEquipListRef();
        for (u32 i = 0; i < list.length(); i++) {
            const CDataS2CCharacterEquipInfo* pInfo = list[i];
            if (pInfo != nullptr) {
                const u8 equipType = (pInfo->m_ucEquipType == 1) ? 0 : 1;
                cItemParam* pItem = cGUIUtility::getItemParamFromUID(pInfo->m_wstrEquipItemUID, sItemManager::STORAGE_FILLTER_TYPE_ALL);
                if (pItem != nullptr) {
                    pEquipData->setEquip(pInfo->m_ucEquipCategory, equipType, pItem);
                } else {
                    cItemParam empty;
                    pEquipData->setEquip(pInfo->m_ucEquipCategory, equipType, &empty);
                }
            }
        }
        list.deleteAll(true);
    }
    
    if (mMode == 1) {
        cContextInstHm* pContext = const_cast<cContextInstHm*>(getContext());
        cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(pContext);
        if (pPlInfo != nullptr) {
            pPlInfo->calcStatus(cContextInterface::getJob(pContext));
        }
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isMyRoomStage()) {
            uStageMyRoom* pStage = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageMyRoom();
            if (pStage != nullptr) {
                pStage->copyItemParam(pContext, false, mMain.mPawnId);
            }
        }
    }
    
    setFlowId(FLOW_EQUIP_INIT);
}

void uGUICharacter::updateJob() {
    if (mIsUpdateWait) {
        setupJob();
    } else {
        mJob.mJobCtrl.uGUIBase::cScrollList::update(getDeltaTime());
        (&mJob.mList[0].mIcon)->update();
        (&mJob.mList[1].mIcon)->update();
        (&mJob.mList[2].mIcon)->update();
        (&mJob.mList[3].mIcon)->update();
        (&mJob.mList[4].mIcon)->update();
        (&mJob.mList[5].mIcon)->update();
        (&mJob.mList[6].mIcon)->update();
        (&mJob.mList[7].mIcon)->update();
        (&mJob.mList[8].mIcon)->update();
        (&mJob.mList[9].mIcon)->update();
        (&mOrb.mJobList[0].mIcon)->update();
        (&mOrb.mJobList[1].mIcon)->update();
        (&mOrb.mJobList[2].mIcon)->update();
        (&mOrb.mJobList[3].mIcon)->update();
        (&mOrb.mJobList[4].mIcon)->update();
        (&mOrb.mJobList[5].mIcon)->update();
        (&mOrb.mJobList[6].mIcon)->update();
        (&mOrb.mJobList[7].mIcon)->update();
        (&mOrb.mJobList[8].mIcon)->update();
        (&mOrb.mJobList[9].mIcon)->update();
        mOrb.mPage.uGUIBase::cReferenceUINumPager::update();
    }
}

void uGUICharacter::updateItemDetail() {
    bool isMouseOver = false;
    switch (mFlowId) {
    case FLOW_EQUIP:
        if (mpMouseCtrl != nullptr && mpMouseCtrl->isMouseOver()) {
            const s32 pos = mpMouseCtrl->getMouseOverPos();
            if (pos >= 0 && pos < 17u) {
                const u32 slot_no = nGUIExt::EQUIP_SLOT_TABLE[pos];
                const nCharacterData::EQUIP_TYPE eq_type = getEquipType();
                switch (slot_no) {
                case nCharacterData::EQUIP_SLOT_JOB_ITEM_A:
                case nCharacterData::EQUIP_SLOT_JOB_ITEM_B:
                    setupItemDetail(mEquipData.getEquip(slot_no, eq_type, false), slot_no, false);
                    isMouseOver = true;
                    break;
                default: {
                    cItemParam* pParam = const_cast<cItemParam*>(mEquipData.getEquipParam(slot_no, eq_type, false));
                    if (pParam != nullptr && pParam->getItemNo() != 0) {
                        setupItemDetail(pParam, slot_no, false);
                        isMouseOver = true;
                    }
                    break;
                }
                }
            }
        }
        break;
    case FLOW_EQUIP_SELECT:
        if (mpGUIPopItemSel != nullptr) {
            cItemParam* pParam = mpGUIPopItemSel->getMouseOverItem();
            if (pParam != nullptr) {
                if (pParam->getItemNo() != 0) {
                    setupItemDetail(pParam, mEquip.mSlotNo, true);
                    isMouseOver = true;
                }
            }
        }
        break;
    }
    if (!isMouseOver) {
        if (mSelectItemParam.getItemNo() != 0) {
            const bool isCompare = !mIsMirage && mFlowId == FLOW_EQUIP_SELECT;
            setupItemDetail(&mSelectItemParam, mEquip.mSlotNo, isCompare);
        } else {
            hideItemDetail();
        }
    }
}

void uGUICharacter::updateSkillInfo() {
    bool isMouseOver = false;
    cControl* pCtrl = mSkill.mSkillCtrl.getCtrl();
    if (pCtrl && pCtrl->isMouseOver()) {
        const s32 pos = pCtrl->getMouseOverPos();
        if (pos >= 0 && pos < mSkill.mSkillCtrl.length()) {
            cSkillInfo* pInfo = getSkillInfo(pos);
            isMouseOver = true;
            if (pInfo && pInfo->mId && pInfo != mpDrawSkillInfoPtr) {
                setupSkillInfo(pInfo);
            }
        }
    }
    if (mpAbilityCtrl && mpAbilityCtrl->isMouseOver()) {
        const s32 pos = mpAbilityCtrl->getMouseOverPos();
        if (pos >= 0 && pos < 12u) {
            stAbilityItem& item = mSkill.mAbility.mList[pos];
            if (&item != mpDrawSkillInfoPtr) {
                setupAbilityInfo(&item);
            }
            return;
        }
    }
    if (!isMouseOver) {
        if (mpSelectSkillInfo) {
            if (mpDrawSkillInfoPtr != mpSelectSkillInfo) {
                setupSkillInfo(mpSelectSkillInfo);
            }
        } else if (mpSelectAbilityItem) {
            if (mpDrawSkillInfoPtr != mpSelectAbilityItem) {
                setupAbilityInfo(mpSelectAbilityItem);
            }
        } else {
            hideSkillInfo();
        }
    }
}

__attribute__((weak)) void uGUICharacter::setupEquip() {
    DDON_STUB("uGUICharacter::setupEquip")
    /* stub */
}

void uGUICharacter::adjustEquipCursor() {
    const u32 lr_pos = mpListLRCtrl != nullptr ? mpListLRCtrl->getCurrentPos() : 0;
    const u32 ud_pos = mpListUDCtrl != nullptr ? mpListUDCtrl->getCurrentPos() : 0;
    mEquip.mSelectPos = lr_pos == 0 ? ud_pos : ud_pos + 8;
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    for (u32 i = 0; i < 17u; i++) {
        mEquip.mEquip[i].mIcon.setFocus(false);
    }
    hideItemDetail();
    if (mEquip.mSelectPos < 17u) {
        uGUICharacter::stEquipItem& item = mEquip.mEquip[mEquip.mSelectPos];
        if (item.mIsEnable) {
            mEquip.mSlotNo = nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos];
            const nCharacterData::EQUIP_TYPE eq_type = getEquipType();
            const cItemParam* pParam = mEquipData.getEquipParam(mEquip.mSlotNo, eq_type, false);
            mSelectItemParam.init(0);
            if (pParam != nullptr) {
                mSelectItemParam.copyParam(pParam);
            } else {
                mSelectItemParam.setItemNo(mEquipData.getEquip(mEquip.mSlotNo, eq_type, false));
            }
            setupItemDetail(&mSelectItemParam, mEquip.mSlotNo, false);
        }
        item.mIcon.setFocus(true);
        if (!item.mIcon.isDispName()) {
            item.mIcon.setDispMsg(cGUIUtility::getEquipPartsName(mpGMDParameter, mEquip.mSelectPos), true);
        }
    }
}

void uGUICharacter::setupEquipCmd() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
        uGUIPopCmd01* t0 = createPopCmd01(false);
        if ((mpGUIPopCmd = t0) != nullptr) {
            if (mIsEnableMirage) {
                if (!mIsMirage) {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd00), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                } else {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 46u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd00), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                }
                if (mBagType != 1) {
                    uGUIPopCmd01* t1 = mpGUIPopCmd;
                    t1->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd01), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    mCmdResult = 3;
                } else {
                    mCmdResult = 3;
                }
            } else {
                if (mBagType != 1) {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd01), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                }
                mCmdResult = 3;
            }
        }
    } else {
        uGUIPopCmd01* t0 = createPopCmd01(false);
        if ((mpGUIPopCmd = t0) != nullptr) {
            if (mIsEnableMirage) {
                if (!mIsMirage) {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 47u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd00), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                } else {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 46u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd00), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                }
                if (mBagType != 1) {
                    uGUIPopCmd01* t1 = mpGUIPopCmd;
                    t1->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd01), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                    mCmdResult = 3;
                } else {
                    mCmdResult = 3;
                }
            } else {
                if (mBagType != 1) {
                    t0->_addItem(static_cast<uGUIBase*>(this), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, 32u), static_cast<uGUIPopBase::DATA_FUNC>(&::uGUICharacter::callbackCmd01), static_cast<MtObject*>(nullptr), uGUIPopBase::MODE_DEFAULT, -1);
                }
                mCmdResult = 3;
            }
        }
    }
}

void uGUICharacter::setupEquipSelect() {
    const u8 job_id = getJobId();
    const u32 lv = getJobLv();
    const u8 sex_type = getSex() == 0 ? rItemList::SEX_TYPE_MAN : rItemList::SEX_TYPE_WOMAN;
    if (mEquip.mSelectPos < 17u) {
        const u32 slot_no = nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos];
        mpGUIPopItemSel = new (16u) uGUIPopItemSelect;
        const MtVector2 pos = getInstanceScreenPos(getInstance(602, false), getPos());
        mpGUIPopItemSel->setPos(MtVector3(pos, 0.0f));
        mpGUIPopItemSel->setData(mBagType, job_id, lv, sex_type, &mEquipData, slot_no, mEquipSubCtgr, mIsMirage);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUIPopItemSel, getUnitGroup());
        mpGUIPopItemSel->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
    if (mpUIMockUp != nullptr && mpUIMockUp->isEnable()) {
        const u32 type = mIsMirage ? uUIMockUp::RESET_TYPE_VISUAL : uUIMockUp::RESET_TYPE_PERFORMANCE;
        mpUIMockUp->setResetType(type);
        mpUIMockUp->resetEquip();
    }
    mpSelectEquipPrev = nullptr;
}

void uGUICharacter::setupEquipJewelryCtgr() {
    MtTypedArray<nEquipDataJewelry::cJewelryData> list;
    list.setAutoDelete(true);
    mEquipData.getJewelryKindNum(list);
    const u32 slot_no = mEquip.mSelectPos < 17u ? nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos] : nCharacterData::EQUIP_SLOT_JEWELRY1;
    const cItemParam* pParam = mEquipData.getEquipParam(slot_no, nCharacterData::EQUIP_TYPE_PERFORMANCE, false);
    const rItemList::rItemParam* pItemParam = pParam != nullptr ? sItemManager::getInstance()->getItemParam(pParam->getItemNo()) : nullptr;
    const rItemList::rItemParam::EQUIP_SUB_CATEGORY select_category = pItemParam != nullptr ? pItemParam->getEquipSubCategory() : rItemList::rItemParam::EQUIP_SUB_CATEGORY_MAX;
    const rItemList::rItemParam::EQUIP_SUB_CATEGORY category_common = rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_COMMON;
    mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
    mpGUISystemMsg->setMode(uGUISystemMsg::MODE_LIST);
    mTempStr.format(getMsg(55), mEquipData.getJewelrySlotNum());
    mpGUISystemMsg->setText(mTempStr.ptr(), -1);
    static const u32 msg_id[4] = { 1, 2, 3, 0 };
    s32 default_select = 0;
    for (u32 i = 0; i < 4; i++) {
        const rItemList::rItemParam::EQUIP_SUB_CATEGORY category = equip_sub_category_table[i];
        const u32 num = getEquipJewelryNum(list, category);
        const u32 max = category == category_common ? mEquipData.getJewelrySlotNum() : sItemManager::getInstance()->getJewelryEquipLimit(category);
        mTempStr.format(getMsg(56), getJewelryCtgrMsg(msg_id[i]), num, max);
        mpGUISystemMsg->addChoiceInfo(mTempStr.ptr(), 0, nHuman::JOB_ID_NONE, -1, true);
        if (num >= max && !(select_category == category || (select_category == rItemList::rItemParam::EQUIP_SUB_CATEGORY_NONE && category == category_common))) {
            mpGUISystemMsg->setChoiceEnable(i, false, -1);
        }
        if (select_category == category || (select_category == rItemList::rItemParam::EQUIP_SUB_CATEGORY_NONE && category == category_common)) {
            default_select = i;
        }
    }
    mpGUISystemMsg->setCancelChoicePos(-1, -1);
    mpGUISystemMsg->setDefaultChoicePos(default_select, -1);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
    mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUICharacter::setupPreset() {
    mpGUIPresetEquip = new (16u) uGUIPresetEquip;
    const MtVector2 pos = getInstanceScreenPos(getInstance(603, false), MtVector3::Zero);
    mpGUIPresetEquip->setPos(MtVector3(pos.x, pos.y, 0.0f));
    mpGUIPresetEquip->setBasePointerPriority(getNextBasePointerPriority(), 0);
    const u32 pawn_id = mMode == MODE_PAWN ? mMain.mPawnId : 0;
    mpGUIPresetEquip->setData(getContext(), pawn_id, getSex(), getHeight(), mIsMirage);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUIPresetEquip, getUnitGroup());
    mpGUIPresetEquip->setBasePointerPriority(getNextBasePointerPriority(), 0);
}

void uGUICharacter::setupResist() {
    setProcess(14);
    setObjectMessage(mResist.mpObjMsgResist, getMsg(31), 0, false);
    setObjectMessage(mResist.mpObjMsgDetail, getMsg(57), 0, false);
    mResist.mListCtrl.clearInfo();
    mResist.mListCtrl.clear();
    static const u32 resist_msg_id[55] = {
        74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 217, 218, 95, 96, 97, 98, 99, 100, 101, 102, 103, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67
    };
    s32 list_pos = 0;
    for (u32 i = 0; i < 55; i++) {
        const s32 val = mResist.mVal[i];
        if (val != 0) {
            cResistInfo* pInfo = new (16u) cResistInfo();
            pInfo->mTopPos = static_cast<f32>(list_pos);
            pInfo->mBottomPos = static_cast<f32>(list_pos) + static_cast<f32>(mVar.mParam_list_y);
            pInfo->mId = i;
            pInfo->mMsgId = resist_msg_id[i];
            pInfo->mVal = val;
            mResist.mListCtrl.addInfo(pInfo);
            list_pos += mVar.mParam_list_y;
        }
    }
    {
        MtTypedArray<nEquipAbilityInfo::cEquipAbilityData> list;
        mEquipData.getItemAbilityData(list);
        for (u32 i = 0; i < list.length(); i++) {
            const nEquipAbilityInfo::cEquipAbilityData* pData = list.at(i);
            if (pData != nullptr) {
                cResistInfo* pInfo = new (16u) cResistInfo();
                pInfo->mTopPos = static_cast<f32>(list_pos);
                pInfo->mBottomPos = static_cast<f32>(list_pos) + static_cast<f32>(mVar.mParam_list_y);
                pInfo->mId = pData->getID();
                pInfo->mVal = pData->getLv();
                pInfo->mIsAbility = true;
                mResist.mListCtrl.addInfo(pInfo);
                list_pos += mVar.mParam_list_y;
            }
        }
    }
    mResist.mListCtrl.setupList(mResist.mpInstAnimMask, 4, 5, 6, 0, 0.0f, true);
}

__attribute__((weak)) void uGUICharacter::setupJob() {
    DDON_STUB("uGUICharacter::setupJob")
    /* stub */
}

void uGUICharacter::eventAdjustPage() {
    if (mFlowId != 11) {
        return;
    }
    if (mpPageCtrl != nullptr) {
        const u32 pos = mpPageCtrl->getCurrentPos();
        if (mOrb.mpInstNullOrb[0] != nullptr) {
            mOrb.mpInstNullOrb[0]->cGUIInstance::setVisible(pos == 0);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mOrb.mpInstNullOrb[0]), pos == 0);
        } else {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(nullptr), pos == 0);
        }
        if (mOrb.mpInstNullOrb[1] != nullptr) {
            mOrb.mpInstNullOrb[1]->cGUIInstance::setVisible(pos == 1);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mOrb.mpInstNullOrb[1]), pos == 1);
        } else {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(nullptr), pos == 1);
        }
        mOrb.mPage.mNum = static_cast<s32>(pos);
        mOrb.mPage.changeString();
    } else {
        if (mOrb.mpInstNullOrb[0] != nullptr) {
            mOrb.mpInstNullOrb[0]->cGUIInstance::setVisible(true);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mOrb.mpInstNullOrb[0]), true);
        } else {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(nullptr), true);
        }
        if (mOrb.mpInstNullOrb[1] != nullptr) {
            mOrb.mpInstNullOrb[1]->cGUIInstance::setVisible(false);
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mOrb.mpInstNullOrb[1]), false);
        } else {
            cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(nullptr), false);
        }
        mOrb.mPage.mNum = 0;
        mOrb.mPage.changeString();
    }
}

__attribute__((weak)) void uGUICharacter::setupSkill() {
    DDON_STUB("uGUICharacter::setupSkill")
    /* stub */
}

void uGUICharacter::adjustSkillCursor() {
    const u32 lr_pos = (mpListLRCtrl != nullptr) ? mpListLRCtrl->getCurrentPos() : 0;
    hideSkillInfo();
    if (mpListLRCtrl != nullptr) {
        mpListLRCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    if (mpAbilityCtrl != nullptr) {
        mpAbilityCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
    }
    mSkill.mSkillCtrl.setEnableKey(false);
    mSkill.mSkillCtrl.setAutoDispPointer(false);
    mSkill.mSkillCtrl.clearCursorFocus();
    for (u32 i = 0; i < stSkill::list_num; ++i) {
        mSkill.mList[i].mIcon.setFocus(false);
    }
    for (u32 i = 0; i < stAbility::list_num; ++i) {
        mSkill.mAbility.mList[i].mIcon.setFocus(false);
    }
    switch (lr_pos) {
    case 0:
        if (mSkill.mAbility.mNum != 0 && mpListLRCtrl != nullptr) {
            mpListLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        mSkill.mSkillCtrl.setEnableKey(true);
        mSkill.mSkillCtrl.setAutoDispPointer(true);
        mSkill.mSkillCtrl.setListPos(false);
        mpSelectSkillInfo = getSkillInfo();
        setupSkillInfo(mpSelectSkillInfo);
        break;
    case 1:
        if (mpAbilityCtrl != nullptr) {
            if (mpAbilityCtrl->getCurrentColumn() == 0 && mpListLRCtrl != nullptr) {
                mpListLRCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
            }
            mpAbilityCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
        }
        {
            const u32 select = (mpAbilityCtrl != nullptr) ? mpAbilityCtrl->getCurrentPos() : 0;
            if (select < stAbility::list_num) {
                stAbilityItem& item = mSkill.mAbility.mList[select];
                item.mIcon.setFocus(true);
                mpSelectAbilityItem = &item;
                setupAbilityInfo(&item);
            }
        }
        break;
    }
}

__attribute__((weak)) void uGUICharacter::setupMoney() {
    DDON_STUB("uGUICharacter::setupMoney")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupCraft() {
    DDON_STUB("uGUICharacter::setupCraft")
    /* stub */
}

void uGUICharacter::moveInput() {
    cControl* v10_4;
    switch (mFlowId - 4u) {
        case 0:
        {
            mMain.mClose.execute();
            if (mpTabCtrl == nullptr) {
                goto region_9f793e;
            } else {
                mpTabCtrl->execute();
                goto region_9f793e;
            }
            break;
        }
        case 6:
        {
            mMain.mClose.execute();
            if (mpTabCtrl == nullptr) {
                goto region_9f79ad;
            } else {
                mpTabCtrl->execute();
                goto region_9f79ad;
            }
            break;
        }
        case 7:
        {
            mMain.mClose.execute();
            if (mpTabCtrl == nullptr) {
                goto region_9f79dc;
            } else {
                mpTabCtrl->execute();
                goto region_9f79dc;
            }
            break;
        }
        case 8:
        {
            mMain.mClose.execute();
            if (mpTabCtrl != nullptr) {
                mpTabCtrl->execute();
            }
            break;
        }
        case 9:
        {
            mMain.mClose.execute();
            v10_4 = mpTabCtrl;
            goto region_9f797b;
        }
        case 10:
        {
            mMain.mClose.execute();
            v10_4 = mpTabCtrl;
            goto region_9f797b;
        }
        default:
        {
            goto region_9f7a56;
        }
    }
    if (mpListLRCtrl != nullptr) {
        mpListLRCtrl->execute();
    }
    if (mpAbilityCtrl != nullptr) {
        mpAbilityCtrl->execute();
    }
    mSkill.mSkillCtrl.executeCtrl();
    goto region_9f7a56;
    region_9f79dc:;
    if (mpPageCtrl != nullptr) {
        mpPageCtrl->execute();
    }
    mJob.mJobCtrl.executeCtrl();
    mOrb.mPage.execute();
    goto region_9f7a56;
    region_9f79ad:;
    mResist.mListCtrl.executeCtrl();
    goto region_9f7a56;
    region_9f793e:;
    if (mpListLRCtrl != nullptr) {
        mpListLRCtrl->execute();
    }
    if (mpListUDCtrl != nullptr) {
        mpListUDCtrl->execute();
    }
    if (mpSubMenuCtrl != nullptr) {
        mpSubMenuCtrl->execute();
    }
    v10_4 = mpMouseCtrl;
    region_9f797b:;
    if (v10_4 != nullptr) {
        v10_4->execute();
    }
    region_9f7a56:;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
}

void uGUICharacter::moveEvent() {
    const u32 input_event = getInputEvent();
    if (mSkill.mSkillCtrl.moveEvent()) {
        adjustSkillCursor();
    } else if (mResist.mListCtrl.moveEvent()) {
        adjustResistCursor();
    } else if (mJob.mJobCtrl.moveEvent()) {
    } else {
        switch (input_event) {
        case INPUTEVENT_DECIDE:
            if (mFlowId == FLOW_EQUIP) {
                u32 next_flow = FLOW_EQUIP_SELECT;
                if (mEquip.mSelectPos < sizeof(nGUIExt::EQUIP_SLOT_TABLE) / sizeof(nGUIExt::EQUIP_SLOT_TABLE[0])) {
                    const u32 slot_no = nGUIExt::EQUIP_SLOT_TABLE[mEquip.mSelectPos];
                    switch (slot_no) {
                    case nCharacterData::EQUIP_SLOT_JEWELRY1:
                    case nCharacterData::EQUIP_SLOT_JEWELRY2:
                    case nCharacterData::EQUIP_SLOT_JEWELRY3:
                    case nCharacterData::EQUIP_SLOT_JEWELRY4:
                    case nCharacterData::EQUIP_SLOT_JEWELRY5:
                        next_flow = FLOW_EQUIP_JEWELRY_CTGR;
                        break;
                    }
                }
                setFlowId(next_flow);
            }
            break;
        case INPUTEVENT_CANCEL:
            eventCancel();
            break;
        case INPUTEVENT_SUB_MENU:
            eventSubMenu();
            break;
        case INPUTEVENT_ADJUST_CURSOR:
            eventAdjustCursor();
            break;
        case INPUTEVENT_ADJUST_TAB:
            eventAdjustTab();
            break;
        case uGUIBase::INPUTEVENT_NUMPAGER_CLICK_L:
        case uGUIBase::INPUTEVENT_NUMPAGER_CLICK_R:
        case INPUTEVENT_ADJUST_PAGE:
            eventAdjustPage();
            break;
        }
    }
}

void uGUICharacter::eventAdjustTab() {
    const u32 select = mpTabCtrl != nullptr ? mpTabCtrl->getCurrentPos() : 0;
    if (select <= 4) {
        switch (mMain.mTabTable[select]) {
        case 1:
            if (mpListLRCtrl != nullptr) {
                mpListLRCtrl->resetItemNum(2, nullptr, 0);
            }
            if (mpListUDCtrl != nullptr) {
                mpListUDCtrl->resetItemNum(8, nullptr, 0);
            }
            setFlowId(4);
            break;
        case 2:
            setFlowId(10);
            break;
        case 3:
            setFlowId(11);
            break;
        case 4:
            if (mpListLRCtrl != nullptr) {
                mpListLRCtrl->resetItemNum(2, nullptr, 0);
            }
            setFlowId(12);
            break;
        case 5:
            setFlowId(13);
            break;
        case 6:
            setFlowId(14);
            break;
        }
    }
    adjustTab();
}

u32 uGUICharacter::evCtrlDummy(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    setInputEvent(0u);
    return 0;
}

void uGUICharacter::setupMainData() {
    setObjectMessage(mMain.mpObjMsgTitle, getMsg(40), 0, false);
    setObjectMessage(mMain.mpObjMsgSubTitle, getMsg(0), 0, false);
    setMessageHorizontalInterval(mMain.mpObjMsgTitle, mMain.mpObjMsgSubTitle, 8.0f, true);
    const u8 job_id = getJobId();
    const u32 job_index = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(job_id));
    const u32 lv = getJobLv();
    if (mMode == 0) {
        cGUIUtility::setCurrentFrame(mMain.mpObjTexEmblem, 0.0f, true);
    } else if (mMode == 1) {
        cGUIUtility::setCurrentFrame(mMain.mpObjTexEmblem, 1.0f, true);
    }
    setupTempStrName();
    setObjectMessage(mMain.mpObjMsgName, mTempStr, 0, false);
    setObjectMessage(mMain.mpObjMsgJobName, static_cast<sGUIExt*>(sGUI::getInstance())->getJobName(job_id), 0, false);
    mMain.mJobIcon.set(job_id);
    setObjectMessage(mMain.mpObjMsgLv, getCmnMsg(21), 0, false);
    mTempStr.format("%d", lv);
    setObjectMessage(mMain.mpObjMsgLvVal, mTempStr, 0, false);
    setObjectMessage(mMain.mpObjMsgAverage, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 113), 0, false);
    mTempStr.format("%d", cContextInterface::getContextEquipConst(getContext()).getItemRankAverage());
    setObjectMessage(mMain.mpObjMsgAverageVal, mTempStr, 0, false);
    mMain.mTabNum = 0;
    if (mMode == 0) {
        mMain.mTabTable[mMain.mTabNum++] = 1;
        mMain.mTabTable[mMain.mTabNum++] = 2;
        mMain.mTabTable[mMain.mTabNum++] = 3;
        mMain.mTabTable[mMain.mTabNum++] = 4;
        mMain.mTabTable[mMain.mTabNum++] = 5;
        mMain.mTab.setTabMessage(0, getMsg(1));
        mMain.mTab.setTabMessage(1, getMsg(2));
        mMain.mTab.setTabMessage(2, getMsg(3));
        mMain.mTab.setTabMessage(3, getMsg(4));
        mMain.mTab.setTabMessage(4, getMsg(5));
    } else if (mMode == 1) {
        mMain.mTabTable[mMain.mTabNum++] = 1;
        mMain.mTabTable[mMain.mTabNum++] = 2;
        mMain.mTabTable[mMain.mTabNum++] = 3;
        mMain.mTabTable[mMain.mTabNum++] = 4;
        mMain.mTabTable[mMain.mTabNum++] = 6;
        mMain.mTab.setTabMessage(0, getMsg(1));
        mMain.mTab.setTabMessage(1, getMsg(2));
        mMain.mTab.setTabMessage(2, getMsg(3));
        mMain.mTab.setTabMessage(3, getMsg(4));
        mMain.mTab.setTabMessage(4, getMsg(11));
    }
    mMain.mTab.setVisibleTabMax(mMain.mTabNum);
    if (mpUIMockUp != nullptr && mpUIMockUp->isEnable()) {
        if (mMode == 0) {
            mpUIMockUp->setupMyPlayerModel();
        } else {
            mpUIMockUp->setupPawnModelContext(getContext());
        }
    }
    adjustTab();
}

void uGUICharacter::requestServer(u32 next_flow_id) {
    if (mFlowId != FLOW_SERVER_WAIT) {
        setFlowId(FLOW_SERVER_WAIT);
    }
    mFlowIdNext = next_flow_id;
    if (isRequest(REQ_FLAG_GET_MY_PAWN_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetMyPawnList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_MYPAWN_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetMyPawnList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetMyPawnList);
            mServerCommandStatus = cNetGameServer::COM_GET_MYPAWN_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetMyPawnList);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_MY_PAWN_DATA)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetMyPawnData);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_MYPAWN_DATA;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetMyPawnData);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetMyPawnData);
            mServerCommandStatus = cNetGameServer::COM_GET_MYPAWN_DATA;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetMyPawnData);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_PAWN_SCORE)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPawnScore);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_PAWN_TOTAL_SCORE;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPawnScore);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPawnScore);
            mServerCommandStatus = cNetGameServer::COM_GET_PAWN_TOTAL_SCORE;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPawnScore);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_EQUIP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetEquip);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_CHARACTER_EQUIP_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetEquip);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetEquip);
            mServerCommandStatus = cNetGameServer::COM_GET_CHARACTER_EQUIP_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetEquip);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_SET_EQUIP_JOB_ITEM)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestSetEquipJobItem);
            mServerCommandStatusRsv = cNetGameServer::COM_CHANGE_CHARACTER_EQUIP_JOB_ITEM;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackSetEquipJobItem);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestSetEquipJobItem);
            mServerCommandStatus = cNetGameServer::COM_CHANGE_CHARACTER_EQUIP_JOB_ITEM;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackSetEquipJobItem);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_PAWN_EQUIP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPawnEquip);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_PAWN_EQUIP_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPawnEquip);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPawnEquip);
            mServerCommandStatus = cNetGameServer::COM_GET_PAWN_EQUIP_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPawnEquip);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_SET_PAWN_EQUIP_JOB_ITEM)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestSetPawnEquipJobItem);
            mServerCommandStatusRsv = cNetGameServer::COM_CHANGE_PAWN_EQUIP_JOB_ITEM;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackSetPawnEquipJobItem);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestSetPawnEquipJobItem);
            mServerCommandStatus = cNetGameServer::COM_CHANGE_PAWN_EQUIP_JOB_ITEM;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackSetPawnEquipJobItem);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_CRAFT_PROGRESS_LIST)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetCraftProgressList);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_CRAFT_PROGRESS_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetCraftProgressList);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetCraftProgressList);
            mServerCommandStatus = cNetGameServer::COM_GET_CRAFT_PROGRESS_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetCraftProgressList);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_JOB_ORB_TREE_INFO)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetJobOrbTreeInfo);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetJobOrbTreeInfo);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetJobOrbTreeInfo);
            mServerCommandStatus = cNetGameServer::COM_GET_JOB_ORB_TREE_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetJobOrbTreeInfo);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else if (isRequest(REQ_FLAG_GET_PRESET_EQUIP)) {
        if (isRequestServerMove()) {
            mpServerRequestFuncRsv = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPresetEquip);
            mServerCommandStatusRsv = cNetGameServer::COM_GET_EQUIP_PRESET_LIST;
            mpServerSuccessFuncRsv = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPresetEquip);
            mpServerFailedFuncRsv = nullptr;
        } else {
            mpServerRequestFunc = static_cast<ServerRequestFunc>(&uGUICharacter::requestGetPresetEquip);
            mServerCommandStatus = cNetGameServer::COM_GET_EQUIP_PRESET_LIST;
            mpServerSuccessFunc = static_cast<ServerSuccessCallBack>(&uGUICharacter::callbackGetPresetEquip);
            mpServerFailedFunc = nullptr;
            mServerRno = SERVERRNO_INIT;
            mServerResult = SERVER_RESULT_NONE;
        }
    } else {
        setFlowId(next_flow_id);
    }
}

void uGUICharacter::setupEquipData() {
    mEquipData.init();
    mEquipData.copyEquipData(getEquipData());
    mTempStr.format("%d", mEquipData.getItemRankAverage());
    setObjectMessage(mMain.mpObjMsgAverageVal, mTempStr.ptr(), 0, false);
    const u32 job_id = getJobId();
    const u32 jewelry_num = mEquipData.getJewelrySlotNum();
    setInstanceVisible(mEquip.mpInstAnimMirage, mIsEnableMirage);
    cGUIUtility::setCurrentFrame(mEquip.mpInstAnimMirage, mIsMirage ? 1.0f : 0.0f, true);
    for (u32 i = 0; i < 17u; i++) {
        uGUICharacter::stEquipItem& item = mEquip.mEquip[i];
        const u32 slot_no = nGUIExt::EQUIP_SLOT_TABLE[i];
        item.mIsMirageSlot = isMirageSlot(slot_no);
        if (mIsMirage) {
            item.mIsEnable = item.mIsMirageSlot;
        } else {
            item.mIsEnable = cGUIUtility::isEnableEquipIcon(slot_no, job_id, jewelry_num);
        }
    }
    mEquip.mParam[PARAM_JOB_00].mVal = 0;
    mEquip.mParam[PARAM_JOB_01].mVal = 0;
    mEquip.mStatus.mAtk = mEquipData.getAttack();
    mEquip.mStatus.mMAtk = mEquipData.getMagicAttack();
    const cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(getContext());
    if (pPlInfo != nullptr) {
        mEquip.mStatus.mAtkBase = pPlInfo->getAttackUI();
        mEquip.mStatus.mDef = pPlInfo->getDefenseTotal();
        mEquip.mStatus.mMatkBase = pPlInfo->getMgcAttackUI();
        mEquip.mStatus.mMDef = pPlInfo->getMgcDefenseTotal();
        mEquip.mParam[PARAM_POWER].mVal = pPlInfo->getStrengthTotal();
        mEquip.mParam[PARAM_CHANCE].mVal = pPlInfo->getDownPowerTotal();
        mEquip.mParam[PARAM_TIRED].mVal = pPlInfo->getShakePowerTotal();
        mEquip.mParam[PARAM_KO].mVal = pPlInfo->getStanPowerTotal();
        mEquip.mParam[PARAM_ENDURANCE].mVal = pPlInfo->getConstitutionTotal();
        mEquip.mParam[PARAM_HEAL].mVal = pPlInfo->getGutsTotal();
        mResist.mVal[ELEMENT_FIRE] = pPlInfo->getFireResistTotal();
        mResist.mVal[ELEMENT_ICE] = pPlInfo->getIceResistTotal();
        mResist.mVal[ELEMENT_THUNDER] = pPlInfo->getThunderResistTotal();
        mResist.mVal[ELEMENT_HOLY] = pPlInfo->getHolyResistTotal();
        mResist.mVal[ELEMENT_DARK] = pPlInfo->getDarkResistTotal();
        mResist.mVal[RESIST_FIRE] = pPlInfo->getSpreadResistTotal();
        mResist.mVal[RESIST_ICE] = pPlInfo->getFreezeResistTotal();
        mResist.mVal[RESIST_THUNDER] = pPlInfo->getShockResistTotal();
        mResist.mVal[RESIST_HOLY] = pPlInfo->getAbsorbResistTotal();
        mResist.mVal[RESIST_DARK] = pPlInfo->getDarkElmResistTotal();
        mResist.mVal[RESIST_POISON] = pPlInfo->getPoisonResistTotal();
        mResist.mVal[RESIST_SLOW] = pPlInfo->getSlowResistTotal();
        mResist.mVal[RESIST_SLEEP] = pPlInfo->getSleepResistTotal();
        mResist.mVal[RESIST_PIYO] = pPlInfo->getStunResistTotal();
        mResist.mVal[RESIST_WATER] = pPlInfo->getWetResistTotal();
        mResist.mVal[RESIST_OIL] = pPlInfo->getOilResistTotal();
        mResist.mVal[RESIST_SEAL] = pPlInfo->getSealResistTotal();
        mResist.mVal[RESIST_CURSE] = pPlInfo->getCurseResistTotal();
        mResist.mVal[RESIST_SOFT] = pPlInfo->getSoftResistTotal();
        mResist.mVal[RESIST_PETRI] = pPlInfo->getStoneResistTotal();
        mResist.mVal[RESIST_GOLD] = pPlInfo->getGoldResistTotal();
        mResist.mVal[RESIST_EROSION] = pPlInfo->getErosionResistTotal();
        mResist.mVal[RESIST_ITEMSEAL] = pPlInfo->getItemSealResistTotal();
        mResist.mVal[RESIST_LOW_FIRE] = pPlInfo->getFireReduceResistTotal();
        mResist.mVal[RESIST_LOW_ICE] = pPlInfo->getIceReduceResistTotal();
        mResist.mVal[RESIST_LOW_THUNDER] = pPlInfo->getThunderReduceResistTotal();
        mResist.mVal[RESIST_LOW_HOLY] = pPlInfo->getHolyReduceResistTotal();
        mResist.mVal[RESIST_LOW_DARK] = pPlInfo->getDarkReduceResistTotal();
        mResist.mVal[RESIST_LOW_ATK] = pPlInfo->getAtkDownResistTotal();
        mResist.mVal[RESIST_LOW_DEF] = pPlInfo->getDefDownResistTotal();
        mResist.mVal[RESIST_LOW_M_ATK] = pPlInfo->getMAtkDownResistTotal();
        mResist.mVal[RESIST_LOW_M_DEF] = pPlInfo->getMDefDownResistTotal();
        if (job_id == nHuman::JOB_ID_01 || job_id == nHuman::JOB_ID_05) {
            mEquip.mParam[PARAM_JOB_00].mVal = pPlInfo->getShieldStaggerTotal();
        }
    }
    mResist.mVal[SAV_POISON] = mEquipData.getPoisonSav();
    mResist.mVal[SAV_SLOW] = mEquipData.getSlowSav();
    mResist.mVal[SAV_SLEEP] = mEquipData.getSleepSav();
    mResist.mVal[SAV_WATER] = mEquipData.getWaterSav();
    mResist.mVal[SAV_OIL] = mEquipData.getOilSav();
    mResist.mVal[SAV_SEAL] = mEquipData.getSealSav();
    mResist.mVal[SAV_SOFT] = mEquipData.getSoftBodySav();
    mResist.mVal[SAV_PETRI] = mEquipData.getStoneSav();
    mResist.mVal[SAV_GOLD] = mEquipData.getGoldSav();
    mResist.mVal[SAV_SPRED] = mEquipData.getSpredSav();
    mResist.mVal[SAV_FREEZE] = mEquipData.getFreezeSav();
    mResist.mVal[SAV_SHOCK] = mEquipData.getShockSav();
    mResist.mVal[SAV_CROSS] = mEquipData.getCrossSav();
    mResist.mVal[SAV_BLIND] = mEquipData.getBlindSav();
    mResist.mVal[SAV_LOW_FIRE] = mEquipData.getFallFireSav();
    mResist.mVal[SAV_LOW_ICE] = mEquipData.getFallIceSav();
    mResist.mVal[SAV_LOW_THUNDER] = mEquipData.getFallThunderSav();
    mResist.mVal[SAV_LOW_HOLY] = mEquipData.getFallSaintSav();
    mResist.mVal[SAV_LOW_DARK] = mEquipData.getFallBlindSav();
    mResist.mVal[SAV_LOW_ATK] = mEquipData.getFallAttackSav();
    mResist.mVal[SAV_LOW_DEF] = mEquipData.getFallDefSav();
    mResist.mVal[SAV_LOW_M_ATK] = mEquipData.getFallMagicSav();
    mResist.mVal[SAV_LOW_M_DEF] = mEquipData.getFallMagicDefSav();
    switch (job_id) {
    case nHuman::JOB_ID_03:
        mEquip.mParam[PARAM_JOB_00].mVal = mEquipData.getArrowNum();
        break;
    case nHuman::JOB_ID_05:
        mEquip.mParam[PARAM_JOB_01].mVal = mEquipData.getTShieldStorageForUI();
        break;
    }
}

u32 uGUICharacter::getJobLv(u32 jobId) {
    u32 b0_8;
    if (jobId == 255) {
        b0_8 = 0;
    } else {
        if (jobId == 0) {
            unsigned int i0_3 = 1;
            b0_8 = 1;
            for (;;) {
                sMenu* t0 = sMenu::getInstance();
                int t1 = t0->mMenuDispStatus.mMenuRno[0];
                if (t1 == 6) {
                    const cContextInstHm* t2 = t0->mMenuDispStatus.mpRefContext;
                    if (t2 != nullptr) {
                        const cContextPlayerInfo* t3 = cContextInterface::getContextPlayerInfo(t2);
                        if (t3 != nullptr) {
                            u32 t5 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(i0_3));
                            if (t3->mJobInfoList.elems[(t5 <= 9u) ? t5 : 0u].mLv_pri != 0) {
                                b0_8 = (b0_8 < t3->mJobInfoList.elems[(t5 <= 9u) ? t5 : 0u].mLv_pri) ? t3->mJobInfoList.elems[(t5 <= 9u) ? t5 : 0u].mLv_pri : b0_8;
                            }
                        }
                    }
                }
                if ((i0_3 + 1u) != 11) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        } else {
            sMenu* t7 = sMenu::getInstance();
            int t8 = t7->mMenuDispStatus.mMenuRno[0];
            if (t8 != 6) {
                b0_8 = 0;
            } else {
                const cContextInstHm* t9 = t7->mMenuDispStatus.mpRefContext;
                if (t9 == nullptr) {
                    b0_8 = 0;
                } else {
                    const cContextPlayerInfo* t10 = cContextInterface::getContextPlayerInfo(t9);
                    if (t10 == nullptr) {
                        b0_8 = 0;
                    } else {
                        u32 t12 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(jobId));
                        b0_8 = t10->mJobInfoList.elems[(t12 <= 9u) ? t12 : 0u].mLv_pri;
                    }
                }
            }
        }
    }
    return b0_8;
}

void uGUICharacter::setupItemDetail(u32 item_id, u32 slot_no, bool isCompare) {
    cItemParam param;
    param.setItemNo(item_id);
    setupItemDetail(&param, slot_no, isCompare);
}

u32 uGUICharacter::callbackCmd00(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 0;
    return 0;
}

u32 uGUICharacter::callbackCmd01(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 1;
    return 0;
}

void uGUICharacter::setEquip(u32 bag_type, u32 slot, cItemParam* pParam, bool isOff) {
    if (slot == 17 || slot == 18) {
        if (pParam == nullptr && !isOff) {
            return;
        }
        const u32 slot_no = (slot == 17) ? 1 : 2;
        mEquipJobItem.deleteAll(true);
        CDataChangeEquipJobItem* pData = new(16u) CDataChangeEquipJobItem();
        if (!isOff) {
            pData->m_wstrEquipJobItemUID = pParam->getUID();
        }
        pData->m_ucEquipSlotNo = static_cast<u8>(slot_no);
        mEquipJobItem.add(pData);
        switch (mMode) {
        case MODE_PLAYER:
            setRequest(REQ_FLAG_SET_EQUIP_JOB_ITEM);
            break;
        case MODE_PAWN:
            setRequest(REQ_FLAG_SET_PAWN_EQUIP_JOB_ITEM);
            break;
        }
        requestServer(FLOW_EQUIP_WAIT);
    } else {
        if (pParam == nullptr) {
            return;
        }
        nGUIItem::cItem item;
        item.setResourceParam(sItemManager::getInstance()->getItemParam(pParam->getItemNo()));
        item.setItemParam(pParam);
        const nCharacterData::EQUIP_TYPE eq_type = getEquipType();
        switch (mMode) {
        case MODE_PLAYER:
            if (!isOff) {
                item.equip(bag_type, slot, eq_type);
            } else {
                item.equipOff(bag_type, slot, eq_type);
            }
            break;
        case MODE_PAWN:
            if (!isOff) {
                item.equipPawn(bag_type, mMain.mPawnId, slot, eq_type);
            } else {
                item.equipPawnOff(bag_type, mMain.mPawnId, slot, eq_type);
            }
            break;
        }
    }
}

void uGUICharacter::setupSkillInfo(uGUICharacter::cSkillInfo* pSkillInfo) {
    if (mpGUIPopSkillInfo == nullptr || pSkillInfo == nullptr) {
        return;
    }
    if (pSkillInfo->mId == 0) {
        mpSelectSkillInfo = nullptr;
        return;
    }
    const u32 job_id = getJobId();
    const nJobParam::cJobInfo* pJobInfo = getJobInfo(job_id);
    const u32 jp = pJobInfo != nullptr ? pJobInfo->getJobPoint() : 0;
    const bool isPlayer = mMode == 0;
    mpGUIPopSkillInfo->setupInfo(pSkillInfo->mIsCustom ? 0 : 1, job_id, pSkillInfo->mId, pSkillInfo->mLv, isPlayer, pSkillInfo->mNeedLv, getJobLv(), pSkillInfo->mNeedJp, jp);
    mpGUIPopSkillInfo->setDraw(true);
    mpDrawSkillInfoPtr = pSkillInfo;
}

void uGUICharacter::setupAbilityInfo(uGUICharacter::stAbilityItem* pAbilityItem) {
    if (mpGUIPopSkillInfo == nullptr || pAbilityItem == nullptr) {
        return;
    }
    const bool isSecret = pAbilityItem->mJobId == 0;
    const nJobParam::cJobInfo* pJobInfo = getJobInfo(isSecret ? getJobId() : pAbilityItem->mJobId);
    const u32 jp = pJobInfo != nullptr ? pJobInfo->getJobPoint() : 0;
    const bool isPlayer = mMode == 0;
    mpGUIPopSkillInfo->setupInfo(2, pAbilityItem->mJobId, pAbilityItem->mId, pAbilityItem->mLv, isPlayer, pAbilityItem->mNeedLv, getJobLv(pAbilityItem->mJobId), pAbilityItem->mNeedJp, jp);
    mpGUIPopSkillInfo->setDraw(true);
    mpDrawSkillInfoPtr = pAbilityItem;
}

void uGUICharacter::setupGainMsg(cGUIObjMessage* pObjMsg, u16 val) {
    if (val != 0) {
        mTempStr.format("+%d", val);
        setObjectMessage(static_cast<cGUIObject*>(pObjMsg), &mTempStr.mStr[0], 0u, false);
        setMessageColor(static_cast<cGUIObject*>(pObjMsg), sGUIExt::FONT_COLOR_STATUS_UP);
    } else {
        mTempStr.format("%d", val);
        setObjectMessage(static_cast<cGUIObject*>(pObjMsg), &mTempStr.mStr[0], 0u, false);
        setMessageColor(static_cast<cGUIObject*>(pObjMsg), sGUIExt::FONT_COLOR_DEFAULT);
    }
}

bool uGUICharacter::requestGetMyPawnList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getMyPawnList();
}

void uGUICharacter::callbackGetMyPawnList() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFEu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetMyPawnData() {
    u32 v0_5 = mMain.mPawnId;
    bool v2_0;
    if (v0_5 != 0) {
        cNetGameServer* v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        u32 v0_2 = v0_4->mMyPawnList.mLength;
        if (v0_2 == 0) {
            v2_0 = false;
        } else {
            MtObject* * v0_3 = v0_4->mMyPawnList.mpArray;
            for (unsigned int i0_0 = 0;;) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 8)) != v0_5) {
                    if ((i0_0 + 1u) < v0_2) {
                        i0_0 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if (v0_3[static_cast<int>(i0_0)] != nullptr) {
                        v2_0 = v0_4->getMyPawnData(static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 12)), false);
                    } else {
                        v2_0 = false;
                    }
                    return v2_0;
                }
            }
            v2_0 = false;
        }
    } else {
        v2_0 = false;
    }
    return v2_0;
}

void uGUICharacter::callbackGetMyPawnData() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFDu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetPawnScore() {
    if (mMain.mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnTotalScore(mMain.mPawnId);
    } else {
        return false;
    }
}

void uGUICharacter::callbackGetPawnScore() {
    mRequestFlag = mRequestFlag & 0xFFFFFFFBu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetEquip() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterEquipList();
}

void uGUICharacter::callbackGetEquip() {
    mRequestFlag = mRequestFlag & 0xFFFFFFF7u;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestSetEquipJobItem() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changeCharacterEquipJobItem(mEquipJobItem);
}

void uGUICharacter::callbackSetEquipJobItem() {
    mRequestFlag = mRequestFlag & 0xFFFFFFEFu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetPawnEquip() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnEquipList(mMain.mPawnId);
}

void uGUICharacter::callbackGetPawnEquip() {
    mRequestFlag = mRequestFlag & 0xFFFFFFDFu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestSetPawnEquipJobItem() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->changePawnEquipJobItem(mMain.mPawnId, mEquipJobItem);
}

void uGUICharacter::callbackSetPawnEquipJobItem() {
    mRequestFlag = mRequestFlag & 0xFFFFFFBFu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetCraftProgressList() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCraftProgressList();
}

void uGUICharacter::callbackGetCraftProgressList() {
    mRequestFlag = mRequestFlag & 0xFFFFFF7Fu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetJobOrbTreeInfo() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getJobOrbTreeList();
}

void uGUICharacter::callbackGetJobOrbTreeInfo() {
    mRequestFlag = mRequestFlag & 0xFFFFFEFFu;
    requestServer(mFlowIdNext);
}

bool uGUICharacter::requestGetPresetEquip() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getEquipPresetList();
}

void uGUICharacter::callbackGetPresetEquip() {
    mIsGetPreset = true;
    mRequestFlag = mRequestFlag & 0xFFFFFDFFu;
    requestServer(mFlowIdNext);
}

const MtDTI& uGUICharacter::getDTI() const {
    return uGUICharacter::DTI;
}

const MtDTI& uGUICharacter::cSkillItem::getDTI() const {
    return uGUICharacter::cSkillItem::DTI;
}

uGUICharacter::stAbility::stAbility() : mpObjMsgCost(nullptr), mpObjMsgCostVal(nullptr), mpObjMsgCostMax(nullptr), mpObjTexGauge(nullptr), mpObjTexGaugeGain(nullptr) {
    mNum = 0;
}

uGUICharacter::stOrb::stOrb() : mpObjMsgTitle(nullptr) {
    for (u32 i = 0; i < 2; i++) {
        mpInstNullOrb[i] = nullptr;
    }
}

uGUICharacter::stEquip::stEquip() : mpInstAnimJob(nullptr), mpInstAnimLoad(nullptr), mpInstAnimMirage(nullptr), mpObjMsgStatus(nullptr), mpObjMsgOffence(nullptr), mpObjMsgDefence(nullptr), mpObjMsgJob(nullptr), mpObjMsgId(nullptr), mpObjMsgIdVal(nullptr), mpObjMsgTallVal(nullptr), mpObjMsgWeightVal(nullptr), mpObjMsgWeightRank(nullptr), mpObjTexMFIcon(nullptr), mpObjTexMockUp(nullptr), mpObjTexMockUpBg(nullptr), mpObjPolyWeightGauge(nullptr), mHp(0.0f), mStamina(0.0f), mSelectPos(0), mSlotNo(0u) {
}

const MtDTI& uGUICharacter::cResistInfo::getDTI() const {
    return uGUICharacter::cResistInfo::DTI;
}

const MtDTI& uGUICharacter::cResistItem::getDTI() const {
    return uGUICharacter::cResistItem::DTI;
}

const MtDTI& uGUICharacter::cJobInfo::getDTI() const {
    return uGUICharacter::cJobInfo::DTI;
}

const MtDTI& uGUICharacter::cJobItem::getDTI() const {
    return uGUICharacter::cJobItem::DTI;
}

const MtDTI& uGUICharacter::cSkillInfo::getDTI() const {
    return uGUICharacter::cSkillInfo::DTI;
}

void uGUICharacter::cSkillInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (!mpItem) {
        return;
    }
    uGUIBase::cReferenceUIBase* t1 = &static_cast<cSkillItem*>(mpItem)->mIcon;
    if (!pCtrl) {
        return;
    }
    pCtrl->addMouseTouchListLight(t1->getInstance(), t1->getMouseOverObject(), pos, -1);
}

const MtDTI& uGUICharacter::cSkillHeaderInfo::getDTI() const {
    return uGUICharacter::cSkillHeaderInfo::DTI;
}

const MtDTI& uGUICharacter::cSkillHeaderItem::getDTI() const {
    return uGUICharacter::cSkillHeaderItem::DTI;
}

inline uGUICharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::MyDTI uGUICharacter::DTI("uGUICharacter", &::uGUIBase::DTI, 33248ul, 0u, 0u);

inline uGUICharacter::cSkillHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillHeaderItem::MyDTI uGUICharacter::cSkillHeaderItem::DTI("uGUICharacter::cSkillHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUICharacter::cSkillHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillHeaderInfo::MyDTI uGUICharacter::cSkillHeaderInfo::DTI("uGUICharacter::cSkillHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

inline uGUICharacter::cSkillItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillItem::MyDTI uGUICharacter::cSkillItem::DTI("uGUICharacter::cSkillItem", &::uGUIBase::cScrollListItemBase::DTI, 336ul, 0u, 0u);

inline uGUICharacter::cSkillInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillInfo::MyDTI uGUICharacter::cSkillInfo::DTI("uGUICharacter::cSkillInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

inline uGUICharacter::cJobItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cJobItem::MyDTI uGUICharacter::cJobItem::DTI("uGUICharacter::cJobItem", &::uGUIBase::cScrollListItemBase::DTI, 264ul, 0u, 0u);

inline uGUICharacter::cJobInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cJobInfo::MyDTI uGUICharacter::cJobInfo::DTI("uGUICharacter::cJobInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

inline uGUICharacter::cResistItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cResistItem::MyDTI uGUICharacter::cResistItem::DTI("uGUICharacter::cResistItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

inline uGUICharacter::cResistInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cResistInfo::MyDTI uGUICharacter::cResistInfo::DTI("uGUICharacter::cResistInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

template MtTypedArray<nEquipDataJewelry::cJewelryData>::~MtTypedArray();

