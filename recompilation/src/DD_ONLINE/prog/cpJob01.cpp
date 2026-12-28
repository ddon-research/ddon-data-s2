// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cpJob01.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cComponentManager.h"
#include "cContextPlayerInfo.h"
#include "cGuardInfo.h"
#include "cHitInfoAfter.h"
#include "cHumanActId.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpAltitudeFallCtrl.h"
#include "cpComponent.h"
#include "cpInput.h"
#include "cpJobBase.h"
#include "cpKeyCommand.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpPawnThink.h"
#include "cpShakeCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uHumanEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHuman { extern const cActList HumanJob01BaseActList[29]; }
namespace nHuman { extern const cActList HumanJob01CustomActList[50]; }

nKeyCommand::stKeyCommand Job01BaseActCommand[21] = {
    {8194, 8193, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8219, 8218, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8218, 8217, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8217, 8192, 1, 1, 0, 1, 4294967296, 9, 10, 0, 57, 0, 255, false},
    {8193, 8192, 1, 1, 0, 1, 4294967296, 1, 2, 0, 0, 0, 255, false},
    {8192, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8197, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8199, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8200, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {0, 4294967295, 7, 3, 0, 128, 0, 65535, 65535, 0, 0, 0, 255, false},
    {8203, 4120, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8203, 4121, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8203, 4122, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8203, 4123, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8203, 4124, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8202, 4294967295, 7, 2, 0, 1, 0, 7, 7, 2, 0, 0, 255, false},
    {8208, 4294967295, 7, 2, 0, 2, 0, 7, 8, 1, 0, 0, 255, false},
    {8216, 8215, 0, 0, 0, 32, 0, 65535, 65535, 1, 0, 2, 255, true},
    {8215, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {195, 4294967295, 24, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job01CustomSkillCommand[36] = {
    {4096, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 1, false},
    {4104, 4103, 0, 7, 0, 1, 0, 5, 6, 0, 32, 0, 2, false},
    {4103, 4102, 0, 7, 0, 1, 0, 5, 6, 0, 32, 0, 2, false},
    {4102, 4101, 0, 7, 0, 1, 0, 9, 10, 0, 0, 0, 2, false},
    {4101, 4100, 0, 7, 0, 1, 0, 9, 10, 0, 0, 0, 2, false},
    {4100, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 2, false},
    {4106, 4106, 0, 7, 0, 1, 0, 9, 10, 0, 58, 0, 3, false},
    {4106, 4105, 0, 7, 0, 1, 0, 9, 10, 0, 58, 0, 3, false},
    {4105, 4294967295, 3, 1, 0, 1, 0, 5, 6, 1, 0, 0, 3, false},
    {4108, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 5, false},
    {4107, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 4, false},
    {4116, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 8, false},
    {4110, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 6, false},
    {4112, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 7, false},
    {4120, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 59, 0, 9, false},
    {4121, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 60, 0, 9, false},
    {4122, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 61, 0, 9, false},
    {4123, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 62, 0, 9, false},
    {4120, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 63, 0, 9, false},
    {4124, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 9, false},
    {4125, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 10, false},
    {4127, 4294967295, 3, 1, 0, 1, 0, 7, 8, 0, 0, 0, 11, false},
    {4134, 4294967295, 3, 1, 0, 1, 0, 5, 6, 0, 0, 0, 12, false},
    {4136, 4137, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 13, false},
    {4136, 4138, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 13, false},
    {4136, 4139, 3, 1, 0, 32, 0, 5, 6, 1, 0, 0, 13, false},
    {4136, 36, 3, 1, 0, 32, 0, 5, 6, 1, 64, 0, 13, false},
    {4136, 37, 3, 1, 0, 32, 0, 5, 6, 1, 64, 0, 13, false},
    {4136, 4294967295, 3, 1, 0, 32, 0, 7, 8, 1, 64, 0, 13, false},
    {4140, 4136, 10, 1, 0, 32, 0, 3, 4, 1, 0, 0, 13, false},
    {4141, 4294967295, 3, 1, 0, 1, 0, 7, 8, 1, 0, 0, 14, false},
    {4144, 4142, 3, 1, 0, 2, 0, 5, 6, 1, 0, 0, 14, false},
    {4144, 4143, 3, 1, 0, 2, 0, 5, 6, 1, 0, 0, 14, false},
    {4144, 4142, 38, 1, 0, 2, 0, 5, 6, 1, 0, 0, 14, false},
    {4144, 4143, 38, 1, 0, 2, 0, 5, 6, 1, 0, 0, 14, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job01FuncCommandTbl[3] = {
    {8, 10, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(9), 255},
    {9, 3, 1, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 6},
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob01::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob01::MyDTI cpJob01::DTI("cpJob01", &::cpJobBase::DTI, 104ul, 0u, 0u);

MtObject* cpJob01::MyDTI::newInstance() const {
    return new (16u) cpJob01;
}

void* cpJob01::operator new(size_t sz, u32 align) {
    return cpJob01::getAllocator()->memAlloc(sz, align, cpJob01::DTI.getID());
}

void cpJob01::setup() {
    this->cpJobBase::setup();
}

void cpJob01::update() {
    this->cpJobBase::update();
    if (mGuardModeNoCancelTimer > 0.0f) {
        mGuardModeNoCancelTimer = mGuardModeNoCancelTimer - sMain::getInstance()->mDeltaTime;
    }
    updateGuardInfo();
}

void cpJob01::updateGuardInfo() {
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    switch (actNo) {
        case nHuman::ACT_JOB01_CUSTOM05:
        case nHuman::ACT_JOB01_CUSTOM09:
        case nHuman::ACT_JOB01_CUSTOM09_BACK:
        case nHuman::ACT_JOB01_CUSTOM09_RIGHT:
        case nHuman::ACT_JOB01_CUSTOM09_LEFT:
        case nHuman::ACT_JOB01_CUSTOM09_NORMAL:
            return;
    }
    if (mpHuman->isObjStatusOld(0x8020)) {
        return;
    }
    mIsGuardMode = false;
    mpHuman->getObjCollisionPtr()->killNode(1, 8);
    if (mpHuman->isInvolveOCDAction()) {
        return;
    }
    u32 work = 0;
    bool isGuardCancel = cheakSequence(*mpHuman, 7, 1, work);
    bool isGuardAction = false;
    switch (actNo) {
        case nHuman::ACT_JOB_01_GUARD_START:
        case nHuman::ACT_JOB_01_GUARD_JUMP:
        case nHuman::ACT_JOB_01_GUARD:
        case nHuman::ACT_JOB_01_GUARD_AIR_START:
        case nHuman::ACT_JOB_01_GUARD_REACTION:
        case nHuman::ACT_JOB_01_GUARD_AIR_REACTION:
            isGuardAction = true;
            break;
    }
    if (mpHuman->isMaster()) {
        if (mpHuman->checkEnableMenuUIAct() && !mpHuman->isItemMode()) {
            if (mpHuman->getInputPtr()->mBtnInfo.on.subWeapon) {
                if (isGuardCancel || isGuardAction) {
                    mIsGuardMode = true;
                    mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 8, false, 0xffffffff);
                }
            }
        }
    } else {
        if (isGuardAction) {
            mIsGuardMode = true;
            mpHuman->getObjCollisionPtr()->createNodeFromIndex(1, 8, false, 0xffffffff);
        }
    }
    mJustGuardTimer -= mpHuman->getDeltaTime();
    if (mJustGuardTimer < 0.0f) {
        mJustGuardTimer = 0.0f;
    }
    if (mpHuman->getInputPtr()->mBtnInfo.trg.subWeapon) {
        mJustGuardTimer = mpHuman->getJobAdjustParam(11);
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0087, level, param, 0)) {
            mJustGuardTimer += static_cast<f32>(param);
        }
    }
}

void cpJob01::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob01CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob01BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job01", "RES_ID_M0001_CO_LMT", 768u);
    setJobMotion("job01", "RES_ID_M0001_AT_LMT", 1024u);
    setJobMotionParam("job01", "RES_ID_M0001_CO_MOTPARAM", 768u);
    setJobMotionParam("job01", "RES_ID_M0001_AT_MOTPARAM", 1024u);
    setJobParam("job01", "RES_ID_JOB01PARAM_AJP");
    setJumpParam("job01", "RES_ID_JOB01JMPPARAM_JMP");
    setCollision("job01", "RES_ID_JOB01_ATK_COL", 1u);
    setShlParam("job01", "RES_ID_JOB01_SHL");
    setEpvData("job01", "RES_ID_P_PL0001_EPV");
    setJobSe("job01", "RES_ID_JOB_01_SRQR");
    setStaminaParam("job01", "RES_ID_JOB01_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job01BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job01CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job01FuncCommandTbl;
    }
    if (!mpHuman->isMaster()) {
        return;
    }
    setCameraParam("job01", "RES_ID_PL01_CPL");
}

void cpJob01::callbackHitLand() {
}

void cpJob01::callbackGuard(cHitInfo* pHitInfo) {
    if (pHitInfo == nullptr || pHitInfo->mpAtkModel == nullptr || pHitInfo->mpDfdModel == nullptr || pHitInfo->mpGuardInfo == nullptr) {
        return;
    }
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1) {
        return;
    }
    if (mpHuman->isMyPlayer()) {
        nDDOUtility::requestOnTutorialFlg(4);
    }
    cpMotionSe* pCpMotSe = static_cast<cpMotionSe*>(mpHuman->getRootComponent()->find(cpMotionSe::DTI, true, true));
    if (pCpMotSe != nullptr) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSeEx(pCpMotSe->getRequest(3), 101, mpHuman, mpHuman, -1);
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    switch (mpHuman->getActMgrPtr()->getActionNo()) {
    case 4108:
        return;
    case 4120:
    case 4121:
    case 4122:
    case 4123:
    case 4124: {
        MtVector3 dir(mpHuman->getWorldMatrix(-1).m[2]);
        dir.setLength(1.0f);
        mpHuman->mpShakeCtrl->shake(2, dir, 1);
        return;
    }
    default:
        break;
    }
    if (mpHuman->isHumanEnemy()) {
        uHumanEnemy* pHmEm = static_cast<uHumanEnemy*>(mpHuman);
        if (pHmEm->getGuardCounterCnt() != 0 && mpHuman->getPawnThinkPtr()->getGuardCnt() >= pHmEm->getGuardCounterCnt()) {
            pHitInfo->mpGuardInfo->mIsJustGuardSuccess = true;
            mpHuman->getPawnThinkPtr()->resetGuardCnt();
        }
    }
    if (pHitInfo->mpGuardInfo->mIsJustGuardSuccess) {
        if (mpHuman->isObjStatus(1)) {
            if (mpHuman->checkEnableMenuUIAct()) {
                if (!mpHuman->isHumanEnemy()) {
                    mpHuman->getActionRequestPtr()->requestAction(8212);
                } else {
                    mpHuman->getActionRequestPtr()->requestAction(8214);
                }
            }
        } else {
            if (mpHuman->checkEnableMenuUIAct()) {
                mpHuman->getActionRequestPtr()->requestAction(8213);
            }
        }
        if (mpHuman->isMyPlayer()) {
            nDDOUtility::requestOnTutorialFlg(5);
        }
        s32 level;
        s32 param;
        if (mpHuman->getContextPlayerInfo() != nullptr && mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0006, level, param, 0)) {
            mpHuman->requestStaminaUpdate(nHuman::STMN_BANK_JOB, 18, level, false);
        }
    } else {
        if (mpHuman->isObjStatus(1)) {
            mpHuman->getActionRequestPtr()->requestAction(8210);
        } else {
            mpHuman->getActionRequestPtr()->requestAction(8211);
        }
    }
}

void cpJob01::callbackGuard_calc(cHitInfo* pHitInfo) {
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1) {
        return;
    }
    if (mJustGuardTimer > 0.0f) {
        if (!mpHuman->uDDOModel::mIsHumanEnemy) {
            pHitInfo->mpGuardInfo->mIsJustGuardSuccess = true;
        }
    }
}

void cpJob01::callbackReplaceHitInfo_Atk(cHitInfo* pHitInfo) {
    if (mpHuman == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr() == nullptr) {
        return;
    }
    if (mpHuman->getActMgrPtr()->getActionNo() != 4119) {
        return;
    }
    if (mpHuman == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam() == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam()->mAttackID != 7) {
        return;
    }
    if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > -200.0f) {
    } else {
        if (mpHuman->mpAltitudeFallCtrl->mLastFallDistance > -500.0f) {
            mpHuman->attackParamReplace(pHitInfo, 1);
        } else {
            mpHuman->attackParamReplace(pHitInfo, 2);
        }
    }
}

void cpJob01::callbackReplaceHitInfo_Def(cHitInfo* pHitInfo) {
}

void cpJob01::callbackAttack(cHitInfo* pHitInfo) {
    uHuman* t0 = mpHuman;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->uDDOModel::mIsPlayer) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if ((actNo - 8192u) <= 2u) {
        nDDOUtility::requestOnTutorialFlg(0);
    }
    if ((actNo & 0xFFFFFFFEu) != 8200) {
        return;
    }
    nDDOUtility::requestOnTutorialFlg(2);
}

void cpJob01::callbackCatch(cHitInfo* pHitInfo) {
}

void cpJob01::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    if (!mpHuman->checkCanCounter(HitInfo)) {
        return;
    }
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    bool isSuccess = false;
    switch (actNo) {
    case 0x101f:
        if (mIsCaounterWait) {
            if (mpHuman->mIsHumanEnemy) {
                isSuccess = true;
            } else {
                f32 angle = mpHuman->getJobAdjustParam(44);
                f32 comp = cos(angle * 0.0174532942f);
                MtVector3 dmDir = HitInfo.mCommonInfo.mDamageDir;
                dmDir.y = 0.0f;
                if (dmDir.length() > 0.001f) {
                    dmDir = dmDir.normalize();
                }
                f32 dmAngle = nDDOMath::calcAngle(dmDir, mpHuman->mQuat.getDirection());
                f32 cosign = cos(dmAngle);
                if (cosign >= comp) {
                    isSuccess = true;
                }
            }
        }
        break;
    case 0x102d:
        if (mIsCaounterWait) {
            f32 angle = mpHuman->getJobAdjustParam(59);
            f32 comp = cos(angle * 0.0174532942f);
            MtVector3 dmDir = HitInfo.mCommonInfo.mDamageDir;
            dmDir.y = 0.0f;
            if (dmDir.length() > 0.001f) {
                dmDir = dmDir.normalize();
            }
            f32 dmAngle = nDDOMath::calcAngle(dmDir, mpHuman->mQuat.getDirection());
            f32 cosign = cos(dmAngle);
            if (cosign >= comp) {
                if (mpHuman->mGuardComponent.mpObjCollision != nullptr && HitInfo.mCommonInfo.getAttckerPtr() != nullptr) {
                    mpHuman->mGuardComponent.mpObjCollision->mGripAttackOnly.add(HitInfo.mCommonInfo.getAttckerPtr());
                }
                isSuccess = true;
            }
        }
        break;
    }
    if (isSuccess) {
        MtMatrix mat;
        nDDOMath::calcRotateVectorYZPos(mat, MtVector3::AxisY, HitInfo.mCommonInfo.mDamageDir, MtVector3::Zero);
        mpHuman->mDamageQuat.setRotationMatrix(mat);
        if (mpHuman->isMaster()) {
            mIsSuccessCounter = true;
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

bool cpJob01::checkCndEnableDelayCombo() const {
    if (mpHuman != nullptr) {
        nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8217u, nHuman::JOB_ID_TOP);
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
        if (t0 != 0) {
            if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) > 9) {
                return false;
            } else {
                u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                u32 t2 = nHuman::getNormalSkillIdArrayIndex(skillID);
                return (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(t2) * 4)) + 3176)) != 0;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cpJob01::isCanCustom13() {
    if (mpHuman != nullptr) {
        if ((mpHuman->getActMgrPtr() != nullptr) && ((mpHuman->getActMgrPtr()->getActionNo() & 0xFFFFFFFCu) != 4136)) {
            return true;
        }
    }
    return false;
}

const MtDTI& cpJob01::getDTI() const {
    return cpJob01::DTI;
}

