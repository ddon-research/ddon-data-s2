// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemyWeak.h"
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

MtObject* cStateEnemyWeakActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakActGround;
}

MtObject* cStateEnemyWeakActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakActAir;
}

MtObject* cStateEnemyWeakActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakActDead;
}

MtObject* cStateEnemyWeakLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakLActGround;
}

MtObject* cStateEnemyWeakLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakLActAir;
}

MtObject* cStateEnemyWeakLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemyWeakLActDead;
}

void cStateEnemyWeakActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemyWeakActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemyWeakActDead::final() {
    this->cStateEnemyActDead::final();
}

void cStateEnemyWeakLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemyWeakLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemyWeakLActDead::final() {
    this->cStateEnemyActDead::final();
}

const MtDTI& cStateEnemyWeakActDead::getDTI() const {
    return cStateEnemyWeakActDead::DTI;
}

const MtDTI& cStateEnemyWeakLActDead::getDTI() const {
    return cStateEnemyWeakLActDead::DTI;
}

const MtDTI& cStateEnemyWeakActGround::getDTI() const {
    return cStateEnemyWeakActGround::DTI;
}

const MtDTI& cStateEnemyWeakActAir::getDTI() const {
    return cStateEnemyWeakActAir::DTI;
}

const MtDTI& cStateEnemyWeakLActGround::getDTI() const {
    return cStateEnemyWeakLActGround::DTI;
}

const MtDTI& cStateEnemyWeakLActAir::getDTI() const {
    return cStateEnemyWeakLActAir::DTI;
}

inline cStateEnemyWeakActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakActGround::MyDTI cStateEnemyWeakActGround::DTI("cStateEnemyWeakActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemyWeakActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakActAir::MyDTI cStateEnemyWeakActAir::DTI("cStateEnemyWeakActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemyWeakActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakActDead::MyDTI cStateEnemyWeakActDead::DTI("cStateEnemyWeakActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

inline cStateEnemyWeakLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakLActGround::MyDTI cStateEnemyWeakLActGround::DTI("cStateEnemyWeakLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemyWeakLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakLActAir::MyDTI cStateEnemyWeakLActAir::DTI("cStateEnemyWeakLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemyWeakLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemyWeakLActDead::MyDTI cStateEnemyWeakLActDead::DTI("cStateEnemyWeakLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

