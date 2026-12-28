// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkTagListGet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cCaplinkDataDef.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::TagListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::TagListGetReqCtx::MyDTI nCaplink::TagListGetReqCtx::DTI("TagListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::TagListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::TagListGetReqCtx;
}

void* nCaplink::TagListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::TagListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::TagListGetReqCtx::DTI.mID);
}

nCaplink::TagListGetReqCtx::TagListGetReqCtx(MT_CTSTR from_datetime) : nCaplink::HttpRequestContext(27) {
    mFromDatetime.value = nullptr;
    if (from_datetime != "") {
        if (from_datetime != nullptr) {
            size_t t0 = ::strlen(from_datetime);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mFromDatetime.value = static_cast<MtString::STRING*>(t1);
                mFromDatetime.value->ref = 1;
                mFromDatetime.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mFromDatetime.value->str), from_datetime);
                mTagInfoTbl.mAutoDelete = true;
            } else {
                mFromDatetime.value = nullptr;
                mTagInfoTbl.mAutoDelete = true;
            }
        } else {
            mFromDatetime.value = nullptr;
            mTagInfoTbl.mAutoDelete = true;
        }
    } else {
        mTagInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::TagListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::TagListGetAns* pListener = static_cast<nCaplink::TagListGetAns*>(mpListener);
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
            nCaplink::TagListGetAns* pListener = static_cast<nCaplink::TagListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setTagInfoTbl(mTagInfoTbl);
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
        nCaplink::TagListGetAns* pListener = static_cast<nCaplink::TagListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::TagListGetAns* pListener = static_cast<nCaplink::TagListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::TagListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mFromDatetime.length() != 0) {
            data += tmp.format("from_datetime=%s", mFromDatetime.ptr());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/tag/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::TagListGetAns* pListener = static_cast<nCaplink::TagListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::TagListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::TagListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::TagListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::TagListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        void* t1 = cTagInfo::operator new(sizeof(cTagInfo), 16u);
        s32 t2 = mTagId;
        MT_CTSTR t3 = mTagName;
        cTagInfo* info = new (t1) cTagInfo;
        // workaround
        // workaround
        *reinterpret_cast<s32*>(reinterpret_cast<u8*>(info) + 0x8) = t2;
        // workaround
        char* t4 = reinterpret_cast<char*>(info) + 0xc;
        memset(t4, 0, 81);
        if (strlen(t3) < 81) {
            memcpy(t4, t3, strlen(t3));
        }
        if (info != nullptr) {
            mpParent->mTagInfoTbl.add(info);
        }
    }
}

void nCaplink::TagListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "tag_id") != 0) {
            if (::strcmp(chars, "tag_name") != 0) {
                if (::strcmp(chars, "code") != 0) {
                    int t0 = ::strcmp(chars, "detail_message");
                    mbTotal = false;
                    mbTagId = false;
                    mbTagName = false;
                    mbCode = false;
                    if (t0 == 0) {
                        mbDetailMessage = true;
                    } else {
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbTagId = false;
                    mbTagName = false;
                    mbCode = true;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbTagId = false;
                mbTagName = true;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbTagId = true;
            mbTagName = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbTagId = false;
        mbTagName = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::TagListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbTagName) {
        mTagName = chars;
    } else if (mbDetailMessage) {
        nCaplink::TagListGetReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::TagListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::TagListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbTagId) {
            mTagId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::TagListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::TagListGetReqCtx::getDTI() const {
    return nCaplink::TagListGetReqCtx::DTI;
}

