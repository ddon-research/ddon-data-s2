// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkNotifyTimeModify.h"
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

inline nCaplink::NotifyTimeModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::NotifyTimeModifyReqCtx::MyDTI nCaplink::NotifyTimeModifyReqCtx::DTI("NotifyTimeModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::NotifyTimeModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::NotifyTimeModifyReqCtx;
}

void* nCaplink::NotifyTimeModifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::NotifyTimeModifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::NotifyTimeModifyReqCtx::DTI.mID);
}

nCaplink::NotifyTimeModifyReqCtx::NotifyTimeModifyReqCtx(s8 morning, s8 afternoon, s8 midnight, s8 evening) : nCaplink::HttpRequestContext(77) {
    mMorning = morning;
    mAfternoon = afternoon;
    mMidnight = midnight;
    mEvening = evening;
}

void nCaplink::NotifyTimeModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::NotifyTimeModifyAns* pListener = static_cast<nCaplink::NotifyTimeModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::NotifyTimeModifyReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::NotifyTimeModifyAns* pListener = static_cast<nCaplink::NotifyTimeModifyAns*>(mpListener);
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
        nCaplink::NotifyTimeModifyAns* pListener = static_cast<nCaplink::NotifyTimeModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::NotifyTimeModifyAns* pListener = static_cast<nCaplink::NotifyTimeModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::NotifyTimeModifyReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mMorning >= 0) {
            data += tmp.format("morning=%d", mMorning);
            index_num++;
        }
        if (mAfternoon >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("afternoon=%d", mAfternoon);
            index_num++;
        }
        if (mMidnight >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("midnight=%d", mMidnight);
            index_num++;
        }
        if (mEvening >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("evening=%d", mEvening);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/notify/time/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::NotifyTimeModifyAns* pListener = static_cast<nCaplink::NotifyTimeModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::NotifyTimeModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::NotifyTimeModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        NotifyTimeModifyReqCtx* t1 = mpParent;
        MT_CHAR t2[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t2, sizeof(t2));
        t1->mDetailMessage = t2;
    }
}

void nCaplink::NotifyTimeModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::NotifyTimeModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::NotifyTimeModifyReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::NotifyTimeModifyReqCtx::getDTI() const {
    return nCaplink::NotifyTimeModifyReqCtx::DTI;
}

void nCaplink::NotifyTimeModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

