// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cpJob05.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHumanActId.h"
#include "cOmControl.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "cpEquip.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpShakeCtrl.h"
#include "cpShlShotCtrl.h"
#include "cpStateManager.h"
#include "nCharacterData.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rCollGeom.h"
#include "rEffectProvider.h"
#include "rHumanEnemyParam.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#include "uShlBase.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHuman { extern const cActList HumanJob05BaseActList[46]; }
namespace nHuman { extern const cActList HumanJob05CustomActList[62]; }

nKeyCommand::stKeyCommand Job05BaseActCommand[21] = {
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8194, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8195, 4294967295, 8, 2, 0, 1, 0, 1, 2, 0, 46, 0, 255, false},
    {8198, 4294967295, 8, 2, 0, 2, 0, 1, 2, 0, 46, 0, 255, false},
    {8230, 4294967295, 27, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8233, 4294967295, 27, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8205, 8209, 7, 2, 0, 1, 0, 7, 8, 1, 0, 0, 255, false},
    {8211, 8210, 7, 2, 0, 2, 0, 7, 8, 1, 0, 0, 255, false},
    {8205, 8215, 7, 2, 0, 1, 0, 7, 8, 1, 0, 0, 255, false},
    {8205, 8214, 7, 2, 0, 1, 0, 7, 8, 1, 0, 0, 255, false},
    {8201, 4294967295, 7, 2, 0, 1, 0, 7, 8, 1, 0, 0, 255, false},
    {8206, 4294967295, 7, 2, 0, 2, 0, 7, 8, 1, 0, 0, 255, false},
    {8220, 4294967295, 2, 1, 0, 1, 0, 1, 2, 1, 91, 0, 255, false},
    {8221, 4294967295, 2, 1, 0, 2, 0, 1, 2, 1, 91, 0, 255, false},
    {8216, 4294967295, 28, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8218, 4294967295, 28, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8237, 8235, 10, 1, 0, 32, 0, 65535, 65535, 1, 55, 0, 255, false},
    {8237, 8236, 10, 1, 0, 32, 0, 65535, 65535, 1, 55, 0, 255, false},
    {8234, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job05CustomSkillCommand[38] = {
    {4097, 4096, 3, 6, 0, 1, 0, 65535, 65535, 2, 30, 0, 1, true},
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 1, false},
    {4099, 4098, 3, 6, 0, 1, 0, 65535, 65535, 0, 30, 0, 2, true},
    {4098, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4105, 4103, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 3, false},
    {4105, 4104, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 3, false},
    {4102, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 3, false},
    {4109, 4107, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 4, false},
    {4109, 4108, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 4, false},
    {4106, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4113, 4111, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 5, true},
    {4112, 4110, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 5, true},
    {4111, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 9, 0, 5, false},
    {4110, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4115, 4114, 3, 6, 0, 1, 0, 65535, 65535, 0, 30, 0, 6, true},
    {4114, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, false},
    {4117, 4116, 3, 6, 0, 1, 0, 65535, 65535, 0, 30, 0, 7, true},
    {4116, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4123, 4120, 10, 1, 0, 1, 0, 65535, 65535, 2, 0, 0, 8, true},
    {4119, 4118, 3, 6, 0, 1, 0, 65535, 65535, 2, 30, 0, 8, true},
    {4118, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, true},
    {4129, 4127, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 9, false},
    {4129, 4128, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 9, false},
    {4126, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 9, false},
    {4132, 4130, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 10, false},
    {4132, 4131, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 10, false},
    {4131, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 9, 0, 10, false},
    {4130, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 10, false},
    {4140, 4139, 10, 1, 0, 1, 0, 3, 4, 0, 0, 0, 11, false},
    {4137, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 11, false},
    {4138, 4137, 3, 6, 0, 1, 0, 65535, 65535, 0, 30, 0, 11, true},
    {4141, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 12, false},
    {4142, 4141, 3, 6, 0, 1, 0, 65535, 65535, 0, 30, 0, 12, true},
    {4148, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 13, false},
    {4157, 4155, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 14, false},
    {4157, 4156, 10, 1, 0, 1, 0, 65535, 65535, 0, 55, 0, 14, false},
    {4154, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job05FuncCommandTbl[1] = {
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

MtObject* cpJob05::ForceGaugeInfo::MyDTI::newInstance() const {
    return new (16u) cpJob05::ForceGaugeInfo;
}

MtObject* cpJob05::MyDTI::newInstance() const {
    return new (16u) cpJob05;
}

void* cpJob05::operator new(size_t sz, u32 align) {
    return cpJob05::getAllocator()->memAlloc(sz, align, cpJob05::DTI.getID());
}

void cpJob05::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob05CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob05BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job05", "RES_ID_M0005_CO_LMT", 768u);
    setJobMotion("job05", "RES_ID_M0005_AT_LMT", 1024u);
    setJobMotionParam("job05", "RES_ID_M0005_CO_MOTPARAM", 768u);
    setJobMotionParam("job05", "RES_ID_M0005_AT_MOTPARAM", 1024u);
    setJobParam("job05", "RES_ID_JOB05PARAM_AJP");
    setJumpParam("job05", "RES_ID_JOB05JMPPARAM_JMP");
    setCollision("job05", "RES_ID_JOB05_ATK_COL", 1u);
    setShlParam("job05", "RES_ID_JOB05_SHL");
    setEpvData("job05", "RES_ID_P_PL0005_EPV");
    setJobSe("job05", "RES_ID_JOB_05_SRQR");
    setStaminaParam("job05", "RES_ID_JOB05_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job05BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job05CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job05FuncCommandTbl;
    }
    if (mpHuman->isMaster()) {
        setCameraParam("job05", "RES_ID_PL05_CPL");
        mSlowRate = mpHuman->getJobAdjustParam(25u);
        mSlowTime = mpHuman->getJobAdjustParam(26u);
        mTransActTime = mpHuman->getJobAdjustParam(51u);
        unsigned short t0 = cContextInterface::getContextEquip(mpHuman->mContextInterface.mpContextInstance).mKindParamU8[2];
        mForceGauge.mGaugeMax_Gi = static_cast<float>(t0 * 1000);
        mForceGauge.mStockMax_Gi = static_cast<int>(static_cast<float>(t0 * 1000) / 1000.0f);
        mForceGauge.mNowGauge_Gi = 0.0f;
        setMagicChantParam("job05", "RES_ID_JOB05_CHANT");
    } else {
        mSlowRate = mpHuman->getJobAdjustParam(25u);
        mSlowTime = mpHuman->getJobAdjustParam(26u);
        mTransActTime = mpHuman->getJobAdjustParam(51u);
        unsigned short t0 = cContextInterface::getContextEquip(mpHuman->mContextInterface.mpContextInstance).mKindParamU8[2];
        mForceGauge.mGaugeMax_Gi = static_cast<float>(t0 * 1000);
        mForceGauge.mStockMax_Gi = static_cast<int>(static_cast<float>(t0 * 1000) / 1000.0f);
        mForceGauge.mNowGauge_Gi = 0.0f;
        setMagicChantParam("job05", "RES_ID_JOB05_CHANT");
    }
}

void cpJob05::setupJobDataSafeArea() {
    cContextInterface& pCon = mpHuman->getContextInterface();
    setGuardChargeMax(pCon.getContextEquip().getTShieldStorage());
    if (sArea::getInstance() != nullptr && static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        resetGuardCharge();
        writeContext(mpHuman->getContextInterface());
    }
}

void cpJob05::setup() {
    this->cpJobBase::setup();
}

void cpJob05::before() {
    this->cpJobBase::before();
    mIsCallSeLoop = false;
}

void cpJob05::kill() {
    if (!mIsCallSeInit) {
        return;
    }
    if (mIsCallSeLoop) {
        return;
    }
    endSe_CS08_12();
    mIsCallSeInit = false;
}

void cpJob05::updatePtr() {
    this->cpJobBase::updatePtr();
    if (mpShlLight == nullptr) {
        return;
    }
    if (mpShlLight->isEnable()) {
        return;
    }
    mpShlLight = nullptr;
}

void cpJob05::init() {
    cContextInterface& pCon = mpHuman->mContextInterface;
    switch (static_cast<u16>((cContextInterface::getCustomWork(pCon.mpContextInstance, pCon.mpContextCharacter) >> 8) & 7)) {
    case 0:
        mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
        break;
    case 1:
        mEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
        break;
    case 2:
        mEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
        break;
    case 3:
        mEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
        break;
    case 4:
        mEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
        break;
    default:
        mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
        break;
    }
    resetGuardCharge();
    addGuardCharge(cContextInterface::getFJobWork0(pCon.mpContextInstance), true);
    cContextInterface::setElementGuardTime(pCon.mpContextInstance, 0.0f);
}

void cpJob05::update() {
    cpJobBase::update();
    if (mpHuman->isHumanEnemy()) {
        mForceGauge.setGaugeMax_Gi(1000.0f);
        mForceGauge.setNowGauge_Gi(1000.0f);
    }
    cContextInterface& pCon = mpHuman->mContextInterface;
    if (!mpHuman->isMaster()) {
        readContext(pCon);
    } else {
        writeContext(pCon);
    }
    mIsElementalGuard = false;
    if (mHateAttackMinimumMoveTimer > 0.0f) {
        mHateAttackMinimumMoveTimer -= mpHuman->getDeltaTime();
        if (mHateAttackMinimumMoveTimer < 0.0f) {
            mHateAttackMinimumMoveTimer = 0.0f;
        }
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->getInputPtr()->mBtnInfo.on.attack2) {
            mRightUpButtonTimer += sMain::getInstance()->getDeltaTime();
        } else {
            mRightUpButtonTimer = 0.0f;
        }
        if (mpHuman->getInputPtr()->mBtnInfo.on.mainWeapon) {
            mRBButtonTimer += sMain::getInstance()->getDeltaTime();
        } else {
            mRBButtonTimer = 0.0f;
        }
    }
    if (mElemChangeInterval > 0.0f) {
        mElemChangeInterval -= sMain::getInstance()->getDeltaTime();
    }
    if (mGuardModeNoCancelTimer > 0.0f) {
        mGuardModeNoCancelTimer -= sMain::getInstance()->getDeltaTime();
    }
    checkGCAction();
    f32 eleGuardTime = mpHuman->mContextInterface.getElementGuardTime();
    if (eleGuardTime > 0.0f) {
        if (mpHuman->isDead()) {
            eleGuardTime = 0.0f;
        }
        if (!mIsElementGuardEff) {
            mIsElementGuardEff = true;
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(nHuman::CUSTOM_SKILL_ID_01)));
            sEffectExt::EfcParam param;
            uDDOModel* pMod = nullptr;
            if (mpHuman->mpEquip != nullptr) {
                pMod = mpHuman->mpEquip->getWeapon(0);
            }
            if (pMod != nullptr) {
                u32 indexOffset = 0;
                if (mpHuman->getContextPlayerInfo() != nullptr) {
                    if (mpHuman->getContextPlayerInfo()->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_01) >= nHuman::HM_SKILL_LV_06) {
                        indexOffset = 1;
                    }
                }
                param.setParent(pMod, -1);
                mpHuman->mpEffectStatusManager->setSynchronizeEffect(0x2000000000000ul, sEffectExt::EFC_END_TYPE_FINISH, pEpv, indexOffset, 0, param, mpHuman);
            } else {
                mIsElementGuardEff = false;
            }
        }
        mpHuman->mpEffectStatusManager->onSyncFlag(0x2000000000000ul);
        eleGuardTime -= mpHuman->getDeltaTime();
        if (eleGuardTime <= 0.0f) {
            mIsElementGuardEff = false;
            rSoundRequest* pRes = mpHuman->getCstmMotionSe(nHuman::CUSTOM_SKILL_ID_01);
            static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 131, mpHuman, mpHuman, 12);
            eleGuardTime = 0.0f;
        }
        mpHuman->mContextInterface.setElementGuardTime(eleGuardTime);
    }
    updateElementOutline();
    updateGuardInfo();
    updateSaintWall();
}

void cpJob05::checkGCAction() {
    static const cpInput::KEY_CMD_DEF AttackCmdList[5] = {cpInput::KCD_NEUTRAL, cpInput::KCD_BACK, cpInput::KCD_NEUTRAL, cpInput::KCD_FRONT, cpInput::KCD_END};
    static const cpInput::KEY_CMD_DEF BackStepCmdList[5] = {cpInput::KCD_NEUTRAL, cpInput::KCD_FRONT, cpInput::KCD_NEUTRAL, cpInput::KCD_BACK, cpInput::KCD_END};
    static const cpInput::KEY_CMD_DEF AttackKeyboardCmdList[5] = {cpInput::KCD_NEUTRAL, cpInput::KCD_FRONT, cpInput::KCD_NEUTRAL, cpInput::KCD_FRONT, cpInput::KCD_END};
    static const cpInput::KEY_CMD_DEF BackStepKeyboardCmdList[5] = {cpInput::KCD_NEUTRAL, cpInput::KCD_BACK, cpInput::KCD_NEUTRAL, cpInput::KCD_BACK, cpInput::KCD_END};
    if (!mpHuman->isMaster()) {
        return;
    }
    if (!checkSkillLevel(nHuman::ACT_JOB_05_GC_HATE_ATTACK_PRE, nHuman::HM_SKILL_LV_01)) {
        setTransActTimer(0.0f);
        return;
    }
    if (!mpHuman->checkEnableMenuUIAct()) {
        return;
    }
    if (mTransActTimer > 0.0f) {
        bool isTrans = false;
        if (mpHuman->isObjStatusOld(1) && mpHuman->getInputPtr() != nullptr) {
            if (mpHuman->getInputPtr()->checkCommandList(sInputManager::getInstance()->getInputMode() == 0 ? AttackCmdList : AttackKeyboardCmdList)) {
                if (mpHuman->getActionRequestPtr() != nullptr) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB_05_GC_HATE_ATTACK_PRE);
                }
                setTransActTimer(0.0f);
                isTrans = true;
            } else if (mpHuman->getInputPtr()->checkCommandList(sInputManager::getInstance()->getInputMode() == 0 ? BackStepCmdList : BackStepKeyboardCmdList)) {
                if (mpHuman->getActionRequestPtr() != nullptr) {
                    mpHuman->getActionRequestPtr()->requestAction(nHuman::ACT_JOB_05_GC_BACK_STEP);
                }
                setTransActTimer(0.0f);
                isTrans = true;
            }
        }
        if (isTrans) {
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0083, level, param, 0)) {
                mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 14, level, false);
            }
        }
        mTransActTimer -= mpHuman->getDeltaTime();
    }
}

void cpJob05::updateElementOutline() {
    bool isOutline = mpHuman->isObjStatus(0x2000) || mpHuman->isBattleModel();
    if (isOutline) {
        u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
        if (actNo >= nHuman::ACT_ENEMY_CLIMB_JOLT_L && actNo <= nHuman::ACT_ENEMY_CLIMB_JOLT_M_END) {
            isOutline = false;
        }
    }
    if (!isOutline) {
        mOutlineTimer = 0.0f;
        return;
    }
    if (mOutlineTimer <= 0.0f) {
        mOutlineTimer = mpHuman->getJobAdjustParam(56);
        u32 outlineIndex = 23;
        switch (mEnchantType) {
        case nDDOGame::ELEMENT_TYPE_FIRE:
            outlineIndex = 23;
            break;
        case nDDOGame::ELEMENT_TYPE_ICE:
            outlineIndex = 24;
            break;
        case nDDOGame::ELEMENT_TYPE_THUNDER:
            outlineIndex = 25;
            break;
        case nDDOGame::ELEMENT_TYPE_HOLY:
            outlineIndex = 26;
            break;
        case nDDOGame::ELEMENT_TYPE_DARK:
            outlineIndex = 27;
            break;
        default:
            break;
        }
        if (mpHuman->mpEquip != nullptr) {
            uDDOModel* pMod = mpHuman->mpEquip->getWeapon(1);
            if (pMod != nullptr) {
                pMod->requestOutline(outlineIndex);
            }
        }
    }
    mOutlineTimer -= mpHuman->getDeltaTime();
}

void cpJob05::updateGuardInfo() {
    if ((mpHuman->mObjStatusOld & 32800) != 0) {
        return;
    }
    mIsGuardMode = false;
    mpHuman->getObjCollisionPtr()->killNode(1, 2);
    mpHuman->getObjCollisionPtr()->killNode(1, 17);
    mpHuman->getObjCollisionPtr()->killNode(1, 16);
    u32 work = 0;
    bool isGuardCancel = cheakSequence(*mpHuman, 7, 1, work);
    bool isGuardAction = false;
    if (mpHuman->getStateActionPtr()->getStateNo() == 289) {
        return;
    }
    if (mpHuman->getStateActionPtr()->getStateNo() == 290) {
        return;
    }
    if (mpHuman->isInvolveOCDAction()) {
        return;
    }
    switch (mpHuman->getActMgrPtr()->getActionNo()) {
    case 8201: case 8203: case 8204: case 8205: case 8206: case 8208: case 8211: case 8212:
        isGuardAction = true;
        break;
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->checkEnableMenuUIAct() && !mpHuman->isItemMode()) {
            if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
                if (isGuardCancel | isGuardAction) {
                    mIsGuardMode = true;
                    if (mSaintWallInfo.mIsActive) {
                        if (mSaintWallInfo.mLevel == cSaintWallInfo::WL_2) {
                            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 17, false, 0xffffffffu);
                        } else {
                            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 16, false, 0xffffffffu);
                        }
                    } else {
                        mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 2, false, 0xffffffffu);
                    }
                }
            }
        }
    } else if (isGuardAction) {
        mIsGuardMode = true;
        if (mSaintWallInfo.mIsActive) {
            if (mSaintWallInfo.mLevel == cSaintWallInfo::WL_2) {
                mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 17, false, 0xffffffffu);
            } else {
                mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 16, false, 0xffffffffu);
            }
        } else {
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 2, false, 0xffffffffu);
        }
    }
    mJustGuardTimer -= mpHuman->getDeltaTime();
    mJustGuardTimer = mJustGuardTimer < 0.0f ? 0.0f : mJustGuardTimer;
    if (mpHuman->checkEnableMenuUIAct()) {
        if (mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
            mJustGuardTimer = mpHuman->getJobAdjustParam(1);
            s32 level;
            s32 param;
            if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0087, level, param, 0)) {
                mJustGuardTimer = static_cast<f32>(param) + mJustGuardTimer;
            }
        }
    }
    mIsGuardImpactMode = false;
    u32 act_no = mpHuman->getActMgrPtr()->getActionNo();
    if (act_no == 4151) {
        mIsGuardImpactMode = true;
        return;
    }
    if (act_no == 4149) {
        mIsGuardImpactMode = true;
        return;
    }
    if (act_no == 4148) {
        mIsGuardImpactMode = true;
    }
}

void cpJob05::updateSaintWall() {
    if (!mSaintWallInfo.mIsActive) {
        return;
    }
    nHuman::CUSTOM_SKILL_ENUM skillID = nHuman::CUSTOM_SKILL_ID_07;
    nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(skillID);
    if (mpHuman->isDead()) {
        mSaintWallInfo.mTimer = 0.0f;
    }
    if (mSaintWallInfo.mTimer <= 0.0f) {
        mSaintWallInfo.clear();
        u32 seNo = skillLv > nHuman::HM_SKILL_LV_05 ? 231 : 131;
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, seNo, mpHuman, mpHuman, 151);
        return;
    }
    mSaintWallInfo.mTimer -= mpHuman->getDeltaTime();
    if (!mSaintWallInfo.mIsDefense) {
        if (mIsGuardMode) {
            mSaintWallInfo.mIsDefense = true;
            if (!mSaintWallInfo.mIsGuardEff) {
                if (callSaintWallLoopEffect(288230376151711744ULL, 0)) {
                    mSaintWallInfo.mIsGuardEff = true;
                    u32 seNo = skillLv > nHuman::HM_SKILL_LV_05 ? 211 : 111;
                    rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
                    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, seNo, mpHuman, mpHuman, 151);
                }
            }
        } else if (!mSaintWallInfo.mIsGuardLoopEff) {
            if (callSaintWallLoopEffect(144115188075855872ULL, 2)) {
                mSaintWallInfo.mIsGuardLoopEff = true;
            }
        }
    } else if (!mSaintWallInfo.mIsGuardEff) {
        mSaintWallInfo.mIsDefense = false;
        if (callSaintWallLoopEffect(144115188075855872ULL, 2)) {
            mSaintWallInfo.mIsGuardLoopEff = true;
        }
        u32 seNo = skillLv > nHuman::HM_SKILL_LV_05 ? 200 : 100;
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, seNo, mpHuman, mpHuman, 151);
    }
    if (mSaintWallInfo.mIsGuardEff) {
        bool keep_saintwall = mpHuman->isObjStatusOld(128ULL) || mIsGuardMode;
        if (keep_saintwall && !mIsGuardImpactMode) {
            mpHuman->mpEffectStatusManager->onSyncFlag(288230376151711744ULL);
        } else {
            mSaintWallInfo.mIsGuardEff = false;
        }
    } else {
        mpHuman->mpEffectStatusManager->onSyncFlag(144115188075855872ULL);
    }
}

void cpJob05::after() {
    this->cpJobBase::after();
    if (!mIsCallSeInit) {
        return;
    }
    if (mIsCallSeLoop) {
        return;
    }
    endSe_CS08_12();
    mIsCallSeInit = false;
}

__attribute__((weak)) void cpJob05::chargeGuardGageCalc(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::chargeGuardGageCalc")
    /* stub */
}

void cpJob05::addGuardCharge(f32 add, bool isNoEff) {
    s32 oldStockNum = getGuardChargeStock();
    bool oldIsComplete = isCompleteGuardCharge();
    mForceGauge.addNowGauge(add);
    if (mpHuman->isMyPlayer()) {
        if (!isNoEff) {
            if (oldStockNum < getGuardChargeStock()) {
                static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 214, mpHuman, mpHuman, -1);
            }
        }
        if (!oldIsComplete && isCompleteGuardCharge()) {
            rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
            sEffectExt::EfcParam param;
            param.setParent(mpHuman, -1);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 0, 0, param, mpHuman);
            mpHuman->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
            for (u32 i = 0; i < 4; i++) {
                uDDOModel* pWep = mpHuman->mpEquip->getWeapon(i);
                if (pWep) {
                    pWep->requestOutline(sEffectExt::OUTLINE_CS_JUSTRELOAD);
                }
            }
        }
    }
}

__attribute__((weak)) void cpJob05::callbackGuard(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackGuard")
    /* stub */
}

void cpJob05::callbackGuard_make(cHitInfo* pHitInfo) {
    if (pHitInfo != nullptr) {
        if (pHitInfo->mpGuardInfo != nullptr) {
            if (this->mIsGuardImpactMode) {
                u32 ajustParamIndex = 75;
                ajustParamIndex += 2;
                u32 skill_lv = this->mpHuman->getCustomSkillLv(nHuman::CUSTOM_SKILL_ID_13);
                if (skill_lv > 5) {
                    ajustParamIndex++;
                }
                f32 adj_value = this->mpHuman->getJobAdjustParam(ajustParamIndex);
                pHitInfo->mpGuardInfo->addGuardDefenceAdj(nObjCollision::GUARD_DEFENCE_ADJ_ABILITY, adj_value);
            }
        }
    }
}

void cpJob05::callbackGuard_calc(cHitInfo* pHitInfo) {
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1) {
        return;
    }
    if (mJustGuardTimer > 0.0f) {
        pHitInfo->mpGuardInfo->mIsJustGuardSuccess = true;
    }
}

void cpJob05::callbackGuardEffect(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mpAtkModel == nullptr || pHitInfo->mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo->mIsJustGuardSuccess) {
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 5, 41, param, mpHuman);
    }
    if (mSaintWallInfo.mIsDefense) {
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(
            mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(7))));
        if (pEpv != nullptr) {
            sEffectExt::EfcParam param;
            uDDOModel* pMod = nullptr;
            if (mpHuman->mpEquip != nullptr) {
                pMod = reinterpret_cast<uDDOModel*>(mpHuman->mpEquip->getWeapon(0u));
            }
            s32 indexOffset = mSaintWallInfo.mLevel == cSaintWallInfo::WL_2 ? 2 : 1;
            param.setParent(pMod, -1);
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, indexOffset, 1, param, mpHuman);
        }
    } else {
        cpJobBase::callbackGuardEffect(pHitInfo);
    }
}

void cpJob05::callbackAttack(cHitInfo* pHitInfo) {
    if (this->mpHuman != nullptr) {
        u32 actNo = this->mpHuman->getActMgrPtr()->getActionNo();
        if (this->mpHuman->isMyPlayer() && (actNo == 0x2000u || actNo == 0x2001u)) {
            nDDOUtility::requestOnTutorialFlg(19);
        }
    }
}

void cpJob05::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
}

void cpJob05::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mCommonInfo.mpAttackParam == nullptr || pHitInfo->mCommonInfo.mpDfdModel == nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 20 && pHitInfo->mCommonInfo.mpAttackParam->mAttackID != 21) {
        return;
    }
    f32 addhate = 0.0f;
    f32 subhate = 0.0f;
    switch (pHitInfo->mCommonInfo.mpAttackParam->mAttackID) {
    case 20:
        addhate = mpHuman->getJobAdjustParam(58);
        subhate = mpHuman->getJobAdjustParam(6);
        break;
    case 21:
        addhate = mpHuman->getJobAdjustParam(60);
        subhate = mpHuman->getJobAdjustParam(7);
        break;
    default:
        break;
    }
    if (pHitInfo->mCommonInfo.mpDfdModel->isCharacter()) {
        uCharacter* pChar = static_cast<uCharacter*>(pHitInfo->mCommonInfo.mpDfdModel);
        if (pChar != nullptr) {
            cEvaluationName::cEvaluation* pEva = pChar->getEvaluation();
            if (pEva != nullptr) {
                pEva->addEvaluation(mpHuman, 5, addhate, subhate, false, true, 0.0f, false);
            }
        }
    }
}

void cpJob05::callbackCatch_Shl(cShlNotifyInfo* pInfo) {
    uDDOModel* t0 = pInfo->mpDfdModel;
    const s16 t1 = pInfo->mpDfdGeom->mpSrcGeom->mJnt0;
    uHuman* t2 = mpHuman;
    t2->mpClimbEnemy = t0;
    u32 t3 = t0->getUnitParam();
    t2->mClimbEnemyUId = t3;
    t2->mClimbJointNo = t1;
    cContextInterface::setClimbEnemyUId(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter, t3);
    cContextInterface::setClimbEnemyJointNo(t2->mContextInterface.mpContextInstance, t2->mContextInterface.mpContextCharacter, mpHuman->getClimbJointNo());
}

void cpJob05::callbackAttackTest_ShlNotify(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mpAtkModel == nullptr || !pHitInfo->mpAtkModel->isShlBase()) {
        return;
    }
    uShlBase* pShl = static_cast<uShlBase*>(pHitInfo->mpAtkModel);
    if (pShl->getShlId() == nShlBase::SHL_ID_JOB05_CS12 && pHitInfo->mpDfdModel != nullptr) {
        bool can_hit = true;
        if (pHitInfo->mpDfdModel->isOmModel()) {
            can_hit = false;
            uOmModel* p_om = static_cast<uOmModel*>(pHitInfo->mpDfdModel);
            if (p_om->getOmCtrl() != nullptr) {
                switch (p_om->getOmCtrl()->mOmID) {
                case 522232:
                case 522233:
                case 522234:
                case 522235:
                case 522236:
                    can_hit = true;
                    break;
                }
            }
        }
        if (can_hit) {
            mIsForceAnchorSuccess = true;
            s32 jntNo = pHitInfo->mpDfdGeom->mpSrcGeom->mJnt0;
            mpHuman->setClimbEnemy(pHitInfo->mpDfdModel);
            mpHuman->setClimbEnemyUId(pHitInfo->mpDfdModel->getUnitParam());
            mpHuman->setClimbJointNo(jntNo);
            cContextInterface& pInterface = mpHuman->getContextInterface();
            pInterface.setClimbEnemyUId(mpHuman->getClimbEnemyUId());
            pInterface.setClimbEnemyJointNo(mpHuman->getClimbJointNo());
        }
    }
}

u32 cpJob05::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    if (mpHuman != nullptr) {
        if (mpHuman->getInvincibleTime() > 0.0f) {
            if (!mIsGuardMode) {
                if (mpHuman->uDDOModel::mIsHumanEnemy) {
                    if ((mpHuman->mObjStatusOld & 256ul) == 0) {
                        mpHuman->getActMgrPtr()->getActionNo();
                    }
                }
                return attr & 0xFFFFFDFFu;
            }
        }
        if (mpHuman->uDDOModel::mIsHumanEnemy && ((mpHuman->mObjStatusOld & 256ul) == 0)) {
            return ((mpHuman->getActMgrPtr()->getActionNo() - 8201u) <= 11u) ? attr : (attr & 0xFFFFFDFFu);
        }
    }
    return attr;
}

void cpJob05::callbackOcdSeal() {
    cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 0.0f);
    mIsElementGuardEff = false;
    mSaintWallInfo.mTimer = 0.0f;
}

void cpJob05::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (!mpHuman->checkCanCounter(HitInfo)) {
        return;
    }
    
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    bool isSuccess = false;
    
    switch (actNo) {
    case nHuman::ACT_JOB05_CUSTOM10:
        {
            f32 angle = mpHuman->getJobAdjustParam(0x43);
            f32 comp = cos(angle * 0.0174532942f);
            MtVector3 dmDir(HitInfo.mCommonInfo.mDamageDir);
            dmDir.y = 0.0f;
            if (dmDir.length() > 0.001f) {
                dmDir = dmDir.normalize();
            }
            f32 cosign = cos(nDDOMath::calcAngle(dmDir, mpHuman->mQuat.getDirection()));
            if (cosign >= comp) {
                isSuccess = true;
            }
        }
        break;
    case nHuman::ACT_JOB05_CUSTOM10_FORCE:
        isSuccess = true;
        break;
    }
    
    if (isSuccess) {
        MtMatrix mat;
        nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, HitInfo.mCommonInfo.mDamageDir, MtVector3::Zero);
        mpHuman->mDamageQuat.setRotationMatrix(mat);
    
        if (mpHuman->isMaster()) {
            mIsCanStunShieldCounter = true;
        }
    
        mpHuman->clearHitEffectFlag(HitInfo);
        mpHuman->clearHitSEFlag(HitInfo);
        mpHuman->clearHitStop(HitInfo);
        mpHuman->clearPhysAttack(HitInfo);
        mpHuman->clearMgcAttack(HitInfo);
        mpHuman->clearShrinkDamage(HitInfo);
        mpHuman->clearBlowDamage(HitInfo);
        mpHuman->clearDownDamage(HitInfo);
        mpHuman->setAnyFlag(HitInfo, 0x18000);
    }
}

bool cpJob05::changeElement(cpJob05::CHANGE_ELEMENT_MODE mode) {
    if (!mpHuman->isMaster()) {
        return false;
    }
    if (!mpHuman->checkEnableMenuUIAct()) {
        return false;
    }
    if (sInputManager::getInstance()->getInputMode() != 0) {
        const cpInput::stChantInfo& chantInfo = mpHuman->getInputPtr()->mChantInfo;
        if (mpHuman->isPlayer()) {
            f32 angle = atan2f(chantInfo.mvX, chantInfo.mvY);
            const MtVector2 v(chantInfo.mvX, chantInfo.mvY);
            if (v.length() > 0.8f) {
                setElementType(angle);
            }
        }
    } else {
        const cpInput::stMoveInfo& moveInfo = mpHuman->getInputPtr()->mMoveInfo;
        if (mpHuman->isPlayer()) {
            f32 angle = atan2f(moveInfo.lvLX, moveInfo.lvLY);
            const MtVector2 v(moveInfo.lvLX, moveInfo.lvLY);
            if (v.length() > 0.8f) {
                setElementType(angle);
            }
        }
    }
    const cpInput::stBtnInfo& btnInfo = mpHuman->getInputPtr()->mBtnInfo;
    switch (mode) {
    case CE_MODE_A: {
        bool trg;
        if (sInputManager::getInstance()->getInputMode() != 0) {
            trg = btnInfo.trg.attack1 || btnInfo.trg.attack2;
        } else {
            trg = btnInfo.trg.attack2;
        }
        if (!trg) {
            return false;
        }
        if (mTmpEnchantType == nDDOGame::ELEMENT_TYPE_INIT) {
            return false;
        }
        if (mpHuman->isMyPlayer() && mTmpEnchantType != mEnchantType) {
            nDDOUtility::requestOnTutorialFlg(77);
        }
        mEnchantType = mTmpEnchantType;
        cContextInterface& pCon = mpHuman->getContextInterface();
        writeContext(pCon);
        break;
    }
    case CE_MODE_B: {
        bool rel;
        if (sInputManager::getInstance()->getInputMode() != 0) {
            rel = btnInfo.rel.attack1 || btnInfo.rel.attack2;
        } else {
            rel = btnInfo.rel.attack2;
        }
        if (!rel) {
            return false;
        }
        if (mTmpEnchantType != nDDOGame::ELEMENT_TYPE_INIT) {
            if (mpHuman->isMyPlayer() && mTmpEnchantType != mEnchantType) {
                nDDOUtility::requestOnTutorialFlg(77);
            }
            mEnchantType = mTmpEnchantType;
            cContextInterface& pCon = mpHuman->getContextInterface();
            writeContext(pCon);
        }
        break;
    }
    default:
        return false;
    }
    mElemChangeInterval = 15.0f;
    return true;
}

void cpJob05::setElementType(f32 angle) {
    nHuman::HM_SKILL_LV SkillLv = getElementChangeLV();
    nDDOGame::ELEMENT_TYPE old = mTmpEnchantType;
    if (SkillLv >= nHuman::HM_SKILL_LV_01) {
        if (angle > 0.6283186f && angle <= 1.8849558f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
        } else if (angle > 1.8849558f && angle <= 3.141593f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
        } else if (angle > -3.141593f && angle <= -1.8849558f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
        } else if (angle > -1.8849558f && angle <= -0.6283186f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
        } else {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
        }
    } else {
        if (angle > -1.8849558f && angle <= -0.6283186f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
        } else if (angle > -0.6283186f && angle <= 0.6283186f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
        } else if (angle > 0.6283186f && angle <= 1.8849558f) {
            mTmpEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
        }
    }
    if (old != mTmpEnchantType) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(mpHuman->mpMotionSe->getRequest(3), 213, mpHuman);
    }
}

nHuman::HM_SKILL_LV cpJob05::getElementChangeLV() const {
    u32 ActNo = nHuman::ACT_JOB_05_ELEMENT_CHANGE_LOOP_A;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(ActNo, nHuman::JOB_ID_05);
    nHuman::HM_SKILL_LV SkillLv = mpHuman->getNormalSkillLv(skillID);
    return SkillLv;
}

nDDOGame::ELEMENT_TYPE cpJob05::getEnchantType() {
    uHuman* const t1 = mpHuman;
    if (t1 == nullptr) {
        return nDDOGame::ELEMENT_TYPE_FIRE;
    }
    if (!t1->isMaster()) {
        cContextInterface& Con = t1->mContextInterface;
        switch (static_cast<u16>((cContextInterface::getCustomWork(Con.mpContextInstance, Con.mpContextCharacter) >> 8) & 7)) {
        case 0:
            mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
            break;
        case 1:
            mEnchantType = nDDOGame::ELEMENT_TYPE_ICE;
            break;
        case 2:
            mEnchantType = nDDOGame::ELEMENT_TYPE_THUNDER;
            break;
        case 3:
            mEnchantType = nDDOGame::ELEMENT_TYPE_HOLY;
            break;
        case 4:
            mEnchantType = nDDOGame::ELEMENT_TYPE_DARK;
            break;
        default:
            mEnchantType = nDDOGame::ELEMENT_TYPE_FIRE;
            break;
        }
        resetGuardCharge();
        addGuardCharge(cContextInterface::getFJobWork0(Con.mpContextInstance), true);
    }
    return mEnchantType;
}

bool cpJob05::checkGuardCharge() const {
    return static_cast<int>(mForceGauge.mNowGauge_Gi / 1000.0f) != 0;
}

void cpJob05::subGuardChargeStockSize(f32 stockNum) {
    f32 stocksize = stockNum * 1000.0f;
    s32 level;
    s32 param;
    f32 abilityrate;
    if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0084, level, param, 0)) {
        abilityrate = static_cast<f32>(param) / 100.0f;
        stocksize *= abilityrate;
    }
    mForceGauge.addNowGauge(-stocksize);
}

bool cpJob05::isElementChangeAction() const {
    return (mpHuman->getActMgrPtr()->getActionNo() - 8220u) <= 5u;
}

bool cpJob05::isButtonNagaoshi(u32 inputType) const {
    if (inputType == 8) {
        const f32 t0 = mRBButtonTimer;
        return t0 > mpHuman->getJobAdjustParam(49u);
    } else {
        if (inputType == 2) {
            return mRightUpButtonTimer > 10.0f;
        } else {
            return false;
        }
    }
}

void cpJob05::callbackEquipJob(nCharacterData::EQUIP_SLOT_TYPE category) {
    if (category == nCharacterData::EQUIP_SLOT_WEP_MAIN) {
        calcEquipParam();
        if (mpHuman->isMaster()) {
            writeContext(mpHuman->getContextInterface());
        }
        mIsElementGuardEff = false;
        mSaintWallInfo.mIsGuardLoopEff = false;
    }
}

bool cpJob05::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    if (mpHuman == nullptr) {
        return false;
    }
    u32 tmpAct = -1;
    nHuman::GROW_NORMAL_SKILL_ENUM skillID;
    nHuman::HM_SKILL_LV SkillLv;
    bool result = false;
    if (ActNo == nHuman::ACT_JOB_05_GC_HATE_ATTACK_PRE || ActNo == nHuman::ACT_JOB_05_GC_HATE_ATTACK || ActNo == nHuman::ACT_JOB_05_GC_BACK_STEP) {
        tmpAct = nHuman::ACT_JOB_05_GC_HATE_ATTACK_PRE;
    } else if (ActNo == nHuman::ACT_JOB_05_BASE_S_02) {
        tmpAct = nHuman::ACT_JOB_05_BASE_S_01;
    }
    skillID = cHumanActId::getNormalSkillId(tmpAct, nHuman::JOB_ID_05);
    SkillLv = mpHuman->getNormalSkillLv(skillID);
    if (SkillLv >= skillLv) {
        result = true;
    }
    return result;
}

bool cpJob05::callSaintWallLoopEffect(u64 syncFlag, u32 ElementNo) {
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(
        mpHuman->getCustomEffectEpvIndex(static_cast<nHuman::CUSTOM_SKILL_ENUM>(7))));
    if (pEpv == nullptr) {
        return true;
    }
    sEffectExt::EfcParam param;
    uDDOModel* pMod = nullptr;
    if (mpHuman->mpEquip != nullptr) {
        pMod = reinterpret_cast<uDDOModel*>(mpHuman->mpEquip->getWeapon(0u));
    }
    if (pMod == nullptr) {
        return false;
    }
    u32 indexOffset = 0;
    if (mSaintWallInfo.mLevel == cSaintWallInfo::WL_2) {
        indexOffset = 1;
    }
    param.setParent(pMod, -1);
    mpHuman->mpEffectStatusManager->setSynchronizeEffect(syncFlag, sEffectExt::EFC_END_TYPE_FINISH, pEpv, 1 + indexOffset, ElementNo, param, mpHuman);
    mpHuman->mpEffectStatusManager->onSyncFlag(syncFlag);
    return true;
}

void cpJob05::setupSaintWall(nHuman::HM_SKILL_LV SkillLv, f32 Timer) {
    if (mSaintWallInfo.mIsActive) {
        mSaintWallInfo.mTimer = Timer;
        return;
    }
    
    mSaintWallInfo.mIsActive = true;
    mSaintWallInfo.mTimer = Timer;
    const nHuman::CUSTOM_SKILL_ENUM skillID = static_cast<nHuman::CUSTOM_SKILL_ENUM>(7);
    u32 seNo = 101u;
    if (static_cast<s32>(SkillLv) >= 6) {
        mSaintWallInfo.mLevel = cSaintWallInfo::WL_2;
        seNo = 201u;
    }
    rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, seNo, mpHuman, mpHuman, 151);
    callSaintWallLoopEffect(0x200000000000000ul, 2u);
    
    rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(
        static_cast<cpEffectProvider::EPV_TYPE>(mpHuman->getCustomEffectEpvIndex(skillID)));
    if (pEpv != nullptr) {
        sEffectExt::EfcParam param;
        uDDOModel* pMod = nullptr;
        if (mpHuman->mpEquip != nullptr) {
            pMod = reinterpret_cast<uDDOModel*>(mpHuman->mpEquip->getWeapon(0u));
        }
        s32 indexOffset = mSaintWallInfo.mLevel == cSaintWallInfo::WL_2 ? 2 : 1;
        param.setParent(pMod, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, indexOffset, 3, param, mpHuman);
    }
}

void cpJob05::reqestSe_CS08_12_Init(nHuman::CUSTOM_SKILL_ENUM skillID) {
    mIsCallSeInit = false;
    mIsCallSeLoop = false;
    mTargetUID_CS08_12 = 0xffffffffu;
    mCallSeCustomId = skillID;
    nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(skillID);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(skillID, mpHuman->getJob());
    if (skillLv > maxLv) {
        skillLv = maxLv;
    }
    mIsCallSeInit = true;
    rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
    if (pRes == nullptr) {
        return;
    }
    u32 rodSeId = 0;
    if (skillLv >= nHuman::HM_SKILL_LV_06) {
        if (skillID == nHuman::CUSTOM_SKILL_ID_08) {
            rodSeId = 221;
        } else if (skillID == nHuman::CUSTOM_SKILL_ID_12) {
            rodSeId = 221;
        }
    } else {
        if (skillID == nHuman::CUSTOM_SKILL_ID_08) {
            rodSeId = 121;
        } else if (skillID == nHuman::CUSTOM_SKILL_ID_12) {
            rodSeId = 121;
        }
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, rodSeId, mpHuman, mpHuman, 150);
    uDDOModel* pTarget;
    if (skillID == nHuman::CUSTOM_SKILL_ID_08) {
        pTarget = mpHuman->getTarget();
    } else {
        pTarget = mpHuman->getClimbEnemy();
    }
    if (pTarget == nullptr) {
        return;
    }
    u32 emSeId = 0;
    mTargetUID_CS08_12 = pTarget->mUnitParam;
    if (skillLv >= nHuman::HM_SKILL_LV_06) {
        if (skillID == nHuman::CUSTOM_SKILL_ID_08) {
            emSeId = 211;
        } else if (skillID == nHuman::CUSTOM_SKILL_ID_12) {
            emSeId = 211;
        }
    } else {
        if (skillID == nHuman::CUSTOM_SKILL_ID_08) {
            emSeId = 111;
        } else if (skillID == nHuman::CUSTOM_SKILL_ID_12) {
            emSeId = 111;
        }
    }
    static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRes, emSeId, mTargetUID_CS08_12, pTarget, -1, 0u, nullptr, nullptr);
}

void cpJob05::reqestSe_CS08_12_Loop() {
    mIsCallSeLoop = true;
}

void cpJob05::endSe_CS08_12() {
    nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(mCallSeCustomId);
    nHuman::HM_SKILL_LV maxLv = cHumanActId::getCustomSkillLvMax(mCallSeCustomId, mpHuman->getJob());
    if (skillLv > maxLv) {
        skillLv = maxLv;
    }
    rSoundRequest* pRes = mpHuman->getCstmMotionSe(mCallSeCustomId);
    if (pRes != nullptr) {
        u32 rodSeId = 0;
        if (skillLv >= nHuman::HM_SKILL_LV_06) {
            if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_08) {
                rodSeId = 220;
            } else if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_12) {
                rodSeId = 220;
            }
        } else {
            if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_08) {
                rodSeId = 120;
            } else if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_12) {
                rodSeId = 120;
            }
        }
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, rodSeId, mpHuman, mpHuman, 150);
        if (mTargetUID_CS08_12 != 0xffffffffu) {
            u32 emSeId = 0;
            if (skillLv >= nHuman::HM_SKILL_LV_06) {
                if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_08) {
                    emSeId = 210;
                } else if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_12) {
                    emSeId = 210;
                }
            } else {
                if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_08) {
                    emSeId = 110;
                } else if (mCallSeCustomId == nHuman::CUSTOM_SKILL_ID_12) {
                    emSeId = 110;
                }
            }
            static_cast<sSoundExt*>(sSound::getInstance())->requestSe(pRes, emSeId, mTargetUID_CS08_12, 0u, nullptr, nullptr);
        }
        mTargetUID_CS08_12 = 0xffffffffu;
    }
    mCallSeCustomId = static_cast<nHuman::CUSTOM_SKILL_ENUM>(255);
}

void cpJob05::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if ((mpHuman->getActMgrPtr()->getActionNo() - 4151u) <= 1u) {
        mpHuman->attackParamReplace(pHitInfo, 2);
    }
}

bool cpJob05::isCS13BtnReleased(const bool check_trg) {
    if (mpHuman == nullptr) {
        return false;
    }
    if (mpHuman->mpKeyCommand == nullptr) {
        return false;
    }
    bool flag = mpHuman->mpKeyCommand->checkCustomHoldOFF(13, true);
    if (flag) {
        return true;
    }
    if (check_trg) {
        if (!mpHuman->checkEnableMenuUIAct()) {
            return false;
        }
        const cpInput::stBtnInfo& btnInfo = mpHuman->getInputPtr()->mBtnInfo;
        if (sInputManager::getInstance()->getInputMode() != 0) {
            flag = btnInfo.trg.attack1 || btnInfo.trg.attack2;
        } else {
            flag = mpHuman->mpKeyCommand->checkCustomContinueTrg(13);
        }
    }
    if (flag) {
        return true;
    }
    return false;
}

void cpJob05::callbackCSChange() {
    if (mSaintWallInfo.mIsActive) {
        nHuman::CUSTOM_SKILL_ENUM skillID = nHuman::CUSTOM_SKILL_ID_07;
        nHuman::HM_SKILL_LV skillLv = mpHuman->getCustomSkillLv(skillID);
        mSaintWallInfo.clear();
        u32 seNo = 131;
        if (skillLv >= nHuman::HM_SKILL_LV_06) {
            seNo = 231;
        }
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(skillID);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, seNo, mpHuman, mpHuman, nHuman::JOINT_LEFT_CONST);
    }
    f32 eleGuardTime = mpHuman->getContextInterface().getElementGuardTime();
    if (eleGuardTime > 0.0f) {
        mIsElementGuardEff = false;
        rSoundRequest* pRes = mpHuman->getCstmMotionSe(nHuman::CUSTOM_SKILL_ID_01);
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pRes, 131, mpHuman, mpHuman, nHuman::JOINT_LEFT_HAND);
        mpHuman->getContextInterface().setElementGuardTime(0.0f);
    }
}

// Approximate from the ELF

const MtDTI& cpJob05::getDTI() const {
    return cpJob05::DTI;
}

const MtDTI& cpJob05::ForceGaugeInfo::getDTI() const {
    return cpJob05::ForceGaugeInfo::DTI;
}

inline cpJob05::ForceGaugeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob05::ForceGaugeInfo::MyDTI cpJob05::ForceGaugeInfo::DTI("cpJob05::ForceGaugeInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cpJob05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob05::MyDTI cpJob05::DTI("cpJob05", &::cpJobBase::DTI, 224ul, 0u, 0u);

