// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cCaplinkContentAchievementRelationGet.h"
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

const MtDTI& nCaplink::ContentAchievementRelationGetReqCtx::getDTI() const {
    return nCaplink::ContentAchievementRelationGetReqCtx::DTI;
}

void* nCaplink::ContentAchievementRelationGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentAchievementRelationGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentAchievementRelationGetReqCtx::DTI.mID);
}

nCaplink::ContentAchievementRelationGetReqCtx::ContentAchievementRelationGetReqCtx(MT_CTSTR filtering_content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) : nCaplink::HttpRequestContext(40) {
    mFilteringContentId.value = nullptr;
    if (filtering_content_id != "") {
        if (filtering_content_id != nullptr) {
            size_t t0 = ::strlen(filtering_content_id);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mFilteringContentId.value = static_cast<MtString::STRING*>(t1);
                mFilteringContentId.value->ref = 1;
                mFilteringContentId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mFilteringContentId.value->str), filtering_content_id);
                mCategory = category;
                mAlive = alive;
                mOrderby = orderby;
                mOffset = offset;
                mCount = count;
            } else {
                mFilteringContentId.value = nullptr;
                mCategory = category;
                mAlive = alive;
                mOrderby = orderby;
                mOffset = offset;
                mCount = count;
            }
        } else {
            mFilteringContentId.value = nullptr;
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

void nCaplink::ContentAchievementRelationGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentAchievementRelationGetAns* pListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(mpListener);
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
            nCaplink::ContentAchievementRelationGetAns* pListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(mpListener);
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
        nCaplink::ContentAchievementRelationGetAns* pListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentAchievementRelationGetAns* pListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtStringEx<256> data;
        MtStringEx<64> temp;
        if (mFilteringContentId.length() != 0) {
            data += temp.format("filtering_content_id=%s&", mFilteringContentId.ptr());
        }
        data += temp.format("category=%d", mCategory);
        if (mAlive != -1) {
            data += temp.format("&alive=%d", mAlive);
        }
        data += temp.format("&orderby=%d", mOrderby);
        data += temp.format("&offset=%d", mOffset);
        data += temp.format("&count=%d", mCount);
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/achievement/relation", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentAchievementRelationGetAns* pListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ContentAchievementRelationGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentAchievementRelationGetReqCtx::MyDTI nCaplink::ContentAchievementRelationGetReqCtx::DTI("ContentAchievementRelationGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 136ul, 0u, 0u);

MtObject* nCaplink::ContentAchievementRelationGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentAchievementRelationGetReqCtx;
}

nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::~JsonParser() {
    if (mpRelationInfo != nullptr) {
        delete mpRelationInfo;
        mpRelationInfo = nullptr;
    }
    if (mpRewardInfo == nullptr) {
        return;
    }
    delete mpRewardInfo;
    mpRewardInfo = nullptr;
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::beginArray() {
    if (mbRelationArray) {
        mbRewardArray = true;
    } else {
        mbRelationArray = true;
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::endArray() {
    if (mbRewardArray) {
        mbRewardArray = false;
    } else {
        mbRelationArray = false;
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::beginObject() {
    if (mbRewardArray) {
        if (mpRewardInfo != nullptr) {
            delete mpRewardInfo;
            mpRewardInfo = nullptr;
        }
        mpRewardInfo = new (16u) nCaplink::cAchievementRewardInfo();
    } else if (mbRelationArray) {
        if (mpRelationInfo != nullptr) {
            delete mpRelationInfo;
            mpRelationInfo = nullptr;
        }
        mpRelationInfo = new (16u) nCaplink::cAchievementRelationInfo();
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::endObject() {
    nCaplink::cAchievementRelationInfo* t0 = mpRelationInfo;
    if (t0 == nullptr) {
        return;
    }
    nCaplink::cAchievementRewardInfo* t1 = mpRewardInfo;
    if (t1 != nullptr) {
        u32 t2 = t0->mRewardData.mLength;
        u32 t3 = t0->mRewardData.mBufsiz;
        if (t2 < t3) {
            t0->mRewardData.mLength = t2 + 1u;
            t0->mRewardData.mpArray[t2] = static_cast<MtObject*>(t1);
            mpRewardInfo = nullptr;
        } else {
            void* t7 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            ::memset(t7, 0, static_cast<size_t>(t3 + 32u) * 8);
            ::memcpy(t7, static_cast<const void*>(t0->mRewardData.mpArray), static_cast<size_t>(t0->mRewardData.mLength) * 8);
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(t0->mRewardData.mpArray));
            t0->mRewardData.mpArray = static_cast<MtObject* *>(t7);
            t0->mRewardData.mBufsiz = t3 + 32u;
            u32 t8 = t0->mRewardData.mLength;
            t0->mRewardData.mLength = t8 + 1u;
            t0->mRewardData.mpArray[t8] = static_cast<MtObject*>(t1);
            mpRewardInfo = nullptr;
        }
    } else {
        nCaplink::ContentAchievementRelationGetAns* t4 = mpListener;
        u32 t5 = t4->mAchievementList.mLength;
        u32 t6 = t4->mAchievementList.mBufsiz;
        if (t5 < t6) {
            t4->mAchievementList.mLength = t5 + 1u;
            t4->mAchievementList.mpArray[t5] = static_cast<MtObject*>(t0);
            mpRelationInfo = nullptr;
        } else {
            void* t9 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t6 + 32u) * 8, 16u);
            ::memset(t9, 0, static_cast<size_t>(t6 + 32u) * 8);
            ::memcpy(t9, static_cast<const void*>(t4->mAchievementList.mpArray), static_cast<size_t>(t4->mAchievementList.mLength) * 8);
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(t4->mAchievementList.mpArray));
            t4->mAchievementList.mpArray = static_cast<MtObject* *>(t9);
            t4->mAchievementList.mBufsiz = t6 + 32u;
            u32 t10 = t4->mAchievementList.mLength;
            t4->mAchievementList.mLength = t10 + 1u;
            t4->mAchievementList.mpArray[t10] = static_cast<MtObject*>(t0);
            mpRelationInfo = nullptr;
        }
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    MT_CTSTR name_list[26] = {
        "code",
        "detail_message",
        "total",
        "count",
        "content_id",
        "content_fullname",
        "achievement_id",
        "achievement_detail",
        "achievement_text",
        "extended",
        "extended_count",
        "category",
        "alive",
        "difficulty",
        "icon_url",
        "indefinite_flag",
        "start_at",
        "end_at",
        "reward_name",
        "reward_detail",
        "reward_count",
        "bit",
        "achievement_count",
        "type",
        "id",
        "amount",
    };
    mFieldName = 26;
    for (u32 i = 0; i < 26; i++) {
        if (strcmp(chars, name_list[i]) == 0) {
            mFieldName = i;
            break;
        }
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    switch (mFieldName) {
    case 1: {
        mpParent->setDetailMessage(chars);
        break;
    }
    case 4: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mContentId, sizeof(mpRelationInfo->mContentId), "%s", chars);
        }
        break;
    }
    case 5: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mContentFullName, sizeof(mpRelationInfo->mContentFullName), "%s", chars);
        }
        break;
    }
    case 7: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mAchievementDetail, sizeof(mpRelationInfo->mAchievementDetail), "%s", chars);
        }
        break;
    }
    case 8: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mAchievementText, sizeof(mpRelationInfo->mAchievementText), "%s", chars);
        }
        break;
    }
    case 14: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mIconUrl, sizeof(mpRelationInfo->mIconUrl), "%s", chars);
        }
        break;
    }
    case 16: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mStartAt, sizeof(mpRelationInfo->mStartAt), "%s", chars);
        }
        break;
    }
    case 17: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mEndAt, sizeof(mpRelationInfo->mEndAt), "%s", chars);
        }
        break;
    }
    case 18: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mRewardName, sizeof(mpRelationInfo->mRewardName), "%s", chars);
        }
        break;
    }
    case 19: {
        if (mpRelationInfo != nullptr) {
            snprintf(mpRelationInfo->mRewardDetail, sizeof(mpRelationInfo->mRewardDetail), "%s", chars);
        }
        break;
    }
    case 23: {
        if (mpRewardInfo != nullptr) {
            snprintf(mpRewardInfo->mType, sizeof(mpRewardInfo->mType), "%s", chars);
        }
        break;
    }
    case 24: {
        if (mpRewardInfo != nullptr) {
            snprintf(mpRewardInfo->mId, sizeof(mpRewardInfo->mId), "%s", chars);
        }
        break;
    }
    default:
        break;
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::number(s64 value) {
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
        case 6:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mAchievementId = static_cast<s32>(static_cast<unsigned int>(value));
            }
            break;
        }
        case 9:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mExtended = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 10:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mExtendedCount = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 11:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mCategory = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 12:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mAlive = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 13:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mDifficulty = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 15:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mIndefinite = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 20:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mRewardCount = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 21:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mBit = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 22:
        {
            if (mpRelationInfo != nullptr) {
                mpRelationInfo->mAchievementCount = static_cast<s8>(static_cast<unsigned char>(value));
            }
            break;
        }
        case 25:
        {
            if (mpRewardInfo != nullptr) {
                mpRewardInfo->mAmount = static_cast<s32>(static_cast<unsigned int>(value));
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::number(f64 value) {
}

inline void nCaplink::ContentAchievementRelationGetReqCtx::JsonParser::setParent(nCaplink::ContentAchievementRelationGetReqCtx* parent) {
    mpParent = parent;
    mpListener = static_cast<nCaplink::ContentAchievementRelationGetAns*>(parent->mpListener);
}

template MtTypedArray<nCaplink::cAchievementRewardInfo>::~MtTypedArray();

