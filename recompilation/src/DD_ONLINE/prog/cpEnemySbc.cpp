// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEnemySbc.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cDelegate.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpScrCollision.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sOmManager.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEnemySbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEnemySbc::MyDTI cpEnemySbc::DTI("cpEnemySbc", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpEnemySbc::MyDTI::newInstance() const {
    return new (16u) cpEnemySbc;
}

void* cpEnemySbc::operator new(size_t sz, u32 align) {
    return cpEnemySbc::getAllocator()->memAlloc(sz, align, cpEnemySbc::DTI.getID());
}

cpEnemySbc::cpEnemySbc() {
    mSbcType = SBC_TYPE_INVALID;
    mIsSetSbc = false;
    mpEnemy = nullptr;
    mpOmCtrl = nullptr;
}

cpEnemySbc::~cpEnemySbc() {
}

void cpEnemySbc::setOwner(MtObject* pOwner) {
    mpEnemy = static_cast<uEnemy*>(pOwner);
}

void cpEnemySbc::setup() {
    this->cpComponent::setup();
    mpEnemy->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpEnemySbc::update, "");
    if (mSbcType != SBC_TYPE_TARASUKU) {
        return;
    }
    mpOmCtrl = sOmManager::getInstance()->getTarasuk();
}

void cpEnemySbc::kill() {
}

void cpEnemySbc::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpEnemy == nullptr) {
        return;
    }
    if (mpEnemy->isEnable()) {
        return;
    }
    mpEnemy = nullptr;
}

void cpEnemySbc::update() {
    if (!mIsSetSbc) {
        return;
    }
    mpEnemy->mObjStatus = mpEnemy->mObjStatus | 0x800000ul;
}

void cpEnemySbc::setEnemySbcType(cpEnemySbc::ENEMY_SBC_TYPE sbcType) {
    mSbcType = sbcType;
}

void cpEnemySbc::setEnemySbc(bool flag) {
    sOmManager::getInstance()->setSBC(mpOmCtrl, flag);
    mIsSetSbc = flag;
    if (mpEnemy->getScrCollisionPtr() == nullptr) {
        return;
    }
    mpEnemy->getScrCollisionPtr()->mIsSleep = mIsSetSbc;
}

void cpEnemySbc::setSbcPosAngle(MtVector3& pos, MtVector3& angle) {
    sOmManager::getInstance()->setSBCPosAngle(mpOmCtrl, pos, angle);
}

void cpEnemySbc::setTarasukSBCPartsOff() {
    if (mSbcType != SBC_TYPE_TARASUKU) {
        return;
    }
    sOmManager::getInstance()->setTarasukSBCPartsOff(mpOmCtrl);
}

bool cpEnemySbc::isSbcActive(u32 partsNo) {
    return sOmManager::getInstance()->getActiveSBC(mpOmCtrl, partsNo);
}

const MtDTI& cpEnemySbc::getDTI() const {
    return cpEnemySbc::DTI;
}

