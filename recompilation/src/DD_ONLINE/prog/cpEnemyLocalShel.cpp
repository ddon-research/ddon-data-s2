// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemyLocalShel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "cThinkMgr.h"
#include "cpComponent.h"
#include "cpRootComponent.h"
#include "cpShlShotCtrl.h"
#include "cpStatusCheck.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEnemyLocalShelTable.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEnemyLocalShel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemyLocalShel::MyDTI cpEnemyLocalShel::DTI("cpEnemyLocalShel", &::cpComponent::DTI, 96ul, 0u, 0u);

MtObject* cpEnemyLocalShel::MyDTI::newInstance() const {
    return new (16u) cpEnemyLocalShel;
}

void* cpEnemyLocalShel::operator new(size_t sz, u32 align) {
    return cpEnemyLocalShel::getAllocator()->memAlloc(sz, align, cpEnemyLocalShel::DTI.getID());
}

cpEnemyLocalShel::cpEnemyLocalShel() {
    mpEnemyLocalShelTableRes = nullptr;
    mcSyncFlag.mSyncFlag = 0;
    mcSyncFlag.mSyncFlagOld = 0;
}

cpEnemyLocalShel::~cpEnemyLocalShel() {
    if (mpEnemyLocalShelTableRes != nullptr) {
        mpEnemyLocalShelTableRes->release();
        mpEnemyLocalShelTableRes = nullptr;
    }
}

void cpEnemyLocalShel::setup() {
    this->cpComponent::setup();
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent == nullptr) {
        return;
    }
    pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEnemyLocalShel::compMoveAfter, "");
}

void cpEnemyLocalShel::compMoveAfter() {
    if (!mActive) {
        return;
    }
    mcSyncFlag.mSyncFlagOld = mcSyncFlag.mSyncFlag;
    mcSyncFlag.mSyncFlag = 0;
}

void cpEnemyLocalShel::updatePtr() {
    this->cpComponent::updatePtr();
}

void cpEnemyLocalShel::playResTableIdx(u32 idx) {
    if (mpEnemyLocalShelTableRes != nullptr) {
        if (mpEnemyLocalShelTableRes->getDataNum() != 0) {
            for (unsigned int i0_3 = 0;;) {
                cEnemyLocalShelTable* t0 = mpEnemyLocalShelTableRes->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mIdx == idx) {
                        play(t0);
                    }
                }
                if ((i0_3 + 1u) < mpEnemyLocalShelTableRes->getDataNum()) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

bool cpEnemyLocalShel::play(const cEnemyLocalShelTable* pEmShelTable) {
    if (!pEmShelTable) {
        return false;
    }
    uDDOModel* p_owner = static_cast<uDDOModel*>(getOwner());
    if (!p_owner) {
        return false;
    }
    if (p_owner->isDead() && pEmShelTable->mDieIsNoCall) {
        return false;
    }
    bool bShellShotReq = false;
    bool bUuseSyncBit = false;
    u32 syncBit = 0;
    if (pEmShelTable->mSyncFlagMax32 > 0 && pEmShelTable->mSyncFlagMax32 <= 32) {
        syncBit = 1 << (pEmShelTable->mSyncFlagMax32 - 1);
        if (mcSyncFlag.checkOnSyncFlagOld(syncBit)) {
            mcSyncFlag.onSyncFlag(syncBit);
            return false;
        }
        bUuseSyncBit = true;
    }
    u32 shellType = pEmShelTable->mShellNo;
    if (shellType >= 1001) {
        cpStatusCheck* pStatusCheck = static_cast<cpStatusCheck*>(p_owner->getRootComponent()->find(cpStatusCheck::DTI, true, true));
        if (!pStatusCheck) {
            return false;
        }
        shellType -= 1000;
        if (pStatusCheck->checkSelectGroupType(shellType)) {
            for (u32 h = 0; h < pStatusCheck->getResultCount(); h++) {
                s32 idx = pStatusCheck->getResult(h);
                if (idx > 0) {
                    cpShlShotCtrl* pShlShotCtrl = p_owner->getShlShotCtrlPtr();
                    if (pShlShotCtrl) {
                        pShlShotCtrl->requestShotShellFromResource(idx);
                        bShellShotReq = true;
                        break;
                    }
                }
            }
        }
    } else {
        cpShlShotCtrl* pShlShotCtrl = p_owner->getShlShotCtrlPtr();
        if (pShlShotCtrl) {
            pShlShotCtrl->requestShotShellFromResource(shellType);
            bShellShotReq = true;
        }
    }
    if (bShellShotReq) {
        if (bUuseSyncBit) {
            mcSyncFlag.onSyncFlag(syncBit);
        }
        return true;
    }
    return false;
}

void cpEnemyLocalShel::setResource(rEnemyLocalShelTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpEnemyLocalShelTableRes != nullptr) {
        mpEnemyLocalShelTableRes->release();
        mpEnemyLocalShelTableRes = nullptr;
    }
    mpEnemyLocalShelTableRes = pRes;
    pRes->addRef();
}

const MtDTI& cpEnemyLocalShel::getDTI() const {
    return cpEnemyLocalShel::DTI;
}

