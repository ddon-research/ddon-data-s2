// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nHumanMsg.h"
#include "nJobParam.h"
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

const MtDTI& uGUISkill::getDTI() const {
    return uGUISkill::DTI;
}

__attribute__((noinline)) uGUISkill::~uGUISkill() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::setup() {
    DDON_STUB("uGUISkill::setup")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::moveInput() {
    DDON_STUB("uGUISkill::moveInput")
    /* stub */
}

__attribute__((weak)) void uGUISkill::moveEvent() {
    DDON_STUB("uGUISkill::moveEvent")
    /* stub */
}

__attribute__((weak)) void uGUISkill::updateMove() {
    DDON_STUB("uGUISkill::updateMove")
    /* stub */
}

void uGUISkill::updateExit() {
    end();
}

__attribute__((weak)) void uGUISkill::setFlowId(u32 flow_id) {
    DDON_STUB("uGUISkill::setFlowId")
    /* stub */
}

void uGUISkill::setupWindowActive() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::setupTopMenu() {
    DDON_STUB("uGUISkill::setupTopMenu")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupJob() {
    DDON_STUB("uGUISkill::setupJob")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupMainWindow() {
    DDON_STUB("uGUISkill::setupMainWindow")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupCustomSkill() {
    DDON_STUB("uGUISkill::setupCustomSkill")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupNormalSkill() {
    DDON_STUB("uGUISkill::setupNormalSkill")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupAbility() {
    DDON_STUB("uGUISkill::setupAbility")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupJobInfo() {
    DDON_STUB("uGUISkill::setupJobInfo")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupJobConfirm() {
    DDON_STUB("uGUISkill::setupJobConfirm")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupPullDown() {
    DDON_STUB("uGUISkill::setupPullDown")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createCustomSkillList() {
    DDON_STUB("uGUISkill::createCustomSkillList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupCustomSetList() {
    DDON_STUB("uGUISkill::setupCustomSetList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupCustomInfo(const uGUISkill::cListInfo* pInfo) {
    DDON_STUB("uGUISkill::setupCustomInfo")
    /* stub */
}

__attribute__((weak)) void uGUISkill::updateCustomInfo() {
    DDON_STUB("uGUISkill::updateCustomInfo")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupCustomDialog() {
    DDON_STUB("uGUISkill::setupCustomDialog")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createNormalSkillList() {
    DDON_STUB("uGUISkill::createNormalSkillList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupNormalDialog() {
    DDON_STUB("uGUISkill::setupNormalDialog")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createAbilityList() {
    DDON_STUB("uGUISkill::createAbilityList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createAbilitySetList() {
    DDON_STUB("uGUISkill::createAbilitySetList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupAbilitySetList() {
    DDON_STUB("uGUISkill::setupAbilitySetList")
    /* stub */
}

void uGUISkill::setupAbilityCmd() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::setupAbilitySearch() {
    DDON_STUB("uGUISkill::setupAbilitySearch")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupAbilityDialog() {
    DDON_STUB("uGUISkill::setupAbilityDialog")
    /* stub */
}

void uGUISkill::setupPreset() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::setupPresetList() {
    DDON_STUB("uGUISkill::setupPresetList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupPresetSetList() {
    DDON_STUB("uGUISkill::setupPresetSetList")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupPresetCmd() {
    DDON_STUB("uGUISkill::setupPresetCmd")
    /* stub */
}

void uGUISkill::setupPresetRename() {
    // Approximate from the ELF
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

void uGUISkill::updatePresetRenameExec() {
    // Approximate from the ELF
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
                    memcpy(static_cast<void*>(&mPresetName.mStr[0]), static_cast<const void*>(mNameEdit.mTextBox.mMsg.ptr()), static_cast<size_t>((static_cast<int>(t1) <= 63) ? static_cast<unsigned int>(t1) : 63u));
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

__attribute__((weak)) void uGUISkill::setupJobChangeNoticeWait() {
    DDON_STUB("uGUISkill::setupJobChangeNoticeWait")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupJobAbilityNotice() {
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

void uGUISkill::setupDialog(MT_CTSTR msg_notice, MT_CTSTR analyze0, MT_CTSTR analyze1, MT_CTSTR msg_ok, MT_CTSTR msg_cancel, bool isDefOk) {
    // Approximate from the ELF
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpGUISystemMsg = t0;
        t0->mMode = 2;
        t0->mMsgAnalyzeAutoClear = false;
        if (analyze0 != nullptr) {
            t0->setMsgAnalyzerWork(0u, analyze0);
            if (analyze1 != nullptr) {
                mpGUISystemMsg->setMsgAnalyzerWork(1u, analyze1);
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            } else {
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            }
        } else {
            if (analyze1 != nullptr) {
                mpGUISystemMsg->setMsgAnalyzerWork(0u, analyze1);
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            } else {
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            }
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        mpGUISystemMsg = t0;
        t0->mMode = 2;
        t0->mMsgAnalyzeAutoClear = false;
        if (analyze0 != nullptr) {
            t0->setMsgAnalyzerWork(0u, analyze0);
            if (analyze1 != nullptr) {
                mpGUISystemMsg->setMsgAnalyzerWork(1u, analyze1);
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            } else {
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            }
        } else {
            if (analyze1 != nullptr) {
                mpGUISystemMsg->setMsgAnalyzerWork(0u, analyze1);
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            } else {
                mpGUISystemMsg->setText(msg_notice, -1);
                mpGUISystemMsg->addChoiceInfo(msg_ok, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->addChoiceInfo(msg_cancel, 0u, nHuman::JOB_ID_NONE, -1, true);
                mpGUISystemMsg->setDefaultChoicePos(static_cast<s32>(!isDefOk), -1);
                mpGUISystemMsg->setCancelChoicePos(1, -1);
                sUnit* t1 = sUnit::getInstance();
                t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            }
        }
    }
    mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

__attribute__((weak)) void uGUISkill::updateDialog() {
    DDON_STUB("uGUISkill::updateDialog")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupMockUp(u32 job_id) {
    DDON_STUB("uGUISkill::setupMockUp")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustJobCursor(bool isImmediate) {
    // Approximate from the ELF
    if (mList.mCursor.mpInstance != nullptr) {
        mList.mCursor.mpInstance->setVisible(false);
        mTop.mGuide.setDispBit(0u);
        const u32 select = mList.mListCtrl.getListPos();
        if (select < mList.mListCtrl.mInfoArray.mLength) {
            mList.mCursor.setCtrlPos(static_cast<s32>(select), isImmediate);
            if (mList.mCursor.mpInstance != nullptr) {
                mList.mCursor.mpInstance->setVisible(true);
            }
            mList.mListCtrl.setListPos(select, false);
            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
                if (pInfo != nullptr) {
                    if (pInfo->mIsPPRelease) {
                        mTop.mGuide.setDispBit(128u);
                    }
                }
                setupJobInfo();
            } else {
                setupJobInfo();
            }
        }
    } else {
        mTop.mGuide.setDispBit(0u);
        const u32 select = mList.mListCtrl.getListPos();
        if (select < mList.mListCtrl.mInfoArray.mLength) {
            mList.mCursor.setCtrlPos(static_cast<s32>(select), isImmediate);
            if (mList.mCursor.mpInstance != nullptr) {
                mList.mCursor.mpInstance->setVisible(true);
            }
            mList.mListCtrl.setListPos(select, false);
            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
                if (pInfo != nullptr) {
                    if (pInfo->mIsPPRelease) {
                        mTop.mGuide.setDispBit(128u);
                    }
                }
                setupJobInfo();
            } else {
                setupJobInfo();
            }
        }
    }
}

__attribute__((weak)) void uGUISkill::adjustCursorInit() {
    DDON_STUB("uGUISkill::adjustCursorInit")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustCustomCursor() {
    DDON_STUB("uGUISkill::adjustCustomCursor")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustNormalCursor() {
    DDON_STUB("uGUISkill::adjustNormalCursor")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustAbilityCursor() {
    DDON_STUB("uGUISkill::adjustAbilityCursor")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustSearchCursor() {
    DDON_STUB("uGUISkill::adjustSearchCursor")
    /* stub */
}

__attribute__((weak)) void uGUISkill::adjustRenameCursor() {
    DDON_STUB("uGUISkill::adjustRenameCursor")
    /* stub */
}

__attribute__((weak)) void uGUISkill::decideAbilitySearch() {
    DDON_STUB("uGUISkill::decideAbilitySearch")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setCustomListGrayOut(bool isGrayOut) {
    DDON_STUB("uGUISkill::setCustomListGrayOut")
    /* stub */
}

__attribute__((weak)) void uGUISkill::createLvUp(u32 type, u32 job_id, u32 id, u32 icon_id, u32 lv) {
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

void uGUISkill::initList(s32 list_pos) {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUISkill::setupScrollList(s32 list_pos) {
    DDON_STUB("uGUISkill::setupScrollList")
    /* stub */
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

__attribute__((weak)) void uGUISkill::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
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

__attribute__((weak)) void uGUISkill::applyListOriginal(uGUISkill::cListItem* pItem) {
    DDON_STUB("uGUISkill::applyListOriginal")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupJobItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    DDON_STUB("uGUISkill::setupJobItem")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupItemCommon(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index, bool isFocus, bool isLeft) {
    DDON_STUB("uGUISkill::setupItemCommon")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupCustomItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    DDON_STUB("uGUISkill::setupCustomItem")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setupNormalItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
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

__attribute__((weak)) void uGUISkill::setupAbilityItem(uGUISkill::cListItem* pItem, uGUISkill::cListInfo* pInfo, u32 index) {
    DDON_STUB("uGUISkill::setupAbilityItem")
    /* stub */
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

__attribute__((weak)) void uGUISkill::eventDecide() {
    DDON_STUB("uGUISkill::eventDecide")
    /* stub */
}

__attribute__((weak)) void uGUISkill::eventCancel() {
    DDON_STUB("uGUISkill::eventCancel")
    /* stub */
}

__attribute__((weak)) void uGUISkill::eventChangeGroup() {
    DDON_STUB("uGUISkill::eventChangeGroup")
    /* stub */
}

__attribute__((weak)) void uGUISkill::eventAdjustCursor() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) u32 uGUISkill::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUISkill::evCtrlDecide")
    return {};
}

u32 uGUISkill::evCtrlCancel(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        if (mFlowId <= 28u) {
            if (((0x1EFFFC60ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
                this->uGUIBase::setInputEvent(67u);
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUISkill::evCtrlClose(cControl::Message* msg) {
    // Approximate from the ELF
    if (mFlowId <= 19u) {
        if (((0xC8C20ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
            this->uGUIBase::setInputEvent(68u);
            if (msg != nullptr) {
                msg->changeSE = 5;
            }
            return 1;
        }
    }
    return 0;
}

u32 uGUISkill::evCtrlSubMenu(cControl::Message* msg) {
    // Approximate from the ELF
    if ((mFlowId - 10u) <= 1u) {
        if (mPawnId == 0) {
            if (msg != nullptr) {
                msg->changeSE = 184;
            }
            this->uGUIBase::setInputEvent(70u);
            return 1;
        }
    } else {
        if (mFlowId == 18) {
            this->uGUIBase::setInputEvent(69u);
            return 1;
        }
    }
    return 0;
}

u32 uGUISkill::evCtrlShortCut(cControl::Message* msg) {
    // Approximate from the ELF
    if (mpPullDownCtrl != nullptr) {
        if (mpPullDownCtrl->mCurrentPos != 0) {
            if ((mpListLRCtrl != nullptr) && (mpListLRCtrl->mCurrentPos != 0)) {
                return 0;
            }
            if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
                if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 63)) != 0) {
                        if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 62)) == 0) {
                            if (mBlankSlot != 0) {
                                if (static_cast<int>(mCostMax) < (mCostNow + (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 56)))) {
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
    // Approximate from the ELF
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 75)) != 0) {
                this->uGUIBase::setInputEvent(72u);
                if (msg != nullptr) {
                    msg->changeSE = 4;
                }
                return 1;
            }
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    return 0;
}

__attribute__((weak)) u32 uGUISkill::evCtrlAdjustCursor(cControl::Message* msg) {
    DDON_STUB("uGUISkill::evCtrlAdjustCursor")
    return {};
}

u32 uGUISkill::evCtrlAdjustTab(cControl::Message* msg) {
    // Approximate from the ELF
    if (mFlowId <= 18u) {
        if (((0x48400ul >> static_cast<unsigned long>(mFlowId & 31u)) & 1ul) != 0) {
            this->uGUIBase::setInputEvent(74u);
            return 1;
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUISkill::evCtrlMouseClick(cControl::Message* msg) {
    DDON_STUB("uGUISkill::evCtrlMouseClick")
    return {};
}

u32 uGUISkill::evCtrlMouseDrag(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        msg->changeSE = 4;
        if (mFlowId != 18) {
            if (mFlowId == 10) {
                if (msg->click_vol == 0) {
                    if (mpPullDownCtrl != nullptr) {
                        mpPullDownCtrl->setCurrentPos(1, false);
                    }
                    if (mpListLRCtrl != nullptr) {
                        mpListLRCtrl->setCurrentPos(msg->click_vol, false);
                    }
                    mList.mListCtrl.setListPos(static_cast<u32>(msg->mouse_hit_id), false);
                    eventAdjustCursor();
                    return evCtrlDecide(msg);
                }
            }
        } else {
            if (msg->click_vol == 0) {
                if (mpPullDownCtrl != nullptr) {
                    mpPullDownCtrl->setCurrentPos(1, false);
                }
                if (mpListLRCtrl != nullptr) {
                    mpListLRCtrl->setCurrentPos(msg->click_vol, false);
                }
                mList.mListCtrl.setListPos(static_cast<u32>(msg->mouse_hit_id), false);
                eventAdjustCursor();
                return evCtrlDecide(msg);
            }
        }
        msg->changeSE = 0;
    } else {
        if (mFlowId != 18) {
            if (mFlowId == 10) {
            }
        }
    }
    return 0;
}

__attribute__((weak)) u32 uGUISkill::evCtrlMouseDrop(cControl::Message* msg) {
    DDON_STUB("uGUISkill::evCtrlMouseDrop")
    return {};
}

u32 uGUISkill::callbackPopSel00(MtObject* pDummy, MtObject* pUnit) {
    if (pUnit != nullptr) {
        static_cast<uGUIBase*>(pUnit)->setInputEvent(75u);
    }
    return 0;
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

__attribute__((weak)) void uGUISkill::requestServer(u32 next_flow_id) {
    DDON_STUB("uGUISkill::requestServer")
    /* stub */
}

__attribute__((weak)) void uGUISkill::updateServerWait() {
    DDON_STUB("uGUISkill::updateServerWait")
    /* stub */
}

__attribute__((weak)) void uGUISkill::setServerErrorEnd(u32 ErrorCode) {
    DDON_STUB("uGUISkill::setServerErrorEnd")
    /* stub */
}

bool uGUISkill::requestLearnCustomSkill() {
    mRequestFlagNow = 2;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnPawnSkill(mPawnId, mJobId, mSkillId, mSkillLv);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->learnSkill(mJobId, static_cast<u8>(0), mSkillId, mSkillLv);
    }
}

__attribute__((weak)) void uGUISkill::callbackLearnCustomSkill() {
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

__attribute__((weak)) void uGUISkill::callbackLearnNormalSkill() {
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

__attribute__((weak)) void uGUISkill::callbackLearnAbility() {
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

__attribute__((weak)) void uGUISkill::callbackSetSkill() {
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

__attribute__((weak)) void uGUISkill::callbackSetAbility() {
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

__attribute__((weak)) void uGUISkill::callbackRegistPreset() {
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

__attribute__((weak)) void uGUISkill::callbackRegistPresetName() {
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

__attribute__((weak)) void uGUISkill::callbackSetPreset() {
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

__attribute__((weak)) void uGUISkill::callbackSetOffSkill() {
    DDON_STUB("uGUISkill::callbackSetOffSkill")
    /* stub */
}

bool uGUISkill::requestSetOffAbility() {
    mRequestFlagNow = 11;
    if (mPawnId != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffPawnAbility(mPawnId, mSlotNo);
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->setOffAbility(mSlotNo);
    }
}

__attribute__((weak)) void uGUISkill::callbackSetOffAbility() {
    DDON_STUB("uGUISkill::callbackSetOffAbility")
    /* stub */
}

__attribute__((weak)) bool uGUISkill::requestChangePPMode() {
    DDON_STUB("uGUISkill::requestChangePPMode")
    return {};
}

__attribute__((weak)) void uGUISkill::callbackChangePPMode() {
    DDON_STUB("uGUISkill::callbackChangePPMode")
    /* stub */
}

inline uGUISkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::MyDTI uGUISkill::DTI("uGUISkill", &::uGUIBase::DTI, 36368ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUISkill::MyDTI::newInstance() const {
    return new (16u) uGUISkill;
}

const MtDTI& uGUISkill::cListInfo::getDTI() const {
    return uGUISkill::cListInfo::DTI;
}

__attribute__((weak)) void uGUISkill::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    DDON_STUB("uGUISkill::cListInfo::addMouseTouchList")
    /* stub */
}

inline uGUISkill::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cListInfo::MyDTI uGUISkill::cListInfo::DTI("uGUISkill::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUISkill::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUISkill::cListInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUISkill::cListItem::getDTI() const {
    return uGUISkill::cListItem::DTI;
}

inline uGUISkill::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cListItem::MyDTI uGUISkill::cListItem::DTI("uGUISkill::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 600ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUISkill::cListItem::MyDTI::newInstance() const {
    DDON_STUB("uGUISkill::cListItem::MyDTI::newInstance")
    return nullptr;
}

uGUISkill::stSet::stSet() {
    DDON_STUB("uGUISkill::stSet::stSet")
    /* stub */
}

uGUISkill::stPresetRight::stPresetRight() {
    DDON_STUB("uGUISkill::stPresetRight::stPresetRight")
    /* stub */
}

uGUISkill::stSearch::stSearch() {
    DDON_STUB("uGUISkill::stSearch::stSearch")
    /* stub */
}

const MtDTI& uGUISkill::cJobData::getDTI() const {
    return uGUISkill::cJobData::DTI;
}

inline uGUISkill::cJobData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISkill::cJobData::MyDTI uGUISkill::cJobData::DTI("uGUISkill::cJobData", &::cUIObject::DTI, 24ul, 0u, 0u);

MtObject* uGUISkill::cJobData::MyDTI::newInstance() const {
    return new (16u) uGUISkill::cJobData;
}

template MtTypedArray<CDataJobExpMode>::~MtTypedArray();

template MtTypedArray<uGUISkill::cJobData>::~MtTypedArray();

template MtTypedArray<uGUISkill::cListInfo>::~MtTypedArray();

