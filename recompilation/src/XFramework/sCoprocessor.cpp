// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include "sCoprocessor.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sCoprocessor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCoprocessor::MyDTI sCoprocessor::DTI("sCoprocessor", &::cSystem::DTI, 16728ul, 0u, 0u);

sCoprocessor* sCoprocessor::mpInstance;

MtObject* sCoprocessor::MyDTI::newInstance() const {
    return new (16u) sCoprocessor;
}

void* sCoprocessor::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sCoprocessor::DTI)->memAlloc(sz, align, sCoprocessor::DTI.mID);
}

sCoprocessor::sCoprocessor() {
    sCoprocessor::mpInstance = this;
}

sCoprocessor::QUEUE_WORK32* sCoprocessor::getCoprocessorJob(sCoprocessor::QUEUE_KIND kind) {
    if (kind == QUEUE_DRAW) {
        if (mCoprocessorDrawQueueReadPt == mCoprocessorDrawQueueWritePt) {
            return nullptr;
        }
    } else if (kind == QUEUE_FRAME) {
        if (mCoprocessorFrameQueueReadPt == mCoprocessorFrameQueueWritePt) {
            return nullptr;
        }
    }
    
    lock();
    
    QUEUE_WORK32* pjob = nullptr;
    switch (kind) {
    case QUEUE_DRAW:
        if (mCoprocessorDrawQueueWritePt > mCoprocessorDrawQueueReadPt) {
            pjob = &mCoprocessorDrawQueue[mCoprocessorDrawQueueReadPt++];
        }
        break;
    case QUEUE_FRAME:
        if (mCoprocessorFrameQueueWritePt > mCoprocessorFrameQueueReadPt) {
            pjob = &mCoprocessorFrameQueue[mCoprocessorFrameQueueReadPt++];
        }
        break;
    default:
        break;
    }
    
    unlock();
    
    return pjob;
}

u32 sCoprocessor::coprocessorLoop(sCoprocessor::COPROCESSOR_THREAD* ph) {
    while (!ph->exit) {
        QUEUE_WORK32* pqueue = nullptr;
        if (ph->queue_id != QUEUE_INITIALIZE) {
            pqueue = getCoprocessorJob(static_cast<QUEUE_KIND>(ph->queue_id));
        }
        if (pqueue == nullptr) {
            sceKernelUsleep(1000);
            continue;
        }
        CO_FUNC pfunc = pqueue->pfunc;
        pqueue->pfunc = nullptr;
        if (pfunc != nullptr) {
            pfunc(pqueue->ptr, pqueue->size);
        }
        // workaround
        if (ph->queue_id == QUEUE_DRAW) {
            sceAtomicDecrement32(&mDrawSyncQueue);
        } else if (ph->queue_id == QUEUE_FRAME) {
            sceAtomicDecrement32(&mFrameSyncQueue);
        }
    }
    return 0;
}

sCoprocessor::~sCoprocessor() {
    return;
}

void sCoprocessor::begin() {
}

void sCoprocessor::move() {
}

void sCoprocessor::end() {
}

void sCoprocessor::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sCoprocessor::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

const MtDTI& sCoprocessor::getDTI() const {
    return sCoprocessor::DTI;
}

