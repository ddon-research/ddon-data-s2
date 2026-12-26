// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <kernel.h>
#include <stdlib.h>
#include <string.h>
#include "sMain.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPerformance.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "../MT/MtSynchronize.h"
#include "cResource.h"
#include "cSystem.h"
#include "cUnitPtr.h"
#include "nSyncPoint.h"
#include "sApp.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sMain::getDTI() const {
    return sMain::DTI;
}

sMain::sMain() : mDelayJobSemaphore(0, MAX_DELAY_JOB, "sMain::DelayJob") {
    mThreadSafe = true;
    sMain::mpInstance = this;
    mFinalize = false;
    MtDTI::init();
    checkCPUCaps();
    mPrevCounter = 0;
    mIdealCounter = 0;
    mRealCounter = 0;
    mDelayFrame = 0.0f;
    mDelayJobThreadNum = 0;
    mDelayJobWritePt = 1;
    mDelayJobReadPt = 1;
    mExit = false;
    mJobNum = 0;
    mFps = 60.0f;
    mMaxFps = 3000.0f;
    mFrameWait = false;
    mMainThreadID = ::scePthreadSelf();
    mFrameTimer = 0;
    mStartTime = 0;
    mTimer = 0;
    mSkip = 0;
    mPause = false;
    mPauseBefore = false;
    mDeltaTime = 1.0f;
    mInitJobThread = false;
    mDeltaTimeBorder = 100.0f;
    mDeltaTimeLimite = 16.0f;
    mJobThreadNum = mCPULogicalProcessorNum <= 6 ? mCPULogicalProcessorNum : 6;
    if (mJobThreadNum > 3) {
        mJobThreadNum--;
    }
    mNextJobThreadNum = mJobThreadNum;
    memset(mJobThread, 0, sizeof(mJobThread));
    memset(mDelayJobThread, 0, sizeof(mDelayJobThread));
    createDelayJobThread(mCPULogicalProcessorNum);
    PROCESS* pWk = &mProcess;
    memset(pWk, 0, sizeof(*pWk));
    pWk->perf.initialize(false);
    if (sApp::getInstance() != nullptr) {
        sApp::getInstance()->addIntItem(64, MtProperty(this, MtProperty::TYPE_U32, "JobThread", (MT_MFUNC)&sMain::getNextJobThreadNum, (MT_MFUNC)&sMain::setJobThreadNum, MtProperty::ATTR_DYNAMIC, nullptr, nullptr), 1, mCPULogicalProcessorNum, nullptr, 0);
    }
    resetTimer();
}

sMain::~sMain() {
    final();
    mpInstance = nullptr;
}

void sMain::move() {
    mJobThreadNum = mNextJobThreadNum;
    if (mPause && mSkip != 0) {
        --mSkip;
    } else {
        mSkip = 0;
    }
    mPauseBefore = mSkip != 0 ? false : mPause;
    getPerfomance();
    mProcess.perf.sample(true);
    s64 fc = mProcess.perf.getPerformanceInfo().ticks_per_sec;
    s64 pc = mProcess.perf.getPerformanceCounter().getLastTicks();
    if (mPrevCounter == 0 || mPrevCounter > pc) {
        mPrevCounter = pc;
    }
    mTimer = (pc - mStartTime) * 1000 / fc;
    if (mTimer > 0xFFFFFFFFFFFFFFull) {
        mTimer -= 0xFFFFFFFFFFFFFFull;
    }
    mFrameTimer = static_cast<u32>(mTimer * static_cast<s64>(mFps) / 1000);
    mRealCounter += static_cast<s64>(static_cast<f64>(pc - mPrevCounter) * mFps);
    mPrevCounter = pc;
    f32 NewDeltaTime;
    if (mFrameWait) {
        while (mRealCounter < mIdealCounter) {
            ::scePthreadYield();
            mProcess.perf.sample(false);
            pc = mProcess.perf.getPerformanceCounter().getLastTicks();
            mRealCounter += static_cast<s64>(static_cast<f64>(pc - mPrevCounter) * mFps);
            mPrevCounter = pc;
        }
        mIdealCounter += fc;
        NewDeltaTime = 1.0f;
        if (mRealCounter > mIdealCounter) {
            mRealCounter = mIdealCounter;
        }
    } else {
        NewDeltaTime = static_cast<f32>(static_cast<f64>(mRealCounter - mIdealCounter) / static_cast<f64>(fc));
        f32 mindt = mFps / mMaxFps;
        f32 wait = 1000.0f / mFps * (mindt - NewDeltaTime);
        if (wait >= 2.0f) {
            ::sceKernelUsleep((static_cast<u32>(wait) - 1) * 1000);
        }
        while (mindt > NewDeltaTime) {
            mProcess.perf.sample(false);
            pc = mProcess.perf.getPerformanceCounter().getLastTicks();
            mRealCounter += static_cast<s64>(static_cast<f64>(pc - mPrevCounter) * mFps);
            mPrevCounter = pc;
            NewDeltaTime = static_cast<f32>(static_cast<f64>(mRealCounter - mIdealCounter) / static_cast<f64>(fc));
        }
        if (NewDeltaTime < 0.0f) {
            NewDeltaTime = 0.0f;
        }
        if (NewDeltaTime > mDeltaTimeBorder) {
            mDelayFrame += NewDeltaTime - 1.0f;
            mIdealCounter = mRealCounter;
            NewDeltaTime = 1.0f;
        }
        const f32 DeltaTimeLimite = mDeltaTimeLimite > 1.0f ? mDeltaTimeLimite : 1.0f;
        if (NewDeltaTime > DeltaTimeLimite) {
            NewDeltaTime = DeltaTimeLimite;
        }
        mIdealCounter += static_cast<s64>(static_cast<f64>(fc) * NewDeltaTime);
    }
    mDeltaTime = NewDeltaTime;
    nSyncPoint::cSyncPointDefinition syncPoint(nSyncPoint::SP_FRAME_ENTRY);
    cUnitPtrHolder::getInstance().update();
}

bool sMain::close() {
    return true;
}

void sMain::exit() {
    mExit = true;
}

void sMain::final() {
    if (mFinalize) {
        return;
    }
    mFinalize = true;
    s32 ret = 0;
    for (u32 i = 0; i < mDelayJobThreadNum; i++) {
        mDelayJobThread[i].exit = true;
    }
    mDelayJobSemaphore.release(mDelayJobThreadNum);
    for (u32 i = 0; i < mDelayJobThreadNum; i++) {
        ret = scePthreadJoin(mDelayJobThread[i].thread_id, nullptr);
    }
    u32 send_bit = 0;
    for (u32 i = 1; i < MAX_JOBTHREAD; i++) {
        mJobThread[i].exit = true;
        send_bit |= 1 << (i * EVENTFLAG_USEBIT_NUM + JOBTHREAD_EVENTLAG_WAKEUP);
    }
    ret = sceKernelSetEventFlag(mJobThreadEventFlag, send_bit);
    const u64 wait_bit = send_bit << JOBTHREAD_EVENTLAG_SLEEP;
    ret = sceKernelWaitEventFlag(mJobThreadEventFlag, wait_bit, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_ALL, nullptr, nullptr);
    for (u32 i = 1; i < MAX_JOBTHREAD; i++) {
        ret = scePthreadJoin(mJobThread[i].thread_id, nullptr);
    }
    ret = sceKernelDeleteEventFlag(mJobThreadEventFlag);
}

void sMain::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mFps", &mFps, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mActualFps", &mActualFps, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxFps", &mMaxFps, 256u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mFrameWait", reinterpret_cast<MT_MFUNC>(&::sMain::isFrameWait), reinterpret_cast<MT_MFUNC>(&::sMain::setFrameWait), 384u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTimer", &mTimer, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrameTimer", &mFrameTimer, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTime", reinterpret_cast<MT_MFUNC>(&::sMain::getDeltaTime), reinterpret_cast<MT_MFUNC>(&::sMain::setDeltaTime), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTimeLimite", &mDeltaTimeLimite, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTimeBorder", &mDeltaTimeBorder, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayFrame", &mDelayFrame, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mPause", reinterpret_cast<MT_MFUNC>(&::sMain::isPausePrivate), reinterpret_cast<MT_MFUNC>(&::sMain::setPausePrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ResetFrame", static_cast<MT_MFUNC>(&::sMain::resetFrame), 10u);
    s << MtProperty(static_cast<MtObject*>(this), "ResetTimer", static_cast<MT_MFUNC>(&::sMain::resetTimer), 10u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mJobThreadNum", reinterpret_cast<MT_MFUNC>(&::sMain::getNextJobThreadNum), reinterpret_cast<MT_MFUNC>(&::sMain::setJobThreadNum), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDelayJobThreadNum", &mDelayJobThreadNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayJobWritePt", &mDelayJobWritePt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDelayJobReadPt", &mDelayJobReadPt, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBuildVersion", &sMain::mBuildVersion, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCPUCaps", &mCPUCaps, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCPUCoreNum", &mCPUCoreNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCPULogicalProcessorNum", &mCPULogicalProcessorNum, 3u, 0u);
}

MtUI* sMain::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sMain::createMenu(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mPause", reinterpret_cast<MT_MFUNC>(&::sMain::isPausePrivate), reinterpret_cast<MT_MFUNC>(&::sMain::setPausePrivate), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Skip", static_cast<MT_MFUNC>(&::sMain::skip), 10u);
    if ((sApp::mpInstance) != nullptr) {
        (sApp::mpInstance)->createMenu(s);
    }
    s << MtProperty(static_cast<MtObject*>(this), "Exit", static_cast<MT_MFUNC>(&::sMain::exit), 10u);
}

JOBHANDLE sMain::addDelayJob(MtObject* pthis, MT_MFUNC32 pfunc, u32 param) {
    lock();
    JOBHANDLE jobhandle = mDelayJobWritePt++;
    JOB_WORK_PARAM* pjob = &mDelayJob[jobhandle % MAX_DELAY_JOB];
    pjob->pobject = pthis;
    pjob->pfunc32 = pfunc;
    pjob->param32 = param;
    pjob->functype = JOB_FUNCTYPE_32;
    unlock();
    mDelayJobSemaphore.release(1);
    return jobhandle;
}

void sMain::executeJob(sMain::JOB_MODE mode) {
    if (mJobNum != 0) {
        if (!mInitJobThread) {
            createThread();
            mInitJobThread = true;
        }
        mJobPt = 0;
        mJobMode = mode;
        if (mJobNum == 1 || mJobThreadNum == 1) {
            u32 jnum = mJobThreadNum;
            mJobThreadNum = 1;
            jobProc(&mJobThread[0]);
            mJobThreadNum = jnum;
        } else {
            if (mJobThreadNum > 1) {
                setJobSafe(true);
            }
            u64 send_bit = 0;
            s32 ret;
            for (u32 i = 1; i < mJobThreadNum; i++) {
                if (mJobThread[i].active) {
                    send_bit |= 1ull << (i * EVENTFLAG_USEBIT_NUM + JOBTHREAD_EVENTLAG_WAKEUP);
                }
            }
            ret = sceKernelSetEventFlag(mJobThreadEventFlag, send_bit);
            jobProc(&mJobThread[0]);
            const u64 wait_bit = send_bit << JOBTHREAD_EVENTLAG_SLEEP;
            ret = sceKernelWaitEventFlag(mJobThreadEventFlag, wait_bit, SCE_KERNEL_EVF_WAITMODE_AND | SCE_KERNEL_EVF_WAITMODE_CLEAR_ALL, nullptr, nullptr);
            if (mJobThreadNum > 1) {
                setJobSafe(false);
            }
        }
        mJobNum = 0;
    }
}

u32 sMain::getJobThreadIndex() {
    uintptr id = reinterpret_cast<uintptr>(scePthreadSelf());
    if (reinterpret_cast<uintptr>(mMainThreadID) == id) {
        return 0;
    }
    for (u32 i = 0; i < 6; i++) {
        if (reinterpret_cast<uintptr>(mJobThread[i].thread_id) == id) {
            return mJobThread[i].job_index;
        }
    }
    return -1;
}

void sMain::setJobThreadNum(u32 n) {
    u32 t0 = n != 0 ? n : 1u;
    u32 t1 = mCPULogicalProcessorNum;
    u32 t2 = t0 > t1 ? t1 : t0;
    mNextJobThreadNum = t2 <= 6 ? t2 : 6u;
}

u32 sMain::getDelayJobThreadIndex() {
    uintptr id = reinterpret_cast<uintptr>(scePthreadSelf());
    if (reinterpret_cast<uintptr>(mMainThreadID) == id) {
        return 0;
    }
    for (u32 i = 0; i < 6; i++) {
        if (reinterpret_cast<uintptr>(mDelayJobThread[i].thread_id) == id) {
            return mDelayJobThread[i].job_index;
        }
    }
    return -1;
}

void sMain::setFrameWait(bool f) {
    mFrameWait = f;
    mIdealCounter = mRealCounter;
    mPrevCounter = 0;
    mDeltaTime = 1.0f;
    mDelayFrame = 0.0f;
}

static auto ddon_emit_0x01b9fe60 __attribute__((used)) = &sMain::isFrameWait;

static auto ddon_emit_0x01b9fe70 __attribute__((used)) = &sMain::getDeltaTime;

static auto ddon_emit_0x01b9fe40 __attribute__((used)) = &sMain::setDeltaTime;

void sMain::resetFrame() {
    mIdealCounter = mRealCounter;
    mPrevCounter = 0;
    mDeltaTime = 1.0f;
    mDelayFrame = 0.0f;
}

void sMain::resetTimer() {
    PROCESS* pWk = &mProcess;
    pWk->perf.sample(false);
    mStartTime = pWk->perf.getPerformanceCounter().getLastTicks();
    mTimer = 0;
    mFrameTimer = 0;
}

bool sMain::isPausePrivate() const {
    return mPause;
}

void sMain::setPausePrivate(bool NewValue) {
    mPause = NewValue;
}

bool sMain::save(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeXML(out, "XFramework Scene 1.0", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO);
}

bool sMain::load(MtStream& in) {
    if (in.isReadable()) {
        MtSerializer sz(65536);
        return sz.deserializeXML(in, "XFramework Scene 1.0", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) != nullptr;
    } else {
        return false;
    }
}

bool sMain::saveConfig(MtStream& out) {
    MtSerializer sz(65536);
    return sz.serializeXML(out, "XFramework Config 1.0", static_cast<MtObject*>(this), MtSerializer::MODE_CONFIG, MtSerializer::ENCODING_AUTO);
}

bool sMain::loadConfig(MtStream& in) {
    if (in.isReadable()) {
        MtSerializer sz(65536);
        return sz.deserializeXML(in, "XFramework Config 1.0", static_cast<MtObject*>(this), MtSerializer::MODE_CONFIG, MtSerializer::ENCODING_AUTO) != nullptr;
    } else {
        return false;
    }
}

u32 sMain::getNextJobThreadNum() {
    return mNextJobThreadNum;
}

void sMain::createThread() {
    s32 ret = 0;
    ret = sceKernelCreateEventFlag(&mJobThreadEventFlag, "Thread", SCE_KERNEL_EVF_ATTR_MULTI, 0, nullptr);
    ScePthreadAttr attr;
    ret = scePthreadAttrInit(&attr);
    ret = scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_JOINABLE);
    ret = scePthreadAttrSetinheritsched(&attr, SCE_PTHREAD_EXPLICIT_SCHED);
    ret = scePthreadAttrSetstacksize(&attr, JOB_STACK_SIZE);
    ret = scePthreadAttrSetaffinity(&attr, 0x3e);
    SceKernelSchedParam param;
    param.sched_priority = JOB_PRIORITY;
    ret = scePthreadAttrSetschedparam(&attr, &param);
    for (u32 i = 1; i < MAX_JOBTHREAD; i++) {
        mJobThread[i].job_index = i;
        mJobThread[i].active = false;
        mJobThread[i].exit = false;
        ret = scePthreadCreate(&mJobThread[i].thread_id, &attr, jobHandler, &mJobThread[i], "JobThread");
    }
    ret = scePthreadAttrDestroy(&attr);
    for (u32 i = 1; i < MAX_JOBTHREAD; i++) {
        while (!mJobThread[i].active) {
            scePthreadYield();
        }
    }
}

void sMain::createDelayJobThread(u32 thread_num) {
    if (thread_num > MAX_DELAYJOBTHREAD) {
        thread_num = MAX_DELAYJOBTHREAD;
    }
    mDelayJobThreadNum = thread_num;
    s32 ret = 0;
    ScePthreadAttr attr;
    ret = scePthreadAttrInit(&attr);
    ret = scePthreadAttrSetdetachstate(&attr, SCE_PTHREAD_CREATE_JOINABLE);
    ret = scePthreadAttrSetinheritsched(&attr, SCE_PTHREAD_EXPLICIT_SCHED);
    ret = scePthreadAttrSetstacksize(&attr, DELAY_JOB_STACK_SIZE);
    ret = scePthreadAttrSetaffinity(&attr, 0x3f);
    SceKernelSchedParam param;
    param.sched_priority = DELAY_JOB_PRIORITY;
    ret = scePthreadAttrSetschedparam(&attr, &param);
    for (u32 i = 0; i < mDelayJobThreadNum; i++) {
        mDelayJobThread[i].active = true;
        mDelayJobThread[i].exit = false;
        mDelayJobThread[i].job_index = i;
        ret = scePthreadCreate(&mDelayJobThread[i].thread_id, &attr, delayJobHandler, &mDelayJobThread[i], "DelayJobThread");
    }
    ret = scePthreadAttrDestroy(&attr);
    for (u32 i = 0; i < mDelayJobThreadNum; i++) {
        while (!mDelayJobThread[i].active) {
            sceKernelUsleep(1000);
        }
    }
}

void sMain::freeDefaultMemory() {
    (sApp::mpInstance)->sApp::finalAppInStableMem();
    MtPropertyList::releaseElementPool();
    MtMemory::terminateAllocator();
}

void sMain::initMemory() {
    MtAllocator* t0 = MtMemoryAllocator::getAllocator(cResource::DTI);
    t0->mAttr = MtMemoryAllocator::getAllocator(cResource::DTI)->mAttr | 2;
    MtAllocator* t1 = MtMemoryAllocator::getAllocator(cSystem::DTI);
    t1->mAttr = MtMemoryAllocator::getAllocator(cSystem::DTI)->mAttr | 2;
    MtMemory::mpAllocatorType[7]->mAttr = MtMemory::mpAllocatorType[7]->mAttr | 2;
    (MtString::mpAllocator)->mAttr = (MtString::mpAllocator)->mAttr | 2;
    MtAllocator* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI);
    t2->mAttr = MtMemoryAllocator::getAllocator(MtArray::DTI)->mAttr | 2;
    MtMemory::mpAllocatorType[1]->mAttr = MtMemory::mpAllocatorType[1]->mAttr | 2;
}

void sMain::skip() {
    mSkip = 2;
}

u32 sMain::jobLoop(sMain::JOB_THREAD* ph) {
    // Approximate from the ELF
    ph->active = true;
    const u64 wakeup_bit = 1ul << static_cast<unsigned long>(static_cast<unsigned char>(ph->job_index * 2u) & 63);
    for (const u64 sleep_bit = 1ul << static_cast<unsigned long>(static_cast<unsigned char>((ph->job_index * 2u) + 1u) & 63);;) {
        if (ph->exit) {
            break;
        } else {
            sceKernelWaitEventFlag(mJobThreadEventFlag, wakeup_bit, 33u, static_cast<uint64_t*>(nullptr), static_cast<SceKernelUseconds*>(nullptr));
            sMain::jobProc(ph);
            sceKernelSetEventFlag(mJobThreadEventFlag, sleep_bit);
        }
    }
    return 0;
}

u32 sMain::delayJobLoop(sMain::JOB_THREAD* ph) {
    while (!ph->exit) {
        JOBHANDLE jobhandle = 0;
        JOB_WORK_PARAM* pjob = getDelayJob(&jobhandle);
        if (pjob != nullptr) {
            switch (pjob->functype) {
            case JOB_FUNCTYPE_32: {
                MT_MFUNC32 pfunc32 = pjob->pfunc32;
                pjob->pfunc32 = nullptr;
                if (pfunc32 != nullptr) {
                    (pjob->pobject->*pfunc32)(pjob->param32);
                }
                break;
            }
            case JOB_FUNCTYPE_64: {
                MT_MFUNC64 pfunc64 = pjob->pfunc64;
                pjob->pfunc64 = nullptr;
                if (pfunc64 != nullptr) {
                    (pjob->pobject->*pfunc64)(pjob->param64);
                }
                break;
            }
            }
            pjob->pobject = nullptr;
        } else {
            sceKernelUsleep(1000);
        }
    }
    return 0;
}

void* sMain::jobHandler(void* pthis) {
    sMain::JOB_THREAD* pTh = static_cast<sMain::JOB_THREAD*>(pthis);
    pTh->thread_id = ::scePthreadSelf();
    uintptr ret = static_cast<uintptr>(sMain::getInstance()->jobLoop(pTh));
    ::scePthreadExit(reinterpret_cast<void*>(ret));
}

void* sMain::delayJobHandler(void* pthis) {
    sMain::JOB_THREAD* jt_param = static_cast<sMain::JOB_THREAD*>(pthis);
    jt_param->thread_id = ::scePthreadSelf();
    uintptr ret = static_cast<uintptr>(sMain::getInstance()->delayJobLoop(jt_param));
    ::scePthreadExit(reinterpret_cast<void*>(ret));
}

__attribute__((weak)) void sMain::jobProc(const sMain::JOB_THREAD* ph) {
    DDON_STUB("sMain::jobProc")
    /* stub */
}

sMain::JOB_WORK_PARAM* sMain::getDelayJob(JOBHANDLE* phandle) {
    // Approximate from the ELF
    sceKernelWaitSema(mDelayJobSemaphore.mHandle, 1, static_cast<SceKernelUseconds*>(nullptr));
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        JOBHANDLE jobhandle = mDelayJobReadPt;
        if (mDelayJobWritePt == jobhandle) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (jobhandle < mDelayJobWritePt) {
                mDelayJobReadPt = jobhandle + 1ul;
                *phandle = jobhandle;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return &mDelayJob[jobhandle & 4095ul];
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
        return nullptr;
    } else {
        JOBHANDLE jobhandle = mDelayJobReadPt;
        if (mDelayJobWritePt == jobhandle) {
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        } else {
            if (jobhandle < mDelayJobWritePt) {
                mDelayJobReadPt = jobhandle + 1ul;
                *phandle = jobhandle;
                if (mThreadSafe || (cSystem::mJobSafe)) {
                    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                        abort();
                    }
                }
                return &mDelayJob[jobhandle & 4095ul];
            }
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
        }
        return nullptr;
    }
}

inline sMain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMain::MyDTI sMain::DTI("sMain", &::cSystem::DTI, 0x57AB8ul, 0u, 0u);

sMain* sMain::mpInstance;

MT_CTSTR sMain::mBuildVersion = "MasterRelease PS4 Dec 21 2016 13:39:53";

MtObject* sMain::MyDTI::newInstance() const {
    return new (16u) sMain;
}

inline void sMain::checkCPUCaps() {
    mCPUCaps = 0;
    mCPUCoreNum = 1;
    mCPUHTEnable = false;
    mCPUName[0] = '\0';
    mCPULogicalProcessorNum = MAX_DELAYJOBTHREAD;
    strcpy(mCPUName, "Jaguar");
}

inline void sMain::getPerfomance() {
    PROCESS* pWk = &mProcess;
    pWk->perf.sample(false);
    pWk->mftime = static_cast<f32>(pWk->perf.getAppTime());
    ++pWk->mfrm_ctr;
    if (pWk->mftime - pWk->mltime > 1.0f) {
        pWk->mffps = static_cast<f32>(pWk->mfrm_ctr) / (pWk->mftime - pWk->mltime);
        pWk->mltime = pWk->mftime;
        pWk->mfrm_ctr = 0;
    }
    mActualFps = pWk->mffps;
}

