// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsParent.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCnsParent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsParent::MyDTI rCnsParent::DTI("rCnsParent", &::rConstraint::DTI, 128ul, 0u, 0u);

MtObject* rCnsParent::MyDTI::newInstance() const {
    return new (16u) rCnsParent;
}

rCnsParent::~rCnsParent() {
}

MtUI* rCnsParent::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsParent::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mData.attr", &mData.attr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.jointNo", &mData.jointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.parentNo", &mData.parentNo, 0u, 0u);
}

bool rCnsParent::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x524150) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mData), 4u);
            return true;
        }
    }
    return false;
}

bool rCnsParent::save(MtStream& out) {
    return false;
}

const MtDTI& rCnsParent::getDTI() const {
    return rCnsParent::DTI;
}

MT_CTSTR rCnsParent::getExt() const {
    return "par";
}

