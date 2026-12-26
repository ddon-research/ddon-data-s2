// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rOccluder.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rOccluder::usage() {
}

const MtDTI& rOccluder::getDTI() const {
    return rOccluder::DTI;
}

rOccluder::~rOccluder() {
    if (this->mpOccluder != nullptr) {
        size_t* t1 = reinterpret_cast<size_t*>(this->mpOccluder) - 2;
        MtMemoryAllocator::getAllocator(rOccluder::cQuad::DTI)->memFree(t1);
        this->mpOccluder = nullptr;
    }
}

void rOccluder::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOccluderCount", &mOccluderCount, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpOccluder", static_cast<MtObject*>(mpOccluder), 33u, mOccluderCount);
}

MtUI* rOccluder::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rOccluder::save(MtStream& out) {
    HEADER header;
    header.magic = HEADER_MAGIC;
    header.version = DATA_VERSION;
    out.write(&header, 8u);
    out.write(&this->mOccluderCount, 4u);
    for (u32 i = 0; i < this->mOccluderCount; i++) {
        this->mpOccluder[i].save(out);
    }
    return true;
}

bool rOccluder::load(MtStream& in) {
    HEADER header;
    in.read(&header, 8u);
    if (header.magic != HEADER_MAGIC) {
        return false;
    }
    if (header.version != DATA_VERSION) {
        return false;
    }
    in.read(&this->mOccluderCount, 4u);
    if (this->mpOccluder != nullptr) {
        size_t* t1 = reinterpret_cast<size_t*>(this->mpOccluder) - 2;
        MtMemoryAllocator::getAllocator(rOccluder::cQuad::DTI)->memFree(t1);
        this->mpOccluder = nullptr;
    }
    size_t t2 = this->mOccluderCount;
    size_t* t3 = static_cast<size_t*>(MtMemoryAllocator::getAllocator(rOccluder::cQuad::DTI)->memAlloc(t2 * sizeof(rOccluder::cQuad) + 16u, 16u, rOccluder::cQuad::DTI.mID));
    t3[1] = t2;
    rOccluder::cQuad* t4 = reinterpret_cast<rOccluder::cQuad*>(t3 + 2);
    if (t2 != 0u) {
        rOccluder::cQuad* t5 = t4;
        rOccluder::cQuad* t6 = t4 + t2;
        do {
            new (t5) rOccluder::cQuad;
            t5++;
        } while (t5 != t6);
    }
    this->mpOccluder = t4;
    for (u32 i = 0; i < this->mOccluderCount; i++) {
        this->mpOccluder[i].load(in);
    }
    return true;
}

MT_CTSTR rOccluder::getExt() const {
    return "occ";
}

inline rOccluder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOccluder::MyDTI rOccluder::DTI("rOccluder", &::cResource::DTI, 128ul, 0u, 0u);

MtObject* rOccluder::MyDTI::newInstance() const {
    return new (16u) rOccluder;
}

const MtDTI& rOccluder::cQuad::getDTI() const {
    return rOccluder::cQuad::DTI;
}

rOccluder::cQuad::~cQuad() {
}

void rOccluder::cQuad::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[0]", &mQuad[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[1]", &mQuad[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[2]", &mQuad[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[3]", &mQuad[3], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fitting", static_cast<MT_MFUNC>(&::rOccluder::cQuad::fitting), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 0u, 0u);
}

MtUI* rOccluder::cQuad::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void rOccluder::cQuad::debugDraw(const MtColor& color) {
}

void rOccluder::cQuad::fitting() {
    const MtVector3 t0 = mQuad[1] - mQuad[0];
    const MtVector3 t1 = mQuad[2] - mQuad[0];
    MtVector3 normal = MtVector3(t0.y * t1.z - t0.z * t1.y, t0.z * t1.x - t0.x * t1.z, t0.x * t1.y - t0.y * t1.x).normalize();
    f32 dist = normal.x * mQuad[0].x + normal.y * mQuad[0].y + normal.z * mQuad[0].z;
    mQuad[3] += normal * (dist - (normal.x * mQuad[3].x + normal.y * mQuad[3].y + normal.z * mQuad[3].z));
}

inline rOccluder::cQuad::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rOccluder::cQuad::MyDTI rOccluder::cQuad::DTI("rOccluder::cQuad", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* rOccluder::cQuad::MyDTI::newInstance() const {
    return new (16u) rOccluder::cQuad;
}

inline rOccluder::cQuad::cQuad() {
    mActive = true;
    mEnable = false;
    MtVector3 QUAD[4];
    QUAD[0].x = 100.0f;
    QUAD[0].y = 100.0f;
    QUAD[0].z = 0.0f;
    QUAD[1].x = -100.0f;
    QUAD[1].y = 100.0f;
    QUAD[1].z = 0.0f;
    QUAD[2].x = -100.0f;
    QUAD[2].y = -100.0f;
    QUAD[2].z = 0.0f;
    QUAD[3].x = 100.0f;
    QUAD[3].y = -100.0f;
    QUAD[3].z = 0.0f;
    for (u32 i = 0; i < 4u; i++) {
        mQuad[i] = QUAD[i];
    }
}

inline bool rOccluder::cQuad::load(MtStream& in) {
    in.read(&mActive, 1u);
    in.read(mQuad, 64u);
    return true;
}

inline bool rOccluder::cQuad::save(MtStream& out) {
    out.write(&mActive, 1u);
    out.write(mQuad, 64u);
    return true;
}

