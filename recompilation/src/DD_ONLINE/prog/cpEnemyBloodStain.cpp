// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemyBloodStain.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpDDMrlMgr.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEnemyBloodStain.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpEnemyBloodStain::getDTI() const {
    return cpEnemyBloodStain::DTI;
}

void* cpEnemyBloodStain::operator new(size_t sz, u32 align) {
    return cpEnemyBloodStain::getAllocator()->memAlloc(sz, align, cpEnemyBloodStain::DTI.getID());
}

cpEnemyBloodStain::cpEnemyBloodStain() {
    mBloodStainType = nEnemy::ENEMY_BLOOD_STAIN_TYPE_HP;
    mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_0;
    mHpRateLv1 = 0.7f;
    mHpRateLv2 = 0.5f;
    mHpRateLv3 = 0.3f;
    mRegionNoLv1 = nRegionStatus::P_REGION_INVALID;
    mRegionNoLv2 = nRegionStatus::P_REGION_INVALID;
    mRegionNoLv3 = nRegionStatus::P_REGION_INVALID;
    mpEnemy = nullptr;
    mpBloodStainRes = nullptr;
}

cpEnemyBloodStain::~cpEnemyBloodStain() {
}

void cpEnemyBloodStain::setup() {
    this->cpComponent::setup();
    if (mpEnemy == nullptr) {
        return;
    }
    mpEnemy->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEnemyBloodStain::update, "");
    if (mpEnemy->isBigEnemy()) {
        mHpRateLv1 = 0.5f;
        mHpRateLv2 = 0.3f;
        mHpRateLv3 = 0.1f;
    } else {
        mHpRateLv1 = 0.7f;
        mHpRateLv2 = 0.5f;
        mHpRateLv3 = 0.3f;
    }
}

void cpEnemyBloodStain::kill() {
    if (mpBloodStainRes == nullptr) {
        return;
    }
    mpBloodStainRes->release();
    mpBloodStainRes = nullptr;
}

void cpEnemyBloodStain::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uEnemy*>(pOwner);
}

void cpEnemyBloodStain::update() {
    // Approximate from the ELF
    nEnemy::ENEMY_BLOOD_STAIN_TYPE t0 = mBloodStainType;
    if (t0 != nEnemy::ENEMY_BLOOD_STAIN_TYPE_NONE) {
        if (t0 == nEnemy::ENEMY_BLOOD_STAIN_TYPE_REGION) {
            uEnemy* t1 = mpEnemy;
            cpDDMrlMgr* t2 = t1->mpDDMrlMgr;
            if (t2 != nullptr) {
                cpHpDamageCtrl* t3 = t1->getHpDamageCtrlPtr();
                nEnemy::ENEMY_BLOOD_STAIN_LV t4 = mCurrentLevel;
                if (t4 != nEnemy::ENEMY_BLOOD_STAIN_LV_2) {
                    if (t4 == nEnemy::ENEMY_BLOOD_STAIN_LV_1) {
                        nRegionStatus::P_REGION_TYPE t5 = mRegionNoLv2;
                        if (t3->isDead(static_cast<u32>(t5))) {
                            mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_2;
                            t2->requestBloodStainPhase(2u);
                        } else {
                            nEnemy::ENEMY_BLOOD_STAIN_LV t13 = mCurrentLevel;
                            t2->requestBloodStainPhase(static_cast<u32>(t13));
                        }
                    } else {
                        if (t4 == nEnemy::ENEMY_BLOOD_STAIN_LV_0) {
                            nRegionStatus::P_REGION_TYPE t11 = mRegionNoLv1;
                            if (t3->isDead(static_cast<u32>(t11))) {
                                mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_1;
                                t2->requestBloodStainPhase(1u);
                            } else {
                                nEnemy::ENEMY_BLOOD_STAIN_LV t13 = mCurrentLevel;
                                t2->requestBloodStainPhase(static_cast<u32>(t13));
                            }
                        } else {
                            nEnemy::ENEMY_BLOOD_STAIN_LV t13 = mCurrentLevel;
                            t2->requestBloodStainPhase(static_cast<u32>(t13));
                        }
                    }
                } else {
                    nRegionStatus::P_REGION_TYPE t9 = mRegionNoLv3;
                    if (t3->isDead(static_cast<u32>(t9))) {
                        mCurrentLevel = nEnemy::ENEMY_BLOOD_STAIN_LV_3;
                        t2->requestBloodStainPhase(3u);
                    } else {
                        nEnemy::ENEMY_BLOOD_STAIN_LV t13 = mCurrentLevel;
                        t2->requestBloodStainPhase(static_cast<u32>(t13));
                    }
                }
            }
        } else {
            if (t0 == nEnemy::ENEMY_BLOOD_STAIN_TYPE_HP) {
                updateHpRate();
            }
        }
    } else {
        uEnemy* t7 = mpEnemy;
        cpDDMrlMgr* t8 = t7->mpDDMrlMgr;
        if (t8 != nullptr) {
            t8->requestBloodStainPhase(0u);
        }
    }
}

void cpEnemyBloodStain::updateHpRate() {
    cpDDMrlMgr* pMrlMgr = mpEnemy->mpDDMrlMgr;
    if (pMrlMgr == nullptr) {
        return;
    }
    f32 hpRate = mpEnemy->getHpDamageCtrlPtr()->getHpRate(0u);
    if (hpRate > mHpRateLv1) {
        pMrlMgr->requestBloodStainPhase(0u);
    } else {
        if (hpRate > mHpRateLv2) {
            if (mHpRateLv1 >= hpRate) {
                pMrlMgr->requestBloodStainPhase(1u);
            } else {
                if (hpRate > mHpRateLv3) {
                    if (mHpRateLv2 >= hpRate) {
                        pMrlMgr->requestBloodStainPhase(2u);
                    } else {
                        pMrlMgr->requestBloodStainPhase(3u);
                    }
                } else {
                    pMrlMgr->requestBloodStainPhase(3u);
                }
            }
        } else {
            if (hpRate > mHpRateLv3) {
                if (mHpRateLv2 >= hpRate) {
                    pMrlMgr->requestBloodStainPhase(2u);
                } else {
                    pMrlMgr->requestBloodStainPhase(3u);
                }
            } else {
                pMrlMgr->requestBloodStainPhase(3u);
            }
        }
    }
}

void cpEnemyBloodStain::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

void cpEnemyBloodStain::setBloodStainRes(rEnemyBloodStain* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpBloodStainRes != nullptr) {
        mpBloodStainRes->release();
        mpBloodStainRes = nullptr;
    }
    mpBloodStainRes = pRes;
    pRes->addRef();
    if (pRes->getDataNum() == 0) {
        return;
    }
    const cEnemyBloodStain* pData = pRes->getData(0u);
    if (pData == nullptr) {
        return;
    }
    mBloodStainType = static_cast<nEnemy::ENEMY_BLOOD_STAIN_TYPE>(pData->mBloodStainType);
    mHpRateLv1 = pData->mHpRateLv1;
    mHpRateLv2 = pData->mHpRateLv2;
    mHpRateLv3 = pData->mHpRateLv3;
    mRegionNoLv1 = static_cast<nRegionStatus::P_REGION_TYPE>(pData->mRegionNoLv1);
    mRegionNoLv2 = static_cast<nRegionStatus::P_REGION_TYPE>(pData->mRegionNoLv2);
    mRegionNoLv3 = static_cast<nRegionStatus::P_REGION_TYPE>(pData->mRegionNoLv3);
}

void cpEnemyBloodStain::setUpResourceAfter() {
    if (!mpEnemy->isAnimal()) {
        return;
    }
    mBloodStainType = nEnemy::ENEMY_BLOOD_STAIN_TYPE_NONE;
}

inline cpEnemyBloodStain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyBloodStain::MyDTI cpEnemyBloodStain::DTI("cpEnemyBloodStain", &::cpComponent::DTI, 128ul, 0u, 1u);

MtObject* cpEnemyBloodStain::MyDTI::newInstance() const {
    return nullptr;
}

