// Reconstructed from the game's DWARF debug information.
#include <new>
#include "MtGeomPlane.h"
#include "MtAllocator.h"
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

const MtDTI& MtGeomPlane::getDTI() const {
    return MtGeomPlane::DTI;
}

void* MtGeomPlane::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtGeomPlane::DTI)->memAlloc(sz, align, MtGeomPlane::DTI.mID);
}

void MtGeomPlane::load(MtDataReader& fin) {
    mPlane.normal.x = fin.readF32();
    mPlane.normal.y = fin.readF32();
    mPlane.normal.z = fin.readF32();
    mPlane.dist = fin.readF32();
}

void MtGeomPlane::save(MtDataWriter& fout) {
    fout.writeF32(mPlane.normal.x);
    fout.writeF32(mPlane.normal.y);
    fout.writeF32(mPlane.normal.z);
    fout.writeF32(mPlane.dist);
}

void MtGeomPlane::createProperty(MtPropertyList& s) {
    this->MtGeometry::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPlane", &mPlane, 0u, 0u);
}

void MtGeomPlane::copy(const MtGeometry& input) {
    mPlane = static_cast<const MtGeomPlane&>(input).mPlane;
}

inline MtGeomPlane::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomPlane::MyDTI MtGeomPlane::DTI("MtGeomPlane", &::MtGeometry::DTI, 32ul, 0u, 0u);

MtObject* MtGeomPlane::MyDTI::newInstance() const {
    return new (16) MtGeomPlane;
}

const MtDTI& MtGeomPlaneXZ::getDTI() const {
    return MtGeomPlaneXZ::DTI;
}

void MtGeomPlaneXZ::load(MtDataReader& fin) {
    mPlaneXZ.dist = fin.readF32();
}

void MtGeomPlaneXZ::save(MtDataWriter& fout) {
    fout.writeF32(mPlaneXZ.dist);
}

void MtGeomPlaneXZ::createProperty(MtPropertyList& s) {
    this->MtGeometry::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPlaneXZ", &mPlaneXZ, 0u, 0u);
}

void MtGeomPlaneXZ::copy(const MtGeometry& input) {
    mPlaneXZ.dist = static_cast<const MtGeomPlaneXZ&>(input).mPlaneXZ.dist;
}

inline MtGeomPlaneXZ::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtGeomPlaneXZ::MyDTI MtGeomPlaneXZ::DTI("MtGeomPlaneXZ", &::MtGeometry::DTI, 16ul, 0u, 0u);

MtObject* MtGeomPlaneXZ::MyDTI::newInstance() const {
    return new (16) MtGeomPlaneXZ;
}

inline void* MtGeomPlaneXZ::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtGeomPlaneXZ::DTI)->memAlloc(sz, align, ::MtGeomPlaneXZ::DTI.::MtDTI::getID());
}

