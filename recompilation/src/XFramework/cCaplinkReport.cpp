// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkReport.h"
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

inline nCaplink::ReportReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ReportReqCtx::MyDTI nCaplink::ReportReqCtx::DTI("ReportReqCtx", &::nCaplink::HttpRequestContext::DTI, 128ul, 0u, 0u);

MtObject* nCaplink::ReportReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ReportReqCtx;
}

void* nCaplink::ReportReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ReportReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ReportReqCtx::DTI.mID);
}

nCaplink::ReportReqCtx::ReportReqCtx(MT_CTSTR unique_id, s8 place, MT_CTSTR detail) : nCaplink::HttpRequestContext(78) {
    mUniqueId = unique_id;
    mPlace = place;
    mDetail = detail;
}

void nCaplink::ReportReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ReportAns* pListener = static_cast<nCaplink::ReportAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::ReportReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ReportAns* pListener = static_cast<nCaplink::ReportAns*>(mpListener);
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
        nCaplink::ReportAns* pListener = static_cast<nCaplink::ReportAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ReportAns* pListener = static_cast<nCaplink::ReportAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ReportReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("unique_id=%s", mUniqueId.ptr());
        if (mPlace >= 0) {
            data += tmp.format("&place=%d", mPlace);
        }
        if (mDetail.length() != 0) {
            data += tmp.format("&detail=%s", mDetail.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/report", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ReportAns* pListener = static_cast<nCaplink::ReportAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ReportReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::ReportReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ReportReqCtx* t2 = mpParent;
        char t1[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t1, 256);
        t2->mDetailMessage = t1;
    }
}

void nCaplink::ReportReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ReportReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::ReportReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ReportReqCtx::getDTI() const {
    return nCaplink::ReportReqCtx::DTI;
}

void nCaplink::ReportAns::init() {
    this->::nCaplink::ContextListener::init();
}

