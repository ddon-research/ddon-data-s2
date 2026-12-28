// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsMatrix.h"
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

inline rCnsMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsMatrix::MyDTI rCnsMatrix::DTI("rCnsMatrix", &::rConstraint::DTI, 192ul, 0u, 0u);

MtObject* rCnsMatrix::MyDTI::newInstance() const {
    return new (16u) rCnsMatrix;
}

rCnsMatrix::~rCnsMatrix() {
}

MtUI* rCnsMatrix::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsMatrix::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
}

void rCnsMatrix::copyUnitProperty(uConstraint* pSrcUnit) {
}

bool rCnsMatrix::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

bool rCnsMatrix::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rCnsMatrix::DTI));
}

const MtDTI& rCnsMatrix::getDTI() const {
    return rCnsMatrix::DTI;
}

MT_CTSTR rCnsMatrix::getExt() const {
    return "mtx";
}

