// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <libnetctl.h>
#include <libsysmodule.h>
#include <net.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetCore.h"
#include "MtNetAchievement.h"
#include "MtNetContext.h"
#include "MtNetDevice.h"
#include "MtNetMediator.h"
#include "MtNetObject.h"
#include "MtNetPS4PsnContext.h"
#include "MtNetPS4PsnSocket.h"
#include "MtNetRanking.h"
#include "MtNetSocket.h"
#include "MtNetUtilityPS4.h"
#include "MtProfiler.h"
#include "MtSynchronize.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_party.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void MtNetCore::onGuideInviteAccepted(s32 user_index, void* data_ptr) {
    if (MtNetMediator::mpInstance != nullptr) {
        MtNetMediator::mpInstance->acceptNpInvitation(static_cast<SceNpSessionInvitationEventParam*>(data_ptr));
    }
}

__attribute__((weak)) void MtNetCore::onGuideAppShutdown() {
}

MtNetCore::MtNetCore(void* param) {
    DDON_STUB("MtNetCore::MtNetCore")
    /* stub */
}

__attribute__((noinline)) MtNetCore::~MtNetCore() {
    DDON_STUB("MtNetCore::~MtNetCore")
    /* stub */
}

void MtNetCore::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

void MtNetCore::addDependency(MtNetObject* obj) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    MtNetObject* * p0_0 = &mpDependObject[0];
    for (s32 i = 0; i <= 3; p0_0 += 1, i += 1) {
        if ((*p0_0) == nullptr) {
            *p0_0 = obj;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void MtNetCore::removeDependency(MtNetObject* obj) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    MtNetObject* * p0_0 = &mpDependObject[0];
    for (s32 i = 0; i <= 3; p0_0 += 1, i += 1) {
        if (obj == (*p0_0)) {
            *p0_0 = nullptr;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void MtNetCore::addContext(MtNetContext* context) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    s32 i = 0;
    for (MtNetContext* * p0_8 = MtNetCore::mpContext; i <= 3; i += 1, p0_8 += 1) {
        if ((*p0_8) == nullptr) {
            *p0_8 = context;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void MtNetCore::removeContext(MtNetContext* context) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        mLockCount = mLockCount + 1;
    }
    s32 i = 0;
    for (MtNetContext* * p0_8 = MtNetCore::mpContext; i <= 3; i += 1, p0_8 += 1) {
        if (context == (*p0_8)) {
            *p0_8 = nullptr;
            break;
        }
    }
    if (mIsThreadSafe) {
        mLockCount = mLockCount - 1;
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

__attribute__((weak)) void MtNetCore::move() {
    DDON_STUB("MtNetCore::move")
    /* stub */
}

void MtNetCore::reset() {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        clearFatal();
    } else {
        clearFatal();
    }
}

__attribute__((weak)) MtNetContext* MtNetCore::newContext(s32 user_index, s32 service, u32 service_option) {
    DDON_STUB("MtNetCore::newContext")
    return nullptr;
}

__attribute__((weak)) MtNetSocket* MtNetCore::newSocket(s32 socket_lib, s32 socket_type, u32 socket_option) {
    DDON_STUB("MtNetCore::newSocket")
    return nullptr;
}

MtNetRanking* MtNetCore::newRanking(MtNetContext* context) {
    return new (16u) MtNetRanking(context);
}

__attribute__((weak)) void MtNetCore::nativeConstructor(void* param) {
    DDON_STUB("MtNetCore::nativeConstructor")
    /* stub */
}

__attribute__((weak)) void MtNetCore::nativeDestructor() {
    DDON_STUB("MtNetCore::nativeDestructor")
    /* stub */
}

__attribute__((weak)) void MtNetCore::nativeMove() {
    DDON_STUB("MtNetCore::nativeMove")
    /* stub */
}

__attribute__((weak)) void MtNetCore::netCtlCallback(int event_type, void* arg_ptr) {
    DDON_STUB("MtNetCore::netCtlCallback")
    /* stub */
}

void MtNetCore::npStateCallback(SceUserServiceUserId user_id, SceNpState np_state, SceNpId* np_id_ptr, void* arg_ptr) {
    (MtNetMediator::mpInstance)->MtNetMediator::setPsnUsrInfo(user_id, np_state, np_id_ptr);
}

void MtNetCore::npPresenceCallback(const SceNpOnlineId* online_id_ptr, SceNpGamePresenceStatus status, void* arg_ptr) {
    (MtNetMediator::mpInstance)->MtNetMediator::setPresenceCanUse(*online_id_ptr, status == SCE_NP_GAME_PRESENCE_STATUS_ONLINE);
}

void MtNetCore::npMatchContextCallback(SceNpMatching2ContextId context_id, SceNpMatching2Event event_id, SceNpMatching2EventCause event_cause, int error_code, void* arg_ptr) {
    (MtNetMediator::mpInstance)->MtNetMediator::setNpMatchContextEvent(context_id, event_id, event_cause, error_code);
}

__attribute__((weak)) void MtNetCore::npPartyRoomCallback(SceNpPartyRoomEventType event_type, const void* data_ptr, void* arg_ptr) {
    DDON_STUB("MtNetCore::npPartyRoomCallback")
    /* stub */
}

MtNetCore* MtNetCore::mpInstance;

MtNetContext* MtNetCore::mpContext[4];

