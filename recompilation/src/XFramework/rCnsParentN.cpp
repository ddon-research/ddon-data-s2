// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCnsParentN.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cResource.h"
#include "rConstraint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rCnsParentN::getDTI() const {
    return rCnsParentN::DTI;
}

rCnsParentN::~rCnsParentN() {
    if (mpJointNo == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(rCnsParentN::DTI)->memFree(static_cast<void*>(mpJointNo));
}

MT_CTSTR rCnsParentN::getExt() const {
    return "pan";
}

MtUI* rCnsParentN::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rCnsParentN::createProperty(MtPropertyList& s) {
    this->rConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mData.attr", &mData.attr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mData.jointNum", &mData.jointNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpJointNo", mpJointNo, 32u, mData.jointNum * 2u);
}

bool rCnsParentN::load(MtStream& in) {
    clear();
    MtDataReader r(in, 4096u);
    u32 magic = r.MtDataReader::readU32();
    u32 version = r.MtDataReader::readU32();
    if (magic == 0x4E4150) {
        if (version == 0) {
            r.MtDataReader::read(static_cast<void*>(&this->rConstraint::mConstraintData[0]), 8u);
            r.MtDataReader::read(static_cast<void*>(&mData), 8u);
            u32 t0 = mData.jointNum;
            if (t0 != 0) {
                void* t1 = MtMemoryAllocator::getAllocator(rCnsParentN::DTI)->memAlloc(t0 * 2u, 16u);
                mpJointNo = static_cast<u8*>(t1);
                r.MtDataReader::read(t1, t0 * 2u);
                return true;
            } else {
                return true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool rCnsParentN::save(MtStream& out) {
    return false;
}

__attribute__((weak)) void rCnsParentN::clear() {
    DDON_STUB("rCnsParentN::clear")
    /* stub */
}

inline rCnsParentN::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCnsParentN::MyDTI rCnsParentN::DTI("rCnsParentN", &::rConstraint::DTI, 136ul, 0u, 0u);

MtObject* rCnsParentN::MyDTI::newInstance() const {
    return new (16u) rCnsParentN;
}

