// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <kernel.h>
#include <net.h>
#include <sce_atomic.h>
#include <stdlib.h>
#include <string.h>
#include "cHttpClient_C.h"
#include "../modules/httpPatch/HttpPatchManager.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtMemory.h"
#include "../../../../MT/MtMemoryAllocator.h"
#include "../../../../MT/MtNetCore.h"
#include "../../../../MT/MtNetMediator.h"
#include "../../../../MT/MtNetObject.h"
#include "../../../../MT/MtObject.h"
#include "../../../../MT/MtString.h"
#include "../../../../MT/MtSynchronize.h"
#include "../../../../MT/MtThread.h"
#include "../../../../XFramework/cHttpClient.h"
#include "../modules/httpPatch/httpPatch.h"
#include "../../../../generated/shared/libssl.h"
#include "../../../../generated/shared/thread.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" int sceHttpAbortRequest(int);
extern "C" int sceHttpCreateTemplate(int, const char*, int, int);

static int g_createInstance_sema_name_counter;

u32 httpPatchDL_CurrentIPAddress;

HttpClient* HttpClient::createInstance() {
    MtString sema_name;
    sema_name.format("HttpClient%d", g_createInstance_sema_name_counter++);
    return new (16u) HttpClient(0u, 1u, sema_name.ptr());
}

void HttpClient::deleteInstance(HttpClient* ptr) {
    if (ptr == nullptr) {
        return;
    }
    delete ptr;
}

HttpClient::HttpClient(u32 semaphore_init_count, u32 semaphore_max_count, MT_CTSTR semaphore_name) : mScheme(0u), mpListener(nullptr), mRequestMethod(0), mpRequestUrl(nullptr), mpRequestData(nullptr), mRequestDataSize(0u), mRequestDataSent(0u), mpHeader(nullptr), mResponseHeaderSize(0), mState(0), mPhase(0), mIsReceivedHeader(false), mSocketLib(0), mReceiveDataMaxSize(0u), mpProxyServerName(nullptr), mpUserAgentString(nullptr), mSecurityFlags(0u), mRedirectPolicy(RedirectPolicy_Never), mpCertificateData(nullptr), mCertificateDataSize(0u), mThread(nullptr), mSemaphore(semaphore_init_count, semaphore_max_count, semaphore_name), mListenerPtr(nullptr), mIsInProgress(false), mIsInitialized(false), mIsGoRequest(false), mIsGoFinalize(false) {
    nativeConstructor();
}

HttpClient::~HttpClient() {
    if (mThread != nullptr) {
        mIsProcess = false;
        mSemaphore.release(1);
        mThread->terminate();
        if (mThread != nullptr) {
            delete mThread;
            mThread = nullptr;
        }
    }
    nativeDestructor();
}

HttpClient::Error HttpClient::request(HttpClient::Listener& listener, bool is_keepalive, MT_CTSTR uri_authority_str_ptr, MT_CTSTR uri_path_str_ptr, HttpClient::Method method, MT_CTSTR header_str_ptr, const void* data_ptr, s32 data_size) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    if (mIsInProgress && !mIsWaiting) {
        if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
            ::abort();
        }
        return Error_Pending;
    }
    mListenerPtr = &listener;
    mRequestArg.isKeepalive = is_keepalive;
    mRequestArg.uriAuthStrPtr = uri_authority_str_ptr;
    mRequestArg.uriPathStrPtr = uri_path_str_ptr;
    mRequestArg.method = method;
    mRequestArg.headerStrPtr = header_str_ptr;
    if (data_ptr != nullptr) {
        if (data_size > 0) {
            mRequestArg.dataPtr = data_ptr;
            mRequestArg.dataSize = data_size;
        } else {
            mRequestArg.dataPtr = nullptr;
            mRequestArg.dataSize = 0;
        }
    } else {
        mRequestArg.dataPtr = nullptr;
        mRequestArg.dataSize = 0;
    }
    mIsInProgress = true;
    mIsWaiting = false;
    mIsGoRequest = true;
    sceKernelSignalSema(mSemaphore.mHandle, 1);
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
    return Error_None;
}

void HttpClient::abort() {
    if (mRequestId > 0) {
        sceHttpAbortRequest(mRequestId);
    }
}

bool HttpClient::isInProgress() const {
    return mIsInProgress;
}

bool HttpClient::isWaiting() const {
    return mIsWaiting;
}

void HttpClient::endRequest() {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mIsInProgress = true;
    mIsWaiting = false;
    mIsGoFinalize = true;
    sceKernelSignalSema(mSemaphore.mHandle, 1);
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void HttpClient::setReceiveDataMaxSize(size_t data_size) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mReceiveDataMaxSize = data_size;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void HttpClient::setUserAgent(MT_CTSTR str_ptr) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mpUserAgentString = str_ptr;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void HttpClient::setProxyServer(MT_STR str_ptr) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mpProxyServerName = str_ptr;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void HttpClient::setSecurityFlags(u32 flags) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mSecurityFlags = flags;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void HttpClient::setRedirectPolicy(HttpClient::RedirectPolicy policy) {
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mRedirectPolicy = policy;
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

__attribute__((weak)) void HttpClient::process(void* param_ptr) {
    DDON_STUB("HttpClient::process")
    /* stub */
}

bool HttpClient::setupTaskThread(MtObject* object, HttpClient::RequestCallback callback, MT_CTSTR thread_name, void* argument_ptr) {
    MtAutoCriticalSection am(&mCS);
    mObject = object;
    mCallback = callback;
    if (mObject == nullptr || mCallback == nullptr) {
        return false;
    }
    mExit = false;
    return setupThread(thread_name, argument_ptr);
}

__attribute__((weak)) void HttpClient::nativeConstructor() {
    DDON_STUB("HttpClient::nativeConstructor")
    /* stub */
}

__attribute__((weak)) void HttpClient::nativeDestructor() {
    DDON_STUB("HttpClient::nativeDestructor")
    /* stub */
}

bool HttpClient::nativeInitialize(const HttpClient::RequestArg& arg) {
    // Approximate from the ELF
    if (mRecvBuf == nullptr) {
        void* t0 = MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memAlloc(mReceiveDataMaxSize, 16u);
        mRecvBuf = static_cast<char*>(t0);
        mRecvBufSize = mReceiveDataMaxSize;
        if (mUrlStr.value == nullptr) {
            mTemplateId = 0;
            mConnectionId = 0;
            mRequestId = 0;
            memset(t0, 0, mReceiveDataMaxSize);
            s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
            if (ret > -1) {
                mTemplateId = ret;
                const MT_CTSTR t1 = arg.uriAuthStrPtr;
                if (t1 == mUrlStr.ptr()) {
                    mUrlStr.concat(arg.uriPathStrPtr);
                    return true;
                } else {
                    if (mUrlStr.value == nullptr) {
                        if (t1 == nullptr) {
                            mUrlStr.value = nullptr;
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            size_t t2 = strlen(t1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                mUrlStr.value->ref = 1;
                                mUrlStr.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        }
                    } else {
                        if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                        }
                        mUrlStr.value = nullptr;
                        if (t1 != nullptr) {
                            size_t t2 = strlen(t1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                mUrlStr.value->ref = 1;
                                mUrlStr.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        } else {
                            mUrlStr.value = nullptr;
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        }
                    }
                }
            } else {
                if (mListenerPtr != nullptr) {
                    mListenerPtr->onFail(HPDE_Http, ret);
                }
                return false;
            }
        } else {
            if (static_cast<const void*>("") == static_cast<const void*>(mUrlStr.value->str)) {
                mTemplateId = 0;
                mConnectionId = 0;
                mRequestId = 0;
                memset(t0, 0, mReceiveDataMaxSize);
                s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                if (ret > -1) {
                    mTemplateId = ret;
                    const MT_CTSTR t1 = arg.uriAuthStrPtr;
                    if (t1 == mUrlStr.ptr()) {
                        mUrlStr.concat(arg.uriPathStrPtr);
                        return true;
                    } else {
                        if (mUrlStr.value == nullptr) {
                            if (t1 == nullptr) {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                size_t t2 = strlen(t1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                    mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                    mUrlStr.value->ref = 1;
                                    mUrlStr.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            }
                        } else {
                            if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                            }
                            mUrlStr.value = nullptr;
                            if (t1 != nullptr) {
                                size_t t2 = strlen(t1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                    mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                    mUrlStr.value->ref = 1;
                                    mUrlStr.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            } else {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        }
                    }
                } else {
                    if (mListenerPtr != nullptr) {
                        mListenerPtr->onFail(HPDE_Http, ret);
                    }
                    return false;
                }
            } else {
                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) != 1) {
                    mUrlStr.value = nullptr;
                    mTemplateId = 0;
                    mConnectionId = 0;
                    mRequestId = 0;
                    memset(static_cast<void*>(mRecvBuf), 0, mRecvBufSize);
                    s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                    if (ret > -1) {
                        mTemplateId = ret;
                        const MT_CTSTR t1 = arg.uriAuthStrPtr;
                        if (t1 == mUrlStr.ptr()) {
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            if (mUrlStr.value == nullptr) {
                                if (t1 == nullptr) {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            } else {
                                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                                }
                                mUrlStr.value = nullptr;
                                if (t1 != nullptr) {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                } else {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            }
                        }
                    } else {
                        if (mListenerPtr != nullptr) {
                            mListenerPtr->onFail(HPDE_Http, ret);
                        }
                        return false;
                    }
                } else {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                    mUrlStr.value = nullptr;
                    mTemplateId = 0;
                    mConnectionId = 0;
                    mRequestId = 0;
                    memset(static_cast<void*>(mRecvBuf), 0, mRecvBufSize);
                    s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                    if (ret > -1) {
                        mTemplateId = ret;
                        const MT_CTSTR t1 = arg.uriAuthStrPtr;
                        if (t1 == mUrlStr.ptr()) {
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            if (mUrlStr.value == nullptr) {
                                if (t1 == nullptr) {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            } else {
                                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                                    mUrlStr.value = nullptr;
                                    if (t1 != nullptr) {
                                        size_t t2 = strlen(t1);
                                        if (static_cast<unsigned int>(t2) == 0) {
                                            mUrlStr.value = nullptr;
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        } else {
                                            void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                            mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                            mUrlStr.value->ref = 1;
                                            mUrlStr.value->length = static_cast<unsigned int>(t2);
                                            strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        }
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                } else {
                                    mUrlStr.value = nullptr;
                                    if (t1 != nullptr) {
                                        size_t t2 = strlen(t1);
                                        if (static_cast<unsigned int>(t2) != 0) {
                                            void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                            mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                            mUrlStr.value->ref = 1;
                                            mUrlStr.value->length = static_cast<unsigned int>(t2);
                                            strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        } else {
                                            mUrlStr.value = nullptr;
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        }
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            }
                        }
                    } else {
                        if (mListenerPtr != nullptr) {
                            mListenerPtr->onFail(HPDE_Http, ret);
                        }
                        return false;
                    }
                }
            }
        }
    } else {
        MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memFree(static_cast<void*>(mRecvBuf));
        mRecvBuf = nullptr;
        void* t0 = MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memAlloc(mReceiveDataMaxSize, 16u);
        mRecvBuf = static_cast<char*>(t0);
        mRecvBufSize = mReceiveDataMaxSize;
        if (mUrlStr.value == nullptr) {
            mTemplateId = 0;
            mConnectionId = 0;
            mRequestId = 0;
            memset(t0, 0, mReceiveDataMaxSize);
            s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
            if (ret > -1) {
                mTemplateId = ret;
                const MT_CTSTR t1 = arg.uriAuthStrPtr;
                if (t1 == mUrlStr.ptr()) {
                    mUrlStr.concat(arg.uriPathStrPtr);
                    return true;
                } else {
                    if (mUrlStr.value == nullptr) {
                        if (t1 == nullptr) {
                            mUrlStr.value = nullptr;
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            size_t t2 = strlen(t1);
                            if (static_cast<unsigned int>(t2) == 0) {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                mUrlStr.value->ref = 1;
                                mUrlStr.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        }
                    } else {
                        if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                        }
                        mUrlStr.value = nullptr;
                        if (t1 != nullptr) {
                            size_t t2 = strlen(t1);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                mUrlStr.value->ref = 1;
                                mUrlStr.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        } else {
                            mUrlStr.value = nullptr;
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        }
                    }
                }
            } else {
                if (mListenerPtr != nullptr) {
                    mListenerPtr->onFail(HPDE_Http, ret);
                }
                return false;
            }
        } else {
            if (static_cast<const void*>("") == static_cast<const void*>(mUrlStr.value->str)) {
                mTemplateId = 0;
                mConnectionId = 0;
                mRequestId = 0;
                memset(t0, 0, mReceiveDataMaxSize);
                s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                if (ret > -1) {
                    mTemplateId = ret;
                    const MT_CTSTR t1 = arg.uriAuthStrPtr;
                    if (t1 == mUrlStr.ptr()) {
                        mUrlStr.concat(arg.uriPathStrPtr);
                        return true;
                    } else {
                        if (mUrlStr.value == nullptr) {
                            if (t1 == nullptr) {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            } else {
                                size_t t2 = strlen(t1);
                                if (static_cast<unsigned int>(t2) == 0) {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                    mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                    mUrlStr.value->ref = 1;
                                    mUrlStr.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            }
                        } else {
                            if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                            }
                            mUrlStr.value = nullptr;
                            if (t1 != nullptr) {
                                size_t t2 = strlen(t1);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                    mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                    mUrlStr.value->ref = 1;
                                    mUrlStr.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            } else {
                                mUrlStr.value = nullptr;
                                mUrlStr.concat(arg.uriPathStrPtr);
                                return true;
                            }
                        }
                    }
                } else {
                    if (mListenerPtr != nullptr) {
                        mListenerPtr->onFail(HPDE_Http, ret);
                    }
                    return false;
                }
            } else {
                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) != 1) {
                    mUrlStr.value = nullptr;
                    mTemplateId = 0;
                    mConnectionId = 0;
                    mRequestId = 0;
                    memset(static_cast<void*>(mRecvBuf), 0, mRecvBufSize);
                    s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                    if (ret > -1) {
                        mTemplateId = ret;
                        const MT_CTSTR t1 = arg.uriAuthStrPtr;
                        if (t1 == mUrlStr.ptr()) {
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            if (mUrlStr.value == nullptr) {
                                if (t1 == nullptr) {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            } else {
                                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                                }
                                mUrlStr.value = nullptr;
                                if (t1 != nullptr) {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                } else {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                }
                            }
                        }
                    } else {
                        if (mListenerPtr != nullptr) {
                            mListenerPtr->onFail(HPDE_Http, ret);
                        }
                        return false;
                    }
                } else {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                    mUrlStr.value = nullptr;
                    mTemplateId = 0;
                    mConnectionId = 0;
                    mRequestId = 0;
                    memset(static_cast<void*>(mRecvBuf), 0, mRecvBufSize);
                    s32 ret = sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
                    if (ret > -1) {
                        mTemplateId = ret;
                        const MT_CTSTR t1 = arg.uriAuthStrPtr;
                        if (t1 == mUrlStr.ptr()) {
                            mUrlStr.concat(arg.uriPathStrPtr);
                            return true;
                        } else {
                            if (mUrlStr.value == nullptr) {
                                if (t1 == nullptr) {
                                    mUrlStr.value = nullptr;
                                    mUrlStr.concat(arg.uriPathStrPtr);
                                    return true;
                                } else {
                                    size_t t2 = strlen(t1);
                                    if (static_cast<unsigned int>(t2) != 0) {
                                        void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                        mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                        mUrlStr.value->ref = 1;
                                        mUrlStr.value->length = static_cast<unsigned int>(t2);
                                        strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            } else {
                                if (sceAtomicAdd32Relaxed(&mUrlStr.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUrlStr.value));
                                    mUrlStr.value = nullptr;
                                    if (t1 != nullptr) {
                                        size_t t2 = strlen(t1);
                                        if (static_cast<unsigned int>(t2) == 0) {
                                            mUrlStr.value = nullptr;
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        } else {
                                            void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                            mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                            mUrlStr.value->ref = 1;
                                            mUrlStr.value->length = static_cast<unsigned int>(t2);
                                            strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        }
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                } else {
                                    mUrlStr.value = nullptr;
                                    if (t1 != nullptr) {
                                        size_t t2 = strlen(t1);
                                        if (static_cast<unsigned int>(t2) != 0) {
                                            void* t3 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t2)) + 12, 16u);
                                            mUrlStr.value = static_cast<MtString::STRING*>(t3);
                                            mUrlStr.value->ref = 1;
                                            mUrlStr.value->length = static_cast<unsigned int>(t2);
                                            strcpy(reinterpret_cast<char*>(mUrlStr.value->str), t1);
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        } else {
                                            mUrlStr.value = nullptr;
                                            mUrlStr.concat(arg.uriPathStrPtr);
                                            return true;
                                        }
                                    } else {
                                        mUrlStr.value = nullptr;
                                        mUrlStr.concat(arg.uriPathStrPtr);
                                        return true;
                                    }
                                }
                            }
                        }
                    } else {
                        if (mListenerPtr != nullptr) {
                            mListenerPtr->onFail(HPDE_Http, ret);
                        }
                        return false;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void HttpClient::nativeRequest(const HttpClient::RequestArg& arg) {
    DDON_STUB("HttpClient::nativeRequest")
    /* stub */
}

__attribute__((weak)) void HttpClient::nativeRequestSleeping(HTTPDL_RETRY_STATUS* state, u32 wait) {
    DDON_STUB("HttpClient::nativeRequestSleeping")
    /* stub */
}

__attribute__((weak)) MT_CTSTR HttpClient::parseHeader(MtString& field_str, MtString& data_str, MT_CTSTR str_ptr) {
    DDON_STUB("HttpClient::parseHeader")
    return {};
}

__attribute__((weak)) bool HttpClient::addUserHeaderParam(char* strHeader) {
    DDON_STUB("HttpClient::addUserHeaderParam")
    return {};
}

void HttpClient::Listener::onErrorEncounterd(s32 error) {
}

void HttpClient::MtThread_HttpReqTaskProcessThread::execute(void* pcontext) {
    mpHttpClient->process(pcontext);
}

