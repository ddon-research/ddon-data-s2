// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "cUnitPtr.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cUnitPtrHolder::~cUnitPtrHolder() {
    DDON_STUB("cUnitPtrHolder::~cUnitPtrHolder")
    /* stub */
}

__attribute__((weak)) cUnitPtrHolder& cUnitPtrHolder::getInstance() {
    DDON_STUB("cUnitPtrHolder::getInstance")
    __builtin_unreachable();
}

void cUnitPtrHolder::update() {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mBufferCS.mCSection) == 0) {
        for (cUnitPtrBase* p = mpHead;;) {
            if (p == nullptr) {
                break;
            } else {
                p->updatePointer();
                p = p->mpNext;
            }
        }
        if (scePthreadMutexUnlock(&mBufferCS.mCSection) == 0) {
            return;
        }
    }
    abort();
}

