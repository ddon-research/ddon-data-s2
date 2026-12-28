// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cpJob08.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cBlowShrinkDmInfo.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cHitInfoAfter.h"
#include "cOcdDamageInfo.h"
#include "../../XFramework/cResource.h"
#include "cpActionManager.h"
#include "cpEffectProvider.h"
#include "cpJobBase.h"
#include "cpKeepAtkAdjust.h"
#include "cpKeyCommand.h"
#include "cpObjCollision.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanBow.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rCollGeom.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sPlayerManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nHuman { extern const cActList HumanJob08BaseActList[9]; }
namespace nHuman { extern const cActList HumanJob08CustomActList[16]; }

nKeyCommand::stKeyCommand Job08BaseActCommand[10] = {
    {8192, 4294967295, 4, 2, 0, 1, 0, 1, 2, 2, 0, 0, 255, false},
    {8193, 4294967295, 5, 2, 0, 1, 0, 1, 2, 2, 0, 0, 255, false},
    {8192, 4294967295, 4, 2, 0, 2, 0, 1, 2, 2, 0, 0, 255, false},
    {8193, 4294967295, 5, 2, 0, 2, 0, 1, 2, 2, 0, 0, 255, false},
    {8194, 4294967295, 2, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8195, 4294967295, 2, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8197, 4294967295, 1, 1, 0, 1, 0, 1, 2, 0, 0, 0, 255, false},
    {8199, 4294967295, 1, 1, 0, 2, 0, 1, 2, 0, 0, 0, 255, false},
    {8196, 4294967295, 1, 1, 0, 32, 0, 1, 2, 1, 0, 0, 255, false},
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommand Job08CustomSkillCommand[1] = {
    {4294967295, 4294967295, 0, 0, 0, 0, 0, 65535, 65535, 0, 0, 0, 255, false},
};

nKeyCommand::stKeyCommandForFunction Job08FuncCommandTbl[1] = {
    {-1, 0, 0, static_cast<nKeyCommand::KEY_CMD_FUNC_SP>(4294967295), 255},
};

inline cpJob08::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob08::MyDTI cpJob08::DTI("cpJob08", &::cpJobBase::DTI, 184ul, 0u, 0u);

MtObject* cpJob08::MyDTI::newInstance() const {
    return new (16u) cpJob08;
}

void* cpJob08::operator new(size_t sz, u32 align) {
    return cpJob08::getAllocator()->memAlloc(sz, align, cpJob08::DTI.getID());
}

cpJob08::cpJob08() : mpCstmSkillShlSeList() {
    mIsCs12End = false;
    mCs12Stamina = 0.0f;
    mAirHealCnt = 0;
    mIsLockChargeFinish = false;
    mSlaveLockOnStep = nHumanBow::MGC_BOW_CHARGE_0;
    mpEfcElement = nullptr;
    mpShlCommonSe = nullptr;
    mIsJustLockOn = false;
    mLockOnRange = 0;
    mLockOnCharge2Max = 0.0f;
    mLockOnChargeTime = 0.0f;
    mLockOnStep = nHumanBow::MGC_BOW_CHARGE_0;
    mLockOnCharge1Max = 0.0f;
}

cpJob08::~cpJob08() {
    if (mpCstmSkillShlSeList.elems[0] != nullptr) {
        mpCstmSkillShlSeList.elems[0]->cResource::release();
        mpCstmSkillShlSeList.elems[0] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[1] != nullptr) {
        mpCstmSkillShlSeList.elems[1]->cResource::release();
        mpCstmSkillShlSeList.elems[1] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[2] != nullptr) {
        mpCstmSkillShlSeList.elems[2]->cResource::release();
        mpCstmSkillShlSeList.elems[2] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[3] != nullptr) {
        mpCstmSkillShlSeList.elems[3]->cResource::release();
        mpCstmSkillShlSeList.elems[3] = nullptr;
    }
    if (mpShlCommonSe == nullptr) {
        return;
    }
    mpShlCommonSe->release();
    mpShlCommonSe = nullptr;
}

void cpJob08::updateEfcHandle() {
    if (mpEfcElement == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcElement)) {
        return;
    }
    mpEfcElement->mpOwner = nullptr;
    mpEfcElement = nullptr;
}

void cpJob08::setup() {
    this->cpJobBase::setup();
}

void cpJob08::reset() {
    this->cpJobBase::reset();
    if (mpCstmSkillShlSeList.elems[0] != nullptr) {
        mpCstmSkillShlSeList.elems[0]->cResource::release();
        mpCstmSkillShlSeList.elems[0] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[1] != nullptr) {
        mpCstmSkillShlSeList.elems[1]->cResource::release();
        mpCstmSkillShlSeList.elems[1] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[2] != nullptr) {
        mpCstmSkillShlSeList.elems[2]->cResource::release();
        mpCstmSkillShlSeList.elems[2] = nullptr;
    }
    if (mpCstmSkillShlSeList.elems[3] != nullptr) {
        mpCstmSkillShlSeList.elems[3]->cResource::release();
        mpCstmSkillShlSeList.elems[3] = nullptr;
    }
    if (mpShlCommonSe != nullptr) {
        mpShlCommonSe->release();
        mpShlCommonSe = nullptr;
    }
    if (mpEfcElement == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcElement, 4u);
    mpEfcElement = nullptr;
}

void cpJob08::update() {
    cpJobBase::update();
    bool isDrawElement = false;
    u32 actNo = mpHuman->getActMgrPtr()->getActionNo();
    if (mpHuman->getContextInterface().isCustomWork(1)) {
        if (actNo == 3 || actNo == 4 || actNo == 11 || actNo == 12 || actNo == 14 || actNo == 15) {
            isDrawElement = true;
        } else {
            isDrawElement = mpHuman->isFootWork();
        }
    }
    if (mpEfcElement == nullptr && isDrawElement) {
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        param.setMaterialFlag(static_cast<sEffectExt*>(sEffect::getInstance())->getEnchantAttributeBit(mpHuman));
        mpEfcElement = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 11, param, mpHuman);
    } else if (mpEfcElement != nullptr && !isDrawElement) {
        if (mpEfcElement != nullptr) {
            static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcElement, 4u);
            mpEfcElement = nullptr;
        }
        rEffectProvider* pEpv = mpHuman->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_CATEGORY_COMMON);
        sEffectExt::EfcParam param;
        param.setParent(mpHuman, -1);
        static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEpv, 4, 12, param, mpHuman);
    }
    if (mpHuman->isObjStatusOld(1)) {
        mAirHealCnt = 0;
    }
}

void cpJob08::setupJobData() {
    this->cpJobBase::setupJobData();
    if (mpHuman == nullptr) {
        return;
    }
    mpHuman->getActMgrPtr()->setActionList(1u, nHuman::HumanJob08CustomActList, static_cast<rActionParam*>(nullptr));
    mpHuman->getActMgrPtr()->setActionList(2u, nHuman::HumanJob08BaseActList, static_cast<rActionParam*>(nullptr));
    setJobMotion("job08", "RES_ID_M0008_CO_LMT", 768u);
    setJobMotion("job08", "RES_ID_M0008_AT_LMT", 1024u);
    setJobMotionParam("job08", "RES_ID_M0008_CO_MOTPARAM", 768u);
    setJobMotionParam("job08", "RES_ID_M0008_AT_MOTPARAM", 1024u);
    setJobParam("job08", "RES_ID_JOB08PARAM_AJP");
    setJumpParam("job08", "RES_ID_JOB08JMPPARAM_JMP");
    setCollision("job08", "RES_ID_JOB08_ATK_COL", 1u);
    setShlParam("job08", "RES_ID_JOB08_SHL");
    setEpvData("job08", "RES_ID_P_PL0008_EPV");
    setJobSe("job08", "RES_ID_JOB_08_SRQR");
    setStaminaParam("job08", "RES_ID_JOB08_SDT");
    if (mpHuman->mpKeyCommand != nullptr) {
        mpHuman->mpKeyCommand->setCommandTbl(1, Job08BaseActCommand);
        mpHuman->mpKeyCommand->setCommandTbl(0, Job08CustomSkillCommand);
        mpHuman->mpKeyCommand->mpFuncCmdTbl.elems[0] = Job08FuncCommandTbl;
    }
    if (mpHuman->isMaster()) {
        setCameraParam("job08", "RES_ID_PL08_CPL");
    }
    sPlayerManager::getInstance()->createBowActParamList(nHumanBow::BOW_ACT_MAGIC);
    if (mpShlCommonSe != nullptr) {
        return;
    }
    cResource* pRes = sArchiveManager::getInstance()->createRes("job08", "RES_ID_SHL_JOB_08_NORM_SRQR", 1u, false);
    if (pRes == nullptr) {
        return;
    }
    mpShlCommonSe = static_cast<rSoundRequest*>(pRes);
}

void cpJob08::setupCustomData(u32 csId, u32 index) {
    MT_CHAR tagId[64];
    snprintf(tagId, 64ul, "job08_cs%02d", static_cast<int>(csId));
    MT_CHAR shlId[64];
    snprintf(shlId, 64ul, "RES_ID_SHL_JOB_08_CS_%02d_SRQR", static_cast<int>(csId));
    if (mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] != nullptr) {
        mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u]->cResource::release();
        mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = nullptr;
        cResource* pRes = sArchiveManager::getInstance()->createRes(tagId, shlId, 1u, false);
        if (pRes != nullptr) {
            mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
    } else {
        cResource* pRes = sArchiveManager::getInstance()->createRes(tagId, shlId, 1u, false);
        if (pRes != nullptr) {
            mpCstmSkillShlSeList.elems[(index <= 3u) ? index : 0u] = static_cast<rSoundRequest*>(pRes);
            pRes->addRef();
            pRes->release();
        }
    }
}

void cpJob08::lockOnDamageAdjust(u8 bowNetBit) {
    f32 atkrate = 0.0f;
    f32 healrate = 0.0f;
    f32 ocdrate = 0.0f;
    
    if ((bowNetBit & 0x1) != 0) {
        this->mSlaveLockOnStep = nHumanBow::MGC_BOW_CHARGE_0;
        atkrate = this->mpHuman->getJobAdjustParam(5);
        healrate = this->mpHuman->getJobAdjustParam(9);
    } else if ((bowNetBit & 0x2) != 0) {
        this->mSlaveLockOnStep = nHumanBow::MGC_BOW_CHARGE_1;
        atkrate = this->mpHuman->getJobAdjustParam(6);
        healrate = this->mpHuman->getJobAdjustParam(10);
    } else if ((bowNetBit & 0x4) != 0) {
        this->mSlaveLockOnStep = nHumanBow::MGC_BOW_CHARGE_2;
        atkrate = this->mpHuman->getJobAdjustParam(7);
        healrate = this->mpHuman->getJobAdjustParam(11);
    }
    
    if ((bowNetBit & 0x8) != 0) {
        this->mSlaveLockOnStep = nHumanBow::MGC_BOW_CHARGE_JUST;
        atkrate = this->mpHuman->getJobAdjustParam(8);
        healrate = this->mpHuman->getJobAdjustParam(12);
    }
    
    if ((bowNetBit & 0x10) != 0) {
        ocdrate = atkrate;
    }
    
    if (this->mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_01) > nHuman::HM_SKILL_LV_NONE) {
        atkrate += this->mpHuman->getJobAdjustParam(13);
    }
    
    if (this->mpHuman->getNormalSkillLv(nHuman::GROW_NORMAL_SKILL_ID_02) > nHuman::HM_SKILL_LV_NONE) {
        healrate += this->mpHuman->getJobAdjustParam(14);
    }
    
    if ((bowNetBit & 0x40) != 0 && (bowNetBit & 0x8) != 0) {
        s32 ab_lv;
        s32 ab_param;
        if (this->mpHuman->getContextPlayerInfo() != nullptr &&
            this->mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0374, ab_lv, ab_param, 0)) {
            atkrate += (static_cast<f32>(ab_param) / 100.0f) - 1.0f;
        }
    }
    
    if ((bowNetBit & 0x80) != 0 && (bowNetBit & 0x8) != 0) {
        s32 ab_lv;
        s32 ab_param;
        if (this->mpHuman->getContextPlayerInfo() != nullptr &&
            this->mpHuman->getContextPlayerInfo()->checkAbility(nAbility::ABILITY_0375, ab_lv, ab_param, 0)) {
            healrate += (static_cast<f32>(ab_param) / 100.0f) - 1.0f;
        }
    }
    
    this->mpHuman->getKeepAtkAdjustPtr()->setMgcBowAdjust(atkrate, healrate, ocdrate);
}

void cpJob08::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    u32 adjUid = pHitInfo->mCommonInfo.mAtkAdjustUniqueId;
    pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 0));
    pHitInfo->mBlowShrinkDmInfo.addShrinkAttackAdj(nObjCollision::SHRINK_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 0));
    pHitInfo->mBlowShrinkDmInfo.addBlowAttackAdj(nObjCollision::BLOW_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 0));
    pHitInfo->mBlowShrinkDmInfo.addDownAttackAdj(nObjCollision::DOWN_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 0));
    pHitInfo->mBlowShrinkDmInfo.addShakeAttackAdj(nObjCollision::SHAKE_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 0));
    for (u32 i = 0; i < 31; i++) {
        cOcdDamageInfo::stDamageData* pOcd = pHitInfo->mOcdDamageInfo.getOcdDataFromIndex(i);
        if (pOcd) {
            pOcd->addOcdAttackAdj(nObjCollision::OCD_ATTACK_ADJ_ABILITY, mpHuman->getKeepAtkAdjustPtr()->getMgcBowAdjust(adjUid, 2));
        }
    }
    if (pHitInfo->mCommonInfo.mpAttackParam && pHitInfo->mCommonInfo.mpAttackParam->mAttackID == 16) {
        f32 baseStamina = mpHuman->getJobAdjustParam(35);
        f32 adj = (mCs12Stamina / baseStamina - 1.0f) * 0.5f + 1.0f;
        if (adj > mpHuman->getJobAdjustParam(36)) {
            adj = mpHuman->getJobAdjustParam(36);
        }
        if (adj > 0.0f) {
            pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_ABILITY, adj);
        }
    }
    if (pHitInfo->mCommonInfo.mpAttackParam && pHitInfo->mCommonInfo.mpAttackParam->mAttackID == 69) {
        uDDOModel* pAttackTarget = pHitInfo->mCommonInfo.mpDfdModel;
        if (pAttackTarget && (pAttackTarget->isEnemy() || pAttackTarget->isHumanEnemy())) {
            if (pHitInfo->mCommonInfo.mpDfdCollGeom->mLayer == 33 || pHitInfo->mCommonInfo.mpDfdCollGeom->mLayer == 35 || pHitInfo->mCommonInfo.mpDfdCollGeom->mLayer == 37 || pHitInfo->mCommonInfo.mpDfdCollGeom->mLayer == 39) {
                f32 adj_hp = mpHuman->getJobAdjustParam(39) - 1.0f;
                f32 adj_shrink = mpHuman->getJobAdjustParam(40) - 1.0f;
                pHitInfo->mHpDamageInfo.addDamageAttackAdj(nObjCollision::HP_DAMAGE_ATTACK_ADJ_ABILITY, adj_hp);
                pHitInfo->mBlowShrinkDmInfo.addShrinkAttackAdj(nObjCollision::SHRINK_ATTACK_ADJ_ABILITY, adj_shrink);
            }
        }
    }
}

void cpJob08::makeHealedAttackInfo(cHitInfoAfter* pHitInfo) {
    if (pHitInfo->mCommonInfo.mpAtkModel != nullptr) {
        return;
    }
    if (pHitInfo->mCommonInfo.mpShlOwnerModel == nullptr) {
        return;
    }
    f32 t0 = pHitInfo->mCommonInfo.mpShlOwnerModel->getKeepAtkAdjustPtr()->getMgcBowAdjust(pHitInfo->mCommonInfo.mAtkAdjustUniqueId, 1u);
    pHitInfo->mHealedInfo.mHpHealAtkAdj[0] = pHitInfo->mHealedInfo.mHpHealAtkAdj[0] + t0;
}

void cpJob08::callbackAttack(cHitInfo* pHitInfo) {
    uDDOModel* t0 = pHitInfo->mpAtkModel;
    if (t0 == nullptr) {
        return;
    }
    if (!t0->isMaster()) {
        return;
    }
    if (!t0->mIsPlayer) {
        return;
    }
    if (pHitInfo->getAttackParam() == nullptr) {
        return;
    }
    if (pHitInfo->getAttackParam()->mAttackID != 11) {
        return;
    }
    nDDOUtility::requestOnTutorialFlg(38);
}

const MtDTI& cpJob08::getDTI() const {
    return cpJob08::DTI;
}

