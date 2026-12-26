// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cCaplink.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtBigInt.h"
#include "../MT/MtCipher.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtJsonReader.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtNetDevice.h"
#include "../MT/MtObject.h"
#include "../MT/MtRandom.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cCaplinkChatGroupCreate.h"
#include "cCaplinkChatGroupListGet.h"
#include "cCaplinkChatGroupMemberAdd.h"
#include "cCaplinkChatGroupMemberLeave.h"
#include "cCaplinkChatGroupMemberListGet.h"
#include "cCaplinkChatGroupMemberReject.h"
#include "cCaplinkChatGroupModify.h"
#include "cCaplinkChatGroupRemove.h"
#include "cCaplinkChatGroupResign.h"
#include "cCaplinkChatLastId.h"
#include "cCaplinkChatListGet.h"
#include "cCaplinkChatRead.h"
#include "cCaplinkChatSend.h"
#include "cCaplinkContentAchievementGet.h"
#include "cCaplinkContentAchievementListGet.h"
#include "cCaplinkContentAchievementRelationGet.h"
#include "cCaplinkContentInvite.h"
#include "cCaplinkContentInviteAvailableListGet.h"
#include "cCaplinkContentInviteListGet.h"
#include "cCaplinkContentInviteRemove.h"
#include "cCaplinkContentInviteTotalGet.h"
#include "cCaplinkContentListGet.h"
#include "cCaplinkContext.h"
#include "cCaplinkFriendAttribute.h"
#include "cCaplinkFriendEntryCancel.h"
#include "cCaplinkFriendEntryRecvListGet.h"
#include "cCaplinkFriendEntryReply.h"
#include "cCaplinkFriendEntrySend.h"
#include "cCaplinkFriendEntrySendListGet.h"
#include "cCaplinkFriendListGet.h"
#include "cCaplinkFriendRelease.h"
#include "cCaplinkFriendTagContentListGet.h"
#include "cCaplinkFriendTagFree.h"
#include "cCaplinkFriendTagFreeListGet.h"
#include "cCaplinkLoginCogKey.h"
#include "cCaplinkNotify.h"
#include "cCaplinkNotifyAppListGet.h"
#include "cCaplinkNotifyAppRead.h"
#include "cCaplinkNotifyDeviceSetting.h"
#include "cCaplinkNotifyDeviceSettingModify.h"
#include "cCaplinkNotifyTimeGet.h"
#include "cCaplinkNotifyTimeModify.h"
#include "cCaplinkReport.h"
#include "cCaplinkResourcePresetListGet.h"
#include "cCaplinkTagListGet.h"
#include "cCaplinkTagModify.h"
#include "cCaplinkUserIgnoreListGet.h"
#include "cCaplinkUserIgnoreRemove.h"
#include "cCaplinkUserProfileContentListGet.h"
#include "cCaplinkUserProfileContentModify.h"
#include "cCaplinkUserProfileGet.h"
#include "cCaplinkUserProfileModify.h"
#include "cCaplinkUserSearch.h"
#include "cCaplinkWebsocketServerListGet.h"
#include "cWebsocketClient.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nCaplink {
static char WebsocketKey[25] = {
    100,
    71,
    104,
    108,
    73,
    72,
    78,
    104,
    98,
    88,
    66,
    115,
    90,
    83,
    66,
    117,
    98,
    50,
    53,
    106,
    90,
    81,
    61,
    61,
    0,
};
}

namespace nCaplink {
static u8 iv[16] = {
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
    1,
};
}

const MtDTI& nCaplink::Object::getDTI() const {
    return nCaplink::Object::DTI;
}

void* nCaplink::Object::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nCaplink::Object::DTI)->memAlloc(sz, align, ::nCaplink::Object::DTI.mID);
}

nCaplink::Object::Object() {
    memset(sReqCtxList, 0, sizeof(sReqCtxList));
    mpWsClient = nullptr;
    sPlatformId = 0;
    sContentId = "";
    sServerVersion = "";
    sClientVersion = "";
    sCaplinkUrls = "";
    sCaplinkUrl = "";
    sCaplinkPath = "";
    sDeviceId = "";
    sTempKey = "";
    sCommonKey = "";
    sAccessKey = "";
    sCogKey = "";
}

nCaplink::Object::~Object() {
    sPlatformId = 0;
    sContentId = "";
    sServerVersion = "";
    sClientVersion = "";
    sCaplinkUrls = "";
    sCaplinkUrl = "";
    sCaplinkPath = "";
    sDeviceId = "";
    sTempKey = "";
    sCommonKey = "";
    sAccessKey = "";
    sCogKey = "";
    for (int i = 0; i < 16; i++) {
        if (sReqCtxList[i] != nullptr) {
            delete sReqCtxList[i];
            sReqCtxList[i] = nullptr;
        }
    }
    if (mpWsClient != nullptr) {
        mpWsClient->freeHandshake();
        if (mpWsClient != nullptr) {
            delete mpWsClient;
            mpWsClient = nullptr;
        }
    }
}

void nCaplink::Object::init(MT_CTSTR content_id, MT_CTSTR server_version, MT_CTSTR client_version, MT_CTSTR url_s, MT_CTSTR url, MT_CTSTR path) {
    sContentId = content_id;
    sServerVersion = server_version;
    sClientVersion = client_version;
    sCaplinkUrl = url;
    sCaplinkUrls = url_s;
    sCaplinkPath = path;
    generateDeviceId();
    mHeartbeat = false;
    mRetry = false;
    mRetryTime = 0;
    mElapsedTime = 5.0f;
}

void nCaplink::Object::final() {
    sContentId = "";
    sServerVersion = "";
    sClientVersion = "";
    sCaplinkUrls = "";
    sCaplinkUrl = "";
    sCaplinkPath = "";
    sDeviceId = "";
    sCommonKey = "";
    sAccessKey = "";
}

void nCaplink::Object::update() {
    for (int i = 0; i < 16; i++) {
        if (sReqCtxList[i] != nullptr) {
            if (sReqCtxList[i]->mIsInProgress) {
                sReqCtxList[i]->update();
            } else {
                sReqCtxList[i]->end();
                if (sReqCtxList[i] != nullptr) {
                    delete sReqCtxList[i];
                    sReqCtxList[i] = nullptr;
                }
            }
        }
    }
    if (mpWsClient != nullptr) {
        mpWsClient->move();
        if (mHeartbeat) {
            sendHeartbeat();
        }
        if (mpWsClient != nullptr && mRetry && mpWsClient->getState() == cWebsocketClient::WS_STATE_NONE) {
            if (mElapsedTime >= 5.0f) {
                mpWsClient->openHandshake(mUrl, WebsocketKey);
                mRetryTime++;
                mElapsedTime = 0.0f;
            }
            mElapsedTime += sMain::getInstance()->getDeltaTime() / sMain::getInstance()->getFps();
        }
    }
}

void nCaplink::Object::wsInit() {
    if (mpWsClient != nullptr) {
        mpWsClient->removeListener(static_cast<cWebsocketClient::cListener*>(&mWscListener));
        if (mpWsClient != nullptr) {
            delete mpWsClient;
            mpWsClient = nullptr;
        }
    }
    mpWebsocketListener = nullptr;
    mRetry = false;
    mRetryTime = 0;
    mElapsedTime = 5.0f;
}

bool nCaplink::Object::wsSetup(MT_CTSTR pUrl, nCaplink::WebsocketListener* listener) {
    if (mpWebsocketListener != listener) {
        mpWebsocketListener = listener;
    }
    if (mpWsClient != nullptr) {
        return false;
    }
    mpWsClient = new (16u) cWebsocketClient;
    if (mpWsClient == nullptr) {
        return false;
    }
    mUrl = pUrl;
    if (!mpWsClient->openHandshake(pUrl, WebsocketKey)) {
        if (mpWsClient != nullptr) {
            delete mpWsClient;
            mpWsClient = nullptr;
        }
        return false;
    }
    mWscListener.init(mpWsClient, this);
    mpWsClient->addListener(&mWscListener);
    return true;
}

bool nCaplink::Object::wsRegistDevice() {
    if (mpWsClient == nullptr) {
        return false;
    }
    MtString body;
    body.format("api=/device/register&key=%s", getAccessKey().ptr());
    return mpWsClient->send(const_cast<char*>(body.ptr()), body.length(), cWebsocketClient::WS_TEXT_FRAME);
}

void nCaplink::Object::wsClose() {
    if (mpWsClient == nullptr) {
        return;
    }
    mpWsClient->close();
}

void nCaplink::Object::sendHeartbeat() {
    MtString body;
    body.format("api=/heartbeat&key=%s", getAccessKey().ptr());
    mpWsClient->send(const_cast<char*>(body.ptr()), body.length(), cWebsocketClient::WS_TEXT_FRAME);
    mHeartbeat = false;
}

bool nCaplink::Object::reqLoginCogKey(nCaplink::ContextListener* listener, MT_CTSTR content_user_id, s32 platform_id) {
    nCaplink::LoginCogKeyReqCtx* v0_3 = new (16u) ::nCaplink::LoginCogKeyReqCtx(content_user_id, platform_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserProfileGet(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    nCaplink::UserProfileGetReqCtx* v0_3 = new (16u) ::nCaplink::UserProfileGetReqCtx(unique_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserProfileModify(nCaplink::ContextListener* listener, MT_CTSTR nickname, s32 icon_id, MT_CTSTR comment, s32 timeline_skin_id, s32 profile_skin_id, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_search) {
    nCaplink::UserProfileModifyReqCtx* v0_3 = new (16u) ::nCaplink::UserProfileModifyReqCtx(nickname, icon_id, comment, timeline_skin_id, profile_skin_id, timeline_privacy, profile_privacy, captalk_privacy, find_search);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserProfileContentListGet(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s32 offset, s32 count) {
    nCaplink::UserProfileContentListGetReqCtx* v0_3 = new (16u) ::nCaplink::UserProfileContentListGetReqCtx(unique_id, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserProfileContentModify(nCaplink::ContextListener* listener, MT_CTSTR content_id, MT_CTSTR character_name, MT_CTSTR comment, s8 online_privacy, s8 visible) {
    nCaplink::UserProfileContentModifyReqCtx* v0_3 = new (16u) ::nCaplink::UserProfileContentModifyReqCtx(content_id, character_name, comment, static_cast<s8>(static_cast<unsigned int>(online_privacy)), visible);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserSearch(nCaplink::ContextListener* listener, s32 searchType, MT_CTSTR keyword, s32 offset, s32 count) {
    nCaplink::UserSearchReqCtx* v0_3 = new (16u) ::nCaplink::UserSearchReqCtx(searchType, keyword, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserIgnoreListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    nCaplink::UserIgnoreListGetReqCtx* v0_3 = new (16u) ::nCaplink::UserIgnoreListGetReqCtx(offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqUserIgnoreRemove(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    nCaplink::UserIgnoreRemoveReqCtx* v0_3 = new (16u) ::nCaplink::UserIgnoreRemoveReqCtx(unique_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendEntrySend(nCaplink::ContextListener* listener, MT_CTSTR uniqueId, MT_CTSTR message, s32 cause) {
    nCaplink::FriendEntrySendReqCtx* v0_3 = new (16u) ::nCaplink::FriendEntrySendReqCtx(uniqueId, message, cause);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendEntryCancel(nCaplink::ContextListener* listener, MT_CTSTR uniqueId) {
    nCaplink::FriendEntryCancelReqCtx* v0_3 = new (16u) ::nCaplink::FriendEntryCancelReqCtx(uniqueId);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendEntryRecvListGet(nCaplink::ContextListener* listener, MT_CTSTR datetime, s32 offset, s32 count) {
    nCaplink::FriendEntryRecvListGetReqCtx* v0_3 = new (16u) ::nCaplink::FriendEntryRecvListGetReqCtx(datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendEntrySendListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    nCaplink::FriendEntrySendListGetReqCtx* v0_3 = new (16u) ::nCaplink::FriendEntrySendListGetReqCtx(offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendEntryReply(nCaplink::ContextListener* listener, MT_CTSTR uniqueId, s32 reply) {
    nCaplink::FriendEntryReplyReqCtx* v0_3 = new (16u) ::nCaplink::FriendEntryReplyReqCtx(uniqueId, reply);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    nCaplink::FriendListGetReqCtx* v0_3 = new (16u) ::nCaplink::FriendListGetReqCtx(from_datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendAttribute(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s8 attribute) {
    nCaplink::FriendAttributeReqCtx* v0_3 = new (16u) ::nCaplink::FriendAttributeReqCtx(unique_id, static_cast<s8>(static_cast<unsigned int>(attribute)));
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendTagContentListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    nCaplink::FriendTagContentListGetReqCtx* v0_3 = new (16u) ::nCaplink::FriendTagContentListGetReqCtx(from_datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendTagFreeListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    nCaplink::FriendTagFreeListGetReqCtx* v0_3 = new (16u) ::nCaplink::FriendTagFreeListGetReqCtx(from_datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqFriendTagFree(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MtArray free_tag_alive_info_list) {
    return registeCtx(new (16u) nCaplink::FriendTagFreeReqCtx(unique_id, free_tag_alive_info_list), listener);
}

bool nCaplink::Object::reqFriendRelease(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    nCaplink::FriendReleaseReqCtx* v0_3 = new (16u) ::nCaplink::FriendReleaseReqCtx(unique_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqTagListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime) {
    nCaplink::TagListGetReqCtx* v0_3 = new (16u) ::nCaplink::TagListGetReqCtx(from_datetime);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqTagModify(nCaplink::ContextListener* listener, MtArray tag_info_list) {
    return registeCtx(new (16u) nCaplink::TagModifyReqCtx(tag_info_list), listener);
}

bool nCaplink::Object::reqContentListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    nCaplink::ContentListGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentListGetReqCtx(offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentInviteAvailableListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    nCaplink::ContentInviteAvailableListGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentInviteAvailableListGetReqCtx(offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentInvite(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MT_CTSTR content_id, MT_CTSTR message) {
    nCaplink::ContentInviteReqCtx* v0_3 = new (16u) ::nCaplink::ContentInviteReqCtx(unique_id, content_id, message);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentInviteTotalGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime) {
    nCaplink::ContentInviteTotalGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentInviteTotalGetReqCtx(from_datetime);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentInviteListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    nCaplink::ContentInviteListGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentInviteListGetReqCtx(from_datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentInviteRemove(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MT_CTSTR content_id) {
    nCaplink::ContentInviteRemoveReqCtx* v0_3 = new (16u) ::nCaplink::ContentInviteRemoveReqCtx(unique_id, content_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentAchievementGet(nCaplink::ContextListener* listener, MT_CTSTR content_id) {
    nCaplink::ContentAchievementGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentAchievementGetReqCtx(content_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentAchievementListGet(nCaplink::ContextListener* listener, MT_CTSTR content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    nCaplink::ContentAchievementListGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentAchievementListGetReqCtx(content_id, category, alive, orderby, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqContentAchievementRelationGet(nCaplink::ContextListener* listener, MT_CTSTR filtering_content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    nCaplink::ContentAchievementRelationGetReqCtx* v0_3 = new (16u) ::nCaplink::ContentAchievementRelationGetReqCtx(filtering_content_id, category, alive, orderby, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatListGet(nCaplink::ContextListener* listener, s32 id_type, MT_CTSTR id, s32 offset_id, s32 count) {
    nCaplink::ChatListGetReqCtx* v0_3 = new (16u) ::nCaplink::ChatListGetReqCtx(id_type, id, offset_id, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatRead(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR id, s32 chat_id) {
    nCaplink::ChatReadReqCtx* v0_3 = new (16u) ::nCaplink::ChatReadReqCtx(chat_type, id, chat_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatLastId(nCaplink::ContextListener* listener, s8 id_type, MT_CTSTR id) {
    nCaplink::ChatLastIdReqCtx* v0_3 = new (16u) ::nCaplink::ChatLastIdReqCtx(static_cast<s8>(static_cast<unsigned int>(id_type)), id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatSend(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR id, MT_CTSTR message, s32 stamp_id, MT_CTSTR image, MT_CTSTR position) {
    nCaplink::ChatSendReqCtx* v0_3 = new (16u) ::nCaplink::ChatSendReqCtx(chat_type, id, message, stamp_id, image, position);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupCreate(nCaplink::ContextListener* listener, MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR group_message, const MtArray* user_info_list) {
    nCaplink::ChatGroupCreateReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupCreateReqCtx(group_name, group_skin_id, group_message, user_info_list);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupResign(nCaplink::ContextListener* listener, MT_CTSTR group_id) {
    nCaplink::ChatGroupResignReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupResignReqCtx(group_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupRemove(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR group_id) {
    nCaplink::ChatGroupRemoveReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupRemoveReqCtx(chat_type, group_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupMemberAdd(nCaplink::ContextListener* listener, MT_CTSTR group_id, MtArray* user_info_list) {
    nCaplink::ChatGroupMemberAddReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupMemberAddReqCtx(group_id, user_info_list);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupMemberListGet(nCaplink::ContextListener* listener, MT_CTSTR group_id, s32 offset, s32 count) {
    nCaplink::ChatGroupMemberListGetReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupMemberListGetReqCtx(group_id, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupMemberReject(nCaplink::ContextListener* listener, MT_CTSTR group_id, MT_CTSTR unique_id) {
    nCaplink::ChatGroupMemberRejectReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupMemberRejectReqCtx(group_id, unique_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupMemberLeave(nCaplink::ContextListener* listener, MT_CTSTR group_id) {
    nCaplink::ChatGroupMemberLeaveReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupMemberLeaveReqCtx(group_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupListGet(nCaplink::ContextListener* listener, MT_CTSTR datetime, s32 offset, s32 count) {
    nCaplink::ChatGroupListGetReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupListGetReqCtx(datetime, offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqChatGroupModify(nCaplink::ContextListener* listener, MT_CTSTR group_id, MT_CTSTR group_name, s32 group_skin_id) {
    nCaplink::ChatGroupModifyReqCtx* v0_3 = new (16u) ::nCaplink::ChatGroupModifyReqCtx(group_id, group_name, group_skin_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqResourcePresetListGet(nCaplink::ContextListener* listener, s8 resource_type, s32 offset, s32 count) {
    nCaplink::ResourcePresetListGetReqCtx* v0_3 = new (16u) ::nCaplink::ResourcePresetListGetReqCtx(static_cast<s8>(static_cast<unsigned int>(resource_type)), offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotify(nCaplink::ContextListener* listener, MT_CTSTR friend_from_datetime, MT_CTSTR friend_tag_content_from_datetime, MT_CTSTR friend_tag_free_from_datetime, MT_CTSTR friend_request_receive_from_datetime, MT_CTSTR tag_from_datetime, MT_CTSTR content_invite_from_datetime, MT_CTSTR stamp_from_datetime, MT_CTSTR content_from_datetime, MT_CTSTR resource_preset_from_datetime, MT_CTSTR profile_from_datetime) {
    nCaplink::NotifyReqCtx* v0_3 = new (16u) ::nCaplink::NotifyReqCtx(friend_from_datetime, friend_tag_content_from_datetime, friend_tag_free_from_datetime, friend_request_receive_from_datetime, tag_from_datetime, content_invite_from_datetime, stamp_from_datetime, content_from_datetime, resource_preset_from_datetime, profile_from_datetime);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyAppListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    nCaplink::NotifyAppListGetReqCtx* v0_3 = new (16u) ::nCaplink::NotifyAppListGetReqCtx(offset, count);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyAppRead(nCaplink::ContextListener* listener, s32 notify_id) {
    nCaplink::NotifyAppReadReqCtx* v0_3 = new (16u) ::nCaplink::NotifyAppReadReqCtx(notify_id);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyDeviceSetting(nCaplink::ContextListener* listener) {
    nCaplink::NotifyDeviceSettingReqCtx* v0_3 = new (16u) ::nCaplink::NotifyDeviceSettingReqCtx;
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyDeviceSettingModify(nCaplink::ContextListener* listener, s8 all, s8 profile, s8 fri, s8 timeline, s8 chat, s8 game) {
    nCaplink::NotifyDeviceSettingModifyReqCtx* v0_3 = new (16u) ::nCaplink::NotifyDeviceSettingModifyReqCtx(static_cast<s8>(static_cast<unsigned int>(all)), static_cast<s8>(static_cast<unsigned int>(profile)), static_cast<s8>(static_cast<unsigned int>(fri)), static_cast<s8>(static_cast<unsigned int>(timeline)), chat, game);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyTimeGet(nCaplink::ContextListener* listener) {
    nCaplink::NotifyTimeGetReqCtx* v0_3 = new (16u) ::nCaplink::NotifyTimeGetReqCtx;
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqNotifyTimeModify(nCaplink::ContextListener* listener, s8 morning, s8 afternoon, s8 midnight, s8 evening) {
    nCaplink::NotifyTimeModifyReqCtx* v0_3 = new (16u) ::nCaplink::NotifyTimeModifyReqCtx(static_cast<s8>(static_cast<unsigned int>(morning)), static_cast<s8>(static_cast<unsigned int>(afternoon)), static_cast<s8>(static_cast<unsigned int>(midnight)), static_cast<s8>(static_cast<unsigned int>(evening)));
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqReport(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s8 place, MT_CTSTR detail) {
    nCaplink::ReportReqCtx* v0_3 = new (16u) ::nCaplink::ReportReqCtx(unique_id, static_cast<s8>(static_cast<unsigned int>(place)), detail);
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

bool nCaplink::Object::reqWebsocketServerListGet(nCaplink::ContextListener* listener) {
    nCaplink::WebsocketServerListGetReqCtx* v0_3 = new (16u) ::nCaplink::WebsocketServerListGetReqCtx;
    nCaplink::HttpRequestContext* * p0_0 = ::nCaplink::Object::sReqCtxList;
    for (int i0_1 = 0; i0_1 <= 15; p0_0 += 1, i0_1 += 1) {
        if ((*p0_0) == nullptr) {
            listener->mStatus = 1;
            *p0_0 = static_cast<nCaplink::HttpRequestContext*>(v0_3);
            v0_3->start(listener, mpWsClient);
            v0_3->request();
            return true;
        }
    }
    return false;
}

__attribute__((weak)) s32 nCaplink::Object::encryptString(MtString& outStr, MtString dataStr, MtString commonKeyStr) {
    DDON_STUB("nCaplink::Object::encryptString")
    return {};
}

__attribute__((weak)) s32 nCaplink::Object::decryptString(MtString& outStr, MtString dataStr, MtString commonKeyStr) {
    DDON_STUB("nCaplink::Object::decryptString")
    return {};
}

MtString nCaplink::Object::getTempKey() {
    return sTempKey;
}

void nCaplink::Object::setTempKey(MT_CTSTR NewValue) {
    sTempKey = NewValue;
}

MtString nCaplink::Object::getCommonKey() {
    return sCommonKey;
}

void nCaplink::Object::setCommonKey(MT_CTSTR NewValue) {
    sCommonKey = NewValue;
}

MtString nCaplink::Object::getAccessKey() {
    return sAccessKey;
}

void nCaplink::Object::setAccessKey(MT_CTSTR NewValue) {
    sAccessKey = NewValue;
}

MtString nCaplink::Object::getCogKey() {
    return sCogKey;
}

void nCaplink::Object::setCogKey(MT_CTSTR NewValue) {
    sCogKey = NewValue;
}

inline nCaplink::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::Object::MyDTI nCaplink::Object::DTI("Object", &::MtObject::DTI, 96ul, 0u, 0u);

nCaplink::HttpRequestContext* nCaplink::Object::sReqCtxList[16];

s32 nCaplink::Object::sPlatformId;

MtObject* nCaplink::Object::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::Object;
}

void nCaplink::Object::cWebsocketClientListener::onOpen(cWebsocketClient::Handshake handshake) {
}

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::onMessage(MtString result) {
    DDON_STUB("nCaplink::Object::cWebsocketClientListener::onMessage")
    /* stub */
}

void nCaplink::Object::cWebsocketClientListener::onError(s32 code) {
    nCaplink::Object* t0 = mpParent;
    if (t0->mRetry) {
        if (t0->mRetryTime > 10) {
            t0->mRetry = false;
            if (t0->mpWebsocketListener != nullptr) {
                t0->mpWebsocketListener->onError(code);
            }
        } else {
            if (t0->mpWsClient != nullptr) {
                t0->mpWsClient->close();
            }
        }
    } else {
        t0->mRetry = true;
        t0->mRetryTime = 0;
        t0->mElapsedTime = 5.0f;
        if (t0->mpWsClient != nullptr) {
            t0->mpWsClient->close();
        }
    }
}

void nCaplink::Object::cWebsocketClientListener::onClose() {
    if (mpParent->mpWebsocketListener == nullptr) {
        return;
    }
    mpParent->mpWebsocketListener->onClose();
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::beginArray() {
    mbArray = true;
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::endArray() {
    mbArray = false;
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::endObject() {
    if (!mbArray) {
        return;
    }
    if (!mbNotifyChat) {
        return;
    }
    if (mpParent->mpParent->mpWebsocketListener != nullptr) {
        mpParent->mpParent->mpWebsocketListener->onNotifyChat(&mNotify);
    }
    ::memset(static_cast<void*>(&mNotify), 0, 4328ul);
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    ++mIndexNum;
    if (strcmp(chars, "api") == 0) {
        mbApi = true;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
    } else if (strcmp(chars, "count") == 0) {
        mbApi = false;
        mbCount = true;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = true;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
    } else if (strcmp(chars, "id_type") == 0) {
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = true;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
    } else if (strcmp(chars, "id") == 0) {
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = true;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = true;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = true;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = true;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = true;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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
        mbApi = false;
        mbCount = false;
        mbChatId = false;
        mbIdType = false;
        mbId = false;
        mbChatType = false;
        mbUniqueId = false;
        mbNickname = false;
        mbIcon = false;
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

void nCaplink::Object::cWebsocketClientListener::JsonParser::string(MT_CTSTR chars, const u32 length) {
    if (mbApi) {
        if (strcmp(chars, "/device/register") == 0 && !mbDeviceRegister) {
            mpParent->setReqName("/device/register");
            mbDeviceRegister = true;
        }
        if (strcmp(chars, "/heartbeat") == 0 && !mbHeartbeat) {
            mpParent->setReqName("/heartbeat");
            mbHeartbeat = true;
        }
        if (strcmp(chars, "/notify/chat/list") == 0 && !mbNotifyChat) {
            mpParent->setReqName("/notify/chat/list");
            mbNotifyChat = true;
        }
    } else if (mbId) {
        memset(mNotify.mId, 0, sizeof(mNotify.mId));
        if (strlen(chars) <= sizeof(mNotify.mId)) {
            memcpy(mNotify.mId, chars, strlen(chars));
        }
    } else if (mbUniqueId) {
        memset(mNotify.mUniqueId, 0, sizeof(mNotify.mUniqueId));
        if (strlen(chars) <= sizeof(mNotify.mUniqueId)) {
            memcpy(mNotify.mUniqueId, chars, strlen(chars));
        }
    } else if (mbNickname) {
        memset(mNotify.mNickname, 0, sizeof(mNotify.mNickname));
        if (strlen(chars) <= sizeof(mNotify.mNickname)) {
            memcpy(mNotify.mNickname, chars, strlen(chars));
        }
    } else if (mbIcon) {
        memset(mNotify.mIcon, 0, sizeof(mNotify.mIcon));
        if (strlen(chars) <= sizeof(mNotify.mIcon)) {
            memcpy(mNotify.mIcon, chars, strlen(chars));
        }
    } else if (mbMessage) {
        memset(mNotify.mMessage, 0, sizeof(mNotify.mMessage));
        if (strlen(chars) <= sizeof(mNotify.mMessage)) {
            memcpy(mNotify.mMessage, chars, strlen(chars));
        }
    } else if (mbStamp) {
        memset(mNotify.mStamp, 0, sizeof(mNotify.mStamp));
        if (strlen(chars) <= sizeof(mNotify.mStamp)) {
            memcpy(mNotify.mStamp, chars, strlen(chars));
        }
    } else if (mbStampComment) {
        memset(mNotify.mStampComment, 0, sizeof(mNotify.mStampComment));
        if (strlen(chars) <= sizeof(mNotify.mStampComment)) {
            memcpy(mNotify.mStampComment, chars, strlen(chars));
        }
    } else if (mbImage) {
        memset(mNotify.mImage, 0, sizeof(mNotify.mImage));
        if (strlen(chars) <= sizeof(mNotify.mImage)) {
            memcpy(mNotify.mImage, chars, strlen(chars));
        }
    } else if (mbImagePixelSize) {
        memset(mNotify.mImagePixelSize, 0, sizeof(mNotify.mImagePixelSize));
        if (strlen(chars) <= sizeof(mNotify.mImagePixelSize)) {
            memcpy(mNotify.mImagePixelSize, chars, strlen(chars));
        }
    } else if (mbPosition) {
        memset(mNotify.mPosition, 0, sizeof(mNotify.mPosition));
        if (strlen(chars) <= sizeof(mNotify.mPosition)) {
            memcpy(mNotify.mPosition, chars, strlen(chars));
        }
    } else if (mbContentId) {
        memset(mNotify.mContentId, 0, sizeof(mNotify.mContentId));
        if (strlen(chars) <= sizeof(mNotify.mContentId)) {
            memcpy(mNotify.mContentId, chars, strlen(chars));
        }
    } else if (mbCreatedAt) {
        memset(mNotify.mCreatedAt, 0, sizeof(mNotify.mCreatedAt));
        if (strlen(chars) <= sizeof(mNotify.mCreatedAt)) {
            memcpy(mNotify.mCreatedAt, chars, strlen(chars));
        }
    }
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::number(u64 value) {
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::number(s64 value) {
    if (mbCode) {
        mpParent->mCode = static_cast<s32>(static_cast<unsigned int>(value));
    } else {
        if (mbChatId) {
            mNotify.mChatId = static_cast<s32>(static_cast<unsigned int>(value));
        } else {
            if (mbIdType) {
                mNotify.mIdType = static_cast<s8>(static_cast<unsigned char>(value));
            } else {
                if (mbChatType) {
                    mNotify.mChatType = static_cast<s32>(static_cast<unsigned int>(value));
                } else {
                    if (mbStampId) {
                        mNotify.mStampId = static_cast<s32>(static_cast<unsigned int>(value));
                    } else {
                        if (mbPlatformId) {
                            mNotify.mPlatformId = static_cast<s32>(static_cast<unsigned int>(value));
                        }
                    }
                }
            }
        }
    }
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::number(f64 value) {
}

inline void nCaplink::Object::generateDeviceId() {
    u32 ri1 = MtRandom::getInstance().randomU32() & 0x7FFFFFFF;
    u16 rs2 = static_cast<u16>(MtRandom::getInstance().randomU32());
    u16 rs3 = static_cast<u16>(MtRandom::getInstance().randomU32() & 0xFFF);
    u16 rs4 = static_cast<u16>(MtRandom::getInstance().randomU32());
    u32 ri5 = MtRandom::getInstance().randomU32() & 0x7FFFFFFF;
    sDeviceId.format("%08x-%04x-4%03x-%04x-%08x", ri1, rs2, rs3, rs4, ri5);
}

inline bool nCaplink::Object::registeCtx(nCaplink::HttpRequestContext* ctx, nCaplink::ContextListener* listener) {
    for (s32 i = 0; i < 16; i++) {
        if (sReqCtxList[i] == nullptr) {
            listener->setStatus(1);
            sReqCtxList[i] = ctx;
            ctx->start(listener, mpWsClient);
            ctx->request();
            return true;
        }
    }
    return false;
}

inline void nCaplink::Object::cWebsocketClientListener::init(cWebsocketClient* wsClient, nCaplink::Object* parent) {
    mpWsClient = wsClient;
    mpParent = parent;
}

