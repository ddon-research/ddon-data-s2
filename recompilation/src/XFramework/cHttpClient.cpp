// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cHttpClient.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtNetMediator.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#include "../generated/shared/libhttp.h"
#include "../generated/shared/libssl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern "C" int sceHttpDeleteConnection(int);
extern "C" int sceHttpDeleteRequest(int);
extern "C" int sceHttpDeleteTemplate(int);
using SceHttpEpollHandle = void*;
extern "C" int sceHttpDestroyEpoll(int, SceHttpEpollHandle);
using _Sizet = long unsigned int;
using size_t = _Sizet;
extern "C" int sceHttpSendRequest(int, const void*, size_t);
extern "C" int sceHttpUnsetEpoll(int);
using SceHttpEpollHandle = void*;
extern "C" int sceHttpWaitRequest(SceHttpEpollHandle, SceHttpNBEvent*, int, int);

inline cHttpClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHttpClient::MyDTI cHttpClient::DTI("cHttpClient", &::MtObject::DTI, 32968ul, 0u, 0u);

MT_CTSTR cHttpClient::mpDefaultUserAgent = "";

MtObject* cHttpClient::MyDTI::newInstance() const {
    return new (16u) cHttpClient;
}

void* cHttpClient::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memAlloc(sz, align, cHttpClient::DTI.mID);
}

void cHttpClient::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memFree(p_addr);
}

cHttpClient::cHttpClient() {
    mCertificateName.value = nullptr;
    mEpollHandle = nullptr;
    mState = 0;
    mpListener = nullptr;
    mRequestMethod = 0;
    mIsReceivedHeader = false;
    mpProxyServerName = nullptr;
    mpRequestData = nullptr;
    mpRequestUrl = nullptr;
    mRequestId = 0;
    mTemplateId = 0;
    mConnectionId = 0;
    mUrlStr.value = nullptr;
    mpUserAgentString = cHttpClient::mpDefaultUserAgent;
    mSecurityFlags = 0;
    mRedirectPolicy = 0;
    mpCertificateData = nullptr;
    mCertificateDataSize = 0;
    mTimeout = 0;
    mSocketLib = 8;
}

cHttpClient::~cHttpClient() {
    if (mState != 0) {
        if (mpRequestUrl != nullptr) {
            MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memFree(static_cast<void*>(mpRequestUrl));
            mpRequestUrl = nullptr;
        }
        if (mpRequestData != nullptr) {
            mpRequestData = nullptr;
        }
        nativeFinal();
        if (mState != 0) {
            mState = 0;
            mPhase = 0;
        }
    }
}

s32 cHttpClient::sendRequest(cHttpClient::Listener* pListener, MT_CTSTR pUrn, MT_CTSTR pUrl, s32 method, MT_CTSTR pHeader, MT_CTSTR pData, s32 cData) {
    if (mState != STATUS_DONE) {
        return ERROR_GENERAL;
    }
    
    mpListener = pListener;
    mRequestMethod = method;
    mpHeader = pHeader;
    
    u32 url_len = static_cast<u32>(strlen(pUrl));
    mpRequestUrl = static_cast<MT_STR>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(url_len + 1, 16));
    if (mpRequestUrl != nullptr) {
        strcpy(mpRequestUrl, pUrl);
        if (pData != nullptr && cData > 0) {
            mpRequestData = pData;
            mRequestDataSize = static_cast<u32>(cData);
        } else {
            mpRequestData = nullptr;
            mRequestDataSize = 0;
        }
        mRequestDataSent = 0;
        return nativeSend(pUrn, pUrl, method, pHeader, pData, cData);
    }
    
    cbErrorEncounterd(ERROR_GENERAL);
    return ERROR_GENERAL;
}

void cHttpClient::cbErrorEncounterd(s32 error) {
    if (mpListener != nullptr) {
        mpListener->onErrorEncounterd(error);
    }
    if (mState == 4) {
        return;
    }
    mState = 4;
    mPhase = 0;
}

__attribute__((weak)) s32 cHttpClient::nativeSend(MT_CTSTR pUrn, MT_CTSTR pUrl, s32 method, MT_CTSTR pHeader, MT_CTSTR pData, s32 cData) {
    DDON_STUB("cHttpClient::nativeSend")
    return {};
}

s32 cHttpClient::move() {
    switch (static_cast<unsigned int>(mState - 1)) {
        case 0:
        {
            mState = 3;
            mPhase = 0;
            return 1;
        }
        case 1:
        {
            nativeRead();
            return 1;
        }
        case 2:
        {
            nativeWait();
            return 1;
        }
        case 3:
        {
            if (mpRequestUrl != nullptr) {
                MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memFree(static_cast<void*>(mpRequestUrl));
                mpRequestUrl = nullptr;
                if (mpRequestData != nullptr) {
                    mpRequestData = nullptr;
                    nativeFinal();
                    if (mState != 0) {
                        mState = 0;
                        mPhase = 0;
                        return 1;
                    } else {
                        return 1;
                    }
                } else {
                    nativeFinal();
                    if (mState != 0) {
                        mState = 0;
                        mPhase = 0;
                        return 1;
                    } else {
                        return 1;
                    }
                }
            } else {
                if (mpRequestData != nullptr) {
                    mpRequestData = nullptr;
                    nativeFinal();
                    if (mState != 0) {
                        mState = 0;
                        mPhase = 0;
                        return 1;
                    } else {
                        return 1;
                    }
                } else {
                    nativeFinal();
                    if (mState != 0) {
                        mState = 0;
                        mPhase = 0;
                        return 1;
                    } else {
                        return 1;
                    }
                }
            }
            break;
        }
        default:
        {
            return 0;
        }
    }
}

void cHttpClient::nativeFinal() {
    if (mRequestId > 0) {
        sceHttpUnsetEpoll(mRequestId);
        sceHttpDeleteRequest(mRequestId);
    }
    mRequestId = 0;
    if (mConnectionId > 0) {
        sceHttpDeleteConnection(mConnectionId);
    }
    mConnectionId = 0;
    if (mTemplateId > 0) {
        sceHttpDeleteTemplate(mTemplateId);
    }
    mTemplateId = 0;
    if (mEpollHandle != nullptr) {
        sceHttpDestroyEpoll((MtNetMediator::mpInstance)->MtNetMediator::getLibhttpContextId(), mEpollHandle);
    }
    mEpollHandle = nullptr;
}

__attribute__((weak)) void cHttpClient::nativeRead() {
    DDON_STUB("cHttpClient::nativeRead")
    /* stub */
}

void cHttpClient::nativeWait() {
    if (mLastRequestRet == 0) {
        mReadStartTime = MtNetTime::mInstance.getTotalTime();
        if (mState != 2) {
            mState = 2;
            mPhase = 0;
        }
    } else {
        if (mLastRequestRet == -2143088510) {
            SceHttpNBEvent nbev;
            s32 ret = sceHttpWaitRequest(mEpollHandle, &nbev, 1, 0);
            if (ret > -1) {
                int t0 = sceHttpSendRequest(mRequestId, static_cast<const void*>(mpData), mcData);
                mLastRequestRet = t0;
                if (mLastRequestRet != -2143088510) {
                    if (mLastRequestRet <= -1) {
                        if (mpListener != nullptr) {
                            mpListener->onErrorEncounterd(t0);
                        }
                        if (mState != 4) {
                            mState = 4;
                            mPhase = 0;
                        }
                    }
                }
            } else {
                if (mpListener != nullptr) {
                    mpListener->onErrorEncounterd(ret);
                }
                if (mState != 4) {
                    mState = 4;
                    mPhase = 0;
                }
            }
        }
    }
}

MT_CTSTR cHttpClient::parseHeader(MtString& field_str, MtString& data_str, MT_CTSTR str_ptr) {
    if (str_ptr == nullptr) {
        return nullptr;
    }
    field_str = "";
    data_str = "";
    while (*str_ptr == ' ' || *str_ptr == '\n' || *str_ptr == '\r') {
        ++str_ptr;
    }
    while (*str_ptr != '\0' && *str_ptr != '\n' && *str_ptr != '\r' && *str_ptr != ':') {
        field_str.concat(*str_ptr++);
    }
    while (*str_ptr == ':') {
        ++str_ptr;
    }
    while (*str_ptr != '\0' && *str_ptr != '\n' && *str_ptr != '\r') {
        data_str.concat(*str_ptr++);
    }
    return str_ptr;
}

const MtDTI& cHttpClient::getDTI() const {
    return cHttpClient::DTI;
}

