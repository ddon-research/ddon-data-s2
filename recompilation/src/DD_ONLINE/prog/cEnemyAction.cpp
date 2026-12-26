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

const MtDTI& cEmActAttackBase::getDTI() const {
    return cEmActAttackBase::DTI;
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

MtObject* cEmActAttackBase::MyDTI::newInstance() const {
    return new (16u) cEmActAttackBase;
}

const MtDTI& cEmActBase::getDTI() const {
    return cEmActBase::DTI;
}

cEmActBase::cEmActBase() {
    mSafeMotionNo = 0;
    mRotateY = 0.0f;
    mpParam = nullptr;
    mpEnemy = nullptr;
    mSequenceTurnTargetPos = MtVector3::Zero;
}

__attribute__((weak)) void cEmActBase::init() {
    DDON_STUB("cEmActBase::init")
    /* stub */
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

bool cEmActBase::checkMove() {
    if (mpEnemy != nullptr) {
        return mpEnemy->isEnable();
    } else {
        return false;
    }
}

void cEmActBase::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mSequenceTurnTargetPos.x = offset.x + mSequenceTurnTargetPos.x;
    mSequenceTurnTargetPos.y = offset.y + mSequenceTurnTargetPos.y;
    mSequenceTurnTargetPos.z = offset.z + mSequenceTurnTargetPos.z;
}

void cEmActBase::createProperty(MtPropertyList& s) {
    this->cAction::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRotateY", &mRotateY, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSequenceTurnTargetPos", &mSequenceTurnTargetPos, 0u, 0u);
}

__attribute__((weak)) void cEmActBase::setMotion(u32 motNo, bool isForce, u32 attr, f32 hokan, f32 frame, f32 speed) {
    DDON_STUB("cEmActBase::setMotion")
    /* stub */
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

__attribute__((weak)) void cEmActBase::endDamageAction() {
    DDON_STUB("cEmActBase::endDamageAction")
    /* stub */
}

MtObject* cEmActBase::MyDTI::newInstance() const {
    return new (16u) cEmActBase;
}

const MtDTI& cEmActCatchBase::getDTI() const {
    return cEmActCatchBase::DTI;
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

MtObject* cEmActCatchBase::MyDTI::newInstance() const {
    return new (16u) cEmActCatchBase;
}

const MtDTI& cEmActCaughtBase::getDTI() const {
    return cEmActCaughtBase::DTI;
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

__attribute__((weak)) void cEmActCaughtBase::ajustDirToCatchUnit(f32 frame) {
    DDON_STUB("cEmActCaughtBase::ajustDirToCatchUnit")
    /* stub */
}

MtObject* cEmActCaughtBase::MyDTI::newInstance() const {
    return new (16u) cEmActCaughtBase;
}

const MtDTI& cEmActDamageBase::getDTI() const {
    return cEmActDamageBase::DTI;
}

__attribute__((weak)) void cEmActDamageBase::preInit() {
    DDON_STUB("cEmActDamageBase::preInit")
    /* stub */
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

__attribute__((weak)) bool cEmActDamageBase::isAdjustDmDir(nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    DDON_STUB("cEmActDamageBase::isAdjustDmDir")
    return {};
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

__attribute__((weak)) bool cEmActDamageBase::setVelocityFromDamageVec(nObjCollision::REACTION_TYPE reactionType, u32 detailType) {
    DDON_STUB("cEmActDamageBase::setVelocityFromDamageVec")
    return {};
}

__attribute__((weak)) void cEmActDamageBase::setVelocityDefault(nObjCollision::REACTION_TYPE reactionType) {
    DDON_STUB("cEmActDamageBase::setVelocityDefault")
    /* stub */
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

MtObject* cEmActDamageBase::MyDTI::newInstance() const {
    return new (16u) cEmActDamageBase;
}

const MtDTI& cEmActDeadBase::getDTI() const {
    return cEmActDeadBase::DTI;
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

MtObject* cEmActDeadBase::MyDTI::newInstance() const {
    return new (16u) cEmActDeadBase;
}

const MtDTI& cEmActFlyBase::getDTI() const {
    return cEmActFlyBase::DTI;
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

MtObject* cEmActFlyBase::MyDTI::newInstance() const {
    return new (16u) cEmActFlyBase;
}

const MtDTI& cEmActHoverBase::getDTI() const {
    return cEmActHoverBase::DTI;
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

MtObject* cEmActHoverBase::MyDTI::newInstance() const {
    return new (16u) cEmActHoverBase;
}

const MtDTI& cEmActMotPlay::getDTI() const {
    return cEmActMotPlay::DTI;
}

void cEmActMotPlay::init() {
    this->cEmActBase::init();
    u32 t0 = mpParam->getUParam2();
    if (mpParam->getMotNo1() != 0xFFFF) {
        mSafeMotionNo = mpParam->getMotNo1();
    }
    setMotion(mpParam->getMotNo0(), t0 != 0, 0u, -1.0f, 0.0f, 1.0f);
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

MtObject* cEmActMotPlay::MyDTI::newInstance() const {
    return new (16u) cEmActMotPlay;
}

const MtDTI& cEmActNormalBase::getDTI() const {
    return cEmActNormalBase::DTI;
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

MtObject* cEmActNormalBase::MyDTI::newInstance() const {
    return new (16u) cEmActNormalBase;
}

const MtDTI& cEmActTraceBase::getDTI() const {
    return cEmActTraceBase::DTI;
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

MtObject* cEmActTraceBase::MyDTI::newInstance() const {
    return new (16u) cEmActTraceBase;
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

