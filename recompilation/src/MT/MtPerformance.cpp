// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include "MtPerformance.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

s64 MtPerformanceCounter::mFrequency;

MtObject* MtPerformanceCounter::MyDTI::newInstance() const {
    return new (16u) MtPerformanceCounter;
}

MtObject* MtPerformance::MyDTI::newInstance() const {
    return new (16u) MtPerformance;
}

MtObject* MtPerformanceTimer::MyDTI::newInstance() const {
    return new (16) MtPerformanceTimer;
}

void MtPerformanceTimer::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtPerformanceTimer::DTI)->memFree(p_addr);
}

s64 MtPerformanceCounter::getCurrent() {
    return static_cast<s64>(sceKernelReadTsc());
}

s64 MtPerformanceCounter::getFrequency() {
    if ((MtPerformanceCounter::mFrequency) == 0) {
        MtPerformanceCounter::mFrequency = static_cast<s64>(sceKernelGetTscFrequency());
    }
    return MtPerformanceCounter::mFrequency;
}

void MtPerformance::start() {
    s64 t0 = MtPerformanceCounter::mFrequency;
    if (t0 == 0) {
        uint64_t t1 = sceKernelGetTscFrequency();
        MtPerformanceCounter::mFrequency = static_cast<s64>(t1);
        mPerfInfo.ticks_per_sec = MtPerformanceCounter::mFrequency;
        mPerfInfo.secs_per_tick = 1.0 / static_cast<double>(static_cast<long>(t1));
        uint64_t t2 = sceKernelReadTsc();
        mPerfCtr.mPerfTime.last_ticks = static_cast<s64>(t2);
        mPerfCtr.mPerfTime.app_ticks = mPerfCtr.mPerfTime.last_ticks;
        mPerfCtr.mPerfTime.app_d_ticks = 0;
        mPerfCtr.mEndTicks = mPerfCtr.mPerfTime.app_ticks;
        mPerfCtr.mStartTicks = mPerfCtr.mEndTicks;
        mPerfTime.last_time = mPerfInfo.secs_per_tick * static_cast<double>(static_cast<long>(t2));
        mPerfTime.app_time = mPerfTime.last_time;
    } else {
        mPerfInfo.ticks_per_sec = t0;
        mPerfInfo.secs_per_tick = 1.0 / static_cast<double>(t0);
        uint64_t t2 = sceKernelReadTsc();
        mPerfCtr.mPerfTime.last_ticks = static_cast<s64>(t2);
        mPerfCtr.mPerfTime.app_ticks = mPerfCtr.mPerfTime.last_ticks;
        mPerfCtr.mPerfTime.app_d_ticks = 0;
        mPerfCtr.mEndTicks = mPerfCtr.mPerfTime.app_ticks;
        mPerfCtr.mStartTicks = mPerfCtr.mEndTicks;
        mPerfTime.last_time = mPerfInfo.secs_per_tick * static_cast<double>(static_cast<long>(t2));
        mPerfTime.app_time = mPerfTime.last_time;
    }
    mPerfTime.app_d_time = 0.0f;
}

void MtPerformance::peek() {
    // workaround
    auto& t1 = *reinterpret_cast<MtPerformanceCounter::PerfTime*>(reinterpret_cast<char*>(&mPerfCtr) + sizeof(MtObject));
    t1.app_ticks = static_cast<s64>(sceKernelReadTsc());
    t1.app_d_ticks = static_cast<s32>(t1.app_ticks - t1.last_ticks);
    mPerfTime.app_time = static_cast<f64>(t1.app_ticks) * mPerfInfo.secs_per_tick;
    mPerfTime.app_d_time = static_cast<f32>(mPerfTime.app_time - mPerfTime.last_time);
}

void MtPerformanceTimer::start() {
    mPerfTime.last_ticks = static_cast<unsigned int>(sceKernelGetProcessTime() / 1000ul);
    mPerfTime.app_ticks = mPerfTime.last_ticks;
    mPerfTime.app_d_ticks = 0;
    mEndTicks = mPerfTime.app_ticks;
    mStartTicks = mEndTicks;
}

void MtPerformanceTimer::end() {
    uint64_t t0 = sceKernelGetProcessTime();
    mPerfTime.app_ticks = static_cast<unsigned int>(t0 / 1000ul);
    if (mPerfTime.app_ticks < mPerfTime.last_ticks) {
        mPerfTime.app_d_ticks = static_cast<s32>(static_cast<unsigned int>(((t0 / 1000ul) - mPerfTime.last_ticks) + 0xFFFFFFFFul));
    } else {
        mPerfTime.app_d_ticks = static_cast<s32>(static_cast<unsigned int>((t0 / 1000ul) - mPerfTime.last_ticks));
    }
    mPerfTime.last_ticks = mPerfTime.app_ticks;
    mEndTicks = mPerfTime.last_ticks;
}

const MtDTI& MtPerformanceTimer::getDTI() const {
    return MtPerformanceTimer::DTI;
}

const MtDTI& MtPerformance::getDTI() const {
    return MtPerformance::DTI;
}

const MtDTI& MtPerformanceCounter::getDTI() const {
    return MtPerformanceCounter::DTI;
}

inline MtPerformanceCounter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformanceCounter::MyDTI MtPerformanceCounter::DTI("MtPerformanceCounter", &::MtObject::DTI, 48ul, 0u, 0u);

inline MtPerformance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformance::MyDTI MtPerformance::DTI("MtPerformance", &::MtObject::DTI, 96ul, 0u, 0u);

inline MtPerformanceTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformanceTimer::MyDTI MtPerformanceTimer::DTI("MtPerformanceTimer", &::MtObject::DTI, 32ul, 0u, 0u);

inline void* MtPerformanceTimer::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtPerformanceTimer::DTI)->memAlloc(sz, align, ::MtPerformanceTimer::DTI.::MtDTI::getID());
}

