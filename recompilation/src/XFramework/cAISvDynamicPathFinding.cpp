// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "cAISvDynamicPathFinding.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cAIPathTrace.h"
#include "cAIService.h"
#include "cResource.h"
#include "sCollision.h"
#include "sMain.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAISvDynamicPathFinding::MyDTI::newInstance() const {
    return new (16u) cAISvDynamicPathFinding;
}

void* cAISvDynamicPathFinding::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cAISvDynamicPathFinding::DTI)->memAlloc(sz, align, cAISvDynamicPathFinding::DTI.mID);
}

cAISvDynamicPathFinding::cAISvDynamicPathFinding() : mParam(0x7fffffffu, 0x3fffffffu, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true) {
    mpDynamicPath = nullptr;
}

cAISvDynamicPathFinding::~cAISvDynamicPathFinding() {
    removePath();
    reset();
}

void cAISvDynamicPathFinding::reset() {
}

void cAISvDynamicPathFinding::move() {
    if (0.0f >= mGroup.mCurrentTime) {
        mGroup.GroupScanning();
        mGroup.mCurrentTime = mGroup.mDeltaTime;
    } else {
        mGroup.mCurrentTime = mGroup.mCurrentTime - (sMain::mpInstance)->mDeltaTime;
    }
}

void cAISvDynamicPathFinding::createProperty(MtPropertyList& s) {
    this->cAIService::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", static_cast<MtObject*>(&mGroup), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpDynamicPath", "resource", static_cast<void*>(&mpDynamicPath), 0u, 0u);
}

MtUI* cAISvDynamicPathFinding::createUI(MtProperty& prop) {
    return this->cAIService::createUI(prop);
}

void cAISvDynamicPathFinding::setTrace(cAIPathTrace* pTrace) {
    if (scePthreadMutexLock(&mCs.mCSection) != 0) {
        abort();
    }
    mGroup.mTrace.addTrace(pTrace);
    if (scePthreadMutexUnlock(&mCs.mCSection) != 0) {
        abort();
    }
}

void cAISvDynamicPathFinding::removeTrace(cAIPathTrace* pTrace) {
    if (scePthreadMutexLock(&mCs.mCSection) != 0) {
        abort();
    }
    mGroup.mTrace.removeTrace(pTrace);
    if (scePthreadMutexUnlock(&mCs.mCSection) != 0) {
        abort();
    }
}

cAISvDynamicPathFinding::GroupManagement::Group* cAISvDynamicPathFinding::getGroupPath(u32 groupNum) {
    if (groupNum < mGroup.mNumberOfGroup) {
        return &mGroup.mpGroup[groupNum];
    } else {
        return nullptr;
    }
}

MtObject* cAISvDynamicPathFinding::GroupManagement::Group::MyDTI::newInstance() const {
    return new (16) cAISvDynamicPathFinding::GroupManagement::Group;
}

MtObject* cAISvDynamicPathFinding::GroupManagement::MyDTI::newInstance() const {
    return new (16) cAISvDynamicPathFinding::GroupManagement;
}

cAISvDynamicPathFinding::GroupManagement::~GroupManagement() {
    if (mpGroup != nullptr) {
        delete[] mpGroup;
    }
}

cAISvDynamicPathFinding::GroupManagement::Group::~Group() {
    if (mpVertex != nullptr) {
        MtMemoryAllocator::getAllocator(cAISvDynamicPathFinding::DTI)->memFree(static_cast<void*>(mpVertex));
    }
    if (mpUnitIndex == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cAISvDynamicPathFinding::DTI)->memFree(static_cast<void*>(mpUnitIndex));
}

void cAISvDynamicPathFinding::GroupManagement::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mRange", reinterpret_cast<MT_MFUNC>(&::cAISvDynamicPathFinding::GroupManagement::getRange), reinterpret_cast<MT_MFUNC>(&::cAISvDynamicPathFinding::GroupManagement::setRange), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mDeltaTime", &mDeltaTime, 0u, 0u);
}

static auto ddon_emit_0x01b6b760 __attribute__((used)) = &cAISvDynamicPathFinding::GroupManagement::getRange;

static auto ddon_emit_0x01b6b770 __attribute__((used)) = &cAISvDynamicPathFinding::GroupManagement::setRange;

__attribute__((weak)) bool cAISvDynamicPathFinding::GroupManagement::GroupScanning() {
    DDON_STUB("cAISvDynamicPathFinding::GroupManagement::GroupScanning")
    return {};
}

bool cAISvDynamicPathFinding::GroupManagement::MergeToPos() {
    u32 v0_1 = mUnit.mNumberOfUnit;
    if (mAttribute) {
        if (v0_1 == 0) {
            return false;
        } else {
            unsigned int i0_2 = 0;
            for (UnitManagement::Unit* p0_3 = mUnit.mpUnits;;) {
                if (p0_3->mAttribute == 1) {
                    if (((((p0_3->mpUnit->mPos.x - p0_3->mPrevPos.x) * (p0_3->mpUnit->mPos.x - p0_3->mPrevPos.x)) + ((p0_3->mpUnit->mPos.y - p0_3->mPrevPos.y) * (p0_3->mpUnit->mPos.y - p0_3->mPrevPos.y))) + ((p0_3->mpUnit->mPos.z - p0_3->mPrevPos.z) * (p0_3->mpUnit->mPos.z - p0_3->mPrevPos.z))) > 1.0000001e-6f) {
                        return true;
                    }
                }
                if ((i0_2 + 1u) < v0_1) {
                    i0_2 += 1u;
                    p0_3 += 1;
                } else {
                    break;
                }
            }
        }
    } else {
        if (v0_1 == 0) {
            return false;
        } else {
            unsigned int i3_2 = 0;
            for (UnitManagement::Unit* p3_3 = mUnit.mpUnits;;) {
                if (((((p3_3->mpUnit->mPos.x - p3_3->mPrevPos.x) * (p3_3->mpUnit->mPos.x - p3_3->mPrevPos.x)) + ((p3_3->mpUnit->mPos.y - p3_3->mPrevPos.y) * (p3_3->mpUnit->mPos.y - p3_3->mPrevPos.y))) + ((p3_3->mpUnit->mPos.z - p3_3->mPrevPos.z) * (p3_3->mpUnit->mPos.z - p3_3->mPrevPos.z))) > 1.0000001e-6f) {
                    return true;
                } else {
                    if ((i3_2 + 1u) < v0_1) {
                        i3_2 += 1u;
                        p3_3 += 1;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cAISvDynamicPathFinding::GroupManagement::GrahamScanning(cAISvDynamicPathFinding::GroupManagement::Group* pGroup, u32 axis, MtVector3* vertex, u32 num) {
    DDON_STUB("cAISvDynamicPathFinding::GroupManagement::GrahamScanning")
    /* stub */
}

MtObject* cAISvDynamicPathFinding::UnitManagement::Unit::MyDTI::newInstance() const {
    return new (16u) cAISvDynamicPathFinding::UnitManagement::Unit;
}

MtObject* cAISvDynamicPathFinding::UnitManagement::MyDTI::newInstance() const {
    return new (16u) cAISvDynamicPathFinding::UnitManagement;
}

cAISvDynamicPathFinding::UnitManagement::~UnitManagement() {
    delete[] mpUnits;
}

MtObject* cAISvDynamicPathFinding::TraceManagement::Trace::MyDTI::newInstance() const {
    return new (16u) cAISvDynamicPathFinding::TraceManagement::Trace;
}

MtObject* cAISvDynamicPathFinding::TraceManagement::MyDTI::newInstance() const {
    return new (16u) cAISvDynamicPathFinding::TraceManagement;
}

cAISvDynamicPathFinding::TraceManagement::~TraceManagement() {
    delete[] mpTrace;
}

void cAISvDynamicPathFinding::TraceManagement::addTrace(cAIPathTrace* pTrace) {
    for (u32 i = 0; i < mNumberOfTrace; i++) {
        if (mpTrace[i].mpAddr == pTrace) {
            return;
        }
    }
    
    u32 num = mNumberOfTrace + 1;
    Trace* pTraces = new (16u) Trace[num];
    
    for (u32 i = 0; i < mNumberOfTrace; i++) {
        pTraces[i].mpAddr = mpTrace[i].mpAddr;
    }
    
    pTraces[mNumberOfTrace].mpAddr = pTrace;
    mNumberOfTrace++;
    
    if (mpTrace != nullptr) {
        delete[] mpTrace;
    }
    
    mpTrace = pTraces;
}

void cAISvDynamicPathFinding::TraceManagement::removeTrace(cAIPathTrace* pTrace) {
    u32 index;
    for (index = 0; index < mNumberOfTrace; ++index) {
        if (mpTrace[index].mpAddr == pTrace) {
            break;
        }
    }
    if (index >= mNumberOfTrace) {
        return;
    }
    
    u32 num = mNumberOfTrace - 1;
    if (num == 0) {
        mNumberOfTrace = 0;
        if (mpTrace != nullptr) {
            delete[] mpTrace;
            mpTrace = nullptr;
        }
        return;
    }
    
    Trace* pTraces = new (16u) Trace[num];
    index = 0;
    for (u32 i = 0; i < mNumberOfTrace; ++i) {
        if (mpTrace[i].mpAddr != pTrace) {
            pTraces[index++].mpAddr = mpTrace[i].mpAddr;
        }
    }
    mNumberOfTrace--;
    
    if (mpTrace != nullptr) {
        delete[] mpTrace;
    }
    mpTrace = pTraces;
}

const MtDTI& cAISvDynamicPathFinding::GroupManagement::getDTI() const {
    return cAISvDynamicPathFinding::GroupManagement::DTI;
}

const MtDTI& cAISvDynamicPathFinding::getDTI() const {
    return cAISvDynamicPathFinding::DTI;
}

const MtDTI& cAISvDynamicPathFinding::UnitManagement::getDTI() const {
    return cAISvDynamicPathFinding::UnitManagement::DTI;
}

const MtDTI& cAISvDynamicPathFinding::TraceManagement::getDTI() const {
    return cAISvDynamicPathFinding::TraceManagement::DTI;
}

const MtDTI& cAISvDynamicPathFinding::TraceManagement::Trace::getDTI() const {
    return cAISvDynamicPathFinding::TraceManagement::Trace::DTI;
}

const MtDTI& cAISvDynamicPathFinding::UnitManagement::Unit::getDTI() const {
    return cAISvDynamicPathFinding::UnitManagement::Unit::DTI;
}

const MtDTI& cAISvDynamicPathFinding::GroupManagement::Group::getDTI() const {
    return cAISvDynamicPathFinding::GroupManagement::Group::DTI;
}

inline cAISvDynamicPathFinding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::MyDTI cAISvDynamicPathFinding::DTI("cAISvDynamicPathFinding", &::cAIService::DTI, 448ul, 0u, 0u);

inline cAISvDynamicPathFinding::GroupManagement::Group::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::GroupManagement::Group::MyDTI cAISvDynamicPathFinding::GroupManagement::Group::DTI("cAISvDynamicPathFinding::GroupManagement::Group", &::MtObject::DTI, 80ul, 0u, 0u);

inline cAISvDynamicPathFinding::GroupManagement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::GroupManagement::MyDTI cAISvDynamicPathFinding::GroupManagement::DTI("cAISvDynamicPathFinding::GroupManagement", &::MtObject::DTI, 88ul, 0u, 0u);

inline cAISvDynamicPathFinding::UnitManagement::Unit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::UnitManagement::Unit::MyDTI cAISvDynamicPathFinding::UnitManagement::Unit::DTI("cAISvDynamicPathFinding::UnitManagement::Unit", &::MtObject::DTI, 128ul, 0u, 0u);

inline cAISvDynamicPathFinding::UnitManagement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::UnitManagement::MyDTI cAISvDynamicPathFinding::UnitManagement::DTI("cAISvDynamicPathFinding::UnitManagement", &::MtObject::DTI, 24ul, 0u, 0u);

inline cAISvDynamicPathFinding::TraceManagement::Trace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::TraceManagement::Trace::MyDTI cAISvDynamicPathFinding::TraceManagement::Trace::DTI("cAISvDynamicPathFinding::TraceManagement::Trace", &::MtObject::DTI, 16ul, 0u, 0u);

inline cAISvDynamicPathFinding::TraceManagement::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAISvDynamicPathFinding::TraceManagement::MyDTI cAISvDynamicPathFinding::TraceManagement::DTI("cAISvDynamicPathFinding::TraceManagement", &::MtObject::DTI, 24ul, 0u, 0u);

inline void cAISvDynamicPathFinding::removePath() {
    if (mpDynamicPath != nullptr) {
        // workaround
        reinterpret_cast<cResource*>(mpDynamicPath)->release();
        mpDynamicPath = nullptr;
    }
}

inline cAISvDynamicPathFinding::GroupManagement::GroupManagement() {
    mRange = 50.0f;
    mCurrentTime = 0.0f;
    mDeltaTime = 30.0f;
    mNumberOfGroup = 0;
    mpGroup = nullptr;
    mUpdate = false;
    mRemove = false;
    mAttribute = true;
}

inline void* cAISvDynamicPathFinding::GroupManagement::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::GroupManagement::DTI)->memAlloc(sz, align, ::cAISvDynamicPathFinding::GroupManagement::DTI.::MtDTI::getID());
}

inline void cAISvDynamicPathFinding::GroupManagement::Group::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::GroupManagement::Group::DTI)->memFree(p_addr);
}

inline void* cAISvDynamicPathFinding::GroupManagement::Group::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::GroupManagement::Group::DTI)->memAlloc(sz, align, ::cAISvDynamicPathFinding::GroupManagement::Group::DTI.::MtDTI::getID());
}

inline void cAISvDynamicPathFinding::TraceManagement::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::TraceManagement::DTI)->memFree(p_addr);
}

inline void cAISvDynamicPathFinding::TraceManagement::Trace::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::TraceManagement::Trace::DTI)->memFree(p_addr);
}

inline void* cAISvDynamicPathFinding::TraceManagement::Trace::operator new[](size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(cAISvDynamicPathFinding::TraceManagement::Trace::DTI)->memAlloc(sz, align, cAISvDynamicPathFinding::TraceManagement::Trace::DTI.getID());
}

inline void cAISvDynamicPathFinding::UnitManagement::Unit::operator delete[](void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cAISvDynamicPathFinding::UnitManagement::Unit::DTI)->memFree(p_addr);
}

