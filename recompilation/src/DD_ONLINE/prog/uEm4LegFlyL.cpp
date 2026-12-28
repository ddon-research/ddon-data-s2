// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm4LegFlyL.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy4LegFlyL.h"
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

inline uEm4LegFlyL::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm4LegFlyL::MyDTI uEm4LegFlyL::DTI("uEm4LegFlyL", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEm4LegFlyL::MyDTI::newInstance() const {
    return new (16u) uEm4LegFlyL;
}

void uEm4LegFlyL::setupActionList() {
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
        getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemy4LegFlyLActGround::DTI);
        getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemy4LegFlyLActAir::DTI);
        getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemy4LegFlyLActDead::DTI);
    }
}

const MtDTI& uEm4LegFlyL::getDTI() const {
    return uEm4LegFlyL::DTI;
}

