// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rCollisionObj.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rCollision.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rCollisionObj::getDTI() const {
    return rCollisionObj::DTI;
}

__attribute__((noinline)) rCollisionObj::~rCollisionObj() {
    DDON_STUB("rCollisionObj::~rCollisionObj")
    /* stub */
}

void rCollisionObj::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMagic", &mMagic, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNum", &mPartsNum, 0u, 0u);
    this->cResource::createProperty(s);
}

MT_CTSTR rCollisionObj::getExt() const {
    return "obc";
}

bool rCollisionObj::load(MtStream& in) {
    MtDataReader fin(in, 4096u);
    return loadCore(fin);
}

__attribute__((weak)) bool rCollisionObj::loadCore(MtDataReader& fin) {
    DDON_STUB("rCollisionObj::loadCore")
    return {};
}

bool rCollisionObj::save(MtStream& out) {
    MtDataWriter fout(out, 4096u, 4096u);
    return saveCore(fout);
}

__attribute__((weak)) bool rCollisionObj::saveCore(MtDataWriter& fout) {
    DDON_STUB("rCollisionObj::saveCore")
    return {};
}

MtObject* rCollisionObj::MyDTI::newInstance() const {
    return new (16u) rCollisionObj;
}

const MtDTI& rCollisionObj::cPartsData::getDTI() const {
    return rCollisionObj::cPartsData::DTI;
}

rCollisionObj::cPartsData::~cPartsData() {
    clear();
}

void rCollisionObj::cPartsData::clear() {
    if (mConvexArray.mLength != 0) {
        u32 v0_0 = mConvexArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mConvexArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mConvexArray.mpArray[i0_3];
                v1_0 = mConvexArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mConvexArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mConvexArray.mpArray));
    }
    mConvexArray.mpArray = nullptr;
    mConvexArray.mBufsiz = 0;
    mConvexArray.mLength = 0;
    u32* t0 = mpMaterialID;
    if (t0 != nullptr) {
        MtMemoryAllocator::getAllocator(rCollisionObj::cPartsData::DTI)->memFree(static_cast<void*>(t0));
        mpMaterialID = nullptr;
    }
    MtAABB* t1 = mpConvexAABB;
    if (t1 != nullptr) {
        MtMemoryAllocator::getAllocator(rCollisionObj::cPartsData::DTI)->memFree(static_cast<void*>(t1));
        mpConvexAABB = nullptr;
    }
    MtVector3* t2 = mpConvexGCenter;
    if (t2 != nullptr) {
        MtMemoryAllocator::getAllocator(rCollisionObj::cPartsData::DTI)->memFree(static_cast<void*>(t2));
        mpConvexGCenter = nullptr;
    }
}

__attribute__((weak)) bool rCollisionObj::cPartsData::load(MtDataReader& fin) {
    DDON_STUB("rCollisionObj::cPartsData::load")
    return {};
}

MtObject* rCollisionObj::cPartsData::MyDTI::newInstance() const {
    return new (16u) rCollisionObj::cPartsData;
}

inline rCollisionObj::cPartsData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCollisionObj::cPartsData::MyDTI rCollisionObj::cPartsData::DTI("rCollisionObj::cPartsData", &::MtObject::DTI, 112ul, 0u, 0u);

inline rCollisionObj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCollisionObj::MyDTI rCollisionObj::DTI("rCollisionObj", &::cResource::DTI, 152ul, 0u, 0u);

inline rCollisionObj::cPartsData::cPartsData() {
    mConvexArray.setAutoDelete(true);
    mpConvexGCenter = nullptr;
    mpConvexAABB = nullptr;
    mpMaterialID = nullptr;
}

inline void* rCollisionObj::cPartsData::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rCollisionObj::cPartsData::DTI)->memAlloc(sz, align, ::rCollisionObj::cPartsData::DTI.getID());
}

