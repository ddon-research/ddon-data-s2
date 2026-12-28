// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatGroupListGet.h"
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

inline nCaplink::ChatGroupListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatGroupListGetReqCtx::MyDTI nCaplink::ChatGroupListGetReqCtx::DTI("ChatGroupListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 200ul, 0u, 0u);

MtObject* nCaplink::ChatGroupListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatGroupListGetReqCtx;
}

void* nCaplink::ChatGroupListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatGroupListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatGroupListGetReqCtx::DTI.mID);
}

nCaplink::ChatGroupListGetReqCtx::ChatGroupListGetReqCtx(MT_CTSTR datetime, s32 offset, s32 count) : nCaplink::HttpRequestContext(48) {
    mGroupName.value = nullptr;
    mDatetime.value = nullptr;
    mKeyword.value = nullptr;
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
                mChatGroupInfoTbl.mAutoDelete = true;
            } else {
                mDatetime.value = nullptr;
                mOffset = offset;
                mCount = count;
                mChatGroupInfoTbl.mAutoDelete = true;
            }
        } else {
            mDatetime.value = nullptr;
            mOffset = offset;
            mCount = count;
            mChatGroupInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mChatGroupInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::ChatGroupListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatGroupListGetAns* pListener = static_cast<nCaplink::ChatGroupListGetAns*>(mpListener);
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
            nCaplink::ChatGroupListGetAns* pListener = static_cast<nCaplink::ChatGroupListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setTotal(mTotal);
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setChatGroupInfoTbl(&mChatGroupInfoTbl);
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
        nCaplink::ChatGroupListGetAns* pListener = static_cast<nCaplink::ChatGroupListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatGroupListGetAns* pListener = static_cast<nCaplink::ChatGroupListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatGroupListGetReqCtx::request() {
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
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/group/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatGroupListGetAns* pListener = static_cast<nCaplink::ChatGroupListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        nCaplink::cChatGroupInfo* info = new (16u) nCaplink::cChatGroupInfo(mIdType, mId, mStatus, mVisible, mGroupName, mGroupSkinId, mOwnerUniqueId, mOwnerNickname, mOwnerIcon, mLastChatId, mReadChatId, mMemberTotal, mMemberLimit, mUpdatedAt);
        if (info != nullptr) {
            mpParent->mChatGroupInfoTbl.add(info);
        }
    }
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (strcmp(chars, "total") == 0) {
        mbTotal = true;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
        mbIdType = false;
    } else if (strcmp(chars, "id_type") == 0) {
        mbTotal = false;
        mbIdType = true;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "id") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = true;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "status") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = true;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "visible") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = true;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "group_name") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = true;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "group_skin_id") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = true;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "owner_unique_id") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = true;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "owner_nickname") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = true;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "owner_icon") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = true;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "last_chat_id") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = true;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "read_chat_id") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = true;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "member_total") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = true;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "member_limit") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = true;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "updated_at") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = true;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "code") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = true;
        mbDetailMessage = false;
    } else if (strcmp(chars, "detail_message") == 0) {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = true;
    } else {
        mbTotal = false;
        mbIdType = false;
        mbId = false;
        mbStatus = false;
        mbVisible = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbLastChatId = false;
        mbReadChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbId) {
        mId = chars;
    } else if (mbGroupName) {
        mGroupName = chars;
    } else if (mbOwnerUniqueId) {
        mOwnerUniqueId = chars;
    } else if (mbOwnerNickname) {
        mOwnerNickname = chars;
    } else if (mbOwnerIcon) {
        mOwnerIcon = chars;
    } else if (mbUpdatedAt) {
        mUpdatedAt = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbIdType) {
            mIdType = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbStatus) {
                mStatus = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbVisible) {
                    mVisible = static_cast<s32>(static_cast<unsigned int>(value));
                } else {
                    if (mbGroupSkinId) {
                        mGroupSkinId = static_cast<s32>(static_cast<unsigned int>(value));
                    } else {
                        if (mbLastChatId) {
                            mLastChatId = static_cast<s32>(static_cast<unsigned int>(value));
                        } else {
                            if (mbReadChatId) {
                                mReadChatId = static_cast<s32>(static_cast<unsigned int>(value));
                            } else {
                                if (mbMemberTotal) {
                                    mMemberTotal = static_cast<s32>(static_cast<unsigned int>(value));
                                } else {
                                    if (mbMemberLimit) {
                                        mMemberLimit = static_cast<s32>(static_cast<unsigned int>(value));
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
            }
        }
    }
}

void nCaplink::ChatGroupListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatGroupListGetReqCtx::getDTI() const {
    return nCaplink::ChatGroupListGetReqCtx::DTI;
}

