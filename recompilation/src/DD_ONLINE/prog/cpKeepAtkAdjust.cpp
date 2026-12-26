// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpKeepAtkAdjust.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cpComponent.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpKeepAtkAdjust::getDTI() const {
    return cpKeepAtkAdjust::DTI;
}

void* cpKeepAtkAdjust::operator new(size_t sz, u32 align) {
    return cpKeepAtkAdjust::getAllocator()->memAlloc(sz, align, cpKeepAtkAdjust::DTI.getID());
}

cpKeepAtkAdjust::cpKeepAtkAdjust() {
    mNowIndex = 0;
    mNowUniqueId = 0;
    mActive = false;
}

cpKeepAtkAdjust::~cpKeepAtkAdjust() {
}

void cpKeepAtkAdjust::setup() {
    this->cpComponent::setup();
}

void cpKeepAtkAdjust::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

u16 cpKeepAtkAdjust::getCurrentUniqueId() {
    if (mActive) {
        return mNowUniqueId;
    } else {
        return 0;
    }
}

void cpKeepAtkAdjust::setAtkAdjust(f32 atkRate, f32 blowRate, f32 shrinkRate) {
    mActive = true;
    u32 t0 = mNowIndex;
    mKeepAtkAdjust[t0].mType = 0;
    u16 t1 = mNowUniqueId;
    mNowUniqueId = (static_cast<unsigned short>(t1 + 1) == 0) ? static_cast<unsigned short>(t1 + 2) : static_cast<unsigned short>(t1 + 1);
    mKeepAtkAdjust[t0].mUniqueId = mNowUniqueId;
    mKeepAtkAdjust[t0].mAtkRate = atkRate;
    mKeepAtkAdjust[t0].mBlowRate = blowRate;
    mKeepAtkAdjust[t0].mShrinkRate = shrinkRate;
    mNowIndex = ((mNowIndex + 1u) <= 31u) ? (mNowIndex + 1u) : 0u;
}

void cpKeepAtkAdjust::setMgcAdjust(f32 mgcRate) {
    mActive = true;
    u32 t0 = mNowIndex;
    mKeepAtkAdjust[t0].mType = 0;
    u16 t1 = mNowUniqueId;
    mNowUniqueId = (static_cast<unsigned short>(t1 + 1) == 0) ? static_cast<unsigned short>(t1 + 2) : static_cast<unsigned short>(t1 + 1);
    mKeepAtkAdjust[t0].mUniqueId = mNowUniqueId;
    mKeepAtkAdjust[t0].mMgcRate = mgcRate;
    mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
}

void cpKeepAtkAdjust::setMgcBowAdjust(f32 atkRate, f32 healRate, f32 ocdRate) {
    mActive = true;
    u32 t0 = mNowIndex;
    mKeepAtkAdjust[t0].mType = 0;
    u16 t1 = mNowUniqueId;
    mNowUniqueId = (static_cast<unsigned short>(t1 + 1) == 0) ? static_cast<unsigned short>(t1 + 2) : static_cast<unsigned short>(t1 + 1);
    mKeepAtkAdjust[t0].mUniqueId = mNowUniqueId;
    mKeepAtkAdjust[t0].mMgcBowMAtkRate = atkRate;
    mKeepAtkAdjust[t0].mMgcBowHealRate = healRate;
    mKeepAtkAdjust[t0].mMgcBowOcdRate = ocdRate;
    mNowIndex = ((mNowIndex + 1u) <= 31u) ? (mNowIndex + 1u) : 0u;
}

f32 cpKeepAtkAdjust::getAtkRate(u16 uniqueId) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr && pAdj->mType == 0u) {
        return pAdj->mAtkRate;
    }
    return 0.0f;
}

f32 cpKeepAtkAdjust::getMgcRate(u16 uniqueId) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr && pAdj->mType == 0u) {
        return pAdj->mMgcRate;
    }
    return 0.0f;
}

f32 cpKeepAtkAdjust::getMgcBowAdjust(u16 uniqueId, u32 type) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr) {
        switch (type) {
        case 0u:
            return pAdj->mMgcBowMAtkRate;
        case 1u:
            return pAdj->mMgcBowHealRate;
        case 2u:
            return pAdj->mMgcBowOcdRate;
        }
    }
    return 0.0f;
}

f32 cpKeepAtkAdjust::getBlowRate(u16 uniqueId) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr && pAdj->mType == 0u) {
        return pAdj->mBlowRate;
    }
    return 0.0f;
}

f32 cpKeepAtkAdjust::getShrinkRate(u16 uniqueId) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr && pAdj->mType == 0u) {
        return pAdj->mShrinkRate;
    }
    return 0.0f;
}

void cpKeepAtkAdjust::setOcdAdjust(f32 value, u32 type) {
    mActive = true;
    u32 t0 = mNowIndex;
    mKeepAtkAdjust[t0].mType = type;
    u16 t1 = mNowUniqueId;
    mNowUniqueId = (static_cast<unsigned short>(t1 + 1) == 0) ? static_cast<unsigned short>(t1 + 2) : static_cast<unsigned short>(t1 + 1);
    mKeepAtkAdjust[t0].mUniqueId = mNowUniqueId;
    switch (type - 2u) {
        case 0:
        {
            mKeepAtkAdjust[t0].mPoisonValue = value;
            mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
            break;
        }
        case 1:
        {
            mKeepAtkAdjust[t0].mOilValue = value;
            mNowIndex = ((mNowIndex + 1u) <= 31u) ? (mNowIndex + 1u) : 0u;
            break;
        }
        case 2:
        {
            mKeepAtkAdjust[t0].mSleepValue = value;
            mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
            break;
        }
        case 3:
        {
            mKeepAtkAdjust[t0].mSilentValue = value;
            mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
            break;
        }
        case 4:
        {
            mKeepAtkAdjust[t0].mSlowValue = value;
            mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
            break;
        }
        default:
        {
            mNowIndex = ((t0 + 1u) <= 31u) ? (t0 + 1u) : 0u;
            break;
        }
    }
}

f32 cpKeepAtkAdjust::getOcdValue(u16 uniqueId, u32 type) const {
    const cAtkAdjust* pAdj = this->getAtkAdjust(uniqueId);
    if (pAdj != nullptr && pAdj->mType == type) {
        switch (type) {
        case 2u:
            return pAdj->mPoisonValue;
        case 3u:
            return pAdj->mOilValue;
        case 4u:
            return pAdj->mSleepValue;
        case 5u:
            return pAdj->mSilentValue;
        case 6u:
            return pAdj->mSlowValue;
        }
    }
    return 0.0f;
}

inline cpKeepAtkAdjust::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpKeepAtkAdjust::MyDTI cpKeepAtkAdjust::DTI("cpKeepAtkAdjust", &::cpComponent::DTI, 2656ul, 0u, 0u);

MtObject* cpKeepAtkAdjust::MyDTI::newInstance() const {
    return new (16u) cpKeepAtkAdjust;
}

const MtDTI& cpKeepAtkAdjust::cAtkAdjust::getDTI() const {
    return cpKeepAtkAdjust::cAtkAdjust::DTI;
}

inline cpKeepAtkAdjust::cAtkAdjust::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpKeepAtkAdjust::cAtkAdjust::MyDTI cpKeepAtkAdjust::cAtkAdjust::DTI("cpKeepAtkAdjust::cAtkAdjust", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cpKeepAtkAdjust::cAtkAdjust::MyDTI::newInstance() const {
    return new (16u) cpKeepAtkAdjust::cAtkAdjust;
}

