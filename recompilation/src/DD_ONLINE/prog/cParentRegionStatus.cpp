// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cParentRegionStatus.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cBlowShrinkInfo.h"
#include "cContextInterface.h"
#include "cHitInfoAfter.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpHpDamageCtrl.h"
#include "cpLockOn.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rRegionBreakInfo.h"
#include "rRegionStatusParam.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cParentRegionStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParentRegionStatus::MyDTI cParentRegionStatus::DTI("cParentRegionStatus", &::MtObject::DTI, 176ul, 0u, 0u);

MtObject* cParentRegionStatus::MyDTI::newInstance() const {
    return new (16u) cParentRegionStatus;
}

void* cParentRegionStatus::operator new(size_t sz, u32 align) {
    return cParentRegionStatus::getAllocator()->memAlloc(sz, align, cParentRegionStatus::DTI.getID());
}

cParentRegionStatus::cParentRegionStatus() {
    mNo = 0;
    mRegionCategory = nRegionStatus::P_REGION_CATEGORY_NORMAL;
    mRegenerateProprirty = nRegionStatus::REGION_REGENERATE_PRIORITY_LOW;
    mIsDamageToMain = false;
    mpRegionBreakInfo = nullptr;
    mIsReGenerate = false;
    mBreakReactionNo = 0;
    mpOwnerHpDmageCtrl = nullptr;
    mpOwnerModel = nullptr;
}

cParentRegionStatus::~cParentRegionStatus() {
    if (mpRegionBreakInfo == nullptr) {
        return;
    }
    mpRegionBreakInfo->release();
    mpRegionBreakInfo = nullptr;
}

void cParentRegionStatus::update(f32 deltaTime) {
    mShrinkInfo.update(deltaTime);
    mBlowInfo.update(deltaTime);
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (mpOwnerModel->isEnable()) {
        return;
    }
    mpOwnerModel = nullptr;
}

void cParentRegionStatus::setHp(HP_DATATYPE hp) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, hp, mNo);
}

void cParentRegionStatus::setHpMax(HP_DATATYPE hpMax) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    cContextInterface::setHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, hpMax, mNo);
}

HP_DATATYPE cParentRegionStatus::getHp() const {
    if (mpOwnerModel == nullptr) {
        return 0;
    }
    return mpOwnerModel->getContextInterface().getHp(mNo);
}

HP_DATATYPE cParentRegionStatus::getHpMax() const {
    if (mpOwnerModel == nullptr) {
        return 0;
    }
    return mpOwnerModel->getContextInterface().getHpMax(mNo);
}

bool cParentRegionStatus::isDead() const {
    if (mpOwnerModel != nullptr) {
        return cContextInterface::isDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
    } else {
        return true;
    }
}

bool cParentRegionStatus::isMainRegion() const {
    return mNo == 0;
}

void cParentRegionStatus::setIsDead(bool flag) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    cContextInterface::setIsDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, flag, mNo);
}

void cParentRegionStatus::callbackDamageAfter(cHitInfoAfter* pHitInfo) {
    if (pHitInfo == nullptr || mpOwnerModel == nullptr) {
        return;
    }
    
    if (isDead()) {
        return;
    }
    
    bool isNoDeath = pHitInfo->checkAttackParamFlag(0x40);
    HP_DATATYPE damage = static_cast<HP_DATATYPE>(pHitInfo->mHpDamageInfo.mDamage);
    
    nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType =
        static_cast<nObjCollision::UNIT_INV_THROUGH_TYPE>(
            pHitInfo->checkAttackParamGuard(
                static_cast<nObjCollision::GUARD_ANGLE_TYPE>(2)));
    
    addDamage(damage, isNoDeath, invThroughType);
    
    if (!isMainRegion() && isDead()) {
        if (mpOwnerModel != nullptr) {
            mpOwnerModel->callbackRegionBreak(pHitInfo);
        }
    }
}

void cParentRegionStatus::addDamage(HP_DATATYPE damage, bool isNoDeath, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    if (isDead()) {
        return;
    }
    if (mpOwnerHpDmageCtrl != nullptr) {
        if (mpOwnerHpDmageCtrl->isRequestDie()) {
            return;
        }
        mpOwnerHpDmageCtrl->addDamageCheatCheck(damage);
    }
    if (mpOwnerModel != nullptr && mpOwnerModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_HP_INV, invThroughType)) {
        return;
    }
    HP_DATATYPE hp = getHp();
    HP_DATATYPE hpMax = getHpMax();
    if (hp > damage) {
        hp -= damage;
    } else {
        hp = 0;
    }
    if (hp > hpMax) {
        hp = hpMax;
    }
    if (mNo == 0) {
        if (mpOwnerModel != nullptr && mpOwnerModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_DEATH, invThroughType)) {
            isNoDeath = true;
        }
    } else {
        if (mpOwnerModel != nullptr && mpOwnerModel->isDamageAttrActive_Through(nObjCollision::DAMAGE_NO_REGION_BREAK, invThroughType)) {
            isNoDeath = true;
        }
    }
    if (hp == 0) {
        if (isNoDeath) {
            setHp(1);
            return;
        }
        if (mpOwnerModel->isMaster()) {
            if (isMainRegion()) {
                if (mpOwnerHpDmageCtrl != nullptr) {
                    mpOwnerHpDmageCtrl->setRequestDie(true);
                }
            } else {
                setIsDead(true);
            }
        }
    }
    setHp(hp);
}

void cParentRegionStatus::setParamFromRes(cParentRegionStatusParam* paramRes, bool initSet) {
    if (paramRes == nullptr) {
        return;
    }
    mNo = paramRes->mNo;
    mRegionCategory = static_cast<nRegionStatus::P_REGION_CATEGORY>(paramRes->mRegionCategory);
    mIsReGenerate = paramRes->mIsReGenerate;
    mRegenerateProprirty = static_cast<nRegionStatus::REGION_REGENERATE_PRIORITY>(paramRes->mRegenerateProprirty);
    mIsDamageToMain = paramRes->mIsDamageToMain;
    mBreakReactionNo = paramRes->mBreakReactionNo;
    mShrinkInfo.mEnduranceMax = paramRes->mShPMax;
    mShrinkInfo.mEndurance = mShrinkInfo.mEnduranceMax;
    mShrinkInfo.mCureSpeed = paramRes->mShPSpeed;
    mShrinkInfo.mResetTimerMax = paramRes->mShPResetTimerMax;
    mShrinkInfo.mResetTimer = mShrinkInfo.mResetTimerMax;
    mBlowInfo.mEnduranceMax = paramRes->mBlPMax;
    mBlowInfo.mEndurance = mBlowInfo.mEnduranceMax;
    mBlowInfo.mCureSpeed = paramRes->mBlPSpeed;
    mBlowInfo.mResetTimerMax = paramRes->mBlResetTimerMax;
    mBlowInfo.mResetTimer = mBlowInfo.mResetTimerMax;
    if (initSet) {
        setHp(paramRes->mHpMax);
    }
    setHpMax(paramRes->mHpMax);
    setRegionBreakInfo(paramRes->mpBreakInfo);
}

bool cParentRegionStatus::healHp(HP_DATATYPE addHp, bool isForce) {
    if (!isForce) {
        if (mpOwnerHpDmageCtrl != nullptr) {
            if (mpOwnerHpDmageCtrl->isDeadDying()) {
                return false;
            } else {
                if (mpOwnerModel != nullptr) {
                    if (cContextInterface::isDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo)) {
                        return false;
                    } else {
                        if (mpOwnerModel != nullptr) {
                            HP_DATATYPE t0 = cContextInterface::getHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                            if (mpOwnerModel != nullptr) {
                                HP_DATATYPE t1 = cContextInterface::getHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                                if (t0 < t1) {
                                    if (mpOwnerModel != nullptr) {
                                        cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, (t1 < (addHp + t0)) ? t1 : (addHp + t0), mNo);
                                    }
                                    return true;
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
                } else {
                    return false;
                }
            }
        } else {
            if (mpOwnerModel != nullptr) {
                HP_DATATYPE t0 = cContextInterface::getHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                if (mpOwnerModel != nullptr) {
                    HP_DATATYPE t1 = cContextInterface::getHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                    if (t0 < t1) {
                        if (mpOwnerModel != nullptr) {
                            cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, (t1 < (addHp + t0)) ? t1 : (addHp + t0), mNo);
                        }
                        return true;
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
    } else {
        if (mpOwnerModel != nullptr) {
            HP_DATATYPE t0 = cContextInterface::getHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
            if (mpOwnerModel != nullptr) {
                HP_DATATYPE t1 = cContextInterface::getHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                if (t0 < t1) {
                    if (mpOwnerModel != nullptr) {
                        cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, (t1 < (addHp + t0)) ? t1 : (addHp + t0), mNo);
                    }
                    return true;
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
}

bool cParentRegionStatus::isEnableRegenerate(bool isMaster) const {
    if (mNo == 0) {
        return false;
    }
    if (isMaster) {
        if (mpOwnerHpDmageCtrl != nullptr) {
            if (mpOwnerHpDmageCtrl->isDeadDying()) {
                return false;
            }
        }
        if (!isDead()) {
            return false;
        }
    }
    return true;
}

void cParentRegionStatus::regenerateMaster(HP_DATATYPE addHp) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    HP_DATATYPE t0 = cContextInterface::getHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
    if (mpOwnerModel == nullptr) {
        return;
    }
    HP_DATATYPE t1 = cContextInterface::getHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
    if (t0 < t1) {
        if (mpOwnerModel != nullptr) {
            cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, (t1 < (addHp + t0)) ? t1 : (addHp + t0), mNo);
            if (mpOwnerModel != nullptr) {
                cContextInterface::setIsDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, false, mNo);
            }
        }
    }
}

f32 cParentRegionStatus::getHpRate() const {
    f64 hp = getHp();
    f64 hpMax = getHpMax();
    if (hpMax < 1.1920928955078125e-07) {
        return 0.0f;
    }
    f32 rate = hp / hpMax;
    return rate;
}

void cParentRegionStatus::updatePtr() {
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (mpOwnerModel->isEnable()) {
        return;
    }
    mpOwnerModel = nullptr;
}

void cParentRegionStatus::applyRegionBreakInfo() {
    if (mpRegionBreakInfo != nullptr) {
        cpLockOn* pOcLockOn = mpOwnerModel->getLockOnPtr();
        u32 dataNum = mpRegionBreakInfo->getDataNum();
        if (dataNum != 0) {
            if (pOcLockOn == nullptr) {
                for (unsigned int i3_3 = 0;;) {
                    if (mpRegionBreakInfo->getData(i3_3) != nullptr) {
                        if (mpOwnerModel != nullptr) {
                            cContextInterface::isDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
                        }
                    }
                    if (dataNum != (i3_3 + 1u)) {
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            } else {
                for (unsigned int i0_3 = 0;;) {
                    cRegionBreakInfo* t0 = mpRegionBreakInfo->getData(i0_3);
                    if (t0 != nullptr) {
                        if (mpOwnerModel != nullptr) {
                            if (cContextInterface::isDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo)) {
                                pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOffJointID), nLockOnTarget::STATE_BREAK);
                                pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOnJointID), nLockOnTarget::STATE_NORMAL);
                            } else {
                                pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOffJointID), nLockOnTarget::STATE_NORMAL);
                                pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOnJointID), nLockOnTarget::STATE_BREAK);
                            }
                        } else {
                            pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOffJointID), nLockOnTarget::STATE_BREAK);
                            pOcLockOn->setLockOnTargetState(static_cast<u32>(t0->mLockOnJointID), nLockOnTarget::STATE_NORMAL);
                        }
                    }
                    if (dataNum != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void cParentRegionStatus::regenerateMasterSlave() {
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (!mpOwnerModel->mIsEnemy) {
        return;
    }
    static_cast<uEnemy*>(mpOwnerModel)->callbackRegionRegenerateMasterSlave(mNo, mRegionCategory);
}

const MtDTI& cParentRegionStatus::getDTI() const {
    return cParentRegionStatus::DTI;
}

