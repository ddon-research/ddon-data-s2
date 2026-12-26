// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cResource.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCollision::cSbcHeightField::getDTI() const {
    return sCollision::cSbcHeightField::DTI;
}

sCollision::cSbcHeightField::cSbcHeightField() {
    mHeightFieldArray.setAutoDelete(true);
}

sCollision::cSbcHeightField::~cSbcHeightField() {
    if (mHeightFieldArray.mLength != 0) {
        u32 v0_0 = mHeightFieldArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mHeightFieldArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mHeightFieldArray.mpArray[i0_3];
                v1_0 = mHeightFieldArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mHeightFieldArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mHeightFieldArray.mpArray));
    }
    mHeightFieldArray.mpArray = nullptr;
    mHeightFieldArray.mBufsiz = 0;
    mHeightFieldArray.mLength = 0;
}

sCollision::cSbcHeightField::cHeightField* sCollision::cSbcHeightField::getArrayElementByHandle(sCollision::SBC_HANDLE_HF TargetHandle) {
    return static_cast<cHeightField*>(mHeightFieldArray.mpArray[TargetHandle]);
}

sCollision::cSbcHeightField::cHeightField* sCollision::cSbcHeightField::getArrayElementByIndex(u32 TargetIndex) {
    return static_cast<cHeightField*>(mHeightFieldArray.mpArray[TargetIndex]);
}

u32 sCollision::cSbcHeightField::getArrayLength() const {
    return mHeightFieldArray.mLength;
}

void sCollision::cSbcHeightField::clear() {
    if (mHeightFieldArray.mLength != 0) {
        u32 v0_0 = mHeightFieldArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mHeightFieldArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mHeightFieldArray.mpArray[i0_3];
                v1_0 = mHeightFieldArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mHeightFieldArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mHeightFieldArray.mpArray));
    }
    mHeightFieldArray.mpArray = nullptr;
    mHeightFieldArray.mBufsiz = 0;
    mHeightFieldArray.mLength = 0;
}

MtObject* sCollision::cSbcHeightField::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcHeightField;
}

const MtDTI& sCollision::cSbcHeightField::cHeightField::getDTI() const {
    return sCollision::cSbcHeightField::cHeightField::DTI;
}

sCollision::cSbcHeightField::cHeightField::~cHeightField() {
    if (mpHeightField == nullptr) {
        return;
    }
    mpHeightField->release();
    mpHeightField = nullptr;
}

rCollisionHeightField* sCollision::cSbcHeightField::cHeightField::getHeightFieldResource() {
    return mpHeightField;
}

nCollision::cScrCommonFilter& sCollision::cSbcHeightField::cHeightField::getScrFilter() {
    return mScrFilter;
}

MtObject* sCollision::cSbcHeightField::cHeightField::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcHeightField::cHeightField;
}

inline sCollision::cSbcHeightField::cHeightField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcHeightField::cHeightField::MyDTI sCollision::cSbcHeightField::cHeightField::DTI("sCollision::cSbcHeightField::cHeightField", &::MtObject::DTI, 48ul, 0u, 0u);

inline sCollision::cSbcHeightField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcHeightField::MyDTI sCollision::cSbcHeightField::DTI("sCollision::cSbcHeightField", &::MtObject::DTI, 40ul, 0u, 0u);

