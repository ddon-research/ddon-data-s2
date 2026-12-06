// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "cpJob05.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cCharParamEnemy.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cEvaluation.h"
#include "cGuardInfo.h"
#include "cHitGeom.h"
#include "cHitInfoAfter.h"
#include "cHumanActId.h"
#include "cShlNotifyInfo.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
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
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nKeyCommand.h"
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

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

const MtDTI& cpJob05::getDTI() const {
    return cpJob05::DTI;
}

void* cpJob05::operator new(size_t sz, u32 align) {
    return cpJob05::getAllocator()->memAlloc(sz, align, cpJob05::DTI.getID());
}

cpJob05::~cpJob05() {
    // Approximate from the ELF
}

void cpJob05::setup() {
    this->cpJobBase::setup();
}

void cpJob05::before() {
    this->cpJobBase::before();
    mIsCallSeLoop = false;
}

__attribute__((weak)) void cpJob05::update() {
    DDON_STUB("cpJob05::update")
    /* stub */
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

__attribute__((weak)) void cpJob05::init() {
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

__attribute__((weak)) void cpJob05::setupJobData() {
    DDON_STUB("cpJob05::setupJobData")
    /* stub */
}

__attribute__((weak)) void cpJob05::setupJobDataSafeArea() {
    DDON_STUB("cpJob05::setupJobDataSafeArea")
    /* stub */
}

__attribute__((weak)) void cpJob05::callbackGuard(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackGuard")
    /* stub */
}

__attribute__((weak)) void cpJob05::callbackGuard_make(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackGuard_make")
    /* stub */
}

void cpJob05::callbackGuard_calc(cHitInfo* pHitInfo) {
    if (pHitInfo->mpGuardInfo->mGuardDefenceResultType != 1) {
        return;
    }
    if (mJustGuardTimer > 0.0f) {
        pHitInfo->mpGuardInfo->mIsJustGuardSuccess = true;
    }
}

__attribute__((weak)) void cpJob05::callbackGuardEffect(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackGuardEffect")
    /* stub */
}

__attribute__((weak)) void cpJob05::callbackAttack(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackAttack")
    /* stub */
}

__attribute__((weak)) void cpJob05::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
}

__attribute__((weak)) void cpJob05::makeShlDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("cpJob05::makeShlDamageAttackInfo")
    /* stub */
}

__attribute__((weak)) void cpJob05::callbackAttackTest_ShlNotify(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::callbackAttackTest_ShlNotify")
    /* stub */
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

__attribute__((weak)) void cpJob05::chargeGuardGageCalc(cHitInfo* pHitInfo) {
    DDON_STUB("cpJob05::chargeGuardGageCalc")
    /* stub */
}

void cpJob05::callbackOcdSeal() {
    cContextInterface::setElementGuardTime(mpHuman->mContextInterface.mpContextInstance, 0.0f);
    mIsElementGuardEff = false;
    mSaintWallInfo.mTimer = 0.0f;
}

u32 cpJob05::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    if (mpHuman != nullptr) {
        if (mpHuman->getInvincibleTime() > 0.0f) {
            if (!mIsGuardMode) {
                if ((mpHuman->uDDOModel::mUnitId & 1024u) != 0) {
                    if ((mpHuman->mObjStatusOld & 256ul) == 0) {
                        mpHuman->getActMgrPtr()->getActionNo();
                    }
                }
                return attr & 0xFFFFFDFFu;
            }
        }
        if (((mpHuman->uDDOModel::mUnitId & 1024u) != 0) && ((mpHuman->mObjStatusOld & 256ul) == 0)) {
            return ((mpHuman->getActMgrPtr()->getActionNo() - 8201u) <= 11u) ? attr : (attr & 0xFFFFFDFFu);
        }
    }
    return attr;
}

__attribute__((weak)) void cpJob05::checkReplaceInfo(cHitInfoAfter& HitInfo) {
    DDON_STUB("cpJob05::checkReplaceInfo")
    /* stub */
}

__attribute__((weak)) void cpJob05::setElementType(f32 angle) {
    DDON_STUB("cpJob05::setElementType")
    /* stub */
}

__attribute__((weak)) void cpJob05::updateElementOutline() {
    DDON_STUB("cpJob05::updateElementOutline")
    /* stub */
}

__attribute__((weak)) void cpJob05::updateGuardInfo() {
    DDON_STUB("cpJob05::updateGuardInfo")
    /* stub */
}

__attribute__((weak)) void cpJob05::updateSaintWall() {
    DDON_STUB("cpJob05::updateSaintWall")
    /* stub */
}

__attribute__((weak)) bool cpJob05::callSaintWallLoopEffect(u64 syncFlag, u32 ElementNo) {
    DDON_STUB("cpJob05::callSaintWallLoopEffect")
    return {};
}

__attribute__((weak)) void cpJob05::checkGCAction() {
    DDON_STUB("cpJob05::checkGCAction")
    /* stub */
}

__attribute__((weak)) bool cpJob05::changeElement(cpJob05::CHANGE_ELEMENT_MODE mode) {
    DDON_STUB("cpJob05::changeElement")
    return {};
}

__attribute__((weak)) nDDOGame::ELEMENT_TYPE cpJob05::getEnchantType() {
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

bool cpJob05::isElementChangeAction() const {
    return (mpHuman->getActMgrPtr()->getActionNo() - 8220u) <= 5u;
}

nHuman::HM_SKILL_LV cpJob05::getElementChangeLV() const {
    // Approximate from the ELF
    nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8220u, nHuman::JOB_ID_05);
    unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
    if (t0 != 0) {
        if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
            u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
            return static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176));
        }
    }
    return nHuman::HM_SKILL_LV_NONE;
}

__attribute__((weak)) bool cpJob05::checkGuardCharge() const {
    DDON_STUB("cpJob05::checkGuardCharge")
    return {};
}

__attribute__((weak)) void cpJob05::addGuardCharge(f32 add, bool isNoEff) {
    DDON_STUB("cpJob05::addGuardCharge")
    /* stub */
}

__attribute__((weak)) void cpJob05::subGuardChargeStockSize(f32 stockNum) {
    DDON_STUB("cpJob05::subGuardChargeStockSize")
    /* stub */
}

bool cpJob05::isButtonNagaoshi(u32 inputType) const {
    // Approximate from the ELF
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

__attribute__((weak)) void cpJob05::callbackEquipJob(nCharacterData::EQUIP_SLOT_TYPE category) {
    DDON_STUB("cpJob05::callbackEquipJob")
    /* stub */
}

bool cpJob05::checkSkillLevel(s32 ActNo, nHuman::HM_SKILL_LV skillLv) const {
    // Approximate from the ELF
    if (mpHuman != nullptr) {
        if (static_cast<unsigned int>(ActNo - 8213) <= 2) {
            nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8213u, nHuman::JOB_ID_05);
            unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
            if (t0 != 0) {
                if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                    u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                    nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176));
                    return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
                }
            }
            return static_cast<int>(skillLv) <= 0;
        } else {
            if (ActNo == 8193) {
                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(8192u, nHuman::JOB_ID_05);
                unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                if (t0 != 0) {
                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                        nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176));
                        return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
                    }
                }
                return static_cast<int>(skillLv) <= 0;
            } else {
                nHuman::GROW_NORMAL_SKILL_ENUM skillID = cHumanActId::getNormalSkillId(0xFFFFFFFFu, nHuman::JOB_ID_05);
                unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpHuman) + 13376);
                if (t0 != 0) {
                    if (static_cast<unsigned char>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)) + 255) <= 9) {
                        u32 t1 = nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 40)));
                        nHuman::HM_SKILL_LV SkillLv = static_cast<nHuman::HM_SKILL_LV>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((t0 + (static_cast<unsigned long>(t1) * 40)) + (static_cast<unsigned long>(nHuman::getNormalSkillIdArrayIndex(skillID)) * 4)) + 3176));
                        return static_cast<int>(SkillLv) >= static_cast<int>(skillLv);
                    }
                }
                return static_cast<int>(skillLv) <= 0;
            }
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void cpJob05::setupSaintWall(nHuman::HM_SKILL_LV SkillLv, f32 Timer) {
    DDON_STUB("cpJob05::setupSaintWall")
    /* stub */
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

__attribute__((weak)) void cpJob05::reqestSe_CS08_12_Init(nHuman::CUSTOM_SKILL_ENUM skillID) {
    DDON_STUB("cpJob05::reqestSe_CS08_12_Init")
    /* stub */
}

void cpJob05::reqestSe_CS08_12_Loop() {
    mIsCallSeLoop = true;
}

__attribute__((weak)) void cpJob05::endSe_CS08_12() {
    DDON_STUB("cpJob05::endSe_CS08_12")
    /* stub */
}

__attribute__((weak)) bool cpJob05::isCS13BtnReleased(const bool check_trg) {
    DDON_STUB("cpJob05::isCS13BtnReleased")
    return {};
}

__attribute__((weak)) void cpJob05::callbackCSChange() {
    DDON_STUB("cpJob05::callbackCSChange")
    /* stub */
}

inline cpJob05::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob05::MyDTI cpJob05::DTI("cpJob05", &::cpJobBase::DTI, 224ul, 0u, 0u);

__attribute__((weak)) MtObject* cpJob05::MyDTI::newInstance() const {
    DDON_STUB("cpJob05::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpJob05::ForceGaugeInfo::getDTI() const {
    return cpJob05::ForceGaugeInfo::DTI;
}

inline cpJob05::ForceGaugeInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpJob05::ForceGaugeInfo::MyDTI cpJob05::ForceGaugeInfo::DTI("cpJob05::ForceGaugeInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cpJob05::ForceGaugeInfo::MyDTI::newInstance() const {
    return new (16u) cpJob05::ForceGaugeInfo;
}

