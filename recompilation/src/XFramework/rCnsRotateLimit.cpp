// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsRotateLimit.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCnsRotateLimit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsRotateLimit::MyDTI rCnsRotateLimit::DTI("rCnsRotateLimit", &::rConstraint::DTI, 152ul, 0u, 0u);

MtObject* rCnsRotateLimit::MyDTI::newInstance() const {
    return new (16u) rCnsRotateLimit;
}

rCnsRotateLimit::~rCnsRotateLimit() {
}

MtUI* rCnsRotateLimit::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsRotateLimit::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mData.jointNo", &mData.jointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.order", &mData.order, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.axis", &mData.axis, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.rotMax", &mData.rotMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.rotMin", &mData.rotMin, 0u, 0u);
}

bool rCnsRotateLimit::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x4D494C) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mData.jointNo), 28u);
            return true;
        }
    }
    return false;
}

bool rCnsRotateLimit::save(MtStream& out) {
    return false;
}

const MtDTI& rCnsRotateLimit::getDTI() const {
    return rCnsRotateLimit::DTI;
}

MT_CTSTR rCnsRotateLimit::getExt() const {
    return "lim";
}

