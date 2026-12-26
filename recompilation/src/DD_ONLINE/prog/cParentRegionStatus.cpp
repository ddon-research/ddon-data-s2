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

const MtDTI& cParentRegionStatus::getDTI() const {
    return cParentRegionStatus::DTI;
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

__attribute__((weak)) void cParentRegionStatus::addDamage(HP_DATATYPE damage, bool isNoDeath, nObjCollision::UNIT_INV_THROUGH_TYPE invThroughType) {
    DDON_STUB("cParentRegionStatus::addDamage")
    /* stub */
}

void cParentRegionStatus::setParamFromRes(cParentRegionStatusParam* paramRes, bool initSet) {
    // Approximate from the ELF
    if (paramRes == nullptr) {
        return;
    }
    u32 t0 = paramRes->mNo;
    mNo = t0;
    mRegionCategory = static_cast<nRegionStatus::P_REGION_CATEGORY>(paramRes->mRegionCategory);
    mIsReGenerate = paramRes->mIsReGenerate;
    mRegenerateProprirty = static_cast<nRegionStatus::REGION_REGENERATE_PRIORITY>(paramRes->mRegenerateProprirty);
    mIsDamageToMain = paramRes->mIsDamageToMain;
    mBreakReactionNo = paramRes->mBreakReactionNo;
    f32 t1 = paramRes->mShPMax;
    mShrinkInfo.mEnduranceMax = t1;
    mShrinkInfo.mEndurance = mShrinkInfo.mEnduranceMax;
    mShrinkInfo.mCureSpeed = paramRes->mShPSpeed;
    f32 t2 = paramRes->mShPResetTimerMax;
    mShrinkInfo.mResetTimerMax = t2;
    mShrinkInfo.mResetTimer = mShrinkInfo.mResetTimerMax;
    f32 t3 = paramRes->mBlPMax;
    mBlowInfo.mEnduranceMax = t3;
    mBlowInfo.mEndurance = mBlowInfo.mEnduranceMax;
    mBlowInfo.mCureSpeed = paramRes->mBlPSpeed;
    f32 t4 = paramRes->mBlResetTimerMax;
    mBlowInfo.mResetTimerMax = t4;
    mBlowInfo.mResetTimer = mBlowInfo.mResetTimerMax;
    if (initSet) {
        if (mpOwnerModel != nullptr) {
            cContextInterface::setHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, paramRes->mHpMax, t0);
            if (mpOwnerModel != nullptr) {
                cContextInterface::setHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, paramRes->mHpMax, mNo);
                rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
                if (t5 != mpRegionBreakInfo) {
                    if (mpRegionBreakInfo != nullptr) {
                        mpRegionBreakInfo->release();
                        mpRegionBreakInfo = nullptr;
                    }
                    mpRegionBreakInfo = t5;
                    if (mpRegionBreakInfo != nullptr) {
                        t5->addRef();
                    }
                }
            } else {
                rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
                if (t5 != mpRegionBreakInfo) {
                    if (mpRegionBreakInfo != nullptr) {
                        mpRegionBreakInfo->release();
                        mpRegionBreakInfo = nullptr;
                    }
                    mpRegionBreakInfo = t5;
                    if (mpRegionBreakInfo != nullptr) {
                        t5->addRef();
                    }
                }
            }
        } else {
            if (mpOwnerModel != nullptr) {
                cContextInterface::setHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, paramRes->mHpMax, t0);
                rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
                if (t5 != mpRegionBreakInfo) {
                    if (mpRegionBreakInfo != nullptr) {
                        mpRegionBreakInfo->release();
                        mpRegionBreakInfo = nullptr;
                    }
                    mpRegionBreakInfo = t5;
                    if (mpRegionBreakInfo != nullptr) {
                        t5->addRef();
                    }
                }
            } else {
                rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
                if (t5 != mpRegionBreakInfo) {
                    if (mpRegionBreakInfo != nullptr) {
                        mpRegionBreakInfo->release();
                        mpRegionBreakInfo = nullptr;
                    }
                    mpRegionBreakInfo = t5;
                    if (mpRegionBreakInfo != nullptr) {
                        t5->addRef();
                    }
                }
            }
        }
    } else {
        if (mpOwnerModel != nullptr) {
            cContextInterface::setHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, paramRes->mHpMax, t0);
            rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
            if (t5 != mpRegionBreakInfo) {
                if (mpRegionBreakInfo != nullptr) {
                    mpRegionBreakInfo->release();
                    mpRegionBreakInfo = nullptr;
                }
                mpRegionBreakInfo = t5;
                if (mpRegionBreakInfo != nullptr) {
                    t5->addRef();
                }
            }
        } else {
            rRegionBreakInfo* t5 = paramRes->mpBreakInfo;
            if (t5 != mpRegionBreakInfo) {
                if (mpRegionBreakInfo != nullptr) {
                    mpRegionBreakInfo->release();
                    mpRegionBreakInfo = nullptr;
                }
                mpRegionBreakInfo = t5;
                if (mpRegionBreakInfo != nullptr) {
                    t5->addRef();
                }
            }
        }
    }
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

void cParentRegionStatus::setIsDead(bool flag) {
    if (mpOwnerModel == nullptr) {
        return;
    }
    cContextInterface::setIsDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, flag, mNo);
}

HP_DATATYPE cParentRegionStatus::getHp() const {
    if (mpOwnerModel != nullptr) {
        return cContextInterface::getHp(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
    } else {
        return 0;
    }
}

HP_DATATYPE cParentRegionStatus::getHpMax() const {
    if (mpOwnerModel != nullptr) {
        return cContextInterface::getHpMax(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo);
    } else {
        return 0;
    }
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

__attribute__((weak)) f32 cParentRegionStatus::getHpRate() const {
    DDON_STUB("cParentRegionStatus::getHpRate")
    return {};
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

void cParentRegionStatus::regenerateMasterSlave() {
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (!mpOwnerModel->mIsEnemy) {
        return;
    }
    static_cast<uEnemy*>(mpOwnerModel)->callbackRegionRegenerateMasterSlave(mNo, mRegionCategory);
}

bool cParentRegionStatus::isEnableRegenerate(bool isMaster) const {
    // Approximate from the ELF
    if (mNo != 0) {
        if (isMaster) {
            if (mpOwnerHpDmageCtrl != nullptr) {
                if (mpOwnerHpDmageCtrl->isDeadDying()) {
                    return false;
                }
            }
            if (mpOwnerModel != nullptr) {
                if (cContextInterface::isDead(mpOwnerModel->mContextInterface.mpContextInstance, mpOwnerModel->mContextInterface.mpContextCharacter, mNo)) {
                    return true;
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return false;
    }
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

inline cParentRegionStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParentRegionStatus::MyDTI cParentRegionStatus::DTI("cParentRegionStatus", &::MtObject::DTI, 176ul, 0u, 0u);

MtObject* cParentRegionStatus::MyDTI::newInstance() const {
    return new (16u) cParentRegionStatus;
}

