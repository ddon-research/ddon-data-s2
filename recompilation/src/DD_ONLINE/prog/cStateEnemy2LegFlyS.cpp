// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy2LegFlyS.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cState.h"
#include "cStateEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cStateEnemy2LegFlySActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlySActGround;
}

MtObject* cStateEnemy2LegFlySActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlySActAir;
}

MtObject* cStateEnemy2LegFlySActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlySActDead;
}

void cStateEnemy2LegFlySActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy2LegFlySActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy2LegFlySActDead::final() {
    this->cStateEnemyActDead::final();
}

const MtDTI& cStateEnemy2LegFlySActDead::getDTI() const {
    return cStateEnemy2LegFlySActDead::DTI;
}

const MtDTI& cStateEnemy2LegFlySActGround::getDTI() const {
    return cStateEnemy2LegFlySActGround::DTI;
}

const MtDTI& cStateEnemy2LegFlySActAir::getDTI() const {
    return cStateEnemy2LegFlySActAir::DTI;
}

inline cStateEnemy2LegFlySActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlySActGround::MyDTI cStateEnemy2LegFlySActGround::DTI("cStateEnemy2LegFlySActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegFlySActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlySActAir::MyDTI cStateEnemy2LegFlySActAir::DTI("cStateEnemy2LegFlySActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegFlySActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlySActDead::MyDTI cStateEnemy2LegFlySActDead::DTI("cStateEnemy2LegFlySActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

