// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <libsysmodule.h>
#include <stdlib.h>
#include <string.h>
#include "nNetworkVoiceChat.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtObject.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "nNetworkCallback.h"
#include "nNetworkDatabase.h"
#include "nNetworkMember.h"
#include "nNetworkSession.h"
#include "../generated/shared/nSound.constants.h"
#include "sNetwork.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using SceVoiceQoSError = int;
using SceVoiceQoSRemoteId = int;
extern "C" SceVoiceQoSError sceVoiceQoSDeleteRemoteEndpoint(SceVoiceQoSRemoteId);
using SceVoiceQoSConnectionId = int;
using SceVoiceQoSError = int;
extern "C" SceVoiceQoSError sceVoiceQoSDisconnect(SceVoiceQoSConnectionId);

nNetwork::VoiceChat::VoiceChat() {
    mInit = false;
    mRoute = false;
    mAutoAdd = true;
    mRestrict = true;
    mProtocol = 0;
    mPriority = 12;
    mSessionIndex = 0;
    for (u32 i = 0; i < 16; i++) {
        mMemberId[i] = 0;
    }
    for (u32 i = 0; i < 1; i++) {
        mTalker[i].mDst = 192;
    }
    *reinterpret_cast<MtObject**>(reinterpret_cast<char*>(&mReceiver) + 0x8) = this;
    *reinterpret_cast< ::nNetwork::Receiver< ::nNetwork::VoiceChat>::RECEIVE_CALLBACK*>(reinterpret_cast<char*>(&mReceiver) + 0x18) = &::nNetwork::VoiceChat::process;
    extern s32 getInitialUser(s32*) __asm__("sceUserServiceGetInitialUser");
    getInitialUser(&mNativeUserId);
    mMicAttached = false;
    mMicMute = false;
    mBitrate = 7300;
    mSpeakerVolume = 1.0f;
    mLocalId = -1;
    memset(mRemoteId, 0xff, sizeof(mRemoteId));
    memset(mConnectionId, 0xff, sizeof(mConnectionId));
    mRegLastTime = ::MtNetTime::mInstance.getTotalTime();
}

nNetwork::VoiceChat::~VoiceChat() {
    extern int deleteLocalEndpoint(int) __asm__("sceVoiceQoSDeleteLocalEndpoint");
    extern int voiceEnd() __asm__("sceVoiceQoSEnd");
    if (mInit) {
        for (u32 t = 0; t < MAX_NUM_TALKER; t++) {
            mTalker[t].mTask = 0;
        }
        for (u32 i = 0; i < 4; i++) {
            if (::sNetwork::mpInstance->mpSession[i] != nullptr) {
                ::sNetwork::mpInstance->mpSession[i]->mCallback.clear(4);
            }
        }
        deleteLocalEndpoint(mLocalId);
        voiceEnd();
        sceSysmoduleUnloadModule(0x1b);
    }
}

const MtDTI& nNetwork::VoiceChat::getDTI() const {
    return nNetwork::VoiceChat::DTI;
}

void* nNetwork::VoiceChat::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nNetwork::VoiceChat::DTI)->memAlloc(sz, align, ::nNetwork::VoiceChat::DTI.mID);
}

void nNetwork::VoiceChat::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "mInit", &mInit, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mAutoAdd", &mAutoAdd, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTalker", static_cast<MtObject*>(&mTalker[0]), 32u, 1u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_U32, "SessionIndex", reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::getSessionIndex), reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::setSessionIndex), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), "mMicAttached", &mMicAttached, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mBitrate", &mBitrate, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_BOOL, "MicMute", reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::isMicMute), reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::setMicMute), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << ::MtProperty(static_cast<MtObject*>(this), ::MtProperty::TYPE_F32, "SpeakerVolume", reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::getSpeakerVolume), reinterpret_cast<MT_MFUNC>(&::nNetwork::VoiceChat::setSpeakerVolume), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

MtUI* nNetwork::VoiceChat::createUI(MtProperty& prop) {
    return this->::MtObject::createUI(prop);
}

void nNetwork::VoiceChat::init() {
    if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    if (!mInit) {
        nativeInit();
    }
    if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void nNetwork::VoiceChat::move() {
    if (!mInit) {
        return;
    }
    if (mReceiver.getRefCount() <= 0 && sNetwork::getInstance()->getSession(mSessionIndex) != nullptr) {
        sNetwork::getInstance()->getSession(mSessionIndex)->mCallback.set(4, &mReceiver, false, mRoute);
    }
    const nNetwork::SessionDatabase* pdb = nullptr;
    if (sNetwork::getInstance()->getSession(mSessionIndex) != nullptr) {
        pdb = sNetwork::getInstance()->getSession(mSessionIndex)->mpDatabase;
    }
    for (s32 i = 0; i < 16; i++) {
        if (pdb != nullptr && pdb->isOnline()) {
            if (mMemberId[i] == 0) {
                continue;
            }
            if (mMemberId[i] == pdb->getId(i)) {
                continue;
            }
        }
        removeVoiceMember(i);
    }
    for (u32 i = 0; i < MAX_NUM_TALKER; i++) {
        moveTalker(i, true);
    }
}

bool nNetwork::VoiceChat::addVoiceMember(s32 member_index) {
    MtAutoCriticalSection acs(&mCS);
    if (!mInit) {
        return false;
    }
    const nNetwork::SessionDatabase* pdb = nullptr;
    if (sNetwork::getInstance()->getSession(mSessionIndex) != nullptr) {
        pdb = sNetwork::getInstance()->getSession(mSessionIndex)->mpDatabase;
    }
    if (pdb == nullptr || !pdb->isOnline()) {
        return false;
    }
    if (!pdb->isValid(member_index)) {
        return false;
    }
    if (mMemberId[member_index] == pdb->getId(member_index)) {
        return true;
    }
    if (mMemberId[member_index] != 0) {
        removeVoiceMember(member_index);
    }
    if (!nativeAddVoiceMember(member_index)) {
        return false;
    }
    mMemberId[member_index] = pdb->getId(member_index);
    return true;
}

void nNetwork::VoiceChat::removeVoiceMember(s32 member_index) {
    if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    if (mInit) {
        if (mMemberId[member_index] != 0) {
            if (mRemoteId[member_index] != -1) {
                ::sceVoiceQoSDisconnect(mConnectionId[member_index]);
                ::sceVoiceQoSDeleteRemoteEndpoint(mRemoteId[member_index]);
                mRemoteId[member_index] = -1;
                mConnectionId[member_index] = -1;
            }
            if ((::sNetwork::mpInstance)->mpSession[mSessionIndex] != nullptr) {
                if ((::sNetwork::mpInstance)->mpSession[mSessionIndex]->mpDatabase != nullptr) {
                    if ((::sNetwork::mpInstance)->mpSession[mSessionIndex]->mpDatabase->mMemberList[member_index].mId == mMemberId[member_index]) {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->mpDatabase->mMemberList[member_index].mConfiguration = (::sNetwork::mpInstance)->mpSession[mSessionIndex]->mpDatabase->mMemberList[member_index].mConfiguration & 0xFFFFFFDFu;
                    }
                }
            }
            mMemberId[member_index] = 0;
        }
    }
    if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void nNetwork::VoiceChat::setSessionIndex(u32 index) {
    if (index <= 3u) {
        u32 t0 = mSessionIndex;
        if (t0 != index) {
            bool t1 = mTalker[0].mInit;
            if (t1) {
                *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 40) = 0;
                unsigned char t2 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 48);
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 48) = t2 | 2;
                sNetwork* t3 = ::sNetwork::mpInstance;
                nNetwork::Session* t4 = t3->mpSession[0];
                if (t4 != nullptr) {
                    t4->mCallback.clear(4);
                    sNetwork* t6 = ::sNetwork::mpInstance;
                    nNetwork::Session* t7 = (::sNetwork::mpInstance)->mpSession[1];
                    if (t7 != nullptr) {
                        t7->mCallback.clear(4);
                        sNetwork* t9 = ::sNetwork::mpInstance;
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    } else {
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    }
                } else {
                    nNetwork::Session* t7 = (::sNetwork::mpInstance)->mpSession[1];
                    if (t7 != nullptr) {
                        t7->mCallback.clear(4);
                        sNetwork* t9 = ::sNetwork::mpInstance;
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    } else {
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    }
                }
            } else {
                sNetwork* t3 = ::sNetwork::mpInstance;
                nNetwork::Session* t4 = t3->mpSession[0];
                if (t4 != nullptr) {
                    t4->mCallback.clear(4);
                    sNetwork* t6 = ::sNetwork::mpInstance;
                    nNetwork::Session* t7 = (::sNetwork::mpInstance)->mpSession[1];
                    if (t7 != nullptr) {
                        t7->mCallback.clear(4);
                        sNetwork* t9 = ::sNetwork::mpInstance;
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    } else {
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    }
                } else {
                    nNetwork::Session* t7 = (::sNetwork::mpInstance)->mpSession[1];
                    if (t7 != nullptr) {
                        t7->mCallback.clear(4);
                        sNetwork* t9 = ::sNetwork::mpInstance;
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    } else {
                        nNetwork::Session* t10 = (::sNetwork::mpInstance)->mpSession[2];
                        if (t10 != nullptr) {
                            t10->mCallback.clear(4);
                            sNetwork* t12 = ::sNetwork::mpInstance;
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        } else {
                            nNetwork::Session* t13 = (::sNetwork::mpInstance)->mpSession[3];
                            if (t13 != nullptr) {
                                t13->mCallback.clear(4);
                            }
                            mSessionIndex = index;
                        }
                    }
                }
            }
        } else {
            mSessionIndex = index;
        }
    }
}

static auto ddon_emit_0x01bd8740 __attribute__((used)) = &nNetwork::VoiceChat::getSessionIndex;

void nNetwork::VoiceChat::setMicMute(bool f) {
    if (mInit) {
        extern int setLocalEndpointAttribute(int, int, const void*, int) __asm__("sceVoiceQoSSetLocalEndpointAttribute");
        s32 ret = setLocalEndpointAttribute(mLocalId, 1, &f, 1);
        if (ret == 0) {
            mMicMute = f;
        }
    } else {
        mMicMute = f;
    }
}

static auto ddon_emit_0x01bd8750 __attribute__((used)) = &nNetwork::VoiceChat::isMicMute;

void nNetwork::VoiceChat::setSpeakerVolume(f32 vol) {
    extern int setLocalEndpointAttribute(int, int, const void*, int) __asm__("sceVoiceQoSSetLocalEndpointAttribute");
    if (mInit) {
        s32 ret = setLocalEndpointAttribute(mLocalId, 2, &vol, sizeof(vol));
        if (ret != 0) {
            return;
        }
    }
    mSpeakerVolume = vol;
}

static auto ddon_emit_0x01bd8760 __attribute__((used)) = &nNetwork::VoiceChat::getSpeakerVolume;

void nNetwork::VoiceChat::nativeInit() {
    extern int voiceInit(void*, u32, int) __asm__("sceVoiceQoSInit");
    extern int createLocalEndpoint(int*, int, int, int) __asm__("sceVoiceQoSCreateLocalEndpoint");
    extern int getLocalEndpointAttribute(int, int, void*, int) __asm__("sceVoiceQoSGetLocalEndpointAttribute");
    extern int setLocalEndpointAttribute(int, int, const void*, int) __asm__("sceVoiceQoSSetLocalEndpointAttribute");
    mLocalId = -1;
    for (u32 i = 0; i < 16; ++i) {
        mRemoteId[i] = -1;
        mConnectionId[i] = -1;
    }
    mRegLastTime = MtNetTime::mInstance.getTotalTime();
    s32 ret = sceSysmoduleLoadModule(0x1b);
    if (ret != 0) {
        return;
    }
    ret = voiceInit(mVoiceMemBlock, sizeof(mVoiceMemBlock), 1 << 29);
    if (ret != 0) {
        return;
    }
    ret = createLocalEndpoint(&mLocalId, mNativeUserId, 0, 0);
    if (ret != 0) {
        return;
    }
    ret = getLocalEndpointAttribute(mLocalId, 5, &mMicAttached, sizeof(mMicAttached));
    if (ret != 0) {
        return;
    }
    ret = setLocalEndpointAttribute(mLocalId, 1, &mMicMute, sizeof(mMicMute));
    if (ret != 0) {
        return;
    }
    ret = setLocalEndpointAttribute(mLocalId, 2, &mSpeakerVolume, sizeof(mSpeakerVolume));
    if (ret != 0) {
        return;
    }
    mInit = true;
}

__attribute__((weak)) void nNetwork::VoiceChat::nativeMoveTalker(u32 talker_index, bool update) {
    DDON_STUB("nNetwork::VoiceChat::nativeMoveTalker")
    /* stub */
}

void nNetwork::VoiceChat::moveTalker(u32 i, bool update) {
    if (update) {
        if (mTalker[i].mUpdateTime < MtNetTime::mInstance.getTotalTime()) {
            mTalker[i].mUpdateTime += UPDATE_INTERVAL;
            if (mTalker[i].mUpdateTime < MtNetTime::mInstance.getTotalTime()) {
                mTalker[i].mUpdateTime = MtNetTime::mInstance.getTotalTime() + UPDATE_INTERVAL;
            }
        } else {
            update = false;
        }
        nativeMoveTalker(i, update);
    }
    if (mTalker[i].mTask & Talker::TASK_FINAL) {
        mTalker[i].mTask = 0;
    }
    if (mTalker[i].mInit) {
        if ((mTalker[i].mTask & Talker::TASK_INIT) == 0) {
            mTalker[i].mTask |= Talker::TASK_INIT;
        }
    }
    if (mTalker[i].mLoopback) {
        if ((mTalker[i].mTask & Talker::TASK_LOOPBACK) == 0) {
            mTalker[i].mTask |= Talker::TASK_LOOPBACK;
        }
    }
}

void nNetwork::VoiceChat::process(s32 src_index, const void* data_ptr, u32 data_size) {
    const nNetwork::SessionDatabase* pdb = nullptr;
    if (sNetwork::getInstance()->getSession(mSessionIndex) != nullptr) {
        pdb = sNetwork::getInstance()->getSession(mSessionIndex)->mpDatabase;
    }
    if (pdb == nullptr || !pdb->isOnline()) {
        return;
    }
    s32 member_index = src_index;
    if (mRoute) {
        member_index = pdb->getMemberIndex(src_index);
    }
    if (!pdb->isValid(member_index)) {
        return;
    }
    if (pdb->isMute(member_index)) {
        return;
    }
    if (mRestrict && pdb->isRestrict(member_index)) {
        return;
    }
    if (mMemberId[member_index] != pdb->getId(member_index)) {
        if (!mAutoAdd || !addVoiceMember(member_index)) {
            return;
        }
    }
    nativeProcess(member_index, data_ptr, data_size);
}

void nNetwork::VoiceChat::putVoiceData(u8* pbuf, u32 len, s32 dst, bool rel) {
    // Approximate from the ELF
    if ((::sNetwork::mpInstance)->mpSession[mSessionIndex] == nullptr) {
        return;
    }
    const nNetwork::SessionDatabase* pdb = (::sNetwork::mpInstance)->mpSession[mSessionIndex]->mpDatabase;
    if (pdb == nullptr) {
        return;
    }
    if (mRoute) {
        if (static_cast<unsigned int>(dst) <= 15) {
            if (pdb->isValid(dst)) {
                if (mRoute) {
                    if (rel) {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), pdb->mMemberList[dst].mRouteIndex, mProtocol | 112u, 4u);
                    } else {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), pdb->mMemberList[dst].mRouteIndex, (mProtocol | mPriority) | 96u, 4u);
                    }
                } else {
                    if (rel) {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), pdb->mMemberList[dst].mRouteIndex, mProtocol | 80u, 4u);
                    } else {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), pdb->mMemberList[dst].mRouteIndex, (mProtocol | mPriority) | 64u, 4u);
                    }
                }
            }
        }
    } else {
        if (dst <= 63) {
            if ((pdb->mMemberList[dst].mConfiguration & 16u) == 0) {
                if (mRestrict) {
                    if ((pdb->mMemberList[dst].mConfiguration & 64u) == 0) {
                        if (rel) {
                            (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst, mProtocol | 80u, 4u);
                        } else {
                            (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst, (mProtocol | mPriority) | 64u, 4u);
                        }
                    }
                } else {
                    if (rel) {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst, mProtocol | 80u, 4u);
                    } else {
                        (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst, (mProtocol | mPriority) | 64u, 4u);
                    }
                }
            }
        } else {
            if (mRestrict) {
                if (rel) {
                    (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst | 196672, mProtocol | 80u, 4u);
                } else {
                    (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst | 196672, (mProtocol | mPriority) | 64u, 4u);
                }
            } else {
                if (rel) {
                    (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst | 65600, mProtocol | 80u, 4u);
                } else {
                    (::sNetwork::mpInstance)->mpSession[mSessionIndex]->::nNetwork::Session::put(static_cast<const void*>(pbuf), static_cast<s32>(len), dst | 65600, (mProtocol | mPriority) | 64u, 4u);
                }
            }
        }
    }
}

inline nNetwork::VoiceChat::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::VoiceChat::MyDTI nNetwork::VoiceChat::DTI("nNetwork::VoiceChat", &::MtObject::DTI, 0x40160ul, 0u, 0u);

MtObject* nNetwork::VoiceChat::MyDTI::newInstance() const {
    return new (16u) nNetwork::VoiceChat;
}

const MtDTI& nNetwork::VoiceChat::Talker::getDTI() const {
    return nNetwork::VoiceChat::Talker::DTI;
}

void nNetwork::VoiceChat::Talker::createProperty(MtPropertyList& s) {
    s << ::MtProperty(static_cast<MtObject*>(this), "Init", static_cast<MT_MFUNC>(&::nNetwork::VoiceChat::Talker::init), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Final", static_cast<MT_MFUNC>(&::nNetwork::VoiceChat::Talker::final), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "Loopback", static_cast<MT_MFUNC>(&::nNetwork::VoiceChat::Talker::loopback), 10u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mTask", &mTask, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mInit", &mInit, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mLoopback", &mLoopback, 1u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mDst", &mDst, 0u, 0u);
    s << ::MtProperty(static_cast<MtObject*>(this), "mUpdateTime", &mUpdateTime, 0u, 0u);
}

static auto ddon_emit_0x01bd8e90 __attribute__((used)) = &nNetwork::VoiceChat::Talker::init;

static auto ddon_emit_0x01bd8770 __attribute__((used)) = &nNetwork::VoiceChat::Talker::final;

static auto ddon_emit_0x01bd8ea0 __attribute__((used)) = &nNetwork::VoiceChat::Talker::loopback;

inline nNetwork::VoiceChat::Talker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nNetwork::VoiceChat::Talker::MyDTI nNetwork::VoiceChat::Talker::DTI("nNetwork::VoiceChat::Talker", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* nNetwork::VoiceChat::Talker::MyDTI::newInstance() const {
    return new (16u) ::nNetwork::VoiceChat::Talker;
}

inline bool nNetwork::VoiceChat::nativeAddVoiceMember(s32 member_index) {
    extern int createRemoteEndpoint(int*) __asm__("sceVoiceQoSCreateRemoteEndpoint");
    extern int deleteRemoteEndpoint(int) __asm__("sceVoiceQoSDeleteRemoteEndpoint");
    extern int connect(int*, int, int) __asm__("sceVoiceQoSConnect");
    extern int setConnectionAttribute(int, int, const void*, int) __asm__("sceVoiceQoSSetConnectionAttribute");
    if (createRemoteEndpoint(&mRemoteId[member_index]) != 0) {
        return false;
    }
    if (connect(&mConnectionId[member_index], mLocalId, mRemoteId[member_index]) != 0) {
        deleteRemoteEndpoint(mRemoteId[member_index]);
        mRemoteId[member_index] = -1;
        return false;
    }
    setConnectionAttribute(mConnectionId[member_index], 4, &mBitrate, sizeof(mBitrate));
    return true;
}

inline void nNetwork::VoiceChat::nativeProcess(s32 member_index, const void* data_ptr, u32 data_size) {
    extern int writePacket(int, const void*, unsigned int*) __asm__("sceVoiceQoSWritePacket");
    if (data_size == 1) {
        return;
    }
    if (sNetwork::getInstance()->getSession(mSessionIndex) != nullptr) {
        sNetwork::getInstance()->getSession(mSessionIndex)->mpDatabase->setTalking(member_index, true);
    }
    writePacket(mConnectionId[member_index], data_ptr, &data_size);
}

template void nNetwork::Receiver<nNetwork::VoiceChat>::receive(int, const void*, unsigned int);

