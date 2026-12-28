// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendEntryRecvListGet.h"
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

inline nCaplink::FriendEntryRecvListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendEntryRecvListGetReqCtx::MyDTI nCaplink::FriendEntryRecvListGetReqCtx::DTI("FriendEntryRecvListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::FriendEntryRecvListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendEntryRecvListGetReqCtx;
}

void* nCaplink::FriendEntryRecvListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendEntryRecvListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendEntryRecvListGetReqCtx::DTI.mID);
}

nCaplink::FriendEntryRecvListGetReqCtx::FriendEntryRecvListGetReqCtx(MT_CTSTR datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(14) {
    mDatetime.value = nullptr;
    if (datetime != "") {
        if (datetime != nullptr) {
            size_t t0 = ::strlen(datetime);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mDatetime.value = static_cast<MtString::STRING*>(t1);
                mDatetime.value->ref = 1;
                mDatetime.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mDatetime.value->str), datetime);
                mOffset = offset;
                mCount = count;
                mFriendEntryInfoTbl.mAutoDelete = true;
            } else {
                mDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mFriendEntryInfoTbl.mAutoDelete = true;
            }
        } else {
            mDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mFriendEntryInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mFriendEntryInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendEntryRecvListGetAns* pListener = static_cast<nCaplink::FriendEntryRecvListGetAns*>(mpListener);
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
            nCaplink::FriendEntryRecvListGetAns* pListener = static_cast<nCaplink::FriendEntryRecvListGetAns*>(mpListener);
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
        nCaplink::FriendEntryRecvListGetAns* pListener = static_cast<nCaplink::FriendEntryRecvListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendEntryRecvListGetAns* pListener = static_cast<nCaplink::FriendEntryRecvListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mDatetime.length() != 0) {
            data += tmp.format("from_datetime=%s", mDatetime.ptr());
            index_num++;
        }
        if (mOffset >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("offset=%d", mOffset);
            index_num++;
        }
        if (mCount >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/request/receive/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendEntryRecvListGetAns* pListener = static_cast<nCaplink::FriendEntryRecvListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cFriendEntryInfo* info = new (16u) cFriendEntryInfo(mUniqueId, mNickname, mIcon, mMessage, mStatus, mRequestAt, mUpdatedAt);
        if (info != nullptr) {
            mpParent->mFriendEntryInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "nickname") != 0) {
                if (::strcmp(chars, "icon") != 0) {
                    if (::strcmp(chars, "message") != 0) {
                        if (::strcmp(chars, "status") != 0) {
                            if (::strcmp(chars, "request_at") != 0) {
                                if (::strcmp(chars, "updated_at") != 0) {
                                    if (::strcmp(chars, "code") != 0) {
                                        int t0 = ::strcmp(chars, "detail_message");
                                        mbCode = false;
                                        mbTotal = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbIcon = false;
                                        mbMessage = false;
                                        mbStatus = false;
                                        mbRequestAt = false;
                                        mbUpdatedAt = false;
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
                                        mbMessage = false;
                                        mbStatus = false;
                                        mbRequestAt = false;
                                        mbUpdatedAt = false;
                                        mbCode = true;
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbRequestAt = false;
                                    mbMessage = false;
                                    mbStatus = false;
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
                                mbStatus = false;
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
                            mbMessage = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbStatus = true;
                            mbRequestAt = false;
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
                        mbDetailMessage = false;
                        mbStatus = false;
                        mbRequestAt = false;
                        mbUpdatedAt = false;
                        mbCode = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbNickname = false;
                    mbIcon = true;
                    mbCode = false;
                    mbDetailMessage = false;
                    mbMessage = false;
                    mbStatus = false;
                    mbRequestAt = false;
                    mbUpdatedAt = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbNickname = true;
                mbDetailMessage = false;
                mbUpdatedAt = false;
                mbCode = false;
                mbIcon = false;
                mbMessage = false;
                mbStatus = false;
                mbRequestAt = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbNickname = false;
            mbCode = false;
            mbDetailMessage = false;
            mbMessage = false;
            mbStatus = false;
            mbRequestAt = false;
            mbUpdatedAt = false;
        }
    } else {
        mbTotal = true;
        mbUniqueId = false;
        mbNickname = false;
        mbCode = false;
        mbDetailMessage = false;
        mbMessage = false;
        mbStatus = false;
        mbRequestAt = false;
        mbUpdatedAt = false;
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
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

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbStatus) {
            mStatus = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::FriendEntryRecvListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendEntryRecvListGetReqCtx::getDTI() const {
    return nCaplink::FriendEntryRecvListGetReqCtx::DTI;
}

