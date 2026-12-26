// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy2LegFlyL.h"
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

const MtDTI& cStateEnemy2LegFlyLActAir::getDTI() const {
    return cStateEnemy2LegFlyLActAir::DTI;
}

MtObject* cStateEnemy2LegFlyLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlyLActAir;
}

const MtDTI& cStateEnemy2LegFlyLActDead::getDTI() const {
    return cStateEnemy2LegFlyLActDead::DTI;
}

void cStateEnemy2LegFlyLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy2LegFlyLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy2LegFlyLActDead::final() {
    this->cStateEnemyActDead::final();
}

MtObject* cStateEnemy2LegFlyLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlyLActDead;
}

const MtDTI& cStateEnemy2LegFlyLActGround::getDTI() const {
    return cStateEnemy2LegFlyLActGround::DTI;
}

MtObject* cStateEnemy2LegFlyLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy2LegFlyLActGround;
}

inline cStateEnemy2LegFlyLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlyLActGround::MyDTI cStateEnemy2LegFlyLActGround::DTI("cStateEnemy2LegFlyLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegFlyLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlyLActAir::MyDTI cStateEnemy2LegFlyLActAir::DTI("cStateEnemy2LegFlyLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy2LegFlyLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy2LegFlyLActDead::MyDTI cStateEnemy2LegFlyLActDead::DTI("cStateEnemy2LegFlyLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

