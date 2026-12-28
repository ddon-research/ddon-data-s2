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

__attribute__((weak)) void HttpClient::nativeConstructor() {
    DDON_STUB("HttpClient::nativeConstructor")
    /* stub */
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

__attribute__((weak)) void HttpClient::nativeDestructor() {
    DDON_STUB("HttpClient::nativeDestructor")
    /* stub */
}

bool HttpClient::nativeInitialize(const HttpClient::RequestArg& arg) {
    s32 ret;
    if (mRecvBuf != nullptr) {
        cHttpClient::getAllocator()->memFree(mRecvBuf);
        mRecvBuf = nullptr;
    }
    mRecvBuf = static_cast<char*>(cHttpClient::getAllocator()->memAlloc(mReceiveDataMaxSize, 16u));
    mRecvBufSize = mReceiveDataMaxSize;
    clearWork();
    ret = ::sceHttpCreateTemplate(MtNetMediator::getInstance()->getLibhttpContextId(), mpUserAgentString, 2, 1);
    if (ret < 0) {
        cbFail(HPDE_Http, ret);
        return false;
    }
    mTemplateId = ret;
    mUrlStr = arg.uriAuthStrPtr;
    mUrlStr += arg.uriPathStrPtr;
    return true;
}

__attribute__((weak)) void HttpClient::nativeRequest(const HttpClient::RequestArg& arg) {
    DDON_STUB("HttpClient::nativeRequest")
    /* stub */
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

__attribute__((weak)) bool HttpClient::addUserHeaderParam(char* strHeader) {
    DDON_STUB("HttpClient::addUserHeaderParam")
    return {};
}

__attribute__((weak)) void HttpClient::nativeRequestSleeping(HTTPDL_RETRY_STATUS* state, u32 wait) {
    DDON_STUB("HttpClient::nativeRequestSleeping")
    /* stub */
}

MT_CTSTR HttpClient::parseHeader(MtString& field_str, MtString& data_str, MT_CTSTR str_ptr) {
    if (str_ptr == nullptr) {
        return nullptr;
    }
    field_str = "";
    data_str = "";
    while (*str_ptr == ' ' || *str_ptr == '\n' || *str_ptr == '\r') {
        ++str_ptr;
    }
    while (*str_ptr != '\0' && *str_ptr != '\n' && *str_ptr != '\r' && *str_ptr != ':') {
        field_str += *str_ptr++;
    }
    while (*str_ptr == ':') {
        ++str_ptr;
    }
    while (*str_ptr != '\0' && *str_ptr != '\n' && *str_ptr != '\r') {
        data_str += *str_ptr++;
    }
    return str_ptr;
}

void HttpClient::MtThread_HttpReqTaskProcessThread::execute(void* pcontext) {
    mpHttpClient->process(pcontext);
}

void HttpClient::Listener::onErrorEncounterd(s32 error) {
}

