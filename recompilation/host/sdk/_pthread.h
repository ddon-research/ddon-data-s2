// The host stand-in for the PS4 SDK's `<_pthread.h>`, which the units that
// lock a mutex include. It declares only what the units call, spelled as the SDK
// does (`int scePthreadMutexLock(ScePthreadMutex *)`, C linkage), with
// `ScePthreadMutex` written out as the type it names: the reconstruction declares
// `ScePthreadMutex` and `pthread_mutex_t` itself from DWARF (`MtSynchronize.h`:
// `pthread_mutex_t = pthread_mutex*`), and those names are left to it. The
// definitions are the host's. `ScePthreadMutexattr` is the
// SDK's own alias.
// The thread calls (MtThread, nPhysicsSystem) take `ScePthread` written out
// the same way, as the `pthread*` the reconstruction's `pthread_t` names;
// `SceKernelCpumask` is the SDK's `_types.h` alias.
// The SDK's `_pthread.h` includes `pthread.h`, which includes `kernel.h`, so
// a unit that includes `_pthread.h` alone calls the kernel's services too
// (MtNetDevice.cpp's `sceKernelClockGettime`, orbis-clang++ -H); this one
// includes the stand-in `kernel.h` the same way. `scePthreadSelf` has no
// definition, so a program's link traps it by name.
// A thread's creation and its attributes (nPhysics::System, uMovie's sound
// thread) and its yield (sMain) have no definition either. `ScePthreadAttr` is the `pthread_attr*`
// that the reconstruction's own alias names (sDDOMain.h), and `SceKernelSchedParam`
// the `_types.h` alias of `<sched.h>`'s type.
#pragma once

#include <cstddef>
#include <cstdint>
#include <sched.h>

#include "kernel.h"

struct pthread;
struct pthread_attr;
struct pthread_mutex;
struct pthread_mutexattr;
using ScePthreadMutexattr = pthread_mutexattr*;
using ScePthreadAttr = pthread_attr*;
typedef uint64_t SceKernelCpumask;
typedef struct sched_param SceKernelSchedParam;

#define SCE_PTHREAD_CREATE_JOINABLE 0
#define SCE_PTHREAD_EXPLICIT_SCHED 0

extern "C" {
int scePthreadMutexLock(pthread_mutex** mutex);
int scePthreadMutexTrylock(pthread_mutex** mutex);
int scePthreadMutexUnlock(pthread_mutex** mutex);
int scePthreadMutexInit(pthread_mutex** mutex, const ScePthreadMutexattr* attr, const char* name);
int scePthreadMutexDestroy(pthread_mutex** mutex);
int scePthreadMutexattrInit(ScePthreadMutexattr* attr);
int scePthreadMutexattrSettype(ScePthreadMutexattr* attr, int type);
int scePthreadMutexattrDestroy(ScePthreadMutexattr* attr);
int scePthreadAttrInit(ScePthreadAttr* attr);
int scePthreadAttrDestroy(ScePthreadAttr* attr);
int scePthreadAttrSetstacksize(ScePthreadAttr* attr, size_t stackSize);
int scePthreadAttrSetdetachstate(ScePthreadAttr* attr, int state);
int scePthreadAttrSetinheritsched(ScePthreadAttr* attr, int inheritSched);
int scePthreadAttrSetschedparam(ScePthreadAttr* attr, const SceKernelSchedParam* param);
int scePthreadAttrSetaffinity(ScePthreadAttr* attr, const SceKernelCpumask mask);
int scePthreadCreate(pthread** thread, const ScePthreadAttr* attr, void* (*entry)(void*), void* arg,
                     const char* name);
int scePthreadCancel(pthread* thread);
int scePthreadSetprio(pthread* thread, int prio);
int scePthreadSetaffinity(pthread* thread, const SceKernelCpumask mask);
int scePthreadJoin(pthread* thread, void** value);
[[noreturn]] void scePthreadExit(void* value);
pthread* scePthreadSelf(void);
void scePthreadYield(void);
}
