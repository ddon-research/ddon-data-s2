// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetUtilityPS4.h"
#include "MtAllocator.h"
#include "MtCollection.h"
#include "MtDTI.h"
#include "MtMemory.h"
#include "MtMemoryAllocator.h"
#include "MtNetCom.h"
#include "MtNetDevice.h"
#include "MtNetObject.h"
#include "MtObject.h"
#include "MtString.h"
#include "MtThread.h"
#include "../generated/shared/_rtc.h"
#include "../generated/shared/json2.h"
#include "../generated/shared/np_common.h"
#include "../generated/shared/np_matching2.h"
#include "../generated/shared/np_npid.h"
#include "../generated/shared/np_webapi.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using __uint16_t = unsigned short;
using uint16_t = __uint16_t;
using SceNpMatching2ContextId = uint16_t;
extern "C" int sceNpMatching2ContextStop(SceNpMatching2ContextId);
using __uint16_t = unsigned short;
using uint16_t = __uint16_t;
using SceNpMatching2ContextId = uint16_t;
extern "C" int sceNpMatching2DestroyContext(SceNpMatching2ContextId);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiCreateHandle(int32_t);
using _Sizet = long unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
using size_t = _Sizet;
extern "C" int32_t sceNpWebApiCreatePushEventFilter(int32_t, const SceNpWebApiPushEventDataType*, size_t);
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;
using SceNpServiceLabel = uint32_t;
using _Sizet = long unsigned int;
using __int32_t = int;
using int32_t = __int32_t;
using size_t = _Sizet;
extern "C" int32_t sceNpWebApiCreateServicePushEventFilter(int32_t, int32_t, const char*, SceNpServiceLabel, const SceNpWebApiPushEventDataType*, size_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeleteHandle(int32_t, int32_t);
using __int32_t = int;
using int32_t = __int32_t;
extern "C" int32_t sceNpWebApiDeletePushEventFilter(int32_t, int32_t);

const MtDTI& MtNet::Utility::PS4::BlockList::getDTI() const {
    return MtNet::Utility::PS4::BlockList::DTI;
}

void MtNet::Utility::PS4::BlockList::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::BlockList::DTI)->memFree(p_addr);
}

MtObject* MtNet::Utility::PS4::BlockList::MyDTI::newInstance() const {
    return new (16u) ::MtNet::Utility::PS4::BlockList;
}

const MtDTI& MtNet::Utility::PS4::Json::getDTI() const {
    return MtNet::Utility::PS4::Json::DTI;
}

void* MtNet::Utility::PS4::Json::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::Json::DTI)->memAlloc(sz, align, ::MtNet::Utility::PS4::Json::DTI.mID);
}

void MtNet::Utility::PS4::Json::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::Json::DTI)->memFree(p_addr);
}

MtNet::Utility::PS4::Json::~Json() {
    DDON_STUB("MtNet::Utility::PS4::Json::~Json")
    /* stub */
}

__attribute__((weak)) s32 MtNet::Utility::PS4::Json::parseFriendList(MtNet::Utility::PS4::Json::FriendList& list, MT_CTSTR str_ptr) {
    DDON_STUB("MtNet::Utility::PS4::Json::parseFriendList")
    return {};
}

__attribute__((weak)) s32 MtNet::Utility::PS4::Json::parseBlockList(MtNet::Utility::PS4::Json::BlockList& list, MT_CTSTR str_ptr) {
    DDON_STUB("MtNet::Utility::PS4::Json::parseBlockList")
    return {};
}

__attribute__((weak)) s32 MtNet::Utility::PS4::Json::constructSession(MtStringEx<4096>& ret_str, int64_t join_max, MtNetCom::IInvitePS4::SessionParam* invite_param_ptr) {
    DDON_STUB("MtNet::Utility::PS4::Json::constructSession")
    return {};
}

__attribute__((weak)) s32 MtNet::Utility::PS4::Json::constructPlayedWith(MtNet::Utility::PS4::MtNetString& ret_str, SceNpOnlineId* self_id_ptr, SceNpTitleId* title_id_ptr, SceNpOnlineId* online_id_tbl, size_t online_id_num, MtStringEx<1024>* explain_str_ptr) {
    DDON_STUB("MtNet::Utility::PS4::Json::constructPlayedWith")
    return {};
}

void* MtNet::Utility::PS4::Json::allocate(size_t size, void* arg_ptr) {
    return ::MtMemory::mpAllocatorType[7]->memAlloc(size, 16u);
}

void MtNet::Utility::PS4::Json::deallocate(void* ptr, void* arg_ptr) {
    ::MtMemory::mpAllocatorType[7]->memFree(ptr);
}

const sce::Json::Value& MtNet::Utility::PS4::Json::nullAccessCallback(sce::Json::ValueType accesstype, const sce::Json::Value* parent_ptr, void* context_ptr) {
    return static_cast<const MtNet::Utility::PS4::Json*>(context_ptr)->mNull;
}

MtNet::Utility::PS4::Json* MtNet::Utility::PS4::Json::mInstancePtr;

__attribute__((weak)) MtObject* MtNet::Utility::PS4::Json::MyDTI::newInstance() const {
    DDON_STUB("MtNet::Utility::PS4::Json::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& MtNet::Utility::PS4::Match::getDTI() const {
    return MtNet::Utility::PS4::Match::DTI;
}

void* MtNet::Utility::PS4::Match::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::Match::DTI)->memAlloc(sz, align, ::MtNet::Utility::PS4::Match::DTI.mID);
}

MtNet::Utility::PS4::Match::Match(SceUserServiceUserId user_id, SceNpMatching2CreateContextParam& context_param) {
    mSceUserId = user_id;
    mContextParam = context_param;
    mIsContextStopped = false;
    mIsContextStarted = false;
    mIsContextStartOver = false;
    mContextId = 0;
    mServerId = 0;
    mContextOwnerPtr = nullptr;
    mContextTermPhase = 0;
    mContextStartResult = 0;
    mContextStartPhase = 0;
    mContextError = 0;
    mContextAsyncResult = 0;
}

MtNet::Utility::PS4::Match::~Match() {
    return;
}

s32 MtNet::Utility::PS4::Match::termContext(const MtNetObject& owner_obj) {
    if (mContextOwnerPtr != nullptr) {
        if ((&owner_obj) == mContextOwnerPtr) {
            if (mContextTermPhase != 2) {
                if (mContextTermPhase == 1) {
                    if (!mIsContextStopped) {
                        if (mIsContextStartOver) {
                            mContextTermPhase = 2;
                        }
                    } else {
                        mContextTermPhase = 2;
                    }
                } else {
                    if (mContextTermPhase == 0) {
                        if (mIsContextStarted) {
                            if (::sceNpMatching2ContextStop(mContextId) > -1) {
                                mContextTermPhase = 1;
                            } else {
                                mContextTermPhase = 2;
                            }
                        } else {
                            mContextTermPhase = 2;
                        }
                    }
                }
                return 0;
            } else {
                if (mContextId != 0) {
                    ::sceNpMatching2DestroyContext(mContextId);
                    mContextId = 0;
                }
                mIsContextStarted = false;
                mIsContextStartOver = false;
                mIsContextStopped = false;
                mContextError = 0;
                mContextTermPhase = 0;
                mContextOwnerPtr = nullptr;
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        mContextOwnerPtr = &owner_obj;
        if (mContextTermPhase != 2) {
            if (mContextTermPhase == 1) {
                if (!mIsContextStopped) {
                    if (mIsContextStartOver) {
                        mContextTermPhase = 2;
                    }
                } else {
                    mContextTermPhase = 2;
                }
            } else {
                if (mContextTermPhase == 0) {
                    if (mIsContextStarted) {
                        if (::sceNpMatching2ContextStop(mContextId) > -1) {
                            mContextTermPhase = 1;
                        } else {
                            mContextTermPhase = 2;
                        }
                    } else {
                        mContextTermPhase = 2;
                    }
                }
            }
            return 0;
        } else {
            if (mContextId != 0) {
                ::sceNpMatching2DestroyContext(mContextId);
                mContextId = 0;
            }
            mIsContextStarted = false;
            mIsContextStartOver = false;
            mIsContextStopped = false;
            mContextError = 0;
            mContextTermPhase = 0;
            mContextOwnerPtr = nullptr;
            return 1;
        }
    }
}

void MtNet::Utility::PS4::Match::setContextEvent(SceNpMatching2ContextId context_id, SceNpMatching2Event event_id, SceNpMatching2EventCause event_cause, int error_code) {
    if (mContextId != context_id) {
        return;
    }
    if (event_id != 28417) {
        if (event_id == 28419) {
            mIsContextStopped = true;
        } else {
            if (event_id == 28418) {
                mIsContextStarted = true;
                if (error_code > -1) {
                    mContextAsyncResult = 1;
                } else {
                    mContextAsyncResult = error_code;
                }
            }
        }
    } else {
        mIsContextStartOver = true;
        if (error_code > -1) {
            mContextError = -2141909971;
        } else {
            mContextError = error_code;
        }
    }
}

MtObject* MtNet::Utility::PS4::Match::MyDTI::newInstance() const {
    return new (16u) ::MtNet::Utility::PS4::Match;
}

const MtDTI& MtNet::Utility::PS4::MtNetString::getDTI() const {
    return MtNet::Utility::PS4::MtNetString::DTI;
}

MtNet::Utility::PS4::MtNetString::~MtNetString() {
    if (mBufSize == 0) {
        return;
    }
    ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::MtNetString::DTI)->memFree(static_cast<void*>(mBufPtr));
}

MtObject* MtNet::Utility::PS4::MtNetString::MyDTI::newInstance() const {
    return new (16u) ::MtNet::Utility::PS4::MtNetString;
}

MtNet::Utility::PS4::PsPlus::~PsPlus() {
    mIsProcess = false;
}

MtNet::Utility::PS4::WebApi::~WebApi() {
    mIsProcess = false;
}

const MtDTI& MtNet::Utility::PS4::MtNetThread::getDTI() const {
    return MtNet::Utility::PS4::MtNetThread::DTI;
}

MtObject* MtNet::Utility::PS4::MtNetThread::MyDTI::newInstance() const {
    return new (16u) MtNetThread(0x1000u, nullptr, nullptr);
}

const MtDTI& MtNet::Utility::PS4::PsPlus::getDTI() const {
    return MtNet::Utility::PS4::PsPlus::DTI;
}

__attribute__((weak)) void MtNet::Utility::PS4::PsPlus::execute(void* param_ptr) {
    DDON_STUB("MtNet::Utility::PS4::PsPlus::execute")
    /* stub */
}

__attribute__((weak)) MtObject* MtNet::Utility::PS4::PsPlus::MyDTI::newInstance() const {
    DDON_STUB("MtNet::Utility::PS4::PsPlus::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& MtNet::Utility::PS4::ReqCtx::getDTI() const {
    return MtNet::Utility::PS4::ReqCtx::DTI;
}

MtNet::Utility::PS4::ReqCtx::ReqCtx(const void* owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType req_type, size_t send_size, size_t recv_size) : mSendStr(send_size), mRecvStr(recv_size) {
    mRecvSize = 0;
    mOwnerPtr = owner_ptr;
    mReqType = req_type;
    memset(mArgPtrTbl, 0, sizeof(mArgPtrTbl));
    mErrorNo = 0;
    mIsReady = false;
    mIsComplete = false;
    mRequestId = 0;
}

__attribute__((noinline)) MtNet::Utility::PS4::ReqCtx::~ReqCtx() {
    DDON_STUB("MtNet::Utility::PS4::ReqCtx::~ReqCtx")
    /* stub */
}

MtObject* MtNet::Utility::PS4::ReqCtx::MyDTI::newInstance() const {
    return new (16u) ReqCtx;
}

const MtDTI& MtNet::Utility::PS4::WebApi::getDTI() const {
    return MtNet::Utility::PS4::WebApi::DTI;
}

void* MtNet::Utility::PS4::WebApi::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::WebApi::DTI)->memAlloc(sz, align, ::MtNet::Utility::PS4::WebApi::DTI.mID);
}

MtNet::Utility::PS4::WebApi::WebApi() : MtNet::Utility::PS4::MtNetThread(0x80000, nullptr, nullptr) {
    mReqCtxPtrArray.clear(true);
    memset(mReqDenyTbl, 0, sizeof(mReqDenyTbl));
    mLastTime = 0;
    mIsProcess = true;
    resume();
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqInitialize(const void* owner_ptr, int32_t lib_ctx_id, SceNpServiceLabel service_label, bool disuse_friend, bool disuse_presence, bool disuse_match, bool disuse_entitlement) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiInitialize, 0, 0);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(lib_ctx_id));
    req_ptr->mArgPtrTbl[1] = reinterpret_cast<void*>(static_cast<uintptr_t>(service_label));
    req_ptr->mArgPtrTbl[2] = reinterpret_cast<void*>(static_cast<uintptr_t>(disuse_friend));
    req_ptr->mArgPtrTbl[3] = reinterpret_cast<void*>(static_cast<uintptr_t>(disuse_presence));
    req_ptr->mArgPtrTbl[4] = reinterpret_cast<void*>(static_cast<uintptr_t>(disuse_match));
    req_ptr->mArgPtrTbl[5] = reinterpret_cast<void*>(static_cast<uintptr_t>(disuse_entitlement));
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollInitialize(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result, int32_t& normal_filter_id, int32_t& service_handle_id, int32_t& service_filter_id) {
    // Approximate from the ELF
    bool b9_0;
    if (req_ptr->mIsComplete) {
        if (req_ptr->mErrorNo != 0) {
            result = req_ptr->mErrorNo;
        } else {
            result = 0;
            normal_filter_id = static_cast<int32_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(req_ptr) + 192));
            service_handle_id = static_cast<int32_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(req_ptr) + 200));
            service_filter_id = static_cast<int32_t>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(req_ptr) + 208));
        }
        lock();
        u32 v1_0 = mReqCtxPtrArray.mLength;
        if (v1_0 != 0) {
            MtObject* * v1_1 = mReqCtxPtrArray.mpArray;
            unsigned int i1_3 = 0;
            u32 v4_0;
            unsigned int v5_1;
            u32 v5_2;
            unsigned int v5_3;
            for (;;) {
                if (req_ptr == v1_1[i1_3]) {
                    if (!mReqCtxPtrArray.mAutoDelete) {
                        v4_0 = v1_0;
                    } else {
                        if (req_ptr == nullptr) {
                            v4_0 = v1_0;
                        } else {
                            delete req_ptr;
                            v4_0 = mReqCtxPtrArray.mLength;
                        }
                    }
                    if ((i1_3 + 1u) < v4_0) {
                        v5_1 = i1_3 + 1u;
                        v5_2 = v4_0;
                        v5_3 = i1_3;
                        for (;;) {
                            mReqCtxPtrArray.mpArray[v5_3] = mReqCtxPtrArray.mpArray[v5_1];
                            if (v5_2 != (v5_1 + 1u)) {
                                v5_3 = v5_1;
                                v5_1 = v5_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mReqCtxPtrArray.mLength = v4_0 - 1u;
                    break;
                } else {
                    if ((i1_3 + 1u) < v1_0) {
                        i1_3 = i1_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (req_ptr != nullptr) {
            delete req_ptr;
        }
        unlock();
        b9_0 = true;
    } else {
        b9_0 = false;
    }
    return b9_0;
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqGetFriendList(const void* owner_ptr, int32_t usr_ctx_id, SceNpOnlineId* online_id_ptr, s32 offset) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetFriendList, 1024, 262144);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(usr_ctx_id));
    req_ptr->mArgPtrTbl[1] = online_id_ptr;
    req_ptr->mArgPtrTbl[2] = reinterpret_cast<void*>(static_cast<intptr_t>(offset));
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollGetFriendList(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result, MtNet::Utility::PS4::Json::FriendList& list) {
    // Approximate from the ELF
    bool b9_0;
    if (req_ptr->mIsComplete) {
        s32 v0_0;
        if (req_ptr->mErrorNo != 0) {
            v0_0 = req_ptr->mErrorNo;
        } else {
            v0_0 = (::MtNet::Utility::PS4::Json::mInstancePtr)->::MtNet::Utility::PS4::Json::parseFriendList(list, req_ptr->mRecvStr.mBufPtr);
        }
        result = v0_0;
        lock();
        u32 v1_0 = mReqCtxPtrArray.mLength;
        if (v1_0 != 0) {
            MtObject* * v1_1 = mReqCtxPtrArray.mpArray;
            unsigned int i1_3 = 0;
            u32 v4_0;
            unsigned int v5_1;
            u32 v5_2;
            unsigned int v5_3;
            for (;;) {
                if (req_ptr == v1_1[i1_3]) {
                    if (!mReqCtxPtrArray.mAutoDelete) {
                        v4_0 = v1_0;
                    } else {
                        if (req_ptr == nullptr) {
                            v4_0 = v1_0;
                        } else {
                            delete req_ptr;
                            v4_0 = mReqCtxPtrArray.mLength;
                        }
                    }
                    if ((i1_3 + 1u) < v4_0) {
                        v5_1 = i1_3 + 1u;
                        v5_2 = v4_0;
                        v5_3 = i1_3;
                        for (;;) {
                            mReqCtxPtrArray.mpArray[v5_3] = mReqCtxPtrArray.mpArray[v5_1];
                            if (v5_2 != (v5_1 + 1u)) {
                                v5_3 = v5_1;
                                v5_1 = v5_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mReqCtxPtrArray.mLength = v4_0 - 1u;
                    break;
                } else {
                    if ((i1_3 + 1u) < v1_0) {
                        i1_3 = i1_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (req_ptr != nullptr) {
            delete req_ptr;
        }
        unlock();
        b9_0 = true;
    } else {
        b9_0 = false;
    }
    return b9_0;
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqGetBlockList(const void* owner_ptr, int32_t usr_ctx_id, SceNpOnlineId* online_id_ptr, s32 offset) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetBlockList, 1024, 262144);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(usr_ctx_id));
    req_ptr->mArgPtrTbl[1] = online_id_ptr;
    req_ptr->mArgPtrTbl[2] = reinterpret_cast<void*>(static_cast<intptr_t>(offset));
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollGetBlockList(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result, MtNet::Utility::PS4::Json::BlockList& list) {
    // Approximate from the ELF
    bool b9_0;
    if (req_ptr->mIsComplete) {
        s32 v0_0;
        if (req_ptr->mErrorNo != 0) {
            v0_0 = req_ptr->mErrorNo;
        } else {
            v0_0 = (::MtNet::Utility::PS4::Json::mInstancePtr)->::MtNet::Utility::PS4::Json::parseBlockList(list, req_ptr->mRecvStr.mBufPtr);
        }
        result = v0_0;
        lock();
        u32 v1_0 = mReqCtxPtrArray.mLength;
        if (v1_0 != 0) {
            MtObject* * v1_1 = mReqCtxPtrArray.mpArray;
            unsigned int i1_3 = 0;
            u32 v4_0;
            unsigned int v5_1;
            u32 v5_2;
            unsigned int v5_3;
            for (;;) {
                if (req_ptr == v1_1[i1_3]) {
                    if (!mReqCtxPtrArray.mAutoDelete) {
                        v4_0 = v1_0;
                    } else {
                        if (req_ptr == nullptr) {
                            v4_0 = v1_0;
                        } else {
                            delete req_ptr;
                            v4_0 = mReqCtxPtrArray.mLength;
                        }
                    }
                    if ((i1_3 + 1u) < v4_0) {
                        v5_1 = i1_3 + 1u;
                        v5_2 = v4_0;
                        v5_3 = i1_3;
                        for (;;) {
                            mReqCtxPtrArray.mpArray[v5_3] = mReqCtxPtrArray.mpArray[v5_1];
                            if (v5_2 != (v5_1 + 1u)) {
                                v5_3 = v5_1;
                                v5_1 = v5_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mReqCtxPtrArray.mLength = v4_0 - 1u;
                    break;
                } else {
                    if ((i1_3 + 1u) < v1_0) {
                        i1_3 = i1_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (req_ptr != nullptr) {
            delete req_ptr;
        }
        unlock();
        b9_0 = true;
    } else {
        b9_0 = false;
    }
    return b9_0;
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqSetPresenceGameStatus(const void* owner_ptr, int32_t usr_ctx_id, SceNpOnlineId* online_id_ptr, MtStringEx<256>* status_str_ptr) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameStatus, 1024, 1024);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(usr_ctx_id));
    req_ptr->mArgPtrTbl[1] = online_id_ptr;
    req_ptr->mArgPtrTbl[2] = status_str_ptr;
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollSetPresenceGameStatus(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result) {
    return pollCommon(req_ptr, result);
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqSetPresenceGameData(const void* owner_ptr, int32_t usr_ctx_id, SceNpOnlineId* online_id_ptr, void* data_ptr, s32 data_size) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameData, 1024, 1024);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(usr_ctx_id));
    req_ptr->mArgPtrTbl[1] = online_id_ptr;
    req_ptr->mArgPtrTbl[2] = data_ptr;
    req_ptr->mArgPtrTbl[3] = reinterpret_cast<void*>(static_cast<intptr_t>(data_size));
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollSetPresenceGameData(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result) {
    return pollCommon(req_ptr, result);
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqSetPlayedWith(const void* owner_ptr, int32_t usr_ctx_id, SceNpOnlineId* self_id_ptr, SceNpTitleId* title_id_ptr, SceNpOnlineId* online_id_tbl, size_t online_id_num, MtStringEx<1024>* explain_str_ptr) {
    MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = reqNew(owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPlayedWith, 16384, 16384);
    req_ptr->mArgPtrTbl[0] = reinterpret_cast<void*>(static_cast<intptr_t>(usr_ctx_id));
    req_ptr->mArgPtrTbl[1] = self_id_ptr;
    req_ptr->mArgPtrTbl[2] = title_id_ptr;
    req_ptr->mArgPtrTbl[3] = online_id_tbl;
    req_ptr->mArgPtrTbl[4] = reinterpret_cast<void*>(online_id_num);
    req_ptr->mArgPtrTbl[5] = explain_str_ptr;
    req_ptr->mIsReady = true;
    return req_ptr;
}

bool MtNet::Utility::PS4::WebApi::pollSetPlayedWith(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result) {
    return pollCommon(req_ptr, result);
}

MtNet::Utility::PS4::ReqCtxPtr MtNet::Utility::PS4::WebApi::reqNew(const void* owner_ptr, MtNet::Utility::PS4::ReqCtx::ReqType req_type, size_t send_size, size_t recv_size) {
    lock();
    // workaround
    MtNet::Utility::PS4::ReqCtxPtr req_ptr = new (MtNet::Utility::PS4::ReqCtx::operator new(sizeof(MtNet::Utility::PS4::ReqCtx), 16u)) MtNet::Utility::PS4::ReqCtx(owner_ptr, req_type, send_size, recv_size);
    mReqCtxPtrArray.add(req_ptr);
    unlock();
    return req_ptr;
}

void MtNet::Utility::PS4::WebApi::execute(void* param_ptr) {
    elapsedTimerInit();
    MtNet::Utility::PS4::ReqCtxPtr req_ptr;
    while (mIsProcess) {
        u64 ela_time = elapsedTime();
        if (ela_time > 0) {
            for (u32 i = 0; i < 16; i++) {
                if (mReqDenyTbl[i].mTime < ela_time) {
                    mReqDenyTbl[i].mTime = 0;
                } else {
                    mReqDenyTbl[i].mTime -= ela_time;
                }
            }
        }
        req_ptr = nullptr;
        {
            MtNet::Utility::PS4::MtNetThread::ScopedLock sl(this);
            for (u32 i = 0; i < mReqCtxPtrArray.length(); i++) {
                if (mReqCtxPtrArray[i]->isComplete()) {
                    continue;
                }
                if (mReqCtxPtrArray[i]->isReady()) {
                    req_ptr = mReqCtxPtrArray[i];
                }
                break;
            }
        }
        if (!req_ptr) {
            sleep(100);
            continue;
        }
        if (mReqDenyTbl[req_ptr->getReqType()].mTime) {
            req_ptr->setError(mReqDenyTbl[req_ptr->getReqType()].mReason);
            req_ptr->setComplete();
            continue;
        }
        switch (req_ptr->getReqType()) {
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiInitialize:
            initialize(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetFriendList:
            getFriendList(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetBlockList:
            getBlockList(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameStatus:
            setPresenceGameStatus(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPresenceGameData:
            setPresenceGameData(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetPresenceGameData:
            getPresenceGameData(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiCreateWebSession:
            createWebSession(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiJoinWebSession:
            joinWebSession(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiLeaveWebSession:
            leaveWebSession(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetWebSessionRoot:
            getWebSessionRoot(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetWebSessionData:
            getWebSessionData(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetPlayedWith:
            setPlayedWith(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetEntitlementByRange:
            getEntitlementByRange(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiGetEntitlementById:
            getEntitlementById(req_ptr);
            break;
        case MtNet::Utility::PS4::ReqCtx::ReqType_WebApiSetEntitlement:
            setEntitlement(req_ptr);
            break;
        }
        req_ptr->setComplete();
    }
}

bool MtNet::Utility::PS4::WebApi::pollCommon(MtNet::Utility::PS4::ReqCtxPtr req_ptr, s32& result) {
    // Approximate from the ELF
    bool b8_0;
    if (req_ptr->mIsComplete) {
        result = req_ptr->mErrorNo;
        lock();
        u32 v0_0 = mReqCtxPtrArray.mLength;
        if (v0_0 != 0) {
            MtObject* * v0_1 = mReqCtxPtrArray.mpArray;
            unsigned int i0_3 = 0;
            u32 v3_0;
            unsigned int v4_1;
            u32 v4_2;
            unsigned int v4_3;
            for (;;) {
                if (req_ptr == v0_1[i0_3]) {
                    if (!mReqCtxPtrArray.mAutoDelete) {
                        v3_0 = v0_0;
                    } else {
                        if (req_ptr == nullptr) {
                            v3_0 = v0_0;
                        } else {
                            delete req_ptr;
                            v3_0 = mReqCtxPtrArray.mLength;
                        }
                    }
                    if ((i0_3 + 1u) < v3_0) {
                        v4_1 = i0_3 + 1u;
                        v4_2 = v3_0;
                        v4_3 = i0_3;
                        for (;;) {
                            mReqCtxPtrArray.mpArray[v4_3] = mReqCtxPtrArray.mpArray[v4_1];
                            if (v4_2 != (v4_1 + 1u)) {
                                v4_3 = v4_1;
                                v4_1 = v4_1 + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    mReqCtxPtrArray.mLength = v3_0 - 1u;
                    break;
                } else {
                    if ((i0_3 + 1u) < v0_0) {
                        i0_3 = i0_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (req_ptr != nullptr) {
            delete req_ptr;
        }
        unlock();
        b8_0 = true;
    } else {
        b8_0 = false;
    }
    return b8_0;
}

void MtNet::Utility::PS4::WebApi::initialize(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t lib_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpServiceLabel service_label = static_cast<SceNpServiceLabel>(reinterpret_cast<uintptr_t>(req_ptr->getArg(1)));
    bool disuse_friend = req_ptr->getArg(2) != nullptr;
    bool disuse_presence = req_ptr->getArg(3) != nullptr;
    bool disuse_match = req_ptr->getArg(4) != nullptr;
    bool disuse_entitlement = req_ptr->getArg(5) != nullptr;
    s32 ret;
    int32_t normal_filter_id = -1;
    int32_t service_handle_id = -1;
    int32_t service_filter_id = -1;
    do {
        SceNpWebApiPushEventDataType normal_push_type_tbl[8];
        memset(normal_push_type_tbl, 0, sizeof(normal_push_type_tbl));
        s32 num = 0;
        if (!disuse_friend) {
            MtString::copy(normal_push_type_tbl[num++].val, "np:service:friendlist:friend", sizeof(normal_push_type_tbl[0].val) - 1);
        }
        if (!disuse_presence) {
            MtString::copy(normal_push_type_tbl[num++].val, "np:service:presence:onlineStatus", sizeof(normal_push_type_tbl[0].val) - 1);
        }
        if (!disuse_match) {
            MtString::copy(normal_push_type_tbl[num++].val, "np:service:blocklist", sizeof(normal_push_type_tbl[0].val) - 1);
        }
        if (num > 0) {
            ret = ::sceNpWebApiCreatePushEventFilter(lib_ctx_id, normal_push_type_tbl, num);
            if (ret < 0) {
                req_ptr->setError(ret);
                break;
            }
            normal_filter_id = ret;
        }
        if (!disuse_presence) {
            ret = ::sceNpWebApiCreateHandle(lib_ctx_id);
            if (ret < 0) {
                req_ptr->setError(ret);
                break;
            }
            service_handle_id = ret;
            SceNpWebApiPushEventDataType service_push_type_tbl[2];
            memset(service_push_type_tbl, 0, sizeof(service_push_type_tbl));
            MtString::copy(service_push_type_tbl[0].val, "np:service:presence:gameStatus", sizeof(service_push_type_tbl[0].val) - 1);
            MtString::copy(service_push_type_tbl[1].val, "np:service:presence:gameData", sizeof(service_push_type_tbl[1].val) - 1);
            ret = ::sceNpWebApiCreateServicePushEventFilter(lib_ctx_id, service_handle_id, "inGamePresence", service_label, service_push_type_tbl, 2);
            if (ret < 0) {
                req_ptr->setError(ret);
                break;
            }
            service_filter_id = ret;
        }
        req_ptr->setArg(2, reinterpret_cast<void*>(static_cast<intptr_t>(normal_filter_id)));
        req_ptr->setArg(3, reinterpret_cast<void*>(static_cast<intptr_t>(service_handle_id)));
        req_ptr->setArg(4, reinterpret_cast<void*>(static_cast<intptr_t>(service_filter_id)));
        return;
    } while (false);
    if (service_handle_id >= 0) {
        ::sceNpWebApiDeleteHandle(lib_ctx_id, service_handle_id);
    }
    if (normal_filter_id >= 0) {
        ::sceNpWebApiDeletePushEventFilter(lib_ctx_id, normal_filter_id);
    }
}

__attribute__((weak)) void MtNet::Utility::PS4::WebApi::createWebSession(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    DDON_STUB("MtNet::Utility::PS4::WebApi::createWebSession")
    /* stub */
}

__attribute__((weak)) void MtNet::Utility::PS4::WebApi::sendRequest(MtNet::Utility::PS4::ReqCtxPtr req_ptr, int32_t usr_ctx_id, MT_CTSTR api_group_ptr, MT_CTSTR req_path, SceNpWebApiHttpMethod req_method, const SceNpWebApiContentParameter* cont_param_ptr, const void* req_data_ptr, size_t req_data_size, void* res_buf_ptr, size_t res_buf_size, size_t& read_size) {
    DDON_STUB("MtNet::Utility::PS4::WebApi::sendRequest")
    /* stub */
}

MtNet::Utility::PS4::WebApi* MtNet::Utility::PS4::WebApi::mInstancePtr;

MtObject* MtNet::Utility::PS4::WebApi::MyDTI::newInstance() const {
    return new (16u) WebApi;
}

inline MtNet::Utility::PS4::MtNetString::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::MtNetString::MyDTI MtNet::Utility::PS4::MtNetString::DTI("MtNetString", &::MtNetObject::DTI, 56ul, 0u, 0u);

inline MtNet::Utility::PS4::ReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::ReqCtx::MyDTI MtNet::Utility::PS4::ReqCtx::DTI("ReqCtx", &::MtNetObject::DTI, 256ul, 0u, 0u);

inline MtNet::Utility::PS4::Json::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::Json::MyDTI MtNet::Utility::PS4::Json::DTI("Json", &::MtNetObject::DTI, 80ul, 0u, 0u);

inline MtNet::Utility::PS4::MtNetThread::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::MtNetThread::MyDTI MtNet::Utility::PS4::MtNetThread::DTI("MtNetThread", &::MtThread::DTI, 112ul, 0u, 0u);

inline MtNet::Utility::PS4::WebApi::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::WebApi::MyDTI MtNet::Utility::PS4::WebApi::DTI("WebApi", &::MtNet::Utility::PS4::MtNetThread::DTI, 416ul, 0u, 0u);

inline MtNet::Utility::PS4::PsPlus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::PsPlus::MyDTI MtNet::Utility::PS4::PsPlus::DTI("PsPlus", &::MtNet::Utility::PS4::MtNetThread::DTI, 128ul, 0u, 0u);

inline MtNet::Utility::PS4::Match::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::Match::MyDTI MtNet::Utility::PS4::Match::DTI("Match", &::MtNetObject::DTI, 120ul, 0u, 0u);

inline MtNet::Utility::PS4::BlockList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNet::Utility::PS4::BlockList::MyDTI MtNet::Utility::PS4::BlockList::DTI("BlockList", &::MtNetObject::DTI, 3640ul, 0u, 0u);

inline void* MtNet::Utility::PS4::MtNetThread::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::MtNet::Utility::PS4::MtNetThread::DTI)->memAlloc(sz, align, ::MtNet::Utility::PS4::MtNetThread::DTI.getID());
}

inline void* MtNet::Utility::PS4::ReqCtx::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(DTI)->memAlloc(static_cast<u32>(sz), align, DTI.getID());
}

inline u64 MtNet::Utility::PS4::WebApi::elapsedTime() {
    SceKernelTimespec tp;
    ::sceKernelClockGettime(4, &tp);
    u64 now_time = static_cast<u64>(tp.tv_sec) * 1000 + static_cast<u64>(tp.tv_nsec) / 1000000;
    u64 ela_time = now_time - mLastTime;
    mLastTime = now_time;
    return ela_time;
}

inline void MtNet::Utility::PS4::WebApi::elapsedTimerInit() {
    SceKernelTimespec tp;
    ::sceKernelClockGettime(4, &tp);
    mLastTime = static_cast<u64>(tp.tv_sec) * 1000 + static_cast<u64>(tp.tv_nsec) / 1000000;
}

inline void MtNet::Utility::PS4::WebApi::getBlockList(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    s32 offset = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(2)));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/%s/blockList?fields=npId&avatarSize=s&limit=%d&offset=%d", online_id_ptr->data, 500, offset);
    sendRequest(req_ptr, usr_ctx_id, "userProfile", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getEntitlementById(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    MtNet::Utility::PS4::Json::EntitlementId* ent_id_ptr = static_cast<MtNet::Utility::PS4::Json::EntitlementId*>(req_ptr->getArg(1));
    SceNpServiceLabel service_label = static_cast<SceNpServiceLabel>(reinterpret_cast<uintptr_t>(req_ptr->getArg(2)));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/me/entitlements/%s?service_label=%d", static_cast<MT_CTSTR>(*ent_id_ptr), service_label);
    sendRequest(req_ptr, usr_ctx_id, "entitlement", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getEntitlementByRange(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    s32 offset = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(1)));
    s32 max_count = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(2)));
    SceNpServiceLabel service_label = static_cast<SceNpServiceLabel>(reinterpret_cast<uintptr_t>(req_ptr->getArg(3)));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/me/entitlements?entitlement_type=service&start=%d&size=%d&service_label=%d", offset, max_count, service_label);
    sendRequest(req_ptr, usr_ctx_id, "entitlement", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getFriendList(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    s32 offset = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(2)));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/%s/friendList?friendStatus=friend&fields=npId&presenceType=incontext&limit=%d&offset=%d", online_id_ptr->data, 500, offset);
    sendRequest(req_ptr, usr_ctx_id, "userProfile", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getPresenceGameData(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/%s/presence?type=incontext", online_id_ptr->data);
    sendRequest(req_ptr, usr_ctx_id, "userProfile", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getWebSessionData(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpSessionId* np_session_id = static_cast<SceNpSessionId*>(req_ptr->getArg(1));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/sessions/%s/sessionData", np_session_id->data);
    sendRequest(req_ptr, usr_ctx_id, "sessionInvitation", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::getWebSessionRoot(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpSessionId* np_session_id = static_cast<SceNpSessionId*>(req_ptr->getArg(1));
    MT_STR languages = static_cast<MT_STR>(req_ptr->getArg(2));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/sessions/%s?fields=%s&npLanguage=%s", np_session_id->data, "@default", languages);
    sendRequest(req_ptr, usr_ctx_id, "sessionInvitation", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_GET, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::joinWebSession(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpSessionId* np_session_id = static_cast<SceNpSessionId*>(req_ptr->getArg(1));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/sessions/%s/members", np_session_id->data);
    SceNpWebApiContentParameter cont_param;
    memset(&cont_param, 0, sizeof(cont_param));
    cont_param.pContentType = "application/json; charset=utf-8";
    sendRequest(req_ptr, usr_ctx_id, "sessionInvitation", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_POST, &cont_param, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::leaveWebSession(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpSessionId* np_session_id = static_cast<SceNpSessionId*>(req_ptr->getArg(1));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(2));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/sessions/%s/members/%s", np_session_id->data, online_id_ptr->data);
    sendRequest(req_ptr, usr_ctx_id, "sessionInvitation", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_DELETE, nullptr, nullptr, 0, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::setEntitlement(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    s32 count = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(1)));
    MtNet::Utility::PS4::Json::EntitlementId* ent_id_ptr = static_cast<MtNet::Utility::PS4::Json::EntitlementId*>(req_ptr->getArg(2));
    SceNpServiceLabel service_label = static_cast<SceNpServiceLabel>(reinterpret_cast<uintptr_t>(req_ptr->getArg(3)));
    MtStringEx<1024> req_path_str;
    MtStringEx<1024> req_data_str;
    req_path_str.format("/v1/users/me/entitlements/%s?service_label=%d", static_cast<MT_CTSTR>(*ent_id_ptr), service_label);
    req_data_str.format("{\"use_count\":%d}", count);
    SceNpWebApiContentParameter cont_param;
    memset(&cont_param, 0, sizeof(cont_param));
    cont_param.contentLength = req_data_str.length();
    cont_param.pContentType = "application/json; charset=utf-8";
    sendRequest(req_ptr, usr_ctx_id, "entitlement", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_PUT, &cont_param, req_data_str, req_data_str.length(), req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::setPlayedWith(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* self_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    SceNpTitleId* title_id_ptr = static_cast<SceNpTitleId*>(req_ptr->getArg(2));
    SceNpOnlineId* online_id_tbl = static_cast<SceNpOnlineId*>(req_ptr->getArg(3));
    size_t online_id_num = reinterpret_cast<size_t>(req_ptr->getArg(4));
    MtStringEx<1024>* explain_str_ptr = static_cast<MtStringEx<1024>*>(req_ptr->getArg(5));
    MtStringEx<1024> req_path_str;
    req_path_str.format("/v1/users/%s/feed", self_id_ptr->data);
    MtNet::Utility::PS4::Json::mInstancePtr->constructPlayedWith(req_ptr->getSendStr(), self_id_ptr, title_id_ptr, online_id_tbl, online_id_num, explain_str_ptr);
    SceNpWebApiContentParameter cont_param;
    memset(&cont_param, 0, sizeof(cont_param));
    size_t send_size = req_ptr->getSendStr().length();
    cont_param.contentLength = send_size;
    cont_param.pContentType = "application/json; charset=utf-8";
    sendRequest(req_ptr, usr_ctx_id, "activityFeed", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_POST, &cont_param, req_ptr->getSendStr().buf(), send_size, req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::setPresenceGameData(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    void* data_ptr = req_ptr->getArg(2);
    s32 data_size = static_cast<s32>(reinterpret_cast<intptr_t>(req_ptr->getArg(3)));
    char base64_str[256];
    MtStringEx<1024> req_path_str;
    MtStringEx<1024> req_data_str;
    req_path_str.format("/v1/users/%s/presence/gameData", online_id_ptr->data);
    memset(base64_str, 0, sizeof(base64_str));
    ::MtNetBase64::encode(data_ptr, data_size, base64_str, sizeof(base64_str));
    req_data_str.format("{\"gameData\":\"%s\"}", base64_str);
    SceNpWebApiContentParameter cont_param;
    memset(&cont_param, 0, sizeof(cont_param));
    cont_param.contentLength = req_data_str.length();
    cont_param.pContentType = "application/json; charset=utf-8";
    sendRequest(req_ptr, usr_ctx_id, "userProfile", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_PUT, &cont_param, req_data_str, req_data_str.length(), req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

inline void MtNet::Utility::PS4::WebApi::setPresenceGameStatus(MtNet::Utility::PS4::ReqCtxPtr req_ptr) {
    int32_t usr_ctx_id = static_cast<int32_t>(reinterpret_cast<intptr_t>(req_ptr->getArg(0)));
    SceNpOnlineId* online_id_ptr = static_cast<SceNpOnlineId*>(req_ptr->getArg(1));
    MtStringEx<256>* status_str_ptr = static_cast<MtStringEx<256>*>(req_ptr->getArg(2));
    MtStringEx<1024> req_path_str;
    MtStringEx<1024> req_data_str;
    req_path_str.format("/v1/users/%s/presence/gameStatus", online_id_ptr->data);
    req_data_str.format("{\"gameStatus\":\"%s\"}", static_cast<MT_CTSTR>(*status_str_ptr));
    SceNpWebApiContentParameter cont_param;
    memset(&cont_param, 0, sizeof(cont_param));
    cont_param.contentLength = req_data_str.length();
    cont_param.pContentType = "application/json; charset=utf-8";
    sendRequest(req_ptr, usr_ctx_id, "userProfile", req_path_str, SCE_NP_WEBAPI_HTTP_METHOD_PUT, &cont_param, req_data_str, req_data_str.length(), req_ptr->getRecvStr().buf(), req_ptr->getRecvStr().size(), req_ptr->getRecvSize());
}

template MtTypedArray<MtNet::Utility::PS4::ReqCtx>::~MtTypedArray();

template const char* MtStringEx<4096>::format(const char*, ...);

