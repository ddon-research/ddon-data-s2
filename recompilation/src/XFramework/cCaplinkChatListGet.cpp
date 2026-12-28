// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatListGet.h"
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

inline nCaplink::ChatListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatListGetReqCtx::MyDTI nCaplink::ChatListGetReqCtx::DTI("ChatListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 200ul, 0u, 0u);

MtObject* nCaplink::ChatListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatListGetReqCtx;
}

void* nCaplink::ChatListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatListGetReqCtx::DTI.mID);
}

nCaplink::ChatListGetReqCtx::ChatListGetReqCtx(s32 id_type, MT_CTSTR id, s32 offset_id, s32 count) : nCaplink::HttpRequestContext(44) {
    mUniqueId.value = nullptr;
    mId.value = nullptr;
    mGroupName.value = nullptr;
    mIdType = id_type;
    if (id != "") {
        if (id != nullptr) {
            size_t t0 = ::strlen(id);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mId.value = static_cast<MtString::STRING*>(t1);
                mId.value->ref = 1;
                mId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mId.value->str), id);
                mOffsetId = offset_id;
                mCount = count;
                mChatUserInfoTbl.mAutoDelete = true;
            } else {
                mId.value = nullptr;
                mOffsetId = offset_id;
                mCount = count;
                mChatUserInfoTbl.mAutoDelete = true;
            }
        } else {
            mId.value = nullptr;
            mOffsetId = offset_id;
            mCount = count;
            mChatUserInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffsetId = offset_id;
        mCount = count;
        mChatUserInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::ChatListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatListGetAns* pListener = static_cast<nCaplink::ChatListGetAns*>(mpListener);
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
            nCaplink::ChatListGetAns* pListener = static_cast<nCaplink::ChatListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setChatGroupInfo(mStatus, mGroupName.ptr(), mMemberTotal, mMemberLimmit, mLastChatId);
                    pListener->setChatUserInfoTbl(&mChatUserInfoTbl);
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
        nCaplink::ChatListGetAns* pListener = static_cast<nCaplink::ChatListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatListGetAns* pListener = static_cast<nCaplink::ChatListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data += tmp.format("id_type=%d", mIdType);
        data += tmp.format("&id=%s", mId.ptr());
        if (mOffsetId >= 0) {
            data += tmp.format("&offset_id=%d", mOffsetId);
        }
        if (mCount >= 0) {
            data += tmp.format("&count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/list", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatListGetAns* pListener = static_cast<nCaplink::ChatListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ChatListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ChatListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ChatListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cChatUserInfo* info = new (16u) cChatUserInfo(mChatId, mUniqueId, mNickname, mIcon, mChatType, mMessage, mStampId, mStamp, mStampComment, mImage, mImagePixelSize, mPosition, mPlatformId, mContentId, mCreatedAt);
        if (info != nullptr) {
            mpParent->mChatUserInfoTbl.add(info);
        }
    }
}

void nCaplink::ChatListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (strcmp(chars, "status") == 0) {
        mbStatus = true;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "group_name") == 0) {
        mbStatus = false;
        mbGroupName = true;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "member_total") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = true;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "member_limit") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = true;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "last_chat_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = true;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "chat_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = true;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "unique_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = true;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "nickname") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = true;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "icon") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = true;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "chat_type") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = true;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "message") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = true;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "stamp_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = true;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "stamp") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = true;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "stamp_comment") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = true;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "image") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = true;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "image_pixel_size") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = true;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "position") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = true;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "platform_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = true;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "content_id") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = true;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "created_at") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = true;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "code") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = true;
        mbDetailMessage = false;
    } else if (strcmp(chars, "detail_message") == 0) {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = true;
    } else {
        mbStatus = false;
        mbGroupName = false;
        mbMemberTotal = false;
        mbMemberLimmit = false;
        mbLastChatId = false;
        mbChatId = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbChatType = false;
        mbMessage = false;
        mbStampId = false;
        mbStamp = false;
        mbStampComment = false;
        mbImage = false;
        mbImagePixelSize = false;
        mbPosition = false;
        mbPlatformId = false;
        mbContentId = false;
        mbCreatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

__attribute__((weak)) void nCaplink::ChatListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    DDON_STUB("nCaplink::ChatListGetReqCtx::JsonParser::string")
    /* stub */
}

void nCaplink::ChatListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatListGetReqCtx::JsonParser::number(s64 value) {
    if (mbStatus) {
        mpParent->mStatus = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbMemberTotal) {
            mpParent->mMemberTotal = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbMemberLimmit) {
                mpParent->mMemberLimmit = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbLastChatId) {
                    mpParent->mLastChatId = static_cast<s32>(static_cast<unsigned int>(value));
                } else {
                    if (mbChatId) {
                        mChatId = static_cast<s32>(static_cast<unsigned int>(value));
                    } else {
                        if (mbChatType) {
                            mChatType = static_cast<s32>(static_cast<unsigned int>(value));
                        } else {
                            if (mbStampId) {
                                mStampId = static_cast<s32>(static_cast<unsigned int>(value));
                            } else {
                                if (mbPlatformId) {
                                    mPlatformId = static_cast<s32>(static_cast<unsigned int>(value));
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

void nCaplink::ChatListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatListGetReqCtx::getDTI() const {
    return nCaplink::ChatListGetReqCtx::DTI;
}

void nCaplink::ChatListGetAns::init() {
    nCaplink::ContextListener::init();
    mChatStatus = 0;
    mChatGroupName = "";
    mChatMemberTotal = 0;
    mChatMemberLimmit = 0;
    mChatLastChatId = 0;
    mChatUserInfoTbl.setAutoDelete(true);
    mChatUserInfoTbl.deleteAll(true);
}

