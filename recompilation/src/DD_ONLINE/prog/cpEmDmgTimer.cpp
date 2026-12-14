// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpEmDmgTimer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nEnemy.h"
#include "rEmDmgTimerTbl.h"
#include "../../XFramework/sMain.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpEmDmgTimer::getDTI() const {
    return cpEmDmgTimer::DTI;
}

void* cpEmDmgTimer::operator new(size_t sz, u32 align) {
    return cpEmDmgTimer::getAllocator()->memAlloc(sz, align, cpEmDmgTimer::DTI.getID());
}

cpEmDmgTimer::cpEmDmgTimer() {
    mCurrentType = nEnemy::DTT_NOTHING;
    mDownTimer = 0.0f;
    mSwayTimer = 0.0f;
    mprEmDmgTimer = nullptr;
    mpModel = nullptr;
}

cpEmDmgTimer::~cpEmDmgTimer() {
    if (mprEmDmgTimer == nullptr) {
        return;
    }
    mprEmDmgTimer->release();
    mprEmDmgTimer = nullptr;
}

void cpEmDmgTimer::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpEmDmgTimer::setResource(rEmDmgTimerTbl* pRes) {
    if (mprEmDmgTimer != nullptr) {
        mprEmDmgTimer->release();
        mprEmDmgTimer = nullptr;
    }
    mprEmDmgTimer = pRes;
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
}

void cpEmDmgTimer::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(getOwner());
}

void cpEmDmgTimer::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

__attribute__((weak)) void cpEmDmgTimer::setDownTimer(nEnemy::DMG_TIMER_TYPE type) {
    DDON_STUB("cpEmDmgTimer::setDownTimer")
    /* stub */
}

__attribute__((weak)) void cpEmDmgTimer::setSwayTimer(nEnemy::DMG_TIMER_TYPE type) {
    DDON_STUB("cpEmDmgTimer::setSwayTimer")
    /* stub */
}

void cpEmDmgTimer::setDownTimerEx(nEnemy::DMG_TIMER_TYPE type, f32 addTime) {
    setDownTimer(type);
    mDownTimer = mDownTimer + addTime;
}

void cpEmDmgTimer::setSwayTimerEx(nEnemy::DMG_TIMER_TYPE type, f32 addTime) {
    setSwayTimer(type);
    mSwayTimer = mSwayTimer + addTime;
}

void cpEmDmgTimer::updateDownTimer() {
    if (mDownTimer > 0.0f) {
        mDownTimer = mDownTimer - sMain::getInstance()->mDeltaTime;
    }
    if (0.0f >= mDownTimer) {
        mDownTimer = 0.0f;
    }
}

void cpEmDmgTimer::updateSwayTimer() {
    if (mSwayTimer > 0.0f) {
        mSwayTimer = mSwayTimer - sMain::getInstance()->mDeltaTime;
    }
    if (0.0f >= mSwayTimer) {
        mSwayTimer = 0.0f;
    }
}

inline cpEmDmgTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmDmgTimer::MyDTI cpEmDmgTimer::DTI("cpEmDmgTimer", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpEmDmgTimer::MyDTI::newInstance() const {
    return new (16u) cpEmDmgTimer;
}

