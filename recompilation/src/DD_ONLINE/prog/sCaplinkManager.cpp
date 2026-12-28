// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sCaplinkManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtJsonReader.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Server.h"
#include "../../XFramework/cCaplink.h"
#include "../../XFramework/cCaplinkChatGroupCreate.h"
#include "../../XFramework/cCaplinkChatGroupListGet.h"
#include "../../XFramework/cCaplinkChatGroupMemberAdd.h"
#include "../../XFramework/cCaplinkChatGroupMemberLeave.h"
#include "../../XFramework/cCaplinkChatGroupMemberListGet.h"
#include "../../XFramework/cCaplinkChatGroupMemberReject.h"
#include "../../XFramework/cCaplinkChatGroupModify.h"
#include "../../XFramework/cCaplinkChatGroupRemove.h"
#include "../../XFramework/cCaplinkChatGroupResign.h"
#include "../../XFramework/cCaplinkChatLastId.h"
#include "../../XFramework/cCaplinkChatListGet.h"
#include "../../XFramework/cCaplinkChatRead.h"
#include "../../XFramework/cCaplinkChatSend.h"
#include "../../XFramework/cCaplinkContentAchievementGet.h"
#include "../../XFramework/cCaplinkContentAchievementListGet.h"
#include "../../XFramework/cCaplinkContentAchievementRelationGet.h"
#include "../../XFramework/cCaplinkContentInvite.h"
#include "../../XFramework/cCaplinkContentInviteAvailableListGet.h"
#include "../../XFramework/cCaplinkContentInviteListGet.h"
#include "../../XFramework/cCaplinkContentInviteRemove.h"
#include "../../XFramework/cCaplinkContentInviteTotalGet.h"
#include "../../XFramework/cCaplinkContentListGet.h"
#include "../../XFramework/cCaplinkContentTotalGet.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkFriendAttribute.h"
#include "../../XFramework/cCaplinkFriendEntryCancel.h"
#include "../../XFramework/cCaplinkFriendEntryRecvListGet.h"
#include "../../XFramework/cCaplinkFriendEntryReply.h"
#include "../../XFramework/cCaplinkFriendEntrySend.h"
#include "../../XFramework/cCaplinkFriendEntrySendListGet.h"
#include "../../XFramework/cCaplinkFriendListGet.h"
#include "../../XFramework/cCaplinkFriendModify.h"
#include "../../XFramework/cCaplinkFriendRelease.h"
#include "../../XFramework/cCaplinkFriendTagContentListGet.h"
#include "../../XFramework/cCaplinkFriendTagContentTotalGet.h"
#include "../../XFramework/cCaplinkFriendTagFree.h"
#include "../../XFramework/cCaplinkFriendTagFreeListGet.h"
#include "../../XFramework/cCaplinkFriendTagFreeTotalGet.h"
#include "../../XFramework/cCaplinkLogin.h"
#include "../../XFramework/cCaplinkLoginCogKey.h"
#include "../../XFramework/cCaplinkNotify.h"
#include "../../XFramework/cCaplinkNotifyAppListGet.h"
#include "../../XFramework/cCaplinkNotifyAppRead.h"
#include "../../XFramework/cCaplinkNotifyDeviceSetting.h"
#include "../../XFramework/cCaplinkNotifyDeviceSettingModify.h"
#include "../../XFramework/cCaplinkNotifyTimeGet.h"
#include "../../XFramework/cCaplinkNotifyTimeModify.h"
#include "cCaplinkObject.h"
#include "../../XFramework/cCaplinkReauth.h"
#include "../../XFramework/cCaplinkReport.h"
#include "../../XFramework/cCaplinkResourcePresetListGet.h"
#include "../../XFramework/cCaplinkResourcePresetTotalGet.h"
#include "../../XFramework/cCaplinkTagListGet.h"
#include "../../XFramework/cCaplinkTagModify.h"
#include "../../XFramework/cCaplinkTagTotalGet.h"
#include "../../XFramework/cCaplinkTagVisibleListGet.h"
#include "../../XFramework/cCaplinkTagVisibleModify.h"
#include "../../XFramework/cCaplinkUserIgnoreListGet.h"
#include "../../XFramework/cCaplinkUserIgnoreRemove.h"
#include "../../XFramework/cCaplinkUserIgnoreTotalGet.h"
#include "../../XFramework/cCaplinkUserProfileContentListGet.h"
#include "../../XFramework/cCaplinkUserProfileContentModify.h"
#include "../../XFramework/cCaplinkUserProfileGet.h"
#include "../../XFramework/cCaplinkUserProfileModify.h"
#include "../../XFramework/cCaplinkUserSearch.h"
#include "../../XFramework/cCaplinkWebsocketServerListGet.h"
#include "cCharacterData.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cWebsocketClient.h"
#include "../../XFramework/nAutomation.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sDialogBase.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sHttpClient.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sCaplinkManager* sCaplinkManager::mpInstance;

inline sCaplinkManager::cContentData::cContentData() {
    mTagId = 0;
    mIsDisp = true;
    memset(static_cast<void*>(&mContentId[0]), 0, 195ul);
}

MtObject* sCaplinkManager::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager;
}

void* sCaplinkManager::operator new(size_t sz, u32 align) {
    return sCaplinkManager::getAllocator()->memAlloc(sz, align, sCaplinkManager::DTI.getID());
}

MtObject* sCaplinkManager::cIconUrl::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cIconUrl(0, 0, 0, nullptr);
}

MtObject* sCaplinkManager::cChatInfo::MyDTI::newInstance() const {
    return new (16u) cChatInfo;
}

MtObject* sCaplinkManager::cChatJoin::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cChatJoin;
}

MtObject* sCaplinkManager::cCaplinkListenerQueue::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cCaplinkListenerQueue(nullptr, nullptr, false);
}

MtObject* sCaplinkManager::cProfIconLoader::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cProfIconLoader(0, nullptr);
}

MtObject* sCaplinkManager::cProfile::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cProfile;
}

MtObject* sCaplinkManager::cContentData::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cContentData;
}

MtObject* sCaplinkManager::cGroupChatData::MyDTI::newInstance() const {
    return new (16u) sCaplinkManager::cGroupChatData;
}

void sCaplinkManager::cCaplinkWebsocketListener::onOpen() {
    mIsConnected = true;
    mIsError = false;
    mIsRegistDevice = false;
}

void sCaplinkManager::cCaplinkWebsocketListener::onNotifyChat(nCaplink::WebsocketNotifyChat* notify) {
    if (notify == nullptr) {
        return;
    }
    sCaplinkManager::getInstance()->addChatList(notify);
}

void sCaplinkManager::addChatList(const nCaplink::WebsocketNotifyChat* notify) {
    if (notify == nullptr) {
        return;
    }
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mChatList.mIdType == static_cast<int>(notify->mIdType)) {
        if ((&mChatList.mId.mStr[0]) != (&notify->mId[0])) {
            if (strcmp(&mChatList.mId.mStr[0], &notify->mId[0]) == 0) {
                mChatList.mIsForward = true;
                addChatList(notify->mChatId, &notify->mUniqueId[0], &notify->mNickname[0], &notify->mIcon[0], &notify->mMessage[0], &notify->mCreatedAt[0]);
                compactionChatList();
            }
        } else {
            mChatList.mIsForward = true;
            addChatList(notify->mChatId, &notify->mUniqueId[0], &notify->mNickname[0], &notify->mIcon[0], &notify->mMessage[0], &notify->mCreatedAt[0]);
            compactionChatList();
        }
    }
    if ((&mMyProfile.mUniqueId.mStr[0]) != (&notify->mUniqueId[0])) {
        if (strcmp(&mMyProfile.mUniqueId.mStr[0], &notify->mUniqueId[0]) != 0) {
            if (notify->mIdType != 3) {
                if (static_cast<unsigned int>(notify->mIdType - 1) <= 1) {
                    if (!mIsInfoNewChat) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_NEW_CHAT, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                        mIsInfoNewChat = true;
                    }
                }
            } else {
                if (!mIsInfoMessage) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_MESSAGE, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                    mIsInfoMessage = true;
                }
            }
        }
    }
}

void sCaplinkManager::cCaplinkWebsocketListener::onError(s32 error_code) {
    mIsConnected = false;
    mIsError = true;
    mIsRegistDevice = false;
}

void sCaplinkManager::cCaplinkWebsocketListener::onClose() {
    mIsConnected = false;
    mIsError = false;
    mIsRegistDevice = false;
    if (sCaplinkManager::getInstance()->mpCaplink == nullptr) {
        return;
    }
    if (!sCaplinkManager::getInstance()->mpCaplink->getRetry()) {
        return;
    }
    mIsRegistDevice = true;
}

void sCaplinkManager::cChatMessageParser::fieldName(MT_CTSTR chars, const u32 length) {
    MT_CTSTR name[] = {
        "group_name",
        "group_skin_id",
        "owner_unique_id",
        "add",
        "kick",
        "leave",
        "resign",
        "message",
    };
    mFlag = FLAG_NUM;
    for (u32 i = 0; i < FLAG_NUM; i++) {
        if (MtString::compare(chars, name[i]) == 0) {
            mFlag = i;
            mIsReceive[i] = true;
            break;
        }
    }
}

void sCaplinkManager::cChatMessageParser::string(MT_CTSTR chars, const u32 length) {
    switch (mFlag) {
    case GROUP_NAME:
        mGroupName = chars;
        break;
    case OWNER_UNIQUE_ID:
        mUniqueId = chars;
        break;
    case ADD:
        mUniqueId = chars;
        break;
    case LEAVE:
        mUniqueId = chars;
        break;
    case KICK:
        mUniqueId = chars;
        break;
    case MESSAGE:
        if (mMessage.length() == 0) {
            mMessage = chars;
        } else {
            MT_CHAR buf[2049];
            snprintf(buf, sizeof(buf), "%s", mMessage.ptr());
            char *p = strstr(buf, "%s");
            if (p != nullptr) {
                *p = '\0';
                mMessage.format("%s%s%s", buf, chars, p + 2);
            }
        }
        break;
    }
}

void sCaplinkManager::cChatMessageParser::number(s64 value) {
    if (mFlag == 6) {
        mIsResign = static_cast<unsigned char>(value);
    } else {
        if (mFlag == 1) {
            mGroupSkinId = static_cast<s32>(static_cast<unsigned int>(value));
        }
    }
}

void sCaplinkManager::cChatMessageParser::booleanTrue() {
    if (mFlag != 6) {
        return;
    }
    mIsResign = 1;
}

void sCaplinkManager::cChatMessageParser::booleanFalse() {
    if (mFlag != 6) {
        return;
    }
    mIsResign = 0;
}

void sCaplinkManager::cChatMessageParser::parse(MT_CTSTR pMessage) {
    memset(mIsReceive, 0, sizeof(mIsReceive));
    MtString msg(pMessage);
    MtMemoryStream stream(const_cast<char*>(static_cast<MT_CTSTR>(msg)), msg.length(), 1);
    MtJsonReader json_reader(stream);
    json_reader.parse(*this);
}

sCaplinkManager::cCaplinkListenerQueue::~cCaplinkListenerQueue() {
    if (mRno == RNO_MAIN) {
        if (mpListener->getStatus() == nCaplink::ContextListener::STATUS_POOL) {
            mpListener->setStatus(nCaplink::ContextListener::STATUS_ERROR);
            mpListener->setError(3, 0, "");
        }
    }
}

__attribute__((weak)) void sCaplinkManager::cCaplinkListenerQueue::update() {
    DDON_STUB("sCaplinkManager::cCaplinkListenerQueue::update")
    /* stub */
}

__attribute__((weak)) void sCaplinkManager::cCaplinkListenerQueue::setErrorMsg() {
    DDON_STUB("sCaplinkManager::cCaplinkListenerQueue::setErrorMsg")
    /* stub */
}

MT_CTSTR sCaplinkManager::cIconUrl::getUrl() const {
    return &mUrl.mStr[0];
}

bool sCaplinkManager::cProfIconLoader::update() {
    if (sCaplinkManager::getInstance()->mIsConnection) {
        if (mHandle != 0) {
            if (mHandle <= 8u) {
                if ((sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) && (sHttpClient::getInstance()->mClientList[mHandle].getClient()->mRno != 8)) {
                    return false;
                }
                if (sHttpClient::getInstance()->mClientList[mHandle].mErrorCode == 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setCaplinkIcon(mpImage, mImageSize, mId);
                }
            }
            mHandle = 0;
            return true;
        } else {
            if (sCaplinkManager::getInstance()->mListener.mLength == 0) {
                if (sCaplinkManager::getInstance()->mUpdateFlag == 0) {
                    if (sCaplinkManager::getInstance()->mRnoMain == 16) {
                        mHandle = sHttpClient::getInstance()->reqDownloadPic(&mURL.mStr[0], &mpImage, &mImageSize);
                    }
                }
            }
            return false;
        }
    } else {
        if (mHandle <= 8u) {
            if (sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) {
                if (!sHttpClient::getInstance()->mClientList[mHandle].getClient()->isExecOpeningServerFlow()) {
                    sHttpClient::getInstance()->mClientList[mHandle].getClient()->abort();
                }
            }
        }
        if (mpImage != nullptr) {
            MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(mpImage);
            mpImage = nullptr;
        }
        mURL.mStr[0] = 0;
        mURL.mLength = 0;
        mImageSize = 0;
        mHandle = 0;
        return true;
    }
}

sCaplinkManager::~sCaplinkManager() {
    end(true);
    if (mFriendData != nullptr) {
        delete[] mFriendData;
        mFriendData = nullptr;
    }
    if (mFriendRecv != nullptr) {
        delete[] mFriendRecv;
        mFriendRecv = nullptr;
    }
}

void sCaplinkManager::end(bool isForce) {
    mIsConnection = false;
    if (!isForce) {
        if (mListener.mLength == 0) {
            if (mProfIconLoader.mLength == 0) {
                mUpdateFlag = 0;
                if (mpCaplink != nullptr) {
                    mpCaplink->wsClose();
                    mWebsocketListener.mIsConnected = false;
                    mWebsocketListener.mIsError = false;
                    mWebsocketListener.mIsRegistDevice = false;
                    mpCaplink->final();
                    if (mpCaplink != nullptr) {
                        delete mpCaplink;
                        mpCaplink = nullptr;
                    }
                }
                mIsLogin = false;
                mMyProfile.mUniqueId.mStr[0] = 0;
                mMyProfile.mUniqueId.mLength = 0;
                mNextNotifyTime.mTime = 0;
                mIsNoDispCOGError = false;
                mIsFirstBoot = true;
                mRnoMain = 0;
                mTimeCountRno = 0;
                mTimeoutTimer = 0.0f;
                mIsMaintenanceNow = false;
                mIsInfoFriendOnline = false;
                mIsInfoFriendRequest = false;
                mIsInfoFriendConsent = false;
                mIsInfoFriendModify = false;
                mIsInfoInvite = false;
                mIsInfoNewChat = false;
                mIsInfoMessage = false;
                mIsMaintenance = false;
            }
        }
    } else {
        mUpdateFlag = 0;
        if (mpCaplink != nullptr) {
            mpCaplink->wsClose();
            mWebsocketListener.mIsConnected = false;
            mWebsocketListener.mIsError = false;
            mWebsocketListener.mIsRegistDevice = false;
            mpCaplink->final();
            if (mpCaplink != nullptr) {
                delete mpCaplink;
                mpCaplink = nullptr;
            }
        }
        mIsLogin = false;
        mMyProfile.mUniqueId.mStr[0] = 0;
        mMyProfile.mUniqueId.mLength = 0;
        mNextNotifyTime.mTime = 0;
        mIsNoDispCOGError = false;
        mIsFirstBoot = true;
        mRnoMain = 0;
        mTimeCountRno = 0;
        mTimeoutTimer = 0.0f;
        mIsMaintenanceNow = false;
        mIsInfoFriendOnline = false;
        mIsInfoFriendRequest = false;
        mIsInfoFriendConsent = false;
        mIsInfoFriendModify = false;
        mIsInfoInvite = false;
        mIsInfoNewChat = false;
        mIsInfoMessage = false;
        mIsMaintenance = false;
    }
}

MtUI* sCaplinkManager::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sCaplinkManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sCaplinkManager::reset() {
}

void sCaplinkManager::move() {
    if (mpCaplink != nullptr) {
        mpCaplink->update();
        updateListener();
        updateWebsocket();
        switch (mRnoMain) {
        case RNO_MAIN_INIT:
            initData();
            mRnoMain = RNO_MAIN_WEBSOCKET;
            mRnoWebsocket = 0;
            break;
        case RNO_MAIN_WEBSOCKET:
            if (setupWebsocket()) {
                mRnoMain = !mIsFirstBoot ? RNO_MAIN_WAIT : RNO_MAIN_REQ_GET_IMAGE;
                mIsFirstBoot = false;
            }
            break;
        case RNO_MAIN_REQ_GET_IMAGE:
            if (setupProfIcon()) {
                mRnoMain = RNO_MAIN_REQ_GET_FIRST;
                mIsFirstUpdate = true;
            }
            break;
        case RNO_MAIN_REQ_GET_FIRST:
            mRnoMain = RNO_MAIN_WAIT;
            reqMyProf(false);
            reqContentListUpdate(false);
            reqFreeTagListUpdate(false);
            reqFriendListUpdate(false);
            reqFriendRecvUpdate(false);
            reqGroupChatListUpdate(false);
            break;
        case RNO_MAIN_GET_PROF: updateMyProf(); break;
        case RNO_MAIN_GET_CONTENT: updateContentList(); break;
        case RNO_MAIN_GET_FREE_TAG: updateFreeTagList(); break;
        case RNO_MAIN_GET_FRIEND: updateFriendList(); break;
        case RNO_MAIN_GET_FRIEND_CONTENT: updateFriendContent(); break;
        case RNO_MAIN_GET_FRIEND_FREE_TAG: updateFriendFreeTagList(); break;
        case RNO_MAIN_GET_FRIEND_RECEIVE: updateFriendRecv(); break;
        case RNO_MAIN_GET_FRIEND_INVITE_ENABLE: updateFriendInviteEnable(); break;
        case RNO_MAIN_GET_CHAT_GROUP: updateGroupChatList(); break;
        case RNO_MAIN_GET_NOTIFY_DETAIL: updateNotifyDetail(); break;
        case RNO_MAIN_GET_CHAT_LIST: updateChatList(); break;
        case RNO_MAIN_WAIT:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
                end(false);
            } else {
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime() >= mNextNotifyTime) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
                        notify();
                    } else {
                        mNextNotifyTime = MtTime(static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime().getTime() + 600);
                    }
                }
                if (mUpdateFlag != 0 && mListener.length() == 0) {
                    reqNextUpdate();
                }
            }
            break;
        case RNO_MAIN_NOTIFY_WAIT:
            updateNotify();
            break;
        }
    }
    updateProfIcon();
    if (mIsConnection) {
        switch (mTimeCountRno) {
        default:
            if (mListener.length() != 0 || mProfIconLoader.length() != 0) {
                mTimeCountRno = 1;
                mTimeoutTimer = 0.0f;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (isDispErrorDialog()) {
                mTimeCountRno = 100;
            } else if (mRnoMain == RNO_MAIN_WAIT && mListener.length() == 0 && mProfIconLoader.length() == 0) {
                mTimeCountRno++;
            } else {
                if (mTimeoutTimer >= sMain::getInstance()->getFps() * 30.0f) {
                    mIsConnection = false;
                } else {
                    mTimeoutTimer += sMain::getInstance()->getDeltaTime();
                    if (mTimeoutTimer >= sMain::getInstance()->getFps() * 2.0f) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
                    }
                }
                mTimeCountRno = 1;
            }
            break;
        case 100:
            if (!isDispErrorDialog()) {
                mTimeCountRno = 0;
            }
            break;
        }
    }
}

void sCaplinkManager::updateListener() {
    for (u32 i = 0; i < mListener.length(); i++) {
        mListener[i]->update();
    }
    for (s32 i = mListener.length() - 1; i >= 0; i--) {
        if (mListener[i]->isEnd()) {
            mListener.erase(i);
        }
    }
}

bool sCaplinkManager::setupWebsocket() {
    enum { RNO_INIT, RNO_FIRST_CLOSE, RNO_FIRST_CLOSE_WAIT, RNO_GET_SERVER_REQ, RNO_GET_SERVER_WAIT, RNO_CONNECT_SERVER_REQ, RNO_HANDSHAKE_WAIT, RNO_CONNECT_SERVER_WAIT, RNO_CLOSE, RNO_CLOSE_WAIT, RNO_END };
    switch (mRnoWebsocket) {
    case RNO_INIT:
        mRnoWebsocket = RNO_GET_SERVER_REQ;
        if (mpCaplink->wsGetState() == cWebsocketClient::WS_STATE_FATAL || mWebsocketListener.isConnected()) {
            mRnoWebsocket = RNO_FIRST_CLOSE;
        }
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
            mRnoWebsocket = RNO_END;
        }
        break;
    case RNO_FIRST_CLOSE:
        mpCaplink->wsClose();
        mRnoWebsocket = RNO_FIRST_CLOSE_WAIT;
        break;
    case RNO_FIRST_CLOSE_WAIT:
        if (mpCaplink->wsGetState() == cWebsocketClient::WS_STATE_NONE) {
            mRnoWebsocket = RNO_GET_SERVER_REQ;
        } else if (mpCaplink->wsGetState() == cWebsocketClient::WS_STATE_FATAL) {
            mRnoWebsocket = RNO_END;
        }
        break;
    case RNO_GET_SERVER_REQ:
        mConnectWebsocketServerNo = 0;
        mWebsocketServerList.clear(true);
        websocketServerListGet();
        mRnoWebsocket = RNO_GET_SERVER_WAIT;
        break;
    case RNO_GET_SERVER_WAIT:
        if (mWebsocketServerListGetAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || mWebsocketServerListGetAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mRnoWebsocket = RNO_END;
        } else if (mWebsocketServerListGetAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            for (u32 i = 0; i < mWebsocketServerListGetAns.getWebsocketServerInfoCount(); i++) {
                nCaplink::cWebsocketServerInfo* pInfo = mWebsocketServerListGetAns.getWebsocketServerInfo(i);
                if (pInfo != nullptr) {
                    mWebsocketServerList.add(pInfo);
                }
            }
            struct stServerSort {
                static bool sort(const nCaplink::cWebsocketServerInfo* a, const nCaplink::cWebsocketServerInfo* b, u32) {
                    if (a->getLoadaverage() == b->getLoadaverage()) {
                        return a->getConnections() > b->getConnections();
                    }
                    return a->getLoadaverage() > b->getLoadaverage();
                }
            };
            mWebsocketServerList.sort(stServerSort::sort, 0);
            mRnoWebsocket = RNO_CONNECT_SERVER_REQ;
        }
        break;
    case RNO_CONNECT_SERVER_REQ:
        mRnoWebsocket = RNO_END;
        if (mConnectWebsocketServerNo < mWebsocketServerList.length()) {
            const nCaplink::cWebsocketServerInfo* pInfo = mWebsocketServerList[mConnectWebsocketServerNo++];
            if (pInfo != nullptr) {
                MtString url;
                url.format("ws://%s:%d/%s", pInfo->getHostname(), pInfo->getPort(), pInfo->getPath());
                mWebsocketListener.resetFlag();
                mpCaplink->wsInit();
                if (mpCaplink->wsSetup(url.ptr(), &mWebsocketListener)) {
                    mRnoWebsocket = RNO_HANDSHAKE_WAIT;
                } else {
                    mRnoWebsocket = RNO_CLOSE;
                }
            }
        }
        break;
    case RNO_HANDSHAKE_WAIT:
        if (mWebsocketListener.isRegistDevice()) {
            mWebsocketListener.offRegistDevice();
            mRnoWebsocket = RNO_CLOSE;
        } else {
            switch (mpCaplink->wsGetState()) {
            case cWebsocketClient::WS_STATE_NORMAL:
                if (mpCaplink->wsRegistDevice()) {
                    mRnoWebsocket = RNO_CONNECT_SERVER_WAIT;
                }
                break;
            case cWebsocketClient::WS_STATE_FATAL:
                mRnoWebsocket = RNO_CLOSE;
                break;
            }
        }
        break;
    case RNO_CONNECT_SERVER_WAIT:
        if (mWebsocketListener.isRegistDevice()) {
            mWebsocketListener.offRegistDevice();
            mRnoWebsocket = RNO_CLOSE;
        } else if (mWebsocketListener.isConnected()) {
            mWebsocketServerList.clear(true);
            mWebsocketServerListGetAns.init();
            mRnoWebsocket = RNO_END;
        } else if (mWebsocketListener.isError()) {
            mRnoWebsocket = RNO_CLOSE;
        }
        break;
    case RNO_CLOSE:
        mpCaplink->wsClose();
        mRnoWebsocket = RNO_CLOSE_WAIT;
        break;
    case RNO_CLOSE_WAIT:
        if (mpCaplink->wsGetState() == cWebsocketClient::WS_STATE_NONE) {
            mRnoWebsocket = RNO_CONNECT_SERVER_REQ;
        } else if (mpCaplink->wsGetState() == cWebsocketClient::WS_STATE_FATAL) {
            mRnoWebsocket = RNO_END;
        }
        break;
    case RNO_END:
        return true;
    }
    return false;
}

bool sCaplinkManager::setupProfIcon() {
    enum { RNO_INIT = 0, RNO_REQ = 1, RNO_REQ_WAIT = 2, RNO_END = 3 };
    switch (mRnoProfIcon) {
    case RNO_INIT: {
        mUpdateOffset = 0;
        mUpdateCount = 100;
        mRnoProfIcon = RNO_REQ;
        break;
    }
    case RNO_REQ: {
        sCaplinkManager::getInstance()->resourcePresetListGet(0, mUpdateOffset, mUpdateCount);
        mRnoProfIcon = RNO_REQ_WAIT;
        break;
    }
    case RNO_REQ_WAIT: {
        if (mResourcePresetListGetAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || mResourcePresetListGetAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mRnoProfIcon = RNO_END;
        } else if (mResourcePresetListGetAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            mRnoProfIcon = RNO_END;
            const u32 receive_num = mResourcePresetListGetAns.getCount();
            for (u32 i = 0; i < receive_num; i++) {
                nCaplink::cResourceInfo* pInfo = mResourcePresetListGetAns.getResourceInfo(i);
                if (pInfo != nullptr && pInfo->mAlive != 0) {
                    const s32 id = pInfo->getResourceId();
                    const s32 category = pInfo->getResourceCategoryId();
                    const s32 type = pInfo->getResourceType();
                    if (category == 6 && type == 11) {
                        mProfIconNum++;
                        addIconUrl(id, category, type, pInfo->getResourceUrl());
                    } else if (type == 81) {
                        addIconUrl(id, category, type, pInfo->getResourceUrl());
                    }
                }
            }
            if (mUpdateOffset + mUpdateCount <= static_cast<u32>(mResourcePresetListGetAns.mTotal)) {
                mUpdateOffset = mUpdateOffset + mUpdateCount;
                mRnoProfIcon = RNO_REQ;
            }
        }
        break;
    }
    default: {
        mResourcePresetListGetAns.init();
        return true;
    }
    }
    return false;
}

void sCaplinkManager::reqFreeTagListUpdate(bool isDispError) {
    setReqFlag(2u, isDispError);
}

void sCaplinkManager::reqFriendListUpdate(bool isDispError) {
    setReqFlag(3u, isDispError);
}

void sCaplinkManager::reqFriendRecvUpdate(bool isDispError) {
    setReqFlag(6u, isDispError);
}

void sCaplinkManager::reqGroupChatListUpdate(bool isDispError) {
    setReqFlag(8u, isDispError);
}

__attribute__((weak)) void sCaplinkManager::updateMyProf() {
    DDON_STUB("sCaplinkManager::updateMyProf")
    /* stub */
}

void sCaplinkManager::updateContentList() {
    enum
    {
        RNO_REQ = 0,
        RNO_REQ_WAIT = 1,
        RNO_END = 2,
    };
    cAutoCriticalSection(this);
    switch (mRnoUpdate) {
    case RNO_REQ:
        setReqDispError(REQ_FLAG_GET_CONTENT);
        contentListGet(mUpdateOffset, 100);
        mRnoUpdate = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (mContentListGetAns.getStatus()) {
        case nCaplink::ContextListener::STATUS_FINISH: {
            const u32 receive_num = mContentListGetAns.getContentCount();
            for (u32 i = 0; i < receive_num; i++) {
                const nCaplink::cContentInfo* pInfo = mContentListGetAns.getContentInfo(i);
                if (pInfo != nullptr) {
                    const u32 index = getContentIndex(pInfo->getCotentId());
                    if (pInfo->getAlive() != 0) {
                        cContentData* pData = nullptr;
                        if (index < mContentData.length()) {
                            pData = mContentData[index];
                        } else {
                            pData = new (16u) cContentData;
                            mContentData.add(pData);
                        }
                        if (pData != nullptr) {
                            snprintf(pData->mContentId, sizeof(pData->mContentId), "%s", pInfo->getCotentId());
                            snprintf(pData->mContentName, sizeof(pData->mContentName), "%s", pInfo->getContentName());
                            snprintf(pData->mTagName, sizeof(pData->mTagName), "%s", pInfo->getTagName());
                            pData->mTagId = pInfo->getTagId();
                        }
                    } else {
                        if (index < mContentData.length()) {
                            mContentData.erase(index);
                        }
                    }
                }
                mUpdateOffset++;
            }
            if (receive_num != 0 && mUpdateOffset < mContentListGetAns.getContentTotal()) {
                mRnoUpdate = RNO_REQ;
                break;
            }
            struct stContentSort {
                static bool sort(const cContentData* pA, const cContentData* pB, u32 param) {
                    return pA->mTagId > pB->mTagId;
                }
            };
            mContentData.sort(stContentSort::sort, 0);
        }
        case nCaplink::ContextListener::STATUS_NONE:
        case nCaplink::ContextListener::STATUS_ERROR:
            mRnoUpdate = RNO_END;
            break;
        }
        break;
    case RNO_END:
        mContentListGetAns.init();
        endReqFlag(REQ_FLAG_GET_CONTENT);
        break;
    }
}

__attribute__((weak)) void sCaplinkManager::updateFreeTagList() {
    DDON_STUB("sCaplinkManager::updateFreeTagList")
    /* stub */
}

void sCaplinkManager::updateFriendList() {
    enum
    {
        RNO_REQ = 0,
        RNO_REQ_WAIT = 1,
        RNO_END = 2,
    };
    cAutoCriticalSection(this);
    switch (mRnoUpdate) {
    case RNO_REQ:
        setReqDispError(REQ_FLAG_GET_FRIEND);
        friendListGet(mUpdateOffset, 10);
        mRnoUpdate = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (mFriendListGetAns.getStatus()) {
        case nCaplink::ContextListener::STATUS_FINISH: {
            const u32 receive_num = mFriendListGetAns.getFriendCount();
            for (u32 i = 0; i < receive_num; i++) {
                const nCaplink::cFriendInfo* pInfo = mFriendListGetAns.getFriendInfo(i);
                if (pInfo != nullptr) {
                    const u32 index = getFriendIndex(pInfo->getUniqueId());
                    if (pInfo->getAlive() != 0) {
                        cFriendData* pData = nullptr;
                        if (index < CAPLINK_FRIEND_MAX) {
                            pData = &mFriendData[index];
                        } else if (mFriendNum < CAPLINK_FRIEND_MAX) {
                            pData = &mFriendData[mFriendNum++];
                            pData->reset();
                            reqFriendContentUpdate(isReqDispError(REQ_FLAG_GET_FRIEND));
                            reqFriendFreeTagListUpdate(isReqDispError(REQ_FLAG_GET_FRIEND));
                            reqFriendInviteEnableUpdate(isReqDispError(REQ_FLAG_GET_FRIEND));
                        }
                        if (pData != nullptr) {
                            snprintf(pData->mUniqueId, sizeof(pData->mUniqueId), "%s", pInfo->getUniqueId());
                            snprintf(pData->mName, sizeof(pData->mName), "%s", pInfo->getNickname());
                            pData->mAccordAt = pInfo->getAccordAt();
                            pData->mPrivacy = pInfo->getPrivacy();
                            pData->mAttribute = pInfo->getAttribute();
                            MT_CTSTR icon_url = pInfo->getIconNormalUrl();
                            pData->mIconIndex = getIconIndex(icon_url);
                        }
                    } else {
                        if (index < CAPLINK_FRIEND_MAX) {
                            for (u32 i = index + 1; i < CAPLINK_FRIEND_MAX; i++) {
                                memcpy(&mFriendData[i - 1], &mFriendData[i], sizeof(cFriendData));
                            }
                            mFriendNum--;
                        }
                    }
                }
                mUpdateOffset++;
            }
            if (receive_num != 0 && mUpdateOffset < mFriendListGetAns.getFriendTotal()) {
                mRnoUpdate = RNO_REQ;
                break;
            }
        }
        case nCaplink::ContextListener::STATUS_NONE:
        case nCaplink::ContextListener::STATUS_ERROR:
            mRnoUpdate = RNO_END;
            break;
        }
        break;
    case RNO_END:
        mFriendListGetAns.init();
        endReqFlag(REQ_FLAG_GET_FRIEND);
        break;
    }
}

__attribute__((weak)) void sCaplinkManager::updateFriendContent() {
    DDON_STUB("sCaplinkManager::updateFriendContent")
    /* stub */
}

__attribute__((weak)) void sCaplinkManager::updateFriendFreeTagList() {
    DDON_STUB("sCaplinkManager::updateFriendFreeTagList")
    /* stub */
}

__attribute__((weak)) void sCaplinkManager::updateFriendRecv() {
    DDON_STUB("sCaplinkManager::updateFriendRecv")
    /* stub */
}

void sCaplinkManager::updateFriendInviteEnable() {
    enum { RNO_INIT = 0, RNO_REQ = 1, RNO_REQ_WAIT = 2, RNO_END = 3 };
    { cAutoCriticalSection lock(this); }
    switch (mRnoUpdate) {
    case RNO_INIT:
        for (u32 i = 0; i < CAPLINK_FRIEND_MAX; i++) {
            mFriendData[i].setFlag(cFriendData::FLAG_INVITE_ENABLE, false);
        }
        mRnoUpdate = RNO_REQ;
        break;
    case RNO_REQ:
        setReqDispError(REQ_FLAG_GET_FRIEND_INVITE_ENABLE);
        contentInviteAvailableListGet(mUpdateOffset, 100);
        mRnoUpdate = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        if (mContentInviteAvailableListGetAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            const u32 receive_num = mContentInviteAvailableListGetAns.getContentInviteAvailableUserCount();
            for (u32 i = 0; i < receive_num; i++) {
                const nCaplink::cContentInviteAvailableUserInfo* pInfo = mContentInviteAvailableListGetAns.getContentInviteAvailableUserInfo(i);
                if (pInfo != nullptr) {
                    const u32 index = getFriendIndex(pInfo->getUniqueId());
                    if (index < CAPLINK_FRIEND_MAX) {
                        mFriendData[index].setFlag(cFriendData::FLAG_INVITE_ENABLE, true);
                    }
                }
                mUpdateOffset++;
            }
            if (receive_num != 0 && mUpdateOffset < mContentInviteAvailableListGetAns.mTotal) {
                mRnoUpdate = RNO_REQ;
            } else {
                mRnoUpdate = RNO_END;
            }
        } else if (mContentInviteAvailableListGetAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || mContentInviteAvailableListGetAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mRnoUpdate = RNO_END;
        }
        break;
    case RNO_END:
        mContentInviteAvailableListGetAns.init();
        endReqFlag(REQ_FLAG_GET_FRIEND_INVITE_ENABLE);
        break;
    }
}

void sCaplinkManager::updateGroupChatList() {
    enum
    {
        RNO_REQ = 0,
        RNO_REQ_WAIT = 1,
        RNO_END = 2,
    };
    cAutoCriticalSection(this);
    switch (mRnoUpdate) {
    case RNO_REQ:
        setReqDispError(REQ_FLAG_GET_CHAT_GROUP);
        chatGroupListGet(mUpdateOffset, 30);
        mRnoUpdate = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (mChatGroupListGetAns.getStatus()) {
        case nCaplink::ContextListener::STATUS_FINISH: {
            const u32 receive_num = mChatGroupListGetAns.getChatGroupCount();
            for (u32 i = 0; i < receive_num; i++) {
                const nCaplink::cChatGroupInfo* pInfo = mChatGroupListGetAns.getChatGroupInfo(i);
                if (pInfo != nullptr) {
                    const u32 index = getGroupChatIndex(pInfo->getIdType(), pInfo->getId());
                    if (pInfo->getVisible() != 0) {
                        cGroupChatData* pData = nullptr;
                        if (index < mGroupChatData.length()) {
                            pData = mGroupChatData[index];
                        } else {
                            pData = new (16u) cGroupChatData;
                            mGroupChatData.add(pData);
                        }
                        if (pData != nullptr) {
                            snprintf(pData->mId, sizeof(pData->mId), "%s", pInfo->getId());
                            snprintf(pData->mGroupName, sizeof(pData->mGroupName), "%s", pInfo->getGroupName());
                            snprintf(pData->mOwnerUniqueId, sizeof(pData->mOwnerUniqueId), "%s", pInfo->getOwnerUniqueId());
                            snprintf(pData->mOwnerNickname, sizeof(pData->mOwnerNickname), "%s", pInfo->getOwnerNickname());
                            pData->mOwnerIconIndex = getIconIndex(pInfo->getOwnerIcon());
                            pData->mUpdatedAt = pInfo->getUpdatedAt();
                            pData->mGroupSkinId = pInfo->getGroupSkinId();
                            pData->mLastChatId = pInfo->getLastChatId();
                            pData->mReadChatId = pInfo->getReadChatId();
                            pData->mMemberTotal = pInfo->getMemberTotal();
                            pData->mIdType = pInfo->getIdType();
                            pData->mStatus = pInfo->getStatus();
                            if (mIsFirstUpdate && !mIsInfoNewChat && pData->mStatus == 1 && pData->mReadChatId < pData->mLastChatId) {
                                static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_NEW_CHAT, nullptr, nullptr);
                                mIsInfoNewChat = true;
                            }
                        }
                    } else {
                        if (index < mGroupChatData.length()) {
                            mGroupChatData.erase(index);
                        }
                    }
                }
                mUpdateOffset++;
            }
            if (receive_num != 0 && mUpdateOffset < mChatGroupListGetAns.getChatGroupTotal()) {
                mRnoUpdate = RNO_REQ;
                break;
            }
            struct stGroupSort {
                static bool sort(const cGroupChatData* pA, const cGroupChatData* pB, u32 param) {
                    return pA->mUpdatedAt.getSortVal() < pB->mUpdatedAt.getSortVal();
                }
            };
            mGroupChatData.sort(stGroupSort::sort, 0);
        }
        case nCaplink::ContextListener::STATUS_NONE:
        case nCaplink::ContextListener::STATUS_ERROR:
            mRnoUpdate = RNO_END;
            break;
        }
        break;
    case RNO_END:
        mChatGroupListGetAns.init();
        endReqFlag(REQ_FLAG_GET_CHAT_GROUP);
        break;
    }
}

void sCaplinkManager::updateNotifyDetail() {
    enum { RNO_REQ = 0, RNO_REQ_WAIT = 1, RNO_REQ_READ = 2, RNO_REQ_READ_WAIT = 3, RNO_END = 4 };
    { cAutoCriticalSection lock(this); }
    switch (mRnoUpdate) {
    case RNO_REQ:
        setReqDispError(REQ_FLAG_GET_NOTIFY_DETAIL);
        notifyAppListGet(mUpdateOffset, 100);
        mRnoUpdate = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        if (mNotifyAppListGetAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            mUpdateCount = 0;
            mRnoUpdate = RNO_REQ_READ;
        } else if (mNotifyAppListGetAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || mNotifyAppListGetAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mRnoUpdate = RNO_END;
        }
        break;
    case RNO_REQ_READ: {
        const u32 receive_num = mNotifyAppListGetAns.getNotifyAppCount();
        if (mUpdateCount < receive_num) {
            const nCaplink::cNotifyAppInfo* pInfo = mNotifyAppListGetAns.getNotifyAppInfo(mUpdateCount);
            if (pInfo != nullptr) {
                bool isRead = true;
                switch (pInfo->getNotifyType()) {
                case 101: {
                    MtString msg;
                    msg.format(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgInfomation(), 53), pInfo->getNickname());
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_INVITE, msg.ptr(), nullptr, nullptr, false);
                    mIsInfoInvite = true;
                    break;
                }
                case 102:
                    if (!mIsInfoMessage) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_MESSAGE, nullptr, nullptr);
                        mIsInfoMessage = true;
                    }
                    break;
                case 301:
                    if (!mIsInfoFriendRequest) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_FRIEND_REQUEST, nullptr, nullptr);
                        mIsInfoFriendRequest = true;
                    }
                    break;
                case 302: {
                    MtString msg;
                    msg.format(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgInfomation(), 55), pInfo->getNickname());
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_FRIEND_CONSENT, msg.ptr(), nullptr, nullptr, false);
                    mIsInfoFriendConsent = true;
                    break;
                }
                case 201:
                case 203:
                    if (!mIsInfoFriendModify) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_FRIEND_MODIFY, nullptr, nullptr);
                        mIsInfoFriendModify = true;
                    }
                    break;
                default:
                    isRead = false;
                    break;
                }
                if (isRead) {
                    setReqDispError(REQ_FLAG_GET_NOTIFY_DETAIL);
                    notifyAppRead(pInfo->getNotifyId());
                    mRnoUpdate = RNO_REQ_READ_WAIT;
                }
            }
            mUpdateCount++;
            mUpdateOffset++;
        } else if (receive_num != 0 && mUpdateOffset < static_cast<u32>(mNotifyAppListGetAns.mTotal)) {
            mRnoUpdate = RNO_REQ;
        } else {
            mRnoUpdate = RNO_END;
        }
        break;
    }
    case RNO_REQ_READ_WAIT:
        if (mNotifyAppReadAns.getStatus() == nCaplink::ContextListener::STATUS_FINISH) {
            mRnoUpdate = RNO_REQ_READ;
        } else if (mNotifyAppReadAns.getStatus() == nCaplink::ContextListener::STATUS_NONE || mNotifyAppReadAns.getStatus() == nCaplink::ContextListener::STATUS_ERROR) {
            mRnoUpdate = RNO_END;
        }
        break;
    case RNO_END:
        mNotifyAppListGetAns.init();
        mNotifyAppReadAns.init();
        endReqFlag(REQ_FLAG_GET_NOTIFY_DETAIL);
        break;
    }
}

__attribute__((weak)) void sCaplinkManager::updateChatList() {
    DDON_STUB("sCaplinkManager::updateChatList")
    /* stub */
}

void sCaplinkManager::notify() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyAns.nCaplink::ContextListener::init();
            mNotifyAns.mContentTotal = 0;
            mNotifyAns.mContentUpdate = 0;
            mNotifyAns.mResourcePresetTotal = 0;
            mNotifyAns.mResourcePresetUpdate = 0;
            mNotifyAns.mProfileUpdate = 0;
            mNotifyAns.mStampUpdate = 0;
            mNotifyAns.mStampTotal = 0;
            mNotifyAns.mLastPostId = 0;
            mNotifyAns.mAppNotifyTotal = 0;
            mNotifyAns.mTagTotal = 0;
            mNotifyAns.mContentInviteTotal = 0;
            mNotifyAns.mFriendTagFreeTotal = 0;
            mNotifyAns.mFriendRequestReceiveTotal = 0;
            mNotifyAns.mFriendTotal = 0;
            mNotifyAns.mFriendTagContentTotal = 0;
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotify(static_cast<nCaplink::ContextListener*>(&mNotifyAns), &mDateFriendList.mStr[0], &mDateFriendContentTagList.mStr[0], &mDateFriendFreeTag.mStr[0], &mDateFriendRecv.mStr[0], &mDateTag.mStr[0], &mDateContentInvite.mStr[0], &mDateStamp.mStr[0], &mDateContentList.mStr[0], &mDatePresetResource.mStr[0], &mDateChatGroupList.mStr[0])) {
                    mIsNoDispError = true;
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyAns), &::sCaplinkManager::notifyCallback);
                    mRnoMain = 17;
                }
            }
        } else {
            mNotifyAns.nCaplink::ContextListener::init();
            mNotifyAns.mContentTotal = 0;
            mNotifyAns.mContentUpdate = 0;
            mNotifyAns.mResourcePresetTotal = 0;
            mNotifyAns.mResourcePresetUpdate = 0;
            mNotifyAns.mProfileUpdate = 0;
            mNotifyAns.mStampUpdate = 0;
            mNotifyAns.mStampTotal = 0;
            mNotifyAns.mLastPostId = 0;
            mNotifyAns.mAppNotifyTotal = 0;
            mNotifyAns.mTagTotal = 0;
            mNotifyAns.mContentInviteTotal = 0;
            mNotifyAns.mFriendTagFreeTotal = 0;
            mNotifyAns.mFriendRequestReceiveTotal = 0;
            mNotifyAns.mFriendTotal = 0;
            mNotifyAns.mFriendTagContentTotal = 0;
            mNotifyAns.mStatus = 3;
        }
    } else {
        mNotifyAns.nCaplink::ContextListener::init();
        mNotifyAns.mContentTotal = 0;
        mNotifyAns.mContentUpdate = 0;
        mNotifyAns.mResourcePresetTotal = 0;
        mNotifyAns.mResourcePresetUpdate = 0;
        mNotifyAns.mProfileUpdate = 0;
        mNotifyAns.mStampUpdate = 0;
        mNotifyAns.mStampTotal = 0;
        mNotifyAns.mLastPostId = 0;
        mNotifyAns.mAppNotifyTotal = 0;
        mNotifyAns.mTagTotal = 0;
        mNotifyAns.mContentInviteTotal = 0;
        mNotifyAns.mFriendTagFreeTotal = 0;
        mNotifyAns.mFriendRequestReceiveTotal = 0;
        mNotifyAns.mFriendTotal = 0;
        mNotifyAns.mFriendTagContentTotal = 0;
        mNotifyAns.mStatus = 3;
    }
}

void sCaplinkManager::reqNextUpdate() {
    static const u32 rno_main[REQ_FLAG_NUM] = {
        RNO_MAIN_GET_PROF,
        RNO_MAIN_GET_CONTENT,
        RNO_MAIN_GET_FREE_TAG,
        RNO_MAIN_GET_FRIEND,
        RNO_MAIN_GET_FRIEND_CONTENT,
        RNO_MAIN_GET_FRIEND_FREE_TAG,
        RNO_MAIN_GET_FRIEND_RECEIVE,
        RNO_MAIN_GET_FRIEND_INVITE_ENABLE,
        RNO_MAIN_GET_CHAT_GROUP,
        RNO_MAIN_GET_NOTIFY_DETAIL,
        RNO_MAIN_GET_CHAT_LIST,
    };
    for (u32 i = 0; i < REQ_FLAG_NUM; i++) {
        if (mUpdateFlag & (1 << i)) {
            saveDate();
            mRnoUpdate = 0;
            mUpdateOffset = 0;
            mUpdateCount = 0;
            mRnoMain = rno_main[i];
            break;
        }
    }
}

bool sCaplinkManager::isDispErrorDialog() {
    if (mListener.mLength != 0) {
        u32 i = 0;
        do {
            if (!static_cast<sCaplinkManager::cCaplinkListenerQueue*>(mListener.getBuffer()[static_cast<int>(i)])->isDispError()) {
                return true;
            }
            i += 1u;
        } while (i < mListener.mLength);
    }
    return false;
}

void sCaplinkManager::init() {
    if (mpCaplink == nullptr) {
        mpCaplink = new (16u) nCaplink::Object;
        mpCaplink->init(getContentId(), getApiVersion(), "0.0.0", getFrontUrls(), getFrontUrl(), getFrontPath());
    }
}

MT_CTSTR sCaplinkManager::getContentId() {
    return "DDO";
}

MT_CTSTR sCaplinkManager::getHpUrl() {
    const nLoginSession::CPacket_L2C_GET_LOGIN_SETTING_RES* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getGetGameSettingPacket();
    for (u32 i = 0; i < t0->m_LoginSetting.m_UrlInfoList.length(); i++) {
        const CDataURLInfo* t1 = t0->m_LoginSetting.m_UrlInfoList[i];
        if (t1 != nullptr && t1->m_unType == 16) {
            return t1->m_wstrUrl.value != nullptr ? reinterpret_cast<const char*>(t1->m_wstrUrl.value->str) : "";
        }
    }
    return "";
}

void sCaplinkManager::addListener(nCaplink::ContextListener* pListener, sCaplinkManager::CALLBACK_FUNC pCallback) {
    mListener.add(new (16u) cCaplinkListenerQueue(pListener, pCallback, mIsNoDispError));
    mIsNoDispError = false;
}

const sCaplinkManager::cIconUrl* sCaplinkManager::getIconUrlFromIndex(u32 index) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (index < mIconUrl.mLength) {
        return static_cast<const cIconUrl*>(mIconUrl.getBuffer()[static_cast<int>(index)]);
    } else {
        return nullptr;
    }
}

void sCaplinkManager::addIconUrl(s32 id, s16 category, s16 type, MT_CTSTR url) {
    if (url == nullptr || *url == 0) {
        return;
    }
    cAutoCriticalSection(this);
    for (u32 i = 0; i < mIconUrl.length(); i++) {
        cIconUrl* pUrl = mIconUrl[i];
        if (pUrl != nullptr) {
            if (pUrl->mUrl.length() == 0) {
                pUrl->set(id, category, type, url);
                return;
            }
            if (pUrl->isSame(url)) {
                return;
            }
        }
    }
    mIconUrl.add(new (16u) cIconUrl(id, category, type, url));
}

u32 sCaplinkManager::getIconIndex(MT_CTSTR url) {
    cSystem::cAutoCriticalSection(this);
    u32 unknown_icon_index = 0xffffffff;
    for (u32 i = 0; i < mIconUrl.length(); i++) {
        cIconUrl* pUrl = mIconUrl[i];
        if (pUrl->isSame(url)) {
            return i;
        }
        if (pUrl->mId == 11000609) {
            unknown_icon_index = i;
        }
    }
    if (unknown_icon_index == 0xffffffff) {
        return 0xff;
    }
    return unknown_icon_index;
}

void sCaplinkManager::loadProfIcon(s32 id, MT_CTSTR url) {
    if (url == nullptr || url[0] == 0) {
        return;
    }
    cAutoCriticalSection(this);
    bool isFind = false;
    for (u32 i = 0; i < mProfIconLoader.length(); i++) {
        if (mProfIconLoader[i]->mId == id) {
            isFind = true;
            break;
        }
    }
    if (!isFind) {
        mProfIconLoader.add(new (16u) cProfIconLoader(id, url));
    }
}

bool sCaplinkManager::isLoadingProfIcon(s32 id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (mProfIconLoader.mLength == 0) {
        return false;
    }
    u32 i = 0;
    do {
        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mProfIconLoader.getBuffer()[static_cast<int>(i)]) + 288)) == static_cast<unsigned int>(id)) {
            return true;
        }
        i += 1u;
    } while (i < mProfIconLoader.mLength);
    return false;
}

void sCaplinkManager::resourcePresetListGet(s8 resource_type, s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mResourcePresetListGetAns.init();
    } else {
        mResourcePresetListGetAns.init();
        mResourcePresetListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    count = (count < 100) ? count : 100;
    if (mpCaplink->reqResourcePresetListGet(&mResourcePresetListGetAns, resource_type, offset, count)) {
        addListener(&mResourcePresetListGetAns, &sCaplinkManager::resourcePresetListGetCallback);
    }
}

void sCaplinkManager::resetDate() {
    cAutoCriticalSection(this);
    mDateFriendList = "1970-01-01 00:00:00";
    mDateFriendContentTagList = "1970-01-01 00:00:00";
    mDateFriendRecv = "1970-01-01 00:00:00";
    mDateFriendFreeTag = "1970-01-01 00:00:00";
    mDateTag = "1970-01-01 00:00:00";
    mDateContentList = "1970-01-01 00:00:00";
    mDateContentInvite = "1970-01-01 00:00:00";
    mDateStamp = "1970-01-01 00:00:00";
    mDatePresetResource = "1970-01-01 00:00:00";
    mDateProfile = "1970-01-01 00:00:00";
    mDateChatGroupList = "1970-01-01 00:00:00";
}

void sCaplinkManager::resetList() {
    cAutoCriticalSection(this);
    static_cast<sGUIExt*>(sGUI::getInstance())->deleteCaplinkIcon();
    mRnoProfIcon = 0;
    for (u32 i = 0; i < CAPLINK_FRIEND_MAX; ++i) {
        mFriendData[i].reset();
    }
    for (u32 i = 0; i < CAPLINK_FREE_TAG_MAX; ++i) {
        mFreeTag[i].reset();
    }
    for (u32 i = 0; i < CAPLINK_FRIEND_RECV_MAX; ++i) {
        mFriendRecv[i].reset();
    }
    mContentData.deleteAll(true);
    mGroupChatData.deleteAll(true);
    mFriendNum = 0;
    mFreeTagNum = 0;
    mIsDispNoneTag = true;
    mFriendRecvNum = 0;
    mIsDispNoneContent = true;
    mFreeTagDisp |= 1023u;
    mFriendAttrDisp = 6;
    mRnoUpdate = 0;
}

void sCaplinkManager::resetFriendList() {
    cAutoCriticalSection(this);
    mDateFriendList = "1970-01-01 00:00:00";
    mDateFriendContentTagList = "1970-01-01 00:00:00";
    mDateFriendFreeTag = "1970-01-01 00:00:00";
    mDateFriendRecv = "1970-01-01 00:00:00";
    mDateContentInvite = "1970-01-01 00:00:00";
    for (u32 i = 0; i < CAPLINK_FRIEND_MAX; ++i) {
        mFriendData[i].reset();
    }
    for (u32 i = 0; i < CAPLINK_FRIEND_RECV_MAX; ++i) {
        mFriendRecv[i].reset();
    }
    mFriendNum = 0;
    mFriendRecvNum = 0;
}

void sCaplinkManager::setReqFlag(u32 flag, bool isDispError) {
    if (flag >= REQ_FLAG_NUM) {
        return;
    }
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        return;
    }
    cAutoCriticalSection(this);
    const bool isReq = mUpdateFlag != 0;
    mUpdateFlag |= 1 << flag;
    if (isDispError) {
        mUpdateDispError |= 1 << flag;
    }
    if (!isReq) {
        reqNextUpdate();
    }
}

void sCaplinkManager::reqFriendContentUpdate(bool isDispError) {
    setReqFlag(4u, isDispError);
}

void sCaplinkManager::reqFriendFreeTagListUpdate(bool isDispError) {
    setReqFlag(5u, isDispError);
}

void sCaplinkManager::reqFriendInviteEnableUpdate(bool isDispError) {
    setReqFlag(7u, isDispError);
}

void sCaplinkManager::userProfileGet(MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            memset(static_cast<void*>(&mUserProfileGetAns.mUserProfile), 0, 1704ul);
            mUserProfileGetAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqUserProfileGet(static_cast<nCaplink::ContextListener*>(&mUserProfileGetAns), unique_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mUserProfileGetAns), &::sCaplinkManager::userProfileGetCallback);
                        if (unique_id != (&mMyProfile.mUniqueId.mStr[0])) {
                            mIsReqMyProfile = strcmp(&mMyProfile.mUniqueId.mStr[0], unique_id) == 0;
                        } else {
                            mIsReqMyProfile = true;
                        }
                    }
                }
            }
        } else {
            memset(static_cast<void*>(&mUserProfileGetAns.mUserProfile), 0, 1704ul);
            mUserProfileGetAns.nCaplink::ContextListener::init();
            mUserProfileGetAns.mStatus = 3;
        }
    } else {
        memset(static_cast<void*>(&mUserProfileGetAns.mUserProfile), 0, 1704ul);
        mUserProfileGetAns.nCaplink::ContextListener::init();
        mUserProfileGetAns.mStatus = 3;
    }
}

void sCaplinkManager::userProfileContentListGet(MT_CTSTR unique_id, s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mUserProfileContentListGetAns.init();
    } else {
        mUserProfileContentListGetAns.init();
        mUserProfileContentListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr || unique_id == nullptr) {
        return;
    }
    if (mpCaplink->reqUserProfileContentListGet(&mUserProfileContentListGetAns, unique_id, offset, count)) {
        addListener(&mUserProfileContentListGetAns, &sCaplinkManager::userProfileContentListGetCallback);
    }
}

void sCaplinkManager::notifyDeviceSetting() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyDeviceSettingAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotifyDeviceSetting(static_cast<nCaplink::ContextListener*>(&mNotifyDeviceSettingAns))) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyDeviceSettingAns), &::sCaplinkManager::notifyDeviceSettingCallback);
                }
            }
        } else {
            mNotifyDeviceSettingAns.nCaplink::ContextListener::init();
            mNotifyDeviceSettingAns.mStatus = 3;
        }
    } else {
        mNotifyDeviceSettingAns.nCaplink::ContextListener::init();
        mNotifyDeviceSettingAns.mStatus = 3;
    }
}

void sCaplinkManager::notifyTimeGet() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyTimeGetAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotifyTimeGet(static_cast<nCaplink::ContextListener*>(&mNotifyTimeGetAns))) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyTimeGetAns), &::sCaplinkManager::notifyTimeGetCallback);
                }
            }
        } else {
            mNotifyTimeGetAns.nCaplink::ContextListener::init();
            mNotifyTimeGetAns.mStatus = 3;
        }
    } else {
        mNotifyTimeGetAns.nCaplink::ContextListener::init();
        mNotifyTimeGetAns.mStatus = 3;
    }
}

void sCaplinkManager::userProfileContentModify(MT_CTSTR content_id, MT_CTSTR character_name, MT_CTSTR comment, s8 online_privacy, s8 visible) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mUserProfileContentModifyAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (content_id != nullptr) {
                    if (character_name != nullptr) {
                        if (comment != nullptr) {
                            if (mpCaplink->reqUserProfileContentModify(static_cast<nCaplink::ContextListener*>(&mUserProfileContentModifyAns), content_id, character_name, comment, online_privacy, visible)) {
                                addListener(static_cast<nCaplink::ContextListener*>(&mUserProfileContentModifyAns), &::sCaplinkManager::userProfileContentModifyCallback);
                            }
                        }
                    }
                }
            }
        } else {
            mUserProfileContentModifyAns.nCaplink::ContextListener::init();
            mUserProfileContentModifyAns.mStatus = 3;
        }
    } else {
        mUserProfileContentModifyAns.nCaplink::ContextListener::init();
        mUserProfileContentModifyAns.mStatus = 3;
    }
}

u32 sCaplinkManager::getContentIndex(MT_CTSTR content_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    u32 v0_8 = mContentData.mLength;
    if (content_id != nullptr) {
        if (v0_8 == 0) {
            return 0;
        } else {
            MtObject* * v0_9 = mContentData.getBuffer();
            for (unsigned int i0_3 = 0;;) {
                const cContentData* pData = static_cast<const cContentData*>(v0_9[static_cast<int>(i0_3)]);
                if (pData != nullptr) {
                    if (strcmp(&pData->mContentId[0], content_id) == 0) {
                        return i0_3;
                    }
                }
                if ((i0_3 + 1u) < v0_8) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return v0_8;
}

bool sCaplinkManager::isContentDisp(const sCaplinkManager::ContentBit& bit) {
    cSystem::cAutoCriticalSection(this);
    for (u32 i = 0; i < mContentData.length(); ++i) {
        const sCaplinkManager::cContentData* pData = mContentData[i];
        if (pData != nullptr && pData->mIsDisp && bit.check(pData->mTagId)) {
            return true;
        }
    }
    return false;
}

void sCaplinkManager::contentListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentListGetAns.init();
    } else {
        mContentListGetAns.init();
        mContentListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqContentListGet(&mContentListGetAns, offset, count)) {
        addListener(&mContentListGetAns, &sCaplinkManager::contentListGetCallback);
    }
}

void sCaplinkManager::tagListGet() {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mTagListGetAns.init();
        mTagListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mTagListGetAns.init();
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR from_datetime = mDateTag.ptr();
    if (mpCaplink->reqTagListGet(&mTagListGetAns, from_datetime)) {
        addListener(&mTagListGetAns, &sCaplinkManager::tagListGetCallback);
    }
}

u32 sCaplinkManager::getFriendIndex(MT_CTSTR unique_id) {
    if (unique_id != nullptr) {
        cAutoCriticalSection(this);
        for (u32 i = 0; i < 1000 && i < mFriendNum; i++) {
            const cFriendData& data = mFriendData[i];
            if (strcmp(data.mUniqueId, unique_id) == 0) {
                return i;
            }
        }
    }
    return 1000;
}

void sCaplinkManager::setFriendData(const sCaplinkManager::cFriendData& in_data) {
    cAutoCriticalSection(this);
    for (u32 i = 0; i < CAPLINK_FRIEND_MAX && i < mFriendNum; i++) {
        cFriendData& data = mFriendData[i];
        if (strcmp(data.mUniqueId, in_data.mUniqueId) == 0) {
            data = in_data;
            return;
        }
    }
}

void sCaplinkManager::deleteFriendData(MT_CTSTR unique_id) {
    if (unique_id == nullptr) {
        return;
    }
    cAutoCriticalSection(this);
    for (u32 i = 0; i < 1000 && i < mFriendNum; i++) {
        if (strcmp(mFriendData[i].mUniqueId, unique_id) == 0) {
            for (u32 j = i; j + 1 < 1000; j++) {
                memcpy(&mFriendData[j], &mFriendData[j + 1], sizeof(mFriendData[j]));
            }
            mFriendNum--;
            return;
        }
    }
}

void sCaplinkManager::friendListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendListGetAns.init();
    } else {
        mFriendListGetAns.init();
        mFriendListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR from_datetime = mDateFriendList.ptr();
    if (mpCaplink->reqFriendListGet(&mFriendListGetAns, from_datetime, offset, count)) {
        addListener(&mFriendListGetAns, &sCaplinkManager::friendListGetCallback);
    }
}

void sCaplinkManager::friendTagContentListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendTagContentListGetAns.init();
    } else {
        mFriendTagContentListGetAns.init();
        mFriendTagContentListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR from_datetime = mDateFriendContentTagList.ptr();
    if (mpCaplink->reqFriendTagContentListGet(&mFriendTagContentListGetAns, from_datetime, offset, count)) {
        addListener(&mFriendTagContentListGetAns, &sCaplinkManager::friendTagContentListGetCallback);
    }
}

void sCaplinkManager::friendTagFreeListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendTagFreeListGetAns.init();
    } else {
        mFriendTagFreeListGetAns.init();
        mFriendTagFreeListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR from_datetime = mDateFriendFreeTag.ptr();
    if (mpCaplink->reqFriendTagFreeListGet(&mFriendTagFreeListGetAns, from_datetime, offset, count)) {
        addListener(&mFriendTagFreeListGetAns, &sCaplinkManager::friendTagFreeListGetCallback);
    }
}

u32 sCaplinkManager::getFriendRecvIndex(MT_CTSTR unique_id) {
    if (unique_id != nullptr) {
        cAutoCriticalSection(this);
        for (u32 i = 0; i < 1000 && i < mFriendRecvNum; i++) {
            if (strcmp(mFriendRecv[i].mUniqueId, unique_id) == 0) {
                return i;
            }
        }
    }
    return 1000;
}

void sCaplinkManager::deleteFriendRecvData(MT_CTSTR unique_id) {
    if (unique_id == nullptr) {
        return;
    }
    cAutoCriticalSection(this);
    for (u32 i = 0; i < 1000 && i < mFriendRecvNum; i++) {
        if (strcmp(mFriendRecv[i].mUniqueId, unique_id) == 0) {
            for (u32 j = i; j + 1 < 1000; j++) {
                memcpy(&mFriendRecv[j], &mFriendRecv[j + 1], sizeof(mFriendRecv[j]));
            }
            mFriendRecvNum--;
            return;
        }
    }
}

void sCaplinkManager::friendEntryRecvListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendEntryRecvListGetAns.init();
    } else {
        mFriendEntryRecvListGetAns.init();
        mFriendEntryRecvListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR datetime = "1970-01-01 00:00:00";
    if (mpCaplink->reqFriendEntryRecvListGet(&mFriendEntryRecvListGetAns, datetime, offset, count)) {
        addListener(&mFriendEntryRecvListGetAns, &sCaplinkManager::friendEntryRecvListGetCallback);
    }
}

void sCaplinkManager::contentInviteTotalGet() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mContentInviteTotalGetAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqContentInviteTotalGet(static_cast<nCaplink::ContextListener*>(&mContentInviteTotalGetAns), &mDateContentInvite.mStr[0])) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mContentInviteTotalGetAns), &::sCaplinkManager::contentInviteTotalGetCallback);
                }
            }
        } else {
            mContentInviteTotalGetAns.nCaplink::ContextListener::init();
            mContentInviteTotalGetAns.mStatus = 3;
        }
    } else {
        mContentInviteTotalGetAns.nCaplink::ContextListener::init();
        mContentInviteTotalGetAns.mStatus = 3;
    }
}

void sCaplinkManager::contentInviteAvailableListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentInviteAvailableListGetAns.init();
    } else {
        mContentInviteAvailableListGetAns.init();
        mContentInviteAvailableListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqContentInviteAvailableListGet(&mContentInviteAvailableListGetAns, offset, count)) {
        addListener(&mContentInviteAvailableListGetAns, &sCaplinkManager::contentInviteAvailableListGetCallback);
    }
}

void sCaplinkManager::setGroupChatData(const sCaplinkManager::cGroupChatData& in_data) {
    cAutoCriticalSection(this);
    for (u32 i = 0; i < mGroupChatData.length(); i++) {
        cGroupChatData* pData = mGroupChatData[i];
        if (pData != nullptr && pData->mIdType == in_data.mIdType && strcmp(pData->mId, in_data.mId) == 0) {
            pData->copy(in_data);
            return;
        }
    }
}

u32 sCaplinkManager::getGroupChatIndex(s8 id_type, MT_CTSTR unique_id) {
    cAutoCriticalSection(this);
    if (unique_id != nullptr) {
        for (u32 i = 0; i < mGroupChatData.length(); i++) {
            cGroupChatData* pData = mGroupChatData[i];
            if (pData != nullptr && pData->mIdType == id_type && strcmp(pData->mId, unique_id) == 0) {
                return i;
            }
        }
    }
    return mGroupChatData.length();
}

void sCaplinkManager::chatGroupListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mChatGroupListGetAns.init();
    } else {
        mChatGroupListGetAns.init();
        mChatGroupListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR datetime = mDateChatGroupList.ptr();
    if (mpCaplink->reqChatGroupListGet(&mChatGroupListGetAns, datetime, offset, count)) {
        addListener(&mChatGroupListGetAns, &sCaplinkManager::chatGroupListGetCallback);
    }
}

void sCaplinkManager::notifyAppListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mNotifyAppListGetAns.init();
    } else {
        mNotifyAppListGetAns.init();
        mNotifyAppListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqNotifyAppListGet(&mNotifyAppListGetAns, offset, count)) {
        addListener(&mNotifyAppListGetAns, &sCaplinkManager::notifyAppListGetCallback);
    }
}

void sCaplinkManager::notifyAppRead(s32 notify_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyAppReadAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotifyAppRead(static_cast<nCaplink::ContextListener*>(&mNotifyAppReadAns), notify_id)) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyAppReadAns), &::sCaplinkManager::notifyAppReadCallback);
                }
            }
        } else {
            mNotifyAppReadAns.nCaplink::ContextListener::init();
            mNotifyAppReadAns.mStatus = 3;
        }
    } else {
        mNotifyAppReadAns.nCaplink::ContextListener::init();
        mNotifyAppReadAns.mStatus = 3;
    }
}

void sCaplinkManager::reqChatListUpdate(s32 id_type, MT_CTSTR id, bool is_forward) {
    if (id == nullptr || id_type == 0 || (mUpdateFlag & (1 << REQ_FLAG_GET_CHAT_LIST)) != 0) {
        return;
    }
    cAutoCriticalSection(this);
    if (mChatList.mIdType != id_type || mChatList.mId.compare(id) != 0) {
        clearChatList();
        mChatList.mIdType = id_type;
        mChatList.mId = id;
    }
    mChatList.mIsFirst = false;
    mChatList.mIsForward = is_forward;
    setReqFlag(REQ_FLAG_GET_CHAT_LIST, isReqDispError(REQ_FLAG_GET_CHAT_LIST));
}

void sCaplinkManager::clearChatList() {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    mChatList.mId.mStr[0] = 0;
    mChatList.mId.mLength = 0;
    mChatList.mChatGroupName.mStr[0] = 0;
    mChatList.mChatGroupName.mLength = 0;
    mChatList.mIdType = 0;
    mChatList.mChatStatus = 0;
    mChatList.mLastChatId = 0;
    mChatList.mTopId = 0;
    mChatList.mBottomId = 0;
    mChatList.mIsForward = false;
    mChatList.mIsFirst = false;
    if (mChatList.mUser.mLength != 0) {
        u32 v0_0 = mChatList.mUser.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mChatList.mUser.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mChatList.mUser.mpArray[i0_3];
                v1_0 = mChatList.mUser.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mChatList.mUser.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChatList.mUser.mpArray));
    }
    mChatList.mUser.mpArray = nullptr;
    mChatList.mUser.mBufsiz = 0;
    mChatList.mUser.mLength = 0;
    if (mChatList.mChat.mLength != 0) {
        u32 v3_0 = mChatList.mChat.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mChatList.mChat.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mChatList.mChat.mpArray[i3_3];
                v4_0 = mChatList.mChat.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mChatList.mChat.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChatList.mChat.mpArray));
    }
    mChatList.mChat.mpArray = nullptr;
    mChatList.mChat.mBufsiz = 0;
    mChatList.mChat.mLength = 0;
    if (mChatList.mJoin.mLength != 0) {
        u32 v6_0 = mChatList.mJoin.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mChatList.mJoin.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mChatList.mJoin.mpArray[i6_3];
                v7_0 = mChatList.mJoin.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mChatList.mJoin.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChatList.mJoin.mpArray));
    }
    mChatList.mJoin.mpArray = nullptr;
    mChatList.mJoin.mBufsiz = 0;
    mChatList.mJoin.mLength = 0;
}

void sCaplinkManager::chatLastId(s8 id_type, MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatLastIdAns.nCaplink::ContextListener::init();
            mChatLastIdAns.mLastChatId = 0;
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqChatLastId(static_cast<nCaplink::ContextListener*>(&mChatLastIdAns), id_type, unique_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatLastIdAns), &::sCaplinkManager::chatLastIdCallback);
                    }
                }
            }
        } else {
            mChatLastIdAns.nCaplink::ContextListener::init();
            mChatLastIdAns.mLastChatId = 0;
            mChatLastIdAns.mStatus = 3;
        }
    } else {
        mChatLastIdAns.nCaplink::ContextListener::init();
        mChatLastIdAns.mLastChatId = 0;
        mChatLastIdAns.mStatus = 3;
    }
}

void sCaplinkManager::chatListGet(s32 id_type, MT_CTSTR unique_id, s32 offset_id, s32 count) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatListGetAns.nCaplink::ChatListGetAns::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (offset_id != 0) {
                        if (count != 0) {
                            if (count <= -1) {
                                if (mpCaplink->reqChatListGet(static_cast<nCaplink::ContextListener*>(&mChatListGetAns), id_type, unique_id, static_cast<s32>(((offset_id + count) <= -1) ? 1u : static_cast<unsigned int>((offset_id + count) + 1)), static_cast<s32>(((offset_id + count) <= -1) ? static_cast<unsigned int>(offset_id) : static_cast<unsigned int>(-count)))) {
                                    addListener(static_cast<nCaplink::ContextListener*>(&mChatListGetAns), &::sCaplinkManager::chatListGetCallback);
                                }
                            } else {
                                if (mpCaplink->reqChatListGet(static_cast<nCaplink::ContextListener*>(&mChatListGetAns), id_type, unique_id, offset_id, count)) {
                                    addListener(static_cast<nCaplink::ContextListener*>(&mChatListGetAns), &::sCaplinkManager::chatListGetCallback);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            mChatListGetAns.nCaplink::ChatListGetAns::init();
            mChatListGetAns.mStatus = 3;
        }
    } else {
        mChatListGetAns.nCaplink::ChatListGetAns::init();
        mChatListGetAns.mStatus = 3;
    }
}

void sCaplinkManager::compactionChatList() {
    MtTypedArray<cChatInfo>& chat = mChatList.mChat;
    struct stChatSort {
        static bool sort(const cChatInfo* a, const cChatInfo* b, u32 param) {
            return a->mChatId > b->mChatId;
        }
    };
    chat.sort(stChatSort::sort, 0);
    if (chat.length() > cChatList::chat_max) {
        u32 sub_num = chat.length() - cChatList::chat_max;
        if (mChatList.mIsFirst || mChatList.mIsForward) {
            for (u32 i = 0; i < sub_num; i++) {
                chat.erase(0);
            }
            if (chat.length() != 0) {
                mChatList.mTopId = chat[0]->mChatId;
            }
        } else {
            for (u32 i = 0; i < sub_num; i++) {
                if (chat.length() != 0) {
                    chat.erase(chat.length() - 1);
                }
            }
            if (chat.length() != 0) {
                mChatList.mBottomId = chat[chat.length() - 1]->mChatId;
            }
        }
    }
}

void sCaplinkManager::sortChatList() {
    struct stSort {
        static bool sort(const cChatInfo* pLeft, const cChatInfo* pRight, u32 param) {
            return pLeft->mChatId > pRight->mChatId;
        }
    };
    mChatList.mChat.sort(stSort::sort, 0);
}

void sCaplinkManager::addChatList(s32 chat_id, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR message, MT_CTSTR date) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
            return;
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
                return;
            }
        }
    }
    u32 v0_0 = mChatList.mChat.mLength;
    if (v0_0 != 0) {
        MtObject* * v0_1 = mChatList.mChat.getBuffer();
        for (unsigned int i0_2 = 0;;) {
            MtTypedArray<sCaplinkManager::cChatInfo>& chat = static_cast<MtTypedArray<sCaplinkManager::cChatInfo>&>(*v0_1[static_cast<int>(i0_2)]);
            if (chat.mLength == static_cast<unsigned int>(chat_id)) {
                return;
            } else {
                if ((i0_2 + 1u) < v0_0) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    cChatInfo* t0 = createChatInfo(chat_id, unique_id, nickname, icon, message, date);
    u32 t1 = mChatList.mChat.mLength;
    u32 t2 = mChatList.mChat.mBufsiz;
    if (t1 < t2) {
        mChatList.mChat.mLength = t1 + 1u;
        mChatList.mChat.mpArray[t1] = static_cast<MtObject*>(t0);
    } else {
        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
        memcpy(t3, static_cast<const void*>(mChatList.mChat.mpArray), static_cast<size_t>(mChatList.mChat.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mChatList.mChat.mpArray));
        mChatList.mChat.mpArray = static_cast<MtObject* *>(t3);
        mChatList.mChat.mBufsiz = t2 + 32u;
        u32 t4 = mChatList.mChat.mLength;
        mChatList.mChat.mLength = t4 + 1u;
        mChatList.mChat.mpArray[t4] = static_cast<MtObject*>(t0);
    }
    mChatList.mAddCount = mChatList.mAddCount + 1;
    if (mChatList.mTopId != 0) {
        mChatList.mTopId = static_cast<s32>((chat_id < mChatList.mTopId) ? static_cast<unsigned int>(chat_id) : mChatList.mTopId);
        mChatList.mBottomId = static_cast<s32>((mChatList.mBottomId < chat_id) ? static_cast<unsigned int>(chat_id) : mChatList.mBottomId);
    } else {
        mChatList.mTopId = chat_id;
        mChatList.mBottomId = mChatList.mTopId;
    }
}

bool sCaplinkManager::isMyUniqueId(MT_CTSTR unique_id) {
    if (unique_id != nullptr) {
        if (unique_id != (&mMyProfile.mUniqueId.mStr[0])) {
            return strcmp(&mMyProfile.mUniqueId.mStr[0], unique_id) == 0;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

sCaplinkManager::cChatInfo* sCaplinkManager::createChatInfo(s32 chat_id, MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon, MT_CTSTR message, MT_CTSTR date) {
    if (unique_id == nullptr || nickname == nullptr || icon == nullptr || message == nullptr) {
        return nullptr;
    }
    cChatInfo* pInfo = new (16u) cChatInfo();
    pInfo->mChatId = chat_id;
    pInfo->mDate = date;
    mChatList.mLastChatId = mChatList.mLastChatId > chat_id ? mChatList.mLastChatId : chat_id;
    if (unique_id[0] != '\0') {
        pInfo->mUserIndex = static_cast<u32>(-1);
        for (u32 i = 0; i < mChatList.mUser.length(); i++) {
            nCaplink::cUserBaseInfo* pUser = mChatList.mUser[i];
            if (pUser != nullptr && strcmp(pUser->getUniqueId(), unique_id) == 0) {
                pInfo->mUserIndex = i;
                break;
            }
        }
        if (pInfo->mUserIndex == static_cast<u32>(-1)) {
            pInfo->mUserIndex = mChatList.mUser.length();
            mChatList.mUser.add(new (16u) nCaplink::cUserBaseInfo(unique_id, nickname, icon, ""));
        }
        pInfo->mMessage = message;
    } else {
        cChatMessageParser parser(message);
        pInfo->mMessage = parser.mMessage;
        if (sCaplinkManager::getInstance()->isMyUniqueId(unique_id)) {
            if (parser.mIsReceive[cChatMessageParser::ADD]) {
                addChatJoin(chat_id, true);
            } else if (parser.mIsReceive[cChatMessageParser::LEAVE] || parser.mIsReceive[cChatMessageParser::KICK] || parser.mIsReceive[cChatMessageParser::RESIGN]) {
                addChatJoin(chat_id, false);
            }
            if (mChatList.mLastChatId <= chat_id) {
                if (parser.mIsReceive[cChatMessageParser::ADD]) {
                    mChatList.mChatStatus = 1;
                } else if (parser.mIsReceive[cChatMessageParser::LEAVE]) {
                    mChatList.mChatStatus = 2;
                } else if (parser.mIsReceive[cChatMessageParser::KICK]) {
                    mChatList.mChatStatus = 3;
                } else if (parser.mIsReceive[cChatMessageParser::RESIGN]) {
                    mChatList.mChatStatus = 4;
                }
            }
        }
        pInfo->mIsSystem = true;
    }
    return pInfo;
}

void sCaplinkManager::addChatJoin(s32 chat_id, bool is_join) {
    MtTypedArray<cChatJoin>& join = mChatList.mJoin;
    for (u32 i = 0; i < join.length(); i++) {
        if (join[i]->mChatId == chat_id) {
            return;
        }
    }
    join.add(new (16u) cChatJoin(chat_id, is_join));
    struct stJoinSort {
        static bool sort(const cChatJoin* a, const cChatJoin* b, u32 param) {
            return a->mChatId < b->mChatId;
        }
    };
    join.sort(stJoinSort::sort, 0);
}

nCaplink::cUserBaseInfo* sCaplinkManager::getChatListUser(u32 index) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (index < mChatList.mUser.mLength) {
        return static_cast<nCaplink::cUserBaseInfo*>(mChatList.mUser.getBuffer()[static_cast<int>(index)]);
    } else {
        return nullptr;
    }
}

void sCaplinkManager::addChatMember(MT_CTSTR unique_id, MT_CTSTR nickname, MT_CTSTR icon) {
    if (unique_id == nullptr || nickname == nullptr || icon == nullptr) {
        return;
    }
    for (u32 i = 0; i < mChatMember.length(); i++) {
        if (strcmp(unique_id, mChatMember[i]->getUniqueId()) == 0) {
            return;
        }
    }
    mChatMember.add(new (16u) nCaplink::cUserBaseInfo(unique_id, nickname, icon, ""));
}

void sCaplinkManager::deleteChatMember(MT_CTSTR unique_id) {
    if (unique_id == nullptr) {
        return;
    }
    for (u32 i = 0; i < mChatMember.length(); i++) {
        if (strcmp(unique_id, mChatMember[i]->getUniqueId()) == 0) {
            mChatMember.erase(i);
            return;
        }
    }
}

bool sCaplinkManager::isChatMember(MT_CTSTR unique_id) {
    if (unique_id != nullptr) {
        u32 v0_9 = mChatMember.mLength;
        if (v0_9 == 0) {
            return false;
        } else {
            MtObject* * v0_8 = mChatMember.getBuffer();
            for (unsigned int i0_3 = 0;;) {
                nCaplink::cUserBaseInfo* pInfo = static_cast<nCaplink::cUserBaseInfo*>(v0_8[static_cast<int>(i0_3)]);
                if (pInfo != nullptr) {
                    if (strcmp(&pInfo->mUniqueId[0], unique_id) == 0) {
                        return true;
                    }
                }
                if ((i0_3 + 1u) < v0_9) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return false;
}

void sCaplinkManager::loginCogKey(MT_CTSTR session_key, MT_CTSTR content_user_id, bool isNoDispCOGError) {
    cAutoCriticalSection(this);
    sCaplinkManager::getInstance()->setMaintenanceNow(false);
    sCaplinkManager::getInstance()->setConnection(true);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mLoginCogKeyAns.init();
        if (mpCaplink != nullptr && session_key != nullptr && content_user_id != nullptr) {
            mIsNoDispCOGError = isNoDispCOGError;
            nCaplink::Object::setCogKey(session_key);
            if (mpCaplink->reqLoginCogKey(&mLoginCogKeyAns, content_user_id, 8)) {
                addListener(&mLoginCogKeyAns, &sCaplinkManager::loginCogKeyCallback);
            }
        }
    } else {
        mLoginCogKeyAns.init();
        mLoginCogKeyAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
    }
}

void sCaplinkManager::loginCogKeyCallback() {
    const nCaplink::cUserBaseInfo* pInfo = reinterpret_cast<const nCaplink::cUserBaseInfo*>(reinterpret_cast<const char*>(&mLoginCogKeyAns) + 0x28);
    const char* t1 = reinterpret_cast<const char*>(pInfo) + 0x8;
    char* t2 = reinterpret_cast<char*>(&mMyProfile.mUniqueId) + 0x4;
    s32 t3 = static_cast<s32>(strlen(t1));
    if (t3 > 32) {
        t3 = 32;
    }
    *reinterpret_cast<u32*>(&mMyProfile.mUniqueId) = static_cast<u32>(t3);
    if (static_cast<u32>(t3) != 0u) {
        memcpy(t2, t1, static_cast<u32>(t3));
        t2[static_cast<u32>(t3)] = '\0';
    } else {
        t2[0] = '\0';
    }
    t1 = reinterpret_cast<const char*>(pInfo) + 0x29;
    t2 = reinterpret_cast<char*>(&mMyProfile.mNickname) + 0x4;
    t3 = static_cast<s32>(strlen(t1));
    if (t3 > 80) {
        t3 = 80;
    }
    *reinterpret_cast<u32*>(&mMyProfile.mNickname) = static_cast<u32>(t3);
    if (static_cast<u32>(t3) != 0u) {
        memcpy(t2, t1, static_cast<u32>(t3));
        t2[static_cast<u32>(t3)] = '\0';
    } else {
        t2[0] = '\0';
    }
    if (*reinterpret_cast<const bool*>(reinterpret_cast<const char*>(&mLoginCogKeyAns) + 0x20)) {
        mIsLogin = true;
        mRnoMain = RNO_MAIN_INIT;
    }
}

void sCaplinkManager::notifyDeviceSettingCallback() {
}

void sCaplinkManager::notifyDeviceSettingModify(s8 all, s8 profile, s8 fri, s8 timeline, s8 chat, s8 game) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyDeviceSettingModifyAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotifyDeviceSettingModify(static_cast<nCaplink::ContextListener*>(&mNotifyDeviceSettingModifyAns), all, profile, fri, timeline, chat, game)) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyDeviceSettingModifyAns), &::sCaplinkManager::notifyDeviceSettingModifyCallback);
                }
            }
        } else {
            mNotifyDeviceSettingModifyAns.nCaplink::ContextListener::init();
            mNotifyDeviceSettingModifyAns.mStatus = 3;
        }
    } else {
        mNotifyDeviceSettingModifyAns.nCaplink::ContextListener::init();
        mNotifyDeviceSettingModifyAns.mStatus = 3;
    }
}

void sCaplinkManager::notifyDeviceSettingModifyCallback() {
}

void sCaplinkManager::notifyTimeGetCallback() {
}

void sCaplinkManager::notifyTimeModify(s8 morning, s8 afternoon, s8 evening, s8 midnight) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mNotifyTimeModifyAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqNotifyTimeModify(static_cast<nCaplink::ContextListener*>(&mNotifyTimeModifyAns), morning, afternoon, midnight, evening)) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mNotifyTimeModifyAns), &::sCaplinkManager::notifyTimeModifyCallback);
                }
            }
        } else {
            mNotifyTimeModifyAns.nCaplink::ContextListener::init();
            mNotifyTimeModifyAns.mStatus = 3;
        }
    } else {
        mNotifyTimeModifyAns.nCaplink::ContextListener::init();
        mNotifyTimeModifyAns.mStatus = 3;
    }
}

void sCaplinkManager::notifyTimeModifyCallback() {
}

void sCaplinkManager::userSearch(s32 searchType, MT_CTSTR keyword, s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mUserSearchAns.init();
    } else {
        mUserSearchAns.init();
        mUserSearchAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr || keyword == nullptr) {
        return;
    }
    MT_CHAR conv_keyword[257];
    MtMemory::clear(conv_keyword, sizeof(conv_keyword));
    nAutomation::encodeURL(conv_keyword, keyword);
    if (mpCaplink->reqUserSearch(&mUserSearchAns, searchType, conv_keyword, offset, count)) {
        addListener(&mUserSearchAns, &sCaplinkManager::userSearchCallback);
    }
}

void sCaplinkManager::userSearchCallback() {
}

void sCaplinkManager::userProfileGetCallback() {
    cAutoCriticalSection(this);
    if (!mIsReqMyProfile) {
        return;
    }
    const nCaplink::cUserProfile* pProf = mUserProfileGetAns.getUserProfile();
    mMyProfile.mUniqueId = pProf->getUniqueId();
    mMyProfile.mNickname = pProf->getNickname();
    mMyProfile.mIconUrl = pProf->getIconNormalUrl();
    mMyProfile.mIconIndex = getIconIndex(mMyProfile.mIconUrl.ptr());
    mMyProfile.mComment = pProf->getComment();
    mMyProfile.mProfilePrivacy = pProf->getProfilePrivacy();
    mMyProfile.mCaptalkPrivacy = pProf->getCaptalkPrivacy();
    mMyProfile.mFindSearch = pProf->getFindSearch();
}

void sCaplinkManager::userProfileContentListGetCallback() {
}

void sCaplinkManager::userProfileContentModifyCallback() {
}

void sCaplinkManager::userProfileModify(MT_CTSTR nickname, s32 icon_id, MT_CTSTR comment, s32 timeline_skin_id, s32 profile_skin_id, s8 timeline_privacy, s8 profile_privacy, s8 captalk_privacy, s8 find_search) {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mUserProfileModifyAns.::nCaplink::ContextListener::init();
        mUserProfileModifyAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mUserProfileModifyAns.::nCaplink::ContextListener::init();
    if (mpCaplink == nullptr) {
        return;
    }
    if (nickname == nullptr || comment == nullptr) {
        return;
    }
    MT_CHAR conv_nickname[81];
    MtMemory::clear(conv_nickname, sizeof(conv_nickname));
    nAutomation::encodeURL(conv_nickname, nickname);
    MT_CHAR conv_comment[513];
    MtMemory::clear(conv_comment, sizeof(conv_comment));
    nAutomation::encodeURL(conv_comment, comment);
    if (mpCaplink->reqUserProfileModify(&mUserProfileModifyAns, conv_nickname, icon_id, conv_comment, timeline_skin_id, profile_skin_id, timeline_privacy, profile_privacy, captalk_privacy, find_search)) {
        addListener(&mUserProfileModifyAns, &sCaplinkManager::userProfileModifyCallback);
    }
}

void sCaplinkManager::userProfileModifyCallback() {
}

void sCaplinkManager::userIgnoreListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mUserIgnoreListGetAns.init();
    } else {
        mUserIgnoreListGetAns.init();
        mUserIgnoreListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqUserIgnoreListGet(&mUserIgnoreListGetAns, offset, count)) {
        addListener(&mUserIgnoreListGetAns, &sCaplinkManager::userIgnoreListGetCallback);
    }
}

void sCaplinkManager::userIgnoreListGetCallback() {
}

void sCaplinkManager::userIgnoreRemove(MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mUserIgnoreRemoveAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (mpCaplink->reqUserIgnoreRemove(static_cast<nCaplink::ContextListener*>(&mUserIgnoreRemoveAns), unique_id)) {
                    addListener(static_cast<nCaplink::ContextListener*>(&mUserIgnoreRemoveAns), &::sCaplinkManager::userIgnoreRemoveCallback);
                }
            }
        } else {
            mUserIgnoreRemoveAns.nCaplink::ContextListener::init();
            mUserIgnoreRemoveAns.mStatus = 3;
        }
    } else {
        mUserIgnoreRemoveAns.nCaplink::ContextListener::init();
        mUserIgnoreRemoveAns.mStatus = 3;
    }
}

void sCaplinkManager::userIgnoreRemoveCallback() {
}

void sCaplinkManager::friendEntrySend(MT_CTSTR unique_id, MT_CTSTR message, s32 cause) {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mFriendEntrySendAns.mTotal = 0;
        mFriendEntrySendAns.mLimmit = 0;
        mFriendEntrySendAns.::nCaplink::ContextListener::init();
        mFriendEntrySendAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mFriendEntrySendAns.mTotal = 0;
    mFriendEntrySendAns.mLimmit = 0;
    mFriendEntrySendAns.::nCaplink::ContextListener::init();
    if (mpCaplink == nullptr) {
        return;
    }
    if (unique_id == nullptr || message == nullptr) {
        return;
    }
    MT_CHAR conv_message[513];
    MtMemory::clear(conv_message, sizeof(conv_message));
    nAutomation::encodeURL(conv_message, message);
    if (mpCaplink->reqFriendEntrySend(&mFriendEntrySendAns, unique_id, conv_message, cause)) {
        addListener(&mFriendEntrySendAns, &sCaplinkManager::friendEntrySendCallback);
    }
}

void sCaplinkManager::friendEntrySendCallback() {
}

void sCaplinkManager::friendEntryCancel(MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mFriendEntryCancelAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqFriendEntryCancel(static_cast<nCaplink::ContextListener*>(&mFriendEntryCancelAns), unique_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mFriendEntryCancelAns), &::sCaplinkManager::friendEntryCancelCallback);
                    }
                }
            }
        } else {
            mFriendEntryCancelAns.nCaplink::ContextListener::init();
            mFriendEntryCancelAns.mStatus = 3;
        }
    } else {
        mFriendEntryCancelAns.nCaplink::ContextListener::init();
        mFriendEntryCancelAns.mStatus = 3;
    }
}

void sCaplinkManager::friendEntryCancelCallback() {
}

void sCaplinkManager::friendEntryRecvListGetCallback() {
}

void sCaplinkManager::friendEntrySendListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendEntrySendListGetAns.init();
    } else {
        mFriendEntrySendListGetAns.init();
        mFriendEntrySendListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqFriendEntrySendListGet(&mFriendEntrySendListGetAns, offset, count)) {
        addListener(&mFriendEntrySendListGetAns, &sCaplinkManager::friendEntrySendListGetCallback);
    }
}

void sCaplinkManager::friendEntrySendListGetCallback() {
}

void sCaplinkManager::friendEntryReply(MT_CTSTR unique_id, s32 reply) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mFriendEntryReplyAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqFriendEntryReply(static_cast<nCaplink::ContextListener*>(&mFriendEntryReplyAns), unique_id, reply)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mFriendEntryReplyAns), &::sCaplinkManager::friendEntryReplyCallback);
                    }
                }
            }
        } else {
            mFriendEntryReplyAns.nCaplink::ContextListener::init();
            mFriendEntryReplyAns.mStatus = 3;
        }
    } else {
        mFriendEntryReplyAns.nCaplink::ContextListener::init();
        mFriendEntryReplyAns.mStatus = 3;
    }
}

void sCaplinkManager::friendEntryReplyCallback() {
}

void sCaplinkManager::friendListGetCallback() {
}

void sCaplinkManager::friendAttribute(MT_CTSTR unique_id, s8 attribute) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mFriendAttributeAns.mFriendTotal = 0;
            mFriendAttributeAns.mFriendLimmit = 0;
            mFriendAttributeAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqFriendAttribute(static_cast<nCaplink::ContextListener*>(&mFriendAttributeAns), unique_id, attribute)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mFriendAttributeAns), &::sCaplinkManager::friendAttributeCallback);
                    }
                }
            }
        } else {
            mFriendAttributeAns.mFriendTotal = 0;
            mFriendAttributeAns.mFriendLimmit = 0;
            mFriendAttributeAns.nCaplink::ContextListener::init();
            mFriendAttributeAns.mStatus = 3;
        }
    } else {
        mFriendAttributeAns.mFriendTotal = 0;
        mFriendAttributeAns.mFriendLimmit = 0;
        mFriendAttributeAns.nCaplink::ContextListener::init();
        mFriendAttributeAns.mStatus = 3;
    }
}

void sCaplinkManager::friendAttributeCallback() {
}

void sCaplinkManager::friendTagContentListGetCallback() {
}

void sCaplinkManager::friendTagFreeListGetCallback() {
}

void sCaplinkManager::friendTagFree(MT_CTSTR unique_id, MtArray* free_tag_alive_info_list) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mFriendTagFreeAns.init();
        if (mpCaplink) {
            if (unique_id && free_tag_alive_info_list) {
                if (mpCaplink->reqFriendTagFree(&mFriendTagFreeAns, unique_id, *free_tag_alive_info_list)) {
                    addListener(&mFriendTagFreeAns, &sCaplinkManager::friendTagFreeCallback);
                }
            }
        }
    } else {
        mFriendTagFreeAns.init();
        mFriendTagFreeAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
    }
}

void sCaplinkManager::friendTagFreeCallback() {
}

void sCaplinkManager::friendRelease(MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mFriendReleaseAns.nCaplink::ContextListener::init();
            mFriendReleaseAns.mTotal = 0;
            mFriendReleaseAns.mLimmit = 0;
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqFriendRelease(static_cast<nCaplink::ContextListener*>(&mFriendReleaseAns), unique_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mFriendReleaseAns), &::sCaplinkManager::friendReleaseCallback);
                    }
                }
            }
        } else {
            mFriendReleaseAns.nCaplink::ContextListener::init();
            mFriendReleaseAns.mTotal = 0;
            mFriendReleaseAns.mLimmit = 0;
            mFriendReleaseAns.mStatus = 3;
        }
    } else {
        mFriendReleaseAns.nCaplink::ContextListener::init();
        mFriendReleaseAns.mTotal = 0;
        mFriendReleaseAns.mLimmit = 0;
        mFriendReleaseAns.mStatus = 3;
    }
}

void sCaplinkManager::friendReleaseCallback() {
}

void sCaplinkManager::tagListGetCallback() {
}

__attribute__((weak)) void sCaplinkManager::tagModify(MtArray* tag_info_list) {
    DDON_STUB("sCaplinkManager::tagModify")
    /* stub */
}

void sCaplinkManager::tagModifyCallback() {
}

void sCaplinkManager::contentListGetCallback() {
}

void sCaplinkManager::contentInviteAvailableListGetCallback() {
}

void sCaplinkManager::contentInvite(MT_CTSTR unique_id, MT_CTSTR message) {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mContentInviteAns.::nCaplink::ContextListener::init();
        mContentInviteAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mContentInviteAns.::nCaplink::ContextListener::init();
    if (mpCaplink == nullptr) {
        return;
    }
    if (unique_id == nullptr || message == nullptr) {
        return;
    }
    MT_CHAR conv_message[513];
    MtMemory::clear(conv_message, sizeof(conv_message));
    nAutomation::encodeURL(conv_message, message);
    if (mpCaplink->reqContentInvite(&mContentInviteAns, unique_id, "DDO", conv_message)) {
        addListener(&mContentInviteAns, &sCaplinkManager::contentInviteCallback);
    }
}

void sCaplinkManager::contentInviteCallback() {
}

void sCaplinkManager::contentInviteTotalGetCallback() {
}

void sCaplinkManager::contentInviteListGet(s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentInviteListGetAns.init();
    } else {
        mContentInviteListGetAns.init();
        mContentInviteListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    MT_CTSTR datetime = mDateContentInvite.ptr();
    if (mpCaplink->reqContentInviteListGet(&mContentInviteListGetAns, datetime, offset, count)) {
        addListener(&mContentInviteListGetAns, &sCaplinkManager::contentInviteListGetCallback);
    }
}

void sCaplinkManager::contentInviteListGetCallback() {
}

void sCaplinkManager::contentInviteRemove(MT_CTSTR unique_id, MT_CTSTR content_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mContentInviteRemoveAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (content_id != nullptr) {
                        if (mpCaplink->reqContentInviteRemove(static_cast<nCaplink::ContextListener*>(&mContentInviteRemoveAns), unique_id, content_id)) {
                            addListener(static_cast<nCaplink::ContextListener*>(&mContentInviteRemoveAns), &::sCaplinkManager::contentInviteRemoveCallback);
                        }
                    }
                }
            }
        } else {
            mContentInviteRemoveAns.nCaplink::ContextListener::init();
            mContentInviteRemoveAns.mStatus = 3;
        }
    } else {
        mContentInviteRemoveAns.nCaplink::ContextListener::init();
        mContentInviteRemoveAns.mStatus = 3;
    }
}

void sCaplinkManager::contentInviteRemoveCallback() {
}

void sCaplinkManager::contentAchievementGet(MT_CTSTR content_id) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentAchievementGetAns.init();
    } else {
        mContentAchievementGetAns.init();
        mContentAchievementGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr || content_id == nullptr) {
        return;
    }
    if (mpCaplink->reqContentAchievementGet(&mContentAchievementGetAns, content_id)) {
        addListener(&mContentAchievementGetAns, &sCaplinkManager::contentAchievementGetCallback);
    }
}

void sCaplinkManager::contentAchievementGetCallback() {
}

void sCaplinkManager::contentAchievementListGet(MT_CTSTR content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentAchievementListGetAns.init();
    } else {
        mContentAchievementListGetAns.init();
        mContentAchievementListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr || content_id == nullptr) {
        return;
    }
    if (mpCaplink->reqContentAchievementListGet(&mContentAchievementListGetAns, content_id, category, alive, orderby, offset, count)) {
        addListener(&mContentAchievementListGetAns, &sCaplinkManager::contentAchievementListGetCallback);
    }
}

void sCaplinkManager::contentAchievementListGetCallback() {
}

void sCaplinkManager::contentAchievementRelationGet(MT_CTSTR filtering_content_id, s32 category, s32 alive, s32 orderby, s32 offset, s32 count) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mContentAchievementRelationGetAns.init();
    } else {
        mContentAchievementRelationGetAns.init();
        mContentAchievementRelationGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr || filtering_content_id == nullptr) {
        return;
    }
    if (mpCaplink->reqContentAchievementRelationGet(&mContentAchievementRelationGetAns, filtering_content_id, category, alive, orderby, offset, count)) {
        addListener(&mContentAchievementRelationGetAns, &sCaplinkManager::contentAchievementRelationGetCallback);
    }
}

void sCaplinkManager::contentAchievementRelationGetCallback() {
}

void sCaplinkManager::chatListGetCallback() {
}

void sCaplinkManager::chatLastIdCallback() {
}

void sCaplinkManager::chatSend(s32 chat_type, MT_CTSTR unique_id, MT_CTSTR message, s32 stamp_id, MT_CTSTR image, MT_CTSTR position) {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mChatSendAns.init();
        if (mpCaplink != nullptr) {
          if (unique_id != nullptr && message != nullptr && image != nullptr && position != nullptr) {
            MT_CHAR conv_message[513];
            MtMemory::clear(conv_message, sizeof(conv_message));
            nAutomation::encodeURL(conv_message, message);
            if (mpCaplink->reqChatSend(&mChatSendAns, chat_type, unique_id, conv_message, stamp_id, image, position)) {
                addListener(&mChatSendAns, &sCaplinkManager::chatSendCallback);
            }
          }
        }
    } else {
        mChatSendAns.init();
        mChatSendAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
    }
}

void sCaplinkManager::chatSendCallback() {
}

void sCaplinkManager::chatRead(s32 chat_type, MT_CTSTR unique_id, s32 chat_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatReadAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (unique_id != nullptr) {
                    if (mpCaplink->reqChatRead(static_cast<nCaplink::ContextListener*>(&mChatReadAns), chat_type, unique_id, chat_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatReadAns), &::sCaplinkManager::chatReadCallback);
                    }
                }
            }
        } else {
            mChatReadAns.nCaplink::ContextListener::init();
            mChatReadAns.mStatus = 3;
        }
    } else {
        mChatReadAns.nCaplink::ContextListener::init();
        mChatReadAns.mStatus = 3;
    }
}

void sCaplinkManager::chatReadCallback() {
}

void sCaplinkManager::chatGroupCreate(MT_CTSTR group_name, s32 group_skin_id, MT_CTSTR group_message) {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mChatGroupCreateAns.init();
        mChatGroupCreateAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mChatGroupCreateAns.init();
    if (mpCaplink == nullptr) {
        return;
    }
    if (group_name == nullptr || group_message == nullptr) {
        return;
    }
    MT_CHAR conv_group_name[257];
    MtMemory::clear(conv_group_name, sizeof(conv_group_name));
    nAutomation::encodeURL(conv_group_name, group_name);
    MT_CHAR conv_group_message[513];
    MtMemory::clear(conv_group_message, sizeof(conv_group_message));
    nAutomation::encodeURL(conv_group_message, group_message);
    MtArray* user_info_list = &mChatMember;
    if (mpCaplink->reqChatGroupCreate(&mChatGroupCreateAns, conv_group_name, group_skin_id, conv_group_message, user_info_list)) {
        addListener(&mChatGroupCreateAns, &sCaplinkManager::chatGroupCreateCallback);
    }
}

void sCaplinkManager::chatGroupCreateCallback() {
}

void sCaplinkManager::chatGroupResign(MT_CTSTR group_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupResignAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (mpCaplink->reqChatGroupResign(static_cast<nCaplink::ContextListener*>(&mChatGroupResignAns), group_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupResignAns), &::sCaplinkManager::chatGroupResignCallback);
                    }
                }
            }
        } else {
            mChatGroupResignAns.nCaplink::ContextListener::init();
            mChatGroupResignAns.mStatus = 3;
        }
    } else {
        mChatGroupResignAns.nCaplink::ContextListener::init();
        mChatGroupResignAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupResignCallback() {
}

void sCaplinkManager::chatGroupRemove(s32 chat_type, MT_CTSTR group_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupRemoveAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (mpCaplink->reqChatGroupRemove(static_cast<nCaplink::ContextListener*>(&mChatGroupRemoveAns), chat_type, group_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupRemoveAns), &::sCaplinkManager::chatGroupRemoveCallback);
                    }
                }
            }
        } else {
            mChatGroupRemoveAns.nCaplink::ContextListener::init();
            mChatGroupRemoveAns.mStatus = 3;
        }
    } else {
        mChatGroupRemoveAns.nCaplink::ContextListener::init();
        mChatGroupRemoveAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupRemoveCallback() {
}

void sCaplinkManager::chatGroupMemberAdd(MT_CTSTR group_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupMemberAddAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (mpCaplink->reqChatGroupMemberAdd(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberAddAns), group_id, static_cast<MtArray*>(&mChatMember))) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberAddAns), &::sCaplinkManager::chatGroupMemberAddCallback);
                    }
                }
            }
        } else {
            mChatGroupMemberAddAns.nCaplink::ContextListener::init();
            mChatGroupMemberAddAns.mStatus = 3;
        }
    } else {
        mChatGroupMemberAddAns.nCaplink::ContextListener::init();
        mChatGroupMemberAddAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupMemberAddCallback() {
}

void sCaplinkManager::chatGroupMemberListGet(MT_CTSTR group_id, s32 offset, s32 count) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupMemberListGetAns.nCaplink::ChatGroupMemberListGetAns::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (mpCaplink->reqChatGroupMemberListGet(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberListGetAns), group_id, offset, count)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberListGetAns), &::sCaplinkManager::chatGroupMemberListGetCallback);
                    }
                }
            }
        } else {
            mChatGroupMemberListGetAns.nCaplink::ChatGroupMemberListGetAns::init();
            mChatGroupMemberListGetAns.mStatus = 3;
        }
    } else {
        mChatGroupMemberListGetAns.nCaplink::ChatGroupMemberListGetAns::init();
        mChatGroupMemberListGetAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupMemberListGetCallback() {
}

void sCaplinkManager::chatGroupMemberReject(MT_CTSTR group_id, MT_CTSTR unique_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupMemberRejectAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (unique_id != nullptr) {
                        if (mpCaplink->reqChatGroupMemberReject(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberRejectAns), group_id, unique_id)) {
                            addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberRejectAns), &::sCaplinkManager::chatGroupMemberRejectCallback);
                        }
                    }
                }
            }
        } else {
            mChatGroupMemberRejectAns.nCaplink::ContextListener::init();
            mChatGroupMemberRejectAns.mStatus = 3;
        }
    } else {
        mChatGroupMemberRejectAns.nCaplink::ContextListener::init();
        mChatGroupMemberRejectAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupMemberRejectCallback() {
}

void sCaplinkManager::chatGroupMemberLeave(MT_CTSTR group_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupMemberLeaveAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (mpCaplink->reqChatGroupMemberLeave(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberLeaveAns), group_id)) {
                        addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupMemberLeaveAns), &::sCaplinkManager::chatGroupMemberLeaveCallback);
                    }
                }
            }
        } else {
            mChatGroupMemberLeaveAns.nCaplink::ContextListener::init();
            mChatGroupMemberLeaveAns.mStatus = 3;
        }
    } else {
        mChatGroupMemberLeaveAns.nCaplink::ContextListener::init();
        mChatGroupMemberLeaveAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupMemberLeaveCallback() {
}

void sCaplinkManager::chatGroupListGetCallback() {
}

void sCaplinkManager::chatGroupModify(MT_CTSTR group_id, MT_CTSTR group_name, s32 group_skin_id) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
        if (mIsConnection) {
            init();
            mChatGroupModifyAns.nCaplink::ContextListener::init();
            if (mpCaplink != nullptr) {
                if (group_id != nullptr) {
                    if (group_name != nullptr) {
                        if (mpCaplink->reqChatGroupModify(static_cast<nCaplink::ContextListener*>(&mChatGroupModifyAns), group_id, group_name, group_skin_id)) {
                            addListener(static_cast<nCaplink::ContextListener*>(&mChatGroupModifyAns), &::sCaplinkManager::chatGroupModifyCallback);
                        }
                    }
                }
            }
        } else {
            mChatGroupModifyAns.nCaplink::ContextListener::init();
            mChatGroupModifyAns.mStatus = 3;
        }
    } else {
        mChatGroupModifyAns.nCaplink::ContextListener::init();
        mChatGroupModifyAns.mStatus = 3;
    }
}

void sCaplinkManager::chatGroupModifyCallback() {
}

void sCaplinkManager::resourcePresetListGetCallback() {
}

void sCaplinkManager::notifyCallback() {
    mNextNotifyTime.mTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.mTime + mNotifyAns.mInterval;
    if (mNotifyAns.mProfileUpdate != 0) {
        setReqFlag(0u, false);
    }
    if (mNotifyAns.getContentTotal() == static_cast<int>(mContentData.mLength)) {
        if (mNotifyAns.mContentUpdate == 0) {
            if (mNotifyAns.mTagTotal != 0) {
                setReqFlag(2u, false);
                goto region_745ce0;
            } else {
                goto region_745ce0;
            }
        }
    }
    setReqFlag(1u, false);
    if (mNotifyAns.mTagTotal != 0) {
        setReqFlag(2u, false);
    }
    region_745ce0:;
    if (mNotifyAns.mFriendTotal != 0) {
        setReqFlag(3u, false);
    }
    if (mNotifyAns.mFriendTagContentTotal != 0) {
        setReqFlag(4u, false);
    }
    if (mNotifyAns.mFriendTagFreeTotal != 0) {
        setReqFlag(5u, false);
    }
    if (mNotifyAns.mFriendRequestReceiveTotal != 0) {
        setReqFlag(6u, false);
    }
    if (mNotifyAns.mAppNotifyTotal != 0) {
        setReqFlag(9u, false);
    }
    if (mUpdateFlag == 0) {
        mRnoMain = 16;
    }
    mMaintenanceDate.set(mNotifyAns.mMantenanceFromDatetime.ptr());
    if (!mIsMaintenance) {
        mIsMaintenance = mMaintenanceDate.mYear > 2000;
        if (mMaintenanceDate.mYear > 2000) {
            MtStringEx<21> date;
            date.format("%d/%d %d:%02d", mMaintenanceDate.mMonth, mMaintenanceDate.mDay, mMaintenanceDate.mHour, mMaintenanceDate.mMin);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_CAPLINK_MAINTENANCE, &date.mStr[0], static_cast<MT_CTSTR>(nullptr));
        }
    }
}

void sCaplinkManager::notifyAppListGetCallback() {
}

void sCaplinkManager::notifyAppReadCallback() {
}

void sCaplinkManager::report(MT_CTSTR unique_id, s8 place, MT_CTSTR detail) {
    cAutoCriticalSection(this);
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() || !mIsConnection) {
        mReportAns.::nCaplink::ContextListener::init();
        mReportAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    init();
    mReportAns.::nCaplink::ContextListener::init();
    if (mpCaplink == nullptr) {
        return;
    }
    if (unique_id == nullptr || detail == nullptr) {
        return;
    }
    MT_CHAR conv_detail[2049];
    MtMemory::clear(conv_detail, sizeof(conv_detail));
    nAutomation::encodeURL(conv_detail, detail);
    if (mpCaplink->reqReport(&mReportAns, unique_id, place, conv_detail)) {
        addListener(&mReportAns, &sCaplinkManager::reportCallback);
    }
}

void sCaplinkManager::reportCallback() {
}

void sCaplinkManager::websocketServerListGet() {
    cAutoCriticalSection(this);
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer() && mIsConnection) {
        init();
        mWebsocketServerListGetAns.init();
    } else {
        mWebsocketServerListGetAns.init();
        mWebsocketServerListGetAns.setStatus(nCaplink::ContextListener::STATUS_ERROR);
        return;
    }
    if (mpCaplink == nullptr) {
        return;
    }
    if (mpCaplink->reqWebsocketServerListGet(&mWebsocketServerListGetAns)) {
        mIsNoDispError = true;
        addListener(&mWebsocketServerListGetAns, &sCaplinkManager::websocketServerListGetCallback);
    }
}

void sCaplinkManager::websocketServerListGetCallback() {
}

void sCaplinkManager::updateMyProfile(const sCaplinkManager::cProfile& prof) {
    if (prof.mUniqueId.length() != 0) {
        mMyProfile.mUniqueId = prof.mUniqueId;
    }
    if (prof.mNickname.length() != 0) {
        mMyProfile.mNickname = prof.mNickname;
    }
    if (prof.mComment.length() != 0) {
        mMyProfile.mComment = prof.mComment;
    }
    if (prof.mIconUrl.length() != 0) {
        mMyProfile.mIconUrl = prof.mIconUrl;
        mMyProfile.mIconIndex = getIconIndex(mMyProfile.mIconUrl.ptr());
    } else if (prof.mIconIndex != 0xff) {
        mMyProfile.mIconIndex = prof.mIconIndex;
        const cIconUrl* pUrl = getIconUrlFromIndex(mMyProfile.mIconIndex);
        mMyProfile.mIconUrl = pUrl ? pUrl->getUrl() : nullptr;
    }
    if (prof.mProfilePrivacy != -1) { mMyProfile.mProfilePrivacy = prof.mProfilePrivacy; }
    if (prof.mCaptalkPrivacy != -1) { mMyProfile.mCaptalkPrivacy = prof.mCaptalkPrivacy; }
    if (prof.mFindSearch != -1) { mMyProfile.mFindSearch = prof.mFindSearch; }
    if (prof.mContentVisible != -1) { mMyProfile.mContentVisible = prof.mContentVisible; }
    if (prof.mOnlinePrivacy != -1) { mMyProfile.mOnlinePrivacy = prof.mOnlinePrivacy; }
    if (prof.mNotifyAll != -1) { mMyProfile.mNotifyAll = prof.mNotifyAll; }
    if (prof.mNotifyProfile != -1) { mMyProfile.mNotifyProfile = prof.mNotifyProfile; }
    if (prof.mNotifyFriend != -1) { mMyProfile.mNotifyFriend = prof.mNotifyFriend; }
    if (prof.mNotifyTimeline != -1) { mMyProfile.mNotifyTimeline = prof.mNotifyTimeline; }
    if (prof.mNotifyChat != -1) { mMyProfile.mNotifyChat = prof.mNotifyChat; }
    if (prof.mNotifyInvite != -1) { mMyProfile.mNotifyInvite = prof.mNotifyInvite; }
    if (prof.mNotifyMorning != -1) { mMyProfile.mNotifyMorning = prof.mNotifyMorning; }
    if (prof.mNotifyAfternoon != -1) { mMyProfile.mNotifyAfternoon = prof.mNotifyAfternoon; }
    if (prof.mNotifyEvening != -1) { mMyProfile.mNotifyEvening = prof.mNotifyEvening; }
    if (prof.mNotifyMidnight != -1) { mMyProfile.mNotifyMidnight = prof.mNotifyMidnight; }
}

bool sCaplinkManager::isEnableMessage(MT_CTSTR pMsg) {
    if (pMsg == nullptr || *pMsg == '\0') {
        return false;
    }
    MT_CHAR jp_space[8];
    convSJIStoUTF8("\xE3\x80\x80", jp_space, sizeof(jp_space));
    const u32 jp_space_len = strlen(jp_space);
    const MT_CHAR* p = pMsg;
    u32 count;
    while (*p != '\0') {
        if (*p == ' ') {
            p++;
            continue;
        }
        for (count = 0; count < jp_space_len; count++) {
            if (*p != jp_space[count]) {
                return true;
            }
            p++;
        }
    }
    return false;
}

const MtDTI& sCaplinkManager::cCaplinkListenerQueue::getDTI() const {
    return sCaplinkManager::cCaplinkListenerQueue::DTI;
}

const MtDTI& sCaplinkManager::getDTI() const {
    return sCaplinkManager::DTI;
}

const MtDTI& sCaplinkManager::cChatJoin::getDTI() const {
    return sCaplinkManager::cChatJoin::DTI;
}

void sCaplinkManager::cDate::copy(MtTime& t) {
    if (t.mTime == (MtTime::mTmTime)) {
        mYear = static_cast<unsigned short>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 20)) + 1900u);
        mMonth = static_cast<unsigned char>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16)) + 1u);
        mDay = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 12);
        mHour = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 8);
        mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
        mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
    } else {
        t.updateDate(t.mTime);
        t64 t0 = MtTime::mTmTime;
        t64 t1 = t.mTime;
        mYear = static_cast<unsigned short>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 20)) + 1900u);
        if (t0 == t1) {
            mMonth = static_cast<unsigned char>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16)) + 1u);
            mDay = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 12);
            mHour = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 8);
            mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
            mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
        } else {
            t.updateDate(t1);
            t64 t2 = MtTime::mTmTime;
            t64 t3 = t.mTime;
            mMonth = static_cast<unsigned char>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&MtTime::mTm) + 16)) + 1u);
            if (t2 != t3) {
                t.updateDate(t3);
                t64 t4 = MtTime::mTmTime;
                t64 t5 = t.mTime;
                mDay = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 12);
                if (t4 != t5) {
                    t.updateDate(t5);
                    t64 t6 = MtTime::mTmTime;
                    t64 t7 = t.mTime;
                    mHour = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 8);
                    if (t6 != t7) {
                        t.updateDate(t7);
                        t64 t8 = MtTime::mTmTime;
                        t64 t9 = t.mTime;
                        mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
                        if (t8 != t9) {
                            t.updateDate(t9);
                        }
                        mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
                    } else {
                        mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
                        mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
                    }
                } else {
                    mHour = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 8);
                    mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
                    mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
                }
            } else {
                mDay = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 12);
                mHour = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 8);
                mMin = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 4);
                mSec = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&MtTime::mTm) + 0);
            }
        }
    }
}

const MtDTI& sCaplinkManager::cGroupChatData::getDTI() const {
    return sCaplinkManager::cGroupChatData::DTI;
}

const MtDTI& sCaplinkManager::cContentData::getDTI() const {
    return sCaplinkManager::cContentData::DTI;
}

const MtDTI& sCaplinkManager::cProfile::getDTI() const {
    return sCaplinkManager::cProfile::DTI;
}

sCaplinkManager::cProfIconLoader::~cProfIconLoader() {
    if (mHandle <= 8u) {
        if (sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) {
            if (!sHttpClient::getInstance()->mClientList[mHandle].getClient()->isExecOpeningServerFlow()) {
                sHttpClient::getInstance()->mClientList[mHandle].getClient()->abort();
            }
        }
    }
    if (mpImage != nullptr) {
        MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(mpImage);
        mpImage = nullptr;
    }
    mURL.mStr[0] = 0;
    mURL.mLength = 0;
    mImageSize = 0;
    mHandle = 0;
}

const MtDTI& sCaplinkManager::cProfIconLoader::getDTI() const {
    return sCaplinkManager::cProfIconLoader::DTI;
}

const MtDTI& sCaplinkManager::cChatInfo::getDTI() const {
    return sCaplinkManager::cChatInfo::DTI;
}

const MtDTI& sCaplinkManager::cIconUrl::getDTI() const {
    return sCaplinkManager::cIconUrl::DTI;
}

inline sCaplinkManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::MyDTI sCaplinkManager::DTI("sCaplinkManager", &::cSystem::DTI, 12472ul, 0u, 0u);

inline sCaplinkManager::cIconUrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cIconUrl::MyDTI sCaplinkManager::cIconUrl::DTI("sCaplinkManager::cIconUrl", &::cCaplinkObject::DTI, 280ul, 0u, 0u);

inline sCaplinkManager::cChatInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cChatInfo::MyDTI sCaplinkManager::cChatInfo::DTI("sCaplinkManager::cChatInfo", &::cCaplinkObject::DTI, 40ul, 0u, 0u);

inline sCaplinkManager::cChatJoin::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cChatJoin::MyDTI sCaplinkManager::cChatJoin::DTI("sCaplinkManager::cChatJoin", &::cCaplinkObject::DTI, 16ul, 0u, 0u);

inline sCaplinkManager::cCaplinkListenerQueue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cCaplinkListenerQueue::MyDTI sCaplinkManager::cCaplinkListenerQueue::DTI("sCaplinkManager::cCaplinkListenerQueue", &::cCaplinkObject::DTI, 40ul, 0u, 0u);

inline sCaplinkManager::cProfIconLoader::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cProfIconLoader::MyDTI sCaplinkManager::cProfIconLoader::DTI("sCaplinkManager::cProfIconLoader", &::cCaplinkObject::DTI, 296ul, 0u, 0u);

inline sCaplinkManager::cProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cProfile::MyDTI sCaplinkManager::cProfile::DTI("sCaplinkManager::cProfile", &::cCaplinkObject::DTI, 936ul, 0u, 0u);

inline sCaplinkManager::cContentData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cContentData::MyDTI sCaplinkManager::cContentData::DTI("sCaplinkManager::cContentData", &::cCaplinkObject::DTI, 216ul, 0u, 0u);

inline sCaplinkManager::cGroupChatData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCaplinkManager::cGroupChatData::MyDTI sCaplinkManager::cGroupChatData::DTI("sCaplinkManager::cGroupChatData", &::cCaplinkObject::DTI, 272ul, 0u, 0u);

template MtTypedArray<nCaplink::cWebsocketServerInfo>::~MtTypedArray();

template MtTypedArray<nCaplink::cUserBaseInfo>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cGroupChatData>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cContentData>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cProfIconLoader>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cIconUrl>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cCaplinkListenerQueue>::~MtTypedArray();

template MtTypedArray<nCaplink::cTagInfo>::~MtTypedArray();

template MtTypedArray<nCaplink::cAchievementExtendedInfo>::~MtTypedArray();

template MtTypedArray<nCaplink::cAchievementListInfo>::~MtTypedArray();

template MtTypedArray<nCaplink::cAchievementRelationInfo>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cChatJoin>::~MtTypedArray();

template MtTypedArray<sCaplinkManager::cChatInfo>::~MtTypedArray();

template const char* MtStringEx<21>::format(const char*, ...);

