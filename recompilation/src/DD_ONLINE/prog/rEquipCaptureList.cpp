// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rEquipCaptureList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nDDOIO.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rEquipCaptureList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEquipCaptureList::MyDTI rEquipCaptureList::DTI("rEquipCaptureList", &::cResource::DTI, 144ul, 0u, 0u);

inline rEquipCaptureList::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEquipCaptureList::cData::MyDTI rEquipCaptureList::cData::DTI("rEquipCaptureList::cData", &::MtObject::DTI, 208ul, 0u, 0u);

MtObject* rEquipCaptureList::MyDTI::newInstance() const {
    return new (16u) rEquipCaptureList;
}

rEquipCaptureList::~rEquipCaptureList() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
}

void rEquipCaptureList::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&mArray), 0u, 0u);
}

bool rEquipCaptureList::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    if ((&r)->readU32() == 0x4C5145) {
        if ((&r)->readU32() == 6) {
            nDDOIO::readMtArray(r, mArray);
            return true;
        }
    }
    return false;
}

bool rEquipCaptureList::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    (&w)->writeU32(0x4C5145u);
    (&w)->writeU32(6u);
    (&w)->writeU32(mArray.mLength);
    if (mArray.mLength == 0) {
        return true;
    }
    unsigned int i3 = 0;
    do {
        static_cast<cData*>(mArray.getBuffer()[static_cast<int>(i3)])->save(w);
        i3 += 1u;
    } while (i3 < mArray.mLength);
    return true;
}

void rEquipCaptureList::clear() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
}

MtObject* rEquipCaptureList::cData::MyDTI::newInstance() const {
    return new (16u) rEquipCaptureList::cData;
}

rEquipCaptureList::cData::~cData() {
}

void rEquipCaptureList::cData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mItemId", &mItemId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mModelNo", &mModelNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNo", &mPartsNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorNo", &mColorNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEqpCtgr", &mEqpCtgr, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraPos", &mCameraPos, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraTarget", &mCameraTarget, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraUp", &mCameraUp, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraFov", &mCameraFov, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInfiniteLightDir", &mInfiniteLightDir, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInfiniteLightColor", &mInfiniteLightColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPointLightPos", &mPointLightPos, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPointLightColor", &mPointLightColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHemiSphereLightColor", &mHemiSphereLightColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDrawBlackModel", &mIsDrawBlackModel, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSex", &mSex, 1u, 0u);
}

bool rEquipCaptureList::cData::load(MtDataReader& r) {
    return true;
}

bool rEquipCaptureList::cData::save(MtDataWriter& w) {
    return true;
}

void rEquipCaptureList::cData::copy(rEquipCaptureList::cData* pSrc, bool isXml) {
    if (pSrc != nullptr) {
        mItemId = pSrc->mItemId;
        mName = pSrc->mName;
        mModelNo = pSrc->mModelNo;
        mPartsNo = pSrc->mPartsNo;
        mColorNo = pSrc->mColorNo;
        mEqpCtgr = pSrc->mEqpCtgr;
        mCameraPos = pSrc->mCameraPos;
        mCameraTarget = pSrc->mCameraTarget;
        mCameraUp = pSrc->mCameraUp;
        mCameraFov = pSrc->mCameraFov;
        mInfiniteLightDir = pSrc->mInfiniteLightDir;
        mInfiniteLightColor = pSrc->mInfiniteLightColor;
        mPointLightPos = pSrc->mPointLightPos;
        mPointLightColor = pSrc->mPointLightColor;
        mHemiSphereLightColor = pSrc->mHemiSphereLightColor;
    }
}

const MtDTI& rEquipCaptureList::getDTI() const {
    return rEquipCaptureList::DTI;
}

MT_CTSTR rEquipCaptureList::getExt() const {
    return "ecl";
}

MT_CTSTR rEquipCaptureList::getName() const {
    return "rEquipCaptureList";
}

const MtDTI& rEquipCaptureList::cData::getDTI() const {
    return rEquipCaptureList::cData::DTI;
}

template MtTypedArray<rEquipCaptureList::cData>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<rEquipCaptureList::cData>&);

