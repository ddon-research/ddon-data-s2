// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "sUserManager.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStlAllocator.h"
#include "../MT/MtStlCustom.h"
#include "cSystem.h"
#include "cUserManagerListener.h"
#include "../generated/shared/user_service_api.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceUserServiceGetEvent(SceUserServiceEvent*);

const MtDTI& sUserManager::getDTI() const {
    return sUserManager::DTI;
}

void* sUserManager::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sUserManager::DTI)->memAlloc(sz, align, sUserManager::DTI.mID);
}

__attribute__((noinline)) sUserManager::~sUserManager() {
    DDON_STUB("sUserManager::~sUserManager")
    /* stub */
}

void sUserManager::move() {
    SceUserServiceEvent event;
    while (::sceUserServiceGetEvent(&event) == 0) {
        switch (event.eventType) {
        case SCE_USER_SERVICE_EVENT_TYPE_LOGIN:
            addUser(event.userId);
            break;
        case SCE_USER_SERVICE_EVENT_TYPE_LOGOUT:
            removeUser(event.userId);
            break;
        }
    }
    checkPadConnection();
}

void sUserManager::initializeInfo() {
    for (int i = 0; i < 4; i++) {
        mUser[i].initialize();
    }
    extern int scePadOpen(int32_t, int32_t, int32_t, const void*) __asm__("scePadOpen");
    mPadTVRemote.mPortType = 16;
    mPadTVRemote.mUserId = 255;
    mPadTVRemote.mHandler = scePadOpen(255, 16, 0, nullptr);
    if (mPadTVRemote.mHandler < 0) {
        mPadTVRemote.mHandler = 0;
        mPadTVRemote.mIsConnected = false;
    }
    SceUserServiceEvent event;
    while (::sceUserServiceGetEvent(&event) == 0) {
        if (event.eventType == SCE_USER_SERVICE_EVENT_TYPE_LOGIN) {
            addUser(event.userId);
        } else if (event.eventType == SCE_USER_SERVICE_EVENT_TYPE_LOGOUT) {
            removeUser(event.userId);
        }
    }
}

s32 sUserManager::getUserId(s32 UserNo) {
    return mUser[UserNo].mId;
}

s32 sUserManager::getInitialUserId() {
    return mInitialUserId;
}

bool sUserManager::isPadConnected(s32 padno) {
    return mUser[padno].mPad.mIsConnected;
}

void sUserManager::addListener(cUserManagerListener* listener) {
    mListener.insert(listener);
}

void sUserManager::removeListener(cUserManagerListener* listener) {
    mListener.erase(listener);
}

s32 sUserManager::getPadHandler(s32 userId) {
    if (userId > -1) {
        if (mUser[userId].mPad.mIsConnected) {
            return mUser[userId].mPad.mHandler;
        }
    }
    return -1;
}

s32 sUserManager::getPadRemoteHandler() {
    return mPadTVRemote.mHandler;
}

bool sUserManager::isPadRemoteConnected() {
    return mPadTVRemote.mIsConnected;
}

bool sUserManager::isPadSpecConnected(s32 userId) {
    return mUser[userId].mPadSpec.mIsConnected;
}

__attribute__((weak)) void sUserManager::addUser(s32 id) {
    DDON_STUB("sUserManager::addUser")
    /* stub */
}

__attribute__((weak)) void sUserManager::removeUser(s32 id) {
    DDON_STUB("sUserManager::removeUser")
    /* stub */
}

__attribute__((weak)) void sUserManager::checkPadConnection() {
    DDON_STUB("sUserManager::checkPadConnection")
    /* stub */
}

inline sUserManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUserManager::MyDTI sUserManager::DTI("sUserManager", &::cSystem::DTI, 328ul, 0u, 0u);

sUserManager* sUserManager::mpInstance;

MtObject* sUserManager::MyDTI::newInstance() const {
    return new (16u) sUserManager;
}

__attribute__((weak)) void sUserManager::UserInfo::makeUser(s32 ID) {
    DDON_STUB("sUserManager::UserInfo::makeUser")
    /* stub */
}

inline void sUserManager::GamepadInfo::initialize() {
    mPortType = -1;
    mUserId = -1;
    mHandler = -1;
    mIsConnected = false;
}

inline void sUserManager::UserInfo::initialize() {
    mId = -1;
    mColor = SCE_USER_SERVICE_USER_COLOR_BLUE;
    memset(mUserName, 0, sizeof(mUserName));
    mIsLogin = false;
    mIsGuest = false;
    mPad.initialize();
    mPadSpec.initialize();
}

