// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm2LegFlyL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2LegFlyL.h"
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

inline uEm2LegFlyL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm2LegFlyL::MyDTI uEm2LegFlyL::DTI("uEm2LegFlyL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm2LegFlyL::MyDTI::newInstance() const {
    return new (16u) uEm2LegFlyL;
}

uEm2LegFlyL::uEm2LegFlyL() {
    this->uDDOModel::mUnitId = this->uDDOModel::mUnitId | 2048u;
}

void uEm2LegFlyL::setupActionList() {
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
    if (getStateActionPtr() != nullptr) {
        getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
        getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemy2LegFlyLActGround::DTI);
        getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemy2LegFlyLActAir::DTI);
        getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemy2LegFlyLActDead::DTI);
    }
}

const MtDTI& uEm2LegFlyL::getDTI() const {
    return uEm2LegFlyL::DTI;
}

