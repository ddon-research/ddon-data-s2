// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserProfileModify.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCharSet.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplink.h"
#include "cCaplinkContext.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::UserProfileModifyReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserProfileModifyReqCtx::MyDTI nCaplink::UserProfileModifyReqCtx::DTI("UserProfileModifyReqCtx", &::nCaplink::HttpRequestContext::DTI, 152ul, 0u, 0u);

MtObject* nCaplink::UserProfileModifyReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserProfileModifyReqCtx;
}

void* nCaplink::UserProfileModifyReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileModifyReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserProfileModifyReqCtx::DTI.mID);
}

nCaplink::UserProfileModifyReqCtx::UserProfileModifyReqCtx(MT_CTSTR nickname, s32 icon_id, MT_CTSTR comment, s32 timeline_skin_id, s32 profile_skin_id, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_search) : nCaplink::HttpRequestContext(5) {
    mNickname = nickname;
    mIconId = icon_id;
    mComment = comment;
    mTimelineSkinId = timeline_skin_id;
    mProfileSkinId = profile_skin_id;
    mTimelinePrivacy = timeline_privacy;
    mProfilePrivacy = profile_privacy;
    mCaptalkPrivacy = captalk_privacy;
    mFindSearch = find_search;
}

void nCaplink::UserProfileModifyReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserProfileModifyAns* pListener = static_cast<nCaplink::UserProfileModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::UserProfileModifyReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::UserProfileModifyAns* pListener = static_cast<nCaplink::UserProfileModifyAns*>(mpListener);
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
        nCaplink::UserProfileModifyAns* pListener = static_cast<nCaplink::UserProfileModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserProfileModifyAns* pListener = static_cast<nCaplink::UserProfileModifyAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserProfileModifyReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        if (mNickname.length() != 0) {
            data += tmp.format("nickname=%s", mNickname.ptr());
            index_num++;
        }
        if (mIconId >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("icon_id=%d", mIconId);
            index_num++;
        }
        if (index_num != 0) {
            data += "&";
        }
        data += tmp.format("comment=%s", mComment.ptr());
        index_num++;
        if (mTimelineSkinId >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("timeline_skin_id=%d", mTimelineSkinId);
            index_num++;
        }
        if (mProfileSkinId >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("profile_skin_id=%d", mProfileSkinId);
            index_num++;
        }
        if (mTimelinePrivacy >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("timeline_privacy=%d", mTimelinePrivacy);
            index_num++;
        }
        if (mProfilePrivacy >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("profile_privacy=%d", mProfilePrivacy);
            index_num++;
        }
        if (mCaptalkPrivacy >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("captalk_privacy=%d", mCaptalkPrivacy);
            index_num++;
        }
        if (mFindSearch >= 0) {
            if (index_num != 0) {
                data += "&";
            }
            data += tmp.format("find_search=%d", mFindSearch);
            index_num++;
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/profile/modify", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserProfileModifyAns* pListener = static_cast<nCaplink::UserProfileModifyAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserProfileModifyReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "code") != 0) {
        int t0 = ::strcmp(chars, "detail_message");
        mbCode = false;
        if (t0 != 0) {
            mbDetailMessage = false;
        } else {
            mbDetailMessage = true;
        }
    } else {
        mbCode = true;
        mbDetailMessage = false;
    }
}

void nCaplink::UserProfileModifyReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbDetailMessage) {
        UserProfileModifyReqCtx* t1 = mpParent;
        char t2[256];
        MtCharset::convertUTF8toSJIS(chars, -1, t2, sizeof(t2));
        t1->mDetailMessage = t2;
    }
}

void nCaplink::UserProfileModifyReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserProfileModifyReqCtx::JsonParser::number(s64 value) {
    if (!mbCode) {
        return;
    }
    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
}

void nCaplink::UserProfileModifyReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserProfileModifyReqCtx::getDTI() const {
    return nCaplink::UserProfileModifyReqCtx::DTI;
}

void nCaplink::UserProfileModifyAns::init() {
    this->::nCaplink::ContextListener::init();
}

