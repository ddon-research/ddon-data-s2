// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "cUnitPtr.h"
#include "../MT/MtSynchronize.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern cUnitPtrHolder elf_mInstance_260cd48 __asm__("_ZL9mInstance") __attribute__((visibility("hidden")));

cUnitPtrHolder::~cUnitPtrHolder() {
}

cUnitPtrHolder& cUnitPtrHolder::getInstance() {
    return elf_mInstance_260cd48;
}

void cUnitPtrHolder::update() {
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

