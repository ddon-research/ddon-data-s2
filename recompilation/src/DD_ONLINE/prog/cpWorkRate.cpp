// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cpWorkRate.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sUnit.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpWorkRate::getDTI() const {
    return cpWorkRate::DTI;
}

void* cpWorkRate::operator new(size_t sz, u32 align) {
    return cpWorkRate::getAllocator()->memAlloc(sz, align, cpWorkRate::DTI.getID());
}

cpWorkRate::cpWorkRate() {
    mTypeBit = 1;
    mpModel = nullptr;
    mRate = 1.0f;
    mSpeed[0] = 1.0f;
    mSpeed[1] = 1.0f;
    mSpeed[2] = 1.0f;
    mSpeed[3] = 1.0f;
    mSpeed[4] = 1.0f;
    mSpeed[5] = 1.0f;
    mSpeed[6] = 1.0f;
    mSpeed[7] = 1.0f;
    mSpeed[8] = 1.0f;
    mSpeed[9] = 1.0f;
    mSpeed[10] = 1.0f;
}

cpWorkRate::~cpWorkRate() {
}

void cpWorkRate::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}

void cpWorkRate::setup() {
    this->cpComponent::setup();
}

void cpWorkRate::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpWorkRate::createProperty(MtPropertyList& s) {
    this->cpComponent::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "HitStop", &mSpeed[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Slow", &mSpeed[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "RATE2", &mSpeed[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "RATE3", &mSpeed[3], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ASSASSIN_FINISH", &mSpeed[4], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "状態異常の「遅延」による変化", &mSpeed[5], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "状態異常の停止系(黄金化,石化,凍結)による変化", &mSpeed[6], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "敵用。状態変化による効果", &mSpeed[7], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "STAMINA切れガードブレイク", &mSpeed[8], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "状態異常の「浸食」による変化", &mSpeed[9], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "状態異常の怒りのけぞりによる効果", &mSpeed[10], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRate", &mRate, 0u, 0u);
}

void cpWorkRate::update() {
    f32 t0 = mpModel->getDeltaTime();
    f32 t1 = sWorkRate::getInstance()->calcRaw(mTypeBit);
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        mRate = !((mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t0 * t1)))))))))))) > 2.0f) ? (mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t0 * t1)))))))))))) : 2.0f;
    } else {
        mRate = mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t0 * t1)))))))))));
    }
    mpModel->mDeltaTime = mRate;
}

void cpWorkRate::reUpdateRate() {
    f32 t0 = sMain::getInstance()->mDeltaTime;
    f32 t1 = sUnit::getInstance()->mMoveLine[mpModel->mMoveLine].mDeltaTime;
    f32 t2 = sWorkRate::getInstance()->calcRaw(mTypeBit);
    if (static_cast<sCameraExt*>(sCamera::getInstance())->isPhotoMode()) {
        mRate = !((mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t2 * (t0 * t1))))))))))))) > 2.0f) ? (mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t2 * (t0 * t1))))))))))))) : 2.0f;
    } else {
        mRate = mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[1] * (mSpeed[0] * (t2 * (t0 * t1))))))))))));
    }
    mpModel->mDeltaTime = mRate;
}

void cpWorkRate::setSpeed(f32 spd, cpWorkRate::RATE_INDEX Idx) {
    mSpeed[Idx] = spd;
}

void cpWorkRate::setTypeBit(u32 typeBit) {
    mTypeBit = typeBit;
}

u32 cpWorkRate::getTypeBit() const {
    return mTypeBit;
}

f32 cpWorkRate::getCollisionCacheRate() const {
    return mSpeed[0] * mSpeed[5];
}

f32 cpWorkRate::getSpeedAll() const {
    return mSpeed[10] * (mSpeed[9] * (mSpeed[8] * (mSpeed[7] * (mSpeed[6] * (mSpeed[5] * (mSpeed[4] * (mSpeed[3] * (mSpeed[2] * (mSpeed[0] * mSpeed[1])))))))));
}

f32 cpWorkRate::getSpeed(cpWorkRate::RATE_INDEX Idx) const {
    return mSpeed[Idx];
}

inline cpWorkRate::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpWorkRate::MyDTI cpWorkRate::DTI("cpWorkRate", &::cpComponent::DTI, 144ul, 0u, 0u);

MtObject* cpWorkRate::MyDTI::newInstance() const {
    return new (16u) cpWorkRate;
}

