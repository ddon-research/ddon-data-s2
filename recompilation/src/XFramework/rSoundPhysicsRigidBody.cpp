// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundPhysicsRigidBody.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundRequest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rSoundPhysicsRigidBody::usage() {
}

const MtDTI& rSoundPhysicsRigidBody::getDTI() const {
    return rSoundPhysicsRigidBody::DTI;
}

rSoundPhysicsRigidBody::~rSoundPhysicsRigidBody() {
}

void rSoundPhysicsRigidBody::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundFirstDataArray", static_cast<MtObject*>(&mSoundFirstDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundFinishDataArray", static_cast<MtObject*>(&mSoundFinishDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundSlideDataArray", static_cast<MtObject*>(&mSoundSlideDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundRollDataArray", static_cast<MtObject*>(&mSoundRollDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundPhysicsDataArray", static_cast<MtObject*>(&mSoundPhysicsDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsUsingMaterialNo", &mIsUsingMaterialNo[0], 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableRequestDuringContact", &mEnableRequestDuringContact[0], 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaterialNoConvTbl", &mMaterialNoConvTbl[0], 32u, 64u);
}

MtUI* rSoundPhysicsRigidBody::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rSoundPhysicsRigidBody::clear() {
    mSoundFirstDataArray.deleteAll(true);
    mSoundFinishDataArray.deleteAll(true);
    mSoundSlideDataArray.deleteAll(true);
    mSoundRollDataArray.deleteAll(true);
    mSoundPhysicsDataArray.deleteAll(true);
    for (s32 i = 0; i < PHYSICS_TYPE_NUM; i++) {
        mIsUsingMaterialNo[i] = true;
        for (s32 j = 0; j < MAX_MATERIAL_NUM + 1; j++) {
            mIndexTable[i][j] = -1;
        }
        mEnableRequestDuringContact[i] = true;
    }
    for (s32 i = 0; i < MAX_MATERIAL_NUM; i++) {
        mMaterialNoConvTbl[i] = i;
    }
}

bool rSoundPhysicsRigidBody::load(MtStream& in) {
    MtSerializer sz(65536);
    if (sz.deserializeBinary(in, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE) != nullptr) {
        createIndexTable();
        return true;
    } else {
        return false;
    }
}

bool rSoundPhysicsRigidBody::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rSoundPhysicsRigidBody::DTI));
}

MT_CTSTR rSoundPhysicsRigidBody::getExt() const {
    return "sprr";
}

__attribute__((weak)) void rSoundPhysicsRigidBody::createIndexTable() {
    DDON_STUB("rSoundPhysicsRigidBody::createIndexTable")
    /* stub */
}

__attribute__((weak)) s32 rSoundPhysicsRigidBody::getIndexTable(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 materialNo) {
    DDON_STUB("rSoundPhysicsRigidBody::getIndexTable")
    return {};
}

s8 rSoundPhysicsRigidBody::getMaterialNoConvTbl(s8 materialNo) {
    if (static_cast<unsigned char>(materialNo) <= 63) {
        return mMaterialNoConvTbl[materialNo];
    } else {
        return -1;
    }
}

bool rSoundPhysicsRigidBody::sortSlideRequestSpeedFunction(const rSoundPhysicsRigidBody::cSoundSlideRequestData* a, const rSoundPhysicsRigidBody::cSoundSlideRequestData* b, u32 param) {
    return b->mData.Speed > a->mData.Speed;
}

bool rSoundPhysicsRigidBody::sortSlideRequestMatNoSpeedFunction(const rSoundPhysicsRigidBody::cSoundSlideRequestData* a, const rSoundPhysicsRigidBody::cSoundSlideRequestData* b, u32 param) {
    if (a->mData.TargetMaterialNo >= b->mData.TargetMaterialNo) {
        if (b->mData.TargetMaterialNo < a->mData.TargetMaterialNo) {
            return false;
        } else {
            return b->mData.Speed > a->mData.Speed;
        }
    } else {
        return true;
    }
}

bool rSoundPhysicsRigidBody::sortRollRequestRevolutionFunction(const rSoundPhysicsRigidBody::cSoundRollRequestData* a, const rSoundPhysicsRigidBody::cSoundRollRequestData* b, u32 param) {
    return b->mData.Revolution > a->mData.Revolution;
}

bool rSoundPhysicsRigidBody::sortRollRequestMatNoRevolutionFunction(const rSoundPhysicsRigidBody::cSoundRollRequestData* a, const rSoundPhysicsRigidBody::cSoundRollRequestData* b, u32 param) {
    if (a->mData.TargetMaterialNo >= b->mData.TargetMaterialNo) {
        if (b->mData.TargetMaterialNo < a->mData.TargetMaterialNo) {
            return false;
        } else {
            return b->mData.Revolution > a->mData.Revolution;
        }
    } else {
        return true;
    }
}

bool rSoundPhysicsRigidBody::sortPhysicsRequestForceFunction(const rSoundPhysicsRigidBody::cSoundPhysicsRequestData* a, const rSoundPhysicsRigidBody::cSoundPhysicsRequestData* b, u32 param) {
    return b->mData.Force > a->mData.Force;
}

bool rSoundPhysicsRigidBody::sortPhysicsRequestTarMatNoForceFunction(const rSoundPhysicsRigidBody::cSoundPhysicsRequestData* a, const rSoundPhysicsRigidBody::cSoundPhysicsRequestData* b, u32 param) {
    if (a->mData.TargetMaterialNo >= b->mData.TargetMaterialNo) {
        if (b->mData.TargetMaterialNo < a->mData.TargetMaterialNo) {
            return false;
        } else {
            return b->mData.Force > a->mData.Force;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) MtObject* rSoundPhysicsRigidBody::MyDTI::newInstance() const {
    DDON_STUB("rSoundPhysicsRigidBody::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rSoundPhysicsRigidBody::cSoundFirstRequestData::getDTI() const {
    return rSoundPhysicsRigidBody::cSoundFirstRequestData::DTI;
}

rSoundPhysicsRigidBody::cSoundFirstRequestData::~cSoundFirstRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsRigidBody::cSoundFirstRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "TargetMaterialNo", &mData.TargetMaterialNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundFirstRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundFirstRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsRigidBody::cSoundFirstRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b95280 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundFirstRequestData::getSoundRequest;

void rSoundPhysicsRigidBody::cSoundFirstRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsRigidBody::cSoundFirstRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsRigidBody::cSoundFirstRequestData;
}

const MtDTI& rSoundPhysicsRigidBody::cSoundFinishRequestData::getDTI() const {
    return rSoundPhysicsRigidBody::cSoundFinishRequestData::DTI;
}

rSoundPhysicsRigidBody::cSoundFinishRequestData::~cSoundFinishRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsRigidBody::cSoundFinishRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "TargetMaterialNo", &mData.TargetMaterialNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundFinishRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundFinishRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsRigidBody::cSoundFinishRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b952a0 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundFinishRequestData::getSoundRequest;

void rSoundPhysicsRigidBody::cSoundFinishRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsRigidBody::cSoundFinishRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsRigidBody::cSoundFinishRequestData;
}

const MtDTI& rSoundPhysicsRigidBody::cSoundSlideRequestData::getDTI() const {
    return rSoundPhysicsRigidBody::cSoundSlideRequestData::DTI;
}

rSoundPhysicsRigidBody::cSoundSlideRequestData::~cSoundSlideRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsRigidBody::cSoundSlideRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "TargetMaterialNo", &mData.TargetMaterialNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Speed", &mData.Speed, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundSlideRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundSlideRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsRigidBody::cSoundSlideRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b952c0 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundSlideRequestData::getSoundRequest;

void rSoundPhysicsRigidBody::cSoundSlideRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsRigidBody::cSoundSlideRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsRigidBody::cSoundSlideRequestData;
}

const MtDTI& rSoundPhysicsRigidBody::cSoundRollRequestData::getDTI() const {
    return rSoundPhysicsRigidBody::cSoundRollRequestData::DTI;
}

rSoundPhysicsRigidBody::cSoundRollRequestData::~cSoundRollRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsRigidBody::cSoundRollRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "TargetMaterialNo", &mData.TargetMaterialNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Revolution", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundRollRequestData::getRevolutionNum), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundRollRequestData::setRevolutionNum), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundRollRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundRollRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsRigidBody::cSoundRollRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b952e0 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundRollRequestData::getRevolutionNum;

static auto ddon_emit_0x01b952f0 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundRollRequestData::setRevolutionNum;

static auto ddon_emit_0x01b95300 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundRollRequestData::getSoundRequest;

void rSoundPhysicsRigidBody::cSoundRollRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsRigidBody::cSoundRollRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsRigidBody::cSoundRollRequestData;
}

const MtDTI& rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getDTI() const {
    return rSoundPhysicsRigidBody::cSoundPhysicsRequestData::DTI;
}

rSoundPhysicsRigidBody::cSoundPhysicsRequestData::~cSoundPhysicsRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsRigidBody::cSoundPhysicsRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "TargetMaterialNo", &mData.TargetMaterialNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Force", &mData.Force, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsRigidBody::cSoundPhysicsRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsRigidBody::cSoundPhysicsRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b95320 __attribute__((used)) = &rSoundPhysicsRigidBody::cSoundPhysicsRequestData::getSoundRequest;

void rSoundPhysicsRigidBody::cSoundPhysicsRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsRigidBody::cSoundPhysicsRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsRigidBody::cSoundPhysicsRequestData;
}

inline rSoundPhysicsRigidBody::cSoundFirstRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::cSoundFirstRequestData::MyDTI rSoundPhysicsRigidBody::cSoundFirstRequestData::DTI("rSoundPhysicsRigidBody::cSoundFirstRequestData", &::MtObject::DTI, 24ul, 0u, 0u);

inline rSoundPhysicsRigidBody::cSoundFinishRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::cSoundFinishRequestData::MyDTI rSoundPhysicsRigidBody::cSoundFinishRequestData::DTI("rSoundPhysicsRigidBody::cSoundFinishRequestData", &::MtObject::DTI, 24ul, 0u, 0u);

inline rSoundPhysicsRigidBody::cSoundSlideRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::cSoundSlideRequestData::MyDTI rSoundPhysicsRigidBody::cSoundSlideRequestData::DTI("rSoundPhysicsRigidBody::cSoundSlideRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

inline rSoundPhysicsRigidBody::cSoundRollRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::cSoundRollRequestData::MyDTI rSoundPhysicsRigidBody::cSoundRollRequestData::DTI("rSoundPhysicsRigidBody::cSoundRollRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

inline rSoundPhysicsRigidBody::cSoundPhysicsRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::cSoundPhysicsRequestData::MyDTI rSoundPhysicsRigidBody::cSoundPhysicsRequestData::DTI("rSoundPhysicsRigidBody::cSoundPhysicsRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

inline rSoundPhysicsRigidBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsRigidBody::MyDTI rSoundPhysicsRigidBody::DTI("rSoundPhysicsRigidBody", &::cResource::DTI, 1648ul, 0u, 0u);

template MtTypedArray<rSoundPhysicsRigidBody::cSoundFinishRequestData>::~MtTypedArray();

template MtTypedArray<rSoundPhysicsRigidBody::cSoundFirstRequestData>::~MtTypedArray();

template MtTypedArray<rSoundPhysicsRigidBody::cSoundPhysicsRequestData>::~MtTypedArray();

template MtTypedArray<rSoundPhysicsRigidBody::cSoundRollRequestData>::~MtTypedArray();

template MtTypedArray<rSoundPhysicsRigidBody::cSoundSlideRequestData>::~MtTypedArray();

