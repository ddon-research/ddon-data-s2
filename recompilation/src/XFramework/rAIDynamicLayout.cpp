// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rAIDynamicLayout.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rAIDynamicLayout::getDTI() const {
    return rAIDynamicLayout::DTI;
}

rAIDynamicLayout::~rAIDynamicLayout() {
    DDON_STUB("rAIDynamicLayout::~rAIDynamicLayout")
    /* stub */
}

MT_CTSTR rAIDynamicLayout::getExt() const {
    return "dpth";
}

bool rAIDynamicLayout::save(MtStream& out) {
    MtDataWriter w(out, 4096u, 4096u);
    w.MtDataWriter::writeU32(0x485044u);
    w.MtDataWriter::writeU32(1u);
    w.MtDataWriter::writeU32(mNumberOfPath);
    if (mNumberOfPath == 0) {
        return true;
    }
    u32 i = 0;
    do {
        w.MtDataWriter::write(static_cast<const void*>(&mpObjPath[i].mOBB), 80u);
        if (mpObjPath[i].mName.value != nullptr) {
            w.MtDataWriter::writeU32(mpObjPath[i].mName.value->length);
        } else {
            w.MtDataWriter::writeU32(0u);
        }
        w.writeString(mpObjPath[i].mName.ptr());
        i += 1u;
    } while (i < mNumberOfPath);
    return true;
}

__attribute__((weak)) bool rAIDynamicLayout::load(MtStream& in) {
    DDON_STUB("rAIDynamicLayout::load")
    return {};
}

void rAIDynamicLayout::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mNumberOfPath", &mNumberOfPath, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASS, "mpObjPath", reinterpret_cast<MT_MFUNC>(&::rAIDynamicLayout::getObjPath), reinterpret_cast<MT_MFUNC>(&::rAIDynamicLayout::setObjPath), 160u, reinterpret_cast<MT_MFUNC>(&::rAIDynamicLayout::getNumberOfPath), reinterpret_cast<MT_MFUNC>(&::rAIDynamicLayout::setNumberOfPath));
}

static auto ddon_emit_0x01b93410 __attribute__((used)) = &rAIDynamicLayout::getNumberOfPath;

__attribute__((weak)) void rAIDynamicLayout::setNumberOfPath(u32 num) {
    DDON_STUB("rAIDynamicLayout::setNumberOfPath")
    /* stub */
}

void rAIDynamicLayout::setObjPath(rAIDynamicLayout::ObjPath* pObj, u32 index) {
    if (index < mNumberOfPath) {
        mpObjPath[index].mName.format(pObj->mName.ptr(), index, mpObjPath);
        ObjPath* t0 = mpObjPath;
        t0[index].mOBB.extent.x = pObj->mOBB.extent.x;
        t0[index].mOBB.extent.y = pObj->mOBB.extent.y;
        t0[index].mOBB.extent.z = pObj->mOBB.extent.z;
        t0[index].mOBB.extent.pad_ = 0.0f;
        t0[index].mOBB.coord.m[0].x = pObj->mOBB.coord.m[0].x;
        t0[index].mOBB.coord.m[0].y = pObj->mOBB.coord.m[0].y;
        t0[index].mOBB.coord.m[0].z = pObj->mOBB.coord.m[0].z;
        t0[index].mOBB.coord.m[0].w = pObj->mOBB.coord.m[0].w;
        t0[index].mOBB.coord.m[1] = pObj->mOBB.coord.m[1];
        t0[index].mOBB.coord.m[2] = pObj->mOBB.coord.m[2];
        t0[index].mOBB.coord.m[3] = pObj->mOBB.coord.m[3];
    }
}

rAIDynamicLayout::ObjPath* rAIDynamicLayout::getObjPath(u32 index) {
    if (index < mNumberOfPath) {
        return &mpObjPath[index];
    } else {
        return nullptr;
    }
}

MtObject* rAIDynamicLayout::MyDTI::newInstance() const {
    return new (16u) rAIDynamicLayout;
}

const MtDTI& rAIDynamicLayout::ObjPath::getDTI() const {
    return rAIDynamicLayout::ObjPath::DTI;
}

void rAIDynamicLayout::ObjPath::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOBB", &mOBB, 0u, 0u);
}

MtObject* rAIDynamicLayout::ObjPath::MyDTI::newInstance() const {
    return new (16u) rAIDynamicLayout::ObjPath;
}

inline rAIDynamicLayout::ObjPath::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIDynamicLayout::ObjPath::MyDTI rAIDynamicLayout::ObjPath::DTI("rAIDynamicLayout::ObjPath", &::MtObject::DTI, 96ul, 0u, 0u);

inline rAIDynamicLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rAIDynamicLayout::MyDTI rAIDynamicLayout::DTI("rAIDynamicLayout", &::cResource::DTI, 128ul, 0u, 0u);

