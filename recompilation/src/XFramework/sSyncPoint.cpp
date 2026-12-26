// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <new>
#include <ymath.h>
#include "sSyncPoint.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cSystem.h"
#include "nSyncPoint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sSyncPoint::getDTI() const {
    return sSyncPoint::DTI;
}

void* sSyncPoint::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sSyncPoint::DTI)->memAlloc(sz, align, sSyncPoint::DTI.mID);
}

sSyncPoint::sSyncPoint() {
    mThreadSafe = true;
}

sSyncPoint::~sSyncPoint() {
    callbackInfo* t1 = mCallbackInfo[0].mpCallbackPool;
    MtMemoryAllocator::getAllocator(sSyncPoint::DTI)->memFree(t1);
}

MtUI* sSyncPoint::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sSyncPoint::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "Pool size", &sSyncPoint::MAX_CALLBACK_POOL, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCallbackInfo", static_cast<MtObject*>(&mCallbackInfo[0]), 35u, 6u);
}

bool sSyncPoint::init(u32 sizeBuffer) {
    if (sizeBuffer == 0) {
        return false;
    }
    void* pBuffer = MtMemoryAllocator::getAllocator(sSyncPoint::DTI)->memAlloc(sizeBuffer, 16);
    if (pBuffer == nullptr) {
        return false;
    }
    MAX_CALLBACK_POOL = calcLowerPOT(sizeBuffer / sizeof(callbackInfo));
    const u32 numSyncPoint = 6;
    const u32 perSyncPoint = MAX_CALLBACK_POOL / numSyncPoint;
    u32 i = 0;
    void* pBufferCursor = pBuffer;
    for (; i < numSyncPoint; i++) {
        mCallbackInfo[i].mpCallbackPool = static_cast<callbackInfo*>(pBufferCursor);
        for (u32 e = 0; e < perSyncPoint; e++) {
            new (pBufferCursor) callbackInfo();
            pBufferCursor = static_cast<callbackInfo*>(pBufferCursor) + 1;
        }
    }
    mStatus = static_cast<nSyncPoint::eSyncPoint>(-1);
    for (u32 i = 0; i < numSyncPoint; i++) {
        mCallbackInfo[i].mCallbackWPtr = perSyncPoint - 1;
        mCallbackInfo[i].mCallbackRPtr = 0;
    }
    return true;
}

void sSyncPoint::updateStatus(nSyncPoint::eSyncPoint sp) {
    mStatus = sp;
    flushBuffer(sp);
}

inline sSyncPoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSyncPoint::MyDTI sSyncPoint::DTI("sSyncPoint", &::cSystem::DTI, 168ul, 0u, 0u);

u32 sSyncPoint::MAX_CALLBACK_POOL;

sSyncPoint* sSyncPoint::mpInstance;

MtObject* sSyncPoint::MyDTI::newInstance() const {
    return new (16u) sSyncPoint;
}

const MtDTI& sSyncPoint::syncPointElement::getDTI() const {
    return sSyncPoint::syncPointElement::DTI;
}

sSyncPoint::syncPointElement::~syncPointElement() {
}

void sSyncPoint::syncPointElement::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mCallbackWPtr", &mCallbackWPtr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCallbackRPtr", &mCallbackRPtr, 0u, 0u);
}

inline sSyncPoint::syncPointElement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSyncPoint::syncPointElement::MyDTI sSyncPoint::syncPointElement::DTI("sSyncPoint::syncPointElement", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* sSyncPoint::syncPointElement::MyDTI::newInstance() const {
    return new (16u) sSyncPoint::syncPointElement;
}

inline void sSyncPoint::flushBuffer(nSyncPoint::eSyncPoint sp) {
    u32 poolNum = MAX_CALLBACK_POOL / 6;
    syncPointElement& element = mCallbackInfo[sp];
    u32 ptr = element.mCallbackRPtr;
    callbackInfo* pInfo = &element.mpCallbackPool[ptr];
    while (!pInfo->isNaked()) {
        pInfo->callFunction();
        pInfo->clear();
        ptr = (ptr + 1) % poolNum;
        pInfo = &element.mpCallbackPool[ptr];
    }
    element.mCallbackRPtr = ptr;
}

