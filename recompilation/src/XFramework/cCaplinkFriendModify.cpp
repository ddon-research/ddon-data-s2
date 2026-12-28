// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendModify.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::FriendModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendModifyReqCtx::MyDTI nCaplink::FriendModifyReqCtx::DTI("FriendModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 128ul, 0u, 0u);

MtObject* nCaplink::FriendModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendModifyReqCtx;
}

void nCaplink::FriendModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendModifyAns* pListener = static_cast<nCaplink::FriendModifyAns*>(mpListener);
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
            nCaplink::FriendModifyAns* pListener = static_cast<nCaplink::FriendModifyAns*>(mpListener);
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
        nCaplink::FriendModifyAns* pListener = static_cast<nCaplink::FriendModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendModifyAns* pListener = static_cast<nCaplink::FriendModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendModifyReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data += tmp.format("unique_id=%s", mUniqueId.ptr());
        if (mLabelname.length() != 0) {
            data += tmp.format("&labelname=%s", mLabelname.ptr());
        }
        if (mMemo.length() != 0) {
            data += tmp.format("&memo=%s", mMemo.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendModifyAns* pListener = static_cast<nCaplink::FriendModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::FriendModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::FriendModifyReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendModifyReqCtx::getDTI() const {
    return nCaplink::FriendModifyReqCtx::DTI;
}

void nCaplink::FriendModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

