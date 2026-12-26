// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "sZoneUnitCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cZoneLayout.h"
#include "cZoneListenerMulti.h"
#include "cZoneUnitCtrl.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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
    if (mpInstance == nullptr) {
        mpInstance = this;
    }
}

sZoneUnitCtrl::~sZoneUnitCtrl() {
    if (mpInstance == this) {
        mpInstance = nullptr;
    }
}

void sZoneUnitCtrl::move() {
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

u32 sZoneUnitCtrl::addZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type, rZone* pZone, const MtVector3& pos) {
    cSystem::cAutoCriticalSection cs(this);
    cZoneMultiStack* p_stack = getZoneStack(type);
    if (p_stack == nullptr) {
        return cZoneLayout::INVALID_HANDLE;
    }
    return p_stack->addZone(pZone, pos);
}

void sZoneUnitCtrl::eraseZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type, u32 handle) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (static_cast<int>(type) > -1) {
        if (static_cast<unsigned int>(type) <= 2) {
            mZoneStack.elems[type].releaseZone(handle);
        }
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sZoneUnitCtrl::releaseZoneUnitCtrlAll() {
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

cZoneMultiStack* sZoneUnitCtrl::getZoneStack(ZONE_UNIT_CTRL_TYPE type) {
    if (static_cast<int>(type) > -1) {
        if (static_cast<unsigned int>(type) <= 2) {
            return &mZoneStack.elems[type];
        }
    }
    return nullptr;
}

cZoneUnitCtrl* sZoneUnitCtrl::getZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE type) {
    if (static_cast<int>(type) > -1) {
        if (static_cast<unsigned int>(type) <= 2) {
            return &mUnitCtrl.elems[type];
        }
    }
    return nullptr;
}

bool sZoneUnitCtrl::checkZone(cZoneMultiListener& dst, ZONE_UNIT_CTRL_TYPE type) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (static_cast<int>(type) > -1) {
        if (static_cast<unsigned int>(type) <= 2) {
            dst.moveMultiListener(&mZoneStack.elems[type]);
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                }
            }
            return true;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    return false;
}

bool sZoneUnitCtrl::isDisableZoneCtrlType(ZONE_UNIT_CTRL_TYPE type) const {
    return this->mDisableType.check(type);
}

void sZoneUnitCtrl::reqZoneCtrlDisable(ZONE_UNIT_CTRL_TYPE type) {
    mReqDisableType.set(type);
}

void sZoneUnitCtrl::updateZoneContactHandle() {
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

MtObject* sZoneUnitCtrl::MyDTI::newInstance() const {
    return new (16u) sZoneUnitCtrl;
}

