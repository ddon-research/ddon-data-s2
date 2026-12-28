// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmWeak.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemyWeak.h"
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

inline uEmWeak::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmWeak::MyDTI uEmWeak::DTI("uEmWeak", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmWeak::MyDTI::newInstance() const {
    return new (16u) uEmWeak;
}

uEmWeak::uEmWeak() {
}

uEmWeak::~uEmWeak() {
}

void uEmWeak::setupActionList() {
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
        if (mpEnemyThink->isBigEnemy() == false) {
            getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
            getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemyWeakActGround::DTI);
            getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemyWeakActAir::DTI);
            getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemyWeakActDead::DTI);
        } else {
            getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
            getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemyWeakLActGround::DTI);
            getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemyWeakLActAir::DTI);
            getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemyWeakLActDead::DTI);
        }
    }
}

const MtDTI& uEmWeak::getDTI() const {
    return uEmWeak::DTI;
}

