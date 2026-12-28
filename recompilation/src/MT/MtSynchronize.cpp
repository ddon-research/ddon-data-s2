// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <kernel.h>
#include <scetypes.h>
#include <stdlib.h>
#include "MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nWin32Detour::eventFlag::eventFlag() {
    SceInt32 ret = sceKernelCreateEventFlag(&mEventFlag, "ps4Event", SCE_KERNEL_EVF_ATTR_MULTI, 0, nullptr);
}

nWin32Detour::eventFlag::~eventFlag() {
    ::sceKernelDeleteEventFlag(mEventFlag);
}

void nWin32Detour::waitForSingleObject(nWin32Detour::eventFlag& cs) {
    sceKernelWaitEventFlag(cs.mEventFlag, 1ul, 17u, static_cast<uint64_t*>(nullptr), static_cast<SceKernelUseconds*>(nullptr));
}

void nWin32Detour::setEvent(nWin32Detour::eventFlag& cs) {
    sceKernelSetEventFlag(cs.mEventFlag, 1ul);
}

MtCriticalSection::MtCriticalSection() {
    ScePthreadMutexattr attr;
    int ret;
    ret = scePthreadMutexattrInit(&attr);
    if (ret != 0) {
        abort();
    }
    ret = scePthreadMutexattrSettype(&attr, 2);
    if (ret != 0) {
        abort();
    }
    ret = scePthreadMutexInit(&mCSection, &attr, nullptr);
    if (ret != 0) {
        abort();
    }
    ret = scePthreadMutexattrDestroy(&attr);
    if (ret != 0) {
        abort();
    }
}

static __attribute__((used, optnone)) void ddon_emit_0x01a45d20(MtCriticalSection* object) { object->MtCriticalSection::~MtCriticalSection(); }

