// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cAITask.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPerformance.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cAIObject.h"
#include "nAITaskPerformance.h"
#include "sAI.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAITask::getDTI() const {
    return cAITask::DTI;
}

cAITask::cAITask() {
    mBackgroundJobType = BG_JOB_LOOP;
    mQuitTaskLoop = false;
    mEnablePerformanceManage = false;
    mTaskStatus = TASK_ST_IDLE;
    mpCurrentJobPrimitive = nullptr;
    mIsBackgroundTask = false;
    mpBackgroundNextTask = nullptr;
    mpBackgroundPrevTask = nullptr;
    mTaskAllowTime = 3.402823466e+38f;
    mPerformanceIndicator = 1.0f;
    mOverloadManageType = 0;
    mpDoneCallback = nullptr;
    mpDoneCallbackOwner = nullptr;
    mLODLevel = -1;
    mpPerformanceInfo = nullptr;
}

cAITask::~cAITask() {
    if (sAI::getInstance() != nullptr) {
        sAI::getInstance()->removeBackgroundTask(this);
    }
}

MtUI* cAITask::createUI(MtProperty& prop) {
    return nullptr;
}

void cAITask::createProperty(MtPropertyList& s) {
    this->cAIObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTaskStatus", &mTaskStatus, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnablePerformanceManage", &mEnablePerformanceManage, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOverloadManageType", &mOverloadManageType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPerformanceIndicator", &mPerformanceIndicator, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLODLevel", &mLODLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTaskAllowTime", &mTaskAllowTime, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpPerformanceInfo", reinterpret_cast<MtObject* *>(&mpPerformanceInfo), 1u, 0u);
}

__attribute__((weak)) bool cAITask::moveTask() {
    DDON_STUB("cAITask::moveTask")
    return {};
}

void cAITask::doneTask() {
    mQuitTaskLoop = true;
}

void cAITask::nextJob() {
    mpCurrentJobPrimitive = mpCurrentJobPrimitive->mpNext;
    if (mpCurrentJobPrimitive != nullptr) {
        return;
    }
    mQuitTaskLoop = true;
}

void cAITask::moveTaskBackground() {
    switch (mBackgroundJobType) {
    case 0: {
        const u64 startPeformanceCount = MtPerformanceCounter::getCurrent();
        const u64 allowCnt = static_cast<u64>(sAI::getInstance()->getPerformanceFrequency() * mTaskAllowTime);
        if (!mQuitTaskLoop) {
            do {
                moveJob();
                const u64 currentPeformanceCount = MtPerformanceCounter::getCurrent();
                if (currentPeformanceCount - startPeformanceCount >= allowCnt) {
                    break;
                }
            } while (!mQuitTaskLoop);
        }
        if (mQuitTaskLoop) {
            setTaskDone();
            sAI::getInstance()->removeBackgroundTask(this);
        }
        break;
    }
    case 1:
        if (mQuitTaskLoop) {
            setTaskDone();
            sAI::getInstance()->removeBackgroundTask(this);
        }
        break;
    }
}

void cAITask::moveJobOnDelayJob(u32 param) {
    if (mpCurrentJobPrimitive != nullptr) {
        if (mpCurrentJobPrimitive->mpOwner != nullptr) {
            if (mpCurrentJobPrimitive->mJobFunc != static_cast<cAITaskJobPrim::JOB_FUNC>(0)) {
                (mpCurrentJobPrimitive->mpOwner->*mpCurrentJobPrimitive->mJobFunc)();
            }
        }
    }
    if (!mQuitTaskLoop) {
        (sMain::mpInstance)->sMain::addDelayJob(static_cast<MtObject*>(this), static_cast<MT_MFUNC32>(&::cAITask::moveJobOnDelayJob), param);
    }
}

inline cAITask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITask::MyDTI cAITask::DTI("cAITask", &::cAIObject::DTI, 136ul, 0u, 0u);

MtObject* cAITask::MyDTI::newInstance() const {
    return new (16u) cAITask;
}

const MtDTI& cAITaskJobPrim::getDTI() const {
    return cAITaskJobPrim::DTI;
}

void* cAITaskJobPrim::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAITaskJobPrim::DTI)->memAlloc(sz, align, cAITaskJobPrim::DTI.mID);
}

void cAITaskJobPrim::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cAITaskJobPrim::DTI)->memFree(p_addr);
}

inline cAITaskJobPrim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITaskJobPrim::MyDTI cAITaskJobPrim::DTI("cAITaskJobPrim", &::cAIObject::DTI, 48ul, 0u, 0u);

MtObject* cAITaskJobPrim::MyDTI::newInstance() const {
    return new (16u) cAITaskJobPrim(0u, 0u, nullptr, nullptr);
}

const MtDTI& cAITaskJobPrimList::getDTI() const {
    return cAITaskJobPrimList::DTI;
}

cAITaskJobPrimList::~cAITaskJobPrimList() {
    destroyList();
}

void cAITaskJobPrimList::add(cAITaskJobPrim* pPrim) {
    if (pPrim == nullptr) {
        return;
    }
    if (pPrim->mpNext != nullptr) {
        return;
    }
    if (mpList != nullptr) {
        mpListBottom->mpNext = pPrim;
    } else {
        mpList = pPrim;
    }
    pPrim->mpNext = nullptr;
    mpListBottom = pPrim;
}

inline cAITaskJobPrimList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITaskJobPrimList::MyDTI cAITaskJobPrimList::DTI("cAITaskJobPrimList", &::cAIObject::DTI, 24ul, 0u, 0u);

MtObject* cAITaskJobPrimList::MyDTI::newInstance() const {
    return new (16u) cAITaskJobPrimList;
}

inline void cAITask::callTaskDoneCallback() {
    // unproven
    if (mpDoneCallbackOwner != nullptr && mpDoneCallback != nullptr) {
        (mpDoneCallbackOwner->*mpDoneCallback)();
    }
}

inline void cAITask::moveJob() {
    // unproven
    if (mpCurrentJobPrimitive != nullptr && mpCurrentJobPrimitive->mpOwner != nullptr && mpCurrentJobPrimitive->mJobFunc != nullptr) {
        (mpCurrentJobPrimitive->mpOwner->*mpCurrentJobPrimitive->mJobFunc)();
    }
}

inline void cAITaskJobPrimList::destroyList() {
    cAITaskJobPrim* pPrim = mpList;
    while (pPrim != nullptr) {
        cAITaskJobPrim* pDelPrim = pPrim;
        pPrim = pPrim->mpNext;
        delete pDelPrim;
    }
    mpList = nullptr;
}

