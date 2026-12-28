// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserProfileGet.h"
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
#include "cCaplinkDataDef.h"
#include "cHttpClient.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nCaplink::UserProfileGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserProfileGetReqCtx::MyDTI nCaplink::UserProfileGetReqCtx::DTI("UserProfileGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 200ul, 0u, 0u);

MtObject* nCaplink::UserProfileGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserProfileGetReqCtx;
}

void* nCaplink::UserProfileGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserProfileGetReqCtx::DTI.mID);
}

nCaplink::UserProfileGetReqCtx::UserProfileGetReqCtx(MT_CTSTR unique_id) : nCaplink::HttpRequestContext(4) {
    mTimelineSkinUrl.value = nullptr;
    mProfileSkinUrl.value = nullptr;
    mComment.value = nullptr;
    mIcon_s.value = nullptr;
    mIcon.value = nullptr;
    mNickname.value = nullptr;
    mUniqueId.value = nullptr;
    if (unique_id == "") {
        return;
    }
    if (unique_id != nullptr) {
        size_t t0 = ::strlen(unique_id);
        if (static_cast<unsigned int>(t0) != 0) {
            void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
            mUniqueId.value = static_cast<MtString::STRING*>(t1);
            mUniqueId.value->ref = 1;
            mUniqueId.value->length = static_cast<unsigned int>(t0);
            ::strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
        } else {
            mUniqueId.value = nullptr;
        }
    } else {
        mUniqueId.value = nullptr;
    }
}

void nCaplink::UserProfileGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserProfileGetAns* pListener = static_cast<nCaplink::UserProfileGetAns*>(mpListener);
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
            nCaplink::UserProfileGetAns* pListener = static_cast<nCaplink::UserProfileGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setUserProfile(nCaplink::cUserProfile(mUniqueId.ptr(), mNickname.ptr(), mIcon.ptr(), mIcon_s.ptr(), mComment.ptr(),
                        mTimelineSkinId, mTimelineSkinUrl.ptr(), mProfileSkinId, mProfileSkinUrl.ptr(), mContentTotal,
                        mTimelinePrivacy, mProfilePrivacy, mCaptalkPrivacy, mFindSearch,
                        mFriendsTotal, mTagsTotal, mFriendTagsTotal, mIgnoresTotal));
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
        nCaplink::UserProfileGetAns* pListener = static_cast<nCaplink::UserProfileGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserProfileGetAns* pListener = static_cast<nCaplink::UserProfileGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserProfileGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        data.format("unique_id=%s", mUniqueId.ptr());
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/profile", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserProfileGetAns* pListener = static_cast<nCaplink::UserProfileGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserProfileGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (strcmp(chars, "unique_id") == 0) {
        mbUniqueId = true;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "nickname") == 0) {
        mbUniqueId = false;
        mbNickname = true;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "icon") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = true;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "icon_s") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = true;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "comment") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = true;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "timeline_skin_id") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = true;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "timeline_skin_url") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = true;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "profile_skin_id") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = true;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "profile_skin_url") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = true;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "content_total") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = true;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "timeline_privacy") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = true;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "profile_privacy") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = true;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "captalk_privacy") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = true;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "find_search") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = true;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "friends_total") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = true;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "tags_total") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = true;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "friend_tags_total") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = true;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "ignores_total") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = true;
        mbCode = false;
        mbDetailMessage = false;
    } else if (strcmp(chars, "code") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = true;
        mbDetailMessage = false;
    } else if (strcmp(chars, "detail_message") == 0) {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = true;
    } else {
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
        mbIcon_s = false;
        mbComment = false;
        mbTimelineSkinId = false;
        mbTimelineSkinUrl = false;
        mbProfileSkinId = false;
        mbProfileSkinUrl = false;
        mbContentTotal = false;
        mbTimelinePrivacy = false;
        mbProfilePrivacy = false;
        mbCaptalkPrivacy = false;
        mbFindSearch = false;
        mbFriendTotal = false;
        mbTagsTotal = false;
        mbFriendTagsTotal = false;
        mbIgnoresTotal = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::UserProfileGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbUniqueId) {
        mpParent->setUniqueId(chars);
    } else if (mbNickname) {
        mpParent->setNickname(chars);
    } else if (mbIcon) {
        mpParent->setIcon(chars);
    } else if (mbIcon_s) {
        mpParent->setIcon_s(chars);
    } else if (mbComment) {
        mpParent->setComment(chars);
    } else if (mbTimelineSkinUrl) {
        mpParent->setTimelineSkinUrl(chars);
    } else if (mbProfileSkinUrl) {
        mpParent->setProfileSkinUrl(chars);
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::UserProfileGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserProfileGetReqCtx::JsonParser::number(s64 value) {
    if (mbTimelineSkinId) {
        mpParent->mTimelineSkinId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbProfileSkinId) {
            mpParent->mProfileSkinId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbContentTotal) {
                mpParent->mContentTotal = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbTimelinePrivacy) {
                    mpParent->mTimelinePrivacy = static_cast<s8>(static_cast<unsigned char>(value));
                } else {
                    if (mbProfilePrivacy) {
                        mpParent->mProfilePrivacy = static_cast<s8>(static_cast<unsigned char>(value));
                    } else {
                        if (mbCaptalkPrivacy) {
                            mpParent->mCaptalkPrivacy = static_cast<s8>(static_cast<unsigned char>(value));
                        } else {
                            if (mbFindSearch) {
                                mpParent->mFindSearch = static_cast<s8>(static_cast<unsigned char>(value));
                            } else {
                                if (mbFriendTotal) {
                                    mpParent->mFriendsTotal = static_cast<s32>(static_cast<unsigned int>(value));
                                } else {
                                    if (mbTagsTotal) {
                                        mpParent->mTagsTotal = static_cast<s32>(static_cast<unsigned int>(value));
                                    } else {
                                        if (mbFriendTagsTotal) {
                                            mpParent->mFriendTagsTotal = static_cast<s32>(static_cast<unsigned int>(value));
                                        } else {
                                            if (mbIgnoresTotal) {
                                                mpParent->mIgnoresTotal = static_cast<s32>(static_cast<unsigned int>(value));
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
    }
}

void nCaplink::UserProfileGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserProfileGetReqCtx::getDTI() const {
    return nCaplink::UserProfileGetReqCtx::DTI;
}

void nCaplink::UserProfileGetAns::init() {
    ::memset(static_cast<void*>(&mUserProfile), 0, 1704ul);
    this->::nCaplink::ContextListener::init();
}

