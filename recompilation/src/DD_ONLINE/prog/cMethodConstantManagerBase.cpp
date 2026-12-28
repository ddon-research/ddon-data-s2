// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cMethodConstantManagerBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cMethodConstantTimeName::cMethodConstantBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMethodConstantTimeName::cMethodConstantBase::MyDTI cMethodConstantTimeName::cMethodConstantBase::DTI("cMethodConstantBase", &::MtObject::DTI, 160ul, 0u, 0u);

inline cMethodConstantTimeName::cMethodConstantManagerBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cMethodConstantTimeName::cMethodConstantManagerBase::MyDTI cMethodConstantTimeName::cMethodConstantManagerBase::DTI("cMethodConstantManagerBase", &::MtObject::DTI, 5152ul, 0u, 0u);

__attribute__((weak)) MtObject* cMethodConstantTimeName::cMethodConstantBase::MyDTI::newInstance() const {
    DDON_STUB("cMethodConstantTimeName::cMethodConstantBase::MyDTI::newInstance")
    return nullptr;
}

__attribute__((weak)) MtObject* cMethodConstantTimeName::cMethodConstantManagerBase::MyDTI::newInstance() const {
    DDON_STUB("cMethodConstantTimeName::cMethodConstantManagerBase::MyDTI::newInstance")
    return nullptr;
}

__attribute__((noinline)) cMethodConstantTimeName::cMethodConstantBase::cMethodConstantBase() {
    init();
}

bool cMethodConstantTimeName::cMethodConstantBase::checkTimer() {
    if (0.0f >= (mTimerMax - mTimer)) {
        mTimer = mTimer - mTimerMax;
        return true;
    } else {
        return false;
    }
}

bool cMethodConstantTimeName::cMethodConstantBase::update(MtObject* pObject) {
    if (!mUse) {
        return false;
    }
    if (mRepCount > mRepCountMax) {
        mUse = false;
        return false;
    }
    if (mpCallbackUnUse != nullptr) {
        if (!(pObject->*mpCallbackUnUse)(mIndex)) {
            mUse = false;
            return false;
        }
    }
    if (!mFirstMethoRun) {
        if (mpCallbackCheck == nullptr && mpCallbackCheckParam == nullptr) {
            return false;
        }
        if (mpCallbackCheckParam != nullptr) {
            if (!(pObject->*mpCallbackCheckParam)(mIndex)) {
                return false;
            }
        } else if (mpCallbackCheck != nullptr) {
            if (!(this->*mpCallbackCheck)()) {
                return false;
            }
        }
    }
    if (mpCallbackRepeat == nullptr && mpCallbackRepeatParam == nullptr && mpCallbackRepeatParamStatus == nullptr) {
        return false;
    }
    if (mpCallbackRepeat != nullptr) {
        if ((pObject->*mpCallbackRepeat)(mRepCount)) {
            mFirstMethoRun = false;
            mRepCount++;
            if (mRepCount >= mRepCountMax) {
                mUse = false;
            }
            return true;
        }
    } else if (mpCallbackRepeatParam != nullptr) {
        if ((pObject->*mpCallbackRepeatParam)(mRepCount, mParamVec)) {
            mFirstMethoRun = false;
            mRepCount++;
            if (mRepCount >= mRepCountMax) {
                mUse = false;
            }
            return true;
        }
    } else if (mpCallbackRepeatParamStatus != nullptr) {
        if ((pObject->*mpCallbackRepeatParamStatus)(mRepCount, mIndex)) {
            mFirstMethoRun = false;
            mRepCount++;
            if (mRepCount >= mRepCountMax) {
                mUse = false;
            }
            return true;
        }
    } else {
        return false;
    }
    mUse = false;
    return false;
}

void cMethodConstantTimeName::cMethodConstantManagerBase::after() {
    u32 v0_0 = mSyncCheck;
    for (u32 i = 0;;) {
        mMethodRepeat[i].mSyncCheck = v0_0 | mMethodRepeat[i].mSyncCheck;
        if (mMethodRepeat[i].mKeepSync != 0) {
            if (mMethodRepeat[i].mKeepSync == mMethodRepeat[i].mSyncCheck) {
                mMethodRepeat[i].mUse = false;
            }
        }
        mMethodRepeat[i].mSyncCheck = 0;
        if (i != 31) {
            i = i + 1u;
        } else {
            break;
        }
    }
}

void cMethodConstantTimeName::cMethodConstantManagerBase::update(MtObject* pObject) {
    for (u32 i = 0; i < 32; i++) {
        mMethodRepeat[i].update(pObject);
    }
}

cMethodConstantTimeName::cMethodConstantBase* cMethodConstantTimeName::cMethodConstantManagerBase::setRepeatMethd(u32 index, cMethodConstantTimeName::cMethodConstantBase::REPEAT_CALLBACK_PARAM_STATUS repMethodRunParam, u32 repCount, f32 repTimer, bool fastmethdRun, u32 syncKeep) {
    for (u32 i = 0; i < METHODREPEAT_MAX; i++) {
        if (!mMethodRepeat[i].isUse()) {
            mMethodRepeat[i].init();
            mMethodRepeat[i].setRepeatMethd(index, repMethodRunParam, repCount, repTimer, fastmethdRun, syncKeep);
            return &mMethodRepeat[i];
        }
    }
    return nullptr;
}

const MtDTI& cMethodConstantTimeName::cMethodConstantBase::getDTI() const {
    return cMethodConstantTimeName::cMethodConstantBase::DTI;
}

const MtDTI& cMethodConstantTimeName::cMethodConstantManagerBase::getDTI() const {
    return cMethodConstantTimeName::cMethodConstantManagerBase::DTI;
}

cMethodConstantTimeName::cMethodConstantManagerBase::cMethodConstantManagerBase() {
    mSyncCheck = 0;
}

