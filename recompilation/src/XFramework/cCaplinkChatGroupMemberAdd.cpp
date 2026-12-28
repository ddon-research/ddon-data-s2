// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatGroupMemberAdd.h"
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

inline nCaplink::ChatGroupMemberAddReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatGroupMemberAddReqCtx::MyDTI nCaplink::ChatGroupMemberAddReqCtx::DTI("ChatGroupMemberAddReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ChatGroupMemberAddReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatGroupMemberAddReqCtx;
}

void* nCaplink::ChatGroupMemberAddReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatGroupMemberAddReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatGroupMemberAddReqCtx::DTI.mID);
}

nCaplink::ChatGroupMemberAddReqCtx::ChatGroupMemberAddReqCtx(MT_CTSTR group_id, MtArray* user_info_list) : nCaplink::HttpRequestContext(50) {
    mGroupId = group_id;
    mUserInfoTbl.setAutoDelete(true);
    for (u32 index = 0; index < user_info_list->length(); index++) {
        nCaplink::cUserBaseInfo* info = new (16u) nCaplink::cUserBaseInfo(*static_cast<nCaplink::cUserBaseInfo*>(user_info_list->at(index)));
        if (info != nullptr) {
            mUserInfoTbl.add(info);
        }
    }
}

void nCaplink::ChatGroupMemberAddReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatGroupMemberAddAns* pListener = static_cast<nCaplink::ChatGroupMemberAddAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::ChatGroupMemberAddReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ChatGroupMemberAddAns* pListener = static_cast<nCaplink::ChatGroupMemberAddAns*>(mpListener);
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
        nCaplink::ChatGroupMemberAddAns* pListener = static_cast<nCaplink::ChatGroupMemberAddAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatGroupMemberAddAns* pListener = static_cast<nCaplink::ChatGroupMemberAddAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatGroupMemberAddReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        MtString ext;
        data += tmp.format("group_id=%s", mGroupId.ptr());
        data += tmp.format("&count=%d", mUserInfoTbl.length());
        if (mUserInfoTbl.length() == 1) {
            ext.format("&unique_id=%s", static_cast<nCaplink::cUserBaseInfo*>(mUserInfoTbl[0])->getUniqueId());
            data += ext;
        } else {
            for (u32 index = 0; index < mUserInfoTbl.length(); index++) {
                ext.format("&id%d=%s", index, static_cast<nCaplink::cUserBaseInfo*>(mUserInfoTbl[index])->getUniqueId());
                data += ext;
            }
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/group/member/add", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatGroupMemberAddAns* pListener = static_cast<nCaplink::ChatGroupMemberAddAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatGroupMemberAddReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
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

void nCaplink::ChatGroupMemberAddReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        nCaplink::ChatGroupMemberAddReqCtx* t1 = mpParent;
        char t0[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t0, 256);
        t1->mDetailMessage = t0;
    }
}

void nCaplink::ChatGroupMemberAddReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatGroupMemberAddReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::ChatGroupMemberAddReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatGroupMemberAddReqCtx::getDTI() const {
    return nCaplink::ChatGroupMemberAddReqCtx::DTI;
}

void nCaplink::ChatGroupMemberAddAns::init() {
    this->::nCaplink::ContextListener::init();
}

