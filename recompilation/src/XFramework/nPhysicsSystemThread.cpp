// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <kernel.h>
#include <string.h>
#include "nPhysicsSystem.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "nPhysicsBarrier.h"
#include "nPhysicsCallback.h"
#include "nPhysicsConstraintObject.h"
#include "nPhysicsIDArray.h"
#include "nPhysicsIsland.h"
#include "nPhysicsList.h"
#include "nPhysicsLockFreePipe.h"
#include "nPhysicsPhantom.h"
#include "nPhysicsRigidBody.h"
#include "nPhysicsSPU.h"
#include "nPhysicsStackMemory.h"
#include "nPhysicsThread.h"
#include "sCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::System::create_thread() {
    for (u32 i = 0; i < 3; i++) {
        mJobThreadInfo[i].Index = i + 1;
    }
    mUserLock = false;
    mExitThread = false;
    mMaxJobThread = 3;
    mNumUseTask = 3;
    sceKernelCreateEventFlag(&mSyncThreadEventFlag, "PhysicsEventFlag", SCE_KERNEL_EVF_ATTR_MULTI, 0, nullptr);
    ScePthreadAttr attr;
    scePthreadAttrInit(&attr);
    scePthreadAttrSetstacksize(&attr, 0x20000);
    scePthreadAttrSetaffinity(&attr, 0x36);
    SceKernelSchedParam param;
    param.sched_priority = 256;
    scePthreadAttrSetschedparam(&attr, &param);
    s32 ret = scePthreadCreate(&mMainThreadInfo.ID, &attr, MainThreadFunction, this, "PhysicsMainThread");
    nPhysics::Thread::addID(reinterpret_cast<uintptr>(mMainThreadInfo.ID));
    scePthreadAttrDestroy(&attr);
    const u32 num_create_job_thread = mMaxJobThread - 1;
    scePthreadAttrInit(&attr);
    scePthreadAttrSetstacksize(&attr, 0x20000);
    scePthreadAttrSetaffinity(&attr, 0x36);
    param.sched_priority = 700;
    scePthreadAttrSetschedparam(&attr, &param);
    for (u32 i = 0; i < num_create_job_thread; i++) {
        ret = scePthreadCreate(&mJobThreadInfo[i].ID, &attr, JobThreadFunction, reinterpret_cast<void*>(static_cast<uintptr>(i)), "PhysicsJobThread");
        nPhysics::Thread::addID(reinterpret_cast<uintptr>(mJobThreadInfo[i].ID));
    }
    scePthreadAttrDestroy(&attr);
}

void* nPhysics::System::MainThreadFunction(void* parameter) {
    mInstance->main_thread_function();
    ::scePthreadExit(nullptr);
}

void* nPhysics::System::JobThreadFunction(void* parameter) {
    mInstance->job_thread_function(mInstance->mJobThreadInfo[reinterpret_cast<uintptr>(parameter)]);
    ::scePthreadExit(nullptr);
}

void nPhysics::System::destroy_thread() {
    mExitThread = true;
    const u32 num_create_job_thread = mMaxJobThread - 1;
    u64 wakeup_bit_pattern = 1;
    for (u32 i = 0; i < num_create_job_thread; i++) {
        wakeup_bit_pattern |= 1ull << (i + 1);
    }
    sceKernelSetEventFlag(mSyncThreadEventFlag, wakeup_bit_pattern);
    scePthreadJoin(mMainThreadInfo.ID, nullptr);
    for (u32 i = 0; i < num_create_job_thread; i++) {
        scePthreadJoin(mJobThreadInfo[i].ID, nullptr);
    }
    sceKernelDeleteEventFlag(mSyncThreadEventFlag);
}

void nPhysics::System::job_thread_function(nPhysics::System::THREAD_INFO& thread_info) {
    const uint64_t wait_bit_pattern = 1ull << thread_info.Index;
    const uint64_t finish_bit_pattern = 1ull << (thread_info.Index + 32);
    for (;;) {
        ::sceKernelWaitEventFlag(mSyncThreadEventFlag, wait_bit_pattern, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_PAT, nullptr, nullptr);
        if (mExitThread) {
            break;
        }
        (this->*thread_info.Function)(thread_info.Index);
        ::sceKernelSetEventFlag(mSyncThreadEventFlag, finish_bit_pattern);
    }
}

void nPhysics::System::execute_same_job(MT_MFUNC32 function, u32 num_job) {
    if (num_job == 0) {
        return;
    }
    memset(mJobIndex, 0, sizeof(mJobIndex));
    if (num_job == 1) {
        (this->*function)(0);
        return;
    }
    if (mNumUseTask < num_job) {
        num_job = mNumUseTask;
    }
    if (mNumUseTask == 1) {
        for (u32 i = 0; i < num_job; i++) {
            (this->*function)(i);
        }
    } else {
        uint64_t wakeup_bit_pattern = 0;
        uint64_t sleep_bit_pattern = 0;
        const u32 num_wakeup_job_thread = num_job - 1;
        for (u32 i = 0; i < num_wakeup_job_thread; i++) {
            mJobThreadInfo[i].Function = function;
            wakeup_bit_pattern |= 1ull << (i + 1);
            sleep_bit_pattern |= 1ull << (i + 33);
        }
        sceKernelSetEventFlag(mSyncThreadEventFlag, wakeup_bit_pattern);
        (this->*function)(0);
        sceKernelWaitEventFlag(mSyncThreadEventFlag, sleep_bit_pattern, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_PAT, nullptr, nullptr);
    }
}

void nPhysics::System::execute_different_job(MT_MFUNC32* function, u32 num_job) {
    if (num_job == 0) {
        return;
    }
    memset(mJobIndex, 0, sizeof(mJobIndex));
    if (num_job == 1) {
        (this->*function[0])(0);
    } else if (mNumUseTask < num_job) {
        for (u32 i = 0; i < num_job; i++) {
            (this->*function[i])(i);
        }
    } else {
        const u32 num_wakeup_job_thread = num_job - 1;
        uint64_t wakeup_bit_pattern = 0;
        uint64_t sleep_bit_pattern = 0;
        for (u32 i = 0; i < num_wakeup_job_thread; i++) {
            mJobThreadInfo[i].Function = function[i + 1];
            wakeup_bit_pattern |= 1ull << (i + 1);
            sleep_bit_pattern |= 1ull << (i + 33);
        }
        sceKernelSetEventFlag(mSyncThreadEventFlag, wakeup_bit_pattern);
        (this->*function[0])(0);
        sceKernelWaitEventFlag(mSyncThreadEventFlag, sleep_bit_pattern, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_PAT, nullptr, nullptr);
    }
}

inline void nPhysics::System::main_thread_function() {
    for (;;) {
        ::sceKernelWaitEventFlag(mSyncThreadEventFlag, 1ul, SCE_KERNEL_EVF_WAITMODE_OR | SCE_KERNEL_EVF_WAITMODE_CLEAR_PAT, nullptr, nullptr);
        if (mExitThread) {
            break;
        }
        simulation((::sMain::mpInstance)->getDeltaTime() / (::sMain::mpInstance)->getFps());
        ::sceKernelSetEventFlag(mSyncThreadEventFlag, 0x100000000ul);
    }
}

