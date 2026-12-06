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
    DDON_STUB("nCaplink::Object::Object")
    /* stub */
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

__attribute__((weak)) bool nCaplink::Object::reqLoginCogKey(nCaplink::ContextListener* listener, MT_CTSTR content_user_id, s32 platform_id) {
    DDON_STUB("nCaplink::Object::reqLoginCogKey")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserProfileGet(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    DDON_STUB("nCaplink::Object::reqUserProfileGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserProfileModify(nCaplink::ContextListener* listener, MT_CTSTR nickname, s32 icon_id, MT_CTSTR comment, s32 timeline_skin_id, s32 profile_skin_id, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_search) {
    DDON_STUB("nCaplink::Object::reqUserProfileModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserProfileContentListGet(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqUserProfileContentListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserProfileContentModify(nCaplink::ContextListener* listener, MT_CTSTR content_id, MT_CTSTR character_name, MT_CTSTR comment, s8 online_privacy, s8 visible) {
    DDON_STUB("nCaplink::Object::reqUserProfileContentModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserSearch(nCaplink::ContextListener* listener, s32 searchType, MT_CTSTR keyword, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqUserSearch")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserIgnoreListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqUserIgnoreListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqUserIgnoreRemove(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    DDON_STUB("nCaplink::Object::reqUserIgnoreRemove")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendEntrySend(nCaplink::ContextListener* listener, MT_CTSTR uniqueId, MT_CTSTR message, s32 cause) {
    DDON_STUB("nCaplink::Object::reqFriendEntrySend")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendEntryCancel(nCaplink::ContextListener* listener, MT_CTSTR uniqueId) {
    DDON_STUB("nCaplink::Object::reqFriendEntryCancel")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendEntryRecvListGet(nCaplink::ContextListener* listener, MT_CTSTR datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqFriendEntryRecvListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendEntrySendListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqFriendEntrySendListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendEntryReply(nCaplink::ContextListener* listener, MT_CTSTR uniqueId, s32 reply) {
    DDON_STUB("nCaplink::Object::reqFriendEntryReply")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqFriendListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendAttribute(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s8 attribute) {
    DDON_STUB("nCaplink::Object::reqFriendAttribute")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendTagContentListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqFriendTagContentListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendTagFreeListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqFriendTagFreeListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendTagFree(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MtArray free_tag_alive_info_list) {
    DDON_STUB("nCaplink::Object::reqFriendTagFree")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqFriendRelease(nCaplink::ContextListener* listener, MT_CTSTR unique_id) {
    DDON_STUB("nCaplink::Object::reqFriendRelease")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqTagListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime) {
    DDON_STUB("nCaplink::Object::reqTagListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqTagModify(nCaplink::ContextListener* listener, MtArray tag_info_list) {
    DDON_STUB("nCaplink::Object::reqTagModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqContentListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentInviteAvailableListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqContentInviteAvailableListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentInvite(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MT_CTSTR content_id, MT_CTSTR message) {
    DDON_STUB("nCaplink::Object::reqContentInvite")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentInviteTotalGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime) {
    DDON_STUB("nCaplink::Object::reqContentInviteTotalGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentInviteListGet(nCaplink::ContextListener* listener, MT_CTSTR from_datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqContentInviteListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentInviteRemove(nCaplink::ContextListener* listener, MT_CTSTR unique_id, MT_CTSTR content_id) {
    DDON_STUB("nCaplink::Object::reqContentInviteRemove")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentAchievementGet(nCaplink::ContextListener* listener, MT_CTSTR content_id) {
    DDON_STUB("nCaplink::Object::reqContentAchievementGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentAchievementListGet(nCaplink::ContextListener* listener, MT_CTSTR content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqContentAchievementListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqContentAchievementRelationGet(nCaplink::ContextListener* listener, MT_CTSTR filtering_content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqContentAchievementRelationGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatListGet(nCaplink::ContextListener* listener, s32 id_type, MT_CTSTR id, s32 offset_id, s32 count) {
    DDON_STUB("nCaplink::Object::reqChatListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatRead(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR id, s32 chat_id) {
    DDON_STUB("nCaplink::Object::reqChatRead")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatLastId(nCaplink::ContextListener* listener, s8 id_type, MT_CTSTR id) {
    DDON_STUB("nCaplink::Object::reqChatLastId")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatSend(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR id, MT_CTSTR message, s32 stamp_id, MT_CTSTR image, MT_CTSTR position) {
    DDON_STUB("nCaplink::Object::reqChatSend")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupCreate(nCaplink::ContextListener* listener, MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR group_message, const MtArray* user_info_list) {
    DDON_STUB("nCaplink::Object::reqChatGroupCreate")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupResign(nCaplink::ContextListener* listener, MT_CTSTR group_id) {
    DDON_STUB("nCaplink::Object::reqChatGroupResign")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupRemove(nCaplink::ContextListener* listener, s32 chat_type, MT_CTSTR group_id) {
    DDON_STUB("nCaplink::Object::reqChatGroupRemove")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupMemberAdd(nCaplink::ContextListener* listener, MT_CTSTR group_id, MtArray* user_info_list) {
    DDON_STUB("nCaplink::Object::reqChatGroupMemberAdd")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupMemberListGet(nCaplink::ContextListener* listener, MT_CTSTR group_id, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqChatGroupMemberListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupMemberReject(nCaplink::ContextListener* listener, MT_CTSTR group_id, MT_CTSTR unique_id) {
    DDON_STUB("nCaplink::Object::reqChatGroupMemberReject")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupMemberLeave(nCaplink::ContextListener* listener, MT_CTSTR group_id) {
    DDON_STUB("nCaplink::Object::reqChatGroupMemberLeave")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupListGet(nCaplink::ContextListener* listener, MT_CTSTR datetime, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqChatGroupListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqChatGroupModify(nCaplink::ContextListener* listener, MT_CTSTR group_id, MT_CTSTR group_name, s32 group_skin_id) {
    DDON_STUB("nCaplink::Object::reqChatGroupModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqResourcePresetListGet(nCaplink::ContextListener* listener, s8 resource_type, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqResourcePresetListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotify(nCaplink::ContextListener* listener, MT_CTSTR friend_from_datetime, MT_CTSTR friend_tag_content_from_datetime, MT_CTSTR friend_tag_free_from_datetime, MT_CTSTR friend_request_receive_from_datetime, MT_CTSTR tag_from_datetime, MT_CTSTR content_invite_from_datetime, MT_CTSTR stamp_from_datetime, MT_CTSTR content_from_datetime, MT_CTSTR resource_preset_from_datetime, MT_CTSTR profile_from_datetime) {
    DDON_STUB("nCaplink::Object::reqNotify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyAppListGet(nCaplink::ContextListener* listener, s32 offset, s32 count) {
    DDON_STUB("nCaplink::Object::reqNotifyAppListGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyAppRead(nCaplink::ContextListener* listener, s32 notify_id) {
    DDON_STUB("nCaplink::Object::reqNotifyAppRead")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyDeviceSetting(nCaplink::ContextListener* listener) {
    DDON_STUB("nCaplink::Object::reqNotifyDeviceSetting")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyDeviceSettingModify(nCaplink::ContextListener* listener, s8 all, s8 profile, s8 fri, s8 timeline, s8 chat, s8 game) {
    DDON_STUB("nCaplink::Object::reqNotifyDeviceSettingModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyTimeGet(nCaplink::ContextListener* listener) {
    DDON_STUB("nCaplink::Object::reqNotifyTimeGet")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqNotifyTimeModify(nCaplink::ContextListener* listener, s8 morning, s8 afternoon, s8 midnight, s8 evening) {
    DDON_STUB("nCaplink::Object::reqNotifyTimeModify")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqReport(nCaplink::ContextListener* listener, MT_CTSTR unique_id, s8 place, MT_CTSTR detail) {
    DDON_STUB("nCaplink::Object::reqReport")
    return {};
}

__attribute__((weak)) bool nCaplink::Object::reqWebsocketServerListGet(nCaplink::ContextListener* listener) {
    DDON_STUB("nCaplink::Object::reqWebsocketServerListGet")
    return {};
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

__attribute__((weak)) MtObject* nCaplink::Object::MyDTI::newInstance() const {
    DDON_STUB("nCaplink::Object::MyDTI::newInstance")
    return nullptr;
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

