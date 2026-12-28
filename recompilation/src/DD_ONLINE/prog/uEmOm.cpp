// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEmOm.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cStateEnemy.h"
#include "cStateEnemy2Leg.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpStateManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEmOm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEmOm::MyDTI uEmOm::DTI("uEmOm", &::uEnemy::DTI, 23744ul, 0u, 0u);

MtObject* uEmOm::MyDTI::newInstance() const {
    return new (16u) uEmOm;
}

uEmOm::~uEmOm() {
}

void uEmOm::setup() {
    this->uEnemy::setup();
    if (!isMaster()) {
        return;
    }
    if (getActionRequestPtr() == nullptr) {
        return;
    }
    getActionRequestPtr()->mRequestActionReq = 99;
}

void uEmOm::setupActionList() {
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
        getStateActionPtr()->addState(cState::STATE_GROUND, &cStateEnemy2LegActGround::DTI);
        getStateActionPtr()->addState(cState::STATE_AIR, &cStateEnemy2LegActAir::DTI);
        getStateActionPtr()->addState(cState::STATE_DEAD, &cStateEnemy2LegActDead::DTI);
    }
}

const MtDTI& uEmOm::getDTI() const {
    return uEmOm::DTI;
}

