// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rSoundPhysicsSoftBody.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundRequest.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void rSoundPhysicsSoftBody::usage() {
}

const MtDTI& rSoundPhysicsSoftBody::getDTI() const {
    return rSoundPhysicsSoftBody::DTI;
}

rSoundPhysicsSoftBody::~rSoundPhysicsSoftBody() {
}

void rSoundPhysicsSoftBody::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mSoundPhysicsDataArray", static_cast<MtObject*>(&mSoundPhysicsDataArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIdConvTbl", &mIdConvTbl[0], 32u, 64u);
}

MtUI* rSoundPhysicsSoftBody::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rSoundPhysicsSoftBody::clear() {
    mSoundPhysicsDataArray.deleteAll(true);
    for (s32 i = 0; i < 64; i++) {
        mIndexTable[i] = -1;
        mIdConvTbl[i] = i;
    }
}

bool rSoundPhysicsSoftBody::load(MtStream& in) {
    MtSerializer sz(0x10000);
    if (!sz.deserializeBinary(in, NativeFileVersion, this, MtSerializer::MODE_STATE)) {
        return false;
    }
    searchMinDistance();
    createIndexTable();
    return true;
}

bool rSoundPhysicsSoftBody::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeBinary(out, static_cast<u16>(1), static_cast<MtObject*>(this), MtSerializer::MODE_STATE, static_cast<const MtDTI*>(&rSoundPhysicsSoftBody::DTI));
}

MT_CTSTR rSoundPhysicsSoftBody::getExt() const {
    return "spsr";
}

s32 rSoundPhysicsSoftBody::getIndexTable(u32 id) {
    if (static_cast<int>(id) <= 63) {
        return mIndexTable[id];
    } else {
        return -1;
    }
}

s32 rSoundPhysicsSoftBody::getIdConvTbl(u32 id) {
    if (static_cast<int>(id) <= 63) {
        return static_cast<s32>(mIdConvTbl[id]);
    } else {
        return -1;
    }
}

bool rSoundPhysicsSoftBody::sortPhysicsRequestIdSpeedFunction(const rSoundPhysicsSoftBody::cSoundPhysicsRequestData* a, const rSoundPhysicsSoftBody::cSoundPhysicsRequestData* b, u32 param) {
    if (a->mData.Id >= b->mData.Id) {
        if (b->mData.Id < a->mData.Id) {
            return false;
        } else {
            return b->mData.Distance > a->mData.Distance;
        }
    } else {
        return true;
    }
}

bool rSoundPhysicsSoftBody::sortDistanceFunction(const rSoundPhysicsSoftBody::cSoundPhysicsRequestData* a, const rSoundPhysicsSoftBody::cSoundPhysicsRequestData* b, u32 param) {
    return a->mData.Distance >= b->mData.Distance;
}

MtObject* rSoundPhysicsSoftBody::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsSoftBody;
}

const MtDTI& rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getDTI() const {
    return rSoundPhysicsSoftBody::cSoundPhysicsRequestData::DTI;
}

rSoundPhysicsSoftBody::cSoundPhysicsRequestData::~cSoundPhysicsRequestData() {
    if (mpSoundRequest == nullptr) {
        return;
    }
    mpSoundRequest->release();
    mpSoundRequest = nullptr;
}

void rSoundPhysicsSoftBody::cSoundPhysicsRequestData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Id", &mData.Id, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Distance", &mData.Distance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "SoundRequest", "resource", reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getSoundRequest), reinterpret_cast<MT_MFUNC>(&::rSoundPhysicsSoftBody::cSoundPhysicsRequestData::setSoundRequest), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ReqNo", &mData.ReqNo, 0u, 0u);
}

MtUI* rSoundPhysicsSoftBody::cSoundPhysicsRequestData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

static auto ddon_emit_0x01b95510 __attribute__((used)) = &rSoundPhysicsSoftBody::cSoundPhysicsRequestData::getSoundRequest;

void rSoundPhysicsSoftBody::cSoundPhysicsRequestData::setSoundRequest(rSoundRequest* pRes) {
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

MtObject* rSoundPhysicsSoftBody::cSoundPhysicsRequestData::MyDTI::newInstance() const {
    return new (16u) rSoundPhysicsSoftBody::cSoundPhysicsRequestData;
}

inline rSoundPhysicsSoftBody::cSoundPhysicsRequestData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsSoftBody::cSoundPhysicsRequestData::MyDTI rSoundPhysicsSoftBody::cSoundPhysicsRequestData::DTI("rSoundPhysicsSoftBody::cSoundPhysicsRequestData", &::MtObject::DTI, 32ul, 0u, 0u);

inline rSoundPhysicsSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundPhysicsSoftBody::MyDTI rSoundPhysicsSoftBody::DTI("rSoundPhysicsSoftBody", &::cResource::DTI, 664ul, 0u, 0u);

inline void rSoundPhysicsSoftBody::createIndexTable() {
    mSoundPhysicsDataArray.sort(sortPhysicsRequestIdSpeedFunction, 0);
    u32 prev = MAX_ID_NUM + 1;
    for (u32 i = 0; i < mSoundPhysicsDataArray.length(); i++) {
        u32 id = mSoundPhysicsDataArray[i]->getId();
        if (id != prev) {
            mIndexTable[id] = i;
            prev = id;
        }
    }
}

inline void* rSoundPhysicsSoftBody::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(rSoundPhysicsSoftBody::DTI)->memAlloc(sz, align, rSoundPhysicsSoftBody::DTI.getID());
}

inline rSoundPhysicsSoftBody::rSoundPhysicsSoftBody() {
    mAttr = 0x16;
    clear();
    mSoundPhysicsDataArray.setAutoDelete(true);
    mMinDistance = 100.0f;
}

inline void rSoundPhysicsSoftBody::searchMinDistance() {
    if (mSoundPhysicsDataArray.length() == 0) {
        return;
    }
    mSoundPhysicsDataArray.sort(sortDistanceFunction, 0);
    cSoundPhysicsRequestData* pData = mSoundPhysicsDataArray[0];
    if (pData) {
        mMinDistance = pData->getDistance();
    }
}

template MtTypedArray<rSoundPhysicsSoftBody::cSoundPhysicsRequestData>::~MtTypedArray();

