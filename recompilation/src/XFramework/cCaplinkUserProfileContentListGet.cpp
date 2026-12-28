// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkUserProfileContentListGet.h"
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

inline nCaplink::UserProfileContentListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::UserProfileContentListGetReqCtx::MyDTI nCaplink::UserProfileContentListGetReqCtx::DTI("UserProfileContentListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 160ul, 0u, 0u);

MtObject* nCaplink::UserProfileContentListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::UserProfileContentListGetReqCtx;
}

void* nCaplink::UserProfileContentListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::UserProfileContentListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::UserProfileContentListGetReqCtx::DTI.mID);
}

nCaplink::UserProfileContentListGetReqCtx::UserProfileContentListGetReqCtx(MT_CTSTR unique_id, s32 offset, s32 count) : nCaplink::HttpRequestContext(7) {
    mUniqueId.value = nullptr;
    if (unique_id != "") {
        if (unique_id != nullptr) {
            size_t t0 = ::strlen(unique_id);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mUniqueId.value = static_cast<MtString::STRING*>(t1);
                mUniqueId.value->ref = 1;
                mUniqueId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                mOffset = offset;
                mCount = count;
                mUserContentTagInfoTbl.mAutoDelete = true;
            } else {
                mUniqueId.value = nullptr;
                mOffset = offset;
                mCount = count;
                mUserContentTagInfoTbl.mAutoDelete = true;
            }
        } else {
            mUniqueId.value = nullptr;
            mOffset = offset;
            mCount = count;
            mUserContentTagInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mUserContentTagInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::UserProfileContentListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::UserProfileContentListGetAns* pListener = static_cast<nCaplink::UserProfileContentListGetAns*>(mpListener);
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
            nCaplink::UserProfileContentListGetAns* pListener = static_cast<nCaplink::UserProfileContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setTotal(mTotal);
                    pListener->setUserContentTagInfoTbl(mUserContentTagInfoTbl);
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
        nCaplink::UserProfileContentListGetAns* pListener = static_cast<nCaplink::UserProfileContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::UserProfileContentListGetAns* pListener = static_cast<nCaplink::UserProfileContentListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::UserProfileContentListGetReqCtx::request() {
    u32 index_num = 0;
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        if (mUniqueId.length() != 0) {
            data += tmp.format("unique_id=%s", mUniqueId.ptr());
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
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/profile/content/list", data), cHttpClient::METHOD_GET, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::UserProfileContentListGetAns* pListener = static_cast<nCaplink::UserProfileContentListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        cUserContentInfo* info = new (16u) cUserContentInfo(mContentId, mCharacterName, mOnline, mComment, mOnlinePrivacy, mVislble);
        if (info != nullptr) {
            mpParent->mUserContentTagInfoTbl.add(info);
        }
    }
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "content_id") != 0) {
            if (::strcmp(chars, "character_name") != 0) {
                if (::strcmp(chars, "online") != 0) {
                    if (::strcmp(chars, "comment") != 0) {
                        if (::strcmp(chars, "online_privacy") != 0) {
                            if (::strcmp(chars, "visible") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbTotal = false;
                                    mbContentId = false;
                                    mbCharacterName = false;
                                    mbOnline = false;
                                    mbComment = false;
                                    mbOnlinePrivacy = false;
                                    mbVisible = false;
                                    mbCode = false;
                                    if (t0 == 0) {
                                        mbDetailMessage = true;
                                    } else {
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbVisible = false;
                                    mbComment = false;
                                    mbOnlinePrivacy = false;
                                    mbTotal = false;
                                    mbContentId = false;
                                    mbCharacterName = false;
                                    mbOnline = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbComment = false;
                                mbOnlinePrivacy = false;
                                mbTotal = false;
                                mbContentId = false;
                                mbCharacterName = false;
                                mbOnline = false;
                                mbVisible = true;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbComment = false;
                            mbTotal = false;
                            mbContentId = false;
                            mbCharacterName = false;
                            mbOnline = false;
                            mbOnlinePrivacy = true;
                            mbVisible = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbTotal = false;
                        mbContentId = false;
                        mbCharacterName = false;
                        mbOnline = false;
                        mbComment = true;
                        mbOnlinePrivacy = false;
                        mbVisible = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbTotal = false;
                    mbContentId = false;
                    mbCharacterName = false;
                    mbOnline = true;
                    mbDetailMessage = false;
                    mbComment = false;
                    mbOnlinePrivacy = false;
                    mbVisible = false;
                    mbCode = false;
                }
            } else {
                mbTotal = false;
                mbContentId = false;
                mbCharacterName = true;
                mbCode = false;
                mbDetailMessage = false;
                mbOnline = false;
                mbComment = false;
                mbOnlinePrivacy = false;
                mbVisible = false;
            }
        } else {
            mbTotal = false;
            mbContentId = true;
            mbDetailMessage = false;
            mbVisible = false;
            mbCode = false;
            mbCharacterName = false;
            mbOnline = false;
            mbComment = false;
            mbOnlinePrivacy = false;
        }
    } else {
        mbTotal = true;
        mbContentId = false;
        mbCharacterName = false;
        mbOnline = false;
        mbComment = false;
        mbOnlinePrivacy = false;
        mbVisible = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbContentId) {
        mContentId = chars;
    } else if (mbCharacterName) {
        mCharacterName = chars;
    } else if (mbComment) {
        mComment = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbOnline) {
            mOnline = static_cast<s8>(static_cast<unsigned char>(value));
        } else {
            if (mbOnlinePrivacy) {
                mOnlinePrivacy = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbVisible) {
                    mVislble = static_cast<s8>(static_cast<unsigned char>(value));
                } else {
                    if (mbCode) {
                        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                    }
                }
            }
        }
    }
}

void nCaplink::UserProfileContentListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::UserProfileContentListGetReqCtx::getDTI() const {
    return nCaplink::UserProfileContentListGetReqCtx::DTI;
}

