// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserProfileContentModify.h"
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

void nCaplink::UserProfileContentModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

const MtDTI& nCaplink::UserProfileContentModifyReqCtx::getDTI() const {
    return nCaplink::UserProfileContentModifyReqCtx::DTI;
}

void* nCaplink::UserProfileContentModifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileContentModifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserProfileContentModifyReqCtx::DTI.mID);
}

nCaplink::UserProfileContentModifyReqCtx::UserProfileContentModifyReqCtx(MT_CTSTR content_id, MT_CTSTR character_id, MT_CTSTR comment, s8 online_privacy, s8 visible) : nCaplink::HttpRequestContext(8) {
    mContentId = content_id;
    mCharacterName = character_id;
    mComment = comment;
    mOnlinePrivacy = online_privacy;
    mVisible = visible;
}

void nCaplink::UserProfileContentModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserProfileContentModifyAns* pListener = static_cast<nCaplink::UserProfileContentModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::UserProfileContentModifyReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::UserProfileContentModifyAns* pListener = static_cast<nCaplink::UserProfileContentModifyAns*>(mpListener);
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
        nCaplink::UserProfileContentModifyAns* pListener = static_cast<nCaplink::UserProfileContentModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserProfileContentModifyAns* pListener = static_cast<nCaplink::UserProfileContentModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserProfileContentModifyReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data.format("content_id=%s", mContentId.ptr());
        if (mCharacterName.length() != 0) {
            data += tmp.format("&character_name=%s", mCharacterName.ptr());
        }
        if (mComment.length() != 0) {
            data += tmp.format("&comment=%s", mComment.ptr());
        }
        if (mOnlinePrivacy >= 0) {
            data += tmp.format("&online_privacy=%d", mOnlinePrivacy);
        }
        if (mVisible >= 0) {
            data += tmp.format("&visible=%d", mVisible);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/profile/content/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserProfileContentModifyAns* pListener = static_cast<nCaplink::UserProfileContentModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::UserProfileContentModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserProfileContentModifyReqCtx::MyDTI nCaplink::UserProfileContentModifyReqCtx::DTI("UserProfileContentModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::UserProfileContentModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserProfileContentModifyReqCtx;
}

void nCaplink::UserProfileContentModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::UserProfileContentModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::UserProfileContentModifyReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::UserProfileContentModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserProfileContentModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::UserProfileContentModifyReqCtx::JsonParser::number(f64 value) {
}

