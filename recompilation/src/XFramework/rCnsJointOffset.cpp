// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsJointOffset.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cResource.h"
#include "rConstraint.h"
#include "uConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCnsJointOffset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsJointOffset::MyDTI rCnsJointOffset::DTI("rCnsJointOffset", &::rConstraint::DTI, 192ul, 0u, 0u);

MtObject* rCnsJointOffset::MyDTI::newInstance() const {
    return new (16u) rCnsJointOffset;
}

rCnsJointOffset::~rCnsJointOffset() {
}

MtUI* rCnsJointOffset::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsJointOffset::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mOrder", &mOrder, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRot", &mRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 0u, 0u);
}

void rCnsJointOffset::copyUnitProperty(uConstraint* pSrcUnit) {
}

bool rCnsJointOffset::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

bool rCnsJointOffset::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rCnsJointOffset::DTI));
}

const MtDTI& rCnsJointOffset::getDTI() const {
    return rCnsJointOffset::DTI;
}

MT_CTSTR rCnsJointOffset::getExt() const {
    return "jof";
}

