// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmPeace.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemyPeace.h"
#include "cpActionManager.h"
#include "cpEnemyThink.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEmPeace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmPeace::MyDTI uEmPeace::DTI("uEmPeace", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmPeace::MyDTI::newInstance() const {
    return new (16u) uEmPeace;
}

void uEmPeace::setupActionList() {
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
        if (!mpEnemyThink->isBigEnemy()) {
            getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
            getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemyPeaceActGround::DTI);
            getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemyPeaceActAir::DTI);
            getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemyPeaceActDead::DTI);
        } else {
            getStateActionPtr()->addState(cState::STATE_DEFAULT, &cStateEnemyBase::DTI);
            getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemyPeaceLActGround::DTI);
            getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemyPeaceLActAir::DTI);
            getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemyPeaceLActDead::DTI);
        }
    }
}

const MtDTI& uEmPeace::getDTI() const {
    return uEmPeace::DTI;
}

