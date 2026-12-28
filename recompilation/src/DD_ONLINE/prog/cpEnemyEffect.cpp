// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemyEffect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpEffectStatusManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rEmEffectTable.h"
#include "rTable.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEnemyEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyEffect::MyDTI cpEnemyEffect::DTI("cpEnemyEffect", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpEnemyEffect::MyDTI::newInstance() const {
    return new (16u) cpEnemyEffect;
}

void* cpEnemyEffect::operator new(size_t sz, u32 align) {
    return cpEnemyEffect::getAllocator()->memAlloc(sz, align, cpEnemyEffect::DTI.getID());
}

cpEnemyEffect::cpEnemyEffect() {
    mpEmEffectTableRes = nullptr;
}

cpEnemyEffect::~cpEnemyEffect() {
    if (mpEmEffectTableRes == nullptr) {
        return;
    }
    mpEmEffectTableRes->release();
    mpEmEffectTableRes = nullptr;
}

void cpEnemyEffect::setup() {
    this->cpComponent::setup();
}

void cpEnemyEffect::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpEnemyEffect::playEffectResTableIdx(u32 idx) {
    if (mpEmEffectTableRes != nullptr) {
        if (mpEmEffectTableRes->getDataNum() != 0) {
            for (unsigned int i0_3 = 0;;) {
                MtObject* t0 = mpEmEffectTableRes->getDataBase(i0_3);
                if (t0 != nullptr) {
                    cEmEffectTable* pResData = static_cast<cEmEffectTable*>(t0);
                    if (pResData->mIdx == idx) {
                        playEffect(pResData);
                    }
                }
                if ((i0_3 + 1u) < mpEmEffectTableRes->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

bool cpEnemyEffect::playEffect(const cEmEffectTable* pEmEffectTable) {
    if (pEmEffectTable == nullptr) {
        return false;
    }
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (p_owner == nullptr) {
        return false;
    }
    if (p_owner->mpEffectStatusManager != nullptr && p_owner->mpEffectProvider != nullptr) {
        rEffectProvider* pEpv = p_owner->mpEffectProvider->getResource(static_cast<cpEffectProvider::EPV_TYPE>(pEmEffectTable->mEffectResNo));
        if (pEpv == nullptr) {
            return false;
        }
        if (pEmEffectTable->mDieNoCall && p_owner->isDead()) {
            return false;
        }
    
        sEffectExt::EfcParam param;
        param.setParent(p_owner, pEmEffectTable->mBoneNo != 255u ? static_cast<s32>(pEmEffectTable->mBoneNo) : -1);
        param.setPos(pEmEffectTable->mOffsetPos);
        if (pEmEffectTable->mEffectSyncBitNo - 1u < 63u) {
            s64 bit = 1 << pEmEffectTable->mEffectSyncBitNo;
            if ((p_owner->mpEffectStatusManager->mSyncFlagOld & bit) == 0) {
                p_owner->mpEffectStatusManager->setSynchronizeEffect(
                    bit, static_cast<sEffectExt::EFC_END_TYPE>(pEmEffectTable->mEffectEndType), pEpv,
                    pEmEffectTable->mEffectIndexNo, pEmEffectTable->mEffectElementNo, param, p_owner);
            }
            p_owner->mpEffectStatusManager->mSyncFlag |= bit;
        } else {
            static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
                pEpv, pEmEffectTable->mEffectIndexNo, pEmEffectTable->mEffectElementNo, param, p_owner);
        }
    }
    return true;
}

void cpEnemyEffect::setResource(rEmEffectTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEmEffectTableRes != nullptr) {
        mpEmEffectTableRes->release();
        mpEmEffectTableRes = nullptr;
    }
    mpEmEffectTableRes = pRes;
    pRes->addRef();
}

const MtDTI& cpEnemyEffect::getDTI() const {
    return cpEnemyEffect::DTI;
}

