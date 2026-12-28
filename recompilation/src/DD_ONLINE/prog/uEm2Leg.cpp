// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm2Leg.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2Leg.h"
#include "cpActionManager.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEm2Leg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm2Leg::MyDTI uEm2Leg::DTI("uEm2Leg", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm2Leg::MyDTI::newInstance() const {
    return new (16u) uEm2Leg;
}

uEm2Leg::uEm2Leg() {
}

uEm2Leg::~uEm2Leg() {
}

void uEm2Leg::setupActionList() {
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(0u, nEnemy::EnemyNormalActionList, nullptr);
        getActMgrPtr()->setActionList(1u, nEnemy::EnemyAttackActionList, nullptr);
        getActMgrPtr()->setActionList(2u, nEnemy::EnemyDamageActionList, nullptr);
        getActMgrPtr()->setActionList(3u, nEnemy::EnemyCaughtActionList, nullptr);
    }
    if (getStateActionPtr() != nullptr && mpEnemyThink != nullptr) {
        getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
        getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemy2LegActGround::DTI);
        getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemy2LegActAir::DTI);
        getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemy2LegActDead::DTI);
    }
}

const MtDTI& uEm2Leg::getDTI() const {
    return uEm2Leg::DTI;
}

