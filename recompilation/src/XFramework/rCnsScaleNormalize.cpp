// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsScaleNormalize.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rConstraint.h"
#include "uConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rCnsScaleNormalize::getDTI() const {
    return rCnsScaleNormalize::DTI;
}

rCnsScaleNormalize::~rCnsScaleNormalize() {
}

MT_CTSTR rCnsScaleNormalize::getExt() const {
    return "scl";
}

MtUI* rCnsScaleNormalize::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsScaleNormalize::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNo", &mJointNo, 0u, 0u);
}

bool rCnsScaleNormalize::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x4C4353) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mJointNo), 4u);
            return true;
        }
    }
    return false;
}

bool rCnsScaleNormalize::save(MtStream& out) {
    return false;
}

void rCnsScaleNormalize::copyUnitProperty(uConstraint* pSrcUnit) {
}

inline rCnsScaleNormalize::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsScaleNormalize::MyDTI rCnsScaleNormalize::DTI("rCnsScaleNormalize", &::rConstraint::DTI, 128ul, 0u, 0u);

MtObject* rCnsScaleNormalize::MyDTI::newInstance() const {
    return new (16u) rCnsScaleNormalize;
}

