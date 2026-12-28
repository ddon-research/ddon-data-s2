// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserSearch.h"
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

inline nCaplink::UserSearchReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserSearchReqCtx::MyDTI nCaplink::UserSearchReqCtx::DTI("UserSearchReqCtx", &::nCaplink::HttpRequestContext::DTI, 168ul, 0u, 0u);

MtObject* nCaplink::UserSearchReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserSearchReqCtx;
}

void* nCaplink::UserSearchReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserSearchReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserSearchReqCtx::DTI.mID);
}

nCaplink::UserSearchReqCtx::UserSearchReqCtx(s32 searchType, MT_CTSTR keyword, s32 offset, s32 count) : nCaplink::HttpRequestContext(3) {
    mReqKeyword.value = nullptr;
    mReqType = searchType;
    if (keyword != "") {
        if (keyword != nullptr) {
            size_t t0 = ::strlen(keyword);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mReqKeyword.value = static_cast<MtString::STRING*>(t1);
                mReqKeyword.value->ref = 1;
                mReqKeyword.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mReqKeyword.value->str), keyword);
                mReqOffset = offset;
                mReqCount = count;
                mUserInfoTbl.mAutoDelete = true;
            } else {
                mReqKeyword.value = nullptr;
                mReqOffset = offset;
                mReqCount = count;
                mUserInfoTbl.mAutoDelete = true;
            }
        } else {
            mReqKeyword.value = nullptr;
            mReqOffset = offset;
            mReqCount = count;
            mUserInfoTbl.mAutoDelete = true;
        }
    } else {
        mReqOffset = offset;
        mReqCount = count;
        mUserInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::UserSearchReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserSearchAns* pListener = static_cast<nCaplink::UserSearchAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
                mUserInfoTbl.deleteAll(true);
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            mIsInProgress = false;
            nCaplink::UserSearchAns* pListener = static_cast<nCaplink::UserSearchAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setUserInfoTbl(mUserInfoTbl);
                } else {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                    pListener->setError(2, mCode, mDetailMessage.ptr());
                }
                mUserInfoTbl.deleteAll(true);
            }
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_ERROR: {
        nCaplink::UserSearchAns* pListener = static_cast<nCaplink::UserSearchAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserSearchAns* pListener = static_cast<nCaplink::UserSearchAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserSearchReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data += tmp.format("keyword_type=%d", mReqType);
        data += tmp.format("&keyword=%s", mReqKeyword.ptr());
        if (mReqOffset >= 0) {
            data += tmp.format("&offset=%d", mReqOffset);
        }
        if (mReqCount >= 0) {
            data += tmp.format("&count=%d", mReqCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/user/search/list", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserSearchAns* pListener = static_cast<nCaplink::UserSearchAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserSearchReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::UserSearchReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::UserSearchReqCtx::JsonParser::beginObject() {
}

void nCaplink::UserSearchReqCtx::JsonParser::endObject() {
    if (mbArray) {
        mpParent->mUserInfoTbl.add(new (16u) nCaplink::cUserBaseInfo(mUniqueId, mNickname, mIcon, ""));
    }
}

void nCaplink::UserSearchReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "count") != 0) {
            if (::strcmp(chars, "unique_id") != 0) {
                if (::strcmp(chars, "nickname") != 0) {
                    if (::strcmp(chars, "icon") != 0) {
                        if (::strcmp(chars, "code") != 0) {
                            int t0 = ::strcmp(chars, "detail_message");
                            mbIconNormalUrl = false;
                            mbCode = false;
                            mbTotal = false;
                            mbCount = false;
                            mbUniqueId = false;
                            mbNickName = false;
                            if (t0 == 0) {
                                mbDetailMessage = true;
                            } else {
                                mbDetailMessage = false;
                            }
                        } else {
                            mbIconNormalUrl = false;
                            mbTotal = false;
                            mbCount = false;
                            mbUniqueId = false;
                            mbNickName = false;
                            mbCode = true;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbCount = false;
                        mbUniqueId = false;
                        mbNickName = false;
                        mbIconNormalUrl = true;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbCount = false;
                    mbUniqueId = false;
                    mbNickName = true;
                    mbIconNormalUrl = false;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbCount = false;
                mbUniqueId = true;
                mbNickName = false;
                mbIconNormalUrl = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbCount = true;
            mbDetailMessage = false;
            mbUniqueId = false;
            mbNickName = false;
            mbIconNormalUrl = false;
            mbCode = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
        mbCount = false;
        mbUniqueId = false;
        mbNickName = false;
        mbIconNormalUrl = false;
    }
}

void nCaplink::UserSearchReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickName) {
        mNickname = chars;
    } else if (mbIconNormalUrl) {
        mIcon = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::UserSearchReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCount) {
            mpParent->mCount = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::UserSearchReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserSearchReqCtx::getDTI() const {
    return nCaplink::UserSearchReqCtx::DTI;
}

