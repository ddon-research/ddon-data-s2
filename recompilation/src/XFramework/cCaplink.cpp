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

__attribute__((noinline)) nCaplink::Object::~Object() {
    DDON_STUB("nCaplink::Object::~Object")
    /* stub */
}

__attribute__((weak)) void nCaplink::Object::init(MT_CTSTR content_id, MT_CTSTR server_version, MT_CTSTR client_version, MT_CTSTR url_s, MT_CTSTR url, MT_CTSTR path) {
    DDON_STUB("nCaplink::Object::init")
    /* stub */
}

__attribute__((weak)) void nCaplink::Object::final() {
    DDON_STUB("nCaplink::Object::final")
    /* stub */
}

__attribute__((weak)) void nCaplink::Object::update() {
    DDON_STUB("nCaplink::Object::update")
    /* stub */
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

__attribute__((weak)) bool nCaplink::Object::wsSetup(MT_CTSTR pUrl, nCaplink::WebsocketListener* listener) {
    DDON_STUB("nCaplink::Object::wsSetup")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::wsRegistDevice() {
    DDON_STUB("nCaplink::Object::wsRegistDevice")
    return {};
}

void nCaplink::Object::wsClose() {
    if (mpWsClient == nullptr) {
        return;
    }
    mpWsClient->close();
}

__attribute__((weak)) void nCaplink::Object::sendHeartbeat() {
    DDON_STUB("nCaplink::Object::sendHeartbeat")
    /* stub */
}

bool nCaplink::Object::reqLoginCogKey(nCaplink::ContextListener* listener, MT_CTSTR content_user_id, s32 platform_id) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool nCaplink::Object::reqFriendTagFree(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MtArray free_tag_alive_info_list) {
    DDON_STUB("nCaplink::Object::reqFriendTagFree")
    return {};
}

bool nCaplink::Object::reqFriendRelease(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) bool nCaplink::Object::reqTagModify(nCaplink::ContextListener* listener, MtArray tag_info_list) {
    DDON_STUB("nCaplink::Object::reqTagModify")
    return {};
}

bool nCaplink::Object::reqContentListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) MtString nCaplink::Object::getTempKey() {
    DDON_STUB("nCaplink::Object::getTempKey")
    __builtin_unreachable();
}

__attribute__((weak)) void nCaplink::Object::setTempKey(MT_CTSTR NewValue) {
    DDON_STUB("nCaplink::Object::setTempKey")
    /* stub */
}

__attribute__((weak)) MtString nCaplink::Object::getCommonKey() {
    DDON_STUB("nCaplink::Object::getCommonKey")
    __builtin_unreachable();
}

__attribute__((weak)) void nCaplink::Object::setCommonKey(MT_CTSTR NewValue) {
    DDON_STUB("nCaplink::Object::setCommonKey")
    /* stub */
}

__attribute__((weak)) MtString nCaplink::Object::getAccessKey() {
    DDON_STUB("nCaplink::Object::getAccessKey")
    __builtin_unreachable();
}

__attribute__((weak)) void nCaplink::Object::setAccessKey(MT_CTSTR NewValue) {
    DDON_STUB("nCaplink::Object::setAccessKey")
    /* stub */
}

__attribute__((weak)) MtString nCaplink::Object::getCogKey() {
    DDON_STUB("nCaplink::Object::getCogKey")
    __builtin_unreachable();
}

__attribute__((weak)) void nCaplink::Object::setCogKey(MT_CTSTR NewValue) {
    DDON_STUB("nCaplink::Object::setCogKey")
    /* stub */
}

inline nCaplink::Object::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nCaplink::Object::MyDTI nCaplink::Object::DTI("Object", &::MtObject::DTI, 96ul, 0u, 0u);

nCaplink::HttpRequestContext* nCaplink::Object::sReqCtxList[16];

s32 nCaplink::Object::sPlatformId;

MtObject* nCaplink::Object::MyDTI::newInstance() const {
    return new (16u) ::nCaplink::Object;
}

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::onOpen(cWebsocketClient::Handshake handshake) {
}

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::onMessage(MtString result) {
    DDON_STUB("nCaplink::Object::cWebsocketClientListener::onMessage")
    /* stub */
}

void nCaplink::Object::cWebsocketClientListener::onError(s32 code) {
    // Approximate from the ELF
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

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::JsonParser::fieldName(MT_CTSTR chars, const u32 length) {
    DDON_STUB("nCaplink::Object::cWebsocketClientListener::JsonParser::fieldName")
    /* stub */
}

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::JsonParser::string(MT_CTSTR chars, const u32 length) {
    DDON_STUB("nCaplink::Object::cWebsocketClientListener::JsonParser::string")
    /* stub */
}

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::JsonParser::number(u64 value) {
}

void nCaplink::Object::cWebsocketClientListener::JsonParser::number(s64 value) {
    // Approximate from the ELF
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

__attribute__((weak)) void nCaplink::Object::cWebsocketClientListener::JsonParser::number(f64 value) {
}

