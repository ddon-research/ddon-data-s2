// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm2LegL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2LegL.h"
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

inline uEm2LegL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm2LegL::MyDTI uEm2LegL::DTI("uEm2LegL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm2LegL::MyDTI::newInstance() const {
    return new (16u) uEm2LegL;
}

uEm2LegL::uEm2LegL() {
    this->uDDOModel::mUnitId = this->uDDOModel::mUnitId | 2048u;
}

uEm2LegL::~uEm2LegL() {
}

void uEm2LegL::setupActionList() {
    // workaround
    enum {
        ACT_BANK_NORMAL = 0,
        ACT_BANK_ATTACK = 1,
        ACT_BANK_DAMAGE = 2,
        ACT_BANK_CAUGHT = 3,
    };
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(ACT_BANK_NORMAL, nEnemy::EnemyNormalActionList, nullptr);
        getActMgrPtr()->setActionList(ACT_BANK_ATTACK, nEnemy::EnemyAttackActionList, nullptr);
        getActMgrPtr()->setActionList(ACT_BANK_DAMAGE, nEnemy::EnemyDamageActionList, nullptr);
        getActMgrPtr()->setActionList(ACT_BANK_CAUGHT, nEnemy::EnemyCaughtActionList, nullptr);
    }
    if (getStateActionPtr() != nullptr && mpEnemyThink != nullptr) {
        getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
        getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemy2LegLActGround::DTI);
        getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemy2LegLActAir::DTI);
        getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemy2LegLActDead::DTI);
    }
}

const MtDTI& uEm2LegL::getDTI() const {
    return uEm2LegL::DTI;
}

