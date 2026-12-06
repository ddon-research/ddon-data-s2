// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cOcdEnchant.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "cEfcHandle.h"
#include "cOcdBase.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpMrlChangeRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uJobEquip.h"
#include "uWeapon.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOcdEnchant::getDTI() const {
    return cOcdEnchant::DTI;
}

cOcdEnchant::~cOcdEnchant() {
}

void cOcdEnchant::createProperty(MtPropertyList& s) {
    this->cOcdBase::createProperty(s);
}

void cOcdEnchant::setup() {
    this->cOcdBase::setup();
}

__attribute__((weak)) void cOcdEnchant::init(bool initFlag) {
    DDON_STUB("cOcdEnchant::init")
    /* stub */
}

void cOcdEnchant::move() {
    this->cOcdBase::move();
}

void cOcdEnchant::final() {
    this->cOcdBase::final();
    resetEffect();
}

void cOcdEnchant::multiInit(bool initFlag) {
    this->cOcdBase::multiInit(initFlag);
}

void cOcdEnchant::resetParam() {
    this->cOcdBase::resetParam();
}

void cOcdEnchant::update() {
    this->cOcdBase::update();
}

bool cOcdEnchant::isEnableInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableInit();
}

bool cOcdEnchant::isEnableMove() const {
    return true;
}

bool cOcdEnchant::isEnableFinal() const {
    return true;
}

bool cOcdEnchant::isEnableMoveAfter() const {
    return true;
}

bool cOcdEnchant::isEnableMultiInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableMultiInit();
}

bool cOcdEnchant::isEnableEndAction() const {
    return mIsEndReaction;
}

void cOcdEnchant::updatePtr() {
    this->cOcdBase::updatePtr();
}

__attribute__((weak)) void cOcdEnchant::updateEfcHandle() {
    DDON_STUB("cOcdEnchant::updateEfcHandle")
    /* stub */
}

void cOcdEnchant::callbackDamage(cHitInfoAfter* pHitInfo) {
    this->cOcdBase::callbackDamage(pHitInfo);
}

__attribute__((weak)) void cOcdEnchant::setupEnchantBakeWep() {
    DDON_STUB("cOcdEnchant::setupEnchantBakeWep")
    /* stub */
}

__attribute__((weak)) void cOcdEnchant::callEnchantEffect() {
    DDON_STUB("cOcdEnchant::callEnchantEffect")
    /* stub */
}

__attribute__((weak)) void cOcdEnchant::resetEffect() {
    DDON_STUB("cOcdEnchant::resetEffect")
    /* stub */
}

MtObject* cOcdEnchant::MyDTI::newInstance() const {
    return new (16u) cOcdEnchant;
}

