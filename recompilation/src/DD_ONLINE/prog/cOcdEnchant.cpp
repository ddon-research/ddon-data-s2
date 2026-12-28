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

inline cOcdEnchant::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdEnchant::MyDTI cOcdEnchant::DTI("cOcdEnchant", &::cOcdBase::DTI, 512ul, 0u, 0u);

inline cOcdEnchantEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdEnchantEnemy::MyDTI cOcdEnchantEnemy::DTI("cOcdEnchantEnemy", &::cOcdBase::DTI, 480ul, 0u, 0u);

MtObject* cOcdEnchant::MyDTI::newInstance() const {
    return new (16u) cOcdEnchant;
}

cOcdEnchant::~cOcdEnchant() {
}

void cOcdEnchant::resetEffect() {
    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(&mEfcHandle, 1);
    mEfcHandle.erase();
    if (mpModel->isHuman()) {
        uHuman* pHm = static_cast<uHuman*>(mpModel);
        for (u32 i = 0; i < 4; i++) {
            uWeapon* pWpn = nullptr;
            if (pHm->mpEquip != nullptr) {
                pWpn = pHm->mpEquip->getWeapon(i);
            }
            if (pWpn != nullptr) {
                cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pWpn->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
                if (pCpMrlReq != nullptr) {
                    pCpMrlReq->requestResetMaterial();
                }
            }
        }
        for (u32 i = 0; i < pHm->getEnchantEquipArrayLength(); i++) {
            uJobEquip* pEquip = pHm->getEnchantEquipArray(i);
            if (pEquip != nullptr) {
                cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pEquip->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
                if (pCpMrlReq != nullptr) {
                    pCpMrlReq->requestResetMaterial();
                }
            }
        }
        resetEnchantBakeWep();
        uHuman* pHu = static_cast<uHuman*>(mpModel);
        if (pHu->getJob() == nHuman::JOB_ID_10) {
            pHu->mpJob10->callbackReqEnchant();
        }
    }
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

void cOcdEnchant::callEnchantEffect() {
    s32 elemType = getElemType();
    uHuman* pHm = static_cast<uHuman*>(mpModel);
    cpEquip* pCpEquip = static_cast<cpEquip*>(pHm->getRootComponent()->find(cpEquip::DTI, true, true));
    bool isBow = false;
    if (pCpEquip != nullptr) {
        for (u32 i = 0; i < 4; i++) {
            uWeapon* pWpn = pCpEquip->getWeapon(i);
            if (pWpn != nullptr && pWpn->isKindOf(uWeapon::DTI)) {
                bool callEffect = true;
                bool changeMaterial = true;
                switch (pWpn->getWepCategory()) {
                case nWeapon::MACE:
                case nWeapon::GUN:
                    callEffect = false;
                    changeMaterial = false;
                    break;
                case nWeapon::BOW:
                    isBow = true;
                    break;
                default:
                    break;
                }
                if (changeMaterial) {
                    cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pWpn->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
                    if (pCpMrlReq != nullptr) {
                        pCpMrlReq->requestChangeElementMaterial(static_cast<nDDOGame::ELEMENT_TYPE>(elemType));
                    }
                }
                if (callEffect) {
                    bool isSubWep = false;
                    if (i == 1 || i == 3 || pWpn->getWepCategory() == nWeapon::QUIVER) {
                        isSubWep = true;
                    }
                    static_cast<sEffectExt*>(sEffect::getInstance())->setEnchantEffect(mpModel, pWpn, elemType, isSubWep, &mEfcHandle);
                }
            }
        }
    }
    for (u32 i = 0; i < pHm->getEnchantEquipArrayLength(); i++) {
        uJobEquip* pEquip = pHm->getEnchantEquipArray(i);
        if (pEquip != nullptr) {
            if (!isBow) {
                static_cast<sEffectExt*>(sEffect::getInstance())->setEnchantEffect(mpModel, pEquip, elemType, false, &mEfcHandle);
            }
            cpMrlChangeRequest* pCpMrlReq = static_cast<cpMrlChangeRequest*>(pEquip->getRootComponent()->find(cpMrlChangeRequest::DTI, true, true));
            if (pCpMrlReq != nullptr) {
                pCpMrlReq->requestChangeElementMaterial(static_cast<nDDOGame::ELEMENT_TYPE>(elemType));
            }
        }
    }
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

bool cOcdEnchant::isEnableInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableInit();
}

bool cOcdEnchant::isEnableMultiInit() const {
    return static_cast<const cOcdBase*>(this)->cOcdBase::isEnableMultiInit();
}

void cOcdEnchant::update() {
    this->cOcdBase::update();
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

void cOcdEnchant::createProperty(MtPropertyList& s) {
    this->cOcdBase::createProperty(s);
}

void cOcdEnchant::resetParam() {
    this->cOcdBase::resetParam();
}

MtObject* cOcdEnchantEnemy::MyDTI::newInstance() const {
    return new (16u) cOcdEnchantEnemy;
}

void cOcdEnchantEnemy::setup() {
    this->cOcdBase::setup();
}

void cOcdEnchantEnemy::init(bool initFlag) {
    cOcdBase::init(initFlag);
    initEnchant(initFlag);
    cContextInstance* pCon = mpModel->getContextInst();
    if (pCon != nullptr && mpModel->isEnemy()) {
        cContextInstEm* pConEm = static_cast<cContextInstEm*>(pCon);
        pConEm->setLastEnchantType(static_cast<nDDOGame::ELEMENT_TYPE>(getElemType()));
    }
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

const MtDTI& cOcdEnchantEnemy::getDTI() const {
    return cOcdEnchantEnemy::DTI;
}

const MtDTI& cOcdEnchant::getDTI() const {
    return cOcdEnchant::DTI;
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

bool cOcdEnchant::isEnableEndAction() const {
    return mIsEndReaction;
}

