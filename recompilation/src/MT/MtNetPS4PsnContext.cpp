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
#include "../generated/shared/error_dialog.h"
#include "../generated/shared/message_dialog.h"
#include "../generated/shared/np_auth.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_npid.h"
#include "../generated/shared/np_webapi.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeleteContext(int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeleteHandle(int32_t, int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeletePushEventFilter(int32_t, int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeleteServicePushEventFilter(int32_t, int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiUnregisterPushEventCallback(int32_t, int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiUnregisterServicePushEventCallback(int32_t, int32_t);
extern "C" int sceRtcGetCurrentNetworkTick(SceRtcTick*);

MtNet::PS4Psn::Context::Context(s32 user_index) : MtNetContext(user_index) {
    mXfUserNo = user_index;
    mStartSceUserId = -1;
    mIsStartSucceed = false;
    mCountry = 0;
    mFriendList.clear();
    mSignInLevel = 0;
    mNpAsyncRequestId = 0;
    memset(&mNpSelfId, 0, sizeof(mNpSelfId));
    mNpParentalControlAge = 0;
    memset(&mNpParentalControlInfo, 0, sizeof(mNpParentalControlInfo));
    mUniqueId.clear();
    mStartTimer = 0;
    mStartProgress = 0;
    mStartProgressShow = 0;
    mWebApiReqCtxPtr = nullptr;
    mWebApiServicePushHandleId = -1;
    mWebApiNormalPushCallbackId = -1;
    mWebApiServicePushCallbackId = -1;
    mFriendUpdateFlag = false;
    mFriendUpdatePhase = 0;
    mFriendUpdateTemp.clear();
    mFriendReqCtxPtr = nullptr;
    mBlockUpdateFlag = false;
    mBlockUpdatePhase = 0;
    mBlockUpdateTemp.clear();
    mBlockReqCtxPtr = nullptr;
}

MtNet::PS4Psn::Context::~Context() {
    beginDestruct();
}

void MtNet::PS4Psn::Context::createProperty(MtPropertyList& s) {
    this->::MtNetObject::createProperty(s);
    s << ::MtProperty(static_cast<MtObject*>(this), "mIsStartSucceed", &mIsStartSucceed, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mCountry", &mCountry, 0u, 0u);
}

void MtNet::PS4Psn::Context::move() {
    beginMove();
    if (!isFatal() && MtNetMediator::getInstance()->isSceUserId(mXfUserNo)) {
        s32 old_level = mSignInLevel;
        s32 new_level = getSignInLevel();
        if (old_level != new_level) {
            MtNetError sign_in_err;
            sign_in_err.mNative = 0;
            sign_in_err.mNo = 0;
            sign_in_err.mCause = 0;
            if (old_level > new_level) {
                sign_in_err.mNo = 0x80000051;
                sign_in_err.mCause = 0;
                sign_in_err.mNative = 0x80000000;
            }
            mSignInLevel = new_level;
            cbNtcSignInChange(new_level, &sign_in_err);
        }
        MtNetSessionInfo session_info;
        MtNetMediator* t0 = MtNetMediator::getInstance();
        if (t0->isInviteAccept(t0->getSceUserId(mXfUserNo), session_info)) {
            cbNtcInviteAccept();
            cbNtcInviteAcceptSucceed(&session_info);
        }
    }
    if (!isFatal() && mIsStartSucceed) {
        MtNetError err;
        s32 t1 = MtNetMediator::getInstance()->getSceUserId(mXfUserNo);
        bool t2 = true;
        if (t1 != mStartSceUserId) {
            err.mNo = 0x8000008a;
            err.mCause = 0;
            err.mNative = 0x80000000;
        } else {
            SceNpState np_state = MtNetMediator::getInstance()->getPsnUsrNpState(t1);
            if (np_state != 2) {
                err.mNo = 0x80000083;
                err.mCause = 0;
                err.mNative = 0x80000000;
            } else {
                t2 = false;
                if (!MtNetMediator::getInstance()->mInitParam.mIsPsnMatchingDisuse) {
                    s32 ctx_err = MtNetMediator::getInstance()->getNpMatchContextError(mStartSceUserId);
                    if (ctx_err != 0) {
                        t2 = true;
                        err.mNo = 0x80000051;
                        err.mCause = 0;
                        err.mNative = ctx_err;
                    }
                }
            }
        }
        if (t2) {
            setFatal(&err);
            MtNetServiceError::mpInstance->add(3, &err, this);
            return;
        }
        updateFriendList();
        updateBlockList();
    }
    endMove();
}

void MtNet::PS4Psn::Context::updateFriendList() {
    if (mFriendUpdateFlag && mFriendUpdatePhase == 0) {
        mFriendUpdateFlag = false;
        mFriendUpdatePhase = 1;
        mFriendUpdateTemp.clear();
    }
    switch (mFriendUpdatePhase) {
    case 1:
        mFriendReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqGetFriendList(this, MtNetMediator::getInstance()->getWebApiUsrContextId(mStartSceUserId), &mNpSelfId.handle, 0);
        mFriendUpdatePhase = 2;
        break;
    case 2: {
        s32 ret;
        MtNet::Utility::PS4::Json::FriendList list;
        if (MtNet::Utility::PS4::WebApi::instancePtr()->pollGetFriendList(mFriendReqCtxPtr, ret, list)) {
            mFriendReqCtxPtr = nullptr;
            if (ret != 0) {
                mFriendUpdatePhase = 0;
                return;
            }
            for (s32 i = 0; i < list.num && i < 500; i++) {
                MtNetUniqueId uniq_id;
                uniq_id.importFrom(MtNetUniqueId::TARGET_PS4_PSN, &list.npIdTbl[i], sizeof(list.npIdTbl[i]));
                mFriendUpdateTemp.add(&uniq_id);
            }
            if (list.total > list.offset + list.rsize) {
                mFriendReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqGetFriendList(this, MtNetMediator::getInstance()->getWebApiUsrContextId(mStartSceUserId), &mNpSelfId.handle, list.offset + list.rsize);
                mFriendUpdatePhase = 2;
            } else {
                mFriendUpdatePhase = 0;
                mFriendList = mFriendUpdateTemp;
                cbNtcFriendListChange(&mFriendList);
            }
        }
        break;
    }
    }
}

void MtNet::PS4Psn::Context::updateBlockList() {
    if (mBlockUpdateFlag && mBlockUpdatePhase == 0) {
        mBlockUpdateFlag = false;
        mBlockUpdatePhase = 1;
        mBlockUpdateTemp.clear();
    }
    switch (mBlockUpdatePhase) {
    case 1:
        mBlockReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqGetBlockList(this, MtNetMediator::getInstance()->getWebApiUsrContextId(mStartSceUserId), &mNpSelfId.handle, 0);
        mBlockUpdatePhase = 2;
        break;
    case 2: {
        s32 ret;
        MtNet::Utility::PS4::Json::BlockList list;
        if (MtNet::Utility::PS4::WebApi::instancePtr()->pollGetBlockList(mBlockReqCtxPtr, ret, list)) {
            mBlockReqCtxPtr = nullptr;
            if (ret != 0) {
                mBlockUpdatePhase = 0;
                return;
            }
            for (s32 i = 0; i < list.num && i < 500; i++) {
                mBlockUpdateTemp.add(list.npIdTbl[i]);
            }
            if (list.total > list.offset + list.rsize) {
                mBlockReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqGetBlockList(this, MtNetMediator::getInstance()->getWebApiUsrContextId(mStartSceUserId), &mNpSelfId.handle, list.offset + list.rsize);
                mBlockUpdatePhase = 2;
            } else {
                mBlockUpdatePhase = 0;
                MtNetMediator::getInstance()->setBlockList(mStartSceUserId, mBlockUpdateTemp);
            }
        }
        break;
    }
    }
}

void MtNet::PS4Psn::Context::getUniqueId(MtNetUniqueId* uniq_id) {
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

void MtNet::PS4Psn::Context::getIpAddressSelf(s32 index, MtNetIpAddress* address) const {
    if (address == nullptr) {
        return;
    }
    *address = (::MtNetCore::mpInstance)->mIpAddress;
}

s32 MtNet::PS4Psn::Context::getPhysicalAddressSelfNum() const {
    return 1;
}

void MtNet::PS4Psn::Context::getPhysicalAddressSelf(s32 index, MtNetPhysicalAddress* address) const {
    if (address == nullptr) {
        return;
    }
    *address = (::MtNetCore::mpInstance)->mPhysicalAddress;
}

void MtNet::PS4Psn::Context::setAddressIndex(s32 index) {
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

bool MtNet::PS4Psn::Context::getTime(MtTime* ntime) {
    if (ntime != nullptr) {
        SceRtcTick tick;
        if (::sceRtcGetCurrentNetworkTick(&tick) != 0) {
            MtTime frame48(::MtTime::getCurrent());
            ntime->mTime = frame48.mTime;
            return false;
        } else {
            ntime->mTime = static_cast<t64>((tick.tick - 0xDCBFFEFF2BC000ul) / 0xF4240ul);
            return true;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) s32 MtNet::PS4Psn::Context::moveStart(MtNetRequest* req) {
    DDON_STUB("MtNet::PS4Psn::Context::moveStart")
    return {};
}

s32 MtNet::PS4Psn::Context::npCountryCode2MtNetCountry(const SceNpCountryCode& cc) {
    s32 ret;
    if (cc.data[0] == 'j' && cc.data[1] == 'p') { ret = 53; }
    else if (cc.data[0] == 'u' && cc.data[1] == 's') { ret = 102; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'a') { ret = 17; }
    else if (cc.data[0] == 't' && cc.data[1] == 'w') { ret = 100; }
    else if (cc.data[0] == 'h' && cc.data[1] == 'k') { ret = 39; }
    else if (cc.data[0] == 'g' && cc.data[1] == 'b') { ret = 35; }
    else if (cc.data[0] == 'i' && cc.data[1] == 'e') { ret = 44; }
    else if (cc.data[0] == 'b' && cc.data[1] == 'e') { ret = 9; }
    else if (cc.data[0] == 'l' && cc.data[1] == 'u') { ret = 62; }
    else if (cc.data[0] == 'n' && cc.data[1] == 'l') { ret = 74; }
    else if (cc.data[0] == 'f' && cc.data[1] == 'r') { ret = 34; }
    else if (cc.data[0] == 'd' && cc.data[1] == 'e') { ret = 24; }
    else if (cc.data[0] == 'a' && cc.data[1] == 't') { ret = 6; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'h') { ret = 18; }
    else if (cc.data[0] == 'i' && cc.data[1] == 't') { ret = 50; }
    else if (cc.data[0] == 'p' && cc.data[1] == 't') { ret = 84; }
    else if (cc.data[0] == 'd' && cc.data[1] == 'k') { ret = 25; }
    else if (cc.data[0] == 'f' && cc.data[1] == 'i') { ret = 32; }
    else if (cc.data[0] == 'n' && cc.data[1] == 'o') { ret = 75; }
    else if (cc.data[0] == 's' && cc.data[1] == 'e') { ret = 90; }
    else if (cc.data[0] == 'a' && cc.data[1] == 'u') { ret = 7; }
    else if (cc.data[0] == 'n' && cc.data[1] == 'z') { ret = 76; }
    else if (cc.data[0] == 'e' && cc.data[1] == 's') { ret = 31; }
    else if (cc.data[0] == 'r' && cc.data[1] == 'u') { ret = 88; }
    else if (cc.data[0] == 'a' && cc.data[1] == 'e') { ret = 2; }
    else if (cc.data[0] == 'z' && cc.data[1] == 'a') { ret = 108; }
    else if (cc.data[0] == 's' && cc.data[1] == 'g') { ret = 91; }
    else if (cc.data[0] == 'k' && cc.data[1] == 'r') { ret = 56; }
    else if (cc.data[0] == 'b' && cc.data[1] == 'g') { ret = 10; }
    else if (cc.data[0] == 'h' && cc.data[1] == 'r') { ret = 41; }
    else if (cc.data[0] == 'r' && cc.data[1] == 'o') { ret = 87; }
    else if (cc.data[0] == 's' && cc.data[1] == 'i') { ret = 92; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'z') { ret = 23; }
    else if (cc.data[0] == 'h' && cc.data[1] == 'u') { ret = 42; }
    else if (cc.data[0] == 'p' && cc.data[1] == 'l') { ret = 82; }
    else if (cc.data[0] == 's' && cc.data[1] == 'k') { ret = 93; }
    else if (cc.data[0] == 't' && cc.data[1] == 'r') { ret = 98; }
    else if (cc.data[0] == 's' && cc.data[1] == 'a') { ret = 89; }
    else if (cc.data[0] == 'b' && cc.data[1] == 'h') { ret = 11; }
    else if (cc.data[0] == 'k' && cc.data[1] == 'w') { ret = 57; }
    else if (cc.data[0] == 'l' && cc.data[1] == 'b') { ret = 59; }
    else if (cc.data[0] == 'o' && cc.data[1] == 'm') { ret = 77; }
    else if (cc.data[0] == 'q' && cc.data[1] == 'a') { ret = 86; }
    else if (cc.data[0] == 'i' && cc.data[1] == 'l') { ret = 45; }
    else if (cc.data[0] == 'm' && cc.data[1] == 't') { ret = 110; }
    else if (cc.data[0] == 'i' && cc.data[1] == 's') { ret = 49; }
    else if (cc.data[0] == 'g' && cc.data[1] == 'r') { ret = 37; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'y') { ret = 111; }
    else if (cc.data[0] == 'i' && cc.data[1] == 'n') { ret = 46; }
    else if (cc.data[0] == 'm' && cc.data[1] == 'x') { ret = 71; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'l') { ret = 19; }
    else if (cc.data[0] == 'p' && cc.data[1] == 'e') { ret = 79; }
    else if (cc.data[0] == 'a' && cc.data[1] == 'r') { ret = 5; }
    else if (cc.data[0] == 'c' && cc.data[1] == 'o') { ret = 21; }
    else if (cc.data[0] == 'b' && cc.data[1] == 'r') { ret = 14; }
    else if (cc.data[0] == 'm' && cc.data[1] == 'y') { ret = 72; }
    else if (cc.data[0] == 'i' && cc.data[1] == 'd') { ret = 43; }
    else if (cc.data[0] == 't' && cc.data[1] == 'h') { ret = 96; }
    else { ret = 1; }
    return ret;
}

void MtNet::PS4Psn::Context::webApiNormalPushCallback(int32_t user_ctx_id, int32_t callback_id, const SceNpPeerAddress* to_ptr, const SceNpPeerAddress* from_ptr, const SceNpWebApiPushEventDataType* normal_push_type_ptr, const char* data_ptr, size_t data_size, void* arg_ptr) {
    // workaround
    if (::strcmp("np:service:friendlist:friend", reinterpret_cast<const char*>(normal_push_type_ptr)) == 0) {
        MtNet::PS4Psn::Context* context_ptr = static_cast<MtNet::PS4Psn::Context*>(arg_ptr);
        context_ptr->mFriendUpdateFlag = true;
    } else if (::strcmp("np:service:blocklist", reinterpret_cast<const char*>(normal_push_type_ptr)) == 0) {
        MtNet::PS4Psn::Context* context_ptr = static_cast<MtNet::PS4Psn::Context*>(arg_ptr);
        context_ptr->mBlockUpdateFlag = true;
    }
}

void MtNet::PS4Psn::Context::webApiServicePushCallback(int32_t user_ctx_id, int32_t callback_id, const char* np_service_name_ptr, SceNpServiceLabel np_service_label, const SceNpPeerAddress* to_ptr, const SceNpPeerAddress* from_ptr, const SceNpWebApiPushEventDataType* service_push_type_ptr, const char* data_ptr, size_t data_size, void* arg_ptr) {
}

void MtNet::PS4Psn::Context::releaseNp() {
    mIsStartSucceed = false;
    if (!(::MtNetMediator::mpInstance)->mInitParam.mIsPsnUserStorageDisuse) {
        (::MtNetMediator::mpInstance)->::MtNetMediator::deleteNpTusContextId(mStartSceUserId);
    }
    MtNetMediator* v0_4 = ::MtNetMediator::mpInstance;
    MtNetMediator* v1_4;
    if (v0_4->mInitParam.mIsPsnTitleStorageDisuse) {
        v1_4 = v0_4;
    } else {
        v0_4->deleteNpTssContextId(mStartSceUserId);
        v1_4 = ::MtNetMediator::mpInstance;
    }
    MtNetMediator* v2_4;
    if (v1_4->mInitParam.mIsPsnRankingDisuse) {
        v2_4 = v1_4;
    } else {
        v1_4->deleteNpScoreContextId(mStartSceUserId);
        v2_4 = ::MtNetMediator::mpInstance;
    }
    int32_t usr_ctx_id = v2_4->getWebApiUsrContextId(mStartSceUserId);
    if (mWebApiServicePushCallbackId > -1) {
        ::sceNpWebApiUnregisterServicePushEventCallback(usr_ctx_id, mWebApiServicePushCallbackId);
        mWebApiServicePushCallbackId = -1;
    }
    if (mWebApiNormalPushCallbackId > -1) {
        ::sceNpWebApiUnregisterPushEventCallback(usr_ctx_id, mWebApiNormalPushCallbackId);
        mWebApiNormalPushCallbackId = -1;
    }
    if (usr_ctx_id > -1) {
        ::sceNpWebApiDeleteContext(usr_ctx_id);
        (::MtNetMediator::mpInstance)->::MtNetMediator::setWebApiUsrContextId(mStartSceUserId, -1);
    }
    int32_t lib_ctx_id = (::MtNetMediator::mpInstance)->::MtNetMediator::getWebApiLibContextId();
    int32_t normal_filter_id = (::MtNetMediator::mpInstance)->::MtNetMediator::getWebApiNormalPushFilterId(mStartSceUserId);
    int32_t t0 = (::MtNetMediator::mpInstance)->::MtNetMediator::getWebApiServicePushFilterId(mStartSceUserId);
    if (t0 > -1) {
        ::sceNpWebApiDeleteServicePushEventFilter(lib_ctx_id, t0);
        (::MtNetMediator::mpInstance)->::MtNetMediator::setWebApiServicePushFilterId(mStartSceUserId, -1);
    }
    if (mWebApiServicePushHandleId > -1) {
        ::sceNpWebApiDeleteHandle(lib_ctx_id, mWebApiServicePushHandleId);
        mWebApiServicePushHandleId = -1;
    }
    if (normal_filter_id > -1) {
        ::sceNpWebApiDeletePushEventFilter(lib_ctx_id, normal_filter_id);
        (::MtNetMediator::mpInstance)->::MtNetMediator::setWebApiNormalPushFilterId(mStartSceUserId, -1);
        return;
    }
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

