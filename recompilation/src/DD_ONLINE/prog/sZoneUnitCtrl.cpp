// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sZoneUnitCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cZoneLayout.h"
#include "cZoneListenerMulti.h"
#include "cZoneUnitCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nZoneUnitCtrl.h"
#include "../../XFramework/rZone.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sZoneUnitCtrl::getDTI() const {
    return sZoneUnitCtrl::DTI;
}

void* sZoneUnitCtrl::operator new(size_t sz, u32 align) {
    return sZoneUnitCtrl::getAllocator()->memAlloc(sz, align, sZoneUnitCtrl::DTI.getID());
}

sZoneUnitCtrl::sZoneUnitCtrl() {
    DDON_STUB("sZoneUnitCtrl::sZoneUnitCtrl")
    /* stub */
}

__attribute__((noinline)) sZoneUnitCtrl::~sZoneUnitCtrl() {
    DDON_STUB("sZoneUnitCtrl::~sZoneUnitCtrl")
    /* stub */
}

__attribute__((weak)) void sZoneUnitCtrl::move() {
    MtVector3 pos;
    aStage* p_stage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (p_stage == nullptr) {
        return;
    }
    bool is_ok = p_stage->getLoadPos(pos);
    if (!is_ok) {
        return;
    }
    // workaround
    __builtin_memcpy(&mDisableType, &mReqDisableType, sizeof(mDisableType));
    __builtin_memset(&mReqDisableType, 0, sizeof(mReqDisableType));
    for (u32 i = 0; i < ZONE_UNIT_CTRL_TYPE_NUM; ++i) {
        cZoneUnitCtrl* p_ctrl = &mUnitCtrl.elems[i];
        p_ctrl->initZoneUnitCtrl(pos, static_cast<ZONE_UNIT_CTRL_TYPE>(i), cZoneUnitCtrl::CKZONE_TYPE_OM);
    }
}

void sZoneUnitCtrl::reset() {
    releaseZoneUnitCtrlAll();
}

__attribute__((weak)) u32 sZoneUnitCtrl::addZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type, rZone* pZone, const MtVector3& pos) {
    DDON_STUB("sZoneUnitCtrl::addZoneUnitCtrl")
    return {};
}

__attribute__((weak)) void sZoneUnitCtrl::eraseZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type, u32 handle) {
    DDON_STUB("sZoneUnitCtrl::eraseZoneUnitCtrl")
    /* stub */
}

__attribute__((weak)) void sZoneUnitCtrl::releaseZoneUnitCtrlAll() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mZoneStack.elems[0].releaseZoneAll();
    mUnitCtrl.elems[0].clearZoneUnitCtrl();
    mZoneStack.elems[1].releaseZoneAll();
    mUnitCtrl.elems[1].clearZoneUnitCtrl();
    mZoneStack.elems[2].releaseZoneAll();
    mUnitCtrl.elems[2].clearZoneUnitCtrl();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) cZoneMultiStack* sZoneUnitCtrl::getZoneStack(ZONE_UNIT_CTRL_TYPE type) {
    DDON_STUB("sZoneUnitCtrl::getZoneStack")
    return nullptr;
}

__attribute__((weak)) cZoneUnitCtrl* sZoneUnitCtrl::getZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type) {
    DDON_STUB("sZoneUnitCtrl::getZoneUnitCtrl")
    return nullptr;
}

__attribute__((weak)) bool sZoneUnitCtrl::checkZone(cZoneMultiListener& dst, ZONE_UNIT_CTRL_TYPE type) {
    DDON_STUB("sZoneUnitCtrl::checkZone")
    return {};
}

__attribute__((weak)) bool sZoneUnitCtrl::isDisableZoneCtrlType(ZONE_UNIT_CTRL_TYPE type) const {
    DDON_STUB("sZoneUnitCtrl::isDisableZoneCtrlType")
    return {};
}

__attribute__((weak)) void sZoneUnitCtrl::reqZoneCtrlDisable(ZONE_UNIT_CTRL_TYPE type) {
    DDON_STUB("sZoneUnitCtrl::reqZoneCtrlDisable")
    /* stub */
}

void sZoneUnitCtrl::updateZoneContactHandle() {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mZoneStack.elems[2].updateZoneContactInfo();
    mZoneStack.elems[0].updateZoneContactInfo();
    mZoneStack.elems[1].updateZoneContactInfo();
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

inline sZoneUnitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sZoneUnitCtrl::MyDTI sZoneUnitCtrl::DTI("sZoneUnitCtrl", &::cSystem::DTI, 272ul, 0u, 0u);

sZoneUnitCtrl* sZoneUnitCtrl::mpInstance;

__attribute__((weak)) MtObject* sZoneUnitCtrl::MyDTI::newInstance() const {
    DDON_STUB("sZoneUnitCtrl::MyDTI::newInstance")
    return nullptr;
}

