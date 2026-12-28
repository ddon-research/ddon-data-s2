// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsLookAt.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "rConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCnsLookAt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsLookAt::MyDTI rCnsLookAt::DTI("rCnsLookAt", &::rConstraint::DTI, 136ul, 0u, 0u);

MtObject* rCnsLookAt::MyDTI::newInstance() const {
    return new (16u) rCnsLookAt;
}

rCnsLookAt::~rCnsLookAt() {
}

void rCnsLookAt::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mData.jointNo", &mData.jointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.dir", &mData.dir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.up", &mData.up, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.targetJointNo", &mData.targetJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.targetPos", &mData.targetPos, 0u, 0u);
}

bool rCnsLookAt::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x54414C) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mData.dir), 16u);
            return true;
        }
    }
    return false;
}

bool rCnsLookAt::save(MtStream& out) {
    return false;
}

void rCnsLookAt::clear() {
    mData.targetPos.y = 0.0f;
    mData.targetPos.z = 0.0f;
    mData.dir = 0;
    mData.up = 0;
    mData.jointNo = 0;
    mData.targetJointNo = 0;
    mData.targetPos.x = 0.0f;
}

const MtDTI& rCnsLookAt::getDTI() const {
    return rCnsLookAt::DTI;
}

MT_CTSTR rCnsLookAt::getExt() const {
    return "lat";
}

