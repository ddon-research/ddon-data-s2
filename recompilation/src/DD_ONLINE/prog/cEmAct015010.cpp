// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEmAct015010.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cActList.h"
#include "cAction.h"
#include "cBlowShrinkInfo.h"
#include "cEnemyAction.h"
#include "cpActionManager.h"
#include "cpEmDmgTimer.h"
#include "cpHpDamageCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm015010.h"
#include "uEnemy.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cEmAct01501YoroyoroDamage::getDTI() const {
    return cEmAct01501YoroyoroDamage::DTI;
}

__attribute__((weak)) void cEmAct01501YoroyoroDamage::preInit() {
    DDON_STUB("cEmAct01501YoroyoroDamage::preInit")
    /* stub */
}

void cEmAct01501YoroyoroDamage::init() {
    this->cEmActDamageBase::init();
    if (mpParam != nullptr) {
        setMotion(mpParam->getMotNo0(), true, 0u, 10.0f, 0.0f, 1.0f);
        if (mpParam->getNextAction() != 0xFFFFFFFFu) {
            setEndAction(mpParam->getNextAction());
        }
    }
    setSwayTimer(nEnemy::DTT_FROM_YOROYORO);
    const MtDTI& t0 = mpEnemy->getDTI();
    MT_CTSTR v0_1 = uEm015010::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            if (mpEnemy != nullptr) {
                static_cast<uEm015010*>(mpEnemy)->resetYoroyoro();
            }
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cEmAct01501YoroyoroDamage::move() {
    DDON_STUB("cEmAct01501YoroyoroDamage::move")
    /* stub */
}

__attribute__((weak)) void cEmAct01501YoroyoroDamage::final() {
    DDON_STUB("cEmAct01501YoroyoroDamage::final")
    /* stub */
}

inline cEmAct01501YoroyoroDamage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmAct01501YoroyoroDamage::MyDTI cEmAct01501YoroyoroDamage::DTI("cEmAct01501YoroyoroDamage", &::cEmActDamageBase::DTI, 112ul, 0u, 0u);

MtObject* cEmAct01501YoroyoroDamage::MyDTI::newInstance() const {
    return new (16u) cEmAct01501YoroyoroDamage;
}

