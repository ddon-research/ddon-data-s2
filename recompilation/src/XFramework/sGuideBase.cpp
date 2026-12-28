// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sGuideBase.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetMediator.h"
#include "cPlatformUtilCommon.h"
#include "cSystem.h"
#include "cUserManagerListener.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_npid.h"
#include "sPlatformUtil.h"
#include "sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sGuideBase::sGuideBase() {
    ::sPlatformUtil::getInstance()->registrySystemServiceEvent(::nPlatformUtil::nSystemService::EVENT_TYPE::SESSION_INVITATION, this, static_cast<::nPlatformUtil::nSystemService::OBJECTEVENT>(&::sGuideBase::onSystemService));
    mIsInit = false;
}

sGuideBase::~sGuideBase() {
    if (sUserManager::getInstance() != nullptr && mIsInit) {
        sUserManager::getInstance()->removeListener(this);
    }
}

void sGuideBase::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sGuideBase::move() {
    if (sUserManager::mpInstance != nullptr && !mIsInit) {
        initUser();
        sUserManager::mpInstance->addListener(this);
        mIsInit = true;
    }
    onNotifyEvent(0, 0);
    moveEx();
}

void sGuideBase::initUser() {
    // workaround
    extern int sceNpGetState(SceUserServiceUserId, SceNpState*) __asm__("sceNpGetState");
    extern int sceNpGetNpId(SceUserServiceUserId, SceNpId*) __asm__("sceNpGetNpId");
    for (u32 i = 0; i < MAX_NATIVE_USER_ID; i++) {
        const SceUserServiceUserId native_user_id = sUserManager::getInstance()->getUserId(i);
        if (native_user_id > 0) {
            SceNpState np_state = SCE_NP_STATE_UNKNOWN;
            SceNpId np_id;
            memset(&np_id, 0, sizeof(np_id));
            sceNpGetState(native_user_id, &np_state);
            sceNpGetNpId(native_user_id, &np_id);
            MtNetMediator::getInstance()->addPsnUsrInfo(native_user_id, i, np_state, np_id);
        }
    }
}

void sGuideBase::onSystemService(const char* pparam, const u32 size, const u8* parg, nPlatformUtil::nSystemService::CALL_TYPE::TYPE call_type) {
    const SceNpSessionInvitationEventParam* p = reinterpret_cast<const SceNpSessionInvitationEventParam*>(pparam);
    MtNetCore::onGuideInviteAccepted(0, const_cast<SceNpSessionInvitationEventParam*>(p));
    // workaround
    this->onInviteAccepted(*reinterpret_cast<const s32*>(pparam + 0x8c));
}

void sGuideBase::addUser(s32 user_index, s32 user_id) {
    // workaround
    extern int sceNpGetState(SceUserServiceUserId, SceNpState*) __asm__("sceNpGetState");
    extern int sceNpGetNpId(SceUserServiceUserId, SceNpId*) __asm__("sceNpGetNpId");
    const SceUserServiceUserId native_user_id = user_id;
    SceNpState np_state = SCE_NP_STATE_UNKNOWN;
    SceNpId np_id;
    memset(&np_id, 0, sizeof(np_id));
    sceNpGetState(native_user_id, &np_state);
    sceNpGetNpId(native_user_id, &np_id);
    MtNetMediator::getInstance()->addPsnUsrInfo(native_user_id, user_index, np_state, np_id);
}

void sGuideBase::removeUser(s32 user_index, s32 user_id) {
    (MtNetMediator::mpInstance)->MtNetMediator::removePsnUsrInfo(user_id);
}

