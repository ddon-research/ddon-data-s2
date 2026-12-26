// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy2Leg.h"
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

const MtDTI& cStateEnemy2LegActAir::getDTI() const {
    return cStateEnemy2LegActAir::DTI;
}

MtObject* cStateEnemy2LegActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegActAir;
}

const MtDTI& cStateEnemy2LegActDead::getDTI() const {
    return cStateEnemy2LegActDead::DTI;
}

void cStateEnemy2LegActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy2LegActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy2LegActDead::final() {
    this->cStateEnemyActDead::final();
}

MtObject* cStateEnemy2LegActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegActDead;
}

const MtDTI& cStateEnemy2LegActGround::getDTI() const {
    return cStateEnemy2LegActGround::DTI;
}

MtObject* cStateEnemy2LegActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegActGround;
}

inline cStateEnemy2LegActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegActGround::MyDTI cStateEnemy2LegActGround::DTI("cStateEnemy2LegActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegActAir::MyDTI cStateEnemy2LegActAir::DTI("cStateEnemy2LegActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegActDead::MyDTI cStateEnemy2LegActDead::DTI("cStateEnemy2LegActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

