// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkTagModify.h"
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

void nCaplink::TagModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

const MtDTI& nCaplink::TagModifyReqCtx::getDTI() const {
    return nCaplink::TagModifyReqCtx::DTI;
}

void* nCaplink::TagModifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::TagModifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::TagModifyReqCtx::DTI.mID);
}

nCaplink::TagModifyReqCtx::TagModifyReqCtx(MtArray tag_info_list) : nCaplink::HttpRequestContext(0x1c) {
    mTagInfoTbl.setAutoDelete(true);
    for (u32 i = 0; i < tag_info_list.length(); i++) {
        nCaplink::cTagInfo* info = new (16u) nCaplink::cTagInfo(static_cast<nCaplink::cTagInfo*>(tag_info_list.at(i))->getTagId(), static_cast<nCaplink::cTagInfo*>(tag_info_list.at(i))->getTagName());
        if (info != nullptr) {
            mTagInfoTbl.add(info);
        }
    }
}

void nCaplink::TagModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::TagModifyAns* pListener = static_cast<nCaplink::TagModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::TagModifyReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::TagModifyAns* pListener = static_cast<nCaplink::TagModifyAns*>(mpListener);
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
        nCaplink::TagModifyAns* pListener = static_cast<nCaplink::TagModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::TagModifyAns* pListener = static_cast<nCaplink::TagModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::TagModifyReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("count=%d", mTagInfoTbl.length());
        for (u32 i = 0; i < mTagInfoTbl.length(); i++) {
            data += tmp.format("&tag_id%d=%d&tag_name%d=%s", i, static_cast<nCaplink::cTagInfo*>(mTagInfoTbl[i])->getTagId(), i, static_cast<nCaplink::cTagInfo*>(mTagInfoTbl[i])->getTagName());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/tag/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::TagModifyAns* pListener = static_cast<nCaplink::TagModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::TagModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::TagModifyReqCtx::MyDTI nCaplink::TagModifyReqCtx::DTI("TagModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::TagModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::TagModifyReqCtx;
}

void nCaplink::TagModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::TagModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::TagModifyReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::TagModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::TagModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::TagModifyReqCtx::JsonParser::number(f64 value) {
}

