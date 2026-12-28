// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <common_dialog.h>
#include <kernel.h>
#include <libsysmodule.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetMediator.h"
#include "MtNetBuffer.h"
#include "MtNetCom.h"
#include "MtNetCore.h"
#include "MtNetObject.h"
#include "MtNetSession.h"
#include "MtNetUtilityPS4.h"
#include "MtString.h"
#include "MtSynchronize.h"
#include "../generated/shared/_rtc.h"
#include "../generated/shared/np_auth.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_matching2.h"
#include "../generated/shared/np_npid.h"
#include "../generated/shared/np_party.h"
#include "../generated/shared/web_browser_dialog.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" int sceNpAuthCreateAsyncRequest(const SceNpAuthCreateAsyncRequestParameter*);
extern "C" int sceNpAuthDeleteRequest(int);
extern "C" int sceNpAuthGetAuthorizationCode(int, const SceNpAuthGetAuthorizationCodeParameter*, SceNpAuthorizationCode*, int*);
extern "C" int sceNpAuthPollAsync(int, int*);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpGetGamePresenceStatus(SceNpOnlineId*, SceNpGamePresenceStatus*);
extern "C" int sceNpUnregisterPlusEventCallback();

MtNetMediator* MtNetMediator::mpInstance;

void MtNetMediator::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

MtNetMediator::MtNetMediator() {
    s32 i;
    s32 ret;
    mpInstance = this;
    memset(&mInitParam, 0, sizeof(mInitParam));
    for (i = 0; i < MAX_NUM_PSN_USER_INFO; i++) {
        mPsnUsrInfoTbl[i].mPsPlusPtr = nullptr;
        mPsnUsrInfoTbl[i].mMatchPtr = nullptr;
        clearPsnUsrInfo(mPsnUsrInfoTbl[i]);
    }
    mLibsslContextId = 0;
    mLibhttpContextId = 0;
    for (s32 j = 0; j < MtNetCom::IPartyPS4::PartyInfo::MAX_NUM_MEMBER; j++) {
        mPartyInfo.mMember[j].clear();
    }
    mPartyInfo.mValidNum = 0;
    mPartyInfo.mIsPrivate = false;
    mWebApiLibContextId = -1;
    ret = sceKernelCreateSema(&mNpMatchSema, "NpMatchSema", 1, 1, 1, nullptr);
}

void MtNetMediator::clearPsnUsrInfo(MtNetMediator::PsnUsrInfo& usr_info) {
    if (usr_info.mPsPlusPtr != nullptr) {
        stopPsPlus(usr_info.mSceUserId);
    }
    if (usr_info.mMatchPtr != nullptr) {
        delete usr_info.mMatchPtr;
        usr_info.mMatchPtr = nullptr;
    }
    usr_info.mIsValid = false;
    usr_info.mSceUserId = 0;
    usr_info.mXfUserNo = 0;
    usr_info.mNpState = SCE_NP_STATE_UNKNOWN;
    memset(&usr_info.mNpId, 0, sizeof(usr_info.mNpId));
    memset(&usr_info.mNpAuthCode, 0, sizeof(usr_info.mNpAuthCode));
    usr_info.mNpAuthIssuer = 0;
    usr_info.mNpAuthAsyncPhase = 0;
    usr_info.mNpAuthAsyncResult = 0;
    usr_info.mNpAuthAsyncRequestId = 0;
    usr_info.mIsChatRestriction = false;
    usr_info.mIsUgcRestriction = false;
    usr_info.mWebApiNormalPushFilterId = -1;
    usr_info.mWebApiServicePushFilterId = -1;
    usr_info.mWebApiUsrContextId = -1;
    usr_info.mNpScoreContextId = 0;
    usr_info.mNpTssContextId = 0;
    usr_info.mNpTusContextId = 0;
    usr_info.mNpTusLastChangedDate.tick = 0;
    usr_info.mNpTusCompChangedDate.tick = 0;
    usr_info.mPresenceCanUse = false;
    usr_info.mPresenceStatusStr = "";
    memset(usr_info.mPresenceDataTbl, 0, sizeof(usr_info.mPresenceDataTbl));
    usr_info.mPresenceDataSize = 0;
    usr_info.mPresenceUpdateFlag = 0;
    usr_info.mPresenceReqCtxPtr = nullptr;
    usr_info.mBrowserIsParamPos = false;
    usr_info.mBrowserParamPosX = 0;
    usr_info.mBrowserParamPosY = 0;
    usr_info.mBrowserParamWidth = 0;
    usr_info.mBrowserParamHeight = 0;
    usr_info.mBrowserParamParts = 0;
    usr_info.mBrowserIsParamCb = false;
    usr_info.mBrowserParamCbStr = "";
    usr_info.mBrowserResultCbStr = "";
    usr_info.mBrowserIsRestrict = false;
    for (s32 i = 0; i < 20; i++) {
        usr_info.mBrowserParamRestrictTbl[i] = "";
    }
    usr_info.mBrowserResultValue = 0;
    usr_info.mBrowserIsOpen = false;
    usr_info.mErrorDialogIsOpen = false;
    usr_info.mProfileDialogIsOpen = false;
    usr_info.mInviteDialogIsOpen = false;
    usr_info.mPlayedWithPhase = 0;
    memset(usr_info.mPlayedWithIdTbl, 0, sizeof(usr_info.mPlayedWithIdTbl));
    usr_info.mPlayedWithIdNum = 0;
    usr_info.mPlayedWithExplain = "";
    usr_info.mPlayedWithReqCtxPtr = nullptr;
    usr_info.mBlockList.mValidNum = 0;
    memset(usr_info.mBlockList.mNpId, 0, sizeof(usr_info.mBlockList.mNpId));
    usr_info.mIsInviteAccept = false;
    memset(&usr_info.mInviteSessionInfo, 0, sizeof(usr_info.mInviteSessionInfo));
    memset(&usr_info.mInviteSessionParam, 0, sizeof(usr_info.mInviteSessionParam));
    usr_info.mInviteSessionParam.mpDefaultName = "";
    usr_info.mInviteSessionParam.mpDefaultStatus = "";
    usr_info.mInviteSessionParam.mpImageData = const_cast<char*>("");
    usr_info.mInviteSessionParam.mpMessageBody = "";
    usr_info.mInnerMessageParam.mpPrgContext = "ネットワーク開始処理中（このメッセージはサンプルです）";
    usr_info.mInnerMessageParam.mpNotSignInContext = "\"PSN\"にサインインしていないため、ネットワークの開始処理に失敗しました。\n（このメッセージはサンプルです）";
    usr_info.mEntitlementReqCtxPtr = nullptr;
    usr_info.mEntitlementId = "";
}

MtNetMediator::~MtNetMediator() {
}

__attribute__((weak)) void MtNetMediator::move() {
    DDON_STUB("MtNetMediator::move")
    /* stub */
}

void MtNetMediator::updatePsnUsrPresence(MtNetMediator::PsnUsrInfo& usr_info) {
    if ((usr_info.mPresenceUpdateFlag & PresenceFlag_Str) != 0 && usr_info.mPresenceReqCtxPtr == nullptr) {
        usr_info.mPresenceReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqSetPresenceGameStatus(this, usr_info.mWebApiUsrContextId, &usr_info.mNpId.handle, &usr_info.mPresenceStatusStr);
        usr_info.mPresenceUpdateFlag &= ~PresenceFlag_Str;
    }
    if ((usr_info.mPresenceUpdateFlag & PresenceFlag_Data) != 0 && usr_info.mPresenceReqCtxPtr == nullptr) {
        usr_info.mPresenceReqCtxPtr = MtNet::Utility::PS4::WebApi::instancePtr()->reqSetPresenceGameData(this, usr_info.mWebApiUsrContextId, &usr_info.mNpId.handle, usr_info.mPresenceDataTbl, usr_info.mPresenceDataSize);
        usr_info.mPresenceUpdateFlag &= ~PresenceFlag_Data;
    }
    if (usr_info.mPresenceReqCtxPtr != nullptr) {
        s32 ret;
        switch (usr_info.mPresenceReqCtxPtr->getReqType()) {
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameStatus:
            if (MtNet::Utility::PS4::WebApi::instancePtr()->pollSetPresenceGameStatus(usr_info.mPresenceReqCtxPtr, ret)) {
                usr_info.mPresenceReqCtxPtr = nullptr;
            }
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameData:
            if (MtNet::Utility::PS4::WebApi::instancePtr()->pollSetPresenceGameData(usr_info.mPresenceReqCtxPtr, ret)) {
                usr_info.mPresenceReqCtxPtr = nullptr;
            }
            break;
        default:
            break;
        }
    }
    if (usr_info.mPresenceReqCtxPtr == nullptr && !usr_info.mPresenceCanUse) {
        usr_info.mPresenceStatusStr = "";
        memset(usr_info.mPresenceDataTbl, 0, sizeof(usr_info.mPresenceDataTbl));
        usr_info.mPresenceDataSize = 0;
        usr_info.mPresenceUpdateFlag = 0;
    }
}

void MtNetMediator::updatePsnUsrBrowser(MtNetMediator::PsnUsrInfo& usr_info) {
    extern SceCommonDialogStatus webBrowserDialogUpdateStatus() __asm__("sceWebBrowserDialogUpdateStatus");
    extern s32 webBrowserDialogGetResult(SceWebBrowserDialogResult*) __asm__("sceWebBrowserDialogGetResult");
    extern s32 webBrowserDialogTerminate() __asm__("sceWebBrowserDialogTerminate");
    if (usr_info.mBrowserIsOpen) {
        SceCommonDialogStatus status = webBrowserDialogUpdateStatus();
        if (status == SCE_COMMON_DIALOG_STATUS_FINISHED) {
            SceWebBrowserDialogResult param;
            memset(&param, 0, sizeof(param));
            SceWebBrowserDialogCallbackResultParam cb_param;
            memset(&cb_param, 0, sizeof(cb_param));
            cb_param.size = sizeof(cb_param);
            param.callbackResultParam = &cb_param;
            s32 ret = webBrowserDialogGetResult(&param);
            if (ret == 0) {
                usr_info.mBrowserResultValue = param.result;
            } else {
                usr_info.mBrowserResultValue = ret;
            }
            if (ret == 0 && param.result == 30) {
                if (param.callbackResultParam->type == 1) {
                    usr_info.mBrowserResultCbStr = param.callbackResultParam->data;
                }
            }
            usr_info.mBrowserIsOpen = false;
            webBrowserDialogTerminate();
            sceSysmoduleUnloadModule(SCE_SYSMODULE_WEB_BROWSER_DIALOG);
        }
    }
}

void MtNetMediator::updatePsnUsrAuthAsync(MtNetMediator::PsnUsrInfo& usr_info) {
    s32 ret;
    int async_result;
    switch (usr_info.mNpAuthAsyncPhase) {
    case 1: {
        SceNpAuthCreateAsyncRequestParameter auth_req_param;
        memset(&auth_req_param, 0, sizeof(auth_req_param));
        auth_req_param.size = sizeof(auth_req_param);
        auth_req_param.cpuAffinityMask = 0x3f;
        auth_req_param.threadPriority = 700;
        ret = ::sceNpAuthCreateAsyncRequest(&auth_req_param);
        if (ret < 0) {
            usr_info.mNpAuthAsyncResult = ret;
            usr_info.mNpAuthAsyncPhase = 0;
            break;
        }
        usr_info.mNpAuthAsyncRequestId = ret;
        memset(&usr_info.mNpAuthGetParam, 0, sizeof(usr_info.mNpAuthGetParam));
        usr_info.mNpAuthGetParam.size = sizeof(usr_info.mNpAuthGetParam);
        usr_info.mNpAuthGetParam.pOnlineId = &usr_info.mNpId.handle;
        usr_info.mNpAuthGetParam.pClientId = &mInitParam.mNpClientId;
        usr_info.mNpAuthGetParam.pScope = "psn:s2s";
        ret = ::sceNpAuthGetAuthorizationCode(usr_info.mNpAuthAsyncRequestId, &usr_info.mNpAuthGetParam, &usr_info.mNpAuthCode, &usr_info.mNpAuthIssuer);
        if (ret < 0) {
            s32 del_ret = ::sceNpAuthDeleteRequest(usr_info.mNpAuthAsyncRequestId);
            usr_info.mNpAuthAsyncRequestId = 0;
            usr_info.mNpAuthAsyncResult = ret;
            usr_info.mNpAuthAsyncPhase = 0;
            break;
        }
        usr_info.mNpAuthAsyncPhase = 2;
        break;
    }
    case 2:
        ret = ::sceNpAuthPollAsync(usr_info.mNpAuthAsyncRequestId, &async_result);
        if (ret < 0) {
            s32 del_ret = ::sceNpAuthDeleteRequest(usr_info.mNpAuthAsyncRequestId);
            usr_info.mNpAuthAsyncRequestId = 0;
            usr_info.mNpAuthAsyncResult = ret;
            usr_info.mNpAuthAsyncPhase = 0;
            break;
        }
        if (ret == 0) {
            s32 del_ret = ::sceNpAuthDeleteRequest(usr_info.mNpAuthAsyncRequestId);
            usr_info.mNpAuthAsyncRequestId = 0;
            if (async_result < 0) {
                usr_info.mNpAuthAsyncResult = async_result;
                usr_info.mNpAuthAsyncPhase = 0;
                break;
            }
            usr_info.mNpAuthAsyncResult = 1;
            usr_info.mNpAuthAsyncPhase = 0;
        }
        break;
    }
}

void MtNetMediator::setLibsslContextId(int id) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mLibsslContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

int MtNetMediator::getLibsslContextId() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    int t0 = mLibsslContextId;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return t0;
}

void MtNetMediator::setLibhttpContextId(int id) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mLibhttpContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

int MtNetMediator::getLibhttpContextId() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    int t0 = mLibhttpContextId;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return t0;
}

void MtNetMediator::addPartyLocalUser(const SceNpPartyJoinedInfo& info) {
    ScopedLock sl(this);
    mPartyInfo.mIsPrivate = info.privateParty;
    mPartyInfo.mValidNum = info.memberNum;
    for (size_t i = 0; i < 8; i++) {
        if (info.memberIds[i] != 0) {
            MtNetCom::IPartyPS4::PartyMemberInfo& pminfo = mPartyInfo.mMember[getPartyMemberIndex(info.memberIds[i])];
            pminfo.mUniqueId.importFrom(MtNetUniqueId::TARGET_PS4_PSN, &info.members[i], sizeof(info.members[i]));
            pminfo.mMemberId = info.memberIds[i];
        }
    }
}

void MtNetMediator::removePartyLocalUser(const SceNpPartyRoomLeftInfo& info) {
    ScopedLock sl(this);
    MtNetCom::IPartyPS4::PartyMemberInfo& pminfo = mPartyInfo.mMember[getPartyMemberIndex(info.memberId)];
    pminfo.clear();
    mPartyInfo.mValidNum--;
    s32 ret;
    SceNpPartyId party_id;
    // workaround
    extern int elf_sceNpPartyGetId(SceNpPartyId*) __asm__("sceNpPartyGetId");
    ret = elf_sceNpPartyGetId(&party_id);
    if (ret != 0) {
        for (s32 i = 0; i < MtNetCom::IPartyPS4::PartyInfo::MAX_NUM_MEMBER; i++) {
            mPartyInfo.mMember[i].clear();
        }
        mPartyInfo.mValidNum = 0;
        mPartyInfo.mIsPrivate = false;
    }
}

void MtNetMediator::addPartyRemoteUser(const SceNpPartyMemberInfo& info) {
    ScopedLock sl(this);
    MtNetCom::IPartyPS4::PartyMemberInfo& pminfo = mPartyInfo.mMember[getPartyMemberIndex(info.memberId)];
    pminfo.mUniqueId.importFrom(MtNetUniqueId::TARGET_PS4_PSN, &info.npId, sizeof(info.npId));
    pminfo.mMemberId = info.memberId;
    mPartyInfo.mValidNum++;
}

void MtNetMediator::removePartyRemoteUser(const SceNpPartyMemberInfo& info) {
    ScopedLock sl(this);
    MtNetCom::IPartyPS4::PartyMemberInfo& pminfo = mPartyInfo.mMember[getPartyMemberIndex(info.memberId)];
    pminfo.clear();
    mPartyInfo.mValidNum--;
}

void MtNetMediator::changePartyLeader(const SceNpPartyMemberInfo& info) {
}

void MtNetMediator::addPsnUsrInfo(SceUserServiceUserId user_id, s32 xf_user_no, SceNpState np_state, const SceNpId& np_id) {
    ScopedLock sl(this);
    for (s32 i = 0; i < MAX_NUM_PSN_USER_INFO; i++) {
        PsnUsrInfo& usr_info = mPsnUsrInfoTbl[i];
        if (!usr_info.mIsValid) {
            clearPsnUsrInfo(usr_info);
            usr_info.mIsValid = true;
            usr_info.mSceUserId = user_id;
            usr_info.mXfUserNo = xf_user_no;
            usr_info.mNpState = np_state;
            usr_info.mNpId = np_id;
            if (!mInitParam.mIsPsnPresenceDisuse) {
                SceNpGamePresenceStatus status;
                ::sceNpGetGamePresenceStatus(&usr_info.mNpId.handle, &status);
                usr_info.mPresenceCanUse = (status == SCE_NP_GAME_PRESENCE_STATUS_ONLINE);
            }
            if (!mInitParam.mIsPsnMatchingDisuse) {
                SceNpMatching2CreateContextParam ctx_param;
                memset(&ctx_param, 0, sizeof(ctx_param));
                ctx_param.npId = &usr_info.mNpId;
                ctx_param.serviceLabel = mInitParam.mNpServiceLabel;
                ctx_param.size = sizeof(ctx_param);
                usr_info.mMatchPtr = new (16u) MtNet::Utility::PS4::Match(user_id, ctx_param);
            }
            break;
        }
    }
}

void MtNetMediator::removePsnUsrInfo(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    clearPsnUsrInfo(usr_info);
}

bool MtNetMediator::isPsnUsrTask(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return false;
    }
    return usr_info.mPresenceReqCtxPtr != nullptr || usr_info.mPlayedWithReqCtxPtr != nullptr || usr_info.mEntitlementReqCtxPtr != nullptr;
}

void MtNetMediator::setPsnUsrInfo(SceUserServiceUserId user_id, SceNpState np_state, const SceNpId* np_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mNpState = np_state;
        if (np_id != nullptr) {
            usr_info.mNpId = *np_id;
        }
    }
}

SceNpState MtNetMediator::getPsnUsrNpState(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    return usr_info.mNpState;
}

SceNpAuthorizationCode& MtNetMediator::getNpAuthCode(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    return usr_info.mNpAuthCode;
}

s32& MtNetMediator::getNpAuthIssuer(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    return usr_info.mNpAuthIssuer;
}

void MtNetMediator::setChatRestriction(SceUserServiceUserId user_id, bool is_restict) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mIsChatRestriction = is_restict;
    }
}

bool MtNetMediator::isChatRestriction(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return false;
    }
    return usr_info.mIsChatRestriction;
}

void MtNetMediator::setUgcRestriction(SceUserServiceUserId user_id, bool is_restict) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mIsUgcRestriction = is_restict;
    }
}

bool MtNetMediator::isUgcRestriction(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return false;
    }
    return usr_info.mIsUgcRestriction;
}

void MtNetMediator::setBlockList(SceUserServiceUserId user_id, MtNet::Utility::PS4::BlockList& blk_list) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        // workaround
        usr_info.mBlockList.mValidNum = blk_list.mValidNum;
        memcpy(usr_info.mBlockList.mNpId, blk_list.mNpId, sizeof(blk_list.mNpId));
    }
}

void MtNetMediator::setWebApiLibContextId(int32_t id) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mWebApiLibContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

int32_t MtNetMediator::getWebApiLibContextId() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    int32_t t0 = mWebApiLibContextId;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
    return t0;
}

void MtNetMediator::setWebApiNormalPushFilterId(SceUserServiceUserId user_id, int32_t id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mWebApiNormalPushFilterId = id;
    }
}

int32_t MtNetMediator::getWebApiNormalPushFilterId(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return -1;
    }
    return usr_info.mWebApiNormalPushFilterId;
}

void MtNetMediator::setWebApiServicePushFilterId(SceUserServiceUserId user_id, int32_t id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mWebApiServicePushFilterId = id;
    }
}

int32_t MtNetMediator::getWebApiServicePushFilterId(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return -1;
    }
    return usr_info.mWebApiServicePushFilterId;
}

void MtNetMediator::setWebApiUsrContextId(SceUserServiceUserId user_id, int32_t id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid) {
        usr_info.mWebApiUsrContextId = id;
    }
}

int32_t MtNetMediator::getWebApiUsrContextId(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return -1;
    }
    return usr_info.mWebApiUsrContextId;
}

void MtNetMediator::setPresenceCanUse(const SceNpOnlineId& np_online_id, bool can_use) {
    MtNetObject::ScopedLock sl(this);
    // workaround
    PsnUsrInfo* t1 = nullptr;
    for (s32 t0 = 0; t0 < MAX_NUM_PSN_USER_INFO; ++t0) {
        if (mPsnUsrInfoTbl[t0].mIsValid && strncmp(mPsnUsrInfoTbl[t0].mNpId.handle.data, np_online_id.data, sizeof(np_online_id.data)) == 0) {
            t1 = &mPsnUsrInfoTbl[t0];
            break;
        }
    }
    if (t1 == nullptr) {
        t1 = &mPsnUsrInfoTbl[MAX_NUM_PSN_USER_INFO - 1];
        clearPsnUsrInfo(*t1);
    }
    PsnUsrInfo& usr_info = *t1;
    if (usr_info.mIsValid) {
        usr_info.mPresenceCanUse = can_use;
    }
}

void MtNetMediator::stopPsPlus(SceUserServiceUserId user_id) {
    ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid && usr_info.mPsPlusPtr != nullptr) {
        s32 num = 0;
        for (s32 i = 0; i < MAX_NUM_PSN_USER_INFO; i++) {
            if (mPsnUsrInfoTbl[i].mIsValid && mPsnUsrInfoTbl[i].mPsPlusPtr != nullptr) {
                num++;
            }
        }
        if (num < 2) {
            ::sceNpUnregisterPlusEventCallback();
        }
        if (usr_info.mPsPlusPtr != nullptr) {
            delete usr_info.mPsPlusPtr;
            usr_info.mPsPlusPtr = nullptr;
        }
    }
}

void MtNetMediator::acceptNpInvitation(SceNpSessionInvitationEventParam* param) {
    ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(param->userId);
    if (usr_info.mIsValid) {
        memset(&usr_info.mInviteSessionInfo, 0, sizeof(usr_info.mInviteSessionInfo));
        if (param->flag & 1) {
            usr_info.mInviteSessionInfo.mIsPrivate = true;
            usr_info.mInviteSessionInfo.mNpInvitationId = param->invitationId;
        }
        usr_info.mInviteSessionInfo.mIsByWeb = true;
        usr_info.mInviteSessionInfo.mNpSessionId = param->sessionId;
        usr_info.mIsInviteAccept = true;
    }
}

bool MtNetMediator::isInviteAccept(SceUserServiceUserId user_id, MtNetSessionInfo& info) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return false;
    }
    if (!usr_info.mIsInviteAccept) {
        return false;
    }
    info = usr_info.mInviteSessionInfo;
    usr_info.mIsInviteAccept = false;
    return true;
}

const MtNetCom::IInnerStringPS4::MessageParam& MtNetMediator::getInnerMessageParam(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    return usr_info.mInnerMessageParam;
}

s32 MtNetMediator::createNpScoreContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    // workaround
    extern int sceNpScoreCreateNpTitleCtx(SceNpServiceLabel, const SceNpId*) __asm__("sceNpScoreCreateNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return static_cast<s32>(0x80960009);
    }
    s32 ret = sceNpScoreCreateNpTitleCtx(label, &usr_info.mNpId);
    if (ret >= 0) {
        deleteNpScoreContextId(user_id);
        usr_info.mNpScoreContextId = ret;
    }
    return ret;
}

void MtNetMediator::deleteNpScoreContextId(SceUserServiceUserId user_id) {
    // workaround
    extern int sceNpScoreDeleteNpTitleCtx(int32_t) __asm__("sceNpScoreDeleteNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid && usr_info.mNpScoreContextId != 0) {
        sceNpScoreDeleteNpTitleCtx(usr_info.mNpScoreContextId);
        usr_info.mNpScoreContextId = 0;
    }
}

int MtNetMediator::getNpScoreContextId(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return 0;
    }
    return usr_info.mNpScoreContextId;
}

s32 MtNetMediator::createNpTssContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    // workaround
    extern int sceNpTssCreateNpTitleCtx(SceNpServiceLabel, const SceNpId*) __asm__("sceNpTssCreateNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return static_cast<s32>(0x80960009);
    }
    s32 ret = sceNpTssCreateNpTitleCtx(label, &usr_info.mNpId);
    if (ret >= 0) {
        deleteNpTssContextId(user_id);
        usr_info.mNpTssContextId = ret;
    }
    return ret;
}

void MtNetMediator::deleteNpTssContextId(SceUserServiceUserId user_id) {
    // workaround
    extern int sceNpTusDeleteNpTitleCtx(int32_t) __asm__("sceNpTusDeleteNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid && usr_info.mNpTssContextId != 0) {
        sceNpTusDeleteNpTitleCtx(usr_info.mNpTssContextId);
        usr_info.mNpTssContextId = 0;
    }
}

s32 MtNetMediator::createNpTusContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    // workaround
    extern int sceNpTusCreateNpTitleCtx(SceNpServiceLabel, const SceNpId*) __asm__("sceNpTusCreateNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid) {
        return static_cast<s32>(0x80960009);
    }
    s32 ret = sceNpTusCreateNpTitleCtx(label, &usr_info.mNpId);
    if (ret >= 0) {
        deleteNpTusContextId(user_id);
        usr_info.mNpTusContextId = ret;
    }
    return ret;
}

void MtNetMediator::deleteNpTusContextId(SceUserServiceUserId user_id) {
    // workaround
    extern int sceNpTusDeleteNpTitleCtx(int32_t) __asm__("sceNpTusDeleteNpTitleCtx");
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (usr_info.mIsValid && usr_info.mNpTusContextId != 0) {
        sceNpTusDeleteNpTitleCtx(usr_info.mNpTusContextId);
        usr_info.mNpTusContextId = 0;
    }
}

static auto ddon_emit_0x00dba250 __attribute__((used)) = &MtNetMediator::getNpScoreGameDataRankThreashold;

s32 MtNetMediator::getNpMatchContextError(SceUserServiceUserId user_id) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid || usr_info.mMatchPtr == nullptr) {
        return static_cast<s32>(0x80960009);
    }
    return usr_info.mMatchPtr->getContextError();
}

s32 MtNetMediator::termNpMatchContext(SceUserServiceUserId user_id, const MtNetObject& owner_obj) {
    MtNetObject::ScopedLock sl(this);
    PsnUsrInfo& usr_info = getPsnUsrInfo(user_id);
    if (!usr_info.mIsValid || usr_info.mMatchPtr == nullptr) {
        return static_cast<s32>(0x80960009);
    }
    return usr_info.mMatchPtr->termContext(owner_obj);
}

void MtNetMediator::setNpMatchContextEvent(SceNpMatching2ContextId context_id, SceNpMatching2Event event_id, SceNpMatching2EventCause event_cause, int error_code) {
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        if (mPsnUsrInfoTbl[0].mIsValid) {
            if (mPsnUsrInfoTbl[0].mMatchPtr != nullptr) {
                mPsnUsrInfoTbl[0].mMatchPtr->setContextEvent(context_id, event_id, event_cause, error_code);
            }
        }
        if (mPsnUsrInfoTbl[1].mIsValid) {
            if (mPsnUsrInfoTbl[1].mMatchPtr != nullptr) {
                mPsnUsrInfoTbl[1].mMatchPtr->setContextEvent(context_id, event_id, event_cause, error_code);
            }
        }
        if (mPsnUsrInfoTbl[2].mIsValid) {
            if (mPsnUsrInfoTbl[2].mMatchPtr != nullptr) {
                mPsnUsrInfoTbl[2].mMatchPtr->setContextEvent(context_id, event_id, event_cause, error_code);
            }
        }
        if (mPsnUsrInfoTbl[3].mIsValid) {
            if (mPsnUsrInfoTbl[3].mMatchPtr != nullptr) {
                mPsnUsrInfoTbl[3].mMatchPtr->setContextEvent(context_id, event_id, event_cause, error_code);
            }
        }
        if (mPsnUsrInfoTbl[4].mIsValid) {
            if (mPsnUsrInfoTbl[4].mMatchPtr != nullptr) {
                mPsnUsrInfoTbl[4].mMatchPtr->setContextEvent(context_id, event_id, event_cause, error_code);
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    }
    abort();
}

s32 MtNetMediator::signalNpMatchSema() {
    return sceKernelSignalSema(mNpMatchSema, 1);
}

s32 MtNetMediator::waitNpMatchSema() {
    return sceKernelWaitSema(mNpMatchSema, 1, static_cast<SceKernelUseconds*>(nullptr));
}

bool MtNetMediator::isSceUserId(s32 xf_user_no) {
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        s32 i = 0;
        bool b2_10;
        for (;;) {
            if (mPsnUsrInfoTbl[i].mIsValid) {
                if (mPsnUsrInfoTbl[i].mXfUserNo == xf_user_no) {
                    b2_10 = true;
                    break;
                }
            }
            if ((i + 1) <= 4) {
                i += 1;
            } else {
                b2_10 = false;
                break;
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return b2_10;
        }
    }
    abort();
}

SceUserServiceUserId MtNetMediator::getSceUserId(s32 xf_user_no) {
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        s32 i = 0;
        SceUserServiceUserId v2_3;
        for (;;) {
            if (mPsnUsrInfoTbl[i].mIsValid) {
                if (mPsnUsrInfoTbl[i].mXfUserNo == xf_user_no) {
                    v2_3 = mPsnUsrInfoTbl[i].mSceUserId;
                    break;
                }
            }
            if ((i + 1) <= 4) {
                i = i + 1;
            } else {
                v2_3 = -1;
                break;
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return v2_3;
        }
    }
    abort();
}

inline s32 MtNetMediator::getPartyMemberIndex(SceNpPartyRoomMemberId member_id) {
    s32 index = (member_id >> 4) & 0xf;
    if (index > 0 && index <= MtNetCom::IPartyPS4::PartyInfo::MAX_NUM_MEMBER) {
        return index - 1;
    }
    return 0;
}

inline MtNetMediator::PsnUsrInfo& MtNetMediator::getPsnUsrInfo(SceUserServiceUserId user_id) {
    for (s32 i = 0; i < MAX_NUM_PSN_USER_INFO; ++i) {
        if (mPsnUsrInfoTbl[i].mIsValid && mPsnUsrInfoTbl[i].mSceUserId == user_id) {
            return mPsnUsrInfoTbl[i];
        }
    }
    clearPsnUsrInfo(mPsnUsrInfoTbl[MAX_NUM_PSN_USER_INFO - 1]);
    return mPsnUsrInfoTbl[MAX_NUM_PSN_USER_INFO - 1];
}

inline MtNetMediator::PsnUsrInfo& MtNetMediator::getPsnUsrInfo(const SceNpOnlineId& np_online_id) {
    // unproven
    for (s32 i = 0; i < MAX_NUM_PSN_USER_INFO; ++i) {
        if (mPsnUsrInfoTbl[i].mIsValid && strncmp(mPsnUsrInfoTbl[i].mNpId.handle.data, np_online_id.data, sizeof(np_online_id.data)) == 0) {
            return mPsnUsrInfoTbl[i];
        }
    }
    clearPsnUsrInfo(mPsnUsrInfoTbl[MAX_NUM_PSN_USER_INFO - 1]);
    return mPsnUsrInfoTbl[MAX_NUM_PSN_USER_INFO - 1];
}

