// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendTagFreeTotalGet.h"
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

inline nCaplink::FriendTagFreeTotalGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendTagFreeTotalGetReqCtx::MyDTI nCaplink::FriendTagFreeTotalGetReqCtx::DTI("FriendTagFreeTotalGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 120ul, 0u, 0u);

MtObject* nCaplink::FriendTagFreeTotalGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendTagFreeTotalGetReqCtx;
}

void nCaplink::FriendTagFreeTotalGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendTagFreeTotalGetAns* pListener = static_cast<nCaplink::FriendTagFreeTotalGetAns*>(mpListener);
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
            nCaplink::FriendTagFreeTotalGetAns* pListener = static_cast<nCaplink::FriendTagFreeTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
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
        nCaplink::FriendTagFreeTotalGetAns* pListener = static_cast<nCaplink::FriendTagFreeTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendTagFreeTotalGetAns* pListener = static_cast<nCaplink::FriendTagFreeTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendTagFreeTotalGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        if (mFromDatetime.length() != 0) {
            data += tmp.format("from_datetime=%s", mFromDatetime.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/tag/free/total", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendTagFreeTotalGetAns* pListener = static_cast<nCaplink::FriendTagFreeTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendTagFreeTotalGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::FriendTagFreeTotalGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendTagFreeTotalGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendTagFreeTotalGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::FriendTagFreeTotalGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendTagFreeTotalGetReqCtx::getDTI() const {
    return nCaplink::FriendTagFreeTotalGetReqCtx::DTI;
}

void nCaplink::FriendTagFreeTotalGetAns::init() {
    this->::nCaplink::ContextListener::init();
    mTotal = 0;
}

