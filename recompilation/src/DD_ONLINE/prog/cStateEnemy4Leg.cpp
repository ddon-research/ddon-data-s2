// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy4Leg.h"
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

MtObject* cStateEnemy4LegActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegActGround;
}

MtObject* cStateEnemy4LegActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegActAir;
}

MtObject* cStateEnemy4LegActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegActDead;
}

void cStateEnemy4LegActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy4LegActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy4LegActDead::final() {
    this->cStateEnemyActDead::final();
}

const MtDTI& cStateEnemy4LegActDead::getDTI() const {
    return cStateEnemy4LegActDead::DTI;
}

const MtDTI& cStateEnemy4LegActGround::getDTI() const {
    return cStateEnemy4LegActGround::DTI;
}

const MtDTI& cStateEnemy4LegActAir::getDTI() const {
    return cStateEnemy4LegActAir::DTI;
}

inline cStateEnemy4LegActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegActGround::MyDTI cStateEnemy4LegActGround::DTI("cStateEnemy4LegActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegActAir::MyDTI cStateEnemy4LegActAir::DTI("cStateEnemy4LegActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegActDead::MyDTI cStateEnemy4LegActDead::DTI("cStateEnemy4LegActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

