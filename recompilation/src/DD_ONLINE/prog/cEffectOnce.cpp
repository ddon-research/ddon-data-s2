// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cEffectOnce.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOnceRequestEffectType::getDTI() const {
    return cOnceRequestEffectType::DTI;
}

cOnceRequestEffectType::~cOnceRequestEffectType() {
    // Approximate from the ELF
    if (mORETD.mLength != 0) {
        u32 v0_0 = mORETD.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mORETD.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mORETD.mpArray[i0_3];
                v1_0 = mORETD.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mORETD.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mORETD.mpArray));
    }
    mORETD.mpArray = nullptr;
    mORETD.mBufsiz = 0;
    mORETD.mLength = 0;
}

void cOnceRequestEffectType::init() {
    // Approximate from the ELF
    if (mORETD.mLength != 0) {
        u32 v0_0 = mORETD.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mORETD.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mORETD.mpArray[i0_3];
                v1_0 = mORETD.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mORETD.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mORETD.mpArray));
    }
    mORETD.mpArray = nullptr;
    mORETD.mBufsiz = 0;
    mORETD.mLength = 0;
}

void cOnceRequestEffectType::release() {
    // Approximate from the ELF
    if (mORETD.mLength != 0) {
        u32 v0_0 = mORETD.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mORETD.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mORETD.mpArray[i0_3];
                v1_0 = mORETD.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mORETD.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mORETD.mpArray));
    }
    mORETD.mpArray = nullptr;
    mORETD.mBufsiz = 0;
    mORETD.mLength = 0;
}

__attribute__((weak)) void cOnceRequestEffectType::release(u32 Idx) {
    DDON_STUB("cOnceRequestEffectType::release")
    /* stub */
}

__attribute__((weak)) void cOnceRequestEffectType::update() {
    DDON_STUB("cOnceRequestEffectType::update")
    /* stub */
}

inline cOnceRequestEffectType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectType::MyDTI cOnceRequestEffectType::DTI("cOnceRequestEffectType", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cOnceRequestEffectType::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cOnceRequestEffectType;
}

const MtDTI& cOnceRequestEffectTypeData::getDTI() const {
    return cOnceRequestEffectTypeData::DTI;
}

void cOnceRequestEffectTypeData::init() {
    mpEffect = nullptr;
    mPriority = 0;
    mIsDraw = true;
}

inline cOnceRequestEffectTypeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeData::MyDTI cOnceRequestEffectTypeData::DTI("cOnceRequestEffectTypeData", &::MtObject::DTI, 24ul, 0u, 0u);

__attribute__((weak)) MtObject* cOnceRequestEffectTypeData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cOnceRequestEffectTypeData::DTI)->memAlloc(sizeof(cOnceRequestEffectTypeData), 16u, cOnceRequestEffectTypeData::DTI.getID())) cOnceRequestEffectTypeData;
}

const MtDTI& cOnceRequestEffectTypeSuperErosionCam::getDTI() const {
    return cOnceRequestEffectTypeSuperErosionCam::DTI;
}

__attribute__((weak)) void cOnceRequestEffectTypeSuperErosionCam::update() {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::update")
    /* stub */
}

__attribute__((weak)) void cOnceRequestEffectTypeSuperErosionCam::addData(uEffectExt* pEffect, uEnemy* pEnemy) {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::addData")
    /* stub */
}

__attribute__((weak)) void cOnceRequestEffectTypeSuperErosionCam::relData(uEffectExt* pEffect, uEnemy* pEnemy) {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::relData")
    /* stub */
}

__attribute__((weak)) bool cOnceRequestEffectTypeSuperErosionCam::isDraw(uEffectExt* pEffect) {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::isDraw")
    return {};
}

inline cOnceRequestEffectTypeSuperErosionCam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeSuperErosionCam::MyDTI cOnceRequestEffectTypeSuperErosionCam::DTI("cOnceRequestEffectTypeSuperErosionCam", &::cOnceRequestEffectType::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* cOnceRequestEffectTypeSuperErosionCam::MyDTI::newInstance() const {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cOnceRequestEffectTypeSuperErosionCamData::getDTI() const {
    return cOnceRequestEffectTypeSuperErosionCamData::DTI;
}

void cOnceRequestEffectTypeSuperErosionCamData::init() {
    mpEffect = nullptr;
    mPriority = 0;
    mIsDraw = true;
    mpEnemy = nullptr;
}

inline cOnceRequestEffectTypeSuperErosionCamData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeSuperErosionCamData::MyDTI cOnceRequestEffectTypeSuperErosionCamData::DTI("cOnceRequestEffectTypeSuperErosionCamData", &::cOnceRequestEffectTypeData::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* cOnceRequestEffectTypeSuperErosionCamData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cOnceRequestEffectTypeSuperErosionCamData::DTI)->memAlloc(sizeof(cOnceRequestEffectTypeSuperErosionCamData), 16u, cOnceRequestEffectTypeSuperErosionCamData::DTI.getID())) cOnceRequestEffectTypeSuperErosionCamData;
}

template MtTypedArray<cOnceRequestEffectTypeData>::~MtTypedArray();

