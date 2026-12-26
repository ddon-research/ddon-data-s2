// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cOcdEnchant.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextPlayerInfo.h"
#include "cEfcHandle.h"
#include "cOcdBase.h"
#include "cpComponent.h"
#include "cpEquip.h"
#include "cpMrlChangeRequest.h"
#include "cpRootComponent.h"
#include "cpjob10.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

void cOcdEnchant::init(bool initFlag) {
    this->cOcdBase::init(initFlag);
    if (this->mpModel->isHuman()) {
        this->callEnchantEffect();
        this->setupEnchantBakeWep();
        uHuman* pHuman = static_cast<uHuman*>(this->mpModel);
        if (pHuman->getJob() == 10) {
            pHuman->mpJob10->callbackReqEnchant();
        }
    }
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

void cOcdEnchant::updateEfcHandle() {
    cOcdBase::updateEfcHandle();
    static_cast<sEffectExt*>(sEffect::getInstance())->updateEffectHandlePtrArray(&mEfcHandle);
}

void cOcdEnchant::callbackDamage(cHitInfoAfter* pHitInfo) {
    this->cOcdBase::callbackDamage(pHitInfo);
}

void cOcdEnchant::setupEnchantBakeWep() {
    if (!mpModel->isHuman()) {
        return;
    }
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    if (pHm == nullptr || !pHm->isBakeWep()) {
        return;
    }
    s32 joint_no = pHm->getBakeWepEnchantEffecyJoint();
    if (joint_no < 0 || !pHm->isBaked()) {
        return;
    }
    s32 elemType = getElemType();
    if (elemType == nDDOGame::ELEMENT_TYPE_NONE) {
        return;
    }
    cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pHm->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
    if (pCpMrlReq != nullptr) {
        pCpMrlReq->requestChangeElementMaterial(static_cast<nDDOGame::ELEMENT_TYPE>(elemType));
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->setEnchantEffect(mpModel, elemType, false, joint_no, &mEfcHandle);
    pHm->setBakeWepEnchantFinish(true);
}

__attribute__((weak)) void cOcdEnchant::callEnchantEffect() {
    DDON_STUB("cOcdEnchant::callEnchantEffect")
    /* stub */
}

__attribute__((weak)) void cOcdEnchant::resetEffect() {
    DDON_STUB("cOcdEnchant::resetEffect")
    /* stub */
}

inline cOcdEnchant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdEnchant::MyDTI cOcdEnchant::DTI("cOcdEnchant", &::cOcdBase::DTI, 512ul, 0u, 0u);

MtObject* cOcdEnchant::MyDTI::newInstance() const {
    return new (16u) cOcdEnchant;
}

const MtDTI& cOcdEnchantEnemy::getDTI() const {
    return cOcdEnchantEnemy::DTI;
}

void cOcdEnchantEnemy::setup() {
    this->cOcdBase::setup();
}

__attribute__((weak)) void cOcdEnchantEnemy::init(bool initFlag) {
    DDON_STUB("cOcdEnchantEnemy::init")
    /* stub */
}

void cOcdEnchantEnemy::move() {
    this->cOcdBase::move();
}

void cOcdEnchantEnemy::final() {
    this->cOcdBase::final();
    if (mpModel == nullptr) {
        return;
    }
    cpComponent* t0 = mpModel->mComponentMgr.getRootComponent()->find(cpMrlChangeRequest::DTI, true, true);
    if (t0 == nullptr) {
        return;
    }
    static_cast<cpMrlChangeRequest*>(t0)->requestEnemyChangeElementMaterial(nDDOGame::ELEMENT_TYPE_INIT);
}

inline cOcdEnchantEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdEnchantEnemy::MyDTI cOcdEnchantEnemy::DTI("cOcdEnchantEnemy", &::cOcdBase::DTI, 480ul, 0u, 0u);

MtObject* cOcdEnchantEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdEnchantEnemy;
}

