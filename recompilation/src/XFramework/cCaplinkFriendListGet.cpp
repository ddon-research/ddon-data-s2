// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkFriendListGet.h"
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

inline nCaplink::FriendListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::FriendListGetReqCtx::MyDTI nCaplink::FriendListGetReqCtx::DTI("FriendListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 168ul, 0u, 0u);

MtObject* nCaplink::FriendListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::FriendListGetReqCtx;
}

void* nCaplink::FriendListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::FriendListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::FriendListGetReqCtx::DTI.mID);
}

nCaplink::FriendListGetReqCtx::FriendListGetReqCtx(MT_CTSTR from_datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(17) {
    mFromDatetime.value = nullptr;
    mUniqueId.value = nullptr;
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
                mFriendInfoTbl.mAutoDelete = true;
            } else {
                mFromDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mFriendInfoTbl.mAutoDelete = true;
            }
        } else {
            mFromDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mFriendInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mFriendInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::FriendListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::FriendListGetAns* pListener = static_cast<nCaplink::FriendListGetAns*>(mpListener);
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
            nCaplink::FriendListGetAns* pListener = static_cast<nCaplink::FriendListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setLimmit(mLimmit);
                    pListener->setFriendInfoTbl(mFriendInfoTbl);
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
        nCaplink::FriendListGetAns* pListener = static_cast<nCaplink::FriendListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::FriendListGetAns* pListener = static_cast<nCaplink::FriendListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::FriendListGetReqCtx::request() {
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
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/friend/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::FriendListGetAns* pListener = static_cast<nCaplink::FriendListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::FriendListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::FriendListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::FriendListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::FriendListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cFriendInfo* info = new (16u) cFriendInfo(mUniqueId, mNickname, mLabelname, mMemo, mIcon, mComment, mAccordAt, mUpdatedAt, mPrivacy, mAttribute, mAlive);
        if (info != nullptr) {
            mpParent->mFriendInfoTbl.add(info);
        }
    }
}

void nCaplink::FriendListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "limit") != 0) {
            if (::strcmp(chars, "unique_id") != 0) {
                if (::strcmp(chars, "nickname") != 0) {
                    if (::strcmp(chars, "labelname") != 0) {
                        if (::strcmp(chars, "memo") != 0) {
                            if (::strcmp(chars, "privacy") != 0) {
                                if (::strcmp(chars, "icon") != 0) {
                                    if (::strcmp(chars, "comment") != 0) {
                                        if (::strcmp(chars, "attribute") != 0) {
                                            if (::strcmp(chars, "alive") != 0) {
                                                if (::strcmp(chars, "accord_at") != 0) {
                                                    if (::strcmp(chars, "updated_at") != 0) {
                                                        if (::strcmp(chars, "code") != 0) {
                                                            int t0 = ::strcmp(chars, "detail_message");
                                                            mbUpdatedAt = false;
                                                            mbCode = false;
                                                            mbComment = false;
                                                            mbAttribute = false;
                                                            mbAlive = false;
                                                            mbAccordAt = false;
                                                            mbTotal = false;
                                                            mbLimmit = false;
                                                            mbUniqueId = false;
                                                            mbNickname = false;
                                                            mbLabelname = false;
                                                            mbMemo = false;
                                                            mbPrivacy = false;
                                                            mbIcon = false;
                                                            if (t0 == 0) {
                                                                mbDetailMessage = true;
                                                            } else {
                                                                mbDetailMessage = false;
                                                            }
                                                        } else {
                                                            mbUpdatedAt = false;
                                                            mbComment = false;
                                                            mbAttribute = false;
                                                            mbAlive = false;
                                                            mbAccordAt = false;
                                                            mbTotal = false;
                                                            mbLimmit = false;
                                                            mbUniqueId = false;
                                                            mbNickname = false;
                                                            mbLabelname = false;
                                                            mbMemo = false;
                                                            mbPrivacy = false;
                                                            mbIcon = false;
                                                            mbCode = true;
                                                            mbDetailMessage = false;
                                                        }
                                                    } else {
                                                        mbComment = false;
                                                        mbAttribute = false;
                                                        mbAlive = false;
                                                        mbAccordAt = false;
                                                        mbTotal = false;
                                                        mbLimmit = false;
                                                        mbUniqueId = false;
                                                        mbNickname = false;
                                                        mbLabelname = false;
                                                        mbMemo = false;
                                                        mbPrivacy = false;
                                                        mbIcon = false;
                                                        mbUpdatedAt = true;
                                                        mbCode = false;
                                                        mbDetailMessage = false;
                                                    }
                                                } else {
                                                    mbAlive = false;
                                                    mbComment = false;
                                                    mbAttribute = false;
                                                    mbTotal = false;
                                                    mbLimmit = false;
                                                    mbUniqueId = false;
                                                    mbNickname = false;
                                                    mbLabelname = false;
                                                    mbMemo = false;
                                                    mbPrivacy = false;
                                                    mbIcon = false;
                                                    mbAccordAt = true;
                                                    mbUpdatedAt = false;
                                                    mbCode = false;
                                                    mbDetailMessage = false;
                                                }
                                            } else {
                                                mbComment = false;
                                                mbAttribute = false;
                                                mbTotal = false;
                                                mbLimmit = false;
                                                mbUniqueId = false;
                                                mbNickname = false;
                                                mbLabelname = false;
                                                mbMemo = false;
                                                mbPrivacy = false;
                                                mbIcon = false;
                                                mbAlive = true;
                                                mbAccordAt = false;
                                                mbUpdatedAt = false;
                                                mbCode = false;
                                                mbDetailMessage = false;
                                            }
                                        } else {
                                            mbComment = false;
                                            mbTotal = false;
                                            mbLimmit = false;
                                            mbUniqueId = false;
                                            mbNickname = false;
                                            mbLabelname = false;
                                            mbMemo = false;
                                            mbPrivacy = false;
                                            mbIcon = false;
                                            mbAttribute = true;
                                            mbDetailMessage = false;
                                            mbAlive = false;
                                            mbAccordAt = false;
                                            mbUpdatedAt = false;
                                            mbCode = false;
                                        }
                                    } else {
                                        mbTotal = false;
                                        mbLimmit = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbLabelname = false;
                                        mbMemo = false;
                                        mbPrivacy = false;
                                        mbIcon = false;
                                        mbComment = true;
                                        mbCode = false;
                                        mbDetailMessage = false;
                                        mbAttribute = false;
                                        mbAlive = false;
                                        mbAccordAt = false;
                                        mbUpdatedAt = false;
                                    }
                                } else {
                                    mbPrivacy = false;
                                    mbLabelname = false;
                                    mbMemo = false;
                                    mbTotal = false;
                                    mbLimmit = false;
                                    mbUniqueId = false;
                                    mbNickname = false;
                                    mbIcon = true;
                                    mbDetailMessage = false;
                                    mbUpdatedAt = false;
                                    mbCode = false;
                                    mbComment = false;
                                    mbAttribute = false;
                                    mbAlive = false;
                                    mbAccordAt = false;
                                }
                            } else {
                                mbLabelname = false;
                                mbMemo = false;
                                mbTotal = false;
                                mbLimmit = false;
                                mbUniqueId = false;
                                mbNickname = false;
                                mbPrivacy = true;
                                mbIcon = false;
                                mbComment = false;
                                mbAttribute = false;
                                mbAlive = false;
                                mbAccordAt = false;
                                mbUpdatedAt = false;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbLabelname = false;
                            mbTotal = false;
                            mbLimmit = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbMemo = true;
                            mbDetailMessage = false;
                            mbPrivacy = false;
                            mbIcon = false;
                            mbComment = false;
                            mbAttribute = false;
                            mbAlive = false;
                            mbAccordAt = false;
                            mbUpdatedAt = false;
                            mbCode = false;
                        }
                    } else {
                        mbTotal = false;
                        mbLimmit = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbLabelname = true;
                        mbCode = false;
                        mbDetailMessage = false;
                        mbMemo = false;
                        mbPrivacy = false;
                        mbIcon = false;
                        mbComment = false;
                        mbAttribute = false;
                        mbAlive = false;
                        mbAccordAt = false;
                        mbUpdatedAt = false;
                    }
                } else {
                    mbTotal = false;
                    mbLimmit = false;
                    mbUniqueId = false;
                    mbNickname = true;
                    mbDetailMessage = false;
                    mbUpdatedAt = false;
                    mbCode = false;
                    mbLabelname = false;
                    mbMemo = false;
                    mbPrivacy = false;
                    mbIcon = false;
                    mbComment = false;
                    mbAttribute = false;
                    mbAlive = false;
                    mbAccordAt = false;
                }
            } else {
                mbTotal = false;
                mbLimmit = false;
                mbUniqueId = true;
                mbAccordAt = false;
                mbUpdatedAt = false;
                mbCode = false;
                mbDetailMessage = false;
                mbNickname = false;
                mbLabelname = false;
                mbMemo = false;
                mbPrivacy = false;
                mbIcon = false;
                mbComment = false;
                mbAttribute = false;
                mbAlive = false;
            }
        } else {
            mbTotal = false;
            mbLimmit = true;
            mbDetailMessage = false;
            mbAlive = false;
            mbAccordAt = false;
            mbUpdatedAt = false;
            mbCode = false;
            mbUniqueId = false;
            mbNickname = false;
            mbLabelname = false;
            mbMemo = false;
            mbPrivacy = false;
            mbIcon = false;
            mbComment = false;
            mbAttribute = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
        mbAttribute = false;
        mbAlive = false;
        mbAccordAt = false;
        mbUpdatedAt = false;
        mbLimmit = false;
        mbUniqueId = false;
        mbNickname = false;
        mbLabelname = false;
        mbMemo = false;
        mbPrivacy = false;
        mbIcon = false;
        mbComment = false;
    }
}

void nCaplink::FriendListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbLabelname) {
        mLabelname = chars;
    } else if (mbMemo) {
        mMemo = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbComment) {
        mComment = chars;
    } else if (mbAccordAt) {
        mAccordAt = chars;
    } else if (mbUpdatedAt) {
        mUpdatedAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::FriendListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::FriendListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbLimmit) {
            mpParent->mLimmit = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbPrivacy) {
                mPrivacy = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbAttribute) {
                    mAttribute = static_cast<s8>(static_cast<unsigned char>(value));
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
    }
}

void nCaplink::FriendListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::FriendListGetReqCtx::getDTI() const {
    return nCaplink::FriendListGetReqCtx::DTI;
}

