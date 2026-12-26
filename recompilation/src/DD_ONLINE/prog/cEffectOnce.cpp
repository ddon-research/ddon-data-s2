// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cEffectOnce.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uEffectExt.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cOnceRequestEffectType::getDTI() const {
    return cOnceRequestEffectType::DTI;
}

cOnceRequestEffectType::~cOnceRequestEffectType() {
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

void cOnceRequestEffectType::release(u32 Idx) {
    mORETD.erase(Idx);
}

__attribute__((weak)) void cOnceRequestEffectType::update() {
    DDON_STUB("cOnceRequestEffectType::update")
    /* stub */
}

MtObject* cOnceRequestEffectType::MyDTI::newInstance() const {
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

MtObject* cOnceRequestEffectTypeData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cOnceRequestEffectTypeData::DTI)->memAlloc(sizeof(cOnceRequestEffectTypeData), 16u, cOnceRequestEffectTypeData::DTI.getID())) cOnceRequestEffectTypeData;
}

const MtDTI& cOnceRequestEffectTypeSuperErosionCam::getDTI() const {
    return cOnceRequestEffectTypeSuperErosionCam::DTI;
}

__attribute__((weak)) void cOnceRequestEffectTypeSuperErosionCam::update() {
    DDON_STUB("cOnceRequestEffectTypeSuperErosionCam::update")
    /* stub */
}

void cOnceRequestEffectTypeSuperErosionCam::addData(uEffectExt* pEffect, uEnemy* pEnemy) {
    cOnceRequestEffectTypeSuperErosionCamData* pAddData = new (16u) cOnceRequestEffectTypeSuperErosionCamData();
    if (pAddData != nullptr) {
        pAddData->setEffect(pEffect);
        pAddData->setEnemy(pEnemy);
        addData(pAddData);
    }
}

void cOnceRequestEffectTypeSuperErosionCam::relData(uEffectExt* pEffect, uEnemy* pEnemy) {
    for (u32 DataIdx = 0; DataIdx < getDataNum(); DataIdx++) {
        if (getData(DataIdx)->mpEffect == pEffect && getData(DataIdx)->mpEnemy == pEnemy) {
            release(DataIdx);
            DataIdx--;
        }
    }
}

bool cOnceRequestEffectTypeSuperErosionCam::isDraw(uEffectExt* pEffect) {
    if (getDataNum() != 0) {
        u32 DataIdx = 0;
        do {
            cOnceRequestEffectTypeSuperErosionCamData* pData = static_cast<cOnceRequestEffectTypeSuperErosionCamData*>(mORETD.mpArray[DataIdx]);
            if (pEffect == pData->mpEffect) {
                return pData->getIsDraw();
            }
            DataIdx += 1u;
        } while (DataIdx < getDataNum());
    }
    return false;
}

MtObject* cOnceRequestEffectTypeSuperErosionCam::MyDTI::newInstance() const {
    return new (16u) cOnceRequestEffectTypeSuperErosionCam;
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

MtObject* cOnceRequestEffectTypeSuperErosionCamData::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cOnceRequestEffectTypeSuperErosionCamData::DTI)->memAlloc(sizeof(cOnceRequestEffectTypeSuperErosionCamData), 16u, cOnceRequestEffectTypeSuperErosionCamData::DTI.getID())) cOnceRequestEffectTypeSuperErosionCamData;
}

inline cOnceRequestEffectTypeData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeData::MyDTI cOnceRequestEffectTypeData::DTI("cOnceRequestEffectTypeData", &::MtObject::DTI, 24ul, 0u, 0u);

inline cOnceRequestEffectTypeSuperErosionCamData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeSuperErosionCamData::MyDTI cOnceRequestEffectTypeSuperErosionCamData::DTI("cOnceRequestEffectTypeSuperErosionCamData", &::cOnceRequestEffectTypeData::DTI, 32ul, 0u, 0u);

inline cOnceRequestEffectType::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectType::MyDTI cOnceRequestEffectType::DTI("cOnceRequestEffectType", &::MtObject::DTI, 40ul, 0u, 0u);

inline cOnceRequestEffectTypeSuperErosionCam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOnceRequestEffectTypeSuperErosionCam::MyDTI cOnceRequestEffectTypeSuperErosionCam::DTI("cOnceRequestEffectTypeSuperErosionCam", &::cOnceRequestEffectType::DTI, 40ul, 0u, 0u);

template MtTypedArray<cOnceRequestEffectTypeData>::~MtTypedArray();

