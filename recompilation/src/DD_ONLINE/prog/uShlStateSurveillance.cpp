// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uShlStateSurveillance.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uShlBase.h"
#include "uShlStick.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cShlParamStateSurveillance::getDTI() const {
    return cShlParamStateSurveillance::DTI;
}

MtDTI& cShlParamStateSurveillance::getShlDTI() const {
    return uShlStateSurveillance::DTI;
}

cShlParamStateSurveillance::~cShlParamStateSurveillance() {
    for (u32 i = 0; i < mArrayInfo.mLength; i++) {
        delete mArrayInfo.mpArray[i];
    }
    if (mArrayInfo.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mArrayInfo.mpArray));
    }
    mArrayInfo.mpArray = nullptr;
    mArrayInfo.mBufsiz = 0;
    mArrayInfo.mLength = 0;
}

void cShlParamStateSurveillance::createProperty(MtPropertyList& s) {
    this->cShlParamStick::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mArrayInfo", static_cast<MtObject*>(&mArrayInfo), 0u, 0u);
}

void cShlParamStateSurveillance::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    stickOption = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pParamBase) + 352);
    if (mArrayInfo.mLength != 0) {
        u32 v0_0 = mArrayInfo.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArrayInfo.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArrayInfo.mpArray[i0_3];
                v1_0 = mArrayInfo.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArrayInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArrayInfo.mpArray));
    }
    mArrayInfo.mpArray = nullptr;
    mArrayInfo.mBufsiz = 0;
    mArrayInfo.mLength = 0;
    addShlList(static_cast<const cShlParamStateSurveillance*>(pParamBase));
}

void cShlParamStateSurveillance::addShlList(const cShlParamStateSurveillance* pParam) {
    for (u32 i = 0; i < pParam->mArrayInfo.length(); i++) {
        uShlStateSurveillance::cStateSurveillanceInfo* pDest = new (16) uShlStateSurveillance::cStateSurveillanceInfo;
        uShlStateSurveillance::cStateSurveillanceInfo* pSrc = pParam->mArrayInfo[i];
        *pDest = *pSrc;
        mArrayInfo.add(pDest);
    }
}

MtObject* cShlParamStateSurveillance::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(cShlParamStateSurveillance::DTI)->memAlloc(sizeof(cShlParamStateSurveillance), 16u, cShlParamStateSurveillance::DTI.getID())) cShlParamStateSurveillance;
}

const MtDTI& uShlStateSurveillance::getDTI() const {
    return uShlStateSurveillance::DTI;
}

uShlStateSurveillance::~uShlStateSurveillance() {
    if (mCheckArray.mLength != 0) {
        u32 v0_0 = mCheckArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCheckArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCheckArray.mpArray[i0_3];
                v1_0 = mCheckArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCheckArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCheckArray.mpArray));
    }
    mCheckArray.mpArray = nullptr;
    mCheckArray.mBufsiz = 0;
    mCheckArray.mLength = 0;
}

void uShlStateSurveillance::setup() {
    uShlBase::setup();
    const cShlParamStateSurveillance* pParam = getShlParam();
    for (u32 i = 0; i < pParam->mArrayInfo.length(); i++) {
        cStateSurveillanceInfo* pBase = pParam->mArrayInfo.at(i);
        if (pBase != nullptr) {
            cStateSurveillanceInfo* pInfo = new (16u) cStateSurveillanceInfo;
            if (pInfo != nullptr) {
                pInfo->copyData(*pBase);
                mCheckArray.add(pInfo);
            }
        }
    }
}

__attribute__((weak)) void uShlStateSurveillance::updateSub() {
    DDON_STUB("uShlStateSurveillance::updateSub")
    /* stub */
}

MtObject* uShlStateSurveillance::MyDTI::newInstance() const {
    return new (16u) uShlStateSurveillance;
}

const MtDTI& uShlStateSurveillance::cStateSurveillanceInfo::getDTI() const {
    return uShlStateSurveillance::cStateSurveillanceInfo::DTI;
}

void uShlStateSurveillance::cStateSurveillanceInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCheckType", &mCheckType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckObjStatus", &mCheckObjStatus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResultCallSeNo", &mResultCallSeNo, 0u, 0u);
}

MtObject* uShlStateSurveillance::cStateSurveillanceInfo::MyDTI::newInstance() const {
    return new (16u) uShlStateSurveillance::cStateSurveillanceInfo;
}

inline uShlStateSurveillance::cStateSurveillanceInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlStateSurveillance::cStateSurveillanceInfo::MyDTI uShlStateSurveillance::cStateSurveillanceInfo::DTI("uShlStateSurveillance::cStateSurveillanceInfo", &::MtObject::DTI, 32ul, 0u, 0u);

inline uShlStateSurveillance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlStateSurveillance::MyDTI uShlStateSurveillance::DTI("uShlStateSurveillance", &::uShlStick::DTI, 10976ul, 0u, 0u);

inline cShlParamStateSurveillance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamStateSurveillance::MyDTI cShlParamStateSurveillance::DTI("cShlParamStateSurveillance", &::cShlParamStick::DTI, 400ul, 0u, 0u);

template MtTypedArray<uShlStateSurveillance::cStateSurveillanceInfo>::~MtTypedArray();

