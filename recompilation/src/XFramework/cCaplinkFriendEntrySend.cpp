// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendEntrySend.h"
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

inline nCaplink::FriendEntrySendReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendEntrySendReqCtx::MyDTI nCaplink::FriendEntrySendReqCtx::DTI("FriendEntrySendReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::FriendEntrySendReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendEntrySendReqCtx;
}

void* nCaplink::FriendEntrySendReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendEntrySendReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendEntrySendReqCtx::DTI.mID);
}

nCaplink::FriendEntrySendReqCtx::FriendEntrySendReqCtx(MT_CTSTR uniqueId, MT_CTSTR message, s32 cause) : nCaplink::HttpRequestContext(12) {
    mUniqueId = uniqueId;
    mMessage = message;
    mCause = cause;
    mTotal = 0;
    mLimmit = 0;
}

void nCaplink::FriendEntrySendReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendEntrySendAns* pListener = static_cast<nCaplink::FriendEntrySendAns*>(mpListener);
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
            nCaplink::FriendEntrySendAns* pListener = static_cast<nCaplink::FriendEntrySendAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setLimmit(mLimmit);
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
        nCaplink::FriendEntrySendAns* pListener = static_cast<nCaplink::FriendEntrySendAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendEntrySendAns* pListener = static_cast<nCaplink::FriendEntrySendAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendEntrySendReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data += tmp.format("unique_id=%s", mUniqueId.ptr());
        if (mMessage.length() != 0) {
            data += tmp.format("&message=%s", mMessage.ptr());
        }
        if (mCause >= 0) {
            data += tmp.format("&cause=%d", mCause);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/request", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendEntrySendAns* pListener = static_cast<nCaplink::FriendEntrySendAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendEntrySendReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") == 0) {
        mbTotal = true;
        mbLimmit = false;
        mbCode = false;
        mbDetailMessage = false;
    }
    if (::strcmp(chars, "limit") == 0) {
        mbTotal = false;
        mbLimmit = true;
        mbCode = false;
        mbDetailMessage = false;
    }
    if (::strcmp(chars, "code") != 0) {
        int t0 = ::strcmp(chars, "detail_message");
        mbTotal = false;
        mbLimmit = false;
        mbCode = false;
        if (t0 != 0) {
            mbDetailMessage = false;
        } else {
            mbDetailMessage = true;
        }
    } else {
        mbTotal = false;
        mbLimmit = false;
        mbCode = true;
        mbDetailMessage = false;
    }
}

void nCaplink::FriendEntrySendReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::FriendEntrySendReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::FriendEntrySendReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendEntrySendReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbLimmit) {
            mpParent->mLimmit = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::FriendEntrySendReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendEntrySendReqCtx::getDTI() const {
    return nCaplink::FriendEntrySendReqCtx::DTI;
}

void nCaplink::FriendEntrySendAns::init() {
    mTotal = 0;
    mLimmit = 0;
    this->::nCaplink::ContextListener::init();
}

