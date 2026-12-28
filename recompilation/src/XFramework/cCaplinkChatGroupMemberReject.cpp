// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatGroupMemberReject.h"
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

inline nCaplink::ChatGroupMemberRejectReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatGroupMemberRejectReqCtx::MyDTI nCaplink::ChatGroupMemberRejectReqCtx::DTI("ChatGroupMemberRejectReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::ChatGroupMemberRejectReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatGroupMemberRejectReqCtx;
}

void* nCaplink::ChatGroupMemberRejectReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatGroupMemberRejectReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatGroupMemberRejectReqCtx::DTI.mID);
}

nCaplink::ChatGroupMemberRejectReqCtx::ChatGroupMemberRejectReqCtx(MT_CTSTR group_id, MT_CTSTR unique_id) : nCaplink::HttpRequestContext(52) {
    mGroupId = group_id;
    mUniqueId = unique_id;
}

void nCaplink::ChatGroupMemberRejectReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatGroupMemberRejectAns* pListener = static_cast<nCaplink::ChatGroupMemberRejectAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::ChatGroupMemberRejectReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ChatGroupMemberRejectAns* pListener = static_cast<nCaplink::ChatGroupMemberRejectAns*>(mpListener);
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
        nCaplink::ChatGroupMemberRejectAns* pListener = static_cast<nCaplink::ChatGroupMemberRejectAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatGroupMemberRejectAns* pListener = static_cast<nCaplink::ChatGroupMemberRejectAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatGroupMemberRejectReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("group_id=%s&unique_id=%s", mGroupId.ptr(), mUniqueId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/group/member/reject", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatGroupMemberRejectAns* pListener = static_cast<nCaplink::ChatGroupMemberRejectAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatGroupMemberRejectReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::ChatGroupMemberRejectReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ChatGroupMemberRejectReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::ChatGroupMemberRejectReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatGroupMemberRejectReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::ChatGroupMemberRejectReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatGroupMemberRejectReqCtx::getDTI() const {
    return nCaplink::ChatGroupMemberRejectReqCtx::DTI;
}

void nCaplink::ChatGroupMemberRejectAns::init() {
    this->::nCaplink::ContextListener::init();
}

