// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserIgnoreRemove.h"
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

inline nCaplink::UserIgnoreRemoveReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserIgnoreRemoveReqCtx::MyDTI nCaplink::UserIgnoreRemoveReqCtx::DTI("UserIgnoreRemoveReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::UserIgnoreRemoveReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserIgnoreRemoveReqCtx;
}

void* nCaplink::UserIgnoreRemoveReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserIgnoreRemoveReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserIgnoreRemoveReqCtx::DTI.mID);
}

nCaplink::UserIgnoreRemoveReqCtx::UserIgnoreRemoveReqCtx(MT_CTSTR unique_id) : nCaplink::HttpRequestContext(11) {
    mUniqueId.value = nullptr;
    if (unique_id == "") {
        return;
    }
    if (unique_id != nullptr) {
        size_t t0 = ::strlen(unique_id);
        if (static_cast<unsigned int>(t0) != 0) {
            void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
            mUniqueId.value = static_cast<MtString::STRING*>(t1);
            mUniqueId.value->ref = 1;
            mUniqueId.value->length = static_cast<unsigned int>(t0);
            ::strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
        } else {
            mUniqueId.value = nullptr;
        }
    } else {
        mUniqueId.value = nullptr;
    }
}

void nCaplink::UserIgnoreRemoveReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserIgnoreRemoveAns* pListener = static_cast<nCaplink::UserIgnoreRemoveAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::UserIgnoreRemoveReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::UserIgnoreRemoveAns* pListener = static_cast<nCaplink::UserIgnoreRemoveAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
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
        nCaplink::UserIgnoreRemoveAns* pListener = static_cast<nCaplink::UserIgnoreRemoveAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserIgnoreRemoveAns* pListener = static_cast<nCaplink::UserIgnoreRemoveAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserIgnoreRemoveReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("unique_id=%s", mUniqueId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/user/ignore/remove", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserIgnoreRemoveAns* pListener = static_cast<nCaplink::UserIgnoreRemoveAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserIgnoreRemoveReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "code") != 0) {
        int t0 = ::strcmp(chars, "detail_message");
        mbCode = false;
        if (t0 != 0) {
            mbDetailMessage = false;
        } else {
            mbDetailMessage = true;
        }
    } else {
        mbCode = true;
        mbDetailMessage = false;
    }
}

void nCaplink::UserIgnoreRemoveReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::UserIgnoreRemoveReqCtx* t2 = mpParent;
        char t1[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t1, 256);
        t2->mDetailMessage = t1;
    }
}

void nCaplink::UserIgnoreRemoveReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserIgnoreRemoveReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::UserIgnoreRemoveReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserIgnoreRemoveReqCtx::getDTI() const {
    return nCaplink::UserIgnoreRemoveReqCtx::DTI;
}

void nCaplink::UserIgnoreRemoveAns::init() {
    this->::nCaplink::ContextListener::init();
}

