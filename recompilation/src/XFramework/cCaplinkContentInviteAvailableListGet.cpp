// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentInviteAvailableListGet.h"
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

inline nCaplink::ContentInviteAvailableListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentInviteAvailableListGetReqCtx::MyDTI nCaplink::ContentInviteAvailableListGetReqCtx::DTI("ContentInviteAvailableListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::ContentInviteAvailableListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentInviteAvailableListGetReqCtx;
}

void* nCaplink::ContentInviteAvailableListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentInviteAvailableListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentInviteAvailableListGetReqCtx::DTI.mID);
}

nCaplink::ContentInviteAvailableListGetReqCtx::ContentInviteAvailableListGetReqCtx(s32 offset, s32 count) : nCaplink::HttpRequestContext(33) {
    mOffset = offset;
    mCount = count;
    mContentInviteInfoTbl.mAutoDelete = true;
}

void nCaplink::ContentInviteAvailableListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentInviteAvailableListGetAns* pListener = static_cast<nCaplink::ContentInviteAvailableListGetAns*>(mpListener);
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
            mIsInProgress = false;
            nCaplink::ContentInviteAvailableListGetAns* pListener = static_cast<nCaplink::ContentInviteAvailableListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setContentInviteInfoTbl(mContentInviteInfoTbl);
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
        nCaplink::ContentInviteAvailableListGetAns* pListener = static_cast<nCaplink::ContentInviteAvailableListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentInviteAvailableListGetAns* pListener = static_cast<nCaplink::ContentInviteAvailableListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mOffset > 0) {
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount > 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/invite/available/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentInviteAvailableListGetAns* pListener = static_cast<nCaplink::ContentInviteAvailableListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cContentInviteAvailableUserInfo* info = new (16u) cContentInviteAvailableUserInfo(mUniqueId, mNickname, mIcon);
        if (info != nullptr) {
            mpParent->mContentInviteInfoTbl.add(info);
        }
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "icon") != 0) {
                    if (::strcmp(chars, "code") != 0) {
                        int t0 = ::strcmp(chars, "detail_message");
                        mbCode = false;
                        mbTotal = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        if (t0 != 0) {
                            mbDetailMessage = false;
                        } else {
                            mbDetailMessage = true;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        mbCode = true;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbIcon = true;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbNickname = true;
                mbIcon = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbNickname = false;
            mbIcon = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbDetailMessage = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbCode = false;
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ContentInviteAvailableListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ContentInviteAvailableListGetReqCtx::getDTI() const {
    return nCaplink::ContentInviteAvailableListGetReqCtx::DTI;
}

