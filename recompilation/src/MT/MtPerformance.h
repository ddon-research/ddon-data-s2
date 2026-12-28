#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtDTI.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class sMain;
class sRender;
class sSound;
namespace via { namespace module { namespace http_patch { class ResultBase; } } }

// Declarations
class MtPerformance;
class MtPerformanceCounter;
class MtPerformanceTimer;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __int64_t = long int;
using f32 = float;
using f64 = double;
using s32 = int;
using s64 = __int64_t;
using size_t = _Sizet;
using u32 = unsigned int;

class MtPerformanceCounter : public MtObject
{
    friend class MtPerformance;
    friend class sMain;
    friend class sRender;
public:
    class MyDTI;
    struct PerfTime;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PerfTime
    {
    public:
        s64 last_ticks;  // offset: 0x0
        s64 app_ticks;  // offset: 0x8
        s32 app_d_ticks;  // offset: 0x10
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    MtPerformanceCounter();
    virtual ~MtPerformanceCounter() {}
    void initialize(bool auto_start);
    void sample();
    void sample(s64);
    void start();
    void peek();
    void end();
    s64 getStartTicks() const;
    s64 getEndTicks() const;
    s64 getLastTicks() const;
    s64 getAppTicks() const;
    s32 getElapsedTicks() const;
    static s64 getCurrent();
    static s64 getFrequency();
private:
    void measurePerf(PerfTime* p_perf);
private:
    PerfTime mPerfTime;  // offset: 0x8
    s64 mStartTicks;  // offset: 0x20
    s64 mEndTicks;  // offset: 0x28
public:
    static MyDTI DTI;
private:
    static s64 mFrequency;
};

class MtPerformanceTimer : public MtObject
{
    friend class sSound;
    friend class via::module::http_patch::ResultBase;
public:
    class MyDTI;
    struct PerfTime;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PerfTime
    {
    public:
        u32 last_ticks;  // offset: 0x0
        u32 app_ticks;  // offset: 0x4
        s32 app_d_ticks;  // offset: 0x8
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    MtPerformanceTimer();
    virtual ~MtPerformanceTimer() {}
    void initialize(bool auto_start);
    void sample();
    void start();
    void peek();
    void end();
    u32 getStartTime() const;
    u32 getEndTime() const;
    u32 getLastTime() const;
    u32 getAppTime() const;
    s32 getElapsedTime() const;
private:
    void measurePerf(PerfTime* p_perf);
    void updateTicks();
private:
    PerfTime mPerfTime;  // offset: 0x8
    u32 mStartTicks;  // offset: 0x14
    u32 mEndTicks;  // offset: 0x18
public:
    static MyDTI DTI;
};

class MtPerformance : public MtObject
{
    friend class sMain;
    friend class sRender;
public:
    class MyDTI;
    struct PerfTime;
    struct PerfInfo;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PerfTime
    {
    public:
        f64 last_time;  // offset: 0x0
        f64 app_time;  // offset: 0x8
        f32 app_d_time;  // offset: 0x10
    };
public:
    struct PerfInfo
    {
    public:
        f64 secs_per_tick;  // offset: 0x0
        s64 ticks_per_sec;  // offset: 0x8
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    MtPerformance();
    virtual ~MtPerformance() {}
    void initialize(bool auto_start);
    void sample(bool update_info);
    void sample(s64, bool);
    void start();
    void peek();
    void end();
    f32 getElapsedTimeSec() const;
    f32 getElapsedTimeMilliSec() const;
    f32 getElapsedTimeMicroSec() const;
    const PerfInfo& getPerformanceInfo() const;
    const MtPerformanceCounter& getPerformanceCounter() const;
    f64 getAppTime() const;
    f64 getLastTime() const;
    void updateInfo();
private:
    void updateInfo(PerfInfo* p_info);
    void measurePerf(PerfTime* p_perf);
private:
    PerfTime mPerfTime;  // offset: 0x8
    MtPerformanceCounter mPerfCtr;  // offset: 0x20
    PerfInfo mPerfInfo;  // offset: 0x50
public:
    static MyDTI DTI;
};

inline void* MtPerformance::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtPerformance::MtPerformance() {
}

inline void* MtPerformanceCounter::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtPerformanceCounter::MtPerformanceCounter() {
}

inline void* MtPerformanceTimer::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtMemoryAllocator.h"

#include <kernel.h>
inline f64 MtPerformance::getAppTime() const {
    // unproven
    return mPerfTime.app_time;
}

inline const MtPerformanceCounter& MtPerformance::getPerformanceCounter() const {
    return mPerfCtr;
}

inline const MtPerformance::PerfInfo& MtPerformance::getPerformanceInfo() const {
    return mPerfInfo;
}

inline void MtPerformance::initialize(bool auto_start) {
    updateInfo(&mPerfInfo);
    mPerfCtr.initialize(false);
    mPerfTime.last_time = static_cast<f64>(mPerfCtr.getLastTicks()) * mPerfInfo.secs_per_tick;
    mPerfTime.app_time = mPerfTime.last_time;
    mPerfTime.app_d_time = 0.0f;
    if (auto_start) {
        start();
    }
}

inline void MtPerformance::measurePerf(MtPerformance::PerfTime* p_perf) {
    // unproven
    p_perf->app_d_time = static_cast<f32>(p_perf->last_time - p_perf->app_time);
    p_perf->app_time = p_perf->last_time;
}

inline void MtPerformance::sample(bool update_info) {
    if (update_info) {
        updateInfo(&mPerfInfo);
    }
    mPerfCtr.sample();
    mPerfTime.last_time = static_cast<f64>(mPerfCtr.getLastTicks()) * mPerfInfo.secs_per_tick;
    measurePerf(&mPerfTime);
}

inline void MtPerformance::updateInfo(MtPerformance::PerfInfo* p_info) {
    // unproven
    p_info->ticks_per_sec = MtPerformanceCounter::getFrequency();
    p_info->secs_per_tick = 1.0 / static_cast<f64>(p_info->ticks_per_sec);
}

inline s64 MtPerformanceCounter::getLastTicks() const {
    return mPerfTime.last_ticks;
}

inline void MtPerformanceCounter::initialize(bool auto_start) {
    mPerfTime.last_ticks = getCurrent();
    mPerfTime.app_ticks = mPerfTime.last_ticks;
    mPerfTime.app_d_ticks = 0;
    mStartTicks = 0;
    mEndTicks = 0;
    if (auto_start) {
        start();
    }
}

inline void MtPerformanceCounter::measurePerf(MtPerformanceCounter::PerfTime* p_perf) {
    // unproven
    p_perf->app_d_ticks = static_cast<s32>(p_perf->last_ticks - p_perf->app_ticks);
    p_perf->app_ticks = p_perf->last_ticks;
}

inline void MtPerformanceCounter::sample() {
    mPerfTime.last_ticks = getCurrent();
    measurePerf(&mPerfTime);
}

inline MtPerformanceTimer::MtPerformanceTimer() {
    // unproven
}

inline u32 MtPerformanceTimer::getAppTime() const {
    return mPerfTime.app_ticks;
}

inline void* MtPerformance::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtPerformance::DTI)->memAlloc(sz, align, ::MtPerformance::DTI.::MtDTI::mID);
}

inline void MtPerformance::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtPerformance::DTI)->memFree(p_addr);
}

inline void* MtPerformanceCounter::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtPerformanceCounter::DTI)->memAlloc(sz, align, ::MtPerformanceCounter::DTI.::MtDTI::mID);
}

inline void MtPerformanceCounter::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtPerformanceCounter::DTI)->memFree(p_addr);
}
