// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cCaplinkContentAchievementListGet.h"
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

const MtDTI& nCaplink::ContentAchievementListGetReqCtx::getDTI() const {
    return nCaplink::ContentAchievementListGetReqCtx::DTI;
}

void* nCaplink::ContentAchievementListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentAchievementListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentAchievementListGetReqCtx::DTI.mID);
}

nCaplink::ContentAchievementListGetReqCtx::ContentAchievementListGetReqCtx(MT_CTSTR content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) : nCaplink::HttpRequestContext(39) {
    mContentId.value = nullptr;
    if (content_id != "") {
        if (content_id != nullptr) {
            size_t t0 = ::strlen(content_id);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mContentId.value = static_cast<MtString::STRING*>(t1);
                mContentId.value->ref = 1;
                mContentId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mContentId.value->str), content_id);
                mCategory = category;
                mAlive = alive;
                mOrderby = orderby;
                mOffset = offset;
                mCount = count;
            } else {
                mContentId.value = nullptr;
                mCategory = category;
                mAlive = alive;
                mOrderby = orderby;
                mOffset = offset;
                mCount = count;
            }
        } else {
            mContentId.value = nullptr;
            mCategory = category;
            mAlive = alive;
            mOrderby = orderby;
            mOffset = offset;
            mCount = count;
        }
    } else {
        mCategory = category;
        mAlive = alive;
        mOrderby = orderby;
        mOffset = offset;
        mCount = count;
    }
}

void nCaplink::ContentAchievementListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentAchievementListGetAns* pListener = static_cast<nCaplink::ContentAchievementListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::ContentAchievementListGetReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ContentAchievementListGetAns* pListener = static_cast<nCaplink::ContentAchievementListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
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
        nCaplink::ContentAchievementListGetAns* pListener = static_cast<nCaplink::ContentAchievementListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentAchievementListGetAns* pListener = static_cast<nCaplink::ContentAchievementListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentAchievementListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtStringEx<256> data("");
        MtStringEx<64> temp("");
        data += temp.format("content_id=%s", mContentId.ptr());
        data += temp.format("&category=%d", mCategory);
        if (mAlive != -1) {
            data += temp.format("&alive=%d", mAlive);
        }
        data += temp.format("&orderby=%d", mOrderby);
        data += temp.format("&offset=%d", mOffset);
        data += temp.format("&count=%d", mCount);
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/achievement/list", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentAchievementListGetAns* pListener = static_cast<nCaplink::ContentAchievementListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ContentAchievementListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentAchievementListGetReqCtx::MyDTI nCaplink::ContentAchievementListGetReqCtx::DTI("ContentAchievementListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::ContentAchievementListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentAchievementListGetReqCtx;
}

nCaplink::ContentAchievementListGetReqCtx::JsonParser::~JsonParser() {
    if (mpAddInfo == nullptr) {
        return;
    }
    delete mpAddInfo;
    mpAddInfo = nullptr;
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::beginObject() {
    if (mbArray) {
        if (mpAddInfo != nullptr) {
            delete mpAddInfo;
            mpAddInfo = nullptr;
        }
        mpAddInfo = new (16u) cAchievementListInfo;
    }
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::endObject() {
    nCaplink::cAchievementListInfo* t0 = mpAddInfo;
    if (t0 == nullptr) {
        return;
    }
    nCaplink::ContentAchievementListGetAns* t1 = mpListener;
    u32 t2 = t1->mAchievementList.mLength;
    u32 t3 = t1->mAchievementList.mBufsiz;
    if (t2 < t3) {
        t1->mAchievementList.mLength = t2 + 1u;
        t1->mAchievementList.mpArray[t2] = static_cast<MtObject*>(t0);
        mpAddInfo = nullptr;
    } else {
        void* t4 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
        ::memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
        ::memcpy(t4, static_cast<const void*>(t1->mAchievementList.mpArray), static_cast<size_t>(t1->mAchievementList.mLength) * 8);
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(t1->mAchievementList.mpArray));
        t1->mAchievementList.mpArray = static_cast<MtObject* *>(t4);
        t1->mAchievementList.mBufsiz = t3 + 32u;
        u32 t5 = t1->mAchievementList.mLength;
        t1->mAchievementList.mLength = t5 + 1u;
        t1->mAchievementList.mpArray[t5] = static_cast<MtObject*>(t0);
        mpAddInfo = nullptr;
    }
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    MT_CTSTR name_list[17] = {
        "code",
        "detail_message",
        "total",
        "count",
        "achievement_id",
        "achievement_detail",
        "achievement_text",
        "extended",
        "category",
        "alive",
        "difficulty",
        "icon_url",
        "indefinite_flag",
        "start_at",
        "end_at",
        "bit",
        "achievement_count",
    };
    mFieldName = 17;
    for (u32 i = 0; i < 17; i++) {
        if (strcmp(chars, name_list[i]) == 0) {
            mFieldName = i;
            break;
        }
    }
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    switch (mFieldName) {
        case DETAIL_MESSAGE: {
            nCaplink::ContentAchievementListGetReqCtx* pParent = mpParent;
            char buff[256];
            MtCharset::convertUTF8toSJIS(chars, -1, buff, 256);
            pParent->mDetailMessage = buff;
            break;
        }
        case ACHIEVEMENT_DETAIL: {
            if (mpAddInfo != nullptr) {
                snprintf(mpAddInfo->mDetail, sizeof(mpAddInfo->mDetail), "%s", chars);
            }
            break;
        }
        case ACHIEVEMENT_TEXT: {
            if (mpAddInfo != nullptr) {
                snprintf(mpAddInfo->mText, sizeof(mpAddInfo->mText), "%s", chars);
            }
            break;
        }
        case ICON_URL: {
            if (mpAddInfo != nullptr) {
                snprintf(mpAddInfo->mIconUrl, sizeof(mpAddInfo->mIconUrl), "%s", chars);
            }
            break;
        }
        case START_AT: {
            if (mpAddInfo != nullptr) {
                snprintf(mpAddInfo->mStartAt, sizeof(mpAddInfo->mStartAt), "%s", chars);
            }
            break;
        }
        case END_AT: {
            if (mpAddInfo != nullptr) {
                snprintf(mpAddInfo->mEndAt, sizeof(mpAddInfo->mEndAt), "%s", chars);
            }
            break;
        }
        default: {
            break;
        }
    }
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::number(s64 value) {
    switch (mFieldName) {
        case 0:
        {
            mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            break;
        }
        case 2:
        {
            mpListener->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
            break;
        }
        case 3:
        {
            mpListener->mCount = static_cast<s32>(static_cast<unsigned int>(value));
            break;
        }
        case 4:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mId = static_cast<s32>(static_cast<unsigned int>(value));
            }
            break;
        }
        case 7:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mExtended = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 8:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mCategory = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 9:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mAlive = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 10:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mDifficulty = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 12:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mIndefinite = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 15:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mBit = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 16:
        {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mCount = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void nCaplink::ContentAchievementListGetReqCtx::JsonParser::number(f64 value) {
}

inline void nCaplink::ContentAchievementListGetReqCtx::JsonParser::setParent(nCaplink::ContentAchievementListGetReqCtx* parent) {
    mpParent = parent;
    mpListener = static_cast<nCaplink::ContentAchievementListGetAns*>(parent->mpListener);
}

