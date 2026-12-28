// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sNetworkExt.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetBuffer.h"
#include "../../MT/MtNetCore.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtNetMediator.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "Protocol/UserSession/S2C.h"
#include "aStage.h"
#include "cCharacterData.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "cNetSessionManager.h"
#include "cNetStorage.h"
#include "../../XFramework/cSystem.h"
#include "nDialog.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../XFramework/nNetworkAchievement.h"
#include "../../XFramework/nNetworkCallback.h"
#include "../../XFramework/nNetworkSession.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/np_common.h"
#include "../../generated/shared/np_npid.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sCaplinkManager.h"
#include "sDDOMain.h"
#include "sDialogBase.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sUserManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sNetworkExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sNetworkExt::MyDTI sNetworkExt::DTI("sNetworkExt", &::sNetwork::DTI, 6256ul, 0u, 0u);

MtObject* sNetworkExt::MyDTI::newInstance() const {
    return new (16u) sNetworkExt(static_cast<MtNetCore::InitParam*>(nullptr));
}

void* sNetworkExt::operator new(size_t sz, u32 align) {
    return sNetworkExt::getAllocator()->memAlloc(sz, align, sNetworkExt::DTI.getID());
}

sNetworkExt::sNetworkExt(MtNetCore::InitParam* param) : sNetwork(param) {
    setThreadSafe(true);
    mUniqueIdMyself.clear();
    mAchievementListener.setParent(this);
    mAchievementBootup = false;
    mAchievementReady = false;
    bootupAchievement();
    getAchievement()->addListener(&mAchievementListener);
    mAchievementIsAward = nNet::STATE_INIT;
    mAchievementStatus = nNet::STATE_INIT;
    mTrophyProgress = 0.0f;
    mTrophySize = 0u;
    mAchievementFlag = 0u;
    mUserIndex = -1;
    s32 userId = sUserManager::getInstance()->getInitialUserId();
    for (u32 i = 0; i < 4; i++) {
        if (sUserManager::getInstance()->getUserId(i) == userId) {
            mUserIndex = i;
            break;
        }
    }
    if (mUserIndex == -1) {
        mUserIndex = 0;
    }
    mReqShutdownContext = false;
    bootupContext(0u, 0, 0, 0);
    bootupContext(1u, 0, 0, 0);
    bootupContext(2u, 0, 0, 0);
    bootupContext(3u, 0, 0, 0);
    mpSessionManager = new (16u) nSessionManager::cNetSessionManager();
    mpLoginServer = new (16u) cNetLoginServer();
    mpGameServer = new (16u) cNetGameServer();
    mpNetStorageWorldInfo = new (16u) cNetStorage();
    mpNetStorageCharInfo = new (16u) cNetStorage();
    mStateErrorDialog = false;
    resetErrorDisp();
    MtNetServiceError::getInstance()->addTarget(this);
    mReserveErrComId = -1;
    mOldSignInLevel = 0;
    mIsSignOut = false;
    mIsUnlink = false;
    mIsAvailableDialog = false;
    mIsToLauncher = false;
    mWorldServerTime = MtTime::getCurrent();
    mLocalSystemTime = 0;
    mTotalDeltaTime = 0;
    mSaveCharTime = MtTime::getCurrent();
    mUpdateTime = 0u;
    mSlotNo = 0;
    memset(mLoginAnnounce, 0, sizeof(mLoginAnnounce));
    mAFKLogoutTime = 3600u;
    mCharacterMaxNum = 0;
    mMyPawnMaxNum = 16;
    mRentedPawnMaxNum = 16;
    mBasePeriodicTime = 30u;
    mReserveJoinParty = false;
    mIsQuickPartyJoin = false;
    mJoinPartyWait = false;
    mJoinPartyWaitAnnounce = false;
    clearReserveJob();
    clearPartyMatchType();
    mLeaveOnTheWayBusy = false;
    mLeaveOnTheWayAnswer = false;
    mLeaveOnTheWayResult = false;
    mLeaveOnTheWayTimer = 0.0f;
    mBigCycleState = BIG_CYCLE_STATE_ERROR;
    mFriendListMax = 0u;
    mClanMemberMax = 0u;
    mClanIntervalTime = 0x93a80u;
    mRecentListMax = 0u;
    mBlackListMax = 0u;
    mGroupChatMemberMax = 0u;
    mTitleUpdateRno = TITLE_UPDATE_SUSPEND;
    mTitleUpdateErrorNo = TITLE_UPDATE_SUSPEND;
}

__attribute__((noinline)) sNetworkExt::~sNetworkExt() {
    DDON_STUB("sNetworkExt::~sNetworkExt")
    /* stub */
}

void sNetworkExt::init() {
    nNetwork::Session* pSession = mpSession[0];
    if (pSession != nullptr) {
        pSession->mAttr |= 1u;
    }
    getSessionManager()->setup();
    mEntryBoardId = 0;
    mEntryBoardPartyReserve = false;
    mIsEntryBoardItem = false;
    mIsEntryItemLeader = false;
    mEntryBoardReadyWait = false;
    mEntryBoardReadyWaitAnnounce = false;
    mEntryBoardReady = false;
    nNet::resetEntryBoardInfo(mMyBoardInfo);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemInfoPacket();
    for (u32 i = 0; i < 5; i++) {
        clearEntryInviteInfo(mEntryInvitedList[i]);
    }
    mEntryInviteAnnounce = false;
    clearEntryInviteInfo(mSaveEntryInvitedInfo);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearMyClanParam();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanDirectInvitedInfo();
    mIsApplyClan = false;
    mIsClanScoutEntry = false;
    mIsClanUpdate = false;
    mClanInvitedNum = 0;
    mClanApprovedNum = 0;
    mIsClanEnable = true;
    mIsClanBaseRelease = false;
    mLastClanLeaveTime = 0;
    clearFriendInfo();
    mReserveErrComId = -1;
    mPartyMatchType = MATCH_TYPE_UNKNOWN;
}

void sNetworkExt::clearAllEntryBoardInfo() {
    mEntryBoardId = 0;
    mEntryBoardPartyReserve = false;
    mIsEntryBoardItem = false;
    mIsEntryItemLeader = false;
    mEntryBoardReadyWait = false;
    mEntryBoardReadyWaitAnnounce = false;
    mEntryBoardReady = false;
    nNet::resetEntryBoardInfo(mMyBoardInfo);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemListPacket();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearEntryBoardItemInfoPacket();
    for (u32 i = 0; i < 5; i++) {
        clearEntryInviteInfo(mEntryInvitedList[i]);
    }
    mEntryInviteAnnounce = false;
    clearEntryInviteInfo(mSaveEntryInvitedInfo);
}

void sNetworkExt::clearMyClanInfo() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearMyClanParam();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearClanDirectInvitedInfo();
    mIsApplyClan = false;
    mIsClanScoutEntry = false;
    mIsClanUpdate = false;
    mClanInvitedNum = 0;
    mClanApprovedNum = 0;
    mIsClanEnable = true;
    mIsClanBaseRelease = false;
    mLastClanLeaveTime = 0;
}

void sNetworkExt::clearFriendInfo() {
    mIsAppliedFriend = false;
    cNetGameServer* v0_8 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (v0_8->mFriendList.mLength != 0) {
        u32 v0_0 = v0_8->mFriendList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_8->mFriendList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_8->mFriendList.mpArray[i0_3];
                v1_0 = v0_8->mFriendList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    v0_8->mFriendList.mLength = 0;
    if (v0_8->mApplyingFriendList.mLength != 0) {
        u32 v3_0 = v0_8->mApplyingFriendList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (v0_8->mApplyingFriendList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete v0_8->mApplyingFriendList.mpArray[i3_3];
                v4_0 = v0_8->mApplyingFriendList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mApplyingFriendList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mApplyingFriendList.mpArray));
    }
    v0_8->mApplyingFriendList.mpArray = nullptr;
    v0_8->mApplyingFriendList.mBufsiz = 0;
    v0_8->mApplyingFriendList.mLength = 0;
    if (v0_8->mApprovingFriendList.mLength != 0) {
        u32 v6_0 = v0_8->mApprovingFriendList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (v0_8->mApprovingFriendList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete v0_8->mApprovingFriendList.mpArray[i6_3];
                v7_0 = v0_8->mApprovingFriendList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_8->mApprovingFriendList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_8->mApprovingFriendList.mpArray));
    }
    v0_8->mApprovingFriendList.mpArray = nullptr;
    v0_8->mApprovingFriendList.mBufsiz = 0;
    v0_8->mApprovingFriendList.mLength = 0;
}

void sNetworkExt::final() {
    getSessionManager()->remove();
    shutdownSession();
}

void sNetworkExt::reset() {
    this->sNetwork::reset();
}

void sNetworkExt::moveBefore() {
    const u32 AUTO_BOOTUP_CONTEXT_NUM = 4;
    for (u32 i = 0; i < AUTO_BOOTUP_CONTEXT_NUM; ++i) {
        const s32 service = sNetwork::getInstance()->getServiceState(i, 0);
        if (service == SERVICE_STATE_NULL) {
            sNetwork::getInstance()->bootupContext(i, 0, 0, 0);
        }
    }
    if (mReqShutdownContext) {
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(-1, 0)) {
            cNetGameServer* pGameServer = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
            if (pGameServer != nullptr) {
                pGameServer->logout();
            }
            shutdownCore();
            setReqShutdownContext(false);
        }
    }
    if (signOutCheck()) {
        if (errorCheck()) {
            mStateErrorDialog = true;
        }
    } else {
        if (mReserveErrComId >= 0) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqErrorDialog(static_cast<u32>(mReserveErrComId), nError::ERROR_CODE_CLIENT_REQ_ERROR);
            mReserveErrComId = -1;
        }
    }
    if (mStateErrorDialog) {
        if (!isDispErrorDialog()) {
            mStateErrorDialog = false;
        }
    } else {
        if (errorCheck()) {
            mStateErrorDialog = true;
        }
    }
    moveErrorDispManager();
}

bool sNetworkExt::signOutCheck() {
    if (!mIsSignOut) {
        const u32 user_index = getUserIndex();
        if (isSignInChange(user_index, 0)) {
            s32 level = getSignInLevel(user_index, 0);
            s32 oldLevel = mOldSignInLevel;
            mOldSignInLevel = level;
            if (oldLevel != 0) {
                if (!((oldLevel == 1) && (level == 1))) {
                    if (mOldSignInLevel == 1) {
                        mIsSignOut = true;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->disconnect(true);
                        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->logout();
                        } else {
                            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGameSvConnectStatus() == NET_STAT_REQ) {
                                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->disconnect(true);
                            }
                        }
                        return true;
                    }
                }
            } else {
                static_cast<sDDOMain*>(sMain::getInstance())->isFromLauncher();
            }
            return false;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

bool sNetworkExt::errorCheck() {
    const u32 user_index = getUserIndex();
    switch (sNetwork::getInstance()->getServiceState(user_index, 0)) {
        case SERVICE_STATE_AUTH:
            return false;
        case SERVICE_STATE_ERROR: {
            MtNetError err;
            sNetwork::getInstance()->getServiceError(user_index, &err, 0);
            return true;
        }
        default: {
            if (isSignOut()) {
                s32 ret = sDialogBase::getInstance()->reqNativeMsgDialog(nDialog::MSG_NO_NET_ERR_CONTEXT_LOST);
                if (ret == 0) {
                    setIsSignOut(false);
                    setIsToLauncher(true);
                }
                return true;
            }
            if (isUnlink()) {
                return false;
            }
            MtNetError err;
            if (isAvailableDialog() && !getContext(getUserIndex(), 0)->isPhysicalLink()) {
                err.mNo = MtNetError::GENERAL | MtNetError::CAUSE_CONTEXT_LINK_STATE_INACTIVE;
                err.mCause = MtNetError::ECAUSE_NONE;
                err.mNative = MtNetError::GENERAL;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->disconnect(true);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->disconnect(true);
                setIsUnlink(true);
                s32 msgNo = nDialog::MSG_NO_NET_ERR_LINK_STATE_INACTIVE;
                void (*pFunc)() = sDialogBase::callbackReturnLauncher;
                if (sGame::getInstance()->isPlayerEditNow()) {
                    msgNo = sDialogBase::getInstance()->convReturnMsgNo(msgNo);
                    pFunc = sDialogBase::callbackOffline;
                }
                sDialogBase::getInstance()->request(static_cast<nDialog::MSG_NO>(msgNo), nDialog::DLOG_TYPE_OK, nDialog::DLOG_ATTR_NETWORK_ERROR, nDialog::DLOG_PRIO_HIGH, &err, nullptr, nullptr, pFunc, nullptr, nullptr, nullptr);
                setIsToLauncher(true);
                return true;
            }
            return false;
        }
        case SERVICE_STATE_FATAL: {
            MtNetError err;
            sNetwork::getInstance()->getServiceError(user_index, &err, 0);
            return true;
        }
    }
}

bool sNetworkExt::isDispErrorDialog() {
    if (MtNetServiceError::getInstance()->isExist() || sDialogBase::getInstance()->getResult(mErrorDialogHandle, false) == nDialog::RLT_CONTINUE) {
        return true;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isDispErrorDialog()) {
        return true;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isDispErrorDialog()) {
        return true;
    }
    if (sCaplinkManager::getInstance()->isDispErrorDialog()) {
        return true;
    }
    const nDialog::stInfo& info = sDialogBase::getInstance()->getCurrentInfo();
    if (sDialogBase::getInstance()->isActiveInfo(info) && (info.attr & nDialog::DLOG_ATTR_NETWORK_ERROR) != 0) {
        return true;
    }
    return false;
}

void sNetworkExt::move() {
    moveBefore();
    getContext(static_cast<u32>(mUserIndex), 0);
    getLoginServer()->move();
    getGameServer()->move();
    mpSessionManager->move();
    mpNetStorageWorldInfo->move();
    mpNetStorageCharInfo->move();
    updateWorldServerTime();
    updateEntryBoardAliveTimer();
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isLeaveOnTheWayBusy()) {
        if (mLeaveOnTheWayTimer > 0.0f) {
            mLeaveOnTheWayTimer = mLeaveOnTheWayTimer - sMain::getInstance()->mDeltaTime;
        }
    }
    this->sNetwork::move();
    u64 v0_0 = mAchievementFlag;
    if (v0_0 != 0) {
        if (mAchievementStatus != nNet::STATE_WAIT) {
            for (s32 i = 0; i <= 12; i = i + 1) {
                if (((v0_0 >> (i & 63)) & 1ul) != 0) {
                    getAchievement()->award(mUserIndex, i);
                    mAchievementStatus = nNet::STATE_WAIT;
                    return;
                }
            }
        }
    }
}

void sNetworkExt::updateWorldServerTime() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        MtNetTime::Total total_time = MtNetTime::mInstance.getTotalTime() + 3600000;
        if (total_time > mUpdateTime + 3600000) {
            requestGetServerRealTime();
        }
    }
    t64 nowTime = sceKernelGetProcessTime() / 1000;
    s32 deltaTime;
    if (mLocalSystemTime <= 0) {
        mLocalSystemTime = nowTime;
    }
    deltaTime = static_cast<s32>(nowTime - mLocalSystemTime);
    mTotalDeltaTime += deltaTime;
    mLocalSystemTime = nowTime;
    if (mTotalDeltaTime >= 1000) {
        mWorldServerTime.mTime += mTotalDeltaTime / 1000;
        mTotalDeltaTime %= 1000;
    }
}

void sNetworkExt::updateEntryBoardAliveTimer() {
    if (isEntryBoardItem()) {
        f32 oldTimer = mEntryBoardAliveTimer;
        mEntryBoardAliveTimer -= sMain::getInstance()->getDeltaTime();
        if (mEntryBoardAliveTimer < 0.0f) {
            mEntryBoardAliveTimer = 0.0f;
        }
        u32 minute = 30;
        f32 checkTime = 54000.0f;
        if (oldTimer > checkTime && mEntryBoardAliveTimer <= checkTime) {
            if (isEntryLeader()) {
                MT_CHAR tmpMsg[10];
                snprintf(tmpMsg, sizeof(tmpMsg), "%d", minute);
                sGUIExt* pGui = static_cast<sGUIExt*>(sGUI::getInstance());
                pGui->requestInfomation(sGUIExt::INFO_FLAG_ENTRY_BOARD_TIMEOUT, pGui->getMsgFromIdxInfo(pGui->getMsgCommonDialog(), 102), tmpMsg, nullptr, true);
            }
        }
    }
    if (isEntryBoardReadyWait()) {
        mEntryBoardReadyWaitTimer -= sMain::getInstance()->getDeltaTime();
        if (mEntryBoardReadyWaitTimer < 0.0f) {
            mEntryBoardReadyWaitTimer = 0.0f;
        }
    }
}

void sNetworkExt::createProperty(MtPropertyList& s) {
    this->sNetwork::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateTime", &mUpdateTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBasePeriodicTime", &mBasePeriodicTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpLoginServer", reinterpret_cast<MtObject* *>(&mpLoginServer), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpGameServer", reinterpret_cast<MtObject* *>(&mpGameServer), 0u, 0u);
}

void sNetworkExt::createMenu(MtPropertyList& s) {
}

MtUI* sNetworkExt::createUI(MtProperty& prop) {
    return this->sNetwork::createUI(prop);
}

void sNetworkExt::requestAward(s32 id) {
    if (mAchievementReady) {
        if (id <= 63) {
            mAchievementFlag = static_cast<u64>(static_cast<unsigned long>(mAchievementFlag) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(id) & 63)));
        }
    }
}

void sNetworkExt::startTrophy() {
    getAchievement()->start();
}

bool sNetworkExt::setTrophyVolume(f32 vol) {
    nNetwork::nAchievement::Object* t0 = getAchievement();
    s32 t2 = t0->mState;
    if (t2 == 1) {
        nNetwork::nAchievement::Object* t3 = getAchievement();
        bool t4 = t3->setVolume(vol);
        return true;
    } else {
        return false;
    }
}

void sNetworkExt::cAchievementListener::onInitComplete(u64 option, MtNetError* err) {
    if (err != nullptr) {
        return;
    }
    mpParent->mAchievementBootup = true;
    mpParent->mTrophySize = option;
}

void sNetworkExt::cAchievementListener::onStartComplete(MtNetError* err) {
    if (err != nullptr) {
        return;
    }
    mpParent->mAchievementReady = true;
}

void sNetworkExt::cAchievementListener::onGetInfoComplete(s32 user_index, s32 id, bool is_award, MtNetError* err) {
    if (err != nullptr) {
        mpParent->mAchievementIsAward = nNet::STATE_ERROR;
    } else {
        if (is_award) {
            mpParent->mAchievementIsAward = nNet::STATE_SUCCESS;
        } else {
            mpParent->mAchievementIsAward = nNet::STATE_END;
        }
    }
}

void sNetworkExt::cAchievementListener::onAwardComplete(s32 user_index, s32 id, MtNetError* err) {
    mpParent->mAchievementStatus = err == nullptr ? nNet::STATE_SUCCESS : nNet::STATE_ERROR;
    if (id < 64) {
        mpParent->mAchievementFlag &= ~(1ul << id);
    }
}

void sNetworkExt::requestNetworkErrorDialog(s32 errNo) {
    MtNetError err;
    err.mNo = errNo;
    err.mCause = 0;
    err.mNative = 0;
    aStage* pStage = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (pStage != nullptr && pStage->mLoadNgFlag) {
        return;
    }
    MtNetServiceError::getInstance()->add(1, &err, this);
}

void sNetworkExt::reserveNetworkErrorDialog(s32 comId) {
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLogin()) {
        return;
    }
    mReserveErrComId = comId;
}

void sNetworkExt::cancelReserveNetworkErrorDialog(s32 comId) {
    if (mReserveErrComId != comId) {
        return;
    }
    mReserveErrComId = -1;
}

bool sNetworkExt::setNetworkErrorDialog(s32 level, const MtNetError& err, s32 index) {
    nDialog::MSG_NO msgNo = nDialog::MSG_NO_FREE;
    const nDialog::DLOG_ATTR addAttr = nDialog::DLOG_ATTR_NONE;
    switch (static_cast<s32>(err.mNo & 0xFFFFFF00)) {
        case MtNetError::METHOD_CONTEXT_MOVE:
            switch (err.mNo & 0xFF) {
                case MtNetError::CAUSE_CONTEXT_LOST_AUTH:
                    msgNo = nDialog::MSG_NO_NET_ERR_CONTEXT_LOST;
                    break;
                case MtNetError::CAUSE_CONTEXT_LINK_STATE_INACTIVE:
                    msgNo = nDialog::MSG_NO_NET_ERR_LINK_STATE_INACTIVE;
                    break;
            }
            break;
        case MtNetError::METHOD_CONTEXT_START:
            msgNo = (err.mNo & 0xFF) == 0x31 ? nDialog::MSG_NO_NET_ERR_CONTEXT_START_ABORT : nDialog::MSG_NO_NET_ERR_CONTEXT_START_FAIL;
            break;
        default:
            switch (err.mNo) {
                case 0x40000001:
                    msgNo = nDialog::MSG_NO_SV_ERR_CONNECT_FAIL;
                    break;
                case 0x40000002:
                    msgNo = nDialog::MSG_NO_SV_ERR_DISCONNECTED;
                    break;
                case 0x40000003:
                    msgNo = nDialog::MSG_NO_SV_ERR_LOGIN_FAIL;
                    break;
                case 0x40000004:
                    msgNo = nDialog::MSG_NO_SV_ERR_DIFFERENT_VERSION;
                    break;
            }
            break;
    }
    if (msgNo == nDialog::MSG_NO_FREE) {
        MT_CTSTR pMsg = nullptr;
        MT_CTSTR pMsg2 = nullptr;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isSearchErrorMessage(err.mNo, &pMsg, &pMsg2)) {
            mErrorDialogHandle = sDialogBase::getInstance()->request(msgNo, nDialog::DLOG_TYPE_OK, static_cast<nDialog::DLOG_ATTR>(nDialog::DLOG_ATTR_NETWORK_ERROR | nDialog::DLOG_ATTR_NET_SERVICE_ERROR | addAttr), nDialog::DLOG_PRIO_HIGH, &err, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
            if (mErrorDialogHandle != 0xFFFFFFFF) {
                sDialogBase::getInstance()->setFreeMessage(mErrorDialogHandle, pMsg);
                return true;
            }
            return false;
        }
        switch (level) {
            case 1:
                msgNo = nDialog::MSG_NO_NET_ERR_DEFAULT_REQUEST;
                break;
            case 2:
                msgNo = nDialog::MSG_NO_NET_ERR_DEFAULT_SERVICE;
                break;
            case 3:
                msgNo = nDialog::MSG_NO_NET_ERR_DEFAULT_CONTEXT;
                break;
        }
    }
    if (msgNo != nDialog::MSG_NO_FREE) {
        mErrorDialogHandle = sDialogBase::getInstance()->request(msgNo, nDialog::DLOG_TYPE_OK, static_cast<nDialog::DLOG_ATTR>(nDialog::DLOG_ATTR_NETWORK_ERROR | nDialog::DLOG_ATTR_NET_SERVICE_ERROR | addAttr), nDialog::DLOG_PRIO_HIGH, &err, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
        if (mErrorDialogHandle != 0xFFFFFFFF) {
            return true;
        }
    }
    return false;
}

void sNetworkExt::closeErrorDisp() {
    MtNetServiceError::getInstance()->clear();
    mErrorDispPhase = 0;
}

void sNetworkExt::setWorldServerTime(MtTime time, u16 msec) {
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mWorldServerTime.mTime = time.mTime;
    mTotalDeltaTime = msec;
    mLocalSystemTime = static_cast<t64>(sceKernelGetProcessTime() / 1000ul);
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sNetworkExt::requestGetServerRealTime() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendGetRealTime();
    mUpdateTime = MtNetTime::mInstance.getTotalTime() + 0x36EE80ul;
}

s32 sNetworkExt::getCharacterIdFromSlotNo(s32 slotNo) {
    if (slotNo <= -1) {
        if (static_cast<unsigned int>(getSlot()) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters.mLength) {
            return static_cast<s32>(static_cast<CDataCharacterListInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters.mpArray[getSlot()])->m_CharacterListElement.m_BaseInfo.m_unCharacterID);
        }
    } else {
        if (static_cast<unsigned int>(slotNo) < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters.mLength) {
            return static_cast<s32>(static_cast<CDataCharacterListInfo*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mCharacters.mpArray[slotNo])->m_CharacterListElement.m_BaseInfo.m_unCharacterID);
        }
    }
    return -1;
}

bool sNetworkExt::reqSaveCharInfo(cCharacterData* pCharData, bool isForce) {
    if (!isForce) {
        const s64 saveWaitTime = 1800;
        s64 pastTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->mWorldServerTime.mTime - mSaveCharTime.mTime;
        if (pastTime < saveWaitTime) {
            return false;
        }
    }
    s32 charId = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId();
    if (charId < 0) {
        return false;
    }
    mSaveCharTime.mTime = mWorldServerTime.mTime;
    return mpNetStorageCharInfo->saveNativeCharStorage(pCharData, charId, true);
}

void sNetworkExt::resetSaveCharTime() {
    this->mSaveCharTime = this->getWorldServerTime();
}

u32 sNetworkExt::calcPeriodicTime(f32 rate) {
    return static_cast<unsigned int>(static_cast<long>(rate * static_cast<float>(mBasePeriodicTime)));
}

void sNetworkExt::clrNotifySync(u32& flag, s32 memberIndex) {
    flag &= ~(1 << memberIndex);
}

void sNetworkExt::clrNotifySyncAll(u32& flag) {
    flag = 0;
}

void sNetworkExt::setNotifySync(u32& flag, s32 memberIndex) {
    if (memberIndex > 31) {
        return;
    }
    flag |= 1 << memberIndex;
}

bool sNetworkExt::isNotifySync(u32& flag, s32 memberIndex) {
    if (!sGame::getInstance()->isParty(memberIndex)) {
        return true;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isPawn(memberIndex)) {
        return true;
    }
    return (flag & (1u << memberIndex)) != 0;
}

void sNetworkExt::clrNotifySyncJoinMember(s32 memberIndex) {
}

void sNetworkExt::setClanBaseRelease(bool flag) {
    mIsClanBaseRelease = flag;
}

bool sNetworkExt::isBelongClan() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0;
}

bool sNetworkExt::isClanLeader() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        return sGame::getInstance()->mCharData.mCharData.mCardClan.mMyPost == 1;
    } else {
        return false;
    }
}

bool sNetworkExt::isApplyClan() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        return false;
    } else {
        return mIsApplyClan;
    }
}

bool sNetworkExt::isClanScoutEntry() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        return false;
    } else {
        return mIsClanScoutEntry;
    }
}

bool sNetworkExt::isClanInterval() {
    return mClanIntervalTime >= static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
}

bool sNetworkExt::isClanIntervalMember(const CClanMemberInfo& info) {
    return mClanIntervalTime >= static_cast<unsigned long>(mWorldServerTime.getTime() - info.m_llLeaveTime);
}

u64 sNetworkExt::getClanIntervalRemainTime() {
    if (mLastClanLeaveTime != 0) {
        t64 remainTime = mClanIntervalTime - (mWorldServerTime.mTime - mLastClanLeaveTime);
        if (remainTime > 0) {
            return remainTime;
        }
    }
    return 0;
}

bool sNetworkExt::isClanPermission(nClan::E_CLAN_PERMISSION permission, const CClanMemberInfo* pInfo) {
    if (pInfo == nullptr) {
        pInfo = getMyClanMemberInfoFromCharId(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId());
        if (pInfo == nullptr) {
            return false;
        }
    }
    u32 checkPermission = pInfo->m_unPermission;
    return (checkPermission & (1 << permission)) != 0;
}

CClanMemberInfo* sNetworkExt::getMyClanMemberInfoFromCharId(u32 characterId) {
    u32 v0_3 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mLength;
    MtObject* v2_0;
    if (v0_3 == 0) {
        v2_0 = nullptr;
    } else {
        MtObject* * v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mpArray;
        for (u32 i = 0;;) {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[i]) + 64)) != characterId) {
                if ((i + 1u) < v0_3) {
                    i = i + 1u;
                } else {
                    break;
                }
            } else {
                v2_0 = v0_1[i];
                return static_cast<CClanMemberInfo*>(v2_0);
            }
        }
        v2_0 = nullptr;
    }
    return static_cast<CClanMemberInfo*>(v2_0);
}

u32 sNetworkExt::getMyClanId() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID;
}

MT_CTSTR sNetworkExt::getMyClanNickname() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanUserParam.m_wstrShortName.ptr();
    } else {
        return "";
    }
}

bool sNetworkExt::isClanMember(u32 characterId) {
    u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mLength;
    if (v0_1 != 0) {
        MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mpArray;
        for (u32 i = 0;;) {
            const CClanMemberInfo* pInfo = static_cast<const CClanMemberInfo*>(v0_4[i]);
            if (pInfo != nullptr) {
                if (pInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID == characterId) {
                    return true;
                }
            }
            if ((i + 1u) < v0_1) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

const ClanMemberInfoVec& sNetworkExt::getMyClanMemberListRef() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->mpGameServer->mMyClanMemberList;
}

bool sNetworkExt::isClanInvited() {
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) && (mClanInvitedNum != 0)) {
        return true;
    }
    return false;
}

bool sNetworkExt::isClanApproved() {
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) && (mClanApprovedNum != 0)) {
        return true;
    }
    return false;
}

bool sNetworkExt::isEnableCreateClan() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) {
        if (!mIsClanScoutEntry && !mIsApplyClan) {
            return mClanIntervalTime < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
        }
        return false;
    } else {
        return mClanIntervalTime < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
    }
}

void sNetworkExt::reqCreateClanDisableAnnounce() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) {
        if (mIsClanScoutEntry) {
            sGUI* t0 = sGUI::getInstance();
            static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 383u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        } else {
            if (mIsApplyClan) {
                sGUI* t1 = sGUI::getInstance();
                static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 384u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
            } else {
                sGUI* t2 = sGUI::getInstance();
                if (mClanIntervalTime < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime)) {
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                } else {
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 445u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
    } else {
        sGUI* t2 = sGUI::getInstance();
        if (mClanIntervalTime < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime)) {
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        } else {
            static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 445u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        }
    }
}

bool sNetworkExt::isEnableClanScoutEntry() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) {
        if (mIsClanScoutEntry) {
            return false;
        } else {
            return !mIsApplyClan;
        }
    } else {
        return true;
    }
}

void sNetworkExt::reqClanScoutEntryDisableAnnounce() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        sGUI* t0 = sGUI::getInstance();
        static_cast<sGUIExt*>(t0)->requestAnnounce(static_cast<sGUIExt*>(t0)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t0)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
    } else {
        sGUI* t1 = sGUI::getInstance();
        if (mIsApplyClan) {
            static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 494u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        } else {
            static_cast<sGUIExt*>(t1)->requestAnnounce(static_cast<sGUIExt*>(t1)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t1)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
        }
    }
}

u32 sNetworkExt::getClanDirectInvitedNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mClanDirectInvitedList.mLength;
}

void sNetworkExt::setClanMemberMax(u32 num) {
    mClanMemberMax = num;
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (t0->mMyClanMemberList.mBufsiz < num) {
        void* t1 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(num) * 8, 16u);
        memset(t1, 0, static_cast<size_t>(num) * 8);
        memcpy(t1, static_cast<const void*>(t0->mMyClanMemberList.mpArray), static_cast<size_t>(t0->mMyClanMemberList.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(t0->mMyClanMemberList.mpArray));
        t0->mMyClanMemberList.mpArray = static_cast<MtObject* *>(t1);
        t0->mMyClanMemberList.mBufsiz = num;
    }
}

bool sNetworkExt::isClanBaseInfoValid() const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->isReceived();
    } else {
        return false;
    }
}

const CClanFunctionInfo& sNetworkExt::getClanFunctionInfo() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->m_FunctionInfo;
}

const CPawnExpeditionInformation& sNetworkExt::getPawnExpeditionInfo() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->m_PawnExpeditionInfo;
}

u8 sNetworkExt::getClanPawnSallyState() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->m_PawnExpeditionInfo.m_ucSallyStatus;
}

const MtTypedArray<CDataCommonU32>& sNetworkExt::getClanMyPawnList() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->m_PartnerPawnInfo.m_MyPartnerPawnList;
}

const MtTypedArray<CDataCommonU32>& sNetworkExt::getClanMemberPawnList() const {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getClanBaseGetInfoResPacket()->m_PartnerPawnInfo.m_MemberPartnerPawnList;
}

bool sNetworkExt::isFriend(u32 characterId) {
    u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mLength;
    if (v0_1 != 0) {
        MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mpArray;
        for (u32 i = 0;;) {
            const CDataFriendInfo* pInfo = static_cast<const CDataFriendInfo*>(v0_4[i]);
            if (pInfo != nullptr) {
                if (pInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID == characterId) {
                    return true;
                }
            }
            if ((i + 1u) < v0_1) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

void sNetworkExt::setFriendListMax(u32 num) {
    mFriendListMax = num;
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (t0->mFriendList.mBufsiz < num) {
        void* t1 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(num) * 8, 16u);
        memset(t1, 0, static_cast<size_t>(num) * 8);
        memcpy(t1, static_cast<const void*>(t0->mFriendList.mpArray), static_cast<size_t>(t0->mFriendList.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(t0->mFriendList.mpArray));
        t0->mFriendList.mpArray = static_cast<MtObject* *>(t1);
        t0->mFriendList.mBufsiz = num;
    }
}

void sNetworkExt::setGroupChatMemberMax(u32 num) {
    mGroupChatMemberMax = num;
    cNetGameServer* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    if (t0->mGroupChatMemberList.mBufsiz < num) {
        void* t1 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(num) * 8, 16u);
        memset(t1, 0, static_cast<size_t>(num) * 8);
        memcpy(t1, static_cast<const void*>(t0->mGroupChatMemberList.mpArray), static_cast<size_t>(t0->mGroupChatMemberList.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(t0->mGroupChatMemberList.mpArray));
        t0->mGroupChatMemberList.mpArray = static_cast<MtObject* *>(t1);
        t0->mGroupChatMemberList.mBufsiz = num;
    }
}

void sNetworkExt::updateCommunityMyInfo() {
}

void sNetworkExt::clearEntryInviteInfoAll() {
    for (u32 i = 0; i < 5; i++) {
        clearEntryInviteInfo(mEntryInvitedList[i]);
    }
    mEntryInviteAnnounce = false;
}

void sNetworkExt::clearEntryInviteInfo(sNetworkExt::stEntryInvitedInfo& info) {
    info.mHostInfo.m_unCharacterID = 0;
    if (info.mHostInfo.m_CharacterName.m_wstrFirstName.value != nullptr) {
        if ("" != info.mHostInfo.m_CharacterName.m_wstrFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.mHostInfo.m_CharacterName.m_wstrFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.mHostInfo.m_CharacterName.m_wstrFirstName.value));
            }
            info.mHostInfo.m_CharacterName.m_wstrFirstName.value = nullptr;
        }
    }
    if (info.mHostInfo.m_CharacterName.m_wstrLastName.value != nullptr) {
        if ("" != info.mHostInfo.m_CharacterName.m_wstrLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.mHostInfo.m_CharacterName.m_wstrLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.mHostInfo.m_CharacterName.m_wstrLastName.value));
            }
            info.mHostInfo.m_CharacterName.m_wstrLastName.value = nullptr;
        }
    }
    if (info.mHostInfo.m_wstrClanName.value != nullptr) {
        if ("" != info.mHostInfo.m_wstrClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.mHostInfo.m_wstrClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.mHostInfo.m_wstrClanName.value));
            }
            info.mHostInfo.m_wstrClanName.value = nullptr;
        }
    }
    info.mEntryBoardId = 0;
    info.mEntryId = 0;
}

bool sNetworkExt::isEntryBoardItem() {
    return mIsEntryBoardItem;
}

bool sNetworkExt::isEntryLeader() {
    if (!mIsEntryBoardItem && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader();
    } else {
        return mIsEntryItemLeader;
    }
}

u64 sNetworkExt::getMyEntryBoardId() {
    if (mIsEntryBoardItem) {
        return mEntryBoardId;
    } else {
        return 0;
    }
}

bool sNetworkExt::enableEntryBoardExtend() {
    if (mIsEntryBoardItem) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLeader()) {
                if (54000.0f > mEntryBoardAliveTimer) {
                    return true;
                }
            }
        } else {
            if (mIsEntryItemLeader) {
                if (54000.0f > mEntryBoardAliveTimer) {
                    return true;
                }
            }
        }
    }
    return false;
}

void sNetworkExt::setEntryBoardReadyWait(bool wait) {
    mEntryBoardReadyWait = wait;
    mEntryBoardReadyWaitAnnounce = wait;
    mEntryBoardReady = false;
}

void sNetworkExt::clearEntryInviteInfoBoardId(u64 boardId, u32 entryId) {
    for (u32 i = 0; i < 5; i++) {
        if (!isEmptyEntryInviteInfo(mEntryInvitedList[i])) {
            if (mEntryInvitedList[i].mEntryBoardId == boardId && mEntryInvitedList[i].mEntryId == entryId) {
                clearEntryInviteInfo(mEntryInvitedList[i]);
            }
        }
    }
    compactEntryInviteList();
}

const sNetworkExt::stEntryInvitedInfo& sNetworkExt::getEntryInviteInfo(u32 index) const {
    return mEntryInvitedList[(index <= 4u) ? index : 0u];
}

const sNetworkExt::stEntryInvitedInfo* sNetworkExt::getEntryInviteInfoRecent() const {
    for (s32 i = 4; i >= 0; i--) {
        if (!isEmptyEntryInviteInfo(mEntryInvitedList[i])) {
            return &mEntryInvitedList[i];
        }
    }
    return nullptr;
}

u32 sNetworkExt::getEntryInviteNum() {
    u32 num = 0;
    for (u32 i = 0; i < 5; i++) {
        if (mEntryInvitedList[i].mHostInfo.m_unCharacterID > 0) {
            num++;
        }
    }
    return num;
}

s32 sNetworkExt::getEntryInviteIdRecent() const {
    for (s32 i = 4; i >= 0; i--) {
        if (!isEmptyEntryInviteInfo(mEntryInvitedList[i])) {
            return i;
        }
    }
    return -1;
}

void sNetworkExt::saveEntryInviteInfo(u32 index) {
    const stEntryInvitedInfo& info = static_cast<sNetworkExt*>(sNetwork::getInstance())->getEntryInviteInfo(index);
    copyEntryInviteInfo(mSaveEntryInvitedInfo, info);
}

bool sNetworkExt::setEntryInvite(CCommunityCharacterBaseInfo& hostInfo, u64 boardId, u32 entryId) {
    if (mIsEntryBoardItem) {
        return false;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isPartyLarge(true)) {
        return false;
    }
    if ((boardId >> 32) == 3) {
        if (!sQuestManagerExt::getInstance()->isEnableCycleQuest()) {
            return false;
        }
    }
    stEntryInvitedInfo* pInfo = getEntryInviteInfo(hostInfo);
    if (pInfo == nullptr) {
        pInfo = getEmptyEntryInviteInfo();
        if (pInfo == nullptr) {
            clearEntryInviteInfoOld();
            pInfo = getEmptyEntryInviteInfo();
            if (pInfo == nullptr) {
                return false;
            }
        }
    }
    pInfo->mHostInfo = hostInfo;
    pInfo->mEntryBoardId = boardId;
    pInfo->mEntryId = entryId;
    MtString charName;
    cGUIUtility::makeCharName(
        charName,
        nGUIExt::NAME_TYPE_FULL_FULL,
        pInfo->mHostInfo.m_CharacterName.m_wstrFirstName.ptr(),
        pInfo->mHostInfo.m_CharacterName.m_wstrLastName.ptr(),
        nullptr
    );
    static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(
        sGUIExt::INFO_FLAG_INVITE_ENTRY,
        charName.ptr(),
        nullptr
    );
    static_cast<sGUIExt*>(sGUI::getInstance())->setReqTutorialAnnounce(
        sGUIExt::ANNOUNCE_TYPE_INVITE_ENTRY,
        false
    );
    setEntryInviteAnnounce(true);
    return true;
}

bool sNetworkExt::reqTitleUpdateCheck() {
    mTitleUpdateErrorNo = 0;
    memset(&mNpSelfId, 0, sizeof(mNpSelfId));
    mNpAsyncRequestId = 0;
    mTitleUpdateRno = 1;
    return true;
}

__attribute__((weak)) bool sNetworkExt::moveTitleUpdateCheck() {
    DDON_STUB("sNetworkExt::moveTitleUpdateCheck")
    return {};
}

const MtDTI& sNetworkExt::getDTI() const {
    return sNetworkExt::DTI;
}

template void nNetwork::Receiver<MtObject>::receive(int, const void*, unsigned int);

