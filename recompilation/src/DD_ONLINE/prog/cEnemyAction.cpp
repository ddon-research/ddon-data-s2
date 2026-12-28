// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include <ymath.h>
#include "cEnemyAction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cActList.h"
#include "cAction.h"
#include "cComponentManager.h"
#include "cContextInterface.h"
#include "cEmRandomCtrl.h"
#include "cEvaluation.h"
#include "cThinkMgr.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpCatchCtrl.h"
#include "cpComponent.h"
#include "cpEmDmgTimer.h"
#include "cpEnemyThink.h"
#include "cpOcdCtrl.h"
#include "cpReaction.h"
#include "cpRootComponent.h"
#include "cpRotateCtrl.h"
#include "cpStateManager.h"
#include "../../generated/shared/nEnemy.h"
#include "nEnemyID.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAttackParam.h"
#include "rDmVecWeightParam.h"
#include "rEmDamageDirInfo.h"
#include "rMotionParam.h"
#include "sObjCollision.h"
#include "sSetManager.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEmActBase::MyDTI::newInstance() const {
    return new (16u) cEmActBase;
}

void cEmActBase::createProperty(MtPropertyList& s) {
    this->cAction::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateY", &mRotateY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSequenceTurnTargetPos", &mSequenceTurnTargetPos, 0u, 0u);
}

cEmActBase::cEmActBase() {
    mSafeMotionNo = 0;
    mRotateY = 0.0f;
    mpParam = nullptr;
    mpEnemy = nullptr;
    mSequenceTurnTargetPos = MtVector3::Zero;
}

void cEmActBase::updatePtr() {
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

bool cEmActBase::checkInit() {
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            if (mpModel->mIsEnemy) {
                if (mpModel->getActMgrPtr() != nullptr) {
                    const cActParam* t0 = mpModel->getActMgrPtr()->getActParam();
                    mpParam = t0;
                    return t0 != nullptr;
                }
            }
        }
    }
    return false;
}

void cEmActBase::init() {
    cAction::init();
    mpEnemy = static_cast<uEnemy*>(mpModel);
    mpEnemy->mVelocity = mpEnemy->mAcceleration = MtVector3::Zero;
    mRotateY = mpEnemy->getAngle().y;
    uDDOModel* pTargetModel = mpEnemy->getTarget();
    if (pTargetModel != nullptr && pTargetModel->isEnable()) {
        mSequenceTurnTargetPos = pTargetModel->getWorldPos();
    } else {
        mSequenceTurnTargetPos = mpEnemy->getTargetPos();
    }
}

bool cEmActBase::checkMove() {
    if (mpEnemy != nullptr) {
        return mpEnemy->isEnable();
    } else {
        return false;
    }
}

void cEmActBase::move() {
    this->cAction::move();
}

void cEmActBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

void cEmActBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mSequenceTurnTargetPos.x = offset.x + mSequenceTurnTargetPos.x;
    mSequenceTurnTargetPos.y = offset.y + mSequenceTurnTargetPos.y;
    mSequenceTurnTargetPos.z = offset.z + mSequenceTurnTargetPos.z;
}

void cEmActBase::endAction() {
    uEnemy* t0 = mpEnemy;
    if (t0 != nullptr) {
        cpReaction* t1 = t0->mpReaction;
        if (t1 != nullptr) {
            if (t1->isChoiceActNo()) {
                uEnemy* t3 = mpEnemy;
                if (!t3->isDead()) {
                    uDDOModel* t5 = mpModel;
                    cpActionManager* t6 = t5->getActMgrPtr();
                    t6->mReqPrio = nAction::PRIO_LOWEST;
                    t6->mPrio = nAction::PRIO_LOWEST;
                    endDamageAction();
                } else {
                    endDamageAction();
                }
            } else {
                this->cAction::endAction();
            }
        } else {
            this->cAction::endAction();
        }
    } else {
        this->cAction::endAction();
    }
}

void cEmActBase::endDamageAction() {
    if (mpEnemy->isDead()) {
        if (mpEnemy->isObjStatusOld(0x200)) {
            u32 ActNo = 0xFFFFFFFF;
            switch (mpEnemy->getDownDir()) {
            case nEnemy::DOWN_DIR_UTSUBUSE:
                ActNo = 8247u;
                break;
            case nEnemy::DOWN_DIR_AOMUKE:
                ActNo = 8248u;
                break;
            case nEnemy::DOWN_DIR_RIGHT:
                ActNo = 8249u;
                break;
            case nEnemy::DOWN_DIR_LEFT:
                ActNo = 8250u;
                break;
            default:
                ActNo = 8247u;
                if (mpEnemy->is4LegEnemy()) {
                    ActNo = mpEnemy->isEnemyGroup(nEnemy::EM_GRP_WOLF) ? 8247u : 8249u;
                }
                break;
            }
            setEndAction(ActNo);
        } else if (mpEnemy->isObjStatusOld(0x1800)) {
            setEndAction(8224u);
        } else {
            setEndAction(8246u);
        }
    }
    if (mpEnemy->getOcdCtrl() != nullptr) {
        u32 ActNo = mpEnemy->getOcdCtrl()->getMainReaction();
        if (ActNo != 0xFFFFFFFF) {
            setEndAction(ActNo);
        }
    }
    cAction::endAction();
}

MtObject* cEmActNormalBase::MyDTI::newInstance() const {
    return new (16u) cEmActNormalBase;
}

void cEmActNormalBase::init() {
    this->cEmActBase::init();
}

void cEmActNormalBase::move() {
    this->cAction::move();
}

void cEmActNormalBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActMotPlay::MyDTI::newInstance() const {
    return new (16u) cEmActMotPlay;
}

void cEmActMotPlay::init() {
    this->cEmActBase::init();
    u32 t0 = mpParam->getUParam2();
    if (mpParam->getMotNo1() != 0xFFFF) {
        mSafeMotionNo = mpParam->getMotNo1();
    }
    setMotion(mpParam->getMotNo0(), t0 != 0, 0u, -1.0f, 0.0f, 1.0f);
}

void cEmActBase::setMotion(u32 motNo, bool isForce, u32 attr, f32 hokan, f32 frame, f32 speed) {
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isExistMotionNo(motNo)) {
        if (isMotionAttrContinue(motNo)) {
            attr |= uModel::Motion::A_CONTINUE;
        }
        mpEnemy->setDDOMotion(motNo, isForce, attr, hokan, frame, speed);
    } else if (mpEnemy->isExistMotionNo(mSafeMotionNo)) {
        if (isMotionAttrContinue(mSafeMotionNo)) {
            attr |= uModel::Motion::A_CONTINUE;
        }
        mpEnemy->setDDOMotion(mSafeMotionNo, isForce, attr, hokan, frame, speed);
    } else {
        mpEnemy->setDDOMotion(0, isForce, attr, hokan, frame, speed);
    }
}

void cEmActMotPlay::move() {
    this->cAction::move();
    bool t1 = isActionMotionEnd(MOT_BASE);
    if (!t1) {
        return;
    }
    uEnemy* t3 = mpEnemy;
    if (t3 != nullptr) {
        cpReaction* t4 = t3->mpReaction;
        if (t4 != nullptr) {
            if (t4->isChoiceActNo()) {
                uEnemy* t6 = mpEnemy;
                if (!t6->isDead()) {
                    uDDOModel* t8 = mpModel;
                    cpActionManager* t9 = t8->getActMgrPtr();
                    t9->mReqPrio = nAction::PRIO_LOWEST;
                    t9->mPrio = nAction::PRIO_LOWEST;
                    endDamageAction();
                } else {
                    endDamageAction();
                }
            } else {
                this->cAction::endAction();
            }
        } else {
            this->cAction::endAction();
        }
    } else {
        this->cAction::endAction();
    }
}

void cEmActMotPlay::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActHoverBase::MyDTI::newInstance() const {
    return new (16u) cEmActHoverBase;
}

void cEmActHoverBase::init() {
    this->cEmActBase::init();
}

void cEmActHoverBase::move() {
    this->cAction::move();
}

void cEmActHoverBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActFlyBase::MyDTI::newInstance() const {
    return new (16u) cEmActFlyBase;
}

void cEmActFlyBase::init() {
    this->cEmActBase::init();
}

void cEmActFlyBase::move() {
    this->cAction::move();
}

void cEmActFlyBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActAttackBase::MyDTI::newInstance() const {
    return new (16u) cEmActAttackBase;
}

void cEmActAttackBase::init() {
    this->cEmActBase::init();
}

void cEmActAttackBase::move() {
    this->cAction::move();
    mpEnemy->mObjStatus = mpEnemy->mObjStatus | 8192ul;
}

void cEmActAttackBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActDamageBase::MyDTI::newInstance() const {
    return new (16u) cEmActDamageBase;
}

void cEmActDamageBase::preInit() {
    cAction::preInit();
    if (mpModel != nullptr && mpModel->isEnable() && mpModel->isEnemy()) {
        uEnemy* pEm = static_cast<uEnemy*>(mpModel);
        if (pEm->mpEnemyThink != nullptr && pEm->mpEnemyThink->getcThink() != nullptr) {
            pEm->mpEnemyThink->getcThink()->startMainThinkTbl();
        }
    }
}

void cEmActDamageBase::init() {
    this->cEmActBase::init();
    mDamping = 0.0f;
    if (!mpEnemy->isMaster()) {
        return;
    }
    uDDOModel* pMod = mpEnemy->getEvaluation()->getEvaHigh(0u);
    if (pMod == nullptr) {
        return;
    }
    if (pMod->isEnable()) {
        mpEnemy->setTarget(pMod);
        mpEnemy->setTargetPos(pMod->getWorldPos());
    }
}

void cEmActDamageBase::move() {
    this->cAction::move();
}

void cEmActDamageBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

bool cEmActDamageBase::isAdjustDmDir(nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    if (mpModel == nullptr) {
        return false;
    }
    uEnemy* pEnemy = static_cast<uEnemy*>(mpModel);
    bool isAir = pEnemy->getStateActionPtr() != nullptr && pEnemy->getStateActionPtr()->getStateNo() == cState::STATE_AIR;
    nEnemy::EM_CLASS_TYPE classType = nEnemy::emBaseInfoTbl[static_cast<u32>(pEnemy->getEnemyEnumID())].classType;
    const cEmDamageDirInfo* pDmDirInfo = nullptr;
    switch (reactionType) {
    case nObjCollision::REACTION_SHRINK:
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirShrinkInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_BLOW:
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirBlowInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_STORM:
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirStormInfo(classType, isAir);
        break;
    default:
        return false;
    }
    if (pDmDirInfo == nullptr) {
        return false;
    }
    return pDmDirInfo->mIsAdjustDir;
}

bool cEmActDamageBase::setShrinkVelocity() {
    if (mIsUseDmColParam) {
        if (mpParam != nullptr) {
            if (static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)) != 0) {
                return setVelocityFromDamageVec(nObjCollision::REACTION_SHRINK, static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
            } else {
                setVelocityDefault(nObjCollision::REACTION_SHRINK);
                return false;
            }
        } else {
            return setVelocityFromDamageVec(nObjCollision::REACTION_SHRINK, 1u);
        }
    } else {
        return false;
    }
}

void cEmActDamageBase::setVelocityDefault(nObjCollision::REACTION_TYPE reactionType) {
    if (mpEnemy == nullptr) {
        return;
    }
    bool isAir = mpEnemy->getStateActionPtr() != nullptr && mpEnemy->getStateActionPtr()->getStateNo() == cState::STATE_AIR;
    nEnemy::EM_CLASS_TYPE classType = nEnemy::emBaseInfoTbl[static_cast<u32>(mpEnemy->getEnemyEnumID())].classType;
    const cEmDamageDirInfo* pDmDirInfo = nullptr;
    u32 detailType = 0;
    switch (reactionType) {
    case nObjCollision::REACTION_SHRINK:
        detailType = 1;
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirShrinkInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_BLOW:
        detailType = 1;
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirBlowInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_STORM:
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirStormInfo(classType, isAir);
        break;
    default:
        return;
    }
    if (pDmDirInfo == nullptr) {
        return;
    }
    nObjCollision::stDmageVecInfo info;
    if (mpEnemy->makeDamageVec(&info, reactionType, isAir, detailType, 1)) {
        setVelocityFromDamageVec(info, pDmDirInfo, 0);
    }
}

bool cEmActDamageBase::setVelocityFromDamageVec(nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    if (mpEnemy == nullptr || mpParam == nullptr) {
        return false;
    }
    bool isAir = mpEnemy->getStateActionPtr() != nullptr && mpEnemy->getStateActionPtr()->getStateNo() == cState::STATE_AIR;
    nEnemy::EM_CLASS_TYPE classType = nEnemy::emBaseInfoTbl[static_cast<u32>(mpEnemy->getEnemyEnumID())].classType;
    const cEmDamageDirInfo* pDmDirInfo = nullptr;
    switch (reactionType) {
    case nObjCollision::REACTION_SHRINK:
        if (detailType == 0) {
            detailType = 1;
        }
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirShrinkInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_BLOW:
        if (detailType == 0) {
            detailType = 1;
        }
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirBlowInfo(classType, detailType, isAir);
        break;
    case nObjCollision::REACTION_STORM:
        pDmDirInfo = sObjCollision::getInstance()->getEmDamageDirStormInfo(classType, isAir);
        break;
    default:
        return false;
    }
    if (pDmDirInfo == nullptr) {
        return false;
    }
    nObjCollision::stDmageVecInfo info;
    if (mpEnemy->makeDamageVec(&info, reactionType, isAir, detailType)) {
        return setVelocityFromDamageVec(info, pDmDirInfo, mpParam->getUParam2());
    }
    return false;
}

bool cEmActDamageBase::setBlowVelocity() {
    if (mIsUseDmColParam) {
        if (mpParam != nullptr) {
            if (static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)) == 6) {
                setVelocityDefault(nObjCollision::REACTION_BLOW);
                return false;
            } else {
                return setVelocityFromDamageVec(nObjCollision::REACTION_BLOW, static_cast<unsigned int>(static_cast<long>(mpParam->mParam4)));
            }
        } else {
            return setVelocityFromDamageVec(nObjCollision::REACTION_BLOW, 1u);
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool cEmActDamageBase::setVelocityFromDamageVec(nObjCollision::stDmageVecInfo& vecInfo, const cEmDamageDirInfo* pDmDirInfo, u32 dirType) {
    DDON_STUB("cEmActDamageBase::setVelocityFromDamageVec")
    return {};
}

void cEmActDamageBase::setRotInterFrameZero() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mComponentMgr.getRootComponent() == nullptr) {
        return;
    }
    cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpRotateCtrl::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    cpRotateCtrl* pRotateCtrl = static_cast<cpRotateCtrl*>(t0);
    pRotateCtrl->mInterSpeed = 3.141593f;
    pRotateCtrl->mInterMode = cpRotateCtrl::INTER_MODE_GAME_DELTATIME;
}

void cEmActDamageBase::setDownTimer(nEnemy::DMG_TIMER_TYPE type) {
    uEnemy* v0_1 = mpEnemy;
    cpEmDmgTimer* v1_4;
    if (v0_1->mDmActParam.mpAttackParam != nullptr) {
        if ((v0_1->mDmActParam.mpAttackParam->mFlag3 & 0x10000000ul) != 0) {
            f32 t0 = mBlowRandomCtrl.makeRandomDownTime(static_cast<uCharacter*>(v0_1));
            if (static_cast<unsigned int>(type - 3) > 2) {
                mpEnemy->mpEmDmgTimer->setDownTimerEx(type, t0);
                return;
            } else {
                v1_4 = mpEnemy->mpEmDmgTimer;
                goto region_be6e6;
            }
        }
    }
    v1_4 = v0_1->mpEmDmgTimer;
    region_be6e6:;
    v1_4->setDownTimer(type);
}

void cEmActDamageBase::setSwayTimer(nEnemy::DMG_TIMER_TYPE type) {
    uEnemy* v0_1 = mpEnemy;
    cpEmDmgTimer* v1_4;
    if (v0_1->mDmActParam.mpAttackParam != nullptr) {
        if ((v0_1->mDmActParam.mpAttackParam->mFlag3 & 0x10000000ul) != 0) {
            f32 t0 = mBlowRandomCtrl.makeRandomDownTime(static_cast<uCharacter*>(v0_1));
            if (static_cast<unsigned int>(type - 3) > 2) {
                mpEnemy->mpEmDmgTimer->setSwayTimerEx(type, t0);
                return;
            } else {
                v1_4 = mpEnemy->mpEmDmgTimer;
                goto region_be756;
            }
        }
    }
    v1_4 = v0_1->mpEmDmgTimer;
    region_be756:;
    v1_4->setSwayTimer(type);
}

MtObject* cEmActDeadBase::MyDTI::newInstance() const {
    return new (16u) cEmActDeadBase;
}

void cEmActDeadBase::init() {
    this->cEmActDamageBase::init();
}

void cEmActDeadBase::move() {
    this->cAction::move();
}

void cEmActDeadBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActTraceBase::MyDTI::newInstance() const {
    return new (16u) cEmActTraceBase;
}

void cEmActTraceBase::init() {
    this->cEmActBase::init();
}

void cEmActTraceBase::move() {
    this->cAction::move();
}

void cEmActTraceBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActCatchBase::MyDTI::newInstance() const {
    return new (16u) cEmActCatchBase;
}

void cEmActCatchBase::init() {
    this->cEmActBase::init();
    setFallAction(41u);
}

void cEmActCatchBase::move() {
    this->cAction::move();
}

void cEmActCatchBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

MtObject* cEmActCaughtBase::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBase;
}

void cEmActCaughtBase::init() {
    this->cEmActBase::init();
    uDDOModel* t0 = mpModel;
    t0->mVelocity = MtVector3::Zero;
    t0->mAcceleration = MtVector3::Zero;
}

void cEmActCaughtBase::move() {
    this->cAction::move();
}

void cEmActCaughtBase::final() {
    this->cAction::final();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->mpReaction == nullptr) {
        return;
    }
    if (!mpEnemy->mpReaction->isChoiceActNo()) {
        return;
    }
    mpEnemy->mpReaction->mChoiceActNo = 0xFFFFFFFF;
    mpEnemy->mpReaction->mChoiceOptionFlg = 0;
}

void cEmActCaughtBase::ajustDirToCatchUnit(f32 frame) {
    if (mpModel->getCatchCtrlPtr() == nullptr) {
        return;
    }
    uDDOModel* pCatchUnit = static_cast<uDDOModel*>(sSetManager::getInstance()->getLayoutUnit(mpModel->getCatchCtrlPtr()->getCaughtUid()));
    if (pCatchUnit == nullptr) {
        return;
    }
    MtVector3 dir = (pCatchUnit->mPos - mpModel->mPos).normalize();
    mpModel->setFinalDirByFrame(dir, frame);
}

const MtDTI& cEmActBase::getDTI() const {
    return cEmActBase::DTI;
}

const MtDTI& cEmActNormalBase::getDTI() const {
    return cEmActNormalBase::DTI;
}

const MtDTI& cEmActMotPlay::getDTI() const {
    return cEmActMotPlay::DTI;
}

const MtDTI& cEmActHoverBase::getDTI() const {
    return cEmActHoverBase::DTI;
}

const MtDTI& cEmActFlyBase::getDTI() const {
    return cEmActFlyBase::DTI;
}

const MtDTI& cEmActAttackBase::getDTI() const {
    return cEmActAttackBase::DTI;
}

const MtDTI& cEmActDamageBase::getDTI() const {
    return cEmActDamageBase::DTI;
}

const MtDTI& cEmActDeadBase::getDTI() const {
    return cEmActDeadBase::DTI;
}

const MtDTI& cEmActTraceBase::getDTI() const {
    return cEmActTraceBase::DTI;
}

const MtDTI& cEmActCatchBase::getDTI() const {
    return cEmActCatchBase::DTI;
}

const MtDTI& cEmActCaughtBase::getDTI() const {
    return cEmActCaughtBase::DTI;
}

inline cEmActBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActBase::MyDTI cEmActBase::DTI("cEmActBase", &::cAction::DTI, 80ul, 0u, 0u);

inline cEmActNormalBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActNormalBase::MyDTI cEmActNormalBase::DTI("cEmActNormalBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActMotPlay::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActMotPlay::MyDTI cEmActMotPlay::DTI("cEmActMotPlay", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActHoverBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActHoverBase::MyDTI cEmActHoverBase::DTI("cEmActHoverBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActFlyBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActFlyBase::MyDTI cEmActFlyBase::DTI("cEmActFlyBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActAttackBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActAttackBase::MyDTI cEmActAttackBase::DTI("cEmActAttackBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActDamageBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDamageBase::MyDTI cEmActDamageBase::DTI("cEmActDamageBase", &::cEmActBase::DTI, 112ul, 0u, 0u);

inline cEmActDeadBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActDeadBase::MyDTI cEmActDeadBase::DTI("cEmActDeadBase", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

inline cEmActTraceBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActTraceBase::MyDTI cEmActTraceBase::DTI("cEmActTraceBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActCatchBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCatchBase::MyDTI cEmActCatchBase::DTI("cEmActCatchBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

inline cEmActCaughtBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmActCaughtBase::MyDTI cEmActCaughtBase::DTI("cEmActCaughtBase", &::cEmActBase::DTI, 80ul, 0u, 0u);

