// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSoundPhysicsJoint.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "rSoundRequest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void rSoundPhysicsJoint::usage() {
}

const MtDTI& rSoundPhysicsJoint::getDTI() const {
    return rSoundPhysicsJoint::DTI;
}

rSoundPhysicsJoint::~rSoundPhysicsJoint() {
    DDON_STUB("rSoundPhysicsJoint::~rSoundPhysicsJoint")
    /* stub */
}

void rSoundPhysicsJoint::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundJointDataArray", static_cast<MtObject*>(&mSoundJointDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNoConvTbl", &mJointNoConvTbl[0], 32u, 500u);
}

MtUI* rSoundPhysicsJoint::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

__attribute__((weak)) void rSoundPhysicsJoint::clear() {
    DDON_STUB("rSoundPhysicsJoint::clear")
    /* stub */
}

__attribute__((weak)) bool rSoundPhysicsJoint::load(MtStream& in) {
    DDON_STUB("rSoundPhysicsJoint::load")
    return {};
}

bool rSoundPhysicsJoint::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rSoundPhysicsJoint::DTI));
}

MT_CTSTR rSoundPhysicsJoint::getExt() const {
    return "spjr";
}

s32 rSoundPhysicsJoint::getIndexTable(u32 jointNo) {
    if (static_cast<int>(jointNo) <= 499) {
        return mIndexTable[jointNo];
    } else {
        return -1;
    }
}

s32 rSoundPhysicsJoint::getJointNoConvTbl(u32 jointNo) {
    if (static_cast<int>(jointNo) <= 499) {
        return static_cast<s32>(mJointNoConvTbl[jointNo]);
    } else {
        return -1;
    }
}

bool rSoundPhysicsJoint::sortJointRequestJointNoSpeedFunction(const rSoundPhysicsJoint::cSoundJointRequestData* a, const rSoundPhysicsJoint::cSoundJointRequestData* b, u32 param) {
    if (a->mData.JointNo >= b->mData.JointNo) {
        if (b->mData.JointNo < a->mData.JointNo) {
            return false;
        } else {
            return b->mData.Speed > a->mData.Speed;
        }
    } else {
        return true;
    }
}

inline rSoundPhysicsJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsJoint::MyDTI rSoundPhysicsJoint::DTI("rSoundPhysicsJoint", &::cResource::DTI, 4144ul, 0u, 0u);

__attribute__((weak)) MtObject* rSoundPhysicsJoint::MyDTI::newInstance() const {
    DDON_STUB("rSoundPhysicsJoint::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rSoundPhysicsJoint::cSoundJointRequestData::getDTI() const {
    return rSoundPhysicsJoint::cSoundJointRequestData::DTI;
}

rSoundPhysicsJoint::cSoundJointRequestData::~cSoundJointRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsJoint::cSoundJointRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "JointNo", &mData.JointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Speed", &mData.Speed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundJointNo", &mData.SoundJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsJoint::cSoundJointRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsJoint::cSoundJointRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsJoint::cSoundJointRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b95190 __attribute__((used)) = &rSoundPhysicsJoint::cSoundJointRequestData::getSoundRequest;

void rSoundPhysicsJoint::cSoundJointRequestData::setSoundRequest(rSoundRequest* pRes) {
    if (mpSoundRequest != nullptr) {
        mpSoundRequest->release();
        mpSoundRequest = nullptr;
    }
    if (pRes == nullptr) {
        return;
    }
    pRes->addRef();
    mpSoundRequest = pRes;
}

inline rSoundPhysicsJoint::cSoundJointRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsJoint::cSoundJointRequestData::MyDTI rSoundPhysicsJoint::cSoundJointRequestData::DTI("rSoundPhysicsJoint::cSoundJointRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* rSoundPhysicsJoint::cSoundJointRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsJoint::cSoundJointRequestData;
}

template MtTypedArray<rSoundPhysicsJoint::cSoundJointRequestData>::~MtTypedArray();

