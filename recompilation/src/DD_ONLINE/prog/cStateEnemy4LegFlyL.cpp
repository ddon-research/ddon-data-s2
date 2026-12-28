// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cStateEnemy4LegFlyL.h"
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

MtObject* cStateEnemy4LegFlyLActGround::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegFlyLActGround;
}

MtObject* cStateEnemy4LegFlyLActAir::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegFlyLActAir;
}

MtObject* cStateEnemy4LegFlyLActDead::MyDTI::newInstance() const {
    return new (16u) cStateEnemy4LegFlyLActDead;
}

void cStateEnemy4LegFlyLActDead::init() {
    this->cStateEnemyActDead::init();
}

void cStateEnemy4LegFlyLActDead::move() {
    this->cStateEnemyActDead::move();
}

void cStateEnemy4LegFlyLActDead::final() {
    this->cStateEnemyActDead::final();
}

const MtDTI& cStateEnemy4LegFlyLActDead::getDTI() const {
    return cStateEnemy4LegFlyLActDead::DTI;
}

const MtDTI& cStateEnemy4LegFlyLActGround::getDTI() const {
    return cStateEnemy4LegFlyLActGround::DTI;
}

const MtDTI& cStateEnemy4LegFlyLActAir::getDTI() const {
    return cStateEnemy4LegFlyLActAir::DTI;
}

inline cStateEnemy4LegFlyLActGround::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegFlyLActGround::MyDTI cStateEnemy4LegFlyLActGround::DTI("cStateEnemy4LegFlyLActGround", &::cStateEnemyActGround::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegFlyLActAir::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegFlyLActAir::MyDTI cStateEnemy4LegFlyLActAir::DTI("cStateEnemy4LegFlyLActAir", &::cStateEnemyActAir::DTI, 48ul, 0u, 0u);

inline cStateEnemy4LegFlyLActDead::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cStateEnemy4LegFlyLActDead::MyDTI cStateEnemy4LegFlyLActDead::DTI("cStateEnemy4LegFlyLActDead", &::cStateEnemyActDead::DTI, 48ul, 0u, 0u);

