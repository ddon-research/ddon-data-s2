// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sAI.h"
#include "../MT/MtCRC.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cAIService.h"
#include "cAITask.h"
#include "cSystem.h"
#include "nAITaskPerformance.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sAI::getDTI() const {
    return sAI::DTI;
}

sAI::sAI() {
    sAI::mpInstance = this;
    mFrameId = 0;
    mpBackgroundTaskBottom = nullptr;
    mpBackgroundTaskTop = nullptr;
    mpServiceBottom = nullptr;
    mpServiceTop = nullptr;
    mTaskPerformanceIndicator = 1.0f;
    mTaskPerformanceInfoNum = 0;
    mTaskPerformanceInfoList = nullptr;
    mSettingFileName = "newfile";
    createTaskPerformanceInfoList();
    mPerformanceFrequency = 0;
    addService("cAISvDynamicEnum", "DynamicEnum");
    addService("cAISvUserProcess", "UserProcess");
}

sAI::~sAI() {
    deleteAllService();
    destroyTaskPerformanceInfoList();
    mpInstance = nullptr;
}

void sAI::reset() {
    for (cAIService* v0_3 = mpServiceTop;;) {
        if (v0_3 == nullptr) {
            break;
        } else {
            v0_3->reset();
            v0_3 = v0_3->mpNextService;
        }
    }
    mFrameId = 0;
}

void sAI::move() {
    moveService(false);
    cAITask* pTask = mpBackgroundTaskTop;
    while (pTask != nullptr) {
        cAITask* pCurrentTask = pTask;
        pTask = pTask->mpBackgroundNextTask;
        sMain::getInstance()->addJob(pCurrentTask, static_cast<MT_MFUNC>(&cAITask::moveTaskBackground));
    }
    sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC);
}

void sAI::moveAfter() {
    if (mpServiceTop != nullptr) {
        for (cAIService* v0_3 = mpServiceTop;;) {
            if ((v0_3->mAttribute & 1u) != 0) {
                if ((sMain::mpInstance)->mSkip == 0) {
                    if ((sMain::mpInstance)->mPause) {
                        if ((v0_3->mAttribute & 2u) == 0) {
                            v0_3->move();
                        }
                    } else {
                        v0_3->move();
                    }
                } else {
                    v0_3->move();
                }
            }
            if (v0_3->mpNextService != nullptr) {
                v0_3 = v0_3->mpNextService;
            } else {
                break;
            }
        }
    }
}

void sAI::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    for (cAIService* pSrv = mpServiceTop;;) {
        if (pSrv == nullptr) {
            break;
        } else {
            pSrv->applyWorldOffset(offset, absolute_offset);
            pSrv = pSrv->mpNextService;
        }
    }
}

void sAI::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "ServiceList", reinterpret_cast<MT_MFUNC>(&::sAI::getServiceByIndex), reinterpret_cast<MT_MFUNC>(&::sAI::setServiceByIndex), 162u, reinterpret_cast<MT_MFUNC>(&::sAI::getServiceNum), reinterpret_cast<MT_MFUNC>(&::sAI::setServiceNum));
    s << MtProperty(static_cast<MtObject*>(this), "PerformanceIndicator", &mTaskPerformanceIndicator, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "TaskPerformanceInfoList", reinterpret_cast<MT_MFUNC>(&::sAI::getTaskPerformanceInfo), reinterpret_cast<MT_MFUNC>(&::sAI::setTaskPerformanceInfo), 162u, reinterpret_cast<MT_MFUNC>(&::sAI::getTaskPerformanceInfoNum), reinterpret_cast<MT_MFUNC>(&::sAI::setTaskPerformanceInfoNum));
}

MtUI* sAI::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sAI::addService(cAIService* pService, MT_CTSTR entryName) {
    DDON_STUB("sAI::addService")
    /* stub */
}

void sAI::addService(MT_CTSTR dtiName, MT_CTSTR entryName) {
    const MtDTI* t0 = MtDTI::from(dtiName, MtDTI::mDTI);
    const MtDTI* v0_0;
    MT_CTSTR v0_1;
    MtObject* pobj;
    if (t0 != nullptr) {
        pobj = t0->newInstance();
        if (pobj == nullptr) {
            return;
        } else {
            const MtDTI& t2 = pobj->getDTI();
            v0_1 = cAIService::DTI.mName;
            v0_0 = &t2;
        }
    } else {
        return;
    }
    for (;;) {
        if (v0_1 == v0_0->mName) {
            addService(static_cast<cAIService*>(pobj), entryName);
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    delete pobj;
}

u32 sAI::getServiceNum() {
    unsigned int i0_0 = 0;
    for (cAIService* pSrv = mpServiceTop;;) {
        if (pSrv == nullptr) {
            break;
        } else {
            i0_0 += 1u;
            pSrv = pSrv->mpNextService;
        }
    }
    return i0_0;
}

cAIService* sAI::getService(const MtDTI& dti, MT_CTSTR n) {
    cAIService* v8_8;
    if (mpServiceTop == nullptr) {
        v8_8 = nullptr;
    } else {
        if (n == nullptr) {
            cAIService* v4_3 = mpServiceTop;
            const MtDTI* v5_0;
            for (;;) {
                const MtDTI& t1 = v4_3->getDTI();
                MT_CTSTR v5_1 = dti.mName;
                v5_0 = &t1;
                for (;;) {
                    if (v5_1 != v5_0->mName) {
                        if (v5_0->mpParent != nullptr) {
                            v5_0 = v5_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        v8_8 = v4_3;
                        return v8_8;
                    }
                }
                if (v4_3->mpNextService != nullptr) {
                    v4_3 = v4_3->mpNextService;
                } else {
                    break;
                }
            }
            v8_8 = nullptr;
        } else {
            cAIService* v0_3 = mpServiceTop;
            const MtDTI* v1_0;
            for (;;) {
                const MtDTI& t0 = v0_3->getDTI();
                MT_CTSTR v1_1 = dti.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (v0_3->mName.value != nullptr) {
                            if (strcmp(n, reinterpret_cast<const char*>(v0_3->mName.value->str)) != 0) {
                                break;
                            }
                        } else {
                            if ((*n) != '\0') {
                                break;
                            }
                        }
                        v8_8 = v0_3;
                        return v8_8;
                    }
                }
                if (v0_3->mpNextService != nullptr) {
                    v0_3 = v0_3->mpNextService;
                } else {
                    break;
                }
            }
            v8_8 = nullptr;
        }
    }
    return v8_8;
}

cAIService* sAI::getService(MT_CTSTR n) {
    cAIService* v2_8;
    if (mpServiceTop == nullptr) {
        v2_8 = nullptr;
    } else {
        for (cAIService* pSrv = mpServiceTop;;) {
            if (pSrv->mName.value != nullptr) {
                if (strcmp(n, reinterpret_cast<const char*>(pSrv->mName.value->str)) != 0) {
                    if (pSrv->mpNextService != nullptr) {
                        pSrv = pSrv->mpNextService;
                    } else {
                        break;
                    }
                } else {
                    v2_8 = pSrv;
                    return v2_8;
                }
            } else {
                if ((*n) != '\0') {
                    if (pSrv->mpNextService != nullptr) {
                        pSrv = pSrv->mpNextService;
                    } else {
                        break;
                    }
                } else {
                    v2_8 = pSrv;
                    return v2_8;
                }
            }
        }
        v2_8 = nullptr;
    }
    return v2_8;
}

cAIService* sAI::getServiceByIndex(u32 index) {
    cAIService* pSrv = mpServiceTop;
    u32 no = 0;
    while (pSrv != nullptr) {
        if (no == index) {
            return pSrv;
        }
        no++;
        pSrv = pSrv->mpNextService;
    }
    return nullptr;
}

void sAI::deleteService(MT_CTSTR n) {
    // Approximate from the ELF
    if (mpServiceTop != nullptr) {
        for (cAIService* pTarget = mpServiceTop;;) {
            MtString::STRING* t0 = pTarget->mName.value;
            cAIService* pSrv = pTarget->mpNextService;
            if (t0 != nullptr) {
                if (strcmp(n, reinterpret_cast<const char*>(t0->str)) == 0) {
                    cAIService* t2 = pTarget->mpPrevService;
                    if (t2 != nullptr) {
                        t2->mpNextService = pSrv;
                        if (pSrv != nullptr) {
                            pSrv->mpPrevService = t2;
                        } else {
                            mpServiceBottom = t2;
                        }
                    } else {
                        mpServiceTop = pSrv;
                        if (mpServiceTop != nullptr) {
                            pSrv->mpPrevService = t2;
                        } else {
                            mpServiceBottom = t2;
                        }
                    }
                    pTarget->mpNextService = nullptr;
                    pTarget->mpPrevService = nullptr;
                    delete pTarget;
                }
            } else {
                if ((*n) == '\0') {
                    cAIService* t2 = pTarget->mpPrevService;
                    if (t2 != nullptr) {
                        t2->mpNextService = pSrv;
                        if (pSrv != nullptr) {
                            pSrv->mpPrevService = t2;
                        } else {
                            mpServiceBottom = t2;
                        }
                    } else {
                        mpServiceTop = pSrv;
                        if (mpServiceTop != nullptr) {
                            pSrv->mpPrevService = t2;
                        } else {
                            mpServiceBottom = t2;
                        }
                    }
                    pTarget->mpNextService = nullptr;
                    pTarget->mpPrevService = nullptr;
                    delete pTarget;
                }
            }
            if (pSrv != nullptr) {
                pTarget = pSrv;
            } else {
                break;
            }
        }
    }
}

nAI::TaskPerformanceInfo* sAI::searchTaskPerformanceInfo(const MtDTI* pDTI) {
    if (mTaskPerformanceInfoList == nullptr) {
        return nullptr;
    }
    for (u32 i = 0; i < mTaskPerformanceInfoNum; i++) {
        if (mTaskPerformanceInfoList[i].mpDTI == pDTI) {
            return &mTaskPerformanceInfoList[i];
        }
    }
    return nullptr;
}

void sAI::entryBackgroundTask(cAITask* pTask) {
    if (pTask->mIsBackgroundTask) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mpBackgroundTaskTop != nullptr) {
        cAITask* t0 = mpBackgroundTaskBottom;
        t0->mpBackgroundNextTask = pTask;
        pTask->mpBackgroundPrevTask = t0;
        pTask->mpBackgroundNextTask = nullptr;
        mpBackgroundTaskBottom = pTask;
        pTask->mIsBackgroundTask = true;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mpBackgroundTaskTop = pTask;
        pTask->mpBackgroundPrevTask = nullptr;
        pTask->mpBackgroundNextTask = nullptr;
        mpBackgroundTaskBottom = pTask;
        pTask->mIsBackgroundTask = true;
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
}

void sAI::removeBackgroundTask(cAITask* pTask) {
    if (!pTask->mIsBackgroundTask) {
        return;
    }
    cAITask* pPrev = pTask->mpBackgroundPrevTask;
    cAITask* pNext = pTask->mpBackgroundNextTask;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (pPrev != nullptr) {
        pPrev->mpBackgroundNextTask = pNext;
        if (pNext != nullptr) {
            pNext->mpBackgroundPrevTask = pPrev;
        } else {
            mpBackgroundTaskBottom = pPrev;
        }
    } else {
        mpBackgroundTaskTop = pNext;
        if (mpBackgroundTaskTop != nullptr) {
            pNext->mpBackgroundPrevTask = pPrev;
        } else {
            mpBackgroundTaskBottom = pPrev;
        }
    }
    pTask->mIsBackgroundTask = false;
    pTask->mpBackgroundNextTask = nullptr;
    pTask->mpBackgroundPrevTask = nullptr;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sAI::setServiceNum(u32 num) {
}

void sAI::setServiceByIndex(cAIService* ps, u32 index) {
}

bool sAI::createTaskPerformanceInfoList() {
    u32 infoNum = 0;
    countTaskClassChild(infoNum, &cAITask::DTI);
    if (!createTaskPerformanceInfoList(infoNum)) {
        return false;
    }
    u32 index = 0;
    setDTIToTaskPerformanceInfo(index, &cAITask::DTI);
    return true;
}

void sAI::countTaskClassChild(u32& num, const MtDTI* pDTI) {
    for (const MtDTI* pChild = pDTI->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            if ((pChild->mAttr & 1u) == 0) {
                num = (num) + 1u;
            }
        }
        countTaskClassChild(num, pChild);
        pChild = pChild->mpNext;
    }
}

void sAI::setDTIToTaskPerformanceInfo(u32& index, const MtDTI* pDTI) {
    for (const MtDTI* pChild = pDTI->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            if ((pChild->mAttr & 1u) == 0) {
                mTaskPerformanceInfoList[index].mpDTI = pChild;
                index = (index) + 1u;
            }
        }
        setDTIToTaskPerformanceInfo(index, pChild);
        pChild = pChild->mpNext;
    }
}

nAI::TaskPerformanceInfo* sAI::getTaskPerformanceInfo(u32 index) {
    if (mTaskPerformanceInfoList != nullptr) {
        if (index < mTaskPerformanceInfoNum) {
            return &mTaskPerformanceInfoList[index];
        }
    }
    return nullptr;
}

void sAI::setTaskPerformanceInfo(nAI::TaskPerformanceInfo* pi, u32 index) {
}

u32 sAI::getTaskPerformanceInfoNum() {
    return mTaskPerformanceInfoNum;
}

void sAI::setTaskPerformanceInfoNum(u32 num) {
}

inline sAI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAI::MyDTI sAI::DTI("sAI", &::cSystem::DTI, 96ul, 0u, 0u);

sAI* sAI::mpInstance;

MtObject* sAI::MyDTI::newInstance() const {
    return new (16u) sAI;
}

inline bool sAI::createTaskPerformanceInfoList(u32 num) {
    destroyTaskPerformanceInfoList();
    mTaskPerformanceInfoList = new (16u) nAI::TaskPerformanceInfo[num];
    mTaskPerformanceInfoNum = num;
    return true;
}

inline void sAI::deleteAllService() {
    cAIService* t1 = mpServiceTop;
    while (t1 != nullptr) {
        cAIService* t2 = t1->mpNextService;
        delete t1;
        t1 = t2;
    }
    mpServiceTop = nullptr;
    mpServiceBottom = nullptr;
}

inline void sAI::destroyTaskPerformanceInfoList() {
    // unproven
    delete[] mTaskPerformanceInfoList;
    mTaskPerformanceInfoNum = 0;
    mTaskPerformanceInfoList = nullptr;
}

inline void sAI::moveService(bool isAfter) {
    for (cAIService* pSrv = mpServiceTop; pSrv != nullptr; pSrv = pSrv->mpNextService) {
        if (isAfter) {
            if ((pSrv->mAttribute & cAIService::ATTR_MOVE_AFTER) == 0) {
                continue;
            }
        } else {
            if ((pSrv->mAttribute & cAIService::ATTR_MOVE_AFTER) != 0) {
                continue;
            }
        }
        if (sMain::getInstance()->isPause() && (pSrv->mAttribute & cAIService::ATTR_PAUSE_MAIN) != 0) {
            continue;
        }
        pSrv->move();
    }
}

