// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendTagFreeListGet.h"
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

inline nCaplink::FriendTagFreeListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendTagFreeListGetReqCtx::MyDTI nCaplink::FriendTagFreeListGetReqCtx::DTI("FriendTagFreeListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::FriendTagFreeListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendTagFreeListGetReqCtx;
}

void* nCaplink::FriendTagFreeListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendTagFreeListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendTagFreeListGetReqCtx::DTI.mID);
}

nCaplink::FriendTagFreeListGetReqCtx::FriendTagFreeListGetReqCtx(MT_CTSTR from_datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(22) {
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
                mFreeTagInfoTbl.mAutoDelete = true;
            } else {
                mFromDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mFreeTagInfoTbl.mAutoDelete = true;
            }
        } else {
            mFromDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mFreeTagInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mFreeTagInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::FriendTagFreeListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendTagFreeListGetAns* pListener = static_cast<nCaplink::FriendTagFreeListGetAns*>(mpListener);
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
            nCaplink::FriendTagFreeListGetAns* pListener = static_cast<nCaplink::FriendTagFreeListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setFreeTagInfoTbl(mFreeTagInfoTbl);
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
        nCaplink::FriendTagFreeListGetAns* pListener = static_cast<nCaplink::FriendTagFreeListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendTagFreeListGetAns* pListener = static_cast<nCaplink::FriendTagFreeListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

__attribute__((weak)) void nCaplink::FriendTagFreeListGetReqCtx::request() {
    DDON_STUB("nCaplink::FriendTagFreeListGetReqCtx::request")
    /* stub */
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cFreeTagInfo* info = new (16u) cFreeTagInfo(mUniqueId, mTagId, mAlive, mUpdateAt);
        if (info != nullptr) {
            mpParent->mFreeTagInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "unique_id") != 0) {
            if (::strcmp(chars, "tag_id") != 0) {
                if (::strcmp(chars, "alive") != 0) {
                    if (::strcmp(chars, "updated_at") != 0) {
                        if (::strcmp(chars, "code") != 0) {
                            int t0 = ::strcmp(chars, "detail_message");
                            mbUpdateAt = false;
                            mbCode = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbTagId = false;
                            mbAlive = false;
                            if (t0 == 0) {
                                mbDetailMessage = true;
                            } else {
                                mbDetailMessage = false;
                            }
                        } else {
                            mbUpdateAt = false;
                            mbTotal = false;
                            mbUniqueId = false;
                            mbTagId = false;
                            mbAlive = false;
                            mbCode = true;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbUniqueId = false;
                        mbTagId = false;
                        mbAlive = false;
                        mbUpdateAt = true;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbUniqueId = false;
                    mbTagId = false;
                    mbAlive = true;
                    mbUpdateAt = false;
                    mbCode = false;
                    mbDetailMessage = false;
                }
            } else {
                mbTotal = false;
                mbUniqueId = false;
                mbTagId = true;
                mbAlive = false;
                mbUpdateAt = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbUniqueId = true;
            mbDetailMessage = false;
            mbTagId = false;
            mbAlive = false;
            mbUpdateAt = false;
            mbCode = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
        mbUniqueId = false;
        mbTagId = false;
        mbAlive = false;
        mbUpdateAt = false;
    }
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbUpdateAt) {
        mUpdateAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbTagId) {
            mTagId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbAlive) {
                mAlive = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbCode) {
                    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                }
            }
        }
    }
}

void nCaplink::FriendTagFreeListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendTagFreeListGetReqCtx::getDTI() const {
    return nCaplink::FriendTagFreeListGetReqCtx::DTI;
}

