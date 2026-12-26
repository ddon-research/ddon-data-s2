// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sNetwork.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetContext.h"
#include "../MT/MtNetCore.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetObject.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cSystem.h"
#include "nNetworkAchievement.h"
#include "nNetworkCallback.h"
#include "nNetworkQueue.h"
#include "nNetworkRanking.h"
#include "nNetworkService.h"
#include "nNetworkSession.h"
#include "nNetworkSharedMemory2.h"
#include "nNetworkStorage.h"
#include "nNetworkVoiceChat.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sNetwork::getDTI() const {
    return sNetwork::DTI;
}

sNetwork::sNetwork(MtNetCore::InitParam* param) {
    mThreadSafe = true;
    sNetwork::mpInstance = this;
    mpStorage = nullptr;
    mpAchievement = nullptr;
    memset(mpSharedMemory, 0, sizeof(mpSharedMemory));
    mpVoiceChat = nullptr;
    mpRanking = nullptr;
    memset(mpSession, 0, sizeof(mpSession));
    mFatal.mNative = 0;
    mFatal.mNo = 0;
    mFatal.mCause = 0;
    if (param != nullptr) {
        mpCore = new (16u) MtNetCore(param);
    } else {
        mpCore = new (16u) MtNetCore(nullptr);
    }
    if (mpCore == nullptr) {
        mFatal.mNo = 0x80000013;
        mFatal.mNative = 0x80000000;
        mFatal.mCause = 0;
    }
    reset();
}

sNetwork::~sNetwork() {
    this->sNetwork::reset();
    if (mpCore != nullptr) {
        delete mpCore;
        mpCore = nullptr;
    }
    sNetwork::mpInstance = nullptr;
}

void sNetwork::reset() {
    if ((sMain::mpInstance)->mExit) {
        MtNetCore::onGuideAppShutdown();
    }
    if (mpVoiceChat != nullptr) {
        shutdownVoiceChat();
    }
    if (mpRanking != nullptr) {
        shutdownRanking();
    }
    if (mpSession[0] != nullptr) {
        shutdownSession();
    }
    if (mpAchievement != nullptr) {
        delete mpAchievement;
        mpAchievement = nullptr;
    }
    if (mpStorage != nullptr) {
        shutdownStorage();
    }
    mContext[0].reset();
    mContext[1].reset();
    mContext[2].reset();
    mContext[3].reset();
    mUnresponsiveLimit = 20000;
    mLogTimer = 0;
    mMuteListChange = false;
    mSuspend = false;
    forceSingleService(21, 0);
}

__attribute__((weak)) void sNetwork::move() {
    DDON_STUB("sNetwork::move")
    /* stub */
}

void sNetwork::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "LogLevel", reinterpret_cast<MT_MFUNC>(&::sNetwork::getLogLevel), reinterpret_cast<MT_MFUNC>(&::sNetwork::setLogLevel), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mUnresponsiveLimit", &mUnresponsiveLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMuteListChange", &mMuteListChange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCore", reinterpret_cast<MtObject* *>(&mpCore), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mContext", static_cast<MtObject*>(&mContext[0]), 34u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mpSession", reinterpret_cast<MtObject* *>(&mpSession[0]), 34u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "mpRanking", reinterpret_cast<MtObject* *>(&mpRanking), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpStorage", reinterpret_cast<MtObject* *>(&mpStorage), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpVoiceChat", reinterpret_cast<MtObject* *>(&mpVoiceChat), 2u, 0u);
}

MtUI* sNetwork::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

u32 sNetwork::getServiceUserIndex() const {
    unsigned int i0_1 = 0;
    unsigned int v1_1;
    for (;;) {
        if ((mContext[i0_1].mState | 2) != 2) {
            v1_1 = i0_1;
            break;
        } else {
            if ((i0_1 + 1u) <= 3u) {
                i0_1 = i0_1 + 1u;
            } else {
                v1_1 = 0;
                break;
            }
        }
    }
    return mContext[v1_1].mUserIndex;
}

bool sNetwork::isServiceStart() const {
    const nNetwork::Context* p0_0 = &mContext[0];
    unsigned int i0_1 = 0;
    unsigned int v1_1;
    for (;;) {
        if ((p0_0->mState | 2) != 2) {
            v1_1 = i0_1;
            break;
        } else {
            p0_0 += 1;
            i0_1 = i0_1 + 1u;
            if (i0_1 > 3u) {
                v1_1 = 0;
                break;
            }
        }
    }
    return (static_cast<unsigned int>(mContext[v1_1].mState) - 3) <= 1u;
}

s32 sNetwork::getServiceState(u32 user_index, s32 service) const {
    s32 v5_3;
    if (mpCore == nullptr) {
        v5_3 = 7;
    } else {
        if (mpCore->isFatal()) {
            v5_3 = 7;
        } else {
            s32 index;
            if (service == 0) {
                for (unsigned int i2_0 = 0;;) {
                    if (mContext[i2_0].mUserIndex == user_index) {
                        if (mContext[i2_0].mState != 0) {
                            index = i2_0;
                            break;
                        }
                    }
                    if ((i2_0 + 1u) <= 3u) {
                        i2_0 = i2_0 + 1u;
                    } else {
                        v5_3 = 0;
                        return v5_3;
                    }
                }
            } else {
                for (unsigned int i0_0 = 0;;) {
                    if (mContext[i0_0].mUserIndex == user_index) {
                        if (mContext[i0_0].mService == service) {
                            if (mContext[i0_0].mState != 0) {
                                index = i0_0;
                                break;
                            }
                        }
                    }
                    if ((i0_0 + 1u) <= 3u) {
                        i0_0 = i0_0 + 1u;
                    } else {
                        v5_3 = 0;
                        return v5_3;
                    }
                }
            }
            if (index <= -1) {
                v5_3 = 0;
            } else {
                v5_3 = mContext[index].mState;
            }
        }
    }
    return v5_3;
}

void sNetwork::getServiceError(u32 user_index, MtNetError* err, s32 service) const {
    if (isFatal()) {
        if (err != nullptr) {
            *err = mFatal;
        }
        return;
    }
    s32 index = getServiceIndex(user_index, service);
    if (index >= 0) {
        mContext[index].getServiceError(err);
    } else {
        err->mNative = 0;
        err->mCause = 0;
        err->mNo = 0;
    }
}

void sNetwork::procError(const MtNetError* err) {
    if (err == nullptr) {
        return;
    }
    if (!(sMain::mpInstance)->mExit) {
        handleErrorMessage(*err);
    }
}

void sNetwork::bootupContext(u32 user_index, s32 sign_in_level, s32 service, s32 option) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
    unsigned int v3_3;
    unsigned int v3_8;
    if (service != 0) {
        v3_3 = service;
        v3_8 = option;
    } else {
        s32 v0_1 = mContext[0].mService;
        s32 v0_0 = mContext[0].mOption;
        unsigned int i0_4 = 1;
        unsigned int v1_3;
        for (;;) {
            if (mContext[i0_4].mService != v0_1) {
                v1_3 = 0;
                break;
            } else {
                if (mContext[i0_4].mOption != v0_0) {
                    v1_3 = 0;
                    break;
                } else {
                    if ((i0_4 + 1u) <= 3u) {
                        i0_4 += 1u;
                    } else {
                        v1_3 = v0_1;
                        break;
                    }
                }
            }
        }
        for (unsigned int i2_4 = 1;;) {
            if (mContext[i2_4].mService != v0_1) {
                v3_3 = v1_3;
                v3_8 = 0;
                break;
            } else {
                if (mContext[i2_4].mOption != v0_0) {
                    v3_3 = v1_3;
                    v3_8 = 0;
                    break;
                } else {
                    if ((i2_4 + 1u) <= 3u) {
                        i2_4 += 1u;
                    } else {
                        v3_3 = v1_3;
                        v3_8 = v0_0;
                        break;
                    }
                }
            }
        }
    }
    if (sign_in_level != 0) {
        unsigned int i4_0 = 0;
        unsigned int v5_0;
        for (;;) {
            if (mContext[i4_0].mState != 0) {
                v5_0 = i4_0;
                break;
            } else {
                if ((i4_0 + 1u) <= 3u) {
                    i4_0 += 1u;
                } else {
                    v5_0 = i4_0 + 1u;
                    break;
                }
            }
        }
        if (v5_0 == 4) {
            mpCore->reset();
        }
    }
    for (unsigned int i7_0 = 0; i7_0 <= 3u; i7_0 = i7_0 + 1u) {
        if (mContext[i7_0].mState != 0) {
            if (mContext[i7_0].mUserIndex == user_index) {
                if (mContext[i7_0].mService == static_cast<int>(v3_3)) {
                    if (mContext[i7_0].mOption == static_cast<int>(v3_8)) {
                        mContext[i7_0].mReqLevel = sign_in_level;
                        mContext[i7_0].bootup();
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                    } else {
                        if (mThreadSafe || (cSystem::mJobSafe)) {
                            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                                abort();
                                return;
                            }
                        }
                    }
                    return;
                }
            }
        }
    }
    for (unsigned int i10_0 = 0; i10_0 <= 3u; i10_0 = i10_0 + 1u) {
        if (mContext[i10_0].mState == 0) {
            mContext[i10_0].mUserIndex = user_index;
            mContext[i10_0].mReqLevel = sign_in_level;
            mContext[i10_0].mService = static_cast<s32>(v3_3);
            mContext[i10_0].mOption = static_cast<s32>(v3_8);
            mContext[i10_0].bootup();
            if (mThreadSafe || (cSystem::mJobSafe)) {
                if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                    abort();
                    return;
                }
            }
            return;
        }
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
    }
}

void sNetwork::shutdownContext(u32 user_index, s32 service) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            goto region_124b69c;
        }
    }
    if (service != 0) {
        if (mContext[0].mUserIndex == user_index) {
            if (mContext[0].mService == service) {
                mContext[0].shutdown();
            }
        }
        if (mContext[1].mUserIndex == user_index) {
            if (mContext[1].mService == service) {
                mContext[1].shutdown();
            }
        }
        if (mContext[2].mUserIndex == user_index) {
            if (mContext[2].mService == service) {
                mContext[2].shutdown();
            }
        }
        if (mContext[3].mUserIndex == user_index) {
            if (mContext[3].mService == service) {
                goto region_124b66e;
            }
        }
        goto region_124b67a;
    } else {
        if (mContext[0].mUserIndex == user_index) {
            mContext[0].shutdown();
        }
        if (mContext[1].mUserIndex == user_index) {
            mContext[1].shutdown();
        }
        if (mContext[2].mUserIndex == user_index) {
            mContext[2].shutdown();
        }
        if (mContext[3].mUserIndex != user_index) {
            goto region_124b67a;
        }
    }
    region_124b66e:;
    mContext[3].shutdown();
    region_124b67a:;
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return;
        }
    } else {
        return;
    }
    region_124b69c:;
    abort();
}

MtNetContext* sNetwork::getContext() {
    unsigned int i0_1 = 0;
    unsigned int v1_1;
    for (;;) {
        if ((mContext[i0_1].mState | 2) != 2) {
            v1_1 = i0_1;
            break;
        } else {
            if ((i0_1 + 1u) <= 3u) {
                i0_1 = i0_1 + 1u;
            } else {
                v1_1 = 0;
                break;
            }
        }
    }
    return mContext[v1_1].mpContext;
}

MtNetFriendList* sNetwork::getFriendList() {
    unsigned int i0_1 = 0;
    unsigned int v1_0;
    unsigned int v1_2;
    s32 v1_3;
    for (;;) {
        if ((mContext[i0_1].mState | 2) == 2) {
            if ((i0_1 + 1u) <= 3u) {
                i0_1 = i0_1 + 1u;
            } else {
                v1_0 = 0;
                v1_2 = i0_1 + 1u;
                v1_3 = mContext[i0_1].mState | 2;
                break;
            }
        } else {
            v1_0 = i0_1;
            v1_2 = i0_1;
            v1_3 = mContext[i0_1].mState | 2;
            break;
        }
    }
    if (mContext[v1_0].mpContext != nullptr) {
        return mContext[v1_0].mpContext->getFriendList();
    } else {
        return nullptr;
    }
}

MtNetContext* sNetwork::getContext(u32 user_index, s32 service) {
    for (u32 i = 0; i < MAX_NUM_CONTEXT; i++) {
        if (mContext[i].mState == 0) {
            continue;
        }
        if (mContext[i].mUserIndex != user_index) {
            continue;
        }
        if (service != 0 && mContext[i].mService != service) {
            continue;
        }
        return mContext[i].mpContext;
    }
    return nullptr;
}

s32 sNetwork::getSignInLevel(u32 user_index, s32 service) const {
    // Approximate from the ELF
    unsigned int v3_0;
    if (service == 0) {
        for (unsigned int i2_0 = 0;;) {
            if (mContext[i2_0].mState != 0) {
                if (mContext[i2_0].mUserIndex == user_index) {
                    v3_0 = i2_0;
                    break;
                }
            }
            if ((i2_0 + 1u) > 3u) {
                return 0;
            } else {
                i2_0 = i2_0 + 1u;
            }
        }
    } else {
        for (unsigned int i0_0 = 0;;) {
            if (mContext[i0_0].mState != 0) {
                if (mContext[i0_0].mUserIndex == user_index) {
                    if (mContext[i0_0].mService == service) {
                        v3_0 = i0_0;
                        break;
                    }
                }
            }
            if ((i0_0 + 1u) > 3u) {
                return 0;
            } else {
                i0_0 = i0_0 + 1u;
            }
        }
    }
    if (mContext[v3_0].mpContext != nullptr) {
        return mContext[v3_0].mpContext->getSignInLevel();
    } else {
        return 0;
    }
}

bool sNetwork::isSignInChange(u32 user_index, s32 service) const {
    // Approximate from the ELF
    unsigned int v6_2;
    if (service == 0) {
        for (unsigned int i3_0 = 0; i3_0 <= 3u; i3_0 = i3_0 + 1u) {
            if (mContext[i3_0].mUserIndex == user_index) {
                if (mContext[i3_0].mState != 0) {
                    v6_2 = i3_0;
                    return mContext[static_cast<int>(v6_2)].mIsSignInChange;
                }
            }
        }
        v6_2 = 0xFFFFFFFF;
    } else {
        for (unsigned int i0_0 = 0; i0_0 <= 3u; i0_0 = i0_0 + 1u) {
            if (mContext[i0_0].mUserIndex == user_index) {
                if (mContext[i0_0].mService == service) {
                    if (mContext[i0_0].mState != 0) {
                        v6_2 = i0_0;
                        return mContext[static_cast<int>(v6_2)].mIsSignInChange;
                    }
                }
            }
        }
        v6_2 = 0xFFFFFFFF;
    }
    return mContext[static_cast<int>(v6_2)].mIsSignInChange;
}

void sNetwork::bootupSession() {
    bootupSessionEx(1u, nNetwork::Session::DTI);
}

void sNetwork::shutdownSession() {
    if (mpSession[0] == nullptr) {
        if (mpSession[1] == nullptr) {
            if (mpSession[2] != nullptr) {
                mpSession[2]->nNetwork::Session::removeDriver();
                if (mpSession[2] != nullptr) {
                    delete mpSession[2];
                    mpSession[2] = nullptr;
                }
            }
        } else {
            mpSession[1]->nNetwork::Session::removeDriver();
            if (mpSession[1] == nullptr) {
                if (mpSession[2] != nullptr) {
                    mpSession[2]->nNetwork::Session::removeDriver();
                    if (mpSession[2] != nullptr) {
                        delete mpSession[2];
                        mpSession[2] = nullptr;
                    }
                }
            } else {
                delete mpSession[1];
                mpSession[1] = nullptr;
                if (mpSession[2] != nullptr) {
                    mpSession[2]->nNetwork::Session::removeDriver();
                    if (mpSession[2] != nullptr) {
                        delete mpSession[2];
                        mpSession[2] = nullptr;
                    }
                }
            }
        }
    } else {
        mpSession[0]->nNetwork::Session::removeDriver();
        if (mpSession[0] != nullptr) {
            delete mpSession[0];
            mpSession[0] = nullptr;
        }
        if (mpSession[1] != nullptr) {
            mpSession[1]->nNetwork::Session::removeDriver();
            if (mpSession[1] != nullptr) {
                delete mpSession[1];
                mpSession[1] = nullptr;
            }
        }
        if (mpSession[2] != nullptr) {
            mpSession[2]->nNetwork::Session::removeDriver();
            if (mpSession[2] != nullptr) {
                delete mpSession[2];
                mpSession[2] = nullptr;
            }
        }
    }
    if (mpSession[3] != nullptr) {
        mpSession[3]->nNetwork::Session::removeDriver();
        if (mpSession[3] != nullptr) {
            delete mpSession[3];
            mpSession[3] = nullptr;
        }
    }
    mTransportPool.final();
}

const nNetwork::SessionDatabase* sNetwork::getSessionDatabase() const {
    if (mpSession[0] != nullptr) {
        return mpSession[0]->mpDatabase;
    } else {
        return nullptr;
    }
}

void sNetwork::setReceiveCallback(u32 callback_index, MtObject* pobj, sNetwork::RECEIVE_CALLBACK callback) {
    mCallbackEntry[callback_index].mpObject = pobj;
    mCallbackEntry[callback_index].mpCallback = callback;
    if (mpSession[0] == nullptr) {
        return;
    }
    mpSession[0]->mCallback.nNetwork::Callback::set(static_cast<s32>(callback_index), static_cast<nNetwork::ReceiverBase*>(&mCallbackEntry[callback_index]), true, false);
}

void sNetwork::clearReceiveCallback(u32 callback_index) {
    mCallbackEntry[callback_index].mpCallback = static_cast<nNetwork::Receiver<MtObject>::RECEIVE_CALLBACK>(0);
    mCallbackEntry[callback_index].mpObject = nullptr;
    if (mpSession[0] == nullptr) {
        return;
    }
    mpSession[0]->mCallback.nNetwork::Callback::clear(static_cast<s32>(callback_index));
}

void sNetwork::bootupSessionEx(u32 session_num, const MtDTI& dti) {
    if (!mTransportPool.isInit()) {
        mTransportPool.init(MtMemoryAllocator::getAllocator(sNetwork::DTI), TRANSPORT_BUFFER_SIZE * 1024);
    }
    for (u32 i = 0; i < MAX_NUM_SESSION && session_num != 0; i++) {
        if (mpSession[i] != nullptr) {
            continue;
        }
        mpSession[i] = static_cast<nNetwork::Session*>(dti.newInstance());
        mpSession[i]->setup();
        if (i == 0) {
            for (u32 j = 0; j < MAX_NUM_CALLBACK; j++) {
                if (mCallbackEntry[j].mpObject != nullptr) {
                    mpSession[0]->mCallback.set(j, &mCallbackEntry[j], true, false);
                }
            }
        }
        session_num--;
    }
    if (mpSession[0] == nullptr) {
        mTransportPool.final();
    }
}

void sNetwork::bootupRanking() {
    if (mpRanking == nullptr) {
        nNetwork::nRanking::Object* t0 = new (16u) nNetwork::nRanking::Object;
        mpRanking = t0;
        t0->setup();
    }
}

void sNetwork::shutdownRanking() {
    if (mpRanking == nullptr) {
        return;
    }
    delete mpRanking;
    mpRanking = nullptr;
}

nNetwork::nRanking::Object* sNetwork::getRanking() {
    return mpRanking;
}

void sNetwork::bootupAchievement() {
    if (mpAchievement != nullptr) {
        return;
    }
    mpAchievement = new (16u) nNetwork::nAchievement::Object;
}

void sNetwork::shutdownAchievement() {
    if (mpAchievement == nullptr) {
        return;
    }
    delete mpAchievement;
    mpAchievement = nullptr;
}

nNetwork::nAchievement::Object* sNetwork::getAchievement() {
    return mpAchievement;
}

void sNetwork::bootupStorage() {
    if (mpStorage != nullptr) {
        return;
    }
    mpStorage = new (16u) nNetwork::Storage;
}

void sNetwork::shutdownStorage() {
    if (mpStorage == nullptr) {
        return;
    }
    delete mpStorage;
    mpStorage = nullptr;
}

nNetwork::Storage* sNetwork::getStorage() {
    return mpStorage;
}

void sNetwork::bootupVoiceChat() {
    if (mpVoiceChat == nullptr) {
        nNetwork::VoiceChat* t0 = new (16u) nNetwork::VoiceChat;
        mpVoiceChat = t0;
        t0->init();
    }
}

void sNetwork::shutdownVoiceChat() {
    if (mpVoiceChat == nullptr) {
        return;
    }
    delete mpVoiceChat;
    mpVoiceChat = nullptr;
}

void sNetwork::bootupSharedMemory(s32 type) {
    if (type > 1 || mpSharedMemory[type] == nullptr) {
        mpSharedMemory[type] = new(16) nNetwork::nSharedMemory2::Object();
        mpSharedMemory[type]->init(type);
    }
}

void sNetwork::shutdownSharedMemory(s32 type) {
    if (type <= 1) {
        if (mpSharedMemory[type] != nullptr) {
            mpSharedMemory[type]->nNetwork::nSharedMemory2::Object::final();
            if (mpSharedMemory[type] != nullptr) {
                delete mpSharedMemory[type];
                mpSharedMemory[type] = nullptr;
            }
        }
    }
}

void sNetwork::onServiceStateChange(u32 user_index, s32 state, const MtNetError* err) {
}

void sNetwork::handleErrorMessage(const MtNetError& err) {
}

s32 sNetwork::getLogLevel() const {
    return MtNetLog::mInstance.getLevel();
}

void sNetwork::setLogLevel(s32 level) {
    MtNetLog::mInstance.setLevel(level);
}

void sNetwork::forceSingleService(s32 service, s32 option) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    if (mContext[0].mState != 0) {
        mContext[0].reset();
    }
    mContext[0].mService = service;
    mContext[0].mOption = option;
    if (mContext[1].mState == 0) {
        mContext[1].mService = mContext[0].mService;
        mContext[1].mOption = mContext[0].mOption;
    } else {
        mContext[1].reset();
        mContext[1].mService = service;
        mContext[1].mOption = option;
    }
    if (mContext[2].mState == 0) {
        mContext[2].mService = mContext[1].mService;
        mContext[2].mOption = mContext[1].mOption;
    } else {
        mContext[2].reset();
        mContext[2].mService = service;
        mContext[2].mOption = option;
    }
    if (mContext[3].mState == 0) {
        mContext[3].mService = mContext[2].mService;
        mContext[3].mOption = mContext[2].mOption;
    } else {
        mContext[3].reset();
        mContext[3].mService = service;
        mContext[3].mOption = option;
    }
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
        return;
    }
    abort();
}

void sNetwork::notifyServiceStateChange(u32 user_index, s32 state, const MtNetError* err) {
    if (mpCore == nullptr) {
        return;
    }
    if (!mpCore->isFatal()) {
        onServiceStateChange(user_index, state, err);
    }
}

inline sNetwork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sNetwork::MyDTI sNetwork::DTI("sNetwork", &::cSystem::DTI, 3384ul, 0u, 0u);

sNetwork* sNetwork::mpInstance;

MtObject* sNetwork::MyDTI::newInstance() const {
    return new (16u) sNetwork(static_cast<MtNetCore::InitParam*>(nullptr));
}

inline s32 sNetwork::getServiceIndex(u32 user_index, s32 service) const {
    for (u32 i = 0; i < MAX_NUM_CONTEXT; i++) {
        if (mContext[i].mUserIndex != user_index) {
            continue;
        }
        if (service != 0 && mContext[i].mService != service) {
            continue;
        }
        if (mContext[i].mState != 0) {
            return i;
        }
    }
    return -1;
}

