// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy4LegL.h"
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

const MtDTI& cStateEnemy4LegLActAir::getDTI() const {
    return cStateEnemy4LegLActAir::DTI;
}

MtObject* cStateEnemy4LegLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegLActAir;
}

const MtDTI& cStateEnemy4LegLActDead::getDTI() const {
    return cStateEnemy4LegLActDead::DTI;
}

void cStateEnemy4LegLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy4LegLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy4LegLActDead::final() {
    this->cStateEnemyActDead::final();
}

MtObject* cStateEnemy4LegLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegLActDead;
}

const MtDTI& cStateEnemy4LegLActGround::getDTI() const {
    return cStateEnemy4LegLActGround::DTI;
}

MtObject* cStateEnemy4LegLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegLActGround;
}

inline cStateEnemy4LegLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegLActGround::MyDTI cStateEnemy4LegLActGround::DTI("cStateEnemy4LegLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegLActAir::MyDTI cStateEnemy4LegLActAir::DTI("cStateEnemy4LegLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegLActDead::MyDTI cStateEnemy4LegLActDead::DTI("cStateEnemy4LegLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

