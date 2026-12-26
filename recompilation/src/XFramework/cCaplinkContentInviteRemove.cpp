// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentInviteRemove.h"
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

void nCaplink::ContentInviteRemoveAns::init() {
    this->::nCaplink::ContextListener::init();
}

const MtDTI& nCaplink::ContentInviteRemoveReqCtx::getDTI() const {
    return nCaplink::ContentInviteRemoveReqCtx::DTI;
}

void* nCaplink::ContentInviteRemoveReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentInviteRemoveReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentInviteRemoveReqCtx::DTI.mID);
}

nCaplink::ContentInviteRemoveReqCtx::ContentInviteRemoveReqCtx(MT_CTSTR unique_id, MT_CTSTR content_id) : nCaplink::HttpRequestContext(37) {
    mUniqueId = unique_id;
    mContentId = content_id;
}

void nCaplink::ContentInviteRemoveReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentInviteRemoveAns* pListener = static_cast<nCaplink::ContentInviteRemoveAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, mDetailMessage.ptr());
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ContentInviteRemoveAns* pListener = static_cast<nCaplink::ContentInviteRemoveAns*>(mpListener);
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
        nCaplink::ContentInviteRemoveAns* pListener = static_cast<nCaplink::ContentInviteRemoveAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentInviteRemoveAns* pListener = static_cast<nCaplink::ContentInviteRemoveAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentInviteRemoveReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("unique_id=%s&content_id=%s", mUniqueId.ptr(), mContentId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/invite/remove", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentInviteRemoveAns* pListener = static_cast<nCaplink::ContentInviteRemoveAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ContentInviteRemoveReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentInviteRemoveReqCtx::MyDTI nCaplink::ContentInviteRemoveReqCtx::DTI("ContentInviteRemoveReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::ContentInviteRemoveReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentInviteRemoveReqCtx;
}

void nCaplink::ContentInviteRemoveReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::ContentInviteRemoveReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ContentInviteRemoveReqCtx* t2 = mpParent;
        char t1[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t1, 256);
        t2->mDetailMessage = t1;
    }
}

void nCaplink::ContentInviteRemoveReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentInviteRemoveReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::ContentInviteRemoveReqCtx::JsonParser::number(f64 value) {
}

