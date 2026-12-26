// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include "cCaplinkChatSend.h"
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

void nCaplink::ChatSendAns::init() {
    this->::nCaplink::ContextListener::init();
    mChatId = 0;
    if (mChatMessage.value == nullptr) {
        return;
    }
    if ("" == mChatMessage.ptr()) {
        return;
    }
    if (::sceAtomicAdd32Relaxed(&mChatMessage.value->ref, -1) == 1) {
        (::MtString::mpAllocator)->memFree(static_cast<void*>(mChatMessage.value));
    }
    mChatMessage.value = nullptr;
}

const MtDTI& nCaplink::ChatSendReqCtx::getDTI() const {
    return nCaplink::ChatSendReqCtx::DTI;
}

void* nCaplink::ChatSendReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatSendReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatSendReqCtx::DTI.mID);
}

nCaplink::ChatSendReqCtx::ChatSendReqCtx(s32 chat_type, MT_CTSTR id, MT_CTSTR message, s32 stamp_id, MT_CTSTR image, MT_CTSTR position) : nCaplink::HttpRequestContext(41) {
    mChatType = chat_type;
    mUniqueId = id;
    mMessage = message;
    mStampId = stamp_id;
    mImage = image;
    mPosition = position;
}

void nCaplink::ChatSendReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatSendAns* pListener = static_cast<nCaplink::ChatSendAns*>(mpListener);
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
            nCaplink::ChatSendAns* pListener = static_cast<nCaplink::ChatSendAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setChatId(mChatId);
                    pListener->setChatMessage(mChatMessage.ptr());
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
        nCaplink::ChatSendAns* pListener = static_cast<nCaplink::ChatSendAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatSendAns* pListener = static_cast<nCaplink::ChatSendAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatSendReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data += tmp.format("id_type=%d", mChatType);
        data += tmp.format("&id=%s", mUniqueId.ptr());
        if (mMessage.length() != 0) {
            data += tmp.format("&message=%s", mMessage.ptr());
        }
        if (mStampId >= 0) {
            data += tmp.format("&stamp_id=%d", mStampId);
        }
        if (mImage.length() != 0) {
            data += tmp.format("&image=%s", mImage.ptr());
        }
        if (mPosition.length() != 0) {
            data += tmp.format("&position=%s", mPosition.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/send", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatSendAns* pListener = static_cast<nCaplink::ChatSendAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ChatSendReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatSendReqCtx::MyDTI nCaplink::ChatSendReqCtx::DTI("ChatSendReqCtx", &::nCaplink::HttpRequestContext::DTI, 168ul, 0u, 0u);

MtObject* nCaplink::ChatSendReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatSendReqCtx;
}

void nCaplink::ChatSendReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "chat_id") != 0) {
        if (::strcmp(chars, "message") != 0) {
            if (::strcmp(chars, "code") != 0) {
                int t0 = ::strcmp(chars, "detail_message");
                mbChatId = false;
                mbChatMessage = false;
                mbCode = false;
                if (t0 != 0) {
                    mbDetailMessage = false;
                } else {
                    mbDetailMessage = true;
                }
            } else {
                mbChatId = false;
                mbChatMessage = false;
                mbCode = true;
                mbDetailMessage = false;
            }
        } else {
            mbChatId = false;
            mbChatMessage = true;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbChatId = true;
        mbChatMessage = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ChatSendReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbChatMessage) {
        mChatMessage = chars;
    } else if (mbDetailMessage) {
        nCaplink::ChatSendReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::ChatSendReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatSendReqCtx::JsonParser::number(s64 value) {
    if (mbChatId) {
        mChatId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ChatSendReqCtx::JsonParser::number(f64 value) {
}

