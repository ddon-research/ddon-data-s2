// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpEmDmgTimer.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nEnemy.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEmDmgTimerTbl.h"
#include "../../XFramework/sMain.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpEmDmgTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpEmDmgTimer::MyDTI cpEmDmgTimer::DTI("cpEmDmgTimer", &::cpComponent::DTI, 112ul, 0u, 0u);

MtObject* cpEmDmgTimer::MyDTI::newInstance() const {
    return new (16u) cpEmDmgTimer;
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

void cpEmDmgTimer::setDownTimer(nEnemy::DMG_TIMER_TYPE type) {
    f32 timer = 0.0f;
    f32 defaultTimer = 0.0f;
    switch (type) {
    case nEnemy::DTT_FROM_BLOW:
        timer = setTimer(type);
        defaultTimer = 60.0f;
        break;
    case nEnemy::DTT_FROM_CRUSH:
        timer = setTimer(type);
        defaultTimer = 150.0f;
        break;
    case nEnemy::DTT_FROM_TAKE_DOWN:
        timer = setTimer(type);
        defaultTimer = 240.0f;
        if (mCurrentType == nEnemy::DTT_FROM_SWAYED) {
            timer += mSwayTimer;
        }
        break;
    default:
        break;
    }
    if (mSwayTimer <= 0.0f || mCurrentType != type) {
        mDownTimer = timer == 0.0f ? defaultTimer : timer;
        mCurrentType = type;
    }
}

void cpEmDmgTimer::setDownTimerEx(nEnemy::DMG_TIMER_TYPE type, f32 addTime) {
    setDownTimer(type);
    mDownTimer = mDownTimer + addTime;
}

void cpEmDmgTimer::setSwayTimer(nEnemy::DMG_TIMER_TYPE type) {
    f32 timer = 0.0f;
    f32 defaultTimer = 0.0f;
    switch (type) {
    case nEnemy::DTT_FROM_SWAYED:
        timer = setTimer(type);
        defaultTimer = 150.0f;
        break;
    case nEnemy::DTT_FROM_YOROYORO:
        timer = setTimer(type);
        defaultTimer = 150.0f;
        break;
    default:
        break;
    }
    if (mSwayTimer <= 0.0f || mCurrentType != type) {
        mSwayTimer = timer == 0.0f ? defaultTimer : timer;
        mCurrentType = type;
    }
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

const MtDTI& cpEmDmgTimer::getDTI() const {
    return cpEmDmgTimer::DTI;
}

void cpEmDmgTimer::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

