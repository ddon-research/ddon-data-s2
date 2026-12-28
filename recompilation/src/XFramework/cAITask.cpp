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

inline cAITask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITask::MyDTI cAITask::DTI("cAITask", &::cAIObject::DTI, 136ul, 0u, 0u);

inline cAITaskJobPrim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITaskJobPrim::MyDTI cAITaskJobPrim::DTI("cAITaskJobPrim", &::cAIObject::DTI, 48ul, 0u, 0u);

inline cAITaskJobPrimList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAITaskJobPrimList::MyDTI cAITaskJobPrimList::DTI("cAITaskJobPrimList", &::cAIObject::DTI, 24ul, 0u, 0u);

MtObject* cAITask::MyDTI::newInstance() const {
    return new (16u) cAITask;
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
    sAI::getInstance()->removeBackgroundTask(this);
}

cAITaskJobPrimList::~cAITaskJobPrimList() {
    destroyList();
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

bool cAITask::moveTask() {
    mTaskStatus = TASK_ST_LAUNCH;
    if (mJobList.getList() == nullptr) {
        createJobList(mJobList);
    }
    mpCurrentJobPrimitive = mJobList.getList();
    mQuitTaskLoop = false;
    mTaskStatus = TASK_ST_WORKING;
    bool isDoneThisTime = false;
    if (mLODLevel != -1) {
        nAI::TaskPerformanceInfo::LOD* pLOD = mpPerformanceInfo->getLOD(mLODLevel);
        if (pLOD != nullptr) {
            mEnablePerformanceManage = pLOD->enablePerformanceManage();
            mOverloadManageType = pLOD->getOverloadManageType();
            mPerformanceIndicator = pLOD->getPerformanceIndicator();
        }
    }
    if (!mEnablePerformanceManage) {
        while (!mQuitTaskLoop) {
            moveJob();
        }
    } else {
        if (mpPerformanceInfo == nullptr) {
            mpPerformanceInfo = sAI::getInstance()->searchTaskPerformanceInfo(&getDTI());
        }
        f32 indicator = sAI::getInstance()->getTaskPerformanceIndicator() * mpPerformanceInfo->getPerformanceIndicator() * mPerformanceIndicator;
        mTaskAllowTime = indicator * mpPerformanceInfo->getAllowTime();
        u32 overloadManageType = mOverloadManageType;
        if (overloadManageType == 0) {
            overloadManageType = mpPerformanceInfo->getOverloadManageType();
        }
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
        bool isDone = mQuitTaskLoop;
        if (!isDone) {
            if (overloadManageType == 1) {
                mBackgroundJobType = BG_JOB_LOOP;
                sAI::getInstance()->entryBackgroundTask(this);
            } else if (overloadManageType == 2) {
                mBackgroundJobType = BG_JOB_DELAY_JOB_WATCH;
                sAI::getInstance()->entryBackgroundTask(this);
                sMain::getInstance()->addDelayJob(this, static_cast<MT_MFUNC32>(&cAITask::moveJobOnDelayJob), 0);
            } else if (overloadManageType == 3) {
                cAITaskJobPrim* pPrim = mJobList.searchByType(cAITaskJobPrim::TYPE_STOP_JOB);
                if (pPrim != nullptr) {
                    pPrim->callJobFunc();
                }
                setTaskDone();
            }
            return false;
        }
    }
    setTaskDone();
    isDoneThisTime = true;
    return isDoneThisTime;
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

MtObject* cAITaskJobPrim::MyDTI::newInstance() const {
    return new (16u) cAITaskJobPrim(0u, 0u, nullptr, nullptr);
}

void* cAITaskJobPrim::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAITaskJobPrim::DTI)->memAlloc(sz, align, cAITaskJobPrim::DTI.mID);
}

void cAITaskJobPrim::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cAITaskJobPrim::DTI)->memFree(p_addr);
}

MtObject* cAITaskJobPrimList::MyDTI::newInstance() const {
    return new (16u) cAITaskJobPrimList;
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

const MtDTI& cAITask::getDTI() const {
    return cAITask::DTI;
}

const MtDTI& cAITaskJobPrim::getDTI() const {
    return cAITaskJobPrim::DTI;
}

const MtDTI& cAITaskJobPrimList::getDTI() const {
    return cAITaskJobPrimList::DTI;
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

inline void cAITaskJobPrim::callJobFunc() {
    // unproven
    if (mpOwner != nullptr && mJobFunc != nullptr) { (mpOwner->*mJobFunc)(); }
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

inline cAITaskJobPrim* cAITaskJobPrimList::searchByType(u32 type) {
    // unproven
    cAITaskJobPrim* pPrim = mpList;
    while (pPrim != nullptr) {
        if (pPrim->mType == type) { return pPrim; }
        pPrim = pPrim->mpNext;
    }
    return nullptr;
}

