// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemyPeace.h"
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

MtObject* cStateEnemyPeaceActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceActGround;
}

MtObject* cStateEnemyPeaceActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceActAir;
}

MtObject* cStateEnemyPeaceActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceActDead;
}

MtObject* cStateEnemyPeaceLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceLActGround;
}

MtObject* cStateEnemyPeaceLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceLActAir;
}

MtObject* cStateEnemyPeaceLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyPeaceLActDead;
}

void cStateEnemyPeaceActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemyPeaceActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemyPeaceActDead::final() {
    this->cStateEnemyActDead::final();
}

void cStateEnemyPeaceLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemyPeaceLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemyPeaceLActDead::final() {
    this->cStateEnemyActDead::final();
}

const MtDTI& cStateEnemyPeaceActDead::getDTI() const {
    return cStateEnemyPeaceActDead::DTI;
}

const MtDTI& cStateEnemyPeaceLActDead::getDTI() const {
    return cStateEnemyPeaceLActDead::DTI;
}

const MtDTI& cStateEnemyPeaceActGround::getDTI() const {
    return cStateEnemyPeaceActGround::DTI;
}

const MtDTI& cStateEnemyPeaceActAir::getDTI() const {
    return cStateEnemyPeaceActAir::DTI;
}

const MtDTI& cStateEnemyPeaceLActGround::getDTI() const {
    return cStateEnemyPeaceLActGround::DTI;
}

const MtDTI& cStateEnemyPeaceLActAir::getDTI() const {
    return cStateEnemyPeaceLActAir::DTI;
}

inline cStateEnemyPeaceActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceActGround::MyDTI cStateEnemyPeaceActGround::DTI("cStateEnemyPeaceActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemyPeaceActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceActAir::MyDTI cStateEnemyPeaceActAir::DTI("cStateEnemyPeaceActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemyPeaceActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceActDead::MyDTI cStateEnemyPeaceActDead::DTI("cStateEnemyPeaceActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

inline cStateEnemyPeaceLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceLActGround::MyDTI cStateEnemyPeaceLActGround::DTI("cStateEnemyPeaceLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemyPeaceLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceLActAir::MyDTI cStateEnemyPeaceLActAir::DTI("cStateEnemyPeaceLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemyPeaceLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyPeaceLActDead::MyDTI cStateEnemyPeaceLActDead::DTI("cStateEnemyPeaceLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

