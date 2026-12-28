// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "networkHttpDownloadManager.h"
#include "../../../../../MT/MtAllocator.h"
#include "../../../../../MT/MtCollisionUtil.h"
#include "../../../../../MT/MtDTI.h"
#include "../../../../../MT/MtMemory.h"
#include "../../../../../MT/MtMemoryAllocator.h"
#include "../../../../../MT/MtObject.h"
#include "../../../../../MT/MtString.h"
#include "../../../../../MT/MtSynchronize.h"
#include "../../xvia/atomic.h"
#include "../../xXFramework/cHttpClient_C.h"
#include "../httpPatch/httpPatch.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

via::module::network::utility::HttpDownloadManager* via::module::network::utility::HttpDownloadManager::mpInstance;

inline via::module::network::utility::HttpDownloadManager::UriTbl::Uri::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

via::module::network::utility::HttpDownloadManager::UriTbl::Uri::MyDTI via::module::network::utility::HttpDownloadManager::UriTbl::Uri::DTI("via::module::network::utility::HttpDownloadManager::UriTbl::Uri", &::MtObject::DTI, 32ul, 0u, 0u);

via::module::network::utility::HttpDownloadManager::Task::Task() {
    clear();
}

void via::module::network::utility::HttpDownloadManager::Task::update() {
    MtNetSubObject* tmp = this;
    ScopedLock asl(tmp);
    if (mManagerPtr == nullptr) {
        return;
    }
    if (mIsEnd) {
        HttpClient::deleteInstance(mHttpPtr);
        mHttpPtr = nullptr;
        mManagerPtr = nullptr;
        return;
    }
    if (mHttpPtr == nullptr) {
        mHttpPtr = HttpClient::createInstance();
        mManagerPtr->taskInit(mHttpPtr);
    }
    if (mHttpPtr->isInProgress() && !mHttpPtr->isWaiting()) {
        return;
    }
    MtString* str_ptr;
    s32 ret = mManagerPtr->taskNext(mIndex, str_ptr);
    if (ret == 0) {
        return;
    }
    if (ret < 0) {
        if (mHttpPtr->isWaiting()) {
            mHttpPtr->endRequest();
        }
        mIsEnd = true;
        return;
    }
    mUriIdx = ret - 1;
    mUriStr = *str_ptr;
    mHttpPtr->request(*this, true, mManagerPtr->taskGetAuthStr(), mUriStr.ptr(), HttpClient::Method_Get, nullptr, nullptr, 0);
    mManagerPtr->taskStart(mIndex, mUriIdx, mUriStr);
}

void via::module::network::utility::HttpDownloadManager::taskInit(HttpClient* ptr) {
    if (mIsThreadSafe) {
        if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        mLockCount = mLockCount + 1;
    }
    ptr->setReceiveDataMaxSize(mReceiveDataMaxSize);
    ptr->setUserAgent(mUserAgentStrPtr);
    ptr->setProxyServer(const_cast<char*>(mProxyNameStrPtr));
    ptr->setSecurityFlags(mSecurityFlags);
    ptr->setRedirectPolicy(mRedirectPolicy);
    if (!mIsThreadSafe) {
        return;
    }
    mLockCount = mLockCount - 1;
    if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void via::module::network::utility::HttpDownloadManager::Task::onReceiveHeader(const HttpClient::ResponseHeader& header, HttpClient::RecvBuf& next_buf) {
    mCbEcType = HPDE_Http;
    mCbStatusCode = header.mStatusCode;
    mCbContentLength = header.mContentLength;
    mCbReceiveLength = 0;
    mManagerPtr->taskReceiveHeader(mIndex, mUriIdx, mUriStr, header, next_buf);
}

void via::module::network::utility::HttpDownloadManager::Task::onReceiveData(const void* data_ptr, size_t data_size, HttpClient::RecvBuf& next_buf) {
    if (mManagerPtr->mListenerPtr == nullptr) {
        return;
    }
    mManagerPtr->mListenerPtr->onReceiveData(mIndex, mUriIdx, mUriStr, data_ptr, data_size, next_buf);
}

void via::module::network::utility::HttpDownloadManager::Task::onSucceed() {
    size_t t0 = mCbStatusCode;
    via::module::network::utility::HttpDownloadManager* t1 = mManagerPtr;
    size_t t2 = mIndex;
    size_t t3 = mUriIdx;
    if (t0 == 200) {
        t1->mPathUriTbl.succeed(mUriStr);
        if (t1->mListenerPtr != nullptr) {
            t1->mListenerPtr->onSucceed(t2, t3, mUriStr);
        }
    } else {
        t1->mPathUriTbl.fail(mUriStr, ::HPDE_Http, static_cast<s32>(static_cast<unsigned int>(t0)));
        if (t1->mListenerPtr != nullptr) {
            t1->mListenerPtr->onFail(t2, t3, mUriStr, ::HPDE_Http, static_cast<s32>(static_cast<unsigned int>(t0)));
        }
    }
}

void via::module::network::utility::HttpDownloadManager::Task::onFail(HPDErrCategory ecType, s32 error) {
    via::module::network::utility::HttpDownloadManager* t0 = mManagerPtr;
    size_t t1 = mIndex;
    size_t t2 = mUriIdx;
    t0->mPathUriTbl.fail(mUriStr, ecType, error);
    if (t0->mListenerPtr == nullptr) {
        return;
    }
    t0->mListenerPtr->onFail(t1, t2, mUriStr, ecType, error);
}

void via::module::network::utility::HttpDownloadManager::Task::setProgressDL1File(f32 per) {
    if (mManagerPtr->mListenerPtr == nullptr) {
        return;
    }
    mManagerPtr->mListenerPtr->setProgressDL1File(per);
}

void via::module::network::utility::HttpDownloadManager::Task::onWait() {
}

bool via::module::network::utility::HttpDownloadManager::Task::isAbortFlagInCB() {
    return mManagerPtr->mListenerPtr->isAbortFlagInCB();
}

void via::module::network::utility::HttpDownloadManager::Task::getDLRetryParams(HTTPDL_RETRY_PARAMS* buff) {
    if (mManagerPtr->mListenerPtr != nullptr) {
        mManagerPtr->mListenerPtr->getDLRetryParams(buff);
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 0) = 0x25800000000;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(buff) + 8) = 0x4019999A;
    }
}

void via::module::network::utility::HttpDownloadManager::Task::getDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    if (mManagerPtr->mListenerPtr == nullptr) {
        return;
    }
    mManagerPtr->mListenerPtr->getDLRetryStatus(buff);
}

void via::module::network::utility::HttpDownloadManager::Task::storeDLRetryStatus(HTTPDL_RETRY_STATUS* buff) {
    if (mManagerPtr->mListenerPtr == nullptr) {
        return;
    }
    mManagerPtr->mListenerPtr->storeDLRetryStatus(buff);
}

MtObject* via::module::network::utility::HttpDownloadManager::UriTbl::Uri::MyDTI::newInstance() const {
    return new (MtMemoryAllocator::getAllocator(UriTbl::Uri::DTI)->memAlloc(sizeof(UriTbl::Uri), 16u, UriTbl::Uri::DTI.getID())) UriTbl::Uri;
}

void via::module::network::utility::HttpDownloadManager::UriTbl::clear() {
    MtNetSubObject::ScopedLock asl(this);
    mTbl.clear();
    mIsAbort = false;
    mIsFail = false;
    mLastError = 0;
    mEcType = static_cast<HPDErrCategory>(0);
}

__attribute__((weak)) void via::module::network::utility::HttpDownloadManager::UriTbl::import(const httpdl_array_MtStringExURL* tbl, const httpdl_array_s32* affinity_tbl) {
    DDON_STUB("via::module::network::utility::HttpDownloadManager::UriTbl::import")
    /* stub */
}

s32 via::module::network::utility::HttpDownloadManager::UriTbl::next(const size_t task_index, MtString* & ptr) {
    MtNetSubObject* tmp = this;
    MtNetSubObject::ScopedLock asl(tmp);
    if (mIsAbort) {
        return -1;
    }
    if (mIsFail) {
        return -1;
    }
    bool rest = false;
    for (size_t i = 0; i < MaxTimeFail; i++) {
        s32 uri_idx = 0;
        for (size_t j = 0; j < mTbl.length(); j++) {
            Uri& u = mTbl[j];
            uri_idx++;
            if (u.mIsStart) {
                rest = true;
                continue;
            }
            if (u.mAffinity >= 0 && u.mAffinity != static_cast<s32>(task_index)) {
                continue;
            }
            if (!u.mIsEnd && u.mFailCount == i) {
                u.mIsStart = true;
                ptr = &u.mStr;
                return uri_idx;
            }
        }
    }
    return rest ? 0 : -1;
}

void via::module::network::utility::HttpDownloadManager::UriTbl::succeed(const MtString& str) {
    MtNetSubObject* tmp = this;
    MtNetSubObject::ScopedLock asl(tmp);
    for (size_t i = 0; i < mTbl.length(); i++) {
        Uri& u = mTbl[i];
        if (u.mStr == str) {
            u.mIsStart = 0;
            u.mLastError = 0;
            u.mIsEnd = 1;
            break;
        }
    }
}

__attribute__((weak)) void via::module::network::utility::HttpDownloadManager::UriTbl::fail(const MtString& str, HPDErrCategory ecType, s32 error) {
    DDON_STUB("via::module::network::utility::HttpDownloadManager::UriTbl::fail")
    /* stub */
}

via::module::network::utility::HttpDownloadManager::HttpDownloadManager() {
    mpInstance = this;
    for (size_t i = 0; i < MaxNumTask; i++) {
        mTaskTbl.add(new Task());
    }
    for (size_t i = 0; i < mTaskTbl.length(); i++) {
        Task& t = *mTaskTbl.at(i);
        t.clear();
    }
    mListenerPtr = nullptr;
    mIsInProgress = false;
    mAuthUriStrPtr = nullptr;
    mPathUriTbl.clear();
    mReceiveDataMaxSize = 0x20000u;
    mProxyNameStrPtr = nullptr;
    mUserAgentStrPtr = "Capcom Web Downloader/1.0";
    mSecurityFlags = 0u;
    mRedirectPolicy = HttpClient::RedirectPolicy_Never;
}

__attribute__((noinline)) via::module::network::utility::HttpDownloadManager::~HttpDownloadManager() {
    DDON_STUB("via::module::network::utility::HttpDownloadManager::~HttpDownloadManager")
    /* stub */
}

void via::module::network::utility::HttpDownloadManager::update() {
    MtNetSubObject* tmp = this;
    MtNetSubObject::ScopedLock asl(tmp);
    if (!mIsInProgress) {
        return;
    }
    bool is_end = true;
    for (size_t i = 0; i < mTaskTbl.length(); i++) {
        Task& t = *mTaskTbl.at(i);
        t.update();
        if (!t.isEnd()) {
            is_end = false;
        }
    }
    if (is_end) {
        if (mListenerPtr) {
            s32 error = 0;
            if (mPathUriTbl.isFail(error)) {
                mListenerPtr->onFailAll(error);
            } else {
                mListenerPtr->onSucceedAll();
            }
        }
        mIsInProgress = false;
    }
}

__attribute__((weak)) HttpClient::Error via::module::network::utility::HttpDownloadManager::request(via::module::network::utility::HttpDownloadManager::Listener& listener, MT_CTSTR uri_authority_str_ptr, MT_CTSTR uri_path_str_ptr, const int affinity) {
    DDON_STUB("via::module::network::utility::HttpDownloadManager::request")
    return {};
}

HttpClient::Error via::module::network::utility::HttpDownloadManager::request(via::module::network::utility::HttpDownloadManager::Listener& listener, size_t task_num, MT_CTSTR uri_authority_str_ptr, const httpdl_array_MtStringExURL* uri_path_str_tbl, const httpdl_array_s32* affinity_tbl) {
    MtNetSubObject* tmp = this;
    MtNetSubObject::ScopedLock asl(tmp);
    if (mIsInProgress.mBool) {
        return HttpClient::Error_Pending;
    }
    mListenerPtr = &listener;
    mIsInProgress = true;
    mAuthUriStrPtr = uri_authority_str_ptr;
    mPathUriTbl.import(uri_path_str_tbl, affinity_tbl);
    if (task_num > MaxNumTask) {
        task_num = MaxNumTask;
    }
    for (size_t i = 0; i < mTaskTbl.length(); i++) {
        Task& t = *mTaskTbl.at(static_cast<u32>(i));
        t.clear();
    }
    size_t index = 0;
    for (size_t i = 0; i < mTaskTbl.length(); i++) {
        Task& t = *mTaskTbl.at(static_cast<u32>(i));
        t.dispatch(this, i);
        if (++index >= task_num) {
            break;
        }
    }
    return HttpClient::Error_None;
}

void via::module::network::utility::HttpDownloadManager::abortAll() {
    mPathUriTbl.abort();
    for (size_t i = 0; i < mTaskTbl.length(); i++) {
        Task& t = *mTaskTbl.at(i);
        t.abort();
    }
}

bool via::module::network::utility::HttpDownloadManager::isInProgress() const {
    return mIsInProgress.mBool;
}

void via::module::network::utility::HttpDownloadManager::setReceiveDataMaxSize(size_t data_size) {
    if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
        ::abort();
    }
    mReceiveDataMaxSize = data_size;
    if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        ::abort();
    }
}

void via::module::network::utility::HttpDownloadManager::setUserAgent(MT_CTSTR str_ptr) {
    if (mIsThreadSafe) {
        if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mUserAgentStrPtr = str_ptr;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                ::abort();
            }
        }
    } else {
        mUserAgentStrPtr = str_ptr;
    }
}

void via::module::network::utility::HttpDownloadManager::setProxyServer(MT_CTSTR str_ptr) {
    if (mIsThreadSafe) {
        if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mProxyNameStrPtr = str_ptr;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                ::abort();
            }
        }
    } else {
        mProxyNameStrPtr = str_ptr;
    }
}

void via::module::network::utility::HttpDownloadManager::setAllowInsecure(bool flag) {
    lock();
    if (flag) {
        setSecurityFlags(HttpClient::Security_IgnoreUnknownCA | HttpClient::Security_IgnoreCertCnInvalid | HttpClient::Security_IgnoreCertDateInvalid | HttpClient::Security_IgnoreCertWrongUsage | HttpClient::Security_AllowRejectedCert | HttpClient::Security_IgnoreValidationCache);
    } else {
        setSecurityFlags(0);
    }
    unlock();
}

void via::module::network::utility::HttpDownloadManager::setSecurityFlags(u32 flags) {
    lock();
    mSecurityFlags = flags;
    unlock();
}

void via::module::network::utility::HttpDownloadManager::setRedirectPolicy(HttpClient::RedirectPolicy policy) {
    if (mIsThreadSafe) {
        if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
            ::abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mRedirectPolicy = policy;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                ::abort();
            }
        }
    } else {
        mRedirectPolicy = policy;
    }
}

u32 via::module::network::utility::HttpDownloadManager::Task::getCbContentLength() {
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 96);
}

const MtDTI& via::module::network::utility::HttpDownloadManager::UriTbl::Uri::getDTI() const {
    return via::module::network::utility::HttpDownloadManager::UriTbl::Uri::DTI;
}

template void MtCollisionUtil::MtArrayTemplate<int, false, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<MtStringEx<256>, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<via::module::network::utility::HttpDownloadManager::Task*, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<via::module::network::utility::HttpDownloadManager::UriTbl::Uri, true, 1>::clear();

template MtCollisionUtil::MtArrayTemplate<int, false, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<MtStringEx<256>, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<via::module::network::utility::HttpDownloadManager::Task*, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<via::module::network::utility::HttpDownloadManager::UriTbl::Uri, true, 1>::~MtArrayTemplate();

template void MtCollisionUtil::MtArrayTemplate<via::module::network::utility::HttpDownloadManager::UriTbl::Uri, true, 1>::extendBuffer(unsigned int);

template MtCollisionUtil::MtArrayTemplateEx<via::module::network::utility::HttpDownloadManager::Task*, true, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<int, false, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<MtStringEx<256>, true, 1>::~MtArrayTemplateEx();

template MtCollisionUtil::MtArrayTemplateEx<via::module::network::utility::HttpDownloadManager::UriTbl::Uri, true, 1>::~MtArrayTemplateEx();

