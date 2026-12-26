// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemyFloat.h"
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

const MtDTI& cStateEnemyFloatActAir::getDTI() const {
    return cStateEnemyFloatActAir::DTI;
}

MtObject* cStateEnemyFloatActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyFloatActAir;
}

const MtDTI& cStateEnemyFloatActDead::getDTI() const {
    return cStateEnemyFloatActDead::DTI;
}

void cStateEnemyFloatActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemyFloatActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemyFloatActDead::final() {
    this->cStateEnemyActDead::final();
}

MtObject* cStateEnemyFloatActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyFloatActDead;
}

const MtDTI& cStateEnemyFloatActGround::getDTI() const {
    return cStateEnemyFloatActGround::DTI;
}

MtObject* cStateEnemyFloatActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyFloatActGround;
}

inline cStateEnemyFloatActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyFloatActGround::MyDTI cStateEnemyFloatActGround::DTI("cStateEnemyFloatActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemyFloatActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyFloatActAir::MyDTI cStateEnemyFloatActAir::DTI("cStateEnemyFloatActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemyFloatActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyFloatActDead::MyDTI cStateEnemyFloatActDead::DTI("cStateEnemyFloatActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

