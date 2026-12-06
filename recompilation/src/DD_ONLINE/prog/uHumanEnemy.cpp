// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "uHumanEnemy.h"
#include "Protocol/PacketData/Enemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cHitInfoAfter.h"
#include "cOcdBase.h"
#include "cOcdDamageInfo.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpAIPawnEmChecker.h"
#include "cpAISensor.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEquip.h"
#include "cpErosionEnemyBase.h"
#include "cpErosionEnemySmall.h"
#include "cpHpDamageCtrl.h"
#include "cpInput.h"
#include "cpJob04.h"
#include "cpKeyCommand.h"
#include "cpLayout.h"
#include "cpLockOnTargetManager.h"
#include "cpMotionSe.h"
#include "cpObjCollision.h"
#include "cpOcdCtrl.h"
#include "cpPathFinding.h"
#include "cpPawnThink.h"
#include "cpReturnTerritory.h"
#include "cpRootComponent.h"
#include "cpScrCollision.h"
#include "cpShlShotCtrl.h"
#include "nDDOUtility.h"
#include "nEnemyID.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "rAIPawnEmParam.h"
#include "rArchiveListArray.h"
#include "rAttackParam.h"
#include "rCalcDamage.h"
#include "rCatchInfoParam.h"
#include "rCaughtInfoParam.h"
#include "rCharacterEdit.h"
#include "rEffectProvider.h"
#include "rHumanEnemyParam.h"
#include "rMagicChantParam.h"
#include "../../XFramework/rMotionList.h"
#include "rNamedParam.h"
#include "rObjCollision.h"
#include "rOcdParam.h"
#include "rRegionStatusParam.h"
#include "rShlParamList.h"
#include "rSoundMotionSe.h"
#include "../../XFramework/rSoundRequest.h"
#include "res_ptr.h"
#include "rkThinkData.h"
#include "sArchiveManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sEnemyManager.h"
#include "sObjCollision.h"
#include "sObjCondition.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uHumanEnemy::getDTI() const {
    return uHumanEnemy::DTI;
}

uHumanEnemy::~uHumanEnemy() {
    if (mprHumanEnemyParam != nullptr) {
        mprHumanEnemyParam->release();
        mprHumanEnemyParam = nullptr;
    }
    if (mprHmEmComMotion != nullptr) {
        mprHmEmComMotion->release();
        mprHmEmComMotion = nullptr;
    }
    if (mprHmEmAtkMotion != nullptr) {
        mprHmEmAtkMotion->release();
        mprHmEmAtkMotion = nullptr;
    }
    if (mprHmEmShlParamList != nullptr) {
        mprHmEmShlParamList->release();
        mprHmEmShlParamList = nullptr;
    }
    if (mprHmEmPRegion != nullptr) {
        mprHmEmPRegion->release();
        mprHmEmPRegion = nullptr;
    }
    if (mprHmEmCRegion == nullptr) {
        return;
    }
    mprHmEmCRegion->release();
    mprHmEmCRegion = nullptr;
}

__attribute__((weak)) void uHumanEnemy::setup() {
    DDON_STUB("uHumanEnemy::setup")
    /* stub */
}

void uHumanEnemy::kill() {
    this->uHuman::kill();
    if (mpDamageNode != nullptr) {
        getObjCollisionPtr()->killNode(mpDamageNode);
        mpDamageNode = nullptr;
    }
    if (mpEmEffect == nullptr) {
        return;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEmEffect, 4u);
    mpEmEffect = nullptr;
}

void uHumanEnemy::move() {
    if (getPawnThinkPtr() != nullptr) {
        getPawnThinkPtr()->setActive(isMaster());
    }
    if ((mEnemyID - 0x11030u) <= 5u) {
        requestOutline(6u);
    }
    this->uCharacter::move();
}

void uHumanEnemy::before() {
    if (isMaster()) {
        if (getThinkMode() != 0) {
            cContextInterface::addCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2));
        } else {
            cContextInterface::subCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2));
        }
    } else {
        if (cContextInterface::isCommonWork(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u16>(2))) {
            mThinkMode = 1;
        } else {
            mThinkMode = 0;
        }
    }
}

void uHumanEnemy::after() {
    if ((mObjStatus & 520ul) != 0) {
        if (mpDamageNode == nullptr) {
            mpDamageNode = getObjCollisionPtr()->createNodeFromIndex(15u, 9, false, 0xFFFFFFFFu);
        }
    } else {
        if (mpDamageNode != nullptr) {
            getObjCollisionPtr()->killNode(mpDamageNode);
            mpDamageNode = nullptr;
        }
    }
    mShrinkCntResetTimer = mShrinkCntResetTimer - mDeltaTime;
    if (0.0f >= mShrinkCntResetTimer) {
        mShrinkCnt = 0;
        mShrinkCntResetTimer = 0.0f;
    }
    if (!isMaster()) {
        return;
    }
    if (mGuardComponent.mpPawnThink == nullptr) {
        return;
    }
    if (getThinkMode() != 1) {
        return;
    }
    if (getPawnThinkPtr()->getThinkMgrTarget() == nullptr) {
        return;
    }
    cContextInterface::setTargetUid(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, getPawnThinkPtr()->getThinkMgrTarget()->getUnitParam());
}

void uHumanEnemy::updateEfcHandle() {
    this->uHuman::updateEfcHandle();
    if (mpEmEffect == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEmEffect)) {
        return;
    }
    mpEmEffect->mpOwner = nullptr;
    mpEmEffect = nullptr;
}

__attribute__((weak)) void uHumanEnemy::setupBeforeContext(bool initSet) {
    DDON_STUB("uHumanEnemy::setupBeforeContext")
    /* stub */
}

void uHumanEnemy::draw(cDraw* pDraw) {
    this->uHuman::draw(pDraw);
}

__attribute__((weak)) void uHumanEnemy::registResource(bool initSet, u32 tagId) {
    DDON_STUB("uHumanEnemy::registResource")
    /* stub */
}

__attribute__((weak)) void uHumanEnemy::registResourceCore(u32 resType, cResource* pResource, bool initSet) {
    DDON_STUB("uHumanEnemy::registResourceCore")
    /* stub */
}

void uHumanEnemy::setEnemyEnumID(nEnemy::ENEMY_ID id) {
    if (static_cast<unsigned int>(id) <= 385) {
        mEnemyResID = id;
        mEnemyID = nEnemy::emBaseInfoTbl[static_cast<unsigned int>(id)].id;
    } else {
        mEnemyResID = nEnemy::EM_INVALID_ID;
        mEnemyID = 0xFFFFFFFF;
    }
}

u32 uHumanEnemy::getEnemyID() const {
    return mEnemyID;
}

__attribute__((weak)) nHuman::JOB_ENUM uHumanEnemy::getJobIDFromEmID(u32 emID) {
    DDON_STUB("uHumanEnemy::getJobIDFromEmID")
    return {};
}

u32 uHumanEnemy::getThinkMode() {
    return mThinkMode;
}

void uHumanEnemy::setThinkMode(u32 thinkMode) {
    mThinkMode = thinkMode;
}

cEvaluationName::cEvaluation* uHumanEnemy::getEvaluation() {
    return (getPawnThinkPtr() == nullptr) ? static_cast<cEvaluationName::cEvaluation*>(nullptr) : (&getPawnThinkPtr()->mcEvaluation);
}

__attribute__((weak)) void uHumanEnemy::createComponent() {
    cpAISensor* p_comp_sensor = new (16u) cpAISensor;
    if (p_comp_sensor) {
        p_comp_sensor->setParent(mComponentMgr.getRootComponent());
        p_comp_sensor->setOwner(this);
    }
    
    cpPawnThink* p_comp_think = new (16u) cpPawnThink;
    if (p_comp_think) {
        p_comp_think->setParent(mComponentMgr.getRootComponent());
        p_comp_think->setOwner(this);
        p_comp_think->setModeHumanEnemy(nullptr);
    }
    
    cpPathFinding* p_comp_trace = new (16u) cpPathFinding;
    if (p_comp_trace) {
        p_comp_trace->setParent(mComponentMgr.getRootComponent());
        p_comp_trace->setOwner(this);
    }
    
    uHuman::createComponent();
    
    cpInput* p_input = static_cast<cpInput*>(mComponentMgr.getRootComponent()->find(cpInput::DTI, true, true));
    if (p_input) {
        p_input->mUsePad = false;
    }
    
    cpLayout* p_layout = new (16u) cpLayout;
    if (p_layout) {
        p_layout->setParent(mComponentMgr.getRootComponent());
        p_layout->setOwner(this);
    }
    
    cpReturnTerritory* p_ret_terri = new (16u) cpReturnTerritory;
    if (p_ret_terri) {
        p_ret_terri->setParent(mComponentMgr.getRootComponent());
        p_ret_terri->setOwner(this);
    }
}

void uHumanEnemy::setupComponentPtr() {
    this->uHuman::setupComponentPtr();
    mpErosionEnemySmall = static_cast<cpErosionEnemySmall*>(mComponentMgr.getRootComponent()->find(cpErosionEnemySmall::DTI, true, true));
}

__attribute__((weak)) void uHumanEnemy::setHumanEnemyParam() {
    DDON_STUB("uHumanEnemy::setHumanEnemyParam")
    /* stub */
}

bool uHumanEnemy::checkCalc(const cAttackParam* pAtkParam) {
    // Approximate from the ELF
    if (pAtkParam->mAttackID == 5) {
        sEnemyManager* t0 = sEnemyManager::getInstance();
        if (!t0->isCategoryActive(nEnemy::EM_CATEGORY_ZOMBIE, getEnemyID())) {
            sEnemyManager* t1 = sEnemyManager::getInstance();
            if (!t1->isCategoryActive(nEnemy::EM_CATEGORY_GHOST, getEnemyID())) {
                sEnemyManager* t2 = sEnemyManager::getInstance();
                if (t2->isCategoryActive(nEnemy::EM_CATEGORY_SKELETON, getEnemyID())) {
                    return false;
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uHumanEnemy::callbackAttack(cHitInfo* pHitInfo) {
    this->uHuman::callbackAttack(pHitInfo);
    callbackAttackEva(pHitInfo);
}

void uHumanEnemy::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    this->uHuman::callbackDamageAfter(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    callbackDamageAfterEva(pHitInfo);
}

void uHumanEnemy::callbackDamageAfter_calc(cHitInfoAfter* pHitInfo) {
    if (isMaster()) {
        mThinkMode = 1;
    }
    this->uCharacter::callbackDamageAfter_calc(pHitInfo);
}

void uHumanEnemy::callbackShrink(cHitInfoAfter* pHitInfo) {
    // Approximate from the ELF
    if (isMaster()) {
        mShrinkCnt = mShrinkCnt + 1u;
        mShrinkCntResetTimer = 300.0f;
        if (mResetAtkCnt != 0) {
            if ((mObjStatus & 1ul) != 0) {
                if (mShrinkCnt >= mResetAtkCnt) {
                    if (mpKeyCommand->isActiveCheckCommand()) {
                        if (getActMgrPtr()->checkPriority(nAction::PRIO_REACTION, pHitInfo, false)) {
                            mShrinkCnt = 0;
                            u32 t0 = mResetActNo;
                            getActionRequestPtr()->mDamageAction = t0;
                            getActionRequestPtr()->mDamageActionReq = t0;
                        }
                    }
                }
            }
        }
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 4) {
            mpJob04->deleteHealingCircle();
        }
    }
    this->uHuman::callbackShrink(pHitInfo);
}

void uHumanEnemy::callbackBlow(cHitInfoAfter* pHitInfo) {
    if (isMaster()) {
        mShrinkCnt = mShrinkCnt + 1u;
        mShrinkCntResetTimer = 300.0f;
    }
    if (mpContextPlayerInfo != nullptr) {
        if (mpContextPlayerInfo->mCurrentJob_pri == 4) {
            mpJob04->deleteHealingCircle();
            mpJob04->deleteAttackCircle();
            mpJob04->deleteDefenceCircle();
        }
    }
    this->uHuman::callbackBlow(pHitInfo);
}

void uHumanEnemy::callbackChecked(cHitInfo* pHitInfo) {
    this->uHuman::callbackChecked(pHitInfo);
    if (getErosionEnemySmall() == nullptr) {
        return;
    }
    getErosionEnemySmall()->callbackChecked(pHitInfo);
}

void uHumanEnemy::callbackHealedAfter_make(cHitInfoAfter* pHitInfo) {
    if (mEnemyID == 0x11003) {
        pHitInfo->mHealedInfo.mHpHealAtkAdj[0] = pHitInfo->mHealedInfo.mHpHealAtkAdj[0] + -0.3f;
    }
    this->uDDOModel::callbackHealedAfter_make(pHitInfo);
}

void uHumanEnemy::makeDamageAttackInfo(cHitInfoAfter* pHitInfo) {
    this->uHuman::makeDamageAttackInfo(pHitInfo);
    if (pHitInfo == nullptr) {
        return;
    }
    pHitInfo->mCommonInfo.mpAttackParam->mHitSlowRate = 0.0f;
}

__attribute__((weak)) void uHumanEnemy::makeOcdAttackInfo(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHumanEnemy::makeOcdAttackInfo")
    /* stub */
}

__attribute__((weak)) void uHumanEnemy::makeOcdAttackInfoShl(cHitInfoAfter* pHitInfo) {
    DDON_STUB("uHumanEnemy::makeOcdAttackInfoShl")
    /* stub */
}

u32 uHumanEnemy::replaceCollisionAttr(u32 attr, const cCollNode* pCollNode) {
    u32 t0 = this->uHuman::replaceCollisionAttr(attr, pCollNode);
    return !isReturnTerritoryFlag() ? t0 : (t0 & 0xFFFFFFFEu);
}

inline uHumanEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uHumanEnemy::MyDTI uHumanEnemy::DTI("uHumanEnemy", &::uHuman::DTI, 14320ul, 0u, 0u);

__attribute__((weak)) MtObject* uHumanEnemy::MyDTI::newInstance() const {
    DDON_STUB("uHumanEnemy::MyDTI::newInstance")
    return nullptr;
}

