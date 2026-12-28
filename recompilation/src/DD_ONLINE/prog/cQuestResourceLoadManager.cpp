// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestResourceLoadManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cQuestFunctionManagerBAse.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nQuest.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestResourceLoadManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestResourceLoadManager::MyDTI cQuestResourceLoadManager::DTI("cQuestResourceLoadManager", &::cQuestFunctionManagerBase::DTI, 40ul, 0u, 0u);

inline cQuestResourceLoadManager::cLoadTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestResourceLoadManager::cLoadTask::MyDTI cQuestResourceLoadManager::cLoadTask::DTI("cQuestResourceLoadManager::cLoadTask", &::MtObject::DTI, 88ul, 0u, 0u);

MtObject* cQuestResourceLoadManager::MyDTI::newInstance() const {
    return new (16u) cQuestResourceLoadManager;
}

void* cQuestResourceLoadManager::operator new(size_t sz, u32 align) {
    return cQuestResourceLoadManager::getAllocator()->memAlloc(sz, align, cQuestResourceLoadManager::DTI.getID());
}

void cQuestResourceLoadManager::addQuestId(cQuestResourceLoadManager::cLoadTask* pTask, nQuest::QUEST_ID questId) {
    if (pTask == nullptr) {
        return;
    }
    pTask->addQuestId(questId);
}

void cQuestResourceLoadManager::cLoadTask::addQuestId(nQuest::QUEST_ID questId) {
    if (mHasStarted) {
        return;
    }
    const u32 idNum = mQuestIds.length();
    for (u32 i = 0; i < idNum; i++) {
        nQuest::QUEST_ID* pId = mQuestIds[i];
        if (pId == nullptr) {
            continue;
        }
        if (!(*pId != questId)) {
            return;
        }
    }
    nQuest::QUEST_ID* pId = new nQuest::QUEST_ID(questId);
    if (pId == nullptr) {
        return;
    }
    mQuestIds.add(pId);
}

void cQuestResourceLoadManager::setClass(cQuestResourceLoadManager::cLoadTask* pTask, MtObject* pClass) {
    if (pTask == nullptr) {
        return;
    }
    pTask->mpClass = pClass;
}

void cQuestResourceLoadManager::setCallbackFunc(cQuestResourceLoadManager::cLoadTask* pTask, cQuestResourceLoadManager::PCALLBACK_FUNC pCallbackFunc) {
    if (pTask == nullptr) {
        return;
    }
    pTask->mpCallbackFunc = pCallbackFunc;
}

void cQuestResourceLoadManager::setCallbackFunc(cQuestResourceLoadManager::cLoadTask* pTask, cQuestResourceLoadManager::PCALLBACK_FUNC_WITH_LIST pCallbackFunc) {
    if (pTask == nullptr) {
        return;
    }
    pTask->mpCallbackFuncWithList = pCallbackFunc;
}

cQuestResourceLoadManager::cLoadTask* cQuestResourceLoadManager::createNewTask() {
    cQuestResourceLoadManager::cLoadTask* t0 = new (16u) cQuestResourceLoadManager::cLoadTask;
    if (t0 != nullptr) {
        u32 t1 = mLoadTasks.mLength;
        u32 t2 = mLoadTasks.mBufsiz;
        if (t1 < t2) {
            mLoadTasks.mLength = t1 + 1u;
            mLoadTasks.mpArray[t1] = static_cast<MtObject*>(t0);
            return t0;
        } else {
            void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
            memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
            memcpy(t3, static_cast<const void*>(mLoadTasks.mpArray), static_cast<size_t>(mLoadTasks.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLoadTasks.mpArray));
            mLoadTasks.mpArray = static_cast<MtObject* *>(t3);
            mLoadTasks.mBufsiz = t2 + 32u;
            u32 t4 = mLoadTasks.mLength;
            mLoadTasks.mLength = t4 + 1u;
            mLoadTasks.mpArray[t4] = static_cast<MtObject*>(t0);
            return t0;
        }
    } else {
        return nullptr;
    }
}

void cQuestResourceLoadManager::startLoading(cQuestResourceLoadManager::cLoadTask* pTask) {
    if (pTask == nullptr) {
        return;
    }
    pTask->startLoading();
}

void cQuestResourceLoadManager::removeTask(const MtObject* pClass) {
    if (pClass != nullptr) {
        const u32 num = mLoadTasks.mLength;
        if (num != 0) {
            MtObject* * v0_1 = mLoadTasks.getBuffer();
            for (unsigned int i0_2 = 0;;) {
                cLoadTask* pTask = static_cast<cLoadTask*>(v0_1[static_cast<int>(i0_2)]);
                if (pTask != nullptr) {
                    if (pClass == pTask->mpClass) {
                        pTask->mpClass = nullptr;
                    }
                }
                if (num != (i0_2 + 1u)) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cQuestResourceLoadManager::move() {
    u32 i = 0;
    u32 taskNum = mLoadTasks.length();
    while (i < taskNum) {
        cLoadTask* pTask = mLoadTasks[i];
        if (pTask->hasStarted() && pTask->isFinishedLoading()) {
            pTask->executeCallback(0);
            mLoadTasks.erase(pTask);
            delete pTask;
            taskNum--;
        } else {
            i++;
        }
    }
}

cQuestResourceLoadManager::cQuestResourceLoadManager() {
}

cQuestResourceLoadManager::~cQuestResourceLoadManager() {
    if (mLoadTasks.mLength != 0) {
        u32 v0_0 = mLoadTasks.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mLoadTasks.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mLoadTasks.mpArray[i0_3];
                v1_0 = mLoadTasks.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLoadTasks.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLoadTasks.mpArray));
    }
    mLoadTasks.mpArray = nullptr;
    mLoadTasks.mBufsiz = 0;
    mLoadTasks.mLength = 0;
}

void cQuestResourceLoadManager::createProperty(MtPropertyList& s) {
}

MtObject* cQuestResourceLoadManager::cLoadTask::MyDTI::newInstance() const {
    return new (16u) cQuestResourceLoadManager::cLoadTask;
}

cQuestResourceLoadManager::cLoadTask::~cLoadTask() {
    if (mQuestIds.mLength != 0) {
        u32 v0_0 = mQuestIds.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mQuestIds.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mQuestIds.mpArray[i0_3];
                v1_0 = mQuestIds.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mQuestIds.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mQuestIds.mpArray));
    }
    mQuestIds.mpArray = nullptr;
    mQuestIds.mBufsiz = 0;
    mQuestIds.mLength = 0;
}

void cQuestResourceLoadManager::cLoadTask::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestResourceLoadManager::cLoadTask::getDTI() const {
    return cQuestResourceLoadManager::cLoadTask::DTI;
}

const MtDTI& cQuestResourceLoadManager::getDTI() const {
    return cQuestResourceLoadManager::DTI;
}

template MtTypedArray<cQuestResourceLoadManager::cLoadTask>::~MtTypedArray();

template MtTypedArray<nQuest::QUEST_ID>::~MtTypedArray();

