// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentInviteTotalGet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::ContentInviteTotalGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentInviteTotalGetReqCtx::MyDTI nCaplink::ContentInviteTotalGetReqCtx::DTI("ContentInviteTotalGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::ContentInviteTotalGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentInviteTotalGetReqCtx;
}

void* nCaplink::ContentInviteTotalGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentInviteTotalGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentInviteTotalGetReqCtx::DTI.mID);
}

nCaplink::ContentInviteTotalGetReqCtx::ContentInviteTotalGetReqCtx(MT_CTSTR from_datetime) : nCaplink::HttpRequestContext(35) {
    mFromDatetime.value = nullptr;
    if (from_datetime == "") {
        return;
    }
    if (from_datetime != nullptr) {
        size_t t0 = ::strlen(from_datetime);
        if (static_cast<unsigned int>(t0) != 0) {
            void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
            mFromDatetime.value = static_cast<MtString::STRING*>(t1);
            mFromDatetime.value->ref = 1;
            mFromDatetime.value->length = static_cast<unsigned int>(t0);
            ::strcpy(reinterpret_cast<char*>(mFromDatetime.value->str), from_datetime);
        } else {
            mFromDatetime.value = nullptr;
        }
    } else {
        mFromDatetime.value = nullptr;
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentInviteTotalGetAns* pListener = static_cast<nCaplink::ContentInviteTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ContentInviteTotalGetAns* pListener = static_cast<nCaplink::ContentInviteTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setTotal(mTotal);
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                } else {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                    pListener->setError(2, mCode, mDetailMessage.ptr());
                }
            }
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_ERROR: {
        nCaplink::ContentInviteTotalGetAns* pListener = static_cast<nCaplink::ContentInviteTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentInviteTotalGetAns* pListener = static_cast<nCaplink::ContentInviteTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        if (mFromDatetime.length() != 0) {
            data += tmp.format("from_datetime=%s", mFromDatetime.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/invite/total", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentInviteTotalGetAns* pListener = static_cast<nCaplink::ContentInviteTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "code") != 0) {
            int t0 = ::strcmp(chars, "detail_message");
            mbTotal = false;
            mbCode = false;
            if (t0 == 0) {
                mbDetailMessage = true;
            } else {
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbCode = true;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ContentInviteTotalGetReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentInviteTotalGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ContentInviteTotalGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ContentInviteTotalGetReqCtx::getDTI() const {
    return nCaplink::ContentInviteTotalGetReqCtx::DTI;
}

void nCaplink::ContentInviteTotalGetAns::init() {
    this->::nCaplink::ContextListener::init();
}

