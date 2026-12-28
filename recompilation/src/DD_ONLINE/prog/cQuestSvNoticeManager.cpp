// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestSvNoticeManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestSvNotice.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestSvNoticeManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestSvNoticeManager::MyDTI cQuestSvNoticeManager::DTI("cQuestSvNoticeManager", &::cQuestFunctionManagerBase::DTI, 72ul, 0u, 0u);

MtObject* cQuestSvNoticeManager::MyDTI::newInstance() const {
    return new (16u) cQuestSvNoticeManager;
}

void* cQuestSvNoticeManager::operator new(size_t sz, u32 align) {
    return cQuestSvNoticeManager::getAllocator()->memAlloc(sz, align, cQuestSvNoticeManager::DTI.getID());
}

cQuestSvNoticeCallback* cQuestSvNoticeManager::addCallbackFunc(const MtDTI& callbackClassDti, const MtDTI& noticeClassDti) {
    cQuestSvNoticeCallback* pCallback = static_cast<cQuestSvNoticeCallback*>(callbackClassDti.newInstance());
    pCallback->setNoticeDTI(noticeClassDti);
    sQuestManagerExt::getInstance()->getQuestSvNoticeMgr()->addCallbackFunc(pCallback);
    return pCallback;
}

cQuestSvNoticeManager& cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback* pSvNotCallback) {
    const u32 callbackNum = mCallbackList.length();
    for (u32 i = 0; i < callbackNum; i++) {
        cQuestSvNoticeCallback* pCallback = mCallbackList[i];
        if (pCallback->getNoticeClassDTI() != pSvNotCallback->getNoticeClassDTI()) {
            continue;
        }
        return *this;
    }
    mCallbackList.add(pSvNotCallback);
    return *this;
}

bool cQuestSvNoticeManager::isEmpty() const {
    return mNoticeList.mLength == 0;
}

cQuestSvNoticeManager& cQuestSvNoticeManager::pushNotice(cQuestSvNotice* pSvNot) {
    u32 t0 = mNoticeList.mLength;
    u32 t1 = mNoticeList.mBufsiz;
    if (t0 < t1) {
        mNoticeList.mLength = t0 + 1u;
        mNoticeList.mpArray[t0] = static_cast<MtObject*>(pSvNot);
        return *this;
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mNoticeList.mpArray), static_cast<size_t>(mNoticeList.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoticeList.mpArray));
        mNoticeList.mpArray = static_cast<MtObject* *>(t2);
        mNoticeList.mBufsiz = t1 + 32u;
        u32 t3 = mNoticeList.mLength;
        mNoticeList.mLength = t3 + 1u;
        mNoticeList.mpArray[t3] = static_cast<MtObject*>(pSvNot);
        return *this;
    }
}

void cQuestSvNoticeManager::updateNotice() {
    if (mNoticeList.length() == 0) {
        return;
    }
    cQuestSvNotice* pNotice = mNoticeList[0];
    executeCallback(pNotice);
    mNoticeList.erase(pNotice);
    delete pNotice;
}

void cQuestSvNoticeManager::release() {
    if (mNoticeList.mLength != 0) {
        u32 v0_0 = mNoticeList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mNoticeList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mNoticeList.mpArray[i0_3];
                v1_0 = mNoticeList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNoticeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoticeList.mpArray));
    }
    mNoticeList.mpArray = nullptr;
    mNoticeList.mBufsiz = 0;
    mNoticeList.mLength = 0;
}

void cQuestSvNoticeManager::popNotice(const MtDTI& popNoticeDti) {
    u32 i = 0;
    u32 num = mNoticeList.length();
    while (i < num) {
        cQuestSvNotice* pNotice = mNoticeList[i];
        if (pNotice == nullptr) {
            i++;
            continue;
        }
        if (!pNotice->isKindOf(popNoticeDti)) {
            i++;
            continue;
        }
        mNoticeList.erase(pNotice);
        delete pNotice;
        num--;
    }
}

cQuestSvNoticeManager::cQuestSvNoticeManager() {
}

cQuestSvNoticeManager::~cQuestSvNoticeManager() {
    if (mCallbackList.mLength != 0) {
        u32 v0_0 = mCallbackList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mCallbackList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mCallbackList.mpArray[i0_3];
                v1_0 = mCallbackList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mCallbackList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCallbackList.mpArray));
    }
    mCallbackList.mpArray = nullptr;
    mCallbackList.mBufsiz = 0;
    mCallbackList.mLength = 0;
    if (mNoticeList.mLength != 0) {
        u32 v3_0 = mNoticeList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mNoticeList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mNoticeList.mpArray[i3_3];
                v4_0 = mNoticeList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mNoticeList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mNoticeList.mpArray));
    }
    mNoticeList.mpArray = nullptr;
    mNoticeList.mBufsiz = 0;
    mNoticeList.mLength = 0;
}

void cQuestSvNoticeManager::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestSvNoticeManager::getDTI() const {
    return cQuestSvNoticeManager::DTI;
}

template MtTypedArray<cQuestSvNotice>::~MtTypedArray();

template MtTypedArray<cQuestSvNoticeCallback>::~MtTypedArray();

