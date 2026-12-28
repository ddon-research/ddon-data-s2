// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentTotalGet.h"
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

inline nCaplink::ContentTotalGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentTotalGetReqCtx::MyDTI nCaplink::ContentTotalGetReqCtx::DTI("ContentTotalGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::ContentTotalGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentTotalGetReqCtx;
}

void nCaplink::ContentTotalGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentTotalGetAns* pListener = static_cast<nCaplink::ContentTotalGetAns*>(mpListener);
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
            nCaplink::ContentTotalGetAns* pListener = static_cast<nCaplink::ContentTotalGetAns*>(mpListener);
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
        nCaplink::ContentTotalGetAns* pListener = static_cast<nCaplink::ContentTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentTotalGetAns* pListener = static_cast<nCaplink::ContentTotalGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentTotalGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/total", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentTotalGetAns* pListener = static_cast<nCaplink::ContentTotalGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ContentTotalGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::ContentTotalGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ContentTotalGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentTotalGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ContentTotalGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ContentTotalGetReqCtx::getDTI() const {
    return nCaplink::ContentTotalGetReqCtx::DTI;
}

void nCaplink::ContentTotalGetAns::init() {
    this->::nCaplink::ContextListener::init();
    mTotal = 0;
}

