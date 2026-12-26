// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rEditConvert.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSerializer.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& rEditConvert::getDTI() const {
    return rEditConvert::DTI;
}

rEditConvert::~rEditConvert() {
    if (mJoint.mLength != 0) {
        u32 v0_0 = mJoint.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mJoint.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mJoint.mpArray[i0_3];
                v1_0 = mJoint.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mJoint.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mJoint.mpArray));
    }
    mJoint.mpArray = nullptr;
    mJoint.mBufsiz = 0;
    mJoint.mLength = 0;
}

void rEditConvert::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", static_cast<MtObject*>(&mJoint), 1u, 0u);
}

MtUI* rEditConvert::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rEditConvert::clear() {
    if (mJoint.mLength != 0) {
        u32 v0_0 = mJoint.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mJoint.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mJoint.mpArray[i0_3];
                v1_0 = mJoint.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mJoint.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mJoint.mpArray));
    }
    mJoint.mpArray = nullptr;
    mJoint.mBufsiz = 0;
    mJoint.mLength = 0;
}

bool rEditConvert::load(MtStream& in) {
    MtSerializer sz(65536);
    return sz.deserializeBinary(in, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr;
}

bool rEditConvert::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(0), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rEditConvert::DTI));
}

MT_CTSTR rEditConvert::getExt() const {
    return "edc";
}

inline rEditConvert::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEditConvert::MyDTI rEditConvert::DTI("rEditConvert", &::cResource::DTI, 144ul, 0u, 0u);

MtObject* rEditConvert::MyDTI::newInstance() const {
    return new (16u) rEditConvert;
}

const MtDTI& rEditConvert::Joint::getDTI() const {
    return rEditConvert::Joint::DTI;
}

void rEditConvert::Joint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotate", &mRotate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
}

inline rEditConvert::Joint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEditConvert::Joint::MyDTI rEditConvert::Joint::DTI("rEditConvert::Joint", &::MtObject::DTI, 128ul, 0u, 0u);

MtObject* rEditConvert::Joint::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) rEditConvert::Joint;
}

