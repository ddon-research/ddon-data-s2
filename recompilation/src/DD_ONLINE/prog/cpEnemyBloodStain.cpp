// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "nRegionStatus.h"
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

__attribute__((weak)) void cpEnemyBloodStain::setup() {
    DDON_STUB("cpEnemyBloodStain::setup")
    /* stub */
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

__attribute__((weak)) void cpEnemyBloodStain::update() {
    DDON_STUB("cpEnemyBloodStain::update")
    /* stub */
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

__attribute__((weak)) void cpEnemyBloodStain::setBloodStainRes(rEnemyBloodStain* pRes) {
    DDON_STUB("cpEnemyBloodStain::setBloodStainRes")
    /* stub */
}

__attribute__((weak)) void cpEnemyBloodStain::setUpResourceAfter() {
    DDON_STUB("cpEnemyBloodStain::setUpResourceAfter")
    /* stub */
}

inline cpEnemyBloodStain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyBloodStain::MyDTI cpEnemyBloodStain::DTI("cpEnemyBloodStain", &::cpComponent::DTI, 128ul, 0u, 1u);

MtObject* cpEnemyBloodStain::MyDTI::newInstance() const {
    return nullptr;
}

