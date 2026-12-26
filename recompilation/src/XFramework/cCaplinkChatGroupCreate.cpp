// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplinkChatGroupCreate.h"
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

void nCaplink::ChatGroupCreateAns::init() {
    ContextListener::init();
    mGroupId = "";
    mGroupName = "";
    mOwnerUniqueId = "";
    mLastChatId = 0;
    mMemberTotal = 0;
    mMemberLimit = 0;
    mUpdatedAt = "";
}

void nCaplink::ChatGroupCreateAns::setChatGroupInfo(MT_CTSTR id, MT_CTSTR name, MT_CTSTR owner_unique_id, s32 last_chat_id, s32 member_total, s32 member_limmit, MT_CTSTR update_at) {
    mGroupId = id;
    mGroupName = name;
    mOwnerUniqueId = owner_unique_id;
    mLastChatId = last_chat_id;
    mMemberTotal = member_total;
    mMemberLimit = member_limmit;
    mUpdatedAt = update_at;
}

const MtDTI& nCaplink::ChatGroupCreateReqCtx::getDTI() const {
    return nCaplink::ChatGroupCreateReqCtx::DTI;
}

void* nCaplink::ChatGroupCreateReqCtx::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::ChatGroupCreateReqCtx::DTI)->memAlloc(sz, align, ::nCaplink::ChatGroupCreateReqCtx::DTI.mID);
}

nCaplink::ChatGroupCreateReqCtx::ChatGroupCreateReqCtx(MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR group_message, const MtArray* user_info_list) : nCaplink::HttpRequestContext(45) {
    mGroupName = group_name;
    mGroupMessage = group_message;
    mGroupSkinId = group_skin_id;
    mUserInfoTbl.setAutoDelete(true);
    for (u32 index = 0; index < user_info_list->length(); index++) {
        nCaplink::cUserBaseInfo* info = new (16u) nCaplink::cUserBaseInfo(*static_cast<nCaplink::cUserBaseInfo*>(user_info_list->at(index)));
        if (info != nullptr) {
            mUserInfoTbl.add(info);
        }
    }
}

void nCaplink::ChatGroupCreateReqCtx::update() {
    nCaplink::HttpRequestContext::update();
    switch (mHttpClientListener.getStatus()) {
    case HttpClientListener::STATUS_FIN: {
        MtString str;
        s32 ret = nCaplink::Object::decryptString(str, mHttpClientListener.getRecieveStr(), nCaplink::Object::getCommonKey());
        if (ret != 0) {
            nCaplink::ChatGroupCreateAns* pListener = static_cast<nCaplink::ChatGroupCreateAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(3, ret, "decryptString unknown error.");
            }
        } else {
            MtMemoryStream stream(const_cast<char*>(str.ptr()), str.length(), 1);
            MtJsonReader json_reader(stream);
            nCaplink::ChatGroupCreateReqCtx::JsonParser parser;
            parser.setParent(this);
            json_reader.parse(parser);
            nCaplink::ChatGroupCreateAns* pListener = static_cast<nCaplink::ChatGroupCreateAns*>(mpListener);
            if (pListener != nullptr) {
                if (mCode == 20000) {
                    pListener->setStatus(nCaplink::ContextListener::STATUS_FINISH);
                    pListener->setChatGroupInfo(mGroupId.ptr(), mGroupName.ptr(), mOwnerUniqueId.ptr(), mLastChatId, mMemberTotal, mMemberLimit, mUpdatedAt.ptr());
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
        nCaplink::ChatGroupCreateAns* pListener = static_cast<nCaplink::ChatGroupCreateAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(0, mHttpClientListener.getError(), "cHttpClient Error.");
        }
        mIsInProgress = false;
        break;
    }
    case HttpClientListener::STATUS_MAINTENANCE: {
        nCaplink::ChatGroupCreateAns* pListener = static_cast<nCaplink::ChatGroupCreateAns*>(mpListener);
        if (pListener != nullptr) {
            pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            pListener->setError(2, 9000, "Caplink Maintenance.");
        }
        mIsInProgress = false;
        break;
    }
    }
}

void nCaplink::ChatGroupCreateReqCtx::request() {
    mResultCode = 0;
    if (mpHttpClient != nullptr) {
        MtString data;
        MtString tmp;
        data += tmp.format("group_name=%s", mGroupName.ptr());
        if (mGroupSkinId >= 0) {
            data += tmp.format("&group_skin_id=%d", mGroupSkinId);
        }
        if (mGroupMessage.length() != 0) {
            data += tmp.format("&message=%s", mGroupMessage.ptr());
        }
        data += tmp.format("&count=%d", mUserInfoTbl.length());
        MtString user;
        for (u32 index = 0; index < mUserInfoTbl.length(); index++) {
            user.format("&id%d=%s", index, static_cast<nCaplink::cUserBaseInfo*>(mUserInfoTbl[index])->getUniqueId());
            data += user;
        }
        s32 ret = mpHttpClient->sendRequest(&mHttpClientListener, nCaplink::Object::sCaplinkUrl, makeRequestBody("/chat/group/new", data), 0, nullptr, nullptr, 0);
        if (ret != 0) {
            nCaplink::ChatGroupCreateAns* pListener = static_cast<nCaplink::ChatGroupCreateAns*>(mpListener);
            if (pListener != nullptr) {
                pListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
                pListener->setError(0, ret, "http send error.");
            }
            mIsInProgress = false;
        }
    }
}

inline nCaplink::ChatGroupCreateReqCtx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::ChatGroupCreateReqCtx::MyDTI nCaplink::ChatGroupCreateReqCtx::DTI("ChatGroupCreateReqCtx", &::nCaplink::HttpRequestContext::DTI, 216ul, 0u, 0u);

MtObject* nCaplink::ChatGroupCreateReqCtx::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::ChatGroupCreateReqCtx;
}

void nCaplink::ChatGroupCreateReqCtx::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    if (::strcmp(chars, "group_id") != 0) {
        if (::strcmp(chars, "group_name") != 0) {
            if (::strcmp(chars, "owner_unique_id") != 0) {
                if (::strcmp(chars, "last_chat_id") != 0) {
                    if (::strcmp(chars, "member_total") != 0) {
                        if (::strcmp(chars, "member_limit") != 0) {
                            if (::strcmp(chars, "updated_at") != 0) {
                                if (::strcmp(chars, "code") != 0) {
                                    int t0 = ::strcmp(chars, "detail_message");
                                    mbGroupId = false;
                                    mbGroupName = false;
                                    mbOwnerUniqueId = false;
                                    mbLastChatId = false;
                                    mbMemberTotal = false;
                                    mbMemberLimit = false;
                                    mbUpdatedAt = false;
                                    mbCode = false;
                                    if (t0 != 0) {
                                        mbDetailMessage = false;
                                    } else {
                                        mbDetailMessage = true;
                                    }
                                } else {
                                    mbUpdatedAt = false;
                                    mbMemberTotal = false;
                                    mbMemberLimit = false;
                                    mbGroupId = false;
                                    mbGroupName = false;
                                    mbOwnerUniqueId = false;
                                    mbLastChatId = false;
                                    mbCode = true;
                                    mbDetailMessage = false;
                                }
                            } else {
                                mbMemberTotal = false;
                                mbMemberLimit = false;
                                mbGroupId = false;
                                mbGroupName = false;
                                mbOwnerUniqueId = false;
                                mbLastChatId = false;
                                mbUpdatedAt = true;
                                mbCode = false;
                            }
                        } else {
                            mbMemberTotal = false;
                            mbGroupId = false;
                            mbGroupName = false;
                            mbOwnerUniqueId = false;
                            mbLastChatId = false;
                            mbMemberLimit = true;
                            mbUpdatedAt = false;
                            mbCode = false;
                            mbDetailMessage = false;
                        }
                    } else {
                        mbGroupId = false;
                        mbGroupName = false;
                        mbOwnerUniqueId = false;
                        mbLastChatId = false;
                        mbMemberTotal = true;
                        mbMemberLimit = false;
                        mbUpdatedAt = false;
                        mbCode = false;
                        mbDetailMessage = false;
                    }
                } else {
                    mbGroupId = false;
                    mbGroupName = false;
                    mbOwnerUniqueId = false;
                    mbLastChatId = true;
                    mbDetailMessage = false;
                    mbMemberTotal = false;
                    mbMemberLimit = false;
                    mbUpdatedAt = false;
                    mbCode = false;
                }
            } else {
                mbGroupId = false;
                mbGroupName = false;
                mbOwnerUniqueId = true;
                mbCode = false;
                mbDetailMessage = false;
                mbLastChatId = false;
                mbMemberTotal = false;
                mbMemberLimit = false;
                mbUpdatedAt = false;
            }
        } else {
            mbGroupId = false;
            mbGroupName = true;
            mbDetailMessage = false;
            mbUpdatedAt = false;
            mbCode = false;
            mbOwnerUniqueId = false;
            mbLastChatId = false;
            mbMemberTotal = false;
            mbMemberLimit = false;
        }
    } else {
        mbGroupId = true;
        mbGroupName = false;
        mbOwnerUniqueId = false;
        mbLastChatId = false;
        mbMemberTotal = false;
        mbMemberLimit = false;
        mbUpdatedAt = false;
        mbCode = false;
        mbDetailMessage = false;
    }
}

void nCaplink::ChatGroupCreateReqCtx::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbGroupId) {
        mpParent->setGroupId(chars);
    } else if (mbGroupName) {
        mpParent->setGroupName(chars);
    } else if (mbOwnerUniqueId) {
        mpParent->setOwnerUniqueId(chars);
    } else if (mbUpdatedAt) {
        mpParent->setUpdateAt(chars);
    } else if (mbDetailMessage) {
        mpParent->setDetailMessage(chars);
    }
}

void nCaplink::ChatGroupCreateReqCtx::JsonParser::number(u64 value) {
}

void nCaplink::ChatGroupCreateReqCtx::JsonParser::number(s64 value) {
    if (mbLastChatId) {
        mpParent->mLastChatId = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbMemberTotal) {
            mpParent->mMemberTotal = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbMemberLimit) {
                mpParent->mMemberLimit = static_cast<s32>(static_cast<unsigned int>(value));
            } else {
                if (mbCode) {
                    mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
                }
            }
        }
    }
}

void nCaplink::ChatGroupCreateReqCtx::JsonParser::number(f64 value) {
}

