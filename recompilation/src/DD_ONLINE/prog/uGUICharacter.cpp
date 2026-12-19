// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nGUIItem.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nNet.h"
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

__attribute__((noinline)) uGUICharacter::~uGUICharacter() {
    DDON_STUB("uGUICharacter::~uGUICharacter")
    /* stub */
}

void uGUICharacter::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICharacter::loadResource() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacter::setFlowId(u32 flow_id) {
    DDON_STUB("uGUICharacter::setFlowId")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::moveInput() {
    DDON_STUB("uGUICharacter::moveInput")
    /* stub */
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
    // Approximate from the ELF
    sGUI* v2_4;
    if (sMenu::getInstance()->mMenuDispStatus.mMenuRno[0] == 6) {
        if (sMenu::getInstance()->mMenuDispStatus.mpRefContext == nullptr) {
            setFlowId(15u);
            return;
        } else {
            u8 t0 = cContextInterface::getJob(sMenu::getInstance()->mMenuDispStatus.mpRefContext);
            static_cast<sGUIExt*>(sGUI::getInstance())->getCustomSkillData(static_cast<u32>((t0 <= 9) ? t0 : static_cast<u8>(10)));
            static_cast<sGUIExt*>(sGUI::getInstance())->getNormalSkillData(static_cast<u32>((t0 <= 9) ? t0 : static_cast<u8>(10)));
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
            setUseIGUIExtNetFunc(static_cast<sGUIExt*>(sGUI::getInstance())->requestGetCustomSkillParam(static_cast<u32>((t0 <= 9) ? t0 : static_cast<u8>(10)), false));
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

__attribute__((weak)) u32 uGUICharacter::getJobLv(u32 jobId) {
    DDON_STUB("uGUICharacter::getJobLv")
    return {};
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacter::setupSkillInfo(uGUICharacter::cSkillInfo* pSkillInfo) {
    DDON_STUB("uGUICharacter::setupSkillInfo")
    /* stub */
}

__attribute__((weak)) void uGUICharacter::setupAbilityInfo(uGUICharacter::stAbilityItem* pAbilityItem) {
    DDON_STUB("uGUICharacter::setupAbilityInfo")
    /* stub */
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

__attribute__((weak)) void uGUICharacter::setupGainMsg(cGUIObjMessage* pObjMsg, u16 val) {
    DDON_STUB("uGUICharacter::setupGainMsg")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUICharacter::eventAdjustPage() {
    DDON_STUB("uGUICharacter::eventAdjustPage")
    /* stub */
}

__attribute__((weak)) u32 uGUICharacter::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUICharacter::evCtrlDecide")
    return {};
}

u32 uGUICharacter::evCtrlCancel(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        msg->changeSE = 0;
        if (mFlowId <= 14u) {
            if (((31760ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                msg->changeSE = 5;
                setInputEvent(67u);
                return 1;
            }
        }
    } else {
        if (mFlowId <= 14u) {
            if (((31760ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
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

__attribute__((weak)) u32 uGUICharacter::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUICharacter::evCtrlAdjustCursor")
    return {};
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

__attribute__((weak)) void uGUICharacter::cSkillInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (!mpItem) {
        return;
    }
    uGUIBase::cReferenceUIBase* t1 = &static_cast<cSkillItem*>(mpItem)->mIcon;
    if (!pCtrl) {
        return;
    }
    pCtrl->addMouseTouchListLight(t1->getInstance(), t1->getMouseOverObject(), pos, -1);
}

inline uGUICharacter::cSkillInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillInfo::MyDTI uGUICharacter::cSkillInfo::DTI("uGUICharacter::cSkillInfo", &::uGUIBase::cScrollListInfoBase::DTI, 64ul, 0u, 0u);

MtObject* uGUICharacter::cSkillInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillInfo;
}

uGUICharacter::stEquip::stEquip() {
    DDON_STUB("uGUICharacter::stEquip::stEquip")
    /* stub */
}

const MtDTI& uGUICharacter::cResistItem::getDTI() const {
    return uGUICharacter::cResistItem::DTI;
}

inline uGUICharacter::cResistItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cResistItem::MyDTI uGUICharacter::cResistItem::DTI("uGUICharacter::cResistItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUICharacter::cResistItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistItem;
}

uGUICharacter::stJob::stJob() {
    DDON_STUB("uGUICharacter::stJob::stJob")
    /* stub */
}

const MtDTI& uGUICharacter::cJobItem::getDTI() const {
    return uGUICharacter::cJobItem::DTI;
}

inline uGUICharacter::cJobItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cJobItem::MyDTI uGUICharacter::cJobItem::DTI("uGUICharacter::cJobItem", &::uGUIBase::cScrollListItemBase::DTI, 264ul, 0u, 0u);

MtObject* uGUICharacter::cJobItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobItem;
}

uGUICharacter::stOrb::stOrb() {
    DDON_STUB("uGUICharacter::stOrb::stOrb")
    /* stub */
}

uGUICharacter::stSkill::stSkill() {
    DDON_STUB("uGUICharacter::stSkill::stSkill")
    /* stub */
}

uGUICharacter::stAbility::stAbility() {
    DDON_STUB("uGUICharacter::stAbility::stAbility")
    /* stub */
}

const MtDTI& uGUICharacter::cSkillItem::getDTI() const {
    return uGUICharacter::cSkillItem::DTI;
}

inline uGUICharacter::cSkillItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillItem::MyDTI uGUICharacter::cSkillItem::DTI("uGUICharacter::cSkillItem", &::uGUIBase::cScrollListItemBase::DTI, 336ul, 0u, 0u);

MtObject* uGUICharacter::cSkillItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillItem;
}

const MtDTI& uGUICharacter::cSkillHeaderItem::getDTI() const {
    return uGUICharacter::cSkillHeaderItem::DTI;
}

inline uGUICharacter::cSkillHeaderItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillHeaderItem::MyDTI uGUICharacter::cSkillHeaderItem::DTI("uGUICharacter::cSkillHeaderItem", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUICharacter::cSkillHeaderItem::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderItem;
}

const MtDTI& uGUICharacter::cResistInfo::getDTI() const {
    return uGUICharacter::cResistInfo::DTI;
}

inline uGUICharacter::cResistInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cResistInfo::MyDTI uGUICharacter::cResistInfo::DTI("uGUICharacter::cResistInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUICharacter::cResistInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cResistInfo;
}

const MtDTI& uGUICharacter::cSkillHeaderInfo::getDTI() const {
    return uGUICharacter::cSkillHeaderInfo::DTI;
}

inline uGUICharacter::cSkillHeaderInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cSkillHeaderInfo::MyDTI uGUICharacter::cSkillHeaderInfo::DTI("uGUICharacter::cSkillHeaderInfo", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

MtObject* uGUICharacter::cSkillHeaderInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cSkillHeaderInfo;
}

const MtDTI& uGUICharacter::cJobInfo::getDTI() const {
    return uGUICharacter::cJobInfo::DTI;
}

inline uGUICharacter::cJobInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICharacter::cJobInfo::MyDTI uGUICharacter::cJobInfo::DTI("uGUICharacter::cJobInfo", &::uGUIBase::cScrollListInfoBase::DTI, 72ul, 0u, 0u);

MtObject* uGUICharacter::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUICharacter::cJobInfo;
}

template MtTypedArray<nEquipDataJewelry::cJewelryData>::~MtTypedArray();

