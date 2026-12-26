// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy2LegL.h"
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

const MtDTI& cStateEnemy2LegLActAir::getDTI() const {
    return cStateEnemy2LegLActAir::DTI;
}

MtObject* cStateEnemy2LegLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegLActAir;
}

const MtDTI& cStateEnemy2LegLActDead::getDTI() const {
    return cStateEnemy2LegLActDead::DTI;
}

void cStateEnemy2LegLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy2LegLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy2LegLActDead::final() {
    this->cStateEnemyActDead::final();
}

MtObject* cStateEnemy2LegLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegLActDead;
}

const MtDTI& cStateEnemy2LegLActGround::getDTI() const {
    return cStateEnemy2LegLActGround::DTI;
}

MtObject* cStateEnemy2LegLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegLActGround;
}

inline cStateEnemy2LegLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegLActGround::MyDTI cStateEnemy2LegLActGround::DTI("cStateEnemy2LegLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegLActAir::MyDTI cStateEnemy2LegLActAir::DTI("cStateEnemy2LegLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegLActDead::MyDTI cStateEnemy2LegLActDead::DTI("cStateEnemy2LegLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

