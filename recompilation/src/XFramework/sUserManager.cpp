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
#include "../generated/shared/pad.h"
#include "../generated/shared/user_service_api.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __int32_t = int;
using int32_t = __int32_t;
extern "C" int scePadClose(int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceUserServiceGetEvent(SceUserServiceEvent*);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceUserServiceGetLoginUserIdList(SceUserServiceLoginUserIdList*);
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;
extern "C" int32_t sceUserServiceGetUserColor(const SceUserServiceUserId, SceUserServiceUserColor*);
using __int32_t = int;
using int32_t = __int32_t;
using SceUserServiceUserId = int32_t;
using _Sizet = long unsigned int;
using size_t = _Sizet;
extern "C" int32_t sceUserServiceGetUserName(const SceUserServiceUserId, char*, const size_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceUserServiceTerminate();

inline sUserManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sUserManager::MyDTI sUserManager::DTI("sUserManager", &::cSystem::DTI, 328ul, 0u, 0u);

sUserManager* sUserManager::mpInstance;

MtObject* sUserManager::MyDTI::newInstance() const {
    return new (16u) sUserManager;
}

void* sUserManager::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(sUserManager::DTI)->memAlloc(sz, align, sUserManager::DTI.mID);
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

sUserManager::~sUserManager() {
    s32 ret = 0;
    ret = ::sceUserServiceTerminate();
    for (int i = 0; i < 4; i++) {
        if (mUser[i].getUserId() > 0) {
            ::scePadClose(mUser[i].getPadHandler());
            ::scePadClose(mUser[i].getPadSpecHandler());
        }
    }
    mListener.clear();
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

void sUserManager::checkPadConnection() {
    for (int i = 0; i < 4; i++) {
        mUser[i].checkPadConnection();
    }
}

void sUserManager::addListener(cUserManagerListener* listener) {
    mListener.insert(listener);
}

void sUserManager::removeListener(cUserManagerListener* listener) {
    mListener.erase(listener);
}

s32 sUserManager::getInitialUserId() {
    return mInitialUserId;
}

s32 sUserManager::getUserId(s32 UserNo) {
    return mUser[UserNo].mId;
}

bool sUserManager::isPadConnected(s32 padno) {
    return mUser[padno].mPad.mIsConnected;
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

void sUserManager::addUser(s32 id) {
    s32 ret = ::sceUserServiceGetLoginUserIdList(&mUserIdList);
    bool isUserInfoAdded = false;
    for (int i = 0; i < 4; i++) {
        if (mUser[i].getUserId() < 0) {
            mUser[i] = UserInfo(id);
            EventListenerSet::iterator it = mListener.begin();
            while (it != mListener.end()) {
                (*it)->addUser(i, mUser[i].getUserId());
                ++it;
            }
            isUserInfoAdded = true;
            break;
        }
    }
    if (isUserInfoAdded) {
        mUserNum++;
    }
}

void sUserManager::removeUser(s32 id) {
    s32 ret = ::sceUserServiceGetLoginUserIdList(&mUserIdList);
    bool isUserInfoRemoved = false;
    for (int i = 0; i < 4; i++) {
        if (mUser[i].getUserId() == id) {
            EventListenerSet::iterator it = mListener.begin();
            while (it != mListener.end()) {
                (*it)->removeUser(i, mUser[i].getUserId());
                ++it;
            }
            mUser[i].clear();
            isUserInfoRemoved = true;
        }
    }
    if (isUserInfoRemoved) {
        mUserNum--;
    }
}

void sUserManager::UserInfo::makeUser(s32 ID) {
    extern s32 npHasSignedUp(s32, bool*) __asm__("sceNpHasSignedUp");
    if (ID < 0) {
        initialize();
        return;
    }
    s32 ret = 0;
    mId = ID;
    ret = ::sceUserServiceGetUserColor(mId, &mColor);
    ret = npHasSignedUp(mId, &mIsGuest);
    ret = ::sceUserServiceGetUserName(mId, mUserName, sizeof(mUserName));
    mIsGuest = !mIsGuest;
    mIsLogin = true;
    mPad.connectPad(mId, 0);
    mPadSpec.connectPad(mId, 2);
}

const MtDTI& sUserManager::getDTI() const {
    return sUserManager::DTI;
}

inline void sUserManager::GamepadInfo::checkPadConnection() {
    // workaround
    extern s32 elf_scePadGetControllerInformation(s32, ScePadControllerInformation*) __asm__("scePadGetControllerInformation");
    ScePadControllerInformation info;
    if (mHandler < 0) {
        mIsConnected = false;
        return;
    }
    if (elf_scePadGetControllerInformation(mHandler, &info) != 0) {
        mIsConnected = false;
    } else {
        mIsConnected = info.connected;
    }
}

inline void sUserManager::GamepadInfo::clear() {
    // workaround
    extern s32 elf_scePadClose(s32) __asm__("scePadClose");
    mIsConnected = false;
    elf_scePadClose(mHandler);
    mPortType = -1;
    mUserId = -1;
    mHandler = -1;
}

inline void sUserManager::GamepadInfo::connectPad(s32 ID, s32 ScePadPortType) {
    // workaround
    extern s32 elf_scePadOpen(s32, s32, s32, const void*) __asm__("scePadOpen");
    mPortType = ScePadPortType;
    mUserId = ID;
    mHandler = elf_scePadOpen(ID, ScePadPortType, 0, nullptr);
    if (mHandler < 0) {
        mHandler = 0;
        mIsConnected = false;
    }
}

inline void sUserManager::GamepadInfo::initialize() {
    mPortType = -1;
    mUserId = -1;
    mHandler = -1;
    mIsConnected = false;
}

inline sUserManager::UserInfo::UserInfo(s32 ID) {
    makeUser(ID);
}

inline void sUserManager::UserInfo::checkPadConnection() {
    mPad.checkPadConnection();
    mPadSpec.checkPadConnection();
}

inline void sUserManager::UserInfo::clear() {
    mIsLogin = false;
    mIsGuest = false;
    mId = -1;
    mColor = SCE_USER_SERVICE_USER_COLOR_BLUE;
    memset(mUserName, 0, sizeof(mUserName));
    mPad.clear();
    mPadSpec.clear();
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

#ifdef _CPPLIB_VER
template std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<cUserManagerListener*> > > std::_Tree<std::_Tset_traits<cUserManagerListener*, std::less<cUserManagerListener*>, MtStlAllocator<cUserManagerListener*>, false> >::_Insert_at<cUserManagerListener* const &, std::_Nil>(bool, std::_Tree_node<cUserManagerListener*, void*>*, cUserManagerListener* const &, std::_Nil);
#endif
