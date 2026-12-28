// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "sAreaHit.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtSynchronize.h"
#include "cAreaHit.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sAreaHit* sAreaHit::mpInstance;

inline sAreaHit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sAreaHit::MyDTI sAreaHit::DTI("sAreaHit", &::cSystem::DTI, 8352ul, 0u, 0u);

MtObject* sAreaHit::MyDTI::newInstance() const {
    return new (16u) sAreaHit;
}

void* sAreaHit::operator new(size_t sz, u32 align) {
    return sAreaHit::getAllocator()->memAlloc(sz, align, sAreaHit::DTI.getID());
}

sAreaHit::sAreaHit() {
    sAreaHit::mpInstance = this;
    mUID = 0;
    mbPause = false;
    mbParallel = false;
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mLength = 0;
    mArray.mBufsiz = 0;
    memset(static_cast<void*>(&mAHPointer[0]), 0, 8288ul);
}

sAreaHit::~sAreaHit() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
    sAreaHit::mpInstance = nullptr;
}

void sAreaHit::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

MtUI* sAreaHit::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sAreaHit::reset() {
    if (mArray.mLength != 0) {
        u32 v0_0 = mArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mArray.mpArray[i0_3];
                v1_0 = mArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    }
    mArray.mpArray = nullptr;
    mArray.mBufsiz = 0;
    mArray.mLength = 0;
    void* t0 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(16384ul, 16u);
    memset(t0, 0, 16384ul);
    memcpy(t0, static_cast<const void*>(mArray.mpArray), static_cast<size_t>(mArray.mLength) * 8);
    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray.mpArray));
    mArray.mpArray = static_cast<MtObject* *>(t0);
    mArray.mBufsiz = 2048;
    mUID = 0;
}

void sAreaHit::areaReset() {
    for (u32 i = 0; i < mArray.length(); i++) {
        if (mArray[i] == nullptr) {
            mArray.erase(i);
            i--;
        }
        cAreaHit* pAreaHit = static_cast<cAreaHit*>(mArray[i]);
        if (!pAreaHit->mbFix) {
            delete pAreaHit;
            mArray.erase(i);
            i--;
        }
    }
}

void sAreaHit::move() {
    if (sMain::getInstance()->isPause()) {
        return;
    }
    if (mbPause) {
        return;
    }
    u32 num_ah = 0;
    for (u32 i = 0; i < mArray.length(); i++) {
        cAreaHit* p = static_cast<cAreaHit*>(mArray[i]);
        if (p && p->isEnable()) {
            if (isParallel()) {
                mAHPointer[num_ah] = p;
                num_ah++;
            } else {
                p->move();
            }
        }
    }
    if (isParallel() && num_ah) {
        u32 thread_num = sMain::getInstance()->getJobThreadNum();
        u32 div_num = num_ah / thread_num;
        cAreaHit** p_ah = mAHPointer;
        for (u32 ui = 0; ui < thread_num; ui++) {
            mJobInfo[ui].ah_array = p_ah;
            if (ui == thread_num - 1) {
                mJobInfo[ui].array_num = num_ah;
            } else {
                mJobInfo[ui].array_num = div_num;
                num_ah -= div_num;
                p_ah += div_num;
            }
            sMain::getInstance()->addJob(this, static_cast<MT_MFUNC64>(&sAreaHit::moveJob), reinterpret_cast<u64>(&mJobInfo[ui]));
        }
        sMain::getInstance()->executeJob(sMain::JOB_DYNAMICPTR);
    }
}

cAreaHit* sAreaHit::create(AREAHIT_SHAPE_TYPE_ENUM shape, MtObject* pOwner) {
    cAreaHit* phit = static_cast<cAreaHit*>(cAreaHit::DTI.newInstance());
    if (phit != nullptr) {
        phit->setup(shape, pOwner);
        lock();
        phit->mUID = ++mUID;
        mArray.add(phit);
        unlock();
    }
    return phit;
}

void sAreaHit::release(cAreaHit* p) {
    if (p == nullptr) {
        return;
    }
    lock();
    if (mArray.find(p) != -1 && !p->mbFix) {
        p->setEnable(false);
        mArray.erase(p);
        delete p;
    }
    unlock();
}

void sAreaHit::moveJob(uintptr move) {
    MoveJob* p_move = reinterpret_cast<MoveJob*>(move);
    u32 ii = 0;
    if (p_move->array_num != 0) {
        do {
            p_move->ah_array[ii]->move();
            ii += 1u;
        } while (ii < p_move->array_num);
    }
}

void sAreaHit::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    u32 i = 0;
    if (mArray.mLength != 0) {
        do {
            if (mArray.mpArray[i] != nullptr) {
                if (static_cast<cAreaHit*>(mArray.mpArray[i])->isEnable()) {
                    static_cast<cAreaHit*>(mArray.mpArray[i])->applyWorldOffset(offset, absolute_offset);
                }
            }
            i += 1u;
        } while (i < mArray.mLength);
    }
}

f32 sAreaHit::yaw(const MtVector3& vec) {
    return atan2f(vec.x, vec.z);
}

const MtDTI& sAreaHit::getDTI() const {
    return sAreaHit::DTI;
}

