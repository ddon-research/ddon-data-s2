// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtNetMediator::MtNetMediator() {
    DDON_STUB("MtNetMediator::MtNetMediator")
    /* stub */
}

__attribute__((noinline)) MtNetMediator::~MtNetMediator() {
    DDON_STUB("MtNetMediator::~MtNetMediator")
    /* stub */
}

void MtNetMediator::createProperty(MtPropertyList& s) {
    this->MtNetObject::createProperty(s);
}

__attribute__((weak)) void MtNetMediator::move() {
    DDON_STUB("MtNetMediator::move")
    /* stub */
}

void MtNetMediator::setLibsslContextId(int id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mLibsslContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) int MtNetMediator::getLibsslContextId() {
    DDON_STUB("MtNetMediator::getLibsslContextId")
    return {};
}

void MtNetMediator::setLibhttpContextId(int id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mLibhttpContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) int MtNetMediator::getLibhttpContextId() {
    DDON_STUB("MtNetMediator::getLibhttpContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::addPartyLocalUser(const SceNpPartyJoinedInfo& info) {
    DDON_STUB("MtNetMediator::addPartyLocalUser")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::removePartyLocalUser(const SceNpPartyRoomLeftInfo& info) {
    DDON_STUB("MtNetMediator::removePartyLocalUser")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::addPartyRemoteUser(const SceNpPartyMemberInfo& info) {
    DDON_STUB("MtNetMediator::addPartyRemoteUser")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::removePartyRemoteUser(const SceNpPartyMemberInfo& info) {
    DDON_STUB("MtNetMediator::removePartyRemoteUser")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::changePartyLeader(const SceNpPartyMemberInfo& info) {
}

__attribute__((weak)) void MtNetMediator::addPsnUsrInfo(SceUserServiceUserId user_id, s32 xf_user_no, SceNpState np_state, const SceNpId& np_id) {
    DDON_STUB("MtNetMediator::addPsnUsrInfo")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::removePsnUsrInfo(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::removePsnUsrInfo")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::setPsnUsrInfo(SceUserServiceUserId user_id, SceNpState np_state, const SceNpId* np_id) {
    DDON_STUB("MtNetMediator::setPsnUsrInfo")
    /* stub */
}

SceNpState MtNetMediator::getPsnUsrNpState(SceUserServiceUserId user_id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        int i0_0 = 0;
        int v2_0;
        for (;;) {
            if (mPsnUsrInfoTbl[i0_0].mIsValid) {
                if (mPsnUsrInfoTbl[i0_0].mSceUserId == user_id) {
                    v2_0 = i0_0;
                    break;
                }
            }
            if ((i0_0 + 1) <= 4) {
                i0_0 = i0_0 + 1;
            } else {
                clearPsnUsrInfo(mPsnUsrInfoTbl[4]);
                v2_0 = 4;
                break;
            }
        }
        SceNpState t0 = mPsnUsrInfoTbl[v2_0].mNpState;
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return t0;
        }
    }
    abort();
}

__attribute__((weak)) bool MtNetMediator::isPsnUsrTask(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::isPsnUsrTask")
    return {};
}

SceNpAuthorizationCode& MtNetMediator::getNpAuthCode(SceUserServiceUserId user_id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        int i0_3 = 0;
        int v2_3;
        for (;;) {
            if (mPsnUsrInfoTbl[i0_3].mIsValid) {
                if (mPsnUsrInfoTbl[i0_3].mSceUserId == user_id) {
                    v2_3 = i0_3;
                    break;
                }
            }
            if ((i0_3 + 1) <= 4) {
                i0_3 = i0_3 + 1;
            } else {
                clearPsnUsrInfo(mPsnUsrInfoTbl[4]);
                v2_3 = 4;
                break;
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return mPsnUsrInfoTbl[v2_3].mNpAuthCode;
        }
    }
    abort();
}

s32& MtNetMediator::getNpAuthIssuer(SceUserServiceUserId user_id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        int i0_3 = 0;
        int v2_3;
        for (;;) {
            if (mPsnUsrInfoTbl[i0_3].mIsValid) {
                if (mPsnUsrInfoTbl[i0_3].mSceUserId == user_id) {
                    v2_3 = i0_3;
                    break;
                }
            }
            if ((i0_3 + 1) <= 4) {
                i0_3 = i0_3 + 1;
            } else {
                clearPsnUsrInfo(mPsnUsrInfoTbl[4]);
                v2_3 = 4;
                break;
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return mPsnUsrInfoTbl[v2_3].mNpAuthIssuer;
        }
    }
    abort();
}

__attribute__((weak)) void MtNetMediator::setChatRestriction(SceUserServiceUserId user_id, bool is_restict) {
    DDON_STUB("MtNetMediator::setChatRestriction")
    /* stub */
}

__attribute__((weak)) bool MtNetMediator::isChatRestriction(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::isChatRestriction")
    return {};
}

__attribute__((weak)) void MtNetMediator::setUgcRestriction(SceUserServiceUserId user_id, bool is_restict) {
    DDON_STUB("MtNetMediator::setUgcRestriction")
    /* stub */
}

__attribute__((weak)) bool MtNetMediator::isUgcRestriction(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::isUgcRestriction")
    return {};
}

__attribute__((weak)) void MtNetMediator::setBlockList(SceUserServiceUserId user_id, MtNet::Utility::PS4::BlockList& blk_list) {
    DDON_STUB("MtNetMediator::setBlockList")
    /* stub */
}

void MtNetMediator::setWebApiLibContextId(int32_t id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
    mWebApiLibContextId = id;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) int32_t MtNetMediator::getWebApiLibContextId() {
    DDON_STUB("MtNetMediator::getWebApiLibContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::setWebApiNormalPushFilterId(SceUserServiceUserId user_id, int32_t id) {
    DDON_STUB("MtNetMediator::setWebApiNormalPushFilterId")
    /* stub */
}

__attribute__((weak)) int32_t MtNetMediator::getWebApiNormalPushFilterId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::getWebApiNormalPushFilterId")
    return {};
}

__attribute__((weak)) void MtNetMediator::setWebApiServicePushFilterId(SceUserServiceUserId user_id, int32_t id) {
    DDON_STUB("MtNetMediator::setWebApiServicePushFilterId")
    /* stub */
}

__attribute__((weak)) int32_t MtNetMediator::getWebApiServicePushFilterId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::getWebApiServicePushFilterId")
    return {};
}

__attribute__((weak)) void MtNetMediator::setWebApiUsrContextId(SceUserServiceUserId user_id, int32_t id) {
    DDON_STUB("MtNetMediator::setWebApiUsrContextId")
    /* stub */
}

__attribute__((weak)) int32_t MtNetMediator::getWebApiUsrContextId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::getWebApiUsrContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::setPresenceCanUse(const SceNpOnlineId& np_online_id, bool can_use) {
    DDON_STUB("MtNetMediator::setPresenceCanUse")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::stopPsPlus(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::stopPsPlus")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::acceptNpInvitation(SceNpSessionInvitationEventParam* param) {
    DDON_STUB("MtNetMediator::acceptNpInvitation")
    /* stub */
}

__attribute__((weak)) bool MtNetMediator::isInviteAccept(SceUserServiceUserId user_id, MtNetSessionInfo& info) {
    DDON_STUB("MtNetMediator::isInviteAccept")
    return {};
}

const MtNetCom::IInnerStringPS4::MessageParam& MtNetMediator::getInnerMessageParam(SceUserServiceUserId user_id) {
    // Approximate from the ELF
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        int i0_3 = 0;
        int v2_3;
        for (;;) {
            if (mPsnUsrInfoTbl[i0_3].mIsValid) {
                if (mPsnUsrInfoTbl[i0_3].mSceUserId == user_id) {
                    v2_3 = i0_3;
                    break;
                }
            }
            if ((i0_3 + 1) <= 4) {
                i0_3 = i0_3 + 1;
            } else {
                clearPsnUsrInfo(mPsnUsrInfoTbl[4]);
                v2_3 = 4;
                break;
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return mPsnUsrInfoTbl[v2_3].mInnerMessageParam;
        }
    }
    abort();
}

__attribute__((weak)) s32 MtNetMediator::createNpScoreContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    DDON_STUB("MtNetMediator::createNpScoreContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::deleteNpScoreContextId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::deleteNpScoreContextId")
    /* stub */
}

__attribute__((weak)) int MtNetMediator::getNpScoreContextId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::getNpScoreContextId")
    return {};
}

static auto ddon_emit_0x00dba250 __attribute__((used)) = &MtNetMediator::getNpScoreGameDataRankThreashold;

__attribute__((weak)) s32 MtNetMediator::createNpTssContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    DDON_STUB("MtNetMediator::createNpTssContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::deleteNpTssContextId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::deleteNpTssContextId")
    /* stub */
}

__attribute__((weak)) s32 MtNetMediator::createNpTusContextId(SceUserServiceUserId user_id, SceNpServiceLabel label) {
    DDON_STUB("MtNetMediator::createNpTusContextId")
    return {};
}

__attribute__((weak)) void MtNetMediator::deleteNpTusContextId(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::deleteNpTusContextId")
    /* stub */
}

__attribute__((weak)) s32 MtNetMediator::getNpMatchContextError(SceUserServiceUserId user_id) {
    DDON_STUB("MtNetMediator::getNpMatchContextError")
    return {};
}

__attribute__((weak)) s32 MtNetMediator::termNpMatchContext(SceUserServiceUserId user_id, const MtNetObject& owner_obj) {
    DDON_STUB("MtNetMediator::termNpMatchContext")
    return {};
}

void MtNetMediator::setNpMatchContextEvent(SceNpMatching2ContextId context_id, SceNpMatching2Event event_id, SceNpMatching2EventCause event_cause, int error_code) {
    // Approximate from the ELF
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

s32 MtNetMediator::waitNpMatchSema() {
    return sceKernelWaitSema(mNpMatchSema, 1, static_cast<SceKernelUseconds*>(nullptr));
}

s32 MtNetMediator::signalNpMatchSema() {
    return sceKernelSignalSema(mNpMatchSema, 1);
}

__attribute__((weak)) bool MtNetMediator::isSceUserId(s32 xf_user_no) {
    DDON_STUB("MtNetMediator::isSceUserId")
    return {};
}

SceUserServiceUserId MtNetMediator::getSceUserId(s32 xf_user_no) {
    // Approximate from the ELF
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

__attribute__((weak)) void MtNetMediator::clearPsnUsrInfo(MtNetMediator::PsnUsrInfo& usr_info) {
    DDON_STUB("MtNetMediator::clearPsnUsrInfo")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::updatePsnUsrPresence(MtNetMediator::PsnUsrInfo& usr_info) {
    DDON_STUB("MtNetMediator::updatePsnUsrPresence")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::updatePsnUsrBrowser(MtNetMediator::PsnUsrInfo& usr_info) {
    DDON_STUB("MtNetMediator::updatePsnUsrBrowser")
    /* stub */
}

__attribute__((weak)) void MtNetMediator::updatePsnUsrAuthAsync(MtNetMediator::PsnUsrInfo& usr_info) {
    DDON_STUB("MtNetMediator::updatePsnUsrAuthAsync")
    /* stub */
}

MtNetMediator* MtNetMediator::mpInstance;

