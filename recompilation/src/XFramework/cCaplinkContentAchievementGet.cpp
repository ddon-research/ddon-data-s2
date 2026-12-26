// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkContentAchievementGet.h"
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

const MtDTI& nCaplink::ContentAchievementGetReqCtx::getDTI() const {
    return nCaplink::ContentAchievementGetReqCtx::DTI;
}

void* nCaplink::ContentAchievementGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ContentAchievementGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ContentAchievementGetReqCtx::DTI.mID);
}

nCaplink::ContentAchievementGetReqCtx::ContentAchievementGetReqCtx(MT_CTSTR content_id) : nCaplink::HttpRequestContext(38) {
    mContentId.value = nullptr;
    if (content_id == "") {
        return;
    }
    if (content_id != nullptr) {
        size_t t0 = ::strlen(content_id);
        if (static_cast<unsigned int>(t0) != 0) {
            void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
            mContentId.value = static_cast<MtString::STRING*>(t1);
            mContentId.value->ref = 1;
            mContentId.value->length = static_cast<unsigned int>(t0);
            ::strcpy(reinterpret_cast<char*>(mContentId.value->str), content_id);
        } else {
            mContentId.value = nullptr;
        }
    } else {
        mContentId.value = nullptr;
    }
}

void nCaplink::ContentAchievementGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ContentAchievementGetAns* pListener = static_cast<nCaplink::ContentAchievementGetAns*>(mpListener);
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
            nCaplink::ContentAchievementGetAns* pListener = static_cast<nCaplink::ContentAchievementGetAns*>(mpListener);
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
        nCaplink::ContentAchievementGetAns* pListener = static_cast<nCaplink::ContentAchievementGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ContentAchievementGetAns* pListener = static_cast<nCaplink::ContentAchievementGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ContentAchievementGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("content_id=%s", mContentId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/content/achievement", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ContentAchievementGetAns* pListener = static_cast<nCaplink::ContentAchievementGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ContentAchievementGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ContentAchievementGetReqCtx::MyDTI nCaplink::ContentAchievementGetReqCtx::DTI("ContentAchievementGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 112ul, 0u, 0u);

MtObject* nCaplink::ContentAchievementGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ContentAchievementGetReqCtx;
}

nCaplink::ContentAchievementGetReqCtx::JsonParser::~JsonParser() {
    if (mpAddInfo == nullptr) {
        return;
    }
    delete mpAddInfo;
    mpAddInfo = nullptr;
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::beginObject() {
    if (mbArray) {
        if (mpAddInfo != nullptr) {
            delete mpAddInfo;
            mpAddInfo = nullptr;
        }
        mpAddInfo = new (16u) cAchievementExtendedInfo;
    }
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::endObject() {
    nCaplink::cAchievementExtendedInfo* t0 = mpAddInfo;
    if (t0 == nullptr) {
        return;
    }
    nCaplink::ContentAchievementGetAns* t1 = mpListener;
    u32 t2 = t1->mExtended.mLength;
    u32 t3 = t1->mExtended.mBufsiz;
    if (t2 < t3) {
        t1->mExtended.mLength = t2 + 1u;
        t1->mExtended.mpArray[t2] = static_cast<MtObject*>(t0);
        mpAddInfo = nullptr;
    } else {
        void* t4 = ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
        ::memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
        ::memcpy(t4, static_cast<const void*>(t1->mExtended.mpArray), static_cast<size_t>(t1->mExtended.mLength) * 8);
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(t1->mExtended.mpArray));
        t1->mExtended.mpArray = static_cast<MtObject* *>(t4);
        t1->mExtended.mBufsiz = t3 + 32u;
        u32 t5 = t1->mExtended.mLength;
        t1->mExtended.mLength = t5 + 1u;
        t1->mExtended.mpArray[t5] = static_cast<MtObject*>(t0);
        mpAddInfo = nullptr;
    }
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    mbCount = false;
    mbCode = false;
    mbDetailMessage = false;
    mbAchievement = false;
    mbId = false;
    if (::strcmp(chars, "code") != 0) {
        if (::strcmp(chars, "detail_message") != 0) {
            if (::strcmp(chars, "achievement") != 0) {
                if (::strcmp(chars, "achievement_id") != 0) {
                    if (::strcmp(chars, "achievement_count") == 0) {
                        mbCount = true;
                    }
                } else {
                    mbId = true;
                }
            } else {
                mbAchievement = true;
            }
        } else {
            mbDetailMessage = true;
        }
    } else {
        mbCode = true;
    }
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        auto* t1 = mpParent;
        char t2[256];
        ::MtCharset::convertUTF8toSJIS(chars, -1, t2, sizeof(t2));
        t1->mDetailMessage = t2;
    } else if (mbAchievement) {
        ::memcpy(mpListener->mAchievement, chars, sizeof(mpListener->mAchievement));
    }
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::number(s64 value) {
    if (mbCode) {
        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbId) {
            if (mpAddInfo != nullptr) {
                mpAddInfo->mId = static_cast<signed char>(value);
            }
        } else {
            if (mbCount) {
                if (mpAddInfo != nullptr) {
                    mpAddInfo->mCount = static_cast<signed char>(value);
                }
            }
        }
    }
}

void nCaplink::ContentAchievementGetReqCtx::JsonParser::number(f64 value) {
}

inline void nCaplink::ContentAchievementGetReqCtx::JsonParser::setParent(nCaplink::ContentAchievementGetReqCtx* parent) {
    mpParent = parent;
    mpListener = static_cast<nCaplink::ContentAchievementGetAns*>(parent->mpListener);
}

