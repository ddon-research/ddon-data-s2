// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cQuestEventManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestEventArg.h"
#include "cQuestFunctionManagerBAse.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestEventManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestEventManager::MyDTI cQuestEventManager::DTI("cQuestEventManager", &::cQuestFunctionManagerBase::DTI, 72ul, 0u, 0u);

inline cQuestEventManager::cEventListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestEventManager::cEventListener::MyDTI cQuestEventManager::cEventListener::DTI("cQuestEventManager::cEventListener", &::MtObject::DTI, 40ul, 0u, 0u);

inline cQuestEventManager::cEvent::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestEventManager::cEvent::MyDTI cQuestEventManager::cEvent::DTI("cQuestEventManager::cEvent", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cQuestEventManager::MyDTI::newInstance() const {
    return new (16u) cQuestEventManager;
}

void* cQuestEventManager::operator new(size_t sz, u32 align) {
    return cQuestEventManager::getAllocator()->memAlloc(sz, align, cQuestEventManager::DTI.getID());
}

void cQuestEventManager::dispatch() {
    if (mQueue.length() == 0) {
        return;
    }
    cEvent* pEv = mQueue[0];
    mQueue.erase(pEv);
    const u32 num = mListenerArray.length();
    for (u32 i = 0; i < num; i++) {
        cEventListener* pListener = mListenerArray[i];
        if (pListener != nullptr) {
            if (pListener->getEventNo() == pEv->mEventNo) {
                pListener->callSubRoutine(pEv->getArg());
            }
        }
    }
    delete pEv;
}

void cQuestEventManager::addListener(u32 eventNo, MtObject* pClass, cQuestEventManager::PFUNC pFunc) {
    cQuestEventManager::cEventListener* t0 = new (16u) cQuestEventManager::cEventListener;
    if (t0 == nullptr) {
        return;
    }
    t0->mEventNo = eventNo;
    t0->mpClass = pClass;
    t0->mpFunc = pFunc;
    u32 t1 = mListenerArray.mLength;
    u32 t2 = mListenerArray.mBufsiz;
    if (t1 < t2) {
        mListenerArray.mLength = t1 + 1u;
        mListenerArray.mpArray[t1] = static_cast<MtObject*>(t0);
    } else {
        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
        memcpy(t3, static_cast<const void*>(mListenerArray.mpArray), static_cast<size_t>(mListenerArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mListenerArray.mpArray));
        mListenerArray.mpArray = static_cast<MtObject* *>(t3);
        mListenerArray.mBufsiz = t2 + 32u;
        u32 t4 = mListenerArray.mLength;
        mListenerArray.mLength = t4 + 1u;
        mListenerArray.mpArray[t4] = static_cast<MtObject*>(t0);
    }
}

cQuestEventManager::cEvent* cQuestEventManager::newInstanceEvent(u32 eventNo, cQuestEventArg* pArg) {
    cEvent* pEvent = new (16) cEvent;
    if (pEvent == nullptr) {
        return nullptr;
    }
    pEvent->mEventNo = eventNo;
    pEvent->mpEventArg = pArg;
    return pEvent;
}

void cQuestEventManager::pushQueue(cQuestEventManager::cEvent* pEvent) {
    u32 t0 = mQueue.mLength;
    u32 t1 = mQueue.mBufsiz;
    if (t0 < t1) {
        mQueue.mLength = t0 + 1u;
        mQueue.mpArray[t0] = static_cast<MtObject*>(pEvent);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mQueue.mpArray), static_cast<size_t>(mQueue.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQueue.mpArray));
        mQueue.mpArray = static_cast<MtObject* *>(t2);
        mQueue.mBufsiz = t1 + 32u;
        u32 t3 = mQueue.mLength;
        mQueue.mLength = t3 + 1u;
        mQueue.mpArray[t3] = static_cast<MtObject*>(pEvent);
    }
}

cQuestEventManager::cQuestEventManager() {
}

cQuestEventManager::~cQuestEventManager() {
    if (mListenerArray.mLength != 0) {
        u32 v0_0 = mListenerArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mListenerArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mListenerArray.mpArray[i0_3];
                v1_0 = mListenerArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mListenerArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mListenerArray.mpArray));
    }
    mListenerArray.mpArray = nullptr;
    mListenerArray.mBufsiz = 0;
    mListenerArray.mLength = 0;
    if (mQueue.mLength != 0) {
        u32 v3_0 = mQueue.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mQueue.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mQueue.mpArray[i3_3];
                v4_0 = mQueue.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQueue.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQueue.mpArray));
    }
    mQueue.mpArray = nullptr;
    mQueue.mBufsiz = 0;
    mQueue.mLength = 0;
}

void cQuestEventManager::createProperty(MtPropertyList& s) {
}

MtObject* cQuestEventManager::cEventListener::MyDTI::newInstance() const {
    return new (16u) cQuestEventManager::cEventListener;
}

cQuestEventManager::cEventListener::~cEventListener() {
}

MtObject* cQuestEventManager::cEvent::MyDTI::newInstance() const {
    return new (16u) cQuestEventManager::cEvent;
}

cQuestEventManager::cEvent::~cEvent() {
    if (mpEventArg == nullptr) {
        return;
    }
    delete mpEventArg;
    mpEventArg = nullptr;
}

const MtDTI& cQuestEventManager::cEvent::getDTI() const {
    return cQuestEventManager::cEvent::DTI;
}

const MtDTI& cQuestEventManager::cEventListener::getDTI() const {
    return cQuestEventManager::cEventListener::DTI;
}

const MtDTI& cQuestEventManager::getDTI() const {
    return cQuestEventManager::DTI;
}

template MtTypedArray<cQuestEventManager::cEvent>::~MtTypedArray();

template MtTypedArray<cQuestEventManager::cEventListener>::~MtTypedArray();

