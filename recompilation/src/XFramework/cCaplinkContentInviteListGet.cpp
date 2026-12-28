// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentInviteListGet.h"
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

inline nCaplink::ContentInviteListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentInviteListGetReqCtx::MyDTI nCaplink::ContentInviteListGetReqCtx::DTI("ContentInviteListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::ContentInviteListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentInviteListGetReqCtx;
}

void* nCaplink::ContentInviteListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentInviteListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentInviteListGetReqCtx::DTI.mID);
}

nCaplink::ContentInviteListGetReqCtx::ContentInviteListGetReqCtx(MT_CTSTR from_datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(36) {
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
                mOffset = offset;
                mCount = count;
                mContentInviteUserInfoTbl.mAutoDelete = true;
            } else {
                mFromDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mContentInviteUserInfoTbl.mAutoDelete = true;
            }
        } else {
            mFromDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mContentInviteUserInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mContentInviteUserInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::ContentInviteListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentInviteListGetAns* pListener = static_cast<nCaplink::ContentInviteListGetAns*>(mpListener);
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
            nCaplink::ContentInviteListGetAns* pListener = static_cast<nCaplink::ContentInviteListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setContentInviteUserInfoTbl(mContentInviteUserInfoTbl);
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
        nCaplink::ContentInviteListGetAns* pListener = static_cast<nCaplink::ContentInviteListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentInviteListGetAns* pListener = static_cast<nCaplink::ContentInviteListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentInviteListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        if (mFromDatetime.length() != 0) {
            data.format("from_datetime=%s", mFromDatetime.ptr());
            index_num++;
        }
        MtString add;
        if (mOffset >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += add.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += add.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/invite/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentInviteListGetAns* pListener = static_cast<nCaplink::ContentInviteListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cContentInviteUserInfo* info = new (16u) cContentInviteUserInfo(mUniqueId, mNickname, mIcon, mContentId, mMessage, mAlive, mCreateAt);
        if (info != nullptr) {
            mpParent->mContentInviteUserInfoTbl.add(info);
        }
    }
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "icon") != 0) {
                    if (::strcmp(chars, "content_id") != 0) {
                        if (::strcmp(chars, "message") != 0) {
                            if (::strcmp(chars, "alive") != 0) {
                                if (::strcmp(chars, "created_at") != 0) {
                                    if (::strcmp(chars, "code") != 0) {
                                        int t0 = ::strcmp(chars, "detail_message");
                                        mbCode = false;
                                        mbTotal = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbIcon = false;
                                        mbContentId = false;
                                        mbMessage = false;
                                        mbAlive = false;
                                        mbCreateAt = false;
                                        if (t0 == 0) {
                                            mbDetailMessage = true;
                                        } else {
                                            mbDetailMessage = false;
                                        }
                                    } else {
                                        mbTotal = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbIcon = false;
                                        mbContentId = false;
                                        mbMessage = false;
                                        mbAlive = false;
                                        mbCreateAt = false;
                                        mbCode = true;
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbAlive = false;
                                    mbContentId = false;
                                    mbMessage = false;
                                    mbTotal = false;
                                    mbUniqueId = false;
                                    mbNickname = false;
                                    mbIcon = false;
                                    mbCreateAt = true;
                                    mbCode = false;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbContentId = false;
                                mbMessage = false;
                                mbTotal = false;
                                mbUniqueId = false;
                                mbNickname = false;
                                mbIcon = false;
                                mbAlive = true;
                                mbCreateAt = false;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbContentId = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbMessage = true;
                            mbAlive = false;
                            mbCreateAt = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        mbContentId = true;
                        mbDetailMessage = false;
                        mbMessage = false;
                        mbAlive = false;
                        mbCreateAt = false;
                        mbCode = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbIcon = true;
                    mbCode = false;
                    mbDetailMessage = false;
                    mbContentId = false;
                    mbMessage = false;
                    mbAlive = false;
                    mbCreateAt = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbNickname = true;
                mbDetailMessage = false;
                mbCreateAt = false;
                mbCode = false;
                mbIcon = false;
                mbContentId = false;
                mbMessage = false;
                mbAlive = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbNickname = false;
            mbIcon = false;
            mbContentId = false;
            mbMessage = false;
            mbAlive = false;
            mbCreateAt = false;
            mbCode = false;
            mbDetailMessage = false;
        }
    } else {
        mbTotal = true;
        mbDetailMessage = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbContentId = false;
        mbMessage = false;
        mbAlive = false;
        mbCreateAt = false;
        mbCode = false;
    }
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbContentId) {
        mContentId = chars;
    } else if (mbMessage) {
        mMessage = chars;
    } else if (mbCreateAt) {
        mCreateAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::ContentInviteListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ContentInviteListGetReqCtx::getDTI() const {
    return nCaplink::ContentInviteListGetReqCtx::DTI;
}

