// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendEntrySendListGet.h"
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

inline nCaplink::FriendEntrySendListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendEntrySendListGetReqCtx::MyDTI nCaplink::FriendEntrySendListGetReqCtx::DTI("FriendEntrySendListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::FriendEntrySendListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendEntrySendListGetReqCtx;
}

void* nCaplink::FriendEntrySendListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendEntrySendListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendEntrySendListGetReqCtx::DTI.mID);
}

nCaplink::FriendEntrySendListGetReqCtx::FriendEntrySendListGetReqCtx(s32 offset, s32 count) : nCaplink::HttpRequestContext(15) {
    mOffset = offset;
    mCount = count;
    mFriendEntryInfoTbl.mAutoDelete = true;
}

void nCaplink::FriendEntrySendListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendEntrySendListGetAns* pListener = static_cast<nCaplink::FriendEntrySendListGetAns*>(mpListener);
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
            nCaplink::FriendEntrySendListGetAns* pListener = static_cast<nCaplink::FriendEntrySendListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->clearFriendEntryInfoTbl();
                    pListener->setTotal(mTotal);
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setFriendEntryInfoTbl(mFriendEntryInfoTbl);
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
        nCaplink::FriendEntrySendListGetAns* pListener = static_cast<nCaplink::FriendEntrySendListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendEntrySendListGetAns* pListener = static_cast<nCaplink::FriendEntrySendListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mOffset >= 0) {
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/request/send/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendEntrySendListGetAns* pListener = static_cast<nCaplink::FriendEntrySendListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cFriendEntryInfo* info = new (16u) cFriendEntryInfo(mUniqueId, mNickname, mIcon, mMessage, -1, mRequestAt, mUpdatedAt);
        if (info != nullptr) {
            mpParent->mFriendEntryInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "icon") != 0) {
                    if (::strcmp(chars, "message") != 0) {
                        if (::strcmp(chars, "request_at") != 0) {
                            if (::strcmp(chars, "updated_at") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbTotal = false;
                                    mbUniqueId = false;
                                    mbNickname = false;
                                    mbIcon = false;
                                    mbMessage = false;
                                    mbRequestAt = false;
                                    mbUpdatedAt = false;
                                    mbCode = false;
                                    if (t0 == 0) {
                                        mbDetailMessage = true;
                                    } else {
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbUpdatedAt = false;
                                    mbMessage = false;
                                    mbRequestAt = false;
                                    mbTotal = false;
                                    mbUniqueId = false;
                                    mbNickname = false;
                                    mbIcon = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbMessage = false;
                                mbRequestAt = false;
                                mbTotal = false;
                                mbUniqueId = false;
                                mbNickname = false;
                                mbIcon = false;
                                mbUpdatedAt = true;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbMessage = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbRequestAt = true;
                            mbUpdatedAt = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                        mbMessage = true;
                        mbRequestAt = false;
                        mbUpdatedAt = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbMessage = false;
                    mbIcon = true;
                    mbRequestAt = false;
                    mbUpdatedAt = false;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbNickname = true;
                mbCode = false;
                mbDetailMessage = false;
                mbIcon = false;
                mbMessage = false;
                mbRequestAt = false;
                mbUpdatedAt = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbDetailMessage = false;
            mbUpdatedAt = false;
            mbCode = false;
            mbNickname = false;
            mbIcon = false;
            mbMessage = false;
            mbRequestAt = false;
        }
    } else {
        mbTotal = true;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbMessage = false;
        mbRequestAt = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbMessage) {
        mMessage = chars;
    } else if (mbRequestAt) {
        mRequestAt = chars;
    } else if (mbUpdatedAt) {
        mUpdatedAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbCode) {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void nCaplink::FriendEntrySendListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendEntrySendListGetReqCtx::getDTI() const {
    return nCaplink::FriendEntrySendListGetReqCtx::DTI;
}

