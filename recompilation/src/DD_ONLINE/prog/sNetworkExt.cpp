// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
#include "nNet.h"
#include "../../XFramework/nNetworkAchievement.h"
#include "../../XFramework/nNetworkCallback.h"
#include "../../XFramework/nNetworkSession.h"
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

const MtDTI& sNetworkExt::getDTI() const {
    return sNetworkExt::DTI;
}

void* sNetworkExt::operator new(size_t sz, u32 align) {
    return sNetworkExt::getAllocator()->memAlloc(sz, align, sNetworkExt::DTI.getID());
}

__attribute__((noinline)) sNetworkExt::~sNetworkExt() {
    DDON_STUB("sNetworkExt::~sNetworkExt")
    /* stub */
}

void sNetworkExt::reset() {
    this->sNetwork::reset();
}

__attribute__((weak)) void sNetworkExt::moveBefore() {
    DDON_STUB("sNetworkExt::moveBefore")
    /* stub */
}

void sNetworkExt::move() {
    // Approximate from the ELF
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
                if (((static_cast<unsigned long>(v0_0) >> static_cast<unsigned long>(i & 63)) & 1ul) != 0) {
                    getAchievement()->award(mUserIndex, i);
                    mAchievementStatus = nNet::STATE_WAIT;
                    return;
                }
            }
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

__attribute__((weak)) void sNetworkExt::createMenu(MtPropertyList& s) {
}

MtUI* sNetworkExt::createUI(MtProperty& prop) {
    return this->sNetwork::createUI(prop);
}

__attribute__((weak)) void sNetworkExt::init() {
    DDON_STUB("sNetworkExt::init")
    /* stub */
}

void sNetworkExt::final() {
    getSessionManager()->remove();
    shutdownSession();
}

void sNetworkExt::requestAward(s32 id) {
    // Approximate from the ELF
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
    if (getAchievement()->mState == 1) {
        getAchievement()->setVolume(vol);
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void sNetworkExt::clrNotifySync(u32& flag, s32 memberIndex) {
    DDON_STUB("sNetworkExt::clrNotifySync")
    /* stub */
}

void sNetworkExt::clrNotifySyncAll(u32& flag) {
    flag = 0;
}

void sNetworkExt::setNotifySync(u32& flag, s32 memberIndex) {
    // Approximate from the ELF
    if (memberIndex <= 31) {
        flag = static_cast<unsigned int>(static_cast<unsigned long>(flag) | (1ul << static_cast<unsigned long>(static_cast<unsigned char>(memberIndex) & 31)));
    }
}

__attribute__((weak)) bool sNetworkExt::isNotifySync(u32& flag, s32 memberIndex) {
    DDON_STUB("sNetworkExt::isNotifySync")
    return {};
}

__attribute__((weak)) void sNetworkExt::clrNotifySyncJoinMember(s32 memberIndex) {
}

bool sNetworkExt::signOutCheck() {
    // Approximate from the ELF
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

__attribute__((weak)) bool sNetworkExt::errorCheck() {
    DDON_STUB("sNetworkExt::errorCheck")
    return {};
}

__attribute__((weak)) void sNetworkExt::requestNetworkErrorDialog(s32 errNo) {
    DDON_STUB("sNetworkExt::requestNetworkErrorDialog")
    /* stub */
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

__attribute__((weak)) bool sNetworkExt::setNetworkErrorDialog(s32 level, const MtNetError& err, s32 index) {
    DDON_STUB("sNetworkExt::setNetworkErrorDialog")
    return {};
}

__attribute__((weak)) bool sNetworkExt::isDispErrorDialog() {
    DDON_STUB("sNetworkExt::isDispErrorDialog")
    return {};
}

void sNetworkExt::closeErrorDisp() {
    MtNetServiceError::getInstance()->clear();
    mErrorDispPhase = 0;
}

__attribute__((weak)) void sNetworkExt::setWorldServerTime(MtTime time, u16 msec) {
    DDON_STUB("sNetworkExt::setWorldServerTime")
    /* stub */
}

void sNetworkExt::requestGetServerRealTime() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->sendGetRealTime();
    mUpdateTime = MtNetTime::mInstance.getTotalTime() + 0x36EE80ul;
}

__attribute__((weak)) void sNetworkExt::updateWorldServerTime() {
    DDON_STUB("sNetworkExt::updateWorldServerTime")
    /* stub */
}

s32 sNetworkExt::getCharacterIdFromSlotNo(s32 slotNo) {
    // Approximate from the ELF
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

__attribute__((weak)) bool sNetworkExt::reqSaveCharInfo(cCharacterData* pCharData, bool isForce) {
    DDON_STUB("sNetworkExt::reqSaveCharInfo")
    return {};
}

__attribute__((weak)) void sNetworkExt::resetSaveCharTime() {
    DDON_STUB("sNetworkExt::resetSaveCharTime")
    /* stub */
}

u32 sNetworkExt::calcPeriodicTime(f32 rate) {
    return static_cast<unsigned int>(static_cast<long>(rate * static_cast<float>(mBasePeriodicTime)));
}

__attribute__((weak)) void sNetworkExt::clearMyClanInfo() {
    DDON_STUB("sNetworkExt::clearMyClanInfo")
    /* stub */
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
    // Approximate from the ELF
    return static_cast<unsigned long>(mClanIntervalTime) >= static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
}

bool sNetworkExt::isClanIntervalMember(const CClanMemberInfo& info) {
    // Approximate from the ELF
    return static_cast<unsigned long>(mClanIntervalTime) >= static_cast<unsigned long>(mWorldServerTime.getTime() - info.m_llLeaveTime);
}

u64 sNetworkExt::getClanIntervalRemainTime() {
    // Approximate from the ELF
    if (mLastClanLeaveTime != 0) {
        if (((mLastClanLeaveTime + mClanIntervalTime) - mWorldServerTime.mTime) <= 0) {
            return 0;
        } else {
            return static_cast<u64>((mLastClanLeaveTime + mClanIntervalTime) - mWorldServerTime.mTime);
        }
    } else {
        return 0;
    }
}

void sNetworkExt::setClanBaseRelease(bool flag) {
    mIsClanBaseRelease = flag;
}

__attribute__((weak)) bool sNetworkExt::isClanPermission(nClan::E_CLAN_PERMISSION permission, const CClanMemberInfo* pInfo) {
    DDON_STUB("sNetworkExt::isClanPermission")
    return {};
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
    // Approximate from the ELF
    u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mLength;
    if (v0_1 != 0) {
        MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanMemberList.mpArray;
        for (u32 i = 0;;) {
            if (v0_4[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[i]) + 64)) == characterId) {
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

CClanMemberInfo* sNetworkExt::getMyClanMemberInfoFromCharId(u32 characterId) {
    // Approximate from the ELF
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

bool sNetworkExt::isClanInvited() {
    // Approximate from the ELF
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) && (mClanInvitedNum != 0)) {
        return true;
    }
    return false;
}

bool sNetworkExt::isClanApproved() {
    // Approximate from the ELF
    if ((static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID != 0) && (mClanApprovedNum != 0)) {
        return true;
    }
    return false;
}

bool sNetworkExt::isEnableCreateClan() {
    // Approximate from the ELF
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mMyClanParam.m_ClanServerParam.m_unID == 0) {
        if (!mIsClanScoutEntry && !mIsApplyClan) {
            return static_cast<unsigned long>(mClanIntervalTime) < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
        }
        return false;
    } else {
        return static_cast<unsigned long>(mClanIntervalTime) < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime);
    }
}

void sNetworkExt::reqCreateClanDisableAnnounce() {
    // Approximate from the ELF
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
                if (static_cast<unsigned long>(mClanIntervalTime) < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime)) {
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 227u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                } else {
                    static_cast<sGUIExt*>(t2)->requestAnnounce(static_cast<sGUIExt*>(t2)->getMsgFromIdxInfo(static_cast<sGUIExt*>(t2)->getMsgCommonDialog(), 445u), 1u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0u, 0u, true);
                }
            }
        }
    } else {
        sGUI* t2 = sGUI::getInstance();
        if (static_cast<unsigned long>(mClanIntervalTime) < static_cast<unsigned long>(mWorldServerTime.getTime() - mLastClanLeaveTime)) {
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

void sNetworkExt::clearFriendInfo() {
    // Approximate from the ELF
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

bool sNetworkExt::isFriend(u32 characterId) {
    // Approximate from the ELF
    u32 v0_1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mLength;
    if (v0_1 != 0) {
        MtObject* * v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mpArray;
        for (u32 i = 0;;) {
            if (v0_4[i] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_4[i]) + 24)) == characterId) {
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

__attribute__((weak)) void sNetworkExt::updateCommunityMyInfo() {
}

__attribute__((weak)) void sNetworkExt::clearAllEntryBoardInfo() {
    DDON_STUB("sNetworkExt::clearAllEntryBoardInfo")
    /* stub */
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
    // Approximate from the ELF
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

__attribute__((weak)) void sNetworkExt::clearEntryInviteInfoBoardId(u64 boardId, u32 entryId) {
    DDON_STUB("sNetworkExt::clearEntryInviteInfoBoardId")
    /* stub */
}

__attribute__((weak)) void sNetworkExt::clearEntryInviteInfoAll() {
    DDON_STUB("sNetworkExt::clearEntryInviteInfoAll")
    /* stub */
}

const sNetworkExt::stEntryInvitedInfo& sNetworkExt::getEntryInviteInfo(u32 index) const {
    return mEntryInvitedList[(index <= 4u) ? index : 0u];
}

const sNetworkExt::stEntryInvitedInfo* sNetworkExt::getEntryInviteInfoRecent() const {
    // Approximate from the ELF
    int i0_1 = 5;
    const stEntryInvitedInfo* v0_2 = &mEntryInvitedList[4];
    const stEntryInvitedInfo* v1_0;
    for (;;) {
        if (v0_2->mHostInfo.m_unCharacterID != 0) {
            v1_0 = v0_2;
            break;
        } else {
            if ((i0_1 - 1) > 0) {
                i0_1 += -1;
                v0_2 += -1;
            } else {
                v1_0 = nullptr;
                break;
            }
        }
    }
    return v1_0;
}

u32 sNetworkExt::getEntryInviteNum() {
    // Approximate from the ELF
    return static_cast<u32>((((((mEntryInvitedList[0].mHostInfo.m_unCharacterID != 0) - (mEntryInvitedList[1].mHostInfo.m_unCharacterID <= 0u)) - (mEntryInvitedList[2].mHostInfo.m_unCharacterID <= 0u)) - (mEntryInvitedList[3].mHostInfo.m_unCharacterID <= 0u)) - (mEntryInvitedList[4].mHostInfo.m_unCharacterID <= 0u)) + 4);
}

s32 sNetworkExt::getEntryInviteIdRecent() const {
    // Approximate from the ELF
    int i0_1 = 5;
    for (const u32* v0_2 = &mEntryInvitedList[4].mHostInfo.m_unCharacterID;;) {
        if ((*v0_2) != 0) {
            return i0_1 - 1;
        } else {
            if ((i0_1 - 1) > 0) {
                i0_1 += -1;
                v0_2 += -16;
            } else {
                break;
            }
        }
    }
    return -1;
}

__attribute__((weak)) void sNetworkExt::saveEntryInviteInfo(u32 index) {
    DDON_STUB("sNetworkExt::saveEntryInviteInfo")
    /* stub */
}

__attribute__((weak)) bool sNetworkExt::setEntryInvite(CCommunityCharacterBaseInfo& hostInfo, u64 boardId, u32 entryId) {
    DDON_STUB("sNetworkExt::setEntryInvite")
    return {};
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

__attribute__((weak)) void sNetworkExt::updateEntryBoardAliveTimer() {
    DDON_STUB("sNetworkExt::updateEntryBoardAliveTimer")
    /* stub */
}

__attribute__((weak)) bool sNetworkExt::reqTitleUpdateCheck() {
    DDON_STUB("sNetworkExt::reqTitleUpdateCheck")
    return {};
}

__attribute__((weak)) bool sNetworkExt::moveTitleUpdateCheck() {
    DDON_STUB("sNetworkExt::moveTitleUpdateCheck")
    return {};
}

inline sNetworkExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sNetworkExt::MyDTI sNetworkExt::DTI("sNetworkExt", &::sNetwork::DTI, 6256ul, 0u, 0u);

MtObject* sNetworkExt::MyDTI::newInstance() const {
    return new (16u) sNetworkExt(static_cast<MtNetCore::InitParam*>(nullptr));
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

__attribute__((weak)) void sNetworkExt::cAchievementListener::onAwardComplete(s32 user_index, s32 id, MtNetError* err) {
    DDON_STUB("sNetworkExt::cAchievementListener::onAwardComplete")
    /* stub */
}

