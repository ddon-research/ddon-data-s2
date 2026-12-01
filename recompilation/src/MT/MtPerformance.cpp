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

const MtDTI& MtPerformance::getDTI() const {
    return MtPerformance::DTI;
}

__attribute__((weak)) void MtPerformance::start() {
    DDON_STUB("MtPerformance::start")
    /* stub */
}

__attribute__((weak)) void MtPerformance::peek() {
    // workaround
    auto& t1 = *reinterpret_cast<MtPerformanceCounter::PerfTime*>(reinterpret_cast<char*>(&mPerfCtr) + sizeof(MtObject));
    t1.app_ticks = static_cast<s64>(sceKernelReadTsc());
    t1.app_d_ticks = static_cast<s32>(t1.app_ticks - t1.last_ticks);
    mPerfTime.app_time = static_cast<f64>(t1.app_ticks) * mPerfInfo.secs_per_tick;
    mPerfTime.app_d_time = static_cast<f32>(mPerfTime.app_time - mPerfTime.last_time);
}

inline MtPerformance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformance::MyDTI MtPerformance::DTI("MtPerformance", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* MtPerformance::MyDTI::newInstance() const {
    return new (16u) MtPerformance;
}

const MtDTI& MtPerformanceCounter::getDTI() const {
    return MtPerformanceCounter::DTI;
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

inline MtPerformanceCounter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformanceCounter::MyDTI MtPerformanceCounter::DTI("MtPerformanceCounter", &::MtObject::DTI, 48ul, 0u, 0u);

s64 MtPerformanceCounter::mFrequency;

MtObject* MtPerformanceCounter::MyDTI::newInstance() const {
    return new (16u) MtPerformanceCounter;
}

const MtDTI& MtPerformanceTimer::getDTI() const {
    return MtPerformanceTimer::DTI;
}

__attribute__((weak)) void MtPerformanceTimer::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(MtPerformanceTimer::DTI)->memFree(p_addr);
}

__attribute__((weak)) void MtPerformanceTimer::start() {
    DDON_STUB("MtPerformanceTimer::start")
    /* stub */
}

__attribute__((weak)) void MtPerformanceTimer::end() {
    DDON_STUB("MtPerformanceTimer::end")
    /* stub */
}

inline MtPerformanceTimer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtPerformanceTimer::MyDTI MtPerformanceTimer::DTI("MtPerformanceTimer", &::MtObject::DTI, 32ul, 0u, 0u);

__attribute__((weak)) MtObject* MtPerformanceTimer::MyDTI::newInstance() const {
    DDON_STUB("MtPerformanceTimer::MyDTI::newInstance")
    return nullptr;
}

