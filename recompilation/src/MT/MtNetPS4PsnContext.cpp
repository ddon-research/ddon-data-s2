// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetPS4PsnContext.h"
#include "MtNetBuffer.h"
#include "MtNetContext.h"
#include "MtNetCore.h"
#include "MtNetDevice.h"
#include "MtNetMediator.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "MtNetSession.h"
#include "MtNetUtilityPS4.h"
#include "MtObject.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#include "MtTime.h"
#include "../generated/shared/_rtc.h"
#include "../generated/shared/np_auth.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_npid.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNet::PS4Psn::Context::~Context() {
    DDON_STUB("MtNet::PS4Psn::Context::~Context")
    /* stub */
}

void MtNet::PS4Psn::Context::createProperty(MtPropertyList& s) {
    this->::MtNetObject::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsStartSucceed", &mIsStartSucceed, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCountry", &mCountry, 0u, 0u);
}

__attribute__((weak)) void MtNet::PS4Psn::Context::move() {
    DDON_STUB("MtNet::PS4Psn::Context::move")
    /* stub */
}

void MtNet::PS4Psn::Context::getUniqueId(MtNetUniqueId* uniq_id) {
    // Approximate from the ELF
    if (uniq_id == nullptr) {
        return;
    }
    if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    *uniq_id = mUniqueId;
    if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

s32 MtNet::PS4Psn::Context::getSignInLevel() const {
    if ((::MtNetMediator::mpInstance)->::MtNetMediator::isSceUserId(mXfUserNo)) {
        SceUserServiceUserId sce_user_id = (::MtNetMediator::mpInstance)->::MtNetMediator::getSceUserId(mXfUserNo);
        SceNpState np_state = (::MtNetMediator::mpInstance)->::MtNetMediator::getPsnUsrNpState(sce_user_id);
        return (np_state == ::SCE_NP_STATE_SIGNED_IN) ? 2 : 1;
    } else {
        return 0;
    }
}

bool MtNet::PS4Psn::Context::isAllowedMultiplay() const {
    return false;
}

bool MtNet::PS4Psn::Context::isIpObtained() const {
    return (::MtNetCore::mpInstance)->mIsIpObtained;
}

bool MtNet::PS4Psn::Context::isPhysicalLink() const {
    return (::MtNetCore::mpInstance)->mIsPhysicalLink;
}

s32 MtNet::PS4Psn::Context::getIpAddressSelfNum() const {
    return 1;
}

__attribute__((weak)) void MtNet::PS4Psn::Context::getIpAddressSelf(s32 index, MtNetIpAddress* address) const {
    DDON_STUB("MtNet::PS4Psn::Context::getIpAddressSelf")
    /* stub */
}

s32 MtNet::PS4Psn::Context::getPhysicalAddressSelfNum() const {
    return 1;
}

__attribute__((weak)) void MtNet::PS4Psn::Context::getPhysicalAddressSelf(s32 index, MtNetPhysicalAddress* address) const {
    DDON_STUB("MtNet::PS4Psn::Context::getPhysicalAddressSelf")
    /* stub */
}

__attribute__((weak)) void MtNet::PS4Psn::Context::setAddressIndex(s32 index) {
}

s32 MtNet::PS4Psn::Context::getAddressIndex() const {
    return 0;
}

s32 MtNet::PS4Psn::Context::getCountry() const {
    return mCountry;
}

MtNetFriendList* MtNet::PS4Psn::Context::getFriendList() {
    return &mFriendList;
}

__attribute__((weak)) bool MtNet::PS4Psn::Context::getTime(MtTime* ntime) {
    DDON_STUB("MtNet::PS4Psn::Context::getTime")
    return {};
}

__attribute__((weak)) s32 MtNet::PS4Psn::Context::moveStart(MtNetRequest* req) {
    DDON_STUB("MtNet::PS4Psn::Context::moveStart")
    return {};
}

s32 MtNet::PS4Psn::Context::moveFinalize(MtNetRequest* req) {
    s32 t0 = req->getPhase();
    if (t0 != 2) {
        if (t0 == 1) {
            if (!(::MtNetMediator::mpInstance)->::MtNetMediator::isPsnUsrTask(mStartSceUserId)) {
                releaseNp();
                req->setPhase(2);
            }
        } else {
            if (t0 == 0) {
                if (!(::MtNetMediator::mpInstance)->mInitParam.mIsPsnMatchingDisuse) {
                    s32 ret = (::MtNetMediator::mpInstance)->::MtNetMediator::termNpMatchContext(mStartSceUserId, *this);
                    if (ret != 0) {
                        req->setPhase(1);
                    }
                    return 0;
                }
                req->setPhase(1);
            }
        }
        return 0;
    } else {
        cbAnsFinalize(req);
        return 1;
    }
}

__attribute__((weak)) void MtNet::PS4Psn::Context::updateFriendList() {
    DDON_STUB("MtNet::PS4Psn::Context::updateFriendList")
    /* stub */
}

__attribute__((weak)) void MtNet::PS4Psn::Context::updateBlockList() {
    DDON_STUB("MtNet::PS4Psn::Context::updateBlockList")
    /* stub */
}

__attribute__((weak)) void MtNet::PS4Psn::Context::releaseNp() {
    DDON_STUB("MtNet::PS4Psn::Context::releaseNp")
    /* stub */
}

__attribute__((weak)) s32 MtNet::PS4Psn::Context::npCountryCode2MtNetCountry(const SceNpCountryCode& cc) {
    DDON_STUB("MtNet::PS4Psn::Context::npCountryCode2MtNetCountry")
    return {};
}

__attribute__((weak)) void MtNet::PS4Psn::Context::webApiNormalPushCallback(int32_t user_ctx_id, int32_t callback_id, const SceNpPeerAddress* to_ptr, const SceNpPeerAddress* from_ptr, const SceNpWebApiPushEventDataType* normal_push_type_ptr, const char* data_ptr, size_t data_size, void* arg_ptr) {
    // workaround
    if (::strcmp("np:service:friendlist:friend", reinterpret_cast<const char*>(normal_push_type_ptr)) == 0) {
        MtNet::PS4Psn::Context* context_ptr = static_cast<MtNet::PS4Psn::Context*>(arg_ptr);
        context_ptr->mFriendUpdateFlag = true;
    } else if (::strcmp("np:service:blocklist", reinterpret_cast<const char*>(normal_push_type_ptr)) == 0) {
        MtNet::PS4Psn::Context* context_ptr = static_cast<MtNet::PS4Psn::Context*>(arg_ptr);
        context_ptr->mBlockUpdateFlag = true;
    }
}

__attribute__((weak)) void MtNet::PS4Psn::Context::webApiServicePushCallback(int32_t user_ctx_id, int32_t callback_id, const char* np_service_name_ptr, SceNpServiceLabel np_service_label, const SceNpPeerAddress* to_ptr, const SceNpPeerAddress* from_ptr, const SceNpWebApiPushEventDataType* service_push_type_ptr, const char* data_ptr, size_t data_size, void* arg_ptr) {
}

