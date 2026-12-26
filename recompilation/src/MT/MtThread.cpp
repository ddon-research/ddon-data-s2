// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtThread.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtThread::getDTI() const {
    return MtThread::DTI;
}

void* MtThread::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtThread::DTI)->memAlloc(sz, align, MtThread::DTI.mID);
}

void MtThread::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtThread::DTI)->memFree(p_addr);
}

MtThread::MtThread(u32 stack_size, void* pcontext, MT_CTSTR name) {
    mTerminate = false;
    mStatus = SUSPENDED;
    mpContext = pcontext;
    if (name == nullptr) {
        strncpy(mName, "MtThread", sizeof(mName));
    } else {
        strncpy(mName, name, sizeof(mName));
    }
    mName[sizeof(mName) - 1] = '\0';
    mSuspendSection.lock();
    ScePthreadAttr attr;
    int ret_val;
    ret_val = scePthreadAttrInit(&attr);
    ret_val = scePthreadAttrSetstacksize(&attr, stack_size > 0x4000 ? stack_size : 0x4000);
    ret_val = scePthreadAttrSetaffinity(&attr, 0x3e);
    ret_val = scePthreadAttrSetinheritsched(&attr, SCE_PTHREAD_EXPLICIT_SCHED);
    ret_val = scePthreadCreate(&mThreadID, &attr, innerFunction, this, mName);
    ret_val = scePthreadAttrDestroy(&attr);
}

MtThread::~MtThread() {
    terminate();
}

void MtThread::resume() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    if (mStatus == SUSPENDED) {
        if (scePthreadMutexUnlock(&mSuspendSection.mCSection) != 0) {
            abort();
        }
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void MtThread::sleep(u32 time) {
    sceKernelUsleep(time * 1000u);
}

void MtThread::terminate() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    if (mTerminate) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    } else {
        mTerminate = true;
        if (mStatus == SUSPENDED) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
            if (mStatus == SUSPENDED) {
                if (scePthreadMutexUnlock(&mSuspendSection.mCSection) != 0) {
                    abort();
                }
            }
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
        scePthreadJoin(mThreadID, static_cast<void* *>(nullptr));
        mStatus = TERMINATED;
    }
}

void MtThread::setPriority(s32 prio) {
    scePthreadSetprio(mThreadID, prio);
}

void MtThread::setProcessor(u32 p) {
    scePthreadSetaffinity(mThreadID, p);
}

MtThread::STATUS MtThread::getStatus() const {
    return mStatus;
}

void MtThread::lock() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
}

void MtThread::unlock() {
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void MtThread::execute(void*) {
}

bool MtThread::isRequestedTermination() const {
    return mTerminate;
}

void* MtThread::innerFunction(void* pthis) {
    MtThread* pth = static_cast<MtThread*>(pthis);
    if (scePthreadMutexLock(&pth->mSuspendSection.mCSection) == 0) {
        if (scePthreadMutexUnlock(&pth->mSuspendSection.mCSection) == 0) {
            if (!pth->mTerminate) {
                if (scePthreadMutexLock(&pth->mCS.mCSection) == 0) {
                    pth->mStatus = EXECUTING;
                    if (scePthreadMutexUnlock(&pth->mCS.mCSection) == 0) {
                        pth->execute(pth->mpContext);
                        if (scePthreadMutexLock(&pth->mCS.mCSection) == 0) {
                            pth->mStatus = TERMINATED;
                            if (scePthreadMutexUnlock(&pth->mCS.mCSection) == 0) {
                                scePthreadExit(static_cast<void*>(nullptr));
                            } else {
                                abort();
                            }
                        } else {
                            abort();
                        }
                    } else {
                        abort();
                    }
                } else {
                    abort();
                }
            } else {
                scePthreadExit(static_cast<void*>(nullptr));
            }
        } else {
            abort();
        }
    } else {
        abort();
    }
}

inline MtThread::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtThread::MyDTI MtThread::DTI("MtThread", &::MtObject::DTI, 112ul, 0u, 0u);

MtObject* MtThread::MyDTI::newInstance() const {
    return new (16u) MtThread(4096u, static_cast<void*>(nullptr), static_cast<MT_CTSTR>(nullptr));
}

