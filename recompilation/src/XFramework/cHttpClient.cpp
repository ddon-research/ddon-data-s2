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
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cHttpClient::getDTI() const {
    return cHttpClient::DTI;
}

void* cHttpClient::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memAlloc(sz, align, cHttpClient::DTI.mID);
}

__attribute__((weak)) void cHttpClient::operator delete(void* p_addr) {
    MtMemoryAllocator::getAllocator(cHttpClient::DTI)->memFree(p_addr);
}

cHttpClient::cHttpClient() {
    // Approximate from the ELF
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
    mpUserAgentString = cHttpClient::mpDefaultUserAgent;
    mSecurityFlags = 0;
    mRedirectPolicy = 0;
    mpCertificateData = nullptr;
    mCertificateDataSize = 0;
    mTimeout = 0;
    mSocketLib = 8;
}

__attribute__((noinline)) cHttpClient::~cHttpClient() {
    DDON_STUB("cHttpClient::~cHttpClient")
    /* stub */
}

s32 cHttpClient::move() {
    // Approximate from the ELF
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

__attribute__((weak)) s32 cHttpClient::sendRequest(cHttpClient::Listener* pListener, MT_CTSTR pUrn, MT_CTSTR pUrl, s32 method, MT_CTSTR pHeader, MT_CTSTR pData, s32 cData) {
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

__attribute__((weak)) void cHttpClient::nativeFinal() {
    DDON_STUB("cHttpClient::nativeFinal")
    /* stub */
}

__attribute__((weak)) void cHttpClient::nativeRead() {
    DDON_STUB("cHttpClient::nativeRead")
    /* stub */
}

__attribute__((weak)) void cHttpClient::nativeWait() {
    DDON_STUB("cHttpClient::nativeWait")
    /* stub */
}

__attribute__((weak)) MT_CTSTR cHttpClient::parseHeader(MtString& field_str, MtString& data_str, MT_CTSTR str_ptr) {
    DDON_STUB("cHttpClient::parseHeader")
    return {};
}

inline cHttpClient::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cHttpClient::MyDTI cHttpClient::DTI("cHttpClient", &::MtObject::DTI, 32968ul, 0u, 0u);

MT_CTSTR cHttpClient::mpDefaultUserAgent = "";

MtObject* cHttpClient::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cHttpClient;
}

