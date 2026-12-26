// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendTagFree.h"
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

void nCaplink::FriendTagFreeAns::init() {
    this->::nCaplink::ContextListener::init();
    mTotal = 0;
    mLimmit = 0;
}

const MtDTI& nCaplink::FriendTagFreeReqCtx::getDTI() const {
    return nCaplink::FriendTagFreeReqCtx::DTI;
}

void* nCaplink::FriendTagFreeReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendTagFreeReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendTagFreeReqCtx::DTI.mID);
}

nCaplink::FriendTagFreeReqCtx::FriendTagFreeReqCtx(MT_CTSTR unique_id, MtArray free_tag_alive_list) : nCaplink::HttpRequestContext(23) {
    mFreeTagAliveInfoTbl.setAutoDelete(true);
    mUniqueId = unique_id;
    for (u32 i = 0; i < free_tag_alive_list.length(); i++) {
        nCaplink::cFreeTagAliveInfo* info = new (16u) nCaplink::cFreeTagAliveInfo(static_cast<nCaplink::cFreeTagAliveInfo*>(free_tag_alive_list[i])->getTagId(),
            static_cast<nCaplink::cFreeTagAliveInfo*>(free_tag_alive_list[i])->getAlive());
        if (info != nullptr) {
            mFreeTagAliveInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendTagFreeReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendTagFreeAns* pListener = static_cast<nCaplink::FriendTagFreeAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::FriendTagFreeReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::FriendTagFreeAns* pListener = static_cast<nCaplink::FriendTagFreeAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setTotal(mTotal);
                    pListener->setLimmit(mLimmit);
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
        nCaplink::FriendTagFreeAns* pListener = static_cast<nCaplink::FriendTagFreeAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendTagFreeAns* pListener = static_cast<nCaplink::FriendTagFreeAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendTagFreeReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("unique_id=%s&count=%d", mUniqueId.ptr(), mFreeTagAliveInfoTbl.length());
        for (u32 i = 0; i < mFreeTagAliveInfoTbl.length(); i++) {
            data += tmp.format("&tag_id%d=%d&alive%d=%d", i, static_cast<nCaplink::cFreeTagAliveInfo*>(mFreeTagAliveInfoTbl[i])->getTagId(), i, static_cast<nCaplink::cFreeTagAliveInfo*>(mFreeTagAliveInfoTbl[i])->getAlive());
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/tag", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendTagFreeAns* pListener = static_cast<nCaplink::FriendTagFreeAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::FriendTagFreeReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendTagFreeReqCtx::MyDTI nCaplink::FriendTagFreeReqCtx::DTI("FriendTagFreeReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::FriendTagFreeReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendTagFreeReqCtx;
}

void nCaplink::FriendTagFreeReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "limit") != 0) {
            if (::strcmp(chars, "code") != 0) {
                int t0 = ::strcmp(chars, "detail_message");
                mbTotal = false;
                mbLimmit = false;
                mbCode = false;
                if (t0 != 0) {
                    mbDetailMessage = false;
                } else {
                    mbDetailMessage = true;
                }
            } else {
                mbTotal = false;
                mbLimmit = false;
                mbCode = true;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbLimmit = true;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbLimmit = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::FriendTagFreeReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::FriendTagFreeReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::FriendTagFreeReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendTagFreeReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbLimmit) {
            mpParent->mLimmit = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::FriendTagFreeReqCtx::JsonParser::number(f64 value) {
}

