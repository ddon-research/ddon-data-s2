// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatGroupMemberListGet.h"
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

inline nCaplink::ChatGroupMemberListGetReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatGroupMemberListGetReqCtx::MyDTI nCaplink::ChatGroupMemberListGetReqCtx::DTI("ChatGroupMemberListGetReqCtx", &::nCaplink::HttpRequestContext::DTI, 200ul, 0u, 0u);

MtObject* nCaplink::ChatGroupMemberListGetReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatGroupMemberListGetReqCtx;
}

void* nCaplink::ChatGroupMemberListGetReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatGroupMemberListGetReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatGroupMemberListGetReqCtx::DTI.mID);
}

nCaplink::ChatGroupMemberListGetReqCtx::ChatGroupMemberListGetReqCtx(MT_CTSTR group_id, s32 offset, s32 count) : nCaplink::HttpRequestContext(49) {
    mUniqueId.value = nullptr;
    mGroupName.value = nullptr;
    mOwnerIcon.value = nullptr;
    mOwnerNickname.value = nullptr;
    mOwnerUniqueId.value = nullptr;
    if (group_id != "") {
        if (group_id != nullptr) {
            size_t t0 = ::strlen(group_id);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (::MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mUniqueId.value = static_cast<MtString::STRING*>(t1);
                mUniqueId.value->ref = 1;
                mUniqueId.value->length = static_cast<unsigned int>(t0);
                ::strcpy(reinterpret_cast<char*>(mUniqueId.value->str), group_id);
                mOffset = offset;
                mCount = count;
                mUserInfoTbl.mAutoDelete = true;
            } else {
                mUniqueId.value = nullptr;
                mOffset = offset;
                mCount = count;
                mUserInfoTbl.mAutoDelete = true;
            }
        } else {
            mUniqueId.value = nullptr;
            mOffset = offset;
            mCount = count;
            mUserInfoTbl.mAutoDelete = true;
        }
    } else {
        mOffset = offset;
        mCount = count;
        mUserInfoTbl.mAutoDelete = true;
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatGroupMemberListGetAns* pListener = static_cast<nCaplink::ChatGroupMemberListGetAns*>(mpListener);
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
            nCaplink::ChatGroupMemberListGetAns* pListener = static_cast<nCaplink::ChatGroupMemberListGetAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setTotal(mTotal);
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setGroupInfo(mGroupName.ptr(), mGroupSkinId, mOwnerUniqueId.ptr(), mOwnerNickname.ptr(), mOwnerIcon.ptr());
                    pListener->setUserInfoTbl(&mUserInfoTbl);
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
        nCaplink::ChatGroupMemberListGetAns* pListener = static_cast<nCaplink::ChatGroupMemberListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatGroupMemberListGetAns* pListener = static_cast<nCaplink::ChatGroupMemberListGetAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatGroupMemberListGetAns::setGroupInfo(MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR owner_unique_id, MT_CTSTR owner_nickname, MT_CTSTR owner_icon) {
    mGroupName = group_name;
    mGroupSkinId = group_skin_id;
    mOwnerUniqueId = owner_unique_id;
    mOwnerNickname = owner_nickname;
    mOwnerIcon = owner_icon;
}

void nCaplink::ChatGroupMemberListGetReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data, tmp;
        data.format("group_id=%s", mUniqueId.ptr());
        if (mOffset >= 0) {
            data += tmp.format("&offset=%d", mOffset);
        }
        if (mCount >= 0) {
            data += tmp.format("&count=%d", mCount);
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/group/member/list", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatGroupMemberListGetAns* pListener = static_cast<nCaplink::ChatGroupMemberListGetAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::beginObject() {
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::endObject() {
    if (mbArray) {
        mpParent->mUserInfoTbl.add(new (16u) nCaplink::cUserBaseInfo(mUniqueId, mNickname, mIcon, ""));
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "total") != 0) {
        if (::strcmp(chars, "group_name") != 0) {
            if (::strcmp(chars, "group_skin_id") != 0) {
                if (::strcmp(chars, "owner_unique_id") != 0) {
                    if (::strcmp(chars, "owner_nickname") != 0) {
                        if (::strcmp(chars, "owner_icon") != 0) {
                            if (::strcmp(chars, "unique_id") != 0) {
                                if (::strcmp(chars, "nickname") != 0) {
                                    if (::strcmp(chars, "icon") != 0) {
                                        if (::strcmp(chars, "code") != 0) {
                                            int t0 = ::strcmp(chars, "detail_message");
                                            mbIcon = false;
                                            mbCode = false;
                                            mbTotal = false;
                                            mbGroupName = false;
                                            mbGroupSkinId = false;
                                            mbOwnerUniqueId = false;
                                            mbOwnerNickname = false;
                                            mbOwnerIcon = false;
                                            mbUniqueId = false;
                                            mbNickname = false;
                                            if (t0 == 0) {
                                                mbDetailMessage = true;
                                            } else {
                                                mbDetailMessage = false;
                                            }
                                        } else {
                                            mbIcon = false;
                                            mbTotal = false;
                                            mbGroupName = false;
                                            mbGroupSkinId = false;
                                            mbOwnerUniqueId = false;
                                            mbOwnerNickname = false;
                                            mbOwnerIcon = false;
                                            mbUniqueId = false;
                                            mbNickname = false;
                                            mbCode = true;
                                            mbDetailMessage = false;
                                        }
                                    } else {
                                        mbTotal = false;
                                        mbGroupName = false;
                                        mbGroupSkinId = false;
                                        mbOwnerUniqueId = false;
                                        mbOwnerNickname = false;
                                        mbOwnerIcon = false;
                                        mbUniqueId = false;
                                        mbNickname = false;
                                        mbIcon = true;
                                        mbCode = false;
                                        mbDetailMessage = false;
                                    }
                                } else {
                                    mbUniqueId = false;
                                    mbOwnerNickname = false;
                                    mbOwnerIcon = false;
                                    mbTotal = false;
                                    mbGroupName = false;
                                    mbGroupSkinId = false;
                                    mbOwnerUniqueId = false;
                                    mbNickname = true;
                                    mbIcon = false;
                                    mbCode = false;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbOwnerNickname = false;
                                mbOwnerIcon = false;
                                mbTotal = false;
                                mbGroupName = false;
                                mbGroupSkinId = false;
                                mbOwnerUniqueId = false;
                                mbUniqueId = true;
                                mbNickname = false;
                                mbIcon = false;
                                mbCode = false;
                                mbDetailMessage = false;
                            }
                        } else {
                            mbOwnerNickname = false;
                            mbTotal = false;
                            mbGroupName = false;
                            mbGroupSkinId = false;
                            mbOwnerUniqueId = false;
                            mbOwnerIcon = true;
                            mbDetailMessage = false;
                            mbUniqueId = false;
                            mbNickname = false;
                            mbIcon = false;
                            mbCode = false;
                        }
                    } else {
                        mbTotal = false;
                        mbGroupName = false;
                        mbGroupSkinId = false;
                        mbOwnerUniqueId = false;
                        mbOwnerNickname = true;
                        mbCode = false;
                        mbDetailMessage = false;
                        mbOwnerIcon = false;
                        mbUniqueId = false;
                        mbNickname = false;
                        mbIcon = false;
                    }
                } else {
                    mbTotal = false;
                    mbGroupName = false;
                    mbGroupSkinId = false;
                    mbOwnerUniqueId = true;
                    mbDetailMessage = false;
                    mbIcon = false;
                    mbCode = false;
                    mbOwnerNickname = false;
                    mbOwnerIcon = false;
                    mbUniqueId = false;
                    mbNickname = false;
                }
            } else {
                mbTotal = false;
                mbGroupName = false;
                mbGroupSkinId = true;
                mbOwnerUniqueId = false;
                mbOwnerNickname = false;
                mbOwnerIcon = false;
                mbUniqueId = false;
                mbNickname = false;
                mbIcon = false;
                mbCode = false;
                mbDetailMessage = false;
            }
        } else {
            mbTotal = false;
            mbGroupName = true;
            mbDetailMessage = false;
            mbGroupSkinId = false;
            mbOwnerUniqueId = false;
            mbOwnerNickname = false;
            mbOwnerIcon = false;
            mbUniqueId = false;
            mbNickname = false;
            mbIcon = false;
            mbCode = false;
        }
    } else {
        mbTotal = true;
        mbCode = false;
        mbDetailMessage = false;
        mbGroupName = false;
        mbGroupSkinId = false;
        mbOwnerUniqueId = false;
        mbOwnerNickname = false;
        mbOwnerIcon = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbGroupName) {
        mpParent->setGroupName(chars);
    } else if (mbOwnerUniqueId) {
        mpParent->setOwnerUniqueId(chars);
    } else if (mbOwnerNickname) {
        mpParent->setOwnerNickname(chars);
    } else if (mbOwnerIcon) {
        mpParent->setOwnerIcon(chars);
    } else if (mbUniqueId) {
        mUniqueId = chars;
    } else if (mbNickname) {
        mNickname = chars;
    } else if (mbIcon) {
        mIcon = chars;
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::number(s64 value) {
    if (mbTotal) {
        mpParent->mTotal = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbGroupSkinId) {
            mpParent->mGroupSkinId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbCode) {
                mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
            }
        }
    }
}

void nCaplink::ChatGroupMemberListGetReqCtx::JsonParser::number(f64 value) {
}

const MtDTI& nCaplink::ChatGroupMemberListGetReqCtx::getDTI() const {
    return nCaplink::ChatGroupMemberListGetReqCtx::DTI;
}

void nCaplink::ChatGroupMemberListGetAns::init() {
    nCaplink::ContextListener::init();
    mGroupName = "";
    mGroupSkinId = 0;
    mOwnerUniqueId = "";
    mOwnerNickname = "";
    mOwnerIcon = "";
    mUserInfoTbl.setAutoDelete(true);
    mUserInfoTbl.deleteAll(true);
}

