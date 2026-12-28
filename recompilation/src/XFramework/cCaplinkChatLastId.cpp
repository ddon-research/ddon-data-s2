// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatLastId.h"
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

inline nCaplink::ChatLastIdReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatLastIdReqCtx::MyDTI nCaplink::ChatLastIdReqCtx::DTI("ChatLastIdReqCtx", &::nCaplink::HttpRequestContext::DTI, 128ul, 0u, 0u);

MtObject* nCaplink::ChatLastIdReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatLastIdReqCtx;
}

void* nCaplink::ChatLastIdReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatLastIdReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatLastIdReqCtx::DTI.mID);
}

nCaplink::ChatLastIdReqCtx::ChatLastIdReqCtx(s8 id_type, MT_CTSTR id) : nCaplink::HttpRequestContext(42) {
    mId.value = nullptr;
    mIdType = static_cast<s32>(static_cast<unsigned int>(id_type));
    if (id == "") {
        return;
    }
    if (id != nullptr) {
        size_t t0 = ::strlen(id);
        if (static_cast<unsigned int>(t0) != 0) {
            void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
            mId.value = static_cast<MtString::STRING*>(t1);
            mId.value->ref = 1;
            mId.value->length = static_cast<unsigned int>(t0);
            ::strcpy(reinterpret_cast<char*>(mId.value->str), id);
        } else {
            mId.value = nullptr;
        }
    } else {
        mId.value = nullptr;
    }
}

void nCaplink::ChatLastIdReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatLastIdAns* pListener = static_cast<nCaplink::ChatLastIdAns*>(mpListener);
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
            nCaplink::ChatLastIdAns* pListener = static_cast<nCaplink::ChatLastIdAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setLastChatId(mLastChatId);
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
        nCaplink::ChatLastIdAns* pListener = static_cast<nCaplink::ChatLastIdAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatLastIdAns* pListener = static_cast<nCaplink::ChatLastIdAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatLastIdReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("id_type=%d&id=%s", mIdType, mId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/last_id", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatLastIdAns* pListener = static_cast<nCaplink::ChatLastIdAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatLastIdReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "last_chat_id") != 0) {
        if (::strcmp(chars, "code") != 0) {
            int t0 = ::strcmp(chars, "detail_message");
            mbLastChatId = false;
            mbCode = false;
            if (t0 == 0) {
                mbDetailMessage = true;
            } else {
                mbDetailMessage = false;
            }
        } else {
            mbLastChatId = false;
            mbCode = true;
            mbDetailMessage = false;
        }
    } else {
        mbLastChatId = true;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ChatLastIdReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ChatLastIdReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::ChatLastIdReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatLastIdReqCtx::JsonParser::number(s64 value) {
    if (mbLastChatId) {
        mpParent->mLastChatId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ChatLastIdReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatLastIdReqCtx::getDTI() const {
    return nCaplink::ChatLastIdReqCtx::DTI;
}

void nCaplink::ChatLastIdAns::init() {
    this->::nCaplink::ContextListener::init();
    mLastChatId = 0;
}

