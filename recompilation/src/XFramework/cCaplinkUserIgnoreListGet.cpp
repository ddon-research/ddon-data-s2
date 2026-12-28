// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserIgnoreListGet.h"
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

inline nCaplink::UserIgnoreListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserIgnoreListGetReqCtx::MyDTI nCaplink::UserIgnoreListGetReqCtx::DTI("UserIgnoreListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::UserIgnoreListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserIgnoreListGetReqCtx;
}

void* nCaplink::UserIgnoreListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserIgnoreListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserIgnoreListGetReqCtx::DTI.mID);
}

nCaplink::UserIgnoreListGetReqCtx::UserIgnoreListGetReqCtx(s32 offset, s32 count) : nCaplink::HttpRequestContext(10) {
    mOffset = offset;
    mCount = count;
    mIgnoreUserInfoTbl.mAutoDelete = true;
}

void nCaplink::UserIgnoreListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserIgnoreListGetAns* pListener = static_cast<nCaplink::UserIgnoreListGetAns*>(mpListener);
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
            nCaplink::UserIgnoreListGetAns* pListener = static_cast<nCaplink::UserIgnoreListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setIgnoreUserInfoTbl(mIgnoreUserInfoTbl);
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
        nCaplink::UserIgnoreListGetAns* pListener = static_cast<nCaplink::UserIgnoreListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserIgnoreListGetAns* pListener = static_cast<nCaplink::UserIgnoreListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserIgnoreListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        if (mOffset >= 0) {
            data.format("offset=%d", mOffset);
            index_num++;
        } else if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/user/ignore/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserIgnoreListGetAns* pListener = static_cast<nCaplink::UserIgnoreListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::beginObject() {
}

__attribute__((weak)) void nCaplink::UserIgnoreListGetReqCtx::JsonParser::endObject() {
    DDON_STUB("nCaplink::UserIgnoreListGetReqCtx::JsonParser::endObject")
    /* stub */
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "icon") != 0) {
                    if (::strcmp(chars, "message") != 0) {
                        if (::strcmp(chars, "ignore_at") != 0) {
                            if (::strcmp(chars, "code") != 0) {
                                int t0 = ::strcmp(chars, "detail_message");
                                mbCode = false;
                                mbMessage = false;
                                mbIgnoreAt = false;
                                mbTotal = false;
                                mbUniqueId = false;
                                mbNickname = false;
                                mbIcon = false;
                                if (t0 == 0) {
                                    mbDetailMessage = true;
                                } else {
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbMessage = false;
                                mbIgnoreAt = false;
                                mbTotal = false;
                                mbUniqueId = false;
                                mbNickname = false;
                                mbIcon = false;
                                mbCode = true;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbMessage = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbIgnoreAt = true;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        mbMessage = true;
                        mbIgnoreAt = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbIcon = true;
                    mbMessage = false;
                    mbIgnoreAt = false;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbNickname = true;
                mbDetailMessage = false;
                mbIcon = false;
                mbMessage = false;
                mbIgnoreAt = false;
                mbCode = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbCode = false;
            mbDetailMessage = false;
            mbNickname = false;
            mbIcon = false;
            mbMessage = false;
            mbIgnoreAt = false;
        }
    } else {
        mbTotal = true;
        mbDetailMessage = false;
        mbIgnoreAt = false;
        mbCode = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbMessage = false;
    }
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbMessage) {
        mMessage = chars;
    } else if (mbIgnoreAt) {
        mIgnoreAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::UserIgnoreListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserIgnoreListGetReqCtx::getDTI() const {
    return nCaplink::UserIgnoreListGetReqCtx::DTI;
}

