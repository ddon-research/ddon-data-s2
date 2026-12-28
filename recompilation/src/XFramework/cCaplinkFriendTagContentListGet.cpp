// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendTagContentListGet.h"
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

inline nCaplink::FriendTagContentListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendTagContentListGetReqCtx::MyDTI nCaplink::FriendTagContentListGetReqCtx::DTI("FriendTagContentListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::FriendTagContentListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendTagContentListGetReqCtx;
}

void* nCaplink::FriendTagContentListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendTagContentListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendTagContentListGetReqCtx::DTI.mID);
}

nCaplink::FriendTagContentListGetReqCtx::FriendTagContentListGetReqCtx(MT_CTSTR from_datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(20) {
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
                mContentTagInfoTbl.mAutoDelete = true;
            } else {
                mFromDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mContentTagInfoTbl.mAutoDelete = true;
            }
        } else {
            mFromDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mContentTagInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mContentTagInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::FriendTagContentListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendTagContentListGetAns* pListener = static_cast<nCaplink::FriendTagContentListGetAns*>(mpListener);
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
            nCaplink::FriendTagContentListGetAns* pListener = static_cast<nCaplink::FriendTagContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setContentTagInfoTbl(mContentTagInfoTbl);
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
        nCaplink::FriendTagContentListGetAns* pListener = static_cast<nCaplink::FriendTagContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendTagContentListGetAns* pListener = static_cast<nCaplink::FriendTagContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendTagContentListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mFromDatetime.length() != 0) {
            data += tmp.format("from_datetime=%s", mFromDatetime.ptr());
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
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/tag/content/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendTagContentListGetAns* pListener = static_cast<nCaplink::FriendTagContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cContentTagInfo* info = new (16u) cContentTagInfo(mUniqueId, mTagId, mCharacterName, mOnline, mVisible, mUpdateAt);
        if (info != nullptr) {
            mpParent->mContentTagInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "tag_id") != 0) {
                if (::strcmp(chars, "character_name") != 0) {
                    if (::strcmp(chars, "online") != 0) {
                        if (::strcmp(chars, "visible") != 0) {
                            if (::strcmp(chars, "updated_at") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbTotal = false;
                                    mbUniqueId = false;
                                    mbTagId = false;
                                    mbCharacterName = false;
                                    mbOnline = false;
                                    mbVisible = false;
                                    mbUpdateAt = false;
                                    mbCode = false;
                                    if (t0 == 0) {
                                        mbDetailMessage = true;
                                    } else {
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbUpdateAt = false;
                                    mbOnline = false;
                                    mbVisible = false;
                                    mbTotal = false;
                                    mbUniqueId = false;
                                    mbTagId = false;
                                    mbCharacterName = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbOnline = false;
                                mbVisible = false;
                                mbTotal = false;
                                mbUniqueId = false;
                                mbTagId = false;
                                mbCharacterName = false;
                                mbUpdateAt = true;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbOnline = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbTagId = false;
                            mbCharacterName = false;
                            mbVisible = true;
                            mbUpdateAt = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbTagId = false;
                        mbCharacterName = false;
                        mbOnline = true;
                        mbVisible = false;
                        mbUpdateAt = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbTagId = false;
                    mbCharacterName = true;
                    mbDetailMessage = false;
                    mbOnline = false;
                    mbVisible = false;
                    mbUpdateAt = false;
                    mbCode = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbTagId = true;
                mbCode = false;
                mbDetailMessage = false;
                mbCharacterName = false;
                mbOnline = false;
                mbVisible = false;
                mbUpdateAt = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbDetailMessage = false;
            mbUpdateAt = false;
            mbCode = false;
            mbTagId = false;
            mbCharacterName = false;
            mbOnline = false;
            mbVisible = false;
        }
    } else {
        mbTotal = true;
        mbUniqueId = false;
        mbTagId = false;
        mbCharacterName = false;
        mbOnline = false;
        mbVisible = false;
        mbUpdateAt = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbCharacterName) {
        mCharacterName = chars;
    } else if (mbUpdateAt) {
        mUpdateAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbTagId) {
            mTagId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbOnline) {
                mOnline = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbVisible) {
                    mVisible = static_cast<s8>(static_cast<unsigned char>(value));
                } else {
                    if (mbCode) {
                        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                    }
                }
            }
        }
    }
}

void nCaplink::FriendTagContentListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendTagContentListGetReqCtx::getDTI() const {
    return nCaplink::FriendTagContentListGetReqCtx::DTI;
}

