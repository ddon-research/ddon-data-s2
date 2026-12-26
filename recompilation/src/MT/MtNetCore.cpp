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
#include "../generated/shared/np_matching2.h"
#include "../generated/shared/np_party.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void MtNetCore::onGuideInviteAccepted(s32 user_index, void* data_ptr) {
    if (MtNetMediator::mpInstance != nullptr) {
        MtNetMediator::mpInstance->acceptNpInvitation(static_cast<SceNpSessionInvitationEventParam*>(data_ptr));
    }
}

void MtNetCore::onGuideAppShutdown() {
}

MtNetCore::MtNetCore(void* param) {
    mpInstance = this;
    memset(mpDependObject, 0, sizeof(mpDependObject));
    memset(mpContext, 0, sizeof(mpContext));
    new (16u) MtNetServiceError;
    new (16u) MtNetAchievement;
    nativeConstructor(param);
}

MtNetCore::~MtNetCore() {
    nativeDestructor();
    lock();
    for (s32 i = 0; i < MAX_NUM_DEPEND_OBJECT; i++) {
        if (mpDependObject[i] != nullptr) {
            mpDependObject[i] = nullptr;
        }
    }
    unlock();
    if (MtNetAchievement::getInstance() != nullptr) {
        delete MtNetAchievement::getInstance();
    }
    if (MtNetServiceError::getInstance() != nullptr) {
        delete MtNetServiceError::getInstance();
    }
    mpInstance = nullptr;
}

void MtNetCore::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

void MtNetCore::addDependency(MtNetObject* obj) {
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

MtNetContext* MtNetCore::newContext(s32 user_index, s32 service, u32 service_option) {
    if (service == 21) {
        return new (16u) MtNet::PS4Psn::Context(user_index);
    } else {
        return nullptr;
    }
}

MtNetSocket* MtNetCore::newSocket(s32 socket_lib, s32 socket_type, u32 socket_option) {
    if (socket_lib == 8) {
        return new (16u) MtNet::PS4Psn::Socket(socket_type, socket_option);
    } else {
        return nullptr;
    }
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

void MtNetCore::netCtlCallback(int event_type, void* arg_ptr) {
    s32 ret;
    MtNetCore* core_ptr = static_cast<MtNetCore*>(arg_ptr);
    switch (event_type) {
    case SCE_NET_CTL_EVENT_TYPE_DISCONNECTED: {
        s32 err_code;
        sceNetCtlGetResult(event_type, &err_code);
        break;
    }
    case SCE_NET_CTL_EVENT_TYPE_IPOBTAINED: {
        SceNetCtlInfo info;
        SceNetInAddr in_addr;
        ret = sceNetCtlGetInfo(SCE_NET_CTL_INFO_IP_ADDRESS, &info);
        if (ret == 0) {
            sceNetInetPton(SCE_NET_AF_INET, info.ip_address, &in_addr);
            memcpy(core_ptr->mIpAddress.mData, &in_addr, sizeof(core_ptr->mIpAddress.mData));
        }
        break;
    }
    }
    {
        SceNetCtlInfo ctl_info;
        ret = sceNetCtlGetInfo(SCE_NET_CTL_INFO_LINK, &ctl_info);
        if (ret < 0) {
            core_ptr->mIsPhysicalLink = false;
        } else {
            core_ptr->mIsPhysicalLink = ctl_info.link == SCE_NET_CTL_LINK_CONNECTED;
        }
    }
    {
        SceNetCtlInfo ctl_info;
        SceNetInAddr in_addr;
        ret = sceNetCtlGetInfo(SCE_NET_CTL_INFO_IP_ADDRESS, &ctl_info);
        if (ret != 0) {
            core_ptr->mIsIpObtained = false;
        } else {
            sceNetInetPton(SCE_NET_AF_INET, ctl_info.ip_address, &in_addr);
            memcpy(core_ptr->mIpAddress.mData, &in_addr, sizeof(core_ptr->mIpAddress.mData));
            core_ptr->mIsIpObtained = true;
        }
    }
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

