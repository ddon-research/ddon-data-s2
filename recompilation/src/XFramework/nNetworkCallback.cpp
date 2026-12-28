// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include "nNetworkCallback.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "nNetworkQueue.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nNetwork::Callback::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Callback::MyDTI nNetwork::Callback::DTI("nNetwork::Callback", &::MtObject::DTI, 6120ul, 0u, 0u);

inline nNetwork::Callback::Entry::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Callback::Entry::MyDTI nNetwork::Callback::Entry::DTI("nNetwork::Callback::Entry", &::MtObject::DTI, 24ul, 0u, 0u);

inline nNetwork::Callback::Queue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::Callback::Queue::MyDTI nNetwork::Callback::Queue::DTI("nNetwork::Callback::Queue", &::nNetwork::BlockQueue::DTI, 336ul, 0u, 0u);

MtObject* nNetwork::Callback::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Callback;
}

nNetwork::Callback::Callback() {
    mBuffering = false;
    mSmoothing = false;
    mSelfBuffering = false;
    mpSession = nullptr;
    mSelfDelay = 0;
    mSelfBufferSize = 512;
}

nNetwork::Callback::~Callback() {
    for (u32 index = 0; index < MAX_NUM_CALLBACK; ++index) {
        if (mEntry[index].mpReceiver != nullptr) {
            sceAtomicDecrement32(&mEntry[index].mpReceiver->mRefCount);
        }
        mEntry[index].clear();
    }
    for (s32 i = 0; i < MAX_NUM_CALLBACK; ++i) {
        mQueue[i].clear();
    }
    mSelfQueue.clear();
}

void nNetwork::Callback::clear(s32 index) {
    if (mEntry[index].mpReceiver != nullptr) {
        sceAtomicDecrement32(&mEntry[index].mpReceiver->mRefCount);
    }
    mEntry[index].clear();
}

void nNetwork::Callback::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mBuffering", &mBuffering, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSmoothing", &mSmoothing, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSelfBuffering", &mSelfBuffering, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSelfDelay", &mSelfDelay, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSelfBufferSize", &mSelfBufferSize, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mQueue", static_cast<MtObject*>(&mQueue[0]), 32u, 16u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mSelfQueue", static_cast<MtObject*>(&mSelfQueue), 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mEntry", static_cast<MtObject*>(&mEntry[0]), 32u, 16u);
}

MtUI* nNetwork::Callback::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::Callback::setup(nNetwork::Session* ps) {
    mpSession = ps;
}

void nNetwork::Callback::removeRoute(s32 route_index) {
    mQueue[route_index].clear();
}

void nNetwork::Callback::set(s32 index, nNetwork::ReceiverBase* r, bool buffering, bool route) {
    if (r != nullptr) {
        sceAtomicIncrement32(&r->mRefCount);
    }
    mEntry[index].mpReceiver = r;
    mEntry[index].mBuffering = buffering;
    mEntry[index].mRoute = route;
}

__attribute__((weak)) bool nNetwork::Callback::receive(u32 callback_index, s32 route_index, s32 member_index, const void* data_ptr, u32 data_size) {
    DDON_STUB("nNetwork::Callback::receive")
    return {};
}

bool nNetwork::Callback::SelfQueue::push(const void* data_ptr, u32 data_size, const nNetwork::Callback::SelfHeader& header) {
    // workaround
    mCS.lock();
    bool t0 = false;
    if (adjust(data_size + sizeof(header), 2)) {
        nNetwork::BlockQueue::push(&header, sizeof(header));
        nNetwork::BlockQueue::push(data_ptr, data_size);
        t0 = true;
    }
    mCS.unlock();
    return t0;
}

bool nNetwork::Callback::shift(nNetwork::Callback::Queue& queue) {
    Header h;
    u32 length;
    queue.seek(0, h, length);
    void* buf = MtMemory::getAllocator(7)->memAlloc(length, 16);
    if (buf == nullptr) {
        return false;
    }
    queue.shift(buf, length, h);
    if (mEntry[h.mCallback].mpReceiver != nullptr) {
        mEntry[h.mCallback].mpReceiver->receive(h.mSrcIndex, buf, length);
    }
    MtMemory::getAllocator(7)->memFree(buf);
    return true;
}

__attribute__((weak)) void nNetwork::Callback::begin() {
    DDON_STUB("nNetwork::Callback::begin")
    /* stub */
}

void nNetwork::Callback::move() {
    for (u32 i = 0; i < MAX_NUM_CALLBACK; ++i) {
        mQueue[i].mRate = (mQueue[i].mRate * 15.0f + mQueue[i].mTotal) * 0.0625f;
        mQueue[i].mTotal = 0;
        mQueue[i].mCall = mQueue[i].mRate + static_cast<u32>(mQueue[i].mCount) * 0.0625f + mQueue[i].mCall;
    }
}

MtObject* nNetwork::Callback::Entry::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Callback::Entry;
}

void nNetwork::Callback::Entry::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_CLASSREF, "Parent", reinterpret_cast<MT_MFUNC>(&::nNetwork::Callback::Entry::getClass), reinterpret_cast<MT_MFUNC>(&::nNetwork::Callback::Entry::setClass), 147u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mBuffering", &mBuffering, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRoute", &mRoute, 0u, 0u);
}

MtObject* nNetwork::Callback::Entry::getClass() {
    if (mpReceiver != nullptr) {
        return mpReceiver->mpObject;
    } else {
        return nullptr;
    }
}

void nNetwork::Callback::Entry::setClass(MtObject* pobj) {
}

MtObject* nNetwork::Callback::Queue::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::Callback::Queue;
}

void nNetwork::Callback::Queue::createProperty(MtPropertyList& s) {
    this->::nNetwork::BlockQueue::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mRate", &mRate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCall", &mCall, 0u, 0u);
}

const MtDTI& nNetwork::Callback::Entry::getDTI() const {
    return nNetwork::Callback::Entry::DTI;
}

const MtDTI& nNetwork::Callback::Queue::getDTI() const {
    return nNetwork::Callback::Queue::DTI;
}

const MtDTI& nNetwork::Callback::getDTI() const {
    return nNetwork::Callback::DTI;
}

inline void nNetwork::Callback::Entry::clear() {
    mpReceiver = nullptr;
    mBuffering = false;
    mRoute = false;
}

template bool nNetwork::TransportQueue<nNetwork::Callback::Header, 32>::shift(void*, unsigned int&, nNetwork::Callback::Header&);

template bool nNetwork::TransportQueue<nNetwork::Callback::SelfHeader, 32>::shift(void*, unsigned int&, nNetwork::Callback::SelfHeader&);

