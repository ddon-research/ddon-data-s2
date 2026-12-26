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

const MtDTI& uGUICharacter::getDTI() const {
    return uGUICharacter::DTI;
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

__attribute__((weak)) void uGUICharacter::setup() {
    DDON_STUB("uGUICharacter::setup")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::moveEvent() {
    DDON_STUB("uGUICharacter::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updateMove() {
    DDON_STUB("uGUICharacter::updateMove")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupMainData() {
    DDON_STUB("uGUICharacter::setupMainData")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupEquipData() {
    DDON_STUB("uGUICharacter::setupEquipData")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupEquip() {
    DDON_STUB("uGUICharacter::setupEquip")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updateHpGauge() {
    DDON_STUB("uGUICharacter::updateHpGauge")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::adjustEquipCursor() {
    DDON_STUB("uGUICharacter::adjustEquipCursor")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupItemDetail(u32 item_id, u32 slot_no, bool isCompare) {
    DDON_STUB("uGUICharacter::setupItemDetail")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updateItemDetail() {
    DDON_STUB("uGUICharacter::updateItemDetail")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupEquipSelect() {
    DDON_STUB("uGUICharacter::setupEquipSelect")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updateEquipSelect() {
    DDON_STUB("uGUICharacter::updateEquipSelect")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setEquip(u32 bag_type, u32 slot, cItemParam* pParam, bool isOff) {
    DDON_STUB("uGUICharacter::setEquip")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updateEquipWait() {
    DDON_STUB("uGUICharacter::updateEquipWait")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupEquipJewelryCtgr() {
    DDON_STUB("uGUICharacter::setupEquipJewelryCtgr")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupPreset() {
    DDON_STUB("uGUICharacter::setupPreset")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::updatePreset() {
    DDON_STUB("uGUICharacter::updatePreset")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupResist() {
    DDON_STUB("uGUICharacter::setupResist")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupResistItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICharacter::setupResistItem")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupJob() {
    DDON_STUB("uGUICharacter::setupJob")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupJobItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICharacter::setupJobItem")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupSkill() {
    DDON_STUB("uGUICharacter::setupSkill")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::adjustSkillCursor() {
    DDON_STUB("uGUICharacter::adjustSkillCursor")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::updateSkillInfo() {
    DDON_STUB("uGUICharacter::updateSkillInfo")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupSkillItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUICharacter::setupSkillItem")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupMoney() {
    DDON_STUB("uGUICharacter::setupMoney")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupCraft() {
    DDON_STUB("uGUICharacter::setupCraft")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUICharacter::requestServer")
    /* stub */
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

void uGUICharacter::eventAdjustTab() {
    // Approximate from the ELF
    if (mpTabCtrl != nullptr) {
        if (static_cast<unsigned int>(mpTabCtrl->getCurrentPos()) <= 4) {
            switch (mMain.mTabTable[static_cast<unsigned int>(mpTabCtrl->getCurrentPos())] - 1u) {
                case 0:
                {
                    if (mpListLRCtrl != nullptr) {
                        mpListLRCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                        if (mpListUDCtrl != nullptr) {
                            mpListUDCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), 0);
                            setFlowId(4u);
                            if (mpTabCtrl != nullptr) {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            } else {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            }
                        } else {
                            setFlowId(4u);
                            if (mpTabCtrl != nullptr) {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            } else {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            }
                        }
                    } else {
                        if (mpListUDCtrl != nullptr) {
                            mpListUDCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), 0);
                            setFlowId(4u);
                            if (mpTabCtrl != nullptr) {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            } else {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            }
                        } else {
                            setFlowId(4u);
                            if (mpTabCtrl != nullptr) {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                            } else {
                                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                            }
                        }
                    }
                    break;
                }
                case 1:
                {
                    setFlowId(10u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                    break;
                }
                case 2:
                {
                    setFlowId(11u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                    break;
                }
                case 3:
                {
                    if (mpListLRCtrl != nullptr) {
                        mpListLRCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                        setFlowId(12u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    } else {
                        setFlowId(12u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    }
                    break;
                }
                case 4:
                {
                    setFlowId(13u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                    break;
                }
                case 5:
                {
                    setFlowId(14u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                    break;
                }
                default:
                {
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                    break;
                }
            }
        } else {
            if (mpTabCtrl != nullptr) {
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
            } else {
                mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
            }
        }
    } else {
        switch (mMain.mTabTable[0] - 1u) {
            case 0:
            {
                if (mpListLRCtrl != nullptr) {
                    mpListLRCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                    if (mpListUDCtrl != nullptr) {
                        mpListUDCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), 0);
                        setFlowId(4u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    } else {
                        setFlowId(4u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    }
                } else {
                    if (mpListUDCtrl != nullptr) {
                        mpListUDCtrl->resetItemNum(8, static_cast<const u32*>(nullptr), 0);
                        setFlowId(4u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    } else {
                        setFlowId(4u);
                        if (mpTabCtrl != nullptr) {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                        } else {
                            mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                        }
                    }
                }
                break;
            }
            case 1:
            {
                setFlowId(10u);
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                break;
            }
            case 2:
            {
                setFlowId(11u);
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                break;
            }
            case 3:
            {
                if (mpListLRCtrl != nullptr) {
                    mpListLRCtrl->resetItemNum(2, static_cast<const u32*>(nullptr), 0);
                    setFlowId(12u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                } else {
                    setFlowId(12u);
                    if (mpTabCtrl != nullptr) {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                    } else {
                        mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                    }
                }
                break;
            }
            case 4:
            {
                setFlowId(13u);
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                break;
            }
            case 5:
            {
                setFlowId(14u);
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                break;
            }
            default:
            {
                if (mpTabCtrl != nullptr) {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(mpTabCtrl->getCurrentPos()), true, true);
                } else {
                    mMain.mTab.uGUIBase::cReferenceUITab::setFocus(0u, true, true);
                }
                break;
            }
        }
    }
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

u32 uGUICharacter::evCtrlSubMenu(cControl::Message* msg) {
    if (mFlowId == 4) {
        setInputEvent(68u);
        return 1;
    } else {
        return 0;
    }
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

u32 uGUICharacter::evCtrlAdjustTab(cControl::Message* msg) {
    setInputEvent(71u);
    return 1;
}

u32 uGUICharacter::evCtrlAdjustPage(cControl::Message* msg) {
    setInputEvent(72u);
    return 1;
}

__attribute__((weak)) u32 uGUICharacter::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUICharacter::evCtrlMouseClick")
    return {};
}

u32 uGUICharacter::evCtrlDummy(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    setInputEvent(0u);
    return 0;
}

u32 uGUICharacter::callbackCmd00(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 0;
    return 0;
}

u32 uGUICharacter::callbackCmd01(MtObject* pCaller, MtObject* pDummy) {
    mCmdResult = 1;
    return 0;
}

MtObject* uGUICharacter::MyDTI::newInstance() const {
    return new (16u) uGUICharacter;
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

MtObject* uGUICharacter::cSkillInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillInfo;
}

uGUICharacter::stEquip::stEquip() : mpInstAnimJob(nullptr), mpInstAnimLoad(nullptr), mpInstAnimMirage(nullptr), mpObjMsgStatus(nullptr), mpObjMsgOffence(nullptr), mpObjMsgDefence(nullptr), mpObjMsgJob(nullptr), mpObjMsgId(nullptr), mpObjMsgIdVal(nullptr), mpObjMsgTallVal(nullptr), mpObjMsgWeightVal(nullptr), mpObjMsgWeightRank(nullptr), mpObjTexMFIcon(nullptr), mpObjTexMockUp(nullptr), mpObjTexMockUpBg(nullptr), mpObjPolyWeightGauge(nullptr), mHp(0.0f), mStamina(0.0f), mSelectPos(0), mSlotNo(0u) {
}

const MtDTI& uGUICharacter::cResistItem::getDTI() const {
    return uGUICharacter::cResistItem::DTI;
}

MtObject* uGUICharacter::cResistItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistItem;
}

uGUICharacter::stJob::stJob() : mpInstAnimMask(nullptr), mpObjPolyCenter(nullptr), mpObjMsgTotalJobLv(nullptr) {
    mOffset = 0.0f;
}

const MtDTI& uGUICharacter::cJobItem::getDTI() const {
    return uGUICharacter::cJobItem::DTI;
}

MtObject* uGUICharacter::cJobItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobItem;
}

uGUICharacter::stOrb::stOrb() : mpObjMsgTitle(nullptr) {
    for (u32 i = 0; i < 2; i++) {
        mpInstNullOrb[i] = nullptr;
    }
}

uGUICharacter::stSkill::stSkill() : mpInstNull(nullptr), mpInstAnimMask(nullptr), mpObjMsgSkill(nullptr), mpObjMsgAbility(nullptr) {
}

uGUICharacter::stAbility::stAbility() : mpObjMsgCost(nullptr), mpObjMsgCostVal(nullptr), mpObjMsgCostMax(nullptr), mpObjTexGauge(nullptr), mpObjTexGaugeGain(nullptr) {
    mNum = 0;
}

const MtDTI& uGUICharacter::cSkillItem::getDTI() const {
    return uGUICharacter::cSkillItem::DTI;
}

MtObject* uGUICharacter::cSkillItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillItem;
}

const MtDTI& uGUICharacter::cSkillHeaderItem::getDTI() const {
    return uGUICharacter::cSkillHeaderItem::DTI;
}

MtObject* uGUICharacter::cSkillHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderItem;
}

const MtDTI& uGUICharacter::cResistInfo::getDTI() const {
    return uGUICharacter::cResistInfo::DTI;
}

MtObject* uGUICharacter::cResistInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistInfo;
}

const MtDTI& uGUICharacter::cSkillHeaderInfo::getDTI() const {
    return uGUICharacter::cSkillHeaderInfo::DTI;
}

MtObject* uGUICharacter::cSkillHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderInfo;
}

const MtDTI& uGUICharacter::cJobInfo::getDTI() const {
    return uGUICharacter::cJobInfo::DTI;
}

MtObject* uGUICharacter::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobInfo;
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

