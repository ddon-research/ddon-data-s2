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

MtObject* rCollisionObj::cPartsData::MyDTI::newInstance() const {
    return new (16u) rCollisionObj::cPartsData;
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

bool rCollisionObj::cPartsData::load(MtDataReader& fin) {
    clear();
    u32 ConvexNum;
    fin.read(&ConvexNum, sizeof(ConvexNum));
    fin.read(&mConnectPartsID, sizeof(mConnectPartsID));
    fin.read(&mAABB, sizeof(mAABB));
    mpMaterialID = static_cast<u32*>(memAlloc(sizeof(u32) * ConvexNum));
    fin.read(mpMaterialID, sizeof(u32) * ConvexNum);
    for (u32 i = 0; i < ConvexNum; i++) {
        u32 GeomType = fin.readU32();
        MtGeomConvex* pConvex = nullptr;
        switch (GeomType) {
        case MtGeometry::TYPE_SPHERE:
            pConvex = new (16u) MtGeomSphere;
            break;
        case MtGeometry::TYPE_CAPSULE:
            pConvex = new (16u) MtGeomCapsule;
            break;
        case MtGeometry::TYPE_AABB:
            pConvex = new (16u) MtGeomAABB;
            break;
        case MtGeometry::TYPE_OBB:
            pConvex = new (16u) MtGeomOBB;
            break;
        case MtGeometry::TYPE_TRIANGLE:
            pConvex = new (16u) MtGeomTriangle;
            break;
        }
        pConvex->load(fin);
        mConvexArray.add(pConvex);
    }
    return true;
}

MtObject* rCollisionObj::MyDTI::newInstance() const {
    return new (16u) rCollisionObj;
}

rCollisionObj::~rCollisionObj() {
    if (mpPartsData != nullptr) {
        delete[] mpPartsData;
        mpPartsData = nullptr;
    }
    if (mpMaterial != nullptr) {
        memFree(mpMaterial);
        mpMaterial = nullptr;
    }
}

void rCollisionObj::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mMagic", &mMagic, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVersion", &mVersion, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPartsNum", &mPartsNum, 0u, 0u);
    this->cResource::createProperty(s);
}

bool rCollisionObj::load(MtStream& in) {
    MtDataReader fin(in, 4096u);
    return loadCore(fin);
}

bool rCollisionObj::loadCore(MtDataReader& fin) {
    fin.read(&mMagic, sizeof(mMagic));
    fin.read(&mVersion, sizeof(mVersion));
    if (mVersion != 0x77b15dd8) {
        return false;
    }
    fin.read(&mMaterialNum, sizeof(mMaterialNum));
    fin.read(&mPartsNum, sizeof(mPartsNum));
    mpMaterial = static_cast<rCollision::MaterialInfo*>(memAlloc(sizeof(rCollision::MaterialInfo) * mMaterialNum));
    fin.read(mpMaterial, sizeof(rCollision::MaterialInfo) * mMaterialNum);
    mpPartsData = new (16u) cPartsData[mPartsNum];
    for (u32 i = 0; i < mPartsNum; i++) {
        mpPartsData[i].load(fin);
    }
    return true;
}

bool rCollisionObj::save(MtStream& out) {
    MtDataWriter fout(out, 4096u, 4096u);
    return saveCore(fout);
}

bool rCollisionObj::saveCore(MtDataWriter& fout) {
    fout.write(&mMagic, sizeof(mMagic));
    fout.write(&mVersion, sizeof(mVersion));
    if (mVersion != 0x77b15dd8) {
        return false;
    }
    fout.write(&mMaterialNum, sizeof(mMaterialNum));
    fout.write(&mPartsNum, sizeof(mPartsNum));
    fout.write(mpMaterial, sizeof(rCollision::MaterialInfo) * mMaterialNum);
    for (u32 i = 0; i < mPartsNum; i++) {
        mpPartsData[i].save(fout);
    }
    return true;
}

const MtDTI& rCollisionObj::cPartsData::getDTI() const {
    return rCollisionObj::cPartsData::DTI;
}

const MtDTI& rCollisionObj::getDTI() const {
    return rCollisionObj::DTI;
}

MT_CTSTR rCollisionObj::getExt() const {
    return "obc";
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

inline void rCollisionObj::cPartsData::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::rCollisionObj::cPartsData::DTI)->memFree(p_addr);
}

inline void* rCollisionObj::cPartsData::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rCollisionObj::cPartsData::DTI)->memAlloc(sz, align, ::rCollisionObj::cPartsData::DTI.getID());
}

inline void* rCollisionObj::cPartsData::operator new[](size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rCollisionObj::cPartsData::DTI)->memAlloc(sz, align, ::rCollisionObj::cPartsData::DTI.getID());
}

inline bool rCollisionObj::cPartsData::save(MtDataWriter& fout) {
    const u32 ConvexNum = getConvexNum();
    fout.write(&ConvexNum, sizeof(ConvexNum));
    fout.write(&mConnectPartsID, sizeof(mConnectPartsID));
    fout.write(&mAABB, sizeof(mAABB));
    fout.write(mpMaterialID, sizeof(u32) * ConvexNum);
    for (u32 i = 0; i < ConvexNum; i++) {
        MtGeomConvex& convex = getConvex(i);
        const u32 type = convex.getType();
        fout.write(&type, sizeof(type));
        convex.save(fout);
    }
    return true;
}

