// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uOccluder.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "sOccluder.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uOccluder::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOccluder::MyDTI uOccluder::DTI("uOccluder", &::cUnit::DTI, 144ul, 0u, 0u);

inline uOccluderMover::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOccluderMover::MyDTI uOccluderMover::DTI("uOccluderMover", &::uCoord::DTI, 272ul, 0u, 0u);

MtObject* uOccluder::MyDTI::newInstance() const {
    return new (16u) uOccluder;
}

void uOccluder::usage() {
}

uOccluder::~uOccluder() {
    (sOccluder::mpInstance)->sOccluder::del(static_cast<cUnit*>(this));
}

void uOccluder::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[0]", &mQuad[0], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[1]", &mQuad[1], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[2]", &mQuad[2], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuad[3]", &mQuad[3], 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fitting", static_cast<MT_MFUNC>(&::uOccluder::fitting), 0u);
}

void uOccluder::fitting() {
    MtVector3 normal = (mQuad[1] - mQuad[0]).outerProduct(mQuad[2] - mQuad[0]).normalizeFast();
    f32 dist = mQuad[0].innerProduct(normal);
    mQuad[3] += normal * (dist - mQuad[3].innerProduct(normal));
}

MtUI* uOccluder::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

MtObject* uOccluderMover::MyDTI::newInstance() const {
    return new (16u) uOccluderMover;
}

uOccluderMover::~uOccluderMover() {
    sOccluder* t0 = sOccluder::mpInstance;
    t0->mWorld.m[0].x = MtMatrix::Identity.m[0].x;
    t0->mWorld.m[0].y = MtMatrix::Identity.m[0].y;
    t0->mWorld.m[0].z = MtMatrix::Identity.m[0].z;
    t0->mWorld.m[0].w = MtMatrix::Identity.m[0].w;
    t0->mWorld.m[1] = MtMatrix::Identity.m[1];
    t0->mWorld.m[2] = MtMatrix::Identity.m[2];
    t0->mWorld.m[3] = MtMatrix::Identity.m[3];
}

void uOccluderMover::moveAfter() {
    this->uCoord::updateLocalMatrix();
    this->uCoord::updateWorldMatrix();
    sOccluder* t0 = sOccluder::mpInstance;
    t0->mWorld.m[0].x = mWmat.m[0].x;
    t0->mWorld.m[0].y = mWmat.m[0].y;
    t0->mWorld.m[0].z = mWmat.m[0].z;
    t0->mWorld.m[0].w = mWmat.m[0].w;
    t0->mWorld.m[1] = mWmat.m[1];
    t0->mWorld.m[2] = mWmat.m[2];
    t0->mWorld.m[3] = mWmat.m[3];
}

const MtDTI& uOccluder::getDTI() const {
    return uOccluder::DTI;
}

const MtDTI& uOccluderMover::getDTI() const {
    return uOccluderMover::DTI;
}

inline void* uOccluder::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uOccluder::DTI.::MtDTI::getID());
}

inline uOccluder::uOccluder() {
    // unproven
    if (!sOccluder::getInstance()->add(this)) {
        kill();
    }
    mQuad[0] = MtVector3(100.0f, 100.0f, 0.0f);
    mQuad[1] = MtVector3(-100.0f, 100.0f, 0.0f);
    mQuad[2] = MtVector3(-100.0f, -100.0f, 0.0f);
    mQuad[3] = MtVector3(100.0f, -100.0f, 0.0f);
}

