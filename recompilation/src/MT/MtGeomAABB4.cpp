// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomAABB4.h"
#include "MtAllocator.h"
#include "MtCollisionMath.h"
#include "MtDTI.h"
#include "MtDataReader.h"
#include "MtDataWriter.h"
#include "MtGeometry3D.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtPrimitive3D.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline MtGeomAABB4::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomAABB4::MyDTI MtGeomAABB4::DTI("MtGeomAABB4", &::MtGeometry::DTI, 112ul, 0u, 0u);

MtObject* MtGeomAABB4::MyDTI::newInstance() const {
    return new (16) MtGeomAABB4;
}

void* MtGeomAABB4::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomAABB4::DTI)->memAlloc(sz, align, MtGeomAABB4::DTI.mID);
}

void MtGeomAABB4::createProperty(MtPropertyList& s) {
    this->MtGeometry::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAABB4", &mAABB4, 0u, 0u);
}

void MtGeomAABB4::load(MtDataReader& fin) {
    for (u32 i = 0; i < 4; i++) {
        mAABB4.minpos4.x[i] = fin.readF32();
        mAABB4.minpos4.y[i] = fin.readF32();
        mAABB4.minpos4.z[i] = fin.readF32();
        mAABB4.maxpos4.x[i] = fin.readF32();
        mAABB4.maxpos4.y[i] = fin.readF32();
        mAABB4.maxpos4.z[i] = fin.readF32();
    }
}

void MtGeomAABB4::save(MtDataWriter& fout) {
    for (u32 i = 0; i < 4; i++) {
        fout.writeF32(mAABB4.minpos4.x[i]);
        fout.writeF32(mAABB4.minpos4.y[i]);
        fout.writeF32(mAABB4.minpos4.z[i]);
        fout.writeF32(mAABB4.maxpos4.x[i]);
        fout.writeF32(mAABB4.maxpos4.y[i]);
        fout.writeF32(mAABB4.maxpos4.z[i]);
    }
}

const MtDTI& MtGeomAABB4::getDTI() const {
    return MtGeomAABB4::DTI;
}

void MtGeomAABB4::getBoundingAABB(MtAABB& aabb) const {
    mAABB4.getBoundingAABB(aabb);
}

void MtGeomAABB4::getBoundingSphere(MtSphere& sphere) const {
    mAABB4.getBoundingSphere(sphere);
}

void MtGeomAABB4::copy(const MtGeometry& input) {
    mAABB4.minpos4.x.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.x.v.x;
    mAABB4.minpos4.x.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.x.v.y;
    mAABB4.minpos4.x.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.x.v.z;
    mAABB4.minpos4.x.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.x.v.w;
    mAABB4.minpos4.y.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.y.v.x;
    mAABB4.minpos4.y.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.y.v.y;
    mAABB4.minpos4.y.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.y.v.z;
    mAABB4.minpos4.y.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.y.v.w;
    mAABB4.minpos4.z.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.z.v.x;
    mAABB4.minpos4.z.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.z.v.y;
    mAABB4.minpos4.z.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.z.v.z;
    mAABB4.minpos4.z.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.minpos4.z.v.w;
    mAABB4.maxpos4.x.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.x.v.x;
    mAABB4.maxpos4.x.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.x.v.y;
    mAABB4.maxpos4.x.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.x.v.z;
    mAABB4.maxpos4.x.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.x.v.w;
    mAABB4.maxpos4.y.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.y.v.x;
    mAABB4.maxpos4.y.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.y.v.y;
    mAABB4.maxpos4.y.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.y.v.z;
    mAABB4.maxpos4.y.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.y.v.w;
    mAABB4.maxpos4.z.v.x = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.z.v.x;
    mAABB4.maxpos4.z.v.y = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.z.v.y;
    mAABB4.maxpos4.z.v.z = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.z.v.z;
    mAABB4.maxpos4.z.v.w = static_cast<const MtGeomAABB4&>(input).mAABB4.maxpos4.z.v.w;
}

