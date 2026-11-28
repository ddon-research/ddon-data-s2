// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cNetGameServer.h"
#include "Protocol/PacketData/Achievement.h"
#include "Protocol/PacketData/AreaMaster.h"
#include "Protocol/UserSession/C2S.h"
#include "Protocol/PacketData/Character.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/CharacterEdit.h"
#include "Protocol/PacketData/CharacterItem.h"
#include "Protocol/PacketData/CharacterParam.h"
#include "../../generated/shared/ChatMsgType.h"
#include "Protocol/PacketData/Cheat.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/Context.h"
#include "Protocol/PacketData/Craft.h"
#include "Protocol/PacketData/DLCLineup.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../generated/shared/Error.h"
#include "Protocol/PacketData/GP.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/ItemSort.h"
#include "Protocol/PacketData/JobMaster.h"
#include "Protocol/PacketData/JobOrbTree.h"
#include "Protocol/PacketData/Loading.h"
#include "Protocol/PacketData/Lobby.h"
#include "Protocol/PacketData/Mail.h"
#include "Protocol/PacketData/Message.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtBigInt.h"
#include "../../MT/MtCipher.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetDevice.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../MT/MtTime.h"
#include "../../MT/MtType.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/PacketData/Pawn.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/PacketData/QuickParty.h"
#include "Protocol/PacketData/RaidBoss.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Search.h"
#include "Protocol/PacketData/Server.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "Protocol/PacketData/Skill.h"
#include "Protocol/PacketData/Stage.h"
#include "Protocol/PacketData/Warp.h"
#include "Protocol/PacketData/Weather.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cCycle04QuestManager.h"
#include "cCycleQuestManagerBase.h"
#include "cEditParam.h"
#include "cEndContentsManager.h"
#include "cEquipData.h"
#include "cFurniture.h"
#include "cGUIExtNetMgr.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "cMenuBase.h"
#include "cMenuBaseClan.h"
#include "cMenuSupport.h"
#include "cNetLoginServer.h"
#include "cNetMsgBase.h"
#include "cNetSerializer.h"
#include "cNetSessionManager.h"
#include "cPRTManager.h"
#include "cPacket.h"
#include "cPlDeadFlow.h"
#include "cPlayPointInfo.h"
#include "cPlayerLoadManager.h"
#include "cQuestEventArg.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "cSeedServerConnection.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpOcdCtrl.h"
#include "cpPawnThink.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "nDialog.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "nLayout.h"
#include "nNet.h"
#include "nNetMsgData.h"
#include "nObjCondition.h"
#include "nOcdMsg.h"
#include "nQuest.h"
#include "rCharacterEdit.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "sAIPawnTalkMgr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBazaarManager.h"
#include "sBrowser.h"
#include "sChat.h"
#include "sClanKyoten.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sCraftManager.h"
#include "sDialogBase.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sHttpClient.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sNpcManager.h"
#include "sObjCondition.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sRemoteProcedureExt.h"
#include "sReward.h"
#include "sScreenShot.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "uCharacter.h"
#include "uControlEnemy.h"
#include "uDDOModel.h"
#include "uGUIBase.h"
#include "uGUIGPShop.h"
#include "uGUIOption.h"
#include "uGUISystemMsg.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uStageMyRoom.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

unsigned int elf_u32_ZN7nPacket5WriteI13CDataEditInfoEEiR7CPacketRKT_(CPacket&, const CDataEditInfo&) __asm__("_ZN7nPacket5WriteI13CDataEditInfoEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI18CDataClanUserParamEEiR7CPacketRKT_(CPacket&, const CDataClanUserParam&) __asm__("_ZN7nPacket5WriteI18CDataClanUserParamEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI19CDataEntryItemParamEEiR7CPacketRKT_(CPacket&, const CDataEntryItemParam&) __asm__("_ZN7nPacket5WriteI19CDataEntryItemParamEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI20CDataClanSearchParamEEiR7CPacketRKT_(CPacket&, const CDataClanSearchParam&) __asm__("_ZN7nPacket5WriteI20CDataClanSearchParamEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI20CDataMatchingProfileEEiR7CPacketRKT_(CPacket&, const CDataMatchingProfile&) __asm__("_ZN7nPacket5WriteI20CDataMatchingProfileEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI24CDataClanScoutEntryParamEEiR7CPacketRKT_(CPacket&, const CDataClanScoutEntryParam&) __asm__("_ZN7nPacket5WriteI24CDataClanScoutEntryParamEEiR7CPacketRKT_");
unsigned int elf_u32_ZN7nPacket5WriteI24CDataPawnSearchParameterEEiR7CPacketRKT_(CPacket&, const CDataPawnSearchParameter&) __asm__("_ZN7nPacket5WriteI24CDataPawnSearchParameterEEiR7CPacketRKT_");

const MtDTI& cCompleteQuest::getDTI() const {
    return cCompleteQuest::DTI;
}

inline cCompleteQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCompleteQuest::MyDTI cCompleteQuest::DTI("cCompleteQuest", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cCompleteQuest::MyDTI::newInstance() const {
    return new (16u) cCompleteQuest;
}

const MtDTI& cEditSalonInfo::getDTI() const {
    return cEditSalonInfo::DTI;
}

inline cEditSalonInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEditSalonInfo::MyDTI cEditSalonInfo::DTI("cEditSalonInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* cEditSalonInfo::MyDTI::newInstance() const {
    return new (16u) cEditSalonInfo;
}

const MtDTI& cNetGameServer::getDTI() const {
    return cNetGameServer::DTI;
}

void* cNetGameServer::operator new(size_t sz, u32 align) {
    return cNetGameServer::getAllocator()->memAlloc(sz, align, cNetGameServer::DTI.getID());
}

cNetGameServer::cNetGameServer() {
    DDON_STUB("cNetGameServer::cNetGameServer")
    /* stub */
}

__attribute__((noinline)) cNetGameServer::~cNetGameServer() {
    DDON_STUB("cNetGameServer::~cNetGameServer")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearAll() {
    DDON_STUB("cNetGameServer::clearAll")
    /* stub */
}

void cNetGameServer::move() {
    if (mpConnection != nullptr) {
        mpConnection->move();
    }
    if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mpConnection != nullptr) {
        if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mpConnection->isLoginSuccess()) {
                MtNetTime::Total t0 = MtNetTime::mInstance.getTotalTime();
                if ((mLastSendPingTime + 10000ul) < t0) {
                    ping();
                }
                updateComTimer();
                if (mEnableUpdateSysMailTimer > 0.0f) {
                    mEnableUpdateSysMailTimer = mEnableUpdateSysMailTimer - sMain::getInstance()->mDeltaTime;
                }
            } else {
                updateComTimer();
                if (mEnableUpdateSysMailTimer > 0.0f) {
                    mEnableUpdateSysMailTimer = mEnableUpdateSysMailTimer - sMain::getInstance()->mDeltaTime;
                }
            }
        } else {
            updateComTimer();
            if (mEnableUpdateSysMailTimer > 0.0f) {
                mEnableUpdateSysMailTimer = mEnableUpdateSysMailTimer - sMain::getInstance()->mDeltaTime;
            }
        }
    } else {
        updateComTimer();
        if (mEnableUpdateSysMailTimer > 0.0f) {
            mEnableUpdateSysMailTimer = mEnableUpdateSysMailTimer - sMain::getInstance()->mDeltaTime;
        }
    }
}

void cNetGameServer::reqErrorDialog(u32 comId, s32 errNo) {
    if (mIsNgErrorDialog[comId]) {
        return;
    }
    if (mIsOnceNgErrorDialog[comId]) {
        mIsOnceNgErrorDialog[comId] = false;
    } else {
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(errNo);
    }
}

bool cNetGameServer::isDispErrorDialog() {
    if (sDialogBase::getInstance() != nullptr) {
        nDialog::stInfo* t0 = sDialogBase::getInstance()->getInfo(mErrorDialogHandle);
        if (t0 != nullptr) {
            if (t0->state != nDialog::STATE_NONE) {
                if (t0->state == nDialog::STATE_END) {
                    if (t0->result != nDialog::RLT_CONTINUE) {
                        return false;
                    }
                }
                return true;
            }
        }
        return false;
    } else {
        return false;
    }
}

__attribute__((weak)) bool cNetGameServer::isSearchErrorMessage(s32 errNo, MT_CTSTR* pMsg, MT_CTSTR* pMsg2) {
    DDON_STUB("cNetGameServer::isSearchErrorMessage")
    return {};
}

__attribute__((weak)) void cNetGameServer::updateComTimer() {
    DDON_STUB("cNetGameServer::updateComTimer")
    /* stub */
}

bool cNetGameServer::reqFinalParty(bool isCallback) {
    mFlow[1].mError.mCause = 0;
    mFlow[1].mError.mNative = 0;
    mFlow[1].mCommand = 0;
    mFlow[1].mError.mNo = 0;
    mFlow[1].mRno0 = 0;
    mFlow[1].mRno1 = 0;
    mFlow[1].mIsCallback = isCallback;
    return true;
}

bool cNetGameServer::finalPartyFlow() {
    switch (mFlow[1].mRno0) {
        case 0:
        {
            mFlow[1].mRno0 = 1;
            mStatus[40] = sNetworkExt::NET_STAT_ERROR;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(40);
            mErrorCode[40] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
            if (mpConnection != nullptr) {
                if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                    if (mpConnection->isLoginSuccess()) {
                        if (mpConnection->Send_C2S_PARTY_LEAVE_REQ() != 0) {
                            mStatus[40] = sNetworkExt::NET_STAT_REQ;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(40);
                            mComTimer[40] = 0.0f;
                            mFlow[1].mRno0 = 2;
                            return false;
                        } else {
                            mFlow[1].mRno0 = 4;
                            return false;
                        }
                    } else {
                        mFlow[1].mRno0 = 4;
                        return false;
                    }
                } else {
                    mFlow[1].mRno0 = 4;
                    return false;
                }
            } else {
                mFlow[1].mRno0 = 4;
                return false;
            }
            break;
        }
        case 1:
        {
            mStatus[40] = sNetworkExt::NET_STAT_ERROR;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(40);
            mErrorCode[40] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
            if (mpConnection != nullptr) {
                if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                    if (mpConnection->isLoginSuccess()) {
                        if (mpConnection->Send_C2S_PARTY_LEAVE_REQ() != 0) {
                            mStatus[40] = sNetworkExt::NET_STAT_REQ;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(40);
                            mComTimer[40] = 0.0f;
                            mFlow[1].mRno0 = 2;
                            return false;
                        } else {
                            mFlow[1].mRno0 = 4;
                            return false;
                        }
                    } else {
                        mFlow[1].mRno0 = 4;
                        return false;
                    }
                } else {
                    mFlow[1].mRno0 = 4;
                    return false;
                }
            } else {
                mFlow[1].mRno0 = 4;
                return false;
            }
            break;
        }
        case 2:
        {
            if (mStatus[40] != sNetworkExt::NET_STAT_ERROR) {
                if (mStatus[40] == sNetworkExt::NET_STAT_SUCCESS) {
                    mFlow[1].mRno0 = 3;
                    return false;
                } else {
                    return false;
                }
            } else {
                mFlow[1].mRno0 = 3;
                return false;
            }
            break;
        }
        case 3:
        {
            mFlow[1].mRno0 = 5;
            return false;
        }
        case 4:
        {
            mFlow[1].mRno0 = 5;
            return false;
        }
        case 5:
        {
            u32 v2_0;
            if (mPartyMemberInfoVec.mLength == 0) {
                v2_0 = mPartyMemberInfoVec.mLength;
            } else {
                u32 v0_0 = mPartyMemberInfoVec.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mPartyMemberInfoVec.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mPartyMemberInfoVec.mpArray[i0_3];
                        v1_0 = mPartyMemberInfoVec.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        v2_0 = v1_0;
                        break;
                    }
                }
            }
            break;
        }
        default:
        {
            return false;
        }
    }
    if (mPartyMemberInfoVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPartyMemberInfoVec.mpArray));
    }
    mPartyMemberInfoVec.mpArray = nullptr;
    mPartyMemberInfoVec.mBufsiz = 0;
    mPartyMemberInfoVec.mLength = 0;
    if (mFlow[1].mIsCallback) {
        (&static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mListener[0])->onFinalize();
    }
    mPartyContentNumber = 0;
    return true;
}

bool cNetGameServer::reqCreateParty(bool isInviteAccept) {
    mFlow[2].mError.mCause = 0;
    mFlow[2].mError.mNative = 0;
    mFlow[2].mCommand = 0;
    mFlow[2].mError.mNo = 0;
    mFlow[2].mRno0 = 0;
    mFlow[2].mRno1 = 0;
    mFlow[2].mIsCallback = true;
    mIsInviteAccept = isInviteAccept;
    return true;
}

bool cNetGameServer::createPartyFlow() {
    switch (mFlow[2].mRno0) {
        case 0:
        {
            mFlow[2].mRno0 = 1;
            if (createParty()) {
                mFlow[2].mRno0 = 2;
                return false;
            } else {
                mFlow[2].mRno0 = 3;
                return false;
            }
            break;
        }
        case 1:
        {
            if (createParty()) {
                mFlow[2].mRno0 = 2;
                return false;
            } else {
                mFlow[2].mRno0 = 3;
                return false;
            }
            break;
        }
        case 2:
        {
            if (mStatus[28] == sNetworkExt::NET_STAT_ERROR) {
                mFlow[2].mError.mNo = static_cast<s32>(mErrorCode[28]);
                mFlow[2].mRno0 = 3;
                return false;
            } else {
                if (mStatus[28] == sNetworkExt::NET_STAT_SUCCESS) {
                    mFlow[2].mRno0 = 4;
                    return false;
                } else {
                    return false;
                }
            }
            break;
        }
        case 3:
        {
            mFlow[2].mRno0 = 4;
            return false;
        }
        case 4:
        {
            (&static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mListener[0])->onCreateComplete(mFlow[2].mError.mNo == 0, &mFlow[2].mError);
            if (mFlow[2].mError.mNo != 0) {
                if (mPartyMemberInfoVec.mLength != 0) {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->finalGameSessionRequest(false);
                    return true;
                } else {
                    return true;
                }
            } else {
                return true;
            }
            break;
        }
        default:
        {
            return false;
        }
    }
}

bool cNetGameServer::reqJoinInviteParty() {
    mFlow[3].mError.mCause = 0;
    mFlow[3].mError.mNative = 0;
    mFlow[3].mCommand = 0;
    mFlow[3].mError.mNo = 0;
    mFlow[3].mRno0 = 0;
    mFlow[3].mRno1 = 0;
    mFlow[3].mIsCallback = true;
    return true;
}

bool cNetGameServer::reqJoinParty() {
    mFlow[3].mError.mCause = 0;
    mFlow[3].mError.mNative = 0;
    mFlow[3].mCommand = 0;
    mFlow[3].mError.mNo = 0;
    mFlow[3].mRno0 = 0;
    mFlow[3].mRno1 = 0;
    mFlow[3].mIsCallback = true;
    mFlow[3].mCommand = 3;
    return true;
}

__attribute__((weak)) bool cNetGameServer::joinPartyFlow() {
    DDON_STUB("cNetGameServer::joinPartyFlow")
    return {};
}

__attribute__((weak)) void cNetGameServer::dummyJoinPartyCallBack(void* param) {
}

__attribute__((weak)) bool cNetGameServer::reqQuickMatchParty(nNet::QUICK_MATCH_TYPE type, CQuickPartyMatching& matching) {
        mFlow[4].mError.mCause = 0;
        mFlow[4].mError.mNative = 0;
        mFlow[4].mCommand = 0;
        mFlow[4].mError.mNo = 0;
        mFlow[4].mRno0 = 0;
        mFlow[4].mRno1 = 0;
        mFlow[4].mIsCallback = true;
        mFlow[4].mRno0 = 1;
        mQuickPartyType = type;
        mQuickPartySetting = matching;
        if (mLeaderCharacterId != mLobbyCharacterId) {
            mFlow[4].mRno0 = 4;
        }
        return true;
}

__attribute__((weak)) bool cNetGameServer::quickMatchPartyFlow() {
    DDON_STUB("cNetGameServer::quickMatchPartyFlow")
    return {};
}

__attribute__((weak)) bool cNetGameServer::reqChangeServer() {
    DDON_STUB("cNetGameServer::reqChangeServer")
    return {};
}

__attribute__((weak)) bool cNetGameServer::changeServerFlow() {
    DDON_STUB("cNetGameServer::changeServerFlow")
    return {};
}

__attribute__((weak)) void cNetGameServer::connectServer() {
    DDON_STUB("cNetGameServer::connectServer")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::disconnect(bool isAbort) {
    DDON_STUB("cNetGameServer::disconnect")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::clientChallenge() {
    DDON_STUB("cNetGameServer::clientChallenge")
    return {};
}

__attribute__((weak)) bool cNetGameServer::login(MT_CTSTR sessionKey) {
    DDON_STUB("cNetGameServer::login")
    return {};
}

__attribute__((weak)) bool cNetGameServer::logout() {
    DDON_STUB("cNetGameServer::logout")
    return {};
}

bool cNetGameServer::getLoginAnnouncement() {
    mStatus[4] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(4);
    mErrorCode[4] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->Send_C2S_GET_LOGIN_ANNOUNCEMENT_REQ() != 0) {
                mStatus[4] = sNetworkExt::NET_STAT_REQ;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(4);
                mComTimer[4] = 0.0f;
                return true;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::moveInServer(MT_CTSTR sessionKey) {
    DDON_STUB("cNetGameServer::moveInServer")
    return {};
}

bool cNetGameServer::getServerList() {
    mStatus[7] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(7);
    mErrorCode[7] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SERVER_LIST_REQ() != 0) {
                    mStatus[7] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(7);
                    mComTimer[7] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGameSetting() {
    mStatus[8] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(8);
    mErrorCode[8] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->Send_C2S_GET_GAME_SETTING_REQ() != 0) {
                mStatus[8] = sNetworkExt::NET_STAT_REQ;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(8);
                mComTimer[8] = 0.0f;
                return true;
            }
        }
    }
    return false;
}

bool cNetGameServer::reqEndReturnPrepare() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_END_RETURN_PREPARE_NOTICE() != 0;
            }
        }
    }
    return false;
}

__attribute__((weak)) sNetworkExt::NET_STAT cNetGameServer::getGameSvConnectStatus() {
    DDON_STUB("cNetGameServer::getGameSvConnectStatus")
    return {};
}

bool cNetGameServer::isConnectServer() {
    if (mpConnection != nullptr) {
        return mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED;
    } else {
        return false;
    }
}

bool cNetGameServer::isLogin() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            return mpConnection->isLoginSuccess();
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_SERVER_LIST_RES* cNetGameServer::getGetServerListPacket() {
    return mpConnection->mpGetServerListPacket;
}

nUserSession::CPacket_S2C_GET_GAME_SETTING_RES* cNetGameServer::getGetGameSettingPacket() {
    return mpConnection->mpGetGameSettingPacket;
}

__attribute__((weak)) void cNetGameServer::clearServerListPacket() {
    DDON_STUB("cNetGameServer::clearServerListPacket")
    /* stub */
}

bool cNetGameServer::sendGetWorldInfo() {
    mStatus[9] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(9);
    mErrorCode[9] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_WORLD_INFO_REQ(mWorldId) != 0) {
                    mStatus[9] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(9);
                    mComTimer[9] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::sendSetWorldInfo() {
    mStatus[10] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(10);
    mErrorCode[10] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_WORLD_INFO_REQ(mWorldId, mWorldInfo) != 0) {
                    mStatus[10] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(10);
                    mComTimer[10] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::decideCharacterId(u32 characterId) {
    mStatus[14] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(14);
    mErrorCode[14] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DECIDE_CHARACTER_ID_REQ(characterId) != 0) {
                    sGame::getInstance()->mCharData.setDefaultCharacterData(true);
                    static_cast<sGUIExt*>(sGUI::getInstance())->setServerOption();
                    mLobbyCharacterId = characterId;
                    sGame::getInstance()->mIsViaPrologue = false;
                    mStatus[14] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(14);
                    mComTimer[14] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::sendSetCharacterInfo(cCharacterData* pCharData) {
    DDON_STUB("cNetGameServer::sendSetCharacterInfo")
    return {};
}

bool cNetGameServer::getCharacterProfile(u32 characterId, cCharacterData* pCharData, cContextInstHm* pContext) {
    mStatus[18] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(18);
    mErrorCode[18] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mpCustomCharacterData = pCharData;
                mpCustomContext = pContext;
                if (mpConnection->Send_C2S_GET_CHARACTER_PROFILE_REQ(characterId) != 0) {
                    mStatus[18] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(18);
                    mComTimer[18] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getCharacterProfileMySelf() {
    DDON_STUB("cNetGameServer::getCharacterProfileMySelf")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setShortcutList(ShortCutVec& shortcutList) {
    DDON_STUB("cNetGameServer::setShortcutList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setCommShortcutList(CommunicationShortCutVec& shortcutList) {
    DDON_STUB("cNetGameServer::setCommShortcutList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setMessageSetList(CharacterMsgSetVec& msgSetList) {
    DDON_STUB("cNetGameServer::setMessageSetList")
    return {};
}

u8 cNetGameServer::convSexForGame(nCharacter::E_EDIT_BODY_TYPE src) const {
    return static_cast<u8>(src == nCharacter::EDIT_BODY_TYPE_FEMALE);
}

nCharacter::E_EDIT_BODY_TYPE cNetGameServer::convSexForServer(u8 src) const {
    return static_cast<nCharacter::E_EDIT_BODY_TYPE>((src == 1) ? 2 : 1);
}

__attribute__((weak)) void cNetGameServer::setCharacterList(const CharacterListInfoVec& infos) {
    DDON_STUB("cNetGameServer::setCharacterList")
    /* stub */
}

bool cNetGameServer::setArisenProfile(const CArisenProfile& profile) {
    mStatus[464] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(464);
    mErrorCode[464] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_ARISEN_PROFILE_REQ(profile) != 0) {
                    mStatus[464] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(464);
                    mComTimer[464] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::setPawnProfile(unsigned int pawnId, const CArisenProfile& profile, const MtString& comment) {
    DDON_STUB("cNetGameServer::setPawnProfile")
    return {};
}

bool cNetGameServer::updateArisenProfileShareRange(unsigned char arisenProfileShareRange, unsigned char pawnProfileShareRange) {
    mStatus[467] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(467);
    mErrorCode[467] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ(arisenProfileShareRange, pawnProfileShareRange) != 0) {
                    mStatus[467] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(467);
                    mComTimer[467] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAvailableBackgroundList() {
    mStatus[468] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(468);
    mErrorCode[468] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ() != 0) {
                    mStatus[468] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(468);
                    mComTimer[468] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::updateCharacterEditInfo(unsigned char type, const cCharacterData::stCharacterEdit& srcEditData, const cEditParam& editParam) {
    DDON_STUB("cNetGameServer::updateCharacterEditInfo")
    return {};
}

__attribute__((weak)) bool cNetGameServer::updatePawnEditInfo(unsigned char slotNo, unsigned char type, const cCharacterData::stCharacterEdit& srcEditData, const cEditParam& editParam) {
    DDON_STUB("cNetGameServer::updatePawnEditInfo")
    return {};
}

__attribute__((weak)) bool cNetGameServer::updatePawnEditInfo(unsigned char slotNo, unsigned char type, const CEditInfo& editInfo) {
    DDON_STUB("cNetGameServer::updatePawnEditInfo")
    return {};
}

__attribute__((weak)) void cNetGameServer::updatePawnLvup(cContextInstHm* pDst, const CDataCharacterLevelParam& lvPrm, u32 lv, u32 job, u32 jobPoint) {
    DDON_STUB("cNetGameServer::updatePawnLvup")
    /* stub */
}

bool cNetGameServer::sendGetRealTime() {
    mStatus[11] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(11);
    mErrorCode[11] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_REAL_TIME_REQ() != 0) {
                    mStatus[11] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(11);
                    mComTimer[11] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) s64 cNetGameServer::calcGameTimeMSec(s64 realTime, s64 msec) {
    DDON_STUB("cNetGameServer::calcGameTimeMSec")
    return {};
}

u32 cNetGameServer::getCalcWeather(s64 realTime) {
    return mpConnection->calcWeather(realTime);
}

__attribute__((weak)) u32 cNetGameServer::getCalcMoonAge(s64 realTime) {
    DDON_STUB("cNetGameServer::getCalcMoonAge")
    return {};
}

__attribute__((weak)) bool cNetGameServer::joinLobbyRequest() {
    DDON_STUB("cNetGameServer::joinLobbyRequest")
    return {};
}

bool cNetGameServer::joinLobbyRequest(s32 characterId) {
    if (characterId <= -1) {
        mLobbyCharacterId = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getDecideCharacterId();
    } else {
        mLobbyCharacterId = static_cast<u32>(characterId);
    }
    return joinLobbyRequest();
}

bool cNetGameServer::leaveLobbyRequest() {
    mStatus[21] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(21);
    mErrorCode[21] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LOBBY_LEAVE_REQ() != 0) {
                    mStatus[21] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(21);
                    mComTimer[21] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::sendReserveServer(u16 serverUniqueId, u32 type, const CommonU32Vec& reservationList) {
    DDON_STUB("cNetGameServer::sendReserveServer")
    return {};
}

__attribute__((weak)) bool cNetGameServer::sendChatMessage(u32 type, MT_CTSTR str, u32 characterId) {
    DDON_STUB("cNetGameServer::sendChatMessage")
    return {};
}

__attribute__((weak)) bool cNetGameServer::sendTellChatMessage(MT_CTSTR str, CCommunityCharacterBaseInfo& charInfo) {
    DDON_STUB("cNetGameServer::sendTellChatMessage")
    return {};
}

__attribute__((weak)) bool cNetGameServer::sendLobbyMessage(s32 msgType, s32 sendMemberType, u32 characterId, u8* data_ptr, u32 data_size) {
    DDON_STUB("cNetGameServer::sendLobbyMessage")
    return {};
}

__attribute__((weak)) void cNetGameServer::setLobbyMembers(const LobbyMemberInfoVec& members) {
    DDON_STUB("cNetGameServer::setLobbyMembers")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::addLobbyMember(const CLobbyMemberInfo& member) {
    DDON_STUB("cNetGameServer::addLobbyMember")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::addUserListFromPartyMember(CPartyMember& src) {
    DDON_STUB("cNetGameServer::addUserListFromPartyMember")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::removeUserListPartyMemberIndex(u32 memberIndex) {
    DDON_STUB("cNetGameServer::removeUserListPartyMemberIndex")
    /* stub */
}

bool cNetGameServer::sendSetActiveQuest(u32 ScheduleId) {
    mStatus[140] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(140);
    mErrorCode[140] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->mGuardData.mIsLoginSuccess) {
                if (ScheduleId != 0) {
                    if (mpConnection->Send_C2S_SET_PRIORITY_QUEST_REQ(ScheduleId) != 0) {
                        mStatus[140] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(140);
                        mComTimer[140] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::sendCancelActiveQuest(u32 ScheduleId) {
    mStatus[141] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(141);
    mErrorCode[141] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->mGuardData.mIsLoginSuccess) {
                if (ScheduleId != 0) {
                    if (mpConnection->Send_C2S_CANCEL_PRIORITY_QUEST_REQ(ScheduleId) != 0) {
                        mStatus[141] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(141);
                        mComTimer[141] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::sendGetActiveQuest() {
    mStatus[139] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(139);
    mErrorCode[139] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PRIORITY_QUEST_REQ() != 0) {
                    mStatus[139] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(139);
                    mComTimer[139] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::createParty() {
    nSessionManager::cNetSessionManager* t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager();
    t0->clearPartyReqInfo(0);
    t0->clearPartyReqInfo(1);
    t0->clearPartyReqInfo(2);
    t0->clearPartyReqInfo(3);
    t0->clearPartyReqInfo(4);
    t0->clearPartyReqInfo(5);
    t0->clearPartyReqInfo(6);
    t0->clearPartyReqInfo(7);
    nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* v0_10 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mpConnection->mpPartyInviteJoinMemberPacket;
    if (v0_10->m_MemberMinimum.mLength != 0) {
        u32 v0_0 = v0_10->m_MemberMinimum.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (v0_10->m_MemberMinimum.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete v0_10->m_MemberMinimum.mpArray[i0_3];
                v1_0 = v0_10->m_MemberMinimum.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (v0_10->m_MemberMinimum.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(v0_10->m_MemberMinimum.mpArray));
    }
    v0_10->m_MemberMinimum.mpArray = nullptr;
    v0_10->m_MemberMinimum.mBufsiz = 0;
    v0_10->m_MemberMinimum.mLength = 0;
    v0_10->m_MemberMinimum.mAutoDelete = true;
    mStatus[28] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(28);
    mErrorCode[28] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_CREATE_REQ() != 0) {
                    mStatus[28] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(28);
                    mComTimer[28] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setMatchingProfile(CMatchingProfile& matchingProfile) {
    mStatus[271] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(271);
    mErrorCode[271] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_MATCHING_PROFILE_REQ(matchingProfile) != 0) {
                    mStatus[271] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(271);
                    mComTimer[271] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::searchParty() {
    DDON_STUB("cNetGameServer::searchParty")
    return {};
}

bool cNetGameServer::searchCharacter() {
    mStatus[273] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(273);
    mErrorCode[273] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHARACTER_SEARCH_REQ(mCharacterFilterParam) != 0) {
                    mStatus[273] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(273);
                    mComTimer[273] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPartyMemberSetValue(s32 index, bool flag) {
    mStatus[30] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(30);
    mErrorCode[30] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_MEMBER_SET_VALUE_REQ(static_cast<unsigned char>(index), static_cast<u8>(flag)) != 0) {
                    mStatus[30] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(30);
                    mComTimer[30] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::inviteParty() {
    DDON_STUB("cNetGameServer::inviteParty")
    return {};
}

bool cNetGameServer::inviteParty(u32 inviteServerNo, u32 invitePartyId, u32 sequenceId, u32 invitePartyNum) {
    mInviteServerNo = inviteServerNo;
    mInvitePartyId = invitePartyId;
    mInviteSequenceId = sequenceId;
    mInvitePartyNum = invitePartyNum;
    return inviteParty();
}

bool cNetGameServer::inviteParty(u32 characterId) {
    mStatus[32] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(32);
    mErrorCode[32] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_INVITE_CHARACTER_REQ(characterId) != 0) {
                    mStatus[32] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(32);
                    mComTimer[32] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cancelInviteParty(u32 inviteServerNo, u32 invitePartyId) {
    mInviteServerNo = inviteServerNo;
    mInvitePartyId = invitePartyId;
    mStatus[33] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(33);
    mErrorCode[33] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_INVITE_CANCEL_REQ(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 21724), mInvitePartyId) != 0) {
                    mStatus[33] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(33);
                    mComTimer[33] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::refuseInviteParty() {
    mStatus[34] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(34);
    mErrorCode[34] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_INVITE_REFUSE_REQ() != 0) {
                    mStatus[34] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(34);
                    mComTimer[34] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::prepareAcceptInviteParty() {
    mStatus[35] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(35);
    mErrorCode[35] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ() != 0) {
                    mStatus[35] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(35);
                    mComTimer[35] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::kickParty(s32 memberIndex) {
    mKickMemberIndex = memberIndex;
    mStatus[41] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(41);
    mErrorCode[41] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_MEMBER_KICK_REQ(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 21752)) != 0) {
                    mStatus[41] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(41);
                    mComTimer[41] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::breakupParty() {
    mStatus[42] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(42);
    mErrorCode[42] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_BREAKUP_REQ() != 0) {
                    mStatus[42] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(42);
                    mComTimer[42] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changePartyLeader(s32 leaderCharacterId) {
    mLeaderChangeCharacterId = static_cast<u32>(leaderCharacterId);
    mStatus[43] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(43);
    mErrorCode[43] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mpConnection->Send_C2S_PARTY_CHANGE_LEADER_REQ(mLeaderChangeCharacterId);
                mStatus[43] = sNetworkExt::NET_STAT_REQ;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(43);
                mComTimer[43] = 0.0f;
                return true;
            }
        }
    }
    return false;
}

bool cNetGameServer::entryPlay() {
    mStatus[44] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(44);
    mErrorCode[44] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_ENTRY_REQ() != 0) {
                    mStatus[44] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(44);
                    mComTimer[44] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::entryCancelPlay() {
    mStatus[45] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(45);
    mErrorCode[45] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_ENTRY_CANCEL_REQ() != 0) {
                    mStatus[45] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(45);
                    mComTimer[45] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startPlay() {
    mStatus[46] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(46);
    mErrorCode[46] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mpConnection->Send_C2S_PLAY_START_REQ(mPlayStartQuestScheduleId);
                mStatus[46] = sNetworkExt::NET_STAT_REQ;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(46);
                mComTimer[46] = 0.0f;
                return true;
            }
        }
    }
    return false;
}

bool cNetGameServer::endPlay() {
    mStatus[47] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(47);
    mErrorCode[47] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_END_REQ() != 0) {
                    mStatus[47] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(47);
                    mComTimer[47] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::entryInvite() {
    mStatus[48] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(48);
    mErrorCode[48] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_INVITE_ENTRY_REQ() != 0) {
                    mStatus[48] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(48);
                    mComTimer[48] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::sendBinary(s32 sendMemberType, u32 characterId, u8* data_ptr, u32 data_size) {
    DDON_STUB("cNetGameServer::sendBinary")
    return {};
}

bool cNetGameServer::getQuestLogInfo() {
    mStatus[562] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(562);
    mErrorCode[562] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_QUEST_LOG_INFO_REQ() != 0) {
                    mStatus[562] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(562);
                    mComTimer[562] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::copyPartyMemberList(PartyMemberVec* pDst, const PartyMemberVec* pSrc) {
    DDON_STUB("cNetGameServer::copyPartyMemberList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setPartyList(const PartyListInfoVec& list) {
    DDON_STUB("cNetGameServer::setPartyList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setPartyMemberInfoList(const CPartyMember& info) {
    DDON_STUB("cNetGameServer::setPartyMemberInfoList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setPartyMemberInfoList(u32 leaderCharacterId, u32 hostCharacterId, const PartyMemberVec& list, bool isClear) {
    DDON_STUB("cNetGameServer::setPartyMemberInfoList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::savePartyPawnMember(bool saveJob) {
    DDON_STUB("cNetGameServer::savePartyPawnMember")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearGetMatchingProfilePacket() {
    DDON_STUB("cNetGameServer::clearGetMatchingProfilePacket")
    /* stub */
}

nUserSession::CPacket_S2C_CHARACTER_SEARCH_RES* cNetGameServer::getCharacterSearchPacket() {
    return mpConnection->mpCharacterSearchPacket;
}

__attribute__((weak)) void cNetGameServer::clearCharacterSearchPacket() {
    DDON_STUB("cNetGameServer::clearCharacterSearchPacket")
    /* stub */
}

nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* cNetGameServer::getPartyInviteJoinMemberPacket() {
    return mpConnection->mpPartyInviteJoinMemberPacket;
}

__attribute__((weak)) bool cNetGameServer::isPlayEntry(s32 memberIndex) {
    DDON_STUB("cNetGameServer::isPlayEntry")
    return {};
}

bool cNetGameServer::isCheckCreateParty() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (!mIsJoinParty) {
                    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->isSessionOnline(1)) {
                        if (!sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mCreateGameSession), false)) {
                            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(0, 0x10000u)) {
                                if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(0, 0x30000u)) {
                                    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(0, 0x90000u) && !static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(1, 0x90000u)) {
                                        return !static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::setPartyMemberSessionStatus(cPartyMemberInfo* pInfo, u8 status, bool isWithPawn) {
    DDON_STUB("cNetGameServer::setPartyMemberSessionStatus")
    /* stub */
}

void cNetGameServer::setLostAction(cContextInstHm* pInst) {
    if (pInst == nullptr) {
        return;
    }
    uHuman* pHuman = sPlayerManager::getInstance()->getPlayer(pInst);
    if (pHuman != nullptr) {
        cpActionRequest* t0 = pHuman->getActionRequestPtr();
        t0->mRequestActionReq = 379;
        t0->mRequestActionNoSend = true;
        cContextInterface::getStageNo(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr));
        if ((sArea::mpInstance) != nullptr) {
            cContextInterface::setActNo(static_cast<cContextInstance*>(pInst), static_cast<cContextCharacter*>(nullptr), 0u, 379u);
            MtVector3 frame56(cContextInterface::getLastSafePos(pInst));
            cContextInterface::setNetPos(static_cast<cContextInstance*>(pInst), static_cast<cContextCharacter*>(nullptr), frame56);
        }
    } else {
        cContextInterface::getStageNo(static_cast<const cContextInstance*>(pInst), static_cast<const cContextCharacter*>(nullptr));
        if ((sArea::mpInstance) != nullptr) {
            cContextInterface::setActNo(static_cast<cContextInstance*>(pInst), static_cast<cContextCharacter*>(nullptr), 0u, 379u);
            MtVector3 frame72(cContextInterface::getLastSafePos(pInst));
            cContextInterface::setNetPos(static_cast<cContextInstance*>(pInst), static_cast<cContextCharacter*>(nullptr), frame72);
        }
    }
}

__attribute__((weak)) bool cNetGameServer::reqQuickPartyRegister(nNet::QUICK_MATCH_TYPE type, CQuickPartyMatching& matching) {
    DDON_STUB("cNetGameServer::reqQuickPartyRegister")
    return {};
}

bool cNetGameServer::reqQuickPartyCancel() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_QUICK_PARTY_CANCEL_NTC() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::reqQuickPartyEntry() {
    mStatus[57] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(57);
    mErrorCode[57] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_QUICK_PARTY_ENTRY_REQ() != 0) {
                    mStatus[57] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(57);
                    mComTimer[57] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqQuickPartyRefuse() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_QUICK_PARTY_REFUSE_NTC() != 0;
            }
        }
    }
    return false;
}

__attribute__((weak)) s32 cNetGameServer::getLastQuickMainPurposeMsgId() {
    DDON_STUB("cNetGameServer::getLastQuickMainPurposeMsgId")
    return {};
}

MT_CTSTR cNetGameServer::getLastQuickSubPurposeMsg() {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType() != nNet::QUICK_MATCH_TYPE_NEWSPAPER) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType() == nNet::QUICK_MATCH_TYPE_AREA) {
            return cGUIUtility::GetSpotName(static_cast<s32>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickPartySetting.m_unParam1));
        } else {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLastQuickType() == nNet::QUICK_MATCH_TYPE_MAIN_QUEST) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickQuestName.ptr();
            } else {
                return nullptr;
            }
        }
    } else {
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mQuickQuestName.ptr();
    }
}

__attribute__((weak)) bool cNetGameServer::createMyPawn() {
    DDON_STUB("cNetGameServer::createMyPawn")
    return {};
}

bool cNetGameServer::createMyPawn(s32 slotNo, cCharacterData::stPawnData* pPawnData) {
    mMyPawnSlotNo = slotNo;
    mpMyPawnData = pPawnData;
    return createMyPawn();
}

bool cNetGameServer::deleteMyPawn(s32 slotNo, bool isKeepEquip) {
    mMyPawnSlotNo = slotNo;
    mIsKeepEquip = isKeepEquip;
    mStatus[60] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(60);
    mErrorCode[60] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DELETE_MYPAWN_REQ(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 22312), mIsKeepEquip) != 0) {
                    mStatus[60] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(60);
                    mComTimer[60] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMyPawnList() {
    mStatus[61] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(61);
    mErrorCode[61] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_MYPAWN_LIST_REQ() != 0) {
                    mStatus[61] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(61);
                    mComTimer[61] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getMyPawnData(s32 slotNo, bool isUseCache) {
    DDON_STUB("cNetGameServer::getMyPawnData")
    return {};
}

bool cNetGameServer::getRegisterdPawnList() {
    mStatus[64] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(64);
    mErrorCode[64] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_REGISTERED_PAWN_LIST_REQ(mPawnFilterParam) != 0) {
                    mStatus[64] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(64);
                    mComTimer[64] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getRegisterdPawnList(u32 characterId) {
    DDON_STUB("cNetGameServer::getRegisterdPawnList")
    return {};
}

bool cNetGameServer::getOfficialPawnList() {
    mStatus[85] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(85);
    mErrorCode[85] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_OFFICIAL_PAWN_LIST_REQ() != 0) {
                    mStatus[85] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(85);
                    mComTimer[85] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLegendPawnList() {
    mStatus[86] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(86);
    mErrorCode[86] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LEGEND_PAWN_LIST_REQ() != 0) {
                    mStatus[86] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(86);
                    mComTimer[86] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getNoraPawnList() {
    mStatus[87] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(87);
    mErrorCode[87] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_NORA_PAWN_LIST_REQ() != 0) {
                    mStatus[87] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(87);
                    mComTimer[87] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getFreeRentalPawnList() {
    mStatus[88] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(88);
    mErrorCode[88] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ() != 0) {
                    mStatus[88] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(88);
                    mComTimer[88] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getRegisterdPawnData(s32 pawnId, bool isUseCache) {
    DDON_STUB("cNetGameServer::getRegisterdPawnData")
    return {};
}

__attribute__((weak)) bool cNetGameServer::rentRegisterdPawn(s32 slotNo, s32 pawnId, u64 updated, u32 rentalCost) {
    DDON_STUB("cNetGameServer::rentRegisterdPawn")
    return {};
}

bool cNetGameServer::getRentedPawnList() {
    mStatus[69] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(69);
    mErrorCode[69] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RENTED_PAWN_LIST_REQ() != 0) {
                    mStatus[69] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(69);
                    mComTimer[69] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getRentedPawnData(s32 slotNo, bool isUseCache) {
    DDON_STUB("cNetGameServer::getRentedPawnData")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getPartyPawnData(u32 characterId, u32 pawnId) {
    DDON_STUB("cNetGameServer::getPartyPawnData")
    return {};
}

__attribute__((weak)) bool cNetGameServer::returnRentedPawn(s32 slotNo, const nNet::stPawnFeedback& feedback) {
    DDON_STUB("cNetGameServer::returnRentedPawn")
    return {};
}

bool cNetGameServer::joinPartyMyPawn(s32 slotNo) {
    mStatus[73] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(73);
    mErrorCode[73] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    bool b2_0;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_JOIN_PARTY_MYPAWN_REQ(static_cast<unsigned char>(slotNo)) == 0) {
                    b2_0 = false;
                } else {
                    u32 v0_0 = mMyPawnList.size();
                    unsigned int v1_0;
                    if (v0_0 == 0) {
                        v1_0 = 0;
                    } else {
                        MtObject* * v0_1 = mMyPawnList.getBuffer();
                        for (unsigned int i0_2 = 0;;) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12)) != static_cast<unsigned int>(slotNo)) {
                                if ((i0_2 + 1u) < v0_0) {
                                    i0_2 += 1u;
                                } else {
                                    v1_0 = 0;
                                    break;
                                }
                            } else {
                                v1_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8);
                                break;
                            }
                        }
                    }
                    mReqJoinPawnId = v1_0;
                    mStatus[73] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(73);
                    mComTimer[73] = 0.0f;
                    b2_0 = true;
                }
            } else {
                b2_0 = false;
            }
        } else {
            b2_0 = false;
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

bool cNetGameServer::joinPartyRentedPawn(s32 slotNo) {
    mStatus[74] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(74);
    mErrorCode[74] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    bool b2_0;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_JOIN_PARTY_RENTED_PAWN_REQ(static_cast<unsigned char>(slotNo)) == 0) {
                    b2_0 = false;
                } else {
                    u32 v0_0 = mRentedPawnList.size();
                    unsigned int v1_0;
                    if (v0_0 == 0) {
                        v1_0 = 0;
                    } else {
                        MtObject* * v0_1 = mRentedPawnList.getBuffer();
                        for (unsigned int i0_2 = 0;;) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 12)) != static_cast<unsigned int>(slotNo)) {
                                if ((i0_2 + 1u) < v0_0) {
                                    i0_2 += 1u;
                                } else {
                                    v1_0 = 0;
                                    break;
                                }
                            } else {
                                v1_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_1[static_cast<int>(i0_2)]) + 8);
                                break;
                            }
                        }
                    }
                    mReqJoinPawnId = v1_0;
                    mStatus[74] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(74);
                    mComTimer[74] = 0.0f;
                    b2_0 = true;
                }
            } else {
                b2_0 = false;
            }
        } else {
            b2_0 = false;
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

bool cNetGameServer::pawnLost(u32 pawnId) {
    mStatus[75] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(75);
    mErrorCode[75] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_LOST_REQ(pawnId) != 0) {
                    mStatus[75] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(75);
                    mComTimer[75] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLostPawnList() {
    mStatus[76] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(76);
    mErrorCode[76] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LOST_PAWN_LIST_REQ() != 0) {
                    mStatus[76] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(76);
                    mComTimer[76] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::lostPawnRevive(u32 pawnId) {
    mStatus[77] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(77);
    mErrorCode[77] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LOST_PAWN_REVIVE_REQ(pawnId) != 0) {
                    mStatus[77] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(77);
                    mComTimer[77] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::lostPawnPointRevive(u32 pawnId) {
    mStatus[78] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(78);
    mErrorCode[78] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LOST_PAWN_POINT_REVIVE_REQ(pawnId) != 0) {
                    mStatus[78] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(78);
                    mComTimer[78] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::lostPawnGoldenRevive(u32 pawnId) {
    mStatus[79] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(79);
    mErrorCode[79] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ(pawnId) != 0) {
                    mStatus[79] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(79);
                    mComTimer[79] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::lostPawnWalletRevive(u32 pawnId, nCharacter::E_WALLET_POINT_TYPE type, unsigned int cost) {
    DDON_STUB("cNetGameServer::lostPawnWalletRevive")
    return {};
}

bool cNetGameServer::rentalPawnLost(u32 pawnId) {
    mStatus[81] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(81);
    mErrorCode[81] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RENTAL_PAWN_LOST_REQ(pawnId) != 0) {
                    mStatus[81] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(81);
                    mComTimer[81] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getFavoritePawnList() {
    mStatus[82] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(82);
    mErrorCode[82] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_FAVORITE_PAWN_LIST_REQ() != 0) {
                    mStatus[82] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(82);
                    mComTimer[82] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setFavoritePawn(u32 pawnId) {
    mStatus[83] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(83);
    mErrorCode[83] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_FAVORITE_PAWN_REQ(pawnId) != 0) {
                    mStatus[83] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(83);
                    mComTimer[83] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::deleteFavoritePawn(u32 pawnId) {
    mStatus[84] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(84);
    mErrorCode[84] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DELETE_FAVORITE_PAWN_REQ(pawnId) != 0) {
                    mStatus[84] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(84);
                    mComTimer[84] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::updatePawnReactionList(u32 pawnId, const PawnReactionVec& list) {
    DDON_STUB("cNetGameServer::updatePawnReactionList")
    return {};
}

bool cNetGameServer::updatePawnShareRange(u32 pawnId, u8 shareType) {
    mStatus[90] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(90);
    mErrorCode[90] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_PAWN_SHARE_RANGE_REQ(pawnId, shareType) != 0) {
                    mStatus[90] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(90);
                    mComTimer[90] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnHistoryList(u32 pawnId) {
    mStatus[91] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(91);
    mErrorCode[91] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_HISTORY_LIST_REQ(pawnId) != 0) {
                    mStatus[91] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(91);
                    mComTimer[91] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnTotalScore(u32 pawnId) {
    mStatus[92] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(92);
    mErrorCode[92] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_TOTAL_SCORE_REQ(pawnId) != 0) {
                    mStatus[92] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(92);
                    mComTimer[92] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::copyEditInfo(cContextInstHm* pDst, const CEditInfo& src, bool isPlayer) {
    DDON_STUB("cNetGameServer::copyEditInfo")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyEditInfo(cEditParam* pDst, const cCharacterData::stCharacterEdit& src, bool isPlayer) {
    DDON_STUB("cNetGameServer::copyEditInfo")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setPawnListData(CPawnListData* pDst, const CPawnListData& src) {
    DDON_STUB("cNetGameServer::setPawnListData")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setMyPawnList(const PawnListVec& list) {
    DDON_STUB("cNetGameServer::setMyPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setRegisterdPawnList(const RegisterdPawnListVec& list) {
    DDON_STUB("cNetGameServer::setRegisterdPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setRentalPawnList(const RentedPawnListVec& list) {
    DDON_STUB("cNetGameServer::setRentalPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setLostPawnList(const LostPawnListVec& list) {
    DDON_STUB("cNetGameServer::setLostPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setFavoritePawnList(const RegisterdPawnListVec& list) {
    DDON_STUB("cNetGameServer::setFavoritePawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setOfficialPawnList(const RegisterdPawnListVec& list) {
    DDON_STUB("cNetGameServer::setOfficialPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setLegendPawnList(const RegisterdPawnListVec& list) {
    DDON_STUB("cNetGameServer::setLegendPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setNoraPawnList(const RegisterdPawnListVec& list) {
    DDON_STUB("cNetGameServer::setNoraPawnList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setPawnHistoryList(const PawnHistoryVec& list) {
    DDON_STUB("cNetGameServer::setPawnHistoryList")
    /* stub */
}

nUserSession::CPacket_S2C_GET_PAWN_TOTAL_SCORE_RES* cNetGameServer::getGetPawnTotalScorePacket() {
    return mpConnection->mpGetPawnTotalScorePacket;
}

__attribute__((weak)) void cNetGameServer::clearGetPawnTotalScorePacket() {
    DDON_STUB("cNetGameServer::clearGetPawnTotalScorePacket")
    /* stub */
}

nUserSession::CPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES* cNetGameServer::getGetFreeRentalPawnListPacket() {
    return mpConnection->mpGetFreeRentalPawnListPacket;
}

__attribute__((weak)) void cNetGameServer::copyRecvPawnData(cCharacterData::stPawnData* pDstPawnData, const CPawnInfo& srcPawnData, u32 pawnID) {
    DDON_STUB("cNetGameServer::copyRecvPawnData")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyJobData(nJobParam::cJobInfo& dstData, const CCharacterJobData& srcData) {
    DDON_STUB("cNetGameServer::copyJobData")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::updateCharListElement(CCharacterListElement& dst, const CCharacterListElement& src) {
    DDON_STUB("cNetGameServer::updateCharListElement")
    /* stub */
}

void cNetGameServer::copySendEditData(CEditInfo* pDstEditData, const cCharacterData::stCharacterEdit& srcEditData) {
    if (pDstEditData == nullptr) {
        return;
    }
    pDstEditData->m_ucBodyType = srcEditData.mBodyType;
    pDstEditData->m_ucHair = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 32);
    pDstEditData->m_ucBeard = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 36);
    pDstEditData->m_ucMakeup = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 40);
    pDstEditData->m_ucScar = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 44);
    pDstEditData->m_ucPersonality = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 60);
    pDstEditData->m_ucSpeechFreq = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 64);
    pDstEditData->m_ucVoice = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 48);
    pDstEditData->m_usVoicePitch = rCharacterEdit::toU16(static_cast<float>(srcEditData.mVoicePitch), 0.01f);
    pDstEditData->m_ucEyePresetNo = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 68);
    pDstEditData->m_ucNosePresetNo = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 72);
    pDstEditData->m_ucMouthPresetNo = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 76);
    pDstEditData->m_ucEyebrowTexNo = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 80);
    pDstEditData->m_ucColorSkin = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 84);
    pDstEditData->m_ucColorHair = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 88);
    pDstEditData->m_ucColorBeard = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 92);
    pDstEditData->m_ucColorEyebrow = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 96);
    pDstEditData->m_ucColorREye = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 100);
    pDstEditData->m_ucColorLEye = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 104);
    pDstEditData->m_ucColorMakeup = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(&srcEditData) + 108);
    pDstEditData->m_usSokutobu = rCharacterEdit::toU16(srcEditData.mSokutoubu, 0.001f);
    pDstEditData->m_usHitai = rCharacterEdit::toU16(srcEditData.mHitai, 0.001f);
    pDstEditData->m_usMimiJyouge = rCharacterEdit::toU16(srcEditData.mMimijyouge, 0.001f);
    pDstEditData->m_usKannkaku = rCharacterEdit::toU16(srcEditData.mKannkaku, 0.001f);
    pDstEditData->m_usMabisasiJyouge = rCharacterEdit::toU16(srcEditData.mMabisasijyouge, 0.001f);
    pDstEditData->m_usHanakuchiJyouge = rCharacterEdit::toU16(srcEditData.mHanakuchijyouge, 0.001f);
    pDstEditData->m_usAgoSakiHaba = rCharacterEdit::toU16(srcEditData.mAgosakihaba, 0.001f);
    pDstEditData->m_usAgoZengo = rCharacterEdit::toU16(srcEditData.mAgozengo, 0.001f);
    pDstEditData->m_usAgoSakiJyouge = rCharacterEdit::toU16(srcEditData.mAgosakijyouge, 0.001f);
    pDstEditData->m_usHitomiOokisa = rCharacterEdit::toU16(srcEditData.mHitomiookisa, 0.001f);
    pDstEditData->m_usMeOokisa = rCharacterEdit::toU16(srcEditData.mMeookisa, 0.001f);
    pDstEditData->m_usMeKaiten = rCharacterEdit::toU16(srcEditData.mMekaiten, 0.001f);
    pDstEditData->m_usMayuKaiten = rCharacterEdit::toU16(srcEditData.mMayukaiten, 0.0001f);
    pDstEditData->m_usMimiOokisa = rCharacterEdit::toU16(srcEditData.mMimiookisa, 0.001f);
    pDstEditData->m_usMimiMuki = rCharacterEdit::toU16(srcEditData.mMimimuki, 0.001f);
    pDstEditData->m_usElfMimi = rCharacterEdit::toU16(srcEditData.mElfmimi, 0.001f);
    pDstEditData->m_usMikenTakasa = rCharacterEdit::toU16(srcEditData.mMikentakasa, 0.001f);
    pDstEditData->m_usMikenHaba = rCharacterEdit::toU16(srcEditData.mMikenhaba, 0.001f);
    pDstEditData->m_usHohoboneRyou = rCharacterEdit::toU16(srcEditData.mHohoboneryou, 0.001f);
    pDstEditData->m_usHohoboneJyouge = rCharacterEdit::toU16(srcEditData.mHohobonejyouge, 0.001f);
    pDstEditData->m_usHohoniku = rCharacterEdit::toU16(srcEditData.mHohoniku, 0.001f);
    pDstEditData->m_usErahoneJyouge = rCharacterEdit::toU16(srcEditData.mErahonejyouge, 0.001f);
    pDstEditData->m_usErahoneHaba = rCharacterEdit::toU16(srcEditData.mErahonehaba, 0.001f);
    pDstEditData->m_usHanaJyouge = rCharacterEdit::toU16(srcEditData.mHanajyouge, 0.001f);
    pDstEditData->m_usHanaHaba = rCharacterEdit::toU16(srcEditData.mHanahaba, 0.001f);
    pDstEditData->m_usHanaTakasa = rCharacterEdit::toU16(srcEditData.mHanatakasa, 0.001f);
    pDstEditData->m_usHanaKakudo = rCharacterEdit::toU16(srcEditData.mHanakakudo, 0.001f);
    pDstEditData->m_usKuchiHaba = rCharacterEdit::toU16(srcEditData.mKuchihaba, 0.001f);
    pDstEditData->m_usKuchiAtsusa = rCharacterEdit::toU16(srcEditData.mKuchiatsusa, 0.001f);
    pDstEditData->m_usEyebrowUVOffsetX = rCharacterEdit::toU16(srcEditData.mEyebrowUVOffsetX, 0.0001f);
    pDstEditData->m_usEyebrowUVOffsetY = rCharacterEdit::toU16(srcEditData.mEyebrowUVOffsetY, 0.0001f);
    pDstEditData->m_usWrinkle = rCharacterEdit::toU16(srcEditData.mWrinkle, 0.001f);
    pDstEditData->m_usWrinkleAlbedoBlendRate = rCharacterEdit::toU16(srcEditData.mWrinkleAlbedoBlendRate, 0.001f);
    pDstEditData->m_usWrinkleDetailNormalPower = rCharacterEdit::toU16(srcEditData.mWrinkleDetailNormalPower, 0.001f);
    pDstEditData->m_usMuscleAlbedoBlendRate = rCharacterEdit::toU16(srcEditData.mMuscleAlbedoBlendRate, 0.001f);
    pDstEditData->m_usMuscleDetailNormalPower = rCharacterEdit::toU16(srcEditData.mMuscleDetailNormalPower, 0.001f);
    pDstEditData->m_usHeight = rCharacterEdit::toU16(srcEditData.mHeight, 0.01f);
    pDstEditData->m_usHeadSize = rCharacterEdit::toU16(srcEditData.mHeadSize, 0.0001f);
    pDstEditData->m_usNeckScale = rCharacterEdit::toU16(srcEditData.mNeckScale, 0.0001f);
    pDstEditData->m_usNeckOffset = rCharacterEdit::toU16(srcEditData.mNeckOffset, 0.001f);
    pDstEditData->m_usUpperBodyScaleX = rCharacterEdit::toU16(srcEditData.mUpperBodyScaleX, 0.0001f);
    pDstEditData->m_usBellySize = rCharacterEdit::toU16(srcEditData.mBellySize, 0.0001f);
    pDstEditData->m_usTeatScale = rCharacterEdit::toU16(srcEditData.mTeatScale, 0.0001f);
    pDstEditData->m_usTekubiSize = rCharacterEdit::toU16(srcEditData.mTekubiSize, 0.0001f);
    pDstEditData->m_usKoshiOffset = rCharacterEdit::toU16(srcEditData.mKoshiOffset, 0.001f);
    pDstEditData->m_usKoshiSize = rCharacterEdit::toU16(srcEditData.mKoshiSize, 0.0001f);
    pDstEditData->m_usAnkleOffset = rCharacterEdit::toU16(srcEditData.mAnkleOffset, 0.001f);
    pDstEditData->m_usFat = rCharacterEdit::toU16(srcEditData.mFat, 0.0001f);
    pDstEditData->m_usMuscle = rCharacterEdit::toU16(srcEditData.mMuscle, 0.0001f);
    pDstEditData->m_usMotionFilter = rCharacterEdit::toU16(srcEditData.mMotionFilter, 0.0001f);
}

__attribute__((weak)) void cNetGameServer::copyRecvEditData(cCharacterData::stCharacterEdit* pDstEditData, const CEditInfo& srcEditData) {
    DDON_STUB("cNetGameServer::copyRecvEditData")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyRecvCharacterData(cCharacterData& dst, const CCharacterInfo& src) {
    DDON_STUB("cNetGameServer::copyRecvCharacterData")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::useBagItem(MT_CTSTR UID, u32 num) {
    DDON_STUB("cNetGameServer::useBagItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::useJobItems() {
    DDON_STUB("cNetGameServer::useJobItems")
    return {};
}

__attribute__((weak)) bool cNetGameServer::useJobItems(ItemUIDListVec& list) {
    DDON_STUB("cNetGameServer::useJobItems")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getStorageItemList(CommonU8Vec& storageList) {
    DDON_STUB("cNetGameServer::getStorageItemList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::consumeStorageItem() {
    DDON_STUB("cNetGameServer::consumeStorageItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::consumeStorageItem(StorageItemUIDListVec& list) {
    DDON_STUB("cNetGameServer::consumeStorageItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::exchangeSlotItem() {
    DDON_STUB("cNetGameServer::exchangeSlotItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::exchangeSlotItem(u8 sourceStorage, MoveItemUIDFromToVec& list) {
    DDON_STUB("cNetGameServer::exchangeSlotItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::moveItem() {
    DDON_STUB("cNetGameServer::moveItem")
    return {};
}

__attribute__((weak)) bool cNetGameServer::moveItem(u8 sourceStorage, MoveItemUIDFromToVec& list) {
    DDON_STUB("cNetGameServer::moveItem")
    return {};
}

bool cNetGameServer::getCharacterEquipList() {
    mStatus[234] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(234);
    mErrorCode[234] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CHARACTER_EQUIP_LIST_REQ() != 0) {
                    mStatus[234] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(234);
                    mComTimer[234] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnEquipList(unsigned int pawnID) {
    mEquipPawnId = pawnID;
    mStatus[235] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(235);
    mErrorCode[235] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_EQUIP_LIST_REQ(mEquipPawnId) != 0) {
                    mStatus[235] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(235);
                    mComTimer[235] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeCharacterEquip(C2SChangeCharacterEquipInfoVec& changeCharacterEquipList) {
    mStatus[236] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(236);
    mErrorCode[236] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_CHARACTER_EQUIP_REQ(changeCharacterEquipList) != 0) {
                    mStatus[236] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(236);
                    mComTimer[236] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeCharacterStorageEquip(C2SChangeCharacterEquipInfoVec& changeCharacterEquipList) {
    mStatus[237] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(237);
    mErrorCode[237] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ(changeCharacterEquipList) != 0) {
                    mStatus[237] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(237);
                    mComTimer[237] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changePawnEquip(unsigned int pawnID, C2SChangeCharacterEquipInfoVec& changeCharacterEquipList) {
    mStatus[238] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(238);
    mErrorCode[238] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_PAWN_EQUIP_REQ(pawnID, changeCharacterEquipList) != 0) {
                    mStatus[238] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(238);
                    mComTimer[238] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changePawnStorageEquip(unsigned int pawnID, C2SChangeCharacterEquipInfoVec& changeCharacterEquipList) {
    mStatus[239] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(239);
    mErrorCode[239] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ(pawnID, changeCharacterEquipList) != 0) {
                    mStatus[239] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(239);
                    mComTimer[239] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeCharacterEquipJobItem(ChangeEquipJobItemVec& equipJobItemList) {
    mStatus[240] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(240);
    mErrorCode[240] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ(equipJobItemList) != 0) {
                    mStatus[240] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(240);
                    mComTimer[240] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::changePawnEquipJobItem(unsigned int pawnID, ChangeEquipJobItemVec& equipJobItemList) {
    DDON_STUB("cNetGameServer::changePawnEquipJobItem")
    return {};
}

bool cNetGameServer::updateHideCharacterHeadArmor(bool isHide) {
    mStatus[242] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(242);
    mErrorCode[242] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ(isHide) != 0) {
                    mStatus[242] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(242);
                    mComTimer[242] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateHideCharacterLantern(bool isHide) {
    mStatus[243] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(243);
    mErrorCode[243] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ(isHide) != 0) {
                    mStatus[243] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(243);
                    mComTimer[243] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateHidePawnHeadArmor(bool isHide) {
    mStatus[244] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(244);
    mErrorCode[244] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ(isHide) != 0) {
                    mStatus[244] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(244);
                    mComTimer[244] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateHidePawnLantern(bool isHide) {
    mStatus[245] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(245);
    mErrorCode[245] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ(isHide) != 0) {
                    mStatus[245] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(245);
                    mComTimer[245] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getEquipPresetList() {
    mStatus[246] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(246);
    mErrorCode[246] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_EQUIP_PRESET_LIST_REQ() != 0) {
                    mStatus[246] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(246);
                    mComTimer[246] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::updateEquipPreset(unsigned int presetNo, unsigned int pawnID, unsigned char type, MT_CTSTR presetName) {
    DDON_STUB("cNetGameServer::updateEquipPreset")
    return {};
}

bool cNetGameServer::updateEquipPresetName(unsigned int presetNo, MT_CTSTR presetName) {
    mStatus[248] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(248);
    mErrorCode[248] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_EQUIP_PRESET_NAME_REQ(presetNo, presetName) != 0) {
                    mStatus[248] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(248);
                    mComTimer[248] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::setEquipElementParamList(const EquipElementParamVec& srcList, EquipElementParamVec& dstList) {
    DDON_STUB("cNetGameServer::setEquipElementParamList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setItemList(const ItemListVec& srcList, ItemListVec& dstList) {
    DDON_STUB("cNetGameServer::setItemList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setEquipList(const S2CCharacterEquipInfoVec& srcList, S2CCharacterEquipInfoVec& dstList) {
    DDON_STUB("cNetGameServer::setEquipList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setEquipJobItemList(const EquipJobItemVec& srcList, EquipJobItemVec& dstList) {
    DDON_STUB("cNetGameServer::setEquipJobItemList")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::getStorageItemList() {
    DDON_STUB("cNetGameServer::getStorageItemList")
    return {};
}

bool cNetGameServer::getLightQuestList(u32 lightQuestBaseId) {
    mLightQuestBaseId = lightQuestBaseId;
    mStatus[118] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(118);
    mErrorCode[118] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LIGHT_QUEST_LIST_REQ(mLightQuestBaseId) != 0) {
                    mStatus[118] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(118);
                    mComTimer[118] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanQuestList(u32 clanQuestBaseId) {
    mClanQuestBaseId = clanQuestBaseId;
    mStatus[118] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(118);
    mErrorCode[118] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LIGHT_QUEST_LIST_REQ(mClanQuestBaseId) != 0) {
                    mStatus[118] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(118);
                    mComTimer[118] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSetQuestList(u32 distributeId) {
    mSetQuestDistributeId = distributeId;
    mStatus[119] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(119);
    mErrorCode[119] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SET_QUEST_LIST_REQ(mSetQuestDistributeId) != 0) {
                    mStatus[119] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(119);
                    mComTimer[119] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMainQuestList() {
    mStatus[120] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(120);
    mErrorCode[120] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_MAIN_QUEST_LIST_REQ() != 0) {
                    mStatus[120] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(120);
                    mComTimer[120] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getTutorialQuestList(u32 stageNo) {
    mTutorialQuestStageNo = stageNo;
    mStatus[121] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(121);
    mErrorCode[121] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_TUTORIAL_QUEST_LIST_REQ(mTutorialQuestStageNo) != 0) {
                    mStatus[121] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(121);
                    mComTimer[121] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getTimeLimitedQuestList() {
    mStatus[122] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(122);
    mErrorCode[122] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ() != 0) {
                    mStatus[122] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(122);
                    mComTimer[122] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getWorldManageQuestList() {
    mStatus[123] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(123);
    mErrorCode[123] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ() != 0) {
                    mStatus[123] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(123);
                    mComTimer[123] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLotQuestList(u8 lotType) {
    mStatus[125] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(125);
    mErrorCode[125] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LOT_QUEST_LIST_REQ(lotType) != 0) {
                    mStatus[125] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(125);
                    mComTimer[125] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMainQuestCompleteInfo() {
    mStatus[126] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(126);
    mErrorCode[126] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ() != 0) {
                    mStatus[126] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(126);
                    mComTimer[126] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getRecommendedQuestInfoList() {
    mStatus[129] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(129);
    mErrorCode[129] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ() != 0) {
                    mStatus[129] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(129);
                    mComTimer[129] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::questOrder(u32 questScheduleId) {
    mQuestScheduleId = questScheduleId;
    mStatus[130] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(130);
    mErrorCode[130] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_QUEST_ORDER_REQ(mQuestScheduleId) != 0) {
                    mStatus[130] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(130);
                    mComTimer[130] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::questProgress(u32 characterId, u32 questScheduleId, u16 processNo, u32 keyId) {
    DDON_STUB("cNetGameServer::questProgress")
    return {};
}

bool cNetGameServer::questCancel(u32 questScheduleId) {
    mQuestScheduleId = questScheduleId;
    mStatus[132] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(132);
    mErrorCode[132] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_QUEST_CANCEL_REQ(mQuestScheduleId) != 0) {
                    mStatus[132] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(132);
                    mComTimer[132] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::endDistributionQuestCancel() {
    mStatus[142] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(142);
    mErrorCode[142] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ() != 0) {
                    mStatus[142] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(142);
                    mComTimer[142] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::questCompleteFlagClear(u32 questScheduleId) {
    mStatus[134] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(134);
    mErrorCode[134] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ(questScheduleId) != 0) {
                    mStatus[134] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(134);
                    mComTimer[134] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getQuestDetailList(u32 questScheduleId) {
    mStatus[133] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(133);
    mErrorCode[133] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_QUEST_DETAIL_LIST_REQ(questScheduleId) != 0) {
                    mStatus[133] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(133);
                    mComTimer[133] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getQuestCompleteList(u32 questType) {
    mStatus[135] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(135);
    mErrorCode[135] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_QUEST_COMPLETE_LIST_REQ(static_cast<unsigned char>(questType)) != 0) {
                    mStatus[135] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(135);
                    mComTimer[135] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getQuestLayoutFlag(u32 flagNo) {
    mStatus[137] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(137);
    mErrorCode[137] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_QUEST_LAYOUT_FLAG_REQ(flagNo) != 0) {
                    mStatus[137] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(137);
                    mComTimer[137] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSetQuestOpenDateList() {
    mStatus[136] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(136);
    mErrorCode[136] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ() != 0) {
                    mStatus[136] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(136);
                    mComTimer[136] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqBoardQuestAllComplete(u32 baseId) {
    mStatus[144] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(144);
    mErrorCode[144] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LIGHT_QUEST_GP_COMPLETE_REQ(baseId) != 0) {
                    mStatus[144] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(144);
                    mComTimer[144] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::debugQuestForceProgress(u32 questScheduleId, u16 processNo) {
    DDON_STUB("cNetGameServer::debugQuestForceProgress")
    return {};
}

bool cNetGameServer::debugMainQuestJump(u32 questId) {
    mStatus[146] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(146);
    mErrorCode[146] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DEBUG_MAIN_QUEST_JUMP_REQ(questId) != 0) {
                    mStatus[146] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(146);
                    mComTimer[146] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::debugQuestReset(u32 questId) {
    mStatus[147] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(147);
    mErrorCode[147] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DEBUG_QUEST_RESET_REQ(questId) != 0) {
                    mStatus[147] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(147);
                    mComTimer[147] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::debugQuestResetAll(u8 questType) {
    mStatus[148] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(148);
    mErrorCode[148] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DEBUG_QUEST_RESET_ALL_REQ(questType) != 0) {
                    mStatus[148] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(148);
                    mComTimer[148] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getBoughtBoxList() {
    mStatus[462] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(462);
    mErrorCode[462] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_POST_ITEM_LIST_REQ() != 0) {
                    mStatus[462] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(462);
                    mComTimer[462] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getRewardBoxList() {
    mStatus[152] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(152);
    mErrorCode[152] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_REWARD_BOX_LIST_REQ() != 0) {
                    mStatus[152] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(152);
                    mComTimer[152] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getRewardBoxItem(u32 listNo, GetRewardBoxItemVec& itemList) {
    DDON_STUB("cNetGameServer::getRewardBoxItem")
    return {};
}

bool cNetGameServer::getCycleContentsRewardList() {
    mStatus[155] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(155);
    mErrorCode[155] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ() != 0) {
                    mStatus[155] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(155);
                    mComTimer[155] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getCycleContentsRewardItem(u32 listNo, GetRewardBoxItemVec& itemList) {
    DDON_STUB("cNetGameServer::getCycleContentsRewardItem")
    return {};
}

__attribute__((weak)) void cNetGameServer::clearRewardBoxListPacket() {
    DDON_STUB("cNetGameServer::clearRewardBoxListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCycleContentsRewardListPacket() {
    DDON_STUB("cNetGameServer::clearCycleContentsRewardListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCycleContentsRewardItemPacket() {
    DDON_STUB("cNetGameServer::clearCycleContentsRewardItemPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::deliverItem(u32 scheduleId, u16 processNo, ItemUIDListVec& itemUIDList) {
    DDON_STUB("cNetGameServer::deliverItem")
    return {};
}

bool cNetGameServer::decideDeliveryItem(u32 scheduleId, u16 processNo) {
    mStatus[159] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(159);
    mErrorCode[159] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DECIDE_DELIVERY_ITEM_REQ(scheduleId, processNo) != 0) {
                    mStatus[159] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(159);
                    mComTimer[159] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPartyQuestProgressInfo() {
    mStatus[160] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(160);
    mErrorCode[160] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ() != 0) {
                    mStatus[160] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(160);
                    mComTimer[160] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::leaderQuestProgressRequest(u32 scheduleId, u16 processNo, u16 blockNo) {
    DDON_STUB("cNetGameServer::leaderQuestProgressRequest")
    return {};
}

bool cNetGameServer::checkQuestDistribution(u32 scheduleId) {
    mStatus[161] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(161);
    mErrorCode[161] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHECK_QUEST_DISTRIBUTION_REQ(scheduleId) != 0) {
                    mStatus[161] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(161);
                    mComTimer[161] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSetQuestInfoList(u32 distributeId) {
    mSetQuestDistributeId = distributeId;
    mStatus[127] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(127);
    mErrorCode[127] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SET_QUEST_INFO_LIST_REQ(mSetQuestDistributeId) != 0) {
                    mStatus[127] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(127);
                    mComTimer[127] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsList() {
    mStatus[128] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(128);
    mErrorCode[128] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ() != 0) {
                    mStatus[128] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(128);
                    mComTimer[128] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAreaInfoList() {
    mStatus[50] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(50);
    mErrorCode[50] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_INFO_LIST_REQ() != 0) {
                    mStatus[50] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(50);
                    mComTimer[50] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAreaBonusList() {
    mStatus[51] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(51);
    mErrorCode[51] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_BONUS_LIST_REQ() != 0) {
                    mStatus[51] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(51);
                    mComTimer[51] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getQuestPartyBonusList() {
    mStatus[52] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(52);
    mErrorCode[52] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ() != 0) {
                    mStatus[52] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(52);
                    mComTimer[52] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::sendLeaderQuestOrderConditionInfo(const OrderConditionInfoVec& orderConditionList) {
    mStatus[53] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(53);
    mErrorCode[53] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ(orderConditionList) != 0) {
                    mStatus[53] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(53);
                    mComTimer[53] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::sendLeaderWaitOrderQuestList(const CommonU32Vec& scheduleIdList) {
    DDON_STUB("cNetGameServer::sendLeaderWaitOrderQuestList")
    return {};
}

bool cNetGameServer::setReturnSessionForPRT(bool isReturnSession) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mReqReturnSession = isReturnSession;
                return mpConnection->Send_C2S_PRT_READY_SET_RETURN_SESSION(isReturnSession) != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::getGachaList(bool box) {
    if (box) {
        mStatus[471] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(471);
        mErrorCode[471] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_BOX_GACHA_LIST_REQ() != 0) {
                        mStatus[471] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(471);
                        mComTimer[471] = 0.0f;
                        return true;
                    }
                }
            }
        }
    } else {
        mStatus[469] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(469);
        mErrorCode[469] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_GACHA_LIST_REQ() != 0) {
                        mStatus[469] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(469);
                        mComTimer[469] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::clearBoxGachaListPacket() {
    DDON_STUB("cNetGameServer::clearBoxGachaListPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::getGachaBuy(bool box) {
    DDON_STUB("cNetGameServer::getGachaBuy")
    return {};
}

__attribute__((weak)) u32 cNetGameServer::checkGachaBuy() {
    DDON_STUB("cNetGameServer::checkGachaBuy")
    return {};
}

void cNetGameServer::setGachaBuy(const u32 gachaId, const u32 settlementId, const u32 price, const u32 drawNum, s32 drawId) {
    mGachaId = gachaId;
    mGachaSettlementId = settlementId;
    mGachaPrice = price;
    mGachaDrawNum = drawNum;
    mGachaDrawId = static_cast<u32>(drawId);
}

__attribute__((weak)) void cNetGameServer::clearBoxGachaBuyPacket() {
    DDON_STUB("cNetGameServer::clearBoxGachaBuyPacket")
    /* stub */
}

bool cNetGameServer::getBoxGachaItem() {
    mStatus[474] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(474);
    mErrorCode[474] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BOX_GACHA_DRAW_INFO_REQ(mGachaId) != 0) {
                    mStatus[474] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(474);
                    mComTimer[474] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getBoxGachaReset(u32 id) {
    mStatus[473] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(473);
    mErrorCode[473] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BOX_GACHA_RESET_REQ(id) != 0) {
                    mStatus[473] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(473);
                    mComTimer[473] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::clearBoxGachaResetPacket() {
    if (mpConnection->mpGetBoxGachaResetPacket != nullptr) {
        delete mpConnection->mpGetBoxGachaResetPacket;
        mpConnection->mpGetBoxGachaResetPacket = nullptr;
    }
    mpConnection->mpGetBoxGachaResetPacket = new (16u) nUserSession::CPacket_S2C_BOX_GACHA_RESET_RES;
}

__attribute__((weak)) void cNetGameServer::clearBoxGachaDrawInfoPacket() {
    DDON_STUB("cNetGameServer::clearBoxGachaDrawInfoPacket")
    /* stub */
}

LightQuestListVec& cNetGameServer::getLightQuestListRef() {
    return mpConnection->mpGetLightQuestListPacket->m_LightQuestList;
}

SetQuestListVec& cNetGameServer::getSetQuestListRef() {
    return mpConnection->mpGetSetQuestListPacket->m_SetQuestList;
}

MainQuestListVec& cNetGameServer::getMainQuestListRef() {
    return getMainQuestListPacket()->m_MainQuestList;
}

TutorialQuestListVec& cNetGameServer::getTutorialQuestListRef() {
    return getTutorialQuestListPacket()->m_TutorialQuestList;
}

WorldManageQuestListVec& cNetGameServer::getWorldManageQuestListRef() {
    return getWorldManageQuestListPacket()->m_WorldManageQuestList;
}

LotQuestListVec& cNetGameServer::getLotQuestListRef() {
    return getLotQuestListPacket()->m_LotQuestList;
}

nUserSession::CPacket_S2C_GET_LIGHT_QUEST_LIST_RES* cNetGameServer::getLightQuestListPacket() {
    return mpConnection->mpGetLightQuestListPacket;
}

nUserSession::CPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES* cNetGameServer::getLightQuestGpCompletePacket() {
    return mpConnection->mpLightQuestGpCompletePacket;
}

nUserSession::CPacket_S2C_GET_SET_QUEST_LIST_RES* cNetGameServer::getSetQuestListPacket() {
    return mpConnection->mpGetSetQuestListPacket;
}

nUserSession::CPacket_S2C_GET_SET_QUEST_INFO_LIST_RES* cNetGameServer::getSetQuestInfoListPacket() {
    return mpConnection->mpGetSetQuestInfoListPacket;
}

nUserSession::CPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES* cNetGameServer::getRecommendedQuestInfoListPacket() {
    return mpConnection->mpGetRecommendedQuestInfoListPacket;
}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES* cNetGameServer::getCycleContentsNewsListPacket() {
    return mpConnection->mpGetCycleContentsNewsListPacket;
}

nUserSession::CPacket_S2C_GET_END_CONTENTS_GROUP_RES* cNetGameServer::getEndContentsGroupPacket() {
    return mpConnection->mpGetEndContentsGroupPacket;
}

nUserSession::CPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES* cNetGameServer::getQuestScheduleInfoPacket() {
    return mpConnection->mpGetQuestScheduleInfoPacket;
}

nUserSession::CPacket_S2C_GET_AREA_INFO_LIST_RES* cNetGameServer::getAreaInfoListPacket() {
    return mpConnection->mpGetAreaInfoListPacket;
}

nUserSession::CPacket_S2C_GET_AREA_BONUS_LIST_RES* cNetGameServer::getAreaBonusListPacket() {
    return mpConnection->mpGetAreaBonusListPacket;
}

nUserSession::CPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES* cNetGameServer::getQuestPartyBonusListPacket() {
    return mpConnection->mpGetQuestPartyBonusListPacket;
}

nUserSession::CPacket_S2C_GACHA_LIST_RES* cNetGameServer::getGachaListPacket() {
    return mpConnection->mpGetGachaListPacket;
}

nUserSession::CPacket_S2C_GACHA_BUY_RES* cNetGameServer::getGachaBuyPacket() {
    return mpConnection->mpGetGachaBuyPacket;
}

nUserSession::CPacket_S2C_BOX_GACHA_LIST_RES* cNetGameServer::getBoxGachaListPacket() {
    return mpConnection->mpGetBoxGachaListPacket;
}

nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES* cNetGameServer::getBoxGachaBuyPacket() {
    return mpConnection->mpGetBoxGachaBuyPacket;
}

__attribute__((weak)) void cNetGameServer::clerLightQuestGpComplete() {
    DDON_STUB("cNetGameServer::clerLightQuestGpComplete")
    /* stub */
}

CPartyQuestProgressInfo& cNetGameServer::getPartyQuestProgressInfoRef() {
    return mpConnection->mpPartyQuestProgressInfoPacket->m_PartyQuestProgressInfo;
}

nUserSession::CPacket_S2C_GET_QUEST_COMPLETE_LIST_RES* cNetGameServer::getGetQuestCompleteListPacket() {
    return mpConnection->mpGetQuestCompleteListPacket;
}

nUserSession::CPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES* cNetGameServer::getGetSetQuestOpenDateListPacket() {
    return mpConnection->mpGetSetQuestOpenDateListPacket;
}

RewardBoxRecordVec& cNetGameServer::getRewardBoxRecordListRef() {
    return mpConnection->mpGetRewardBoxListPacket->m_RewardBoxRecordList;
}

nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES* cNetGameServer::getCycleContentsRewardListPacket() {
    return mpConnection->mpGetCycleContentsRewardListPacket;
}

nUserSession::CPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES* cNetGameServer::getCycleContentsRewardItemPacket() {
    return mpConnection->mpGetCycleContentsRewardItemPacket;
}

nUserSession::CPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES* cNetGameServer::getGetCycleContentsRewardPacket() {
    return mpConnection->mpCycleContentsRewardPacket;
}

nUserSession::CPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES* cNetGameServer::getEndDistributionQuestCancelPacket() {
    return mpConnection->mpEndDistributionQuestCancelPacket;
}

nUserSession::CPacket_S2C_GET_PRIORITY_QUEST_RES* cNetGameServer::getGetPriorityQuestPacket() {
    return mpConnection->mpGetPriorityQuestPacket;
}

nUserSession::CPacket_S2C_CANCEL_PRIORITY_QUEST_RES* cNetGameServer::getCancelPriorityQuestPacket() {
    return mpConnection->mpCancelPriorityQuestPacket;
}

bool cNetGameServer::getCycleContentsStateList() {
    mStatus[163] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(163);
    mErrorCode[163] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ() != 0) {
                    mStatus[163] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(163);
                    mComTimer[163] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsSituationInfoList(u32 scheduleId) {
    mCycleContentsScheduleId = scheduleId;
    mStatus[164] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(164);
    mErrorCode[164] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ(mCycleContentsScheduleId) != 0) {
                    sQuestManagerExt::getInstance()->mIsGetCycleContentsInfoList = false;
                    mStatus[164] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(164);
                    mComTimer[164] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::playStartCycleContents() {
    mStatus[165] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(165);
    mErrorCode[165] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CYCLE_CONTENTS_PLAY_START_REQ(mCycleContentsScheduleId) != 0) {
                    mStatus[165] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(165);
                    mComTimer[165] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsBorderRewardList(u32 scheduleId) {
    mCycleContentsScheduleId = scheduleId;
    mStatus[166] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(166);
    mErrorCode[166] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ(mCycleContentsScheduleId) != 0) {
                    mStatus[166] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(166);
                    mComTimer[166] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsRankingRewardList(u32 scheduleId) {
    mCycleContentsScheduleId = scheduleId;
    mStatus[167] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(167);
    mErrorCode[167] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ(mCycleContentsScheduleId) != 0) {
                    mStatus[167] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(167);
                    mComTimer[167] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startQuestTime() {
    mStatus[196] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(196);
    mErrorCode[196] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_START_TIMER_REQ() != 0) {
                    mStatus[196] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(196);
                    mComTimer[196] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::contentsPlayInterrupt() {
    mStatus[197] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(197);
    mErrorCode[197] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_INTERRUPT_REQ() != 0) {
                    mStatus[197] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(197);
                    mComTimer[197] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::contentsPlayInterruptAnswer(b8 isInterrupt) {
    mIsContentsInterruptAnswer = isInterrupt;
    mStatus[198] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(198);
    mErrorCode[198] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PLAY_INTERRUPT_ANSWER_REQ(mIsContentsInterruptAnswer) != 0) {
                    mStatus[198] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(198);
                    mComTimer[198] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cycleContentsPlayEnd() {
    mStatus[199] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(199);
    mErrorCode[199] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CYCLE_CONTENTS_PLAY_END_REQ() != 0) {
                    mStatus[199] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(199);
                    mComTimer[199] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsPointList(u32 scheduleId) {
    mCycleContentsScheduleId = scheduleId;
    mStatus[200] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(200);
    mErrorCode[200] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ(mCycleContentsScheduleId) != 0) {
                    mStatus[200] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(200);
                    mComTimer[200] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCycleContentsNowPointList(u32 scheduleId) {
    mCycleContentsScheduleId = scheduleId;
    mStatus[201] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(201);
    mErrorCode[201] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ(mCycleContentsScheduleId) != 0) {
                    mStatus[201] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(201);
                    mComTimer[201] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::setCycleContentsStateList(const CycleContentsStateListVec& list) {
    DDON_STUB("cNetGameServer::setCycleContentsStateList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setQuestContentsSituationInfo(const QuestContentsSituationInfoVec& list) {
    DDON_STUB("cNetGameServer::setQuestContentsSituationInfo")
    /* stub */
}

nUserSession::CPacket_S2C_RAID_BOSS_POINT_NOTICE* cNetGameServer::getGetRaidBossPointPacket() {
    return mpConnection->mpGetRaidBossPointPacket;
}

BorderRewardRecordVec& cNetGameServer::getBorderRewardListRef() {
    return mpConnection->mpBorderRewardListPacket->m_BorderRewardRecordList;
}

RankingRewardRecordVec& cNetGameServer::getRankingRewardListRef() {
    return mpConnection->mpRankingRewardListPacket->m_RankingRewardRecordList;
}

CQuestPointDetail& cNetGameServer::getCycleContentsPointListRef() {
    return mpConnection->mpGetCycleContentsPointListPacket->m_QuestPointDetail;
}

bool cNetGameServer::getEndContentsGroup(u32 endContentsGroupId) {
    mEndContentsGroupId = endContentsGroupId;
    mStatus[202] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(202);
    mErrorCode[202] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_END_CONTENTS_GROUP_REQ(mEndContentsGroupId) != 0) {
                    mStatus[202] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(202);
                    mComTimer[202] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getQuestIdFromscheduleId(u32 scheduleId) {
    mStatus[203] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(203);
    mErrorCode[203] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_QUEST_SCHEDULE_INFO_REQ(scheduleId) != 0) {
                    mStatus[203] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(203);
                    mComTimer[203] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::chatDispGachaResult() {
    DDON_STUB("cNetGameServer::chatDispGachaResult")
    /* stub */
}

bool cNetGameServer::getStageList() {
    mStatus[174] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(174);
    mErrorCode[174] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_STAGE_LIST_REQ() != 0) {
                    mStatus[174] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(174);
                    mComTimer[174] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::areaChange() {
    mStatus[175] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(175);
    mErrorCode[175] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    cSeedGameSvConnection* v0_4 = mpConnection;
    bool b2_0;
    if (v0_4 != nullptr) {
        if (v0_4->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (v0_4->isLoginSuccess()) {
                u32 v0_5 = mStageList.mLength;
                if (v0_5 == 0) {
                    b2_0 = false;
                } else {
                    u32 v0_2 = mReqAreaChangeStageNo;
                    MtObject* * v0_3 = mStageList.getBuffer();
                    for (unsigned int i0_0 = 0;;) {
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 12)) != v0_2) {
                            if ((i0_0 + 1u) < v0_5) {
                                i0_0 += 1u;
                            } else {
                                break;
                            }
                        } else {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 8)) != 0) {
                                if (v0_4->Send_C2S_AREA_CHANGE_REQ(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_3[static_cast<int>(i0_0)]) + 8), mReqAreaChangeJumpType) != 0) {
                                    mStatus[175] = sNetworkExt::NET_STAT_REQ;
                                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(175);
                                    mComTimer[175] = 0.0f;
                                    mReqAreaChangeJumpType = 0;
                                    b2_0 = true;
                                } else {
                                    b2_0 = false;
                                }
                            } else {
                                b2_0 = false;
                            }
                            return b2_0;
                        }
                    }
                    b2_0 = false;
                }
            } else {
                b2_0 = false;
            }
        } else {
            b2_0 = false;
        }
    } else {
        b2_0 = false;
    }
    return b2_0;
}

bool cNetGameServer::areaChange(u32 stageNo) {
    mReqAreaChangeStageNo = stageNo;
    return areaChange();
}

__attribute__((weak)) bool cNetGameServer::getEnemySetList(CDataStageLayoutID SLID, u32 subId) {
    DDON_STUB("cNetGameServer::getEnemySetList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::enemyKilled(CDataStageLayoutID SLID, u32 setId, u32 innerId, f64 posX, f32 posY, f64 posZ, bool NoReword, u32 regionFlag) {
    DDON_STUB("cNetGameServer::enemyKilled")
    return {};
}

__attribute__((weak)) bool cNetGameServer::enemyGroupEnter(CDataStageLayoutID SLID) {
    DDON_STUB("cNetGameServer::enemyGroupEnter")
    return {};
}

__attribute__((weak)) bool cNetGameServer::enemyGroupLeave(CDataStageLayoutID SLID) {
    DDON_STUB("cNetGameServer::enemyGroupLeave")
    return {};
}

__attribute__((weak)) bool cNetGameServer::enemyBreakRegion(CDataStageLayoutID SLID, u32 setId, u32 regionNo) {
    DDON_STUB("cNetGameServer::enemyBreakRegion")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getItemSetList(CDataStageLayoutID SLID) {
    DDON_STUB("cNetGameServer::getItemSetList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getGatheringItemList(CDataStageLayoutID SLID, u32 posId, MT_CTSTR UID) {
    DDON_STUB("cNetGameServer::getGatheringItemList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getGatheringItem(CDataStageLayoutID SLID, u32 posId, GatheringItemGetRequestVec& list) {
    DDON_STUB("cNetGameServer::getGatheringItem")
    return {};
}

bool cNetGameServer::getPawnVoiceListReq() {
    mStatus[230] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(230);
    mErrorCode[230] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_EDIT_GET_VOICE_LIST_REQ() != 0) {
                    mStatus[230] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(230);
                    mComTimer[230] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getEditSalonInfoReq() {
    mStatus[231] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(231);
    mErrorCode[231] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_EDIT_GET_GP_PRICE_REQ() != 0) {
                    mStatus[231] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(231);
                    mComTimer[231] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::plTouchOmNtc(u32 stageNo, u32 groupNo, s32 setNo) {
    DDON_STUB("cNetGameServer::plTouchOmNtc")
    return {};
}

__attribute__((weak)) void cNetGameServer::setStageList(const StageInfoVec& list) {
    DDON_STUB("cNetGameServer::setStageList")
    /* stub */
}

u32 cNetGameServer::convertIdToStageNo(u32 id) {
    if (mStageList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mStageList.getBuffer()[static_cast<int>(i)]) + 8)) == id) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mStageList.getBuffer()[static_cast<int>(i)]) + 12);
            }
            i += 1u;
        } while (i < mStageList.mLength);
    }
    return 0;
}

u32 cNetGameServer::convertStageNoToId(u32 stageNo) {
    if (mStageList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mStageList.getBuffer()[static_cast<int>(i)]) + 12)) == stageNo) {
                return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mStageList.getBuffer()[static_cast<int>(i)]) + 8);
            }
            i += 1u;
        } while (i < mStageList.mLength);
    }
    return 0;
}

__attribute__((weak)) void cNetGameServer::setGatheringItemList(CDataStageLayoutID SLID, const u32 posId, const GatheringItemElementVec& list) {
    DDON_STUB("cNetGameServer::setGatheringItemList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setGatheringItem(CDataStageLayoutID SLID, const u32 posId, const GatheringItemGetRequestVec& list) {
    DDON_STUB("cNetGameServer::setGatheringItem")
    /* stub */
}

bool cNetGameServer::setOmInstantKeyValue(COmData& value) {
    mStatus[182] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(182);
    mErrorCode[182] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_OM_INSTANT_KEY_VALUE_REQ(value) != 0) {
                    mStatus[182] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(182);
                    mComTimer[182] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getOmInstantKeyValueAll() {
    mStatus[184] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(184);
    mErrorCode[184] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ() != 0) {
                    mStatus[184] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(184);
                    mComTimer[184] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::exchangeOmInstantKeyValue(COmData& value) {
    mStatus[185] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(185);
    mErrorCode[185] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ(value) != 0) {
                    mStatus[185] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(185);
                    mComTimer[185] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getDropItemList(CDataStageLayoutID SLID, u32 setId) {
    DDON_STUB("cNetGameServer::getDropItemList")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getDropItem(CDataStageLayoutID SLID, u32 listId, GatheringItemGetRequestVec& requestList) {
    DDON_STUB("cNetGameServer::getDropItem")
    return {};
}

nUserSession::CPacket_S2C_GET_DROP_ITEM_LIST_RES* cNetGameServer::getDropItemListPacket() {
    return mpConnection->mpGetDropItemListPacket;
}

bool cNetGameServer::getFurnitureList() {
    mStatus[513] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(513);
    mErrorCode[513] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_FURNITURE_LIST_GET_REQ() != 0) {
                    mStatus[513] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(513);
                    mComTimer[513] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setFurnitureLayout(FurnitureLayoutDataVec& vec) {
    mStatus[514] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(514);
    mErrorCode[514] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (vec.mLength != 0) {
                    if (mpConnection->Send_C2S_FURNITURE_LAYOUT_REQ(vec) != 0) {
                        mStatus[514] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(514);
                        mComTimer[514] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getTrainingRoomEnemyList() {
    mStatus[194] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(194);
    mErrorCode[194] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ() != 0) {
                    mStatus[194] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(194);
                    mComTimer[194] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setTrainingRoomEnemy(u32 id, u32 level) {
    mStatus[195] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(195);
    mErrorCode[195] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_TRANING_ROOM_SET_ENEMY_REQ(id, level) != 0) {
                    mStatus[195] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(195);
                    mComTimer[195] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES* cNetGameServer::getTrainingRoomGetEnemyList() {
    return mpConnection->mpTrainingRoomGetEnemyList;
}

bool cNetGameServer::getCogId() {
    mStatus[210] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(210);
    mErrorCode[210] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_COG_GET_ID_REQ() != 0) {
                    mStatus[210] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(210);
                    mComTimer[210] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGP() {
    mStatus[204] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(204);
    mErrorCode[204] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_GP_REQ() != 0) {
                    mStatus[204] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(204);
                    mComTimer[204] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCAP() {
    mStatus[207] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(207);
    mErrorCode[207] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CAP_REQ() != 0) {
                    mStatus[207] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(207);
                    mComTimer[207] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeCAPToGP() {
    mStatus[208] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(208);
    mErrorCode[208] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ() != 0) {
                    mStatus[208] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(208);
                    mComTimer[208] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeCAPToGP(u32 listId) {
    mReqChangeCAPToGPListId = listId;
    mStatus[209] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(209);
    mErrorCode[209] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_CAP_TO_GP_REQ(mReqChangeCAPToGPListId) != 0) {
                    mStatus[209] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(209);
                    mComTimer[209] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPAvailableList() {
    mStatus[217] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(217);
    mErrorCode[217] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ() != 0) {
                    mStatus[217] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(217);
                    mComTimer[217] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPUseAvailableItem(const u32 in_AvailableId) {
    mStatus[218] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(218);
    mErrorCode[218] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ(in_AvailableId) != 0) {
                    mStatus[218] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(218);
                    mComTimer[218] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPValidList() {
    mStatus[219] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(219);
    mErrorCode[219] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_COURSE_GET_VALID_LIST_REQ() != 0) {
                    mStatus[219] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(219);
                    mComTimer[219] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPBuyHistory() {
    mStatus[220] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(220);
    mErrorCode[220] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_GET_BUY_HISTORY_REQ() != 0) {
                    mStatus[220] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(220);
                    mComTimer[220] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCAPChargeURL() {
    mStatus[221] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(221);
    mErrorCode[221] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ() != 0) {
                    mStatus[221] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(221);
                    mComTimer[221] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPDetailHistory(bool IsAllHistory) {
    mStatus[205] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(205);
    mErrorCode[205] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_GP_DETAIL_REQ(IsAllHistory) != 0) {
                    mStatus[205] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(205);
                    mComTimer[205] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPPeriod() {
    mStatus[206] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(206);
    mErrorCode[206] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_GP_PERIOD_REQ() != 0) {
                    mStatus[206] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(206);
                    mComTimer[206] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPShopMenuList() {
    mStatus[222] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(222);
    mErrorCode[222] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ() != 0) {
                    mStatus[222] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(222);
                    mComTimer[222] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPShopLineup(u32 DisplayID) {
    mStatus[223] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(223);
    mErrorCode[223] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ(DisplayID) != 0) {
                    mStatus[223] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(223);
                    mComTimer[223] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqGPShopBuyItem(u32 DisplayLineupID) {
    mStatus[224] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(224);
    mErrorCode[224] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_DISPLAY_BUY_REQ(DisplayLineupID) != 0) {
                    mStatus[224] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(224);
                    mComTimer[224] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPShopCanBuyPawn(u32 LineupId) {
    mStatus[232] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(232);
    mErrorCode[232] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_CAN_BUY_PAWN_REQ(LineupId) != 0) {
                    mStatus[232] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(232);
                    mComTimer[232] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGPShopCanBuyPawnVoice(u32 LineupId) {
    mStatus[233] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(233);
    mErrorCode[233] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ(LineupId) != 0) {
                    mStatus[233] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(233);
                    mComTimer[233] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES* cNetGameServer::getGetCAPToGPChangeListPacket() {
    return mpConnection->mpGetCAPToGPChangeListPacket;
}

nUserSession::CPacket_S2C_CHANGE_CAP_TO_GP_RES* cNetGameServer::getChangeCAPToGPPacket() {
    return mpConnection->mpChangeCAPToGPPacket;
}

nUserSession::CPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES* cNetGameServer::getGPShopCourseAvailableListPacket() {
    return mpConnection->mpGPShopCourseAvailableListPacket;
}

nUserSession::CPacket_S2C_GP_COURSE_GET_VALID_LIST_RES* cNetGameServer::getGPShopCourseValidListPacket() {
    return mpConnection->mpGPShopCourseValidListPacket;
}

nUserSession::CPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES* cNetGameServer::getGPShopBuyHistoryPacket() {
    return mpConnection->mpGPShopBuyHistoryPacket;
}

nUserSession::CPacket_S2C_GET_GP_DETAIL_RES* cNetGameServer::getGPDetailHistoryPacket() {
    return mpConnection->mpGPGetDetailHistoryPacket;
}

nUserSession::CPacket_S2C_GET_GP_PERIOD_RES* cNetGameServer::getGPPeriodPacket() {
    return mpConnection->mpGPGetPeriodPacket;
}

void cNetGameServer::releaseGPPeriodPacket() {
    if (mpConnection->mpGPGetPeriodPacket == nullptr) {
        return;
    }
    delete mpConnection->mpGPGetPeriodPacket;
    mpConnection->mpGPGetPeriodPacket = nullptr;
}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES* cNetGameServer::getGPShopMenuListPacket() {
    return mpConnection->mpGPShopMenuList;
}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES* cNetGameServer::getGPShopLineupPacket() {
    return mpConnection->mpGPShopLineup;
}

nUserSession::CPacket_S2C_GP_SHOP_DISPLAY_BUY_RES* cNetGameServer::getGPShopBuyRecievePacket() {
    return mpConnection->mpGPShopBuyRecieve;
}

bool cNetGameServer::getCraftProgressList() {
    mStatus[249] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(249);
    mErrorCode[249] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CRAFT_PROGRESS_LIST_REQ() != 0) {
                    mStatus[249] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(249);
                    mComTimer[249] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startCraft(u32 recipeId, CraftMaterialVec& craftMaterialList, MT_CTSTR toppingUId, u32 craftMainPawnId, CraftSupportPawnIDVec& craftSupportPawnIdList, u8 createCount) {
    mStatus[251] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(251);
    mErrorCode[251] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_START_CRAFT_REQ(recipeId, craftMaterialList, toppingUId, craftMainPawnId, craftSupportPawnIdList, createCount) != 0) {
                    mStatus[251] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(251);
                    mComTimer[251] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCraftProductInfo(u32 craftMainPawnId, u8 debugFlag) {
    mStatus[252] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(252);
    mErrorCode[252] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CRAFT_PRODUCT_INFO_REQ(craftMainPawnId, debugFlag) != 0) {
                    mStatus[252] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(252);
                    mComTimer[252] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getCraftProduct(u32 craftMainPawnId, u32 storageType, u8 debugFlag) {
    DDON_STUB("cNetGameServer::getCraftProduct")
    return {};
}

bool cNetGameServer::cancelCraft(u32 craftMainPawnId) {
    mStatus[254] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(254);
    mErrorCode[254] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CANCEL_CRAFT_REQ(craftMainPawnId) != 0) {
                    mStatus[254] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(254);
                    mComTimer[254] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startEquipGradeUp(MT_CTSTR equipItemUId, CraftMaterialVec& craftMaterialList, u32 craftMainPawnId, CraftSupportPawnIDVec& craftSupportPawnIdList) {
    mStatus[255] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(255);
    mErrorCode[255] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_START_EQUIP_GRADE_UP_REQ(equipItemUId, craftMaterialList, craftMainPawnId, craftSupportPawnIdList) != 0) {
                    mStatus[255] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(255);
                    mComTimer[255] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startAttachElement(MT_CTSTR equipItemUId, CraftElementVec& craftElementList, u32 craftMainPawnId, CraftSupportPawnIDVec& craftSupportPawnIdList) {
    mStatus[256] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(256);
    mErrorCode[256] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_START_ATTACH_ELEMENT_REQ(equipItemUId, craftElementList, craftMainPawnId, craftSupportPawnIdList) != 0) {
                    mStatus[256] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(256);
                    mComTimer[256] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startDetachElement(MT_CTSTR equipItemUId, CraftElementVec& craftElementList, u32 craftMainPawnId, CraftSupportPawnIDVec& craftSupportPawnIdList) {
    mStatus[257] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(257);
    mErrorCode[257] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_START_DETACH_ELEMENT_REQ(equipItemUId, craftElementList, craftMainPawnId, craftSupportPawnIdList) != 0) {
                    mStatus[257] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(257);
                    mComTimer[257] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startEquipColorChange(MT_CTSTR equipItemUId, u8 color, CraftColorantVec& craftColorantList, u32 craftMainPawnId, CraftSupportPawnIDVec& craftSupportPawnIdList) {
    mStatus[258] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(258);
    mErrorCode[258] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_START_EQUIP_COLOR_CHANGE_REQ(equipItemUId, color, craftColorantList, craftMainPawnId, craftSupportPawnIdList) != 0) {
                    mStatus[258] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(258);
                    mComTimer[258] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::craftSkillUp(u32 pawnId, u32 skillType, u32 skillLevel) {
    DDON_STUB("cNetGameServer::craftSkillUp")
    return {};
}

bool cNetGameServer::getCraftSetting() {
    mStatus[508] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(508);
    mErrorCode[508] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CRAFT_SETTING_REQ() != 0) {
                    mStatus[508] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(508);
                    mComTimer[508] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::craftTimeSaving(u32 pawnId, u32 costId, u32 num, bool isInit) {
    DDON_STUB("cNetGameServer::craftTimeSaving")
    return {};
}

bool cNetGameServer::getCraftIrReductionDataList() {
    mStatus[511] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(511);
    mErrorCode[511] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ() != 0) {
                    mStatus[511] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(511);
                    mComTimer[511] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getCraftRecipe(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, u32 offset, s32 num) {
    DDON_STUB("cNetGameServer::getCraftRecipe")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getCraftRecipe(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, CommonU32Vec& list) {
    DDON_STUB("cNetGameServer::getCraftRecipe")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getCraftGradeupRecipe(nCraft::E_CRAFT_RECIPE_CATEGORY_TYPE category, u32 offset, s32 num, CommonU32Vec& list) {
    DDON_STUB("cNetGameServer::getCraftGradeupRecipe")
    return {};
}

bool cNetGameServer::getLockedEquipElementList() {
    mStatus[539] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(539);
    mErrorCode[539] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ() != 0) {
                    mStatus[539] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(539);
                    mComTimer[539] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::reqCraftSkillAnalyze(nCraft::E_CRAFT_TYPE craftType, u32 recipeId, u32 ItemId, u32 pawnId, const CommonU32Vec& assistPawnIds, u32 createCount) {
    DDON_STUB("cNetGameServer::reqCraftSkillAnalyze")
    return {};
}

nUserSession::CPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES* cNetGameServer::getGetCraftProgressListPacket() {
    return mpConnection->mpGetCraftProgressListPacket;
}

nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES* cNetGameServer::getGetCraftProductInfoPacket() {
    return mpConnection->mpGetCraftProductInfoPacket;
}

nUserSession::CPacket_S2C_GET_CRAFT_PRODUCT_RES* cNetGameServer::getGetCraftProductPacket() {
    return mpConnection->mpGetCraftProductPacket;
}

nUserSession::CPacket_S2C_GET_CRAFT_SETTING_RES* cNetGameServer::getCraftSettingPacket() {
    return mpConnection->mpGetCraftSettingPacket;
}

nUserSession::CPacket_S2C_CRAFT_SKILL_ANALYZE_RES* cNetGameServer::getCraftSkillAnalizePacket() {
    return mpConnection->mpCraftSkillAnalizePacket;
}

nUserSession::CPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES* cNetGameServer::getCraftLockedElementListPacket() {
    return mpConnection->mpGetCraftLockedElementListPacket;
}

__attribute__((weak)) void cNetGameServer::clearCraftProgressListPacket() {
    DDON_STUB("cNetGameServer::clearCraftProgressListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCraftProductInfoPacket() {
    DDON_STUB("cNetGameServer::clearCraftProductInfoPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCraftProductPacket() {
    DDON_STUB("cNetGameServer::clearCraftProductPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCraftSettingPacket() {
    DDON_STUB("cNetGameServer::clearCraftSettingPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCraftSkillAnalizePacket() {
    DDON_STUB("cNetGameServer::clearCraftSkillAnalizePacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearCraftLockedElementListPacket() {
    DDON_STUB("cNetGameServer::clearCraftLockedElementListPacket")
    /* stub */
}

bool cNetGameServer::releaseWarpPoint(u32 pointId) {
    mStatus[260] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(260);
    mErrorCode[260] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RELEASE_WARP_POINT_REQ(pointId) != 0) {
                    mStatus[260] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(260);
                    mComTimer[260] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getWarpPointList(u32 pointId) {
    mStatus[261] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(261);
    mErrorCode[261] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_WARP_POINT_LIST_REQ(pointId) != 0) {
                    mStatus[261] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(261);
                    mComTimer[261] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReleaseWarpPointList() {
    mStatus[262] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(262);
    mErrorCode[262] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RELEASE_WARP_POINT_LIST_REQ() != 0) {
                    mStatus[262] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(262);
                    mComTimer[262] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::warp(u32 pointId, u32 destPointId, u32 price) {
    DDON_STUB("cNetGameServer::warp")
    return {};
}

bool cNetGameServer::getFavoriteWarpPointList(u32 areaId) {
    mStatus[264] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(264);
    mErrorCode[264] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (areaId == 0) {
                    u32 t0 = sGame::getInstance()->getArea(static_cast<MtVector3*>(nullptr));
                    if (mpConnection->Send_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ(t0) != 0) {
                        mStatus[264] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(264);
                        mComTimer[264] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (mpConnection->Send_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ(areaId) != 0) {
                        mStatus[264] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(264);
                        mComTimer[264] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::registerFavoriteWarp(u32 slotNo, u32 pointId) {
    mStatus[266] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(266);
    mErrorCode[266] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REGISTER_FAVORITE_WARP_REQ(slotNo, pointId) != 0) {
                    mStatus[266] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(266);
                    mComTimer[266] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::partyWarp() {
    mStatus[267] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(267);
    mErrorCode[267] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTY_WARP_REQ() != 0) {
                    mStatus[267] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(267);
                    mComTimer[267] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAreaWarpPointList() {
    mStatus[268] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(268);
    mErrorCode[268] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                const u32 areaId = sGame::getInstance()->getArea(static_cast<MtVector3*>(nullptr));
                if (mpConnection->Send_C2S_GET_AREA_WARP_POINT_LIST_REQ(areaId) != 0) {
                    mStatus[268] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(268);
                    mComTimer[268] = 0.0f;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool cNetGameServer::areaWarp(u32 pointId, u32 price) {
    DDON_STUB("cNetGameServer::areaWarp")
    return {};
}

bool cNetGameServer::warpEndNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_WARP_END_NTC() != 0;
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_WARP_POINT_LIST_RES* cNetGameServer::getGetWarpPointListPacket() {
    return mpConnection->mpGetWarpPointListPacket;
}

nUserSession::CPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES* cNetGameServer::getGetFavoriteWarpPointListPacket() {
    return mpConnection->mpGetFavoriteWarpPointListPacket;
}

nUserSession::CPacket_S2C_GET_AREA_WARP_POINT_LIST_RES* cNetGameServer::getGetAreaWarpPointListPacket() {
    return mpConnection->mpGetAreaWarpPointListPacket;
}

bool cNetGameServer::getAcquirableSkillList(u8 job) {
    mStatus[318] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(318);
    mErrorCode[318] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ(job) != 0) {
                    mStatus[318] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(318);
                    mComTimer[318] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAcquirableAbilityList(u8 job) {
    mStatus[319] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(319);
    mErrorCode[319] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ(job) != 0) {
                    mStatus[319] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(319);
                    mComTimer[319] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::learnNormalSkill(u8 job, u8 type, u32 skillID) {
    mStatus[320] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(320);
    mErrorCode[320] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LEARN_NORMAL_SKILL_REQ(job, skillID) != 0) {
                    mStatus[320] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(320);
                    mComTimer[320] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::learnSkill(u8 job, u8 type, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::learnSkill")
    return {};
}

__attribute__((weak)) bool cNetGameServer::learnAbility(u8 job, u8 type, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::learnAbility")
    return {};
}

__attribute__((weak)) bool cNetGameServer::learnPawnNormalSkill(u32 pawnId, u8 job, u32 skillID) {
    DDON_STUB("cNetGameServer::learnPawnNormalSkill")
    return {};
}

__attribute__((weak)) bool cNetGameServer::learnPawnSkill(u32 pawnId, u8 job, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::learnPawnSkill")
    return {};
}

__attribute__((weak)) bool cNetGameServer::learnPawnAbility(u32 pawnId, u32 abilityId, u32 abilityLv) {
    DDON_STUB("cNetGameServer::learnPawnAbility")
    return {};
}

bool cNetGameServer::getLearnedNormalSkillList() {
    mStatus[326] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(326);
    mErrorCode[326] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ() != 0) {
                    mStatus[326] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(326);
                    mComTimer[326] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLearnedSkillList() {
    mStatus[327] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(327);
    mErrorCode[327] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LEARNED_SKILL_LIST_REQ() != 0) {
                    mStatus[327] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(327);
                    mComTimer[327] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLearnedAbilityList() {
    mStatus[328] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(328);
    mErrorCode[328] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LEARNED_ABILITY_LIST_REQ() != 0) {
                    mStatus[328] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(328);
                    mComTimer[328] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLearnedNormalSkillList(u32 pawnId) {
    mStatus[329] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(329);
    mErrorCode[329] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ(pawnId) != 0) {
                    mStatus[329] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(329);
                    mComTimer[329] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLearnedSkillList(u32 pawnId) {
    mStatus[330] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(330);
    mErrorCode[330] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ(pawnId) != 0) {
                    mStatus[330] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(330);
                    mComTimer[330] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLearnedAbilityList(u32 pawnId) {
    mStatus[331] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(331);
    mErrorCode[331] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ(pawnId) != 0) {
                    mStatus[331] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(331);
                    mComTimer[331] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::setSkill(u8 job, u8 slotNo, u8 type, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::setSkill")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setAbility(u8 job, u8 slotNo, u8 type, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::setAbility")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setPawnSkill(u32 pawnId, u8 job, u8 slotNo, u32 skillID, u32 skillLv) {
    DDON_STUB("cNetGameServer::setPawnSkill")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setPawnAbility(u32 pawnId, u8 slotNo, u32 abilityID, u32 abilityLv) {
    DDON_STUB("cNetGameServer::setPawnAbility")
    return {};
}

bool cNetGameServer::setOffSkill(u8 job, u8 slotNo) {
    mStatus[336] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(336);
    mErrorCode[336] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_OFF_SKILL_REQ(job, slotNo) != 0) {
                    mStatus[336] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(336);
                    mComTimer[336] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setOffAbility(u8 slotNo) {
    mStatus[337] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(337);
    mErrorCode[337] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_OFF_ABILITY_REQ(slotNo) != 0) {
                    mStatus[337] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(337);
                    mComTimer[337] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::setOffPawnSkill(u32 pawnId, u8 job, u8 slotNo) {
    DDON_STUB("cNetGameServer::setOffPawnSkill")
    return {};
}

bool cNetGameServer::setOffPawnAbility(u32 pawnId, u8 slotNo) {
    mStatus[339] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(339);
    mErrorCode[339] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_OFF_PAWN_ABILITY_REQ(pawnId, slotNo) != 0) {
                    mStatus[339] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(339);
                    mComTimer[339] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSetSkillList(u8 job) {
    mStatus[340] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(340);
    mErrorCode[340] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SET_SKILL_LIST_REQ(job) != 0) {
                    mStatus[340] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(340);
                    mComTimer[340] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSetAbilityList() {
    mStatus[341] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(341);
    mErrorCode[341] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SET_ABILITY_LIST_REQ() != 0) {
                    mStatus[341] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(341);
                    mComTimer[341] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnSetSkillList(u32 pawnId, u8 job) {
    mStatus[342] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(342);
    mErrorCode[342] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_SET_SKILL_LIST_REQ(pawnId, job) != 0) {
                    mStatus[342] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(342);
                    mComTimer[342] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnSetAbilityList(u32 pawnId) {
    mStatus[343] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(343);
    mErrorCode[343] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_SET_ABILITY_LIST_REQ(pawnId) != 0) {
                    mStatus[343] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(343);
                    mComTimer[343] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReleaseSkillList() {
    mStatus[346] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(346);
    mErrorCode[346] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RELEASE_SKILL_LIST_REQ() != 0) {
                    mStatus[346] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(346);
                    mComTimer[346] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReleaseAbilityList() {
    mStatus[347] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(347);
    mErrorCode[347] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RELEASE_ABILITY_LIST_REQ() != 0) {
                    mStatus[347] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(347);
                    mComTimer[347] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::registerPawnPresetAbility(u32 pawnId, u8 presetNo) {
    mStatus[348] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(348);
    mErrorCode[348] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REGISTER_PRESET_ABILITY_REQ(pawnId, presetNo) != 0) {
                    mStatus[348] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(348);
                    mComTimer[348] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setPresetAbilityName(u8 presetNo, MT_CTSTR presetName) {
    mStatus[356] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(356);
    mErrorCode[356] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_PRESET_ABILITY_NAME_REQ(presetNo, presetName) != 0) {
                    mStatus[356] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(356);
                    mComTimer[356] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPresetAbilityList() {
    mStatus[350] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(350);
    mErrorCode[350] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PRESET_ABILITY_LIST_REQ() != 0) {
                    mStatus[350] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(350);
                    mComTimer[350] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setPresetAbilityList(u8 presetNo) {
    mStatus[349] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(349);
    mErrorCode[349] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_PRESET_ABILITY_LIST_REQ(0u, presetNo) != 0) {
                    mStatus[349] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(349);
                    mComTimer[349] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setPawnPresetAbilityList(u32 pawnId, u8 presetNo) {
    mStatus[349] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(349);
    mErrorCode[349] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SET_PRESET_ABILITY_LIST_REQ(pawnId, presetNo) != 0) {
                    mStatus[349] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(349);
                    mComTimer[349] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getCurrentSetSkillList() {
    mStatus[352] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(352);
    mErrorCode[352] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_CURRENT_SET_SKILL_LIST_REQ() != 0) {
                    mStatus[352] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(352);
                    mComTimer[352] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAbilitySetCost() {
    mStatus[354] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(354);
    mErrorCode[354] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_ABILITY_COST_REQ() != 0) {
                    mStatus[354] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(354);
                    mComTimer[354] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnAbilitySetCost(u32 pawnId) {
    mStatus[355] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(355);
    mErrorCode[355] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_ABILITY_COST_REQ(pawnId) != 0) {
                    mStatus[355] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(355);
                    mComTimer[355] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES* cNetGameServer::getGetAcquirableSkillListPacket() {
    return mpConnection->mpGetAcquirableSkillListPacket;
}

nUserSession::CPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES* cNetGameServer::getGetAcquirableAbilityList() {
    return mpConnection->mpGetAcquirableAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES* cNetGameServer::getGetLearnedNormalSkillListPacket() {
    return mpConnection->mpGetLearnedNormalSkillListPacket;
}

nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES* cNetGameServer::getGetLearnedSkillListPacket() {
    return mpConnection->mpGetLearnedSkillListPacket;
}

nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES* cNetGameServer::getGetLearnedAbilityList() {
    return mpConnection->mpGetLearnedAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES* cNetGameServer::getGetPawnLearnedNormalSkillListPacket() {
    return mpConnection->mpGetPawnLearnedNormalSkillListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES* cNetGameServer::getGetPawnLearnedSkillListPacket() {
    return mpConnection->mpGetPawnLearnedSkillListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES* cNetGameServer::getGetPawnLearnedAbilityList() {
    return mpConnection->mpGetPawnLearnedAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES* cNetGameServer::getGetSetSkillListPacket() {
    return mpConnection->mpGetSetSkillListPacket;
}

nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES* cNetGameServer::getGetSetAbilityList() {
    return mpConnection->mpGetSetAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES* cNetGameServer::getGetPawnSetSkillListPacket() {
    return mpConnection->mpGetPawnSetSkillListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES* cNetGameServer::getGetPawnSetAbilityList() {
    return mpConnection->mpGetPawnSetAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES* cNetGameServer::getPresetAbilityListPacket() {
    return mpConnection->mpGetPresetAbilityListPacket;
}

nUserSession::CPacket_S2C_GET_ABILITY_COST_RES* cNetGameServer::getAbilityCostPacket() {
    return mpConnection->mpGetAbilityCostPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES* cNetGameServer::getPawnAbilityCostPacket() {
    return mpConnection->mpGetPawnAbilityCostPacket;
}

bool cNetGameServer::getShopGoodsList(u32 shopId) {
    mStatus[357] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(357);
    mErrorCode[357] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SHOP_GOODS_LIST_REQ(shopId) != 0) {
                    mStatus[357] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(357);
                    mComTimer[357] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::buyShopGoods(u32 goodsIndex, u32 dealNum, u8 storageType, u32 price) {
    DDON_STUB("cNetGameServer::buyShopGoods")
    return {};
}

__attribute__((weak)) bool cNetGameServer::sellItem(StorageItemUIDListVec& list) {
    DDON_STUB("cNetGameServer::sellItem")
    return {};
}

nUserSession::CPacket_S2C_GET_SHOP_GOODS_LIST_RES* cNetGameServer::getGetShopGoodsListPacket() {
    return mpConnection->mpGetShopGoodsListPacket;
}

bool cNetGameServer::getStayPrice(u32 inn_id) {
    mStatus[360] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(360);
    mErrorCode[360] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_STAY_PRICE_REQ(inn_id) != 0) {
                    mStatus[360] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(360);
                    mComTimer[360] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::stayInn(u32 inn_id, u32 maxHp, const PawnHpVec& pawnMaxHpList) {
    DDON_STUB("cNetGameServer::stayInn")
    return {};
}

bool cNetGameServer::getPenaltyHealStayPrice() {
    mStatus[362] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(362);
    mErrorCode[362] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ() != 0) {
                    mStatus[362] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(362);
                    mComTimer[362] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::stayPenaltyHealInn(u32 maxHp, const PawnHpVec& pawnMaxHpList) {
    DDON_STUB("cNetGameServer::stayPenaltyHealInn")
    return {};
}

nUserSession::CPacket_S2C_GET_STAY_PRICE_RES* cNetGameServer::getGetStayPricePacket() {
    return mpConnection->mpGetStayPricePacket;
}

nUserSession::CPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES* cNetGameServer::getGetPenaltyHealStayPricePacket() {
    return mpConnection->mpGetPenaltyHealStayPricePacket;
}

bool cNetGameServer::getAreaMasterInfo(u32 areaID) {
    mStatus[364] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(364);
    mErrorCode[364] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_MASTER_INFO_REQ(areaID) != 0) {
                    mStatus[364] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(364);
                    mComTimer[364] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::areaRankUp(u32 areaID) {
    mStatus[365] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(365);
    mErrorCode[365] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_AREA_RANK_UP_REQ(areaID) != 0) {
                    mStatus[365] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(365);
                    mComTimer[365] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getLeaderAreaReleaseList() {
    mStatus[368] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(368);
    mErrorCode[368] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ() != 0) {
                    mStatus[368] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(368);
                    mComTimer[368] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAreaSupplyInfoList(u32 areaID) {
    mStatus[369] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(369);
    mErrorCode[369] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_SUPPLY_INFO_REQ(areaID) != 0) {
                    mStatus[369] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(369);
                    mComTimer[369] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::receiveAreaSupply(u32 areaID, nItem::E_STORAGE_TYPE storageType, bool isCancel) {
    DDON_STUB("cNetGameServer::receiveAreaSupply")
    return {};
}

bool cNetGameServer::getAreaQuestInfoList(u32 areaID) {
    mStatus[371] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(371);
    mErrorCode[371] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_QUEST_HINT_LIST_REQ(areaID) != 0) {
                    mStatus[371] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(371);
                    mComTimer[371] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::buyAreaQuestInfo(u32 areaID, u32 questScheduleID) {
    mStatus[372] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(372);
    mErrorCode[372] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BUY_AREA_QUEST_HINT_REQ(areaID, questScheduleID) != 0) {
                    mBuyQuestScheduleId = questScheduleID;
                    mStatus[372] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(372);
                    mComTimer[372] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAreaPointList() {
    mStatus[373] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(373);
    mErrorCode[373] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_AREA_BASE_INFO_LIST_REQ() != 0) {
                    mStatus[373] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(373);
                    mComTimer[373] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSpotInfoList(u32 areaID) {
    mStatus[374] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(374);
    mErrorCode[374] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SPOT_INFO_LIST_REQ(areaID) != 0) {
                    mStatus[374] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(374);
                    mComTimer[374] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_AREA_MASTER_INFO_RES* cNetGameServer::getAreaMasterInfoPacket() {
    return mpConnection->mpGetAreaMasterInfoPacket;
}

nUserSession::CPacket_S2C_AREA_RANK_UP_RES* cNetGameServer::getAreaRankUpResPacket() {
    return mpConnection->mpAreaRankUpPacket;
}

nUserSession::CPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES* cNetGameServer::getLeaderAreaReleaseListPacket() {
    return mpConnection->mpGetLeaderAreaReleasePacket;
}

nUserSession::CPacket_S2C_GET_AREA_SUPPLY_INFO_RES* cNetGameServer::getAreaSupplyInfoListPacket() {
    return mpConnection->mpGetAreaSupplyInfoListPacket;
}

nUserSession::CPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES* cNetGameServer::getAreaQuestInfoListPacket() {
    return mpConnection->mpGetAreaQuestInfoListPacket;
}

nUserSession::CPacket_S2C_GET_SPOT_INFO_LIST_RES* cNetGameServer::getSpotInfoListPacket() {
    return mpConnection->mpGetSpotInfoListPacket;
}

bool cNetGameServer::getJobMasterOrderProgress(u8 JobID) {
    mStatus[375] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(375);
    mErrorCode[375] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ(JobID) != 0) {
                    mStatus[375] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(375);
                    mComTimer[375] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReportJobOrderProgress(u8 JobID) {
    mStatus[376] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(376);
    mErrorCode[376] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REPORT_JOB_ORDER_PROGRESS_REQ(JobID) != 0) {
                    mStatus[376] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(376);
                    mComTimer[376] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getActivateJobOrder(u8 in_JobID8, u8 in_RewardType8, u32 in_RewardNo32, u8 in_RewardLv8) {
    DDON_STUB("cNetGameServer::getActivateJobOrder")
    return {};
}

nUserSession::CPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES* cNetGameServer::getReportJobOrderProgressPacket() {
    return mpConnection->mpReportJobOrderProgressPacket;
}

__attribute__((weak)) void cNetGameServer::clearReportJobOrderProgressPacket() {
    DDON_STUB("cNetGameServer::clearReportJobOrderProgressPacket")
    /* stub */
}

bool cNetGameServer::devoteOrb(u32 elementID) {
    mStatus[380] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(380);
    mErrorCode[380] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RELEASE_ORB_ELEMENT_REQ(elementID) != 0) {
                    mStatus[380] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(380);
                    mComTimer[380] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReleaseOrbElement() {
    mStatus[381] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(381);
    mErrorCode[381] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ() != 0) {
                    mStatus[381] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(381);
                    mComTimer[381] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::devotePawnOrb(u32 pawnId, u32 elementID) {
    mStatus[382] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(382);
    mErrorCode[382] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ(pawnId, elementID) != 0) {
                    mStatus[382] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(382);
                    mComTimer[382] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReleasePawnOrbElement(u32 pawnId) {
    mStatus[383] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(383);
    mErrorCode[383] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ(pawnId) != 0) {
                    mStatus[383] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(383);
                    mComTimer[383] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getOrbGainExtendParam() {
    mStatus[384] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(384);
    mErrorCode[384] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ() != 0) {
                    mStatus[384] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(384);
                    mComTimer[384] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES* cNetGameServer::getGetReleaseOrbElementListPacket() {
    return mpConnection->mpGetReleaseOrbElementListPacket;
}

nUserSession::CPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES* cNetGameServer::getGetReleasePawnOrbElementListPacket() {
    return mpConnection->mpGetReleasePawnOrbElementListPacket;
}

bool cNetGameServer::getJobOrbTreeList() {
    mStatus[385] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(385);
    mErrorCode[385] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ() != 0) {
                    mStatus[385] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(385);
                    mComTimer[385] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getJobOrbTreeElementList(u8 job_id) {
    mStatus[386] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(386);
    mErrorCode[386] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ(job_id) != 0) {
                    mStatus[386] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(386);
                    mComTimer[386] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::releaseJobOrbTreeElement(u32 element_id) {
    mStatus[387] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(387);
    mErrorCode[387] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RELEASE_JOB_ORB_ELEMENT_REQ(element_id) != 0) {
                    mStatus[387] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(387);
                    mComTimer[387] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES* cNetGameServer::getGetAllJobOrbElementListPacket() {
    return mpConnection->mpGetAllJobOrbElementListPacket;
}

__attribute__((weak)) void cNetGameServer::clearGetAllJobOrbElementListPacket() {
    DDON_STUB("cNetGameServer::clearGetAllJobOrbElementListPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::createClan(CClanParam& clanParam) {
    DDON_STUB("cNetGameServer::createClan")
    return {};
}

__attribute__((weak)) bool cNetGameServer::updateClan(CClanParam& clanParam) {
    DDON_STUB("cNetGameServer::updateClan")
    return {};
}

bool cNetGameServer::getClanList() {
    mStatus[282] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(282);
    mErrorCode[282] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SEARCH_REQ(mClanFilterParam) != 0) {
                    mStatus[282] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(282);
                    mComTimer[282] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqJoinClan(u32 clanId) {
    mStatus[283] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(283);
    mErrorCode[283] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_REGISTER_JOIN_REQ(clanId) != 0) {
                    mStatus[283] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(283);
                    mComTimer[283] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanApplyList() {
    mStatus[284] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(284);
    mErrorCode[284] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ() != 0) {
                    mStatus[284] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(284);
                    mComTimer[284] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cancelJoinClan() {
    mStatus[285] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(285);
    mErrorCode[285] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_CANCEL_JOIN_REQ() != 0) {
                    mStatus[285] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(285);
                    mComTimer[285] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanJoinReqList() {
    mStatus[286] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(286);
    mErrorCode[286] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ() != 0) {
                    mStatus[286] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(286);
                    mComTimer[286] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::allowClan(u32 reqId) {
    mStatus[287] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(287);
    mErrorCode[287] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_APPROVE_JOIN_REQ(reqId, true) != 0) {
                    mClanApproveReqId = reqId;
                    mStatus[287] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(287);
                    mComTimer[287] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::denyClan(u32 reqId) {
    mStatus[287] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(287);
    mErrorCode[287] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_APPROVE_JOIN_REQ(reqId, false) != 0) {
                    mClanApproveReqId = reqId;
                    mStatus[287] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(287);
                    mComTimer[287] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMyClan() {
    mStatus[288] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(288);
    mErrorCode[288] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_GET_MY_INFO_REQ() != 0) {
                    mStatus[288] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(288);
                    mComTimer[288] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanBaseInfo() {
    mStatus[308] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(308);
    mErrorCode[308] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_BASE_GET_INFO_REQ() != 0) {
                    mStatus[308] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(308);
                    mComTimer[308] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanMemberList(u32 clanId) {
    if (clanId != 0) {
        if (clanId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getMyClanId()) {
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mClanMemberUpdate = false;
            mStatus[289] = sNetworkExt::NET_STAT_ERROR;
            static_cast<sNetworkExt*>(sNetwork::mpInstance)->reserveNetworkErrorDialog(289);
            mErrorCode[289] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
            if (mpConnection != nullptr) {
                if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                    if (mpConnection->isLoginSuccess()) {
                        if (mpConnection->Send_C2S_CLAN_GET_MY_MEMBER_LIST_REQ() != 0) {
                            mStatus[289] = sNetworkExt::NET_STAT_REQ;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(289);
                            mComTimer[289] = 0.0f;
                            return true;
                        }
                    }
                }
            }
        } else {
            mStatus[289] = sNetworkExt::NET_STAT_ERROR;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(289);
            mErrorCode[289] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
            if (mpConnection != nullptr) {
                if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                    if (mpConnection->isLoginSuccess()) {
                        if (mpConnection->Send_C2S_CLAN_GET_MEMBER_LIST_REQ(clanId) != 0) {
                            mStatus[289] = sNetworkExt::NET_STAT_REQ;
                            static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(289);
                            mComTimer[289] = 0.0f;
                            return true;
                        }
                    }
                }
            }
        }
    } else {
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mClanMemberUpdate = false;
        mStatus[289] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::mpInstance)->reserveNetworkErrorDialog(289);
        mErrorCode[289] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CLAN_GET_MY_MEMBER_LIST_REQ() != 0) {
                        mStatus[289] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(289);
                        mComTimer[289] = 0.0f;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::quitClan() {
    mStatus[290] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(290);
    mErrorCode[290] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_LEAVE_MEMBER_REQ() != 0) {
                    mStatus[290] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(290);
                    mComTimer[290] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::expelClanMember(u32 memberId) {
    mStatus[291] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(291);
    mErrorCode[291] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_EXPEL_MEMBER_REQ(memberId) != 0) {
                    mStatus[291] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(291);
                    mComTimer[291] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::changeClanMaster(u32 memberId) {
    mStatus[292] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(292);
    mErrorCode[292] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_NEGOTIATE_MASTER_REQ(memberId) != 0) {
                    mStatus[292] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(292);
                    mComTimer[292] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::setClanMemberRank(u32 memberId, s32 rank, u32 permission) {
    DDON_STUB("cNetGameServer::setClanMemberRank")
    return {};
}

bool cNetGameServer::getClanInfo(u32 clanId) {
    mStatus[294] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(294);
    mErrorCode[294] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_GET_INFO_REQ(clanId) != 0) {
                    mStatus[294] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(294);
                    mComTimer[294] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqClanScoutEntry(CClanScoutEntryParam& param) {
    mStatus[296] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(296);
    mErrorCode[296] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ(param) != 0) {
                    mStatus[296] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(296);
                    mComTimer[296] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqClanScoutEntryCancel() {
    mStatus[297] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(297);
    mErrorCode[297] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ() != 0) {
                    mStatus[297] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(297);
                    mComTimer[297] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::searchClanScoutEntry() {
    mStatus[298] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(298);
    mErrorCode[298] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ() != 0) {
                    mStatus[298] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(298);
                    mComTimer[298] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMyClanScoutEntry() {
    mStatus[299] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(299);
    mErrorCode[299] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ() != 0) {
                    mStatus[299] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(299);
                    mComTimer[299] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::inviteClan(u32 entryId) {
    mStatus[300] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(300);
    mErrorCode[300] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ(entryId) != 0) {
                    mStatus[300] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(300);
                    mComTimer[300] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanInvitedList() {
    mStatus[303] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(303);
    mErrorCode[303] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ() != 0) {
                    mStatus[303] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(303);
                    mComTimer[303] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::allowInvitedClan(u32 inviteId) {
    mStatus[304] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(304);
    mErrorCode[304] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ(inviteId, true) != 0) {
                    mStatus[304] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(304);
                    mComTimer[304] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::denyInvitedClan(u32 inviteId) {
    mStatus[304] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(304);
    mErrorCode[304] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ(inviteId, false) != 0) {
                    mStatus[304] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(304);
                    mComTimer[304] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanInviteList() {
    mStatus[301] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(301);
    mErrorCode[301] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ() != 0) {
                    mStatus[301] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(301);
                    mComTimer[301] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cancelInviteClan(u32 inviteId) {
    mStatus[302] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(302);
    mErrorCode[302] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ(inviteId) != 0) {
                    mStatus[302] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(302);
                    mComTimer[302] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::inviteClanDirect(u32 characterId) {
    mStatus[306] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(306);
    mErrorCode[306] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_INVITE_REQ(characterId) != 0) {
                    mStatus[306] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(306);
                    mComTimer[306] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::allowInviteClanDirect(u32 clanId) {
    mStatus[307] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(307);
    mErrorCode[307] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_INVITE_ACCEPT_REQ(clanId) != 0) {
                    mStatus[307] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(307);
                    mComTimer[307] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanHistory() {
    mStatus[309] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(309);
    mErrorCode[309] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_GET_HISTORY_REQ() != 0) {
                    mStatus[309] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(309);
                    mComTimer[309] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_CLAN_GET_MEMBER_LIST_RES* cNetGameServer::getClanMemberListPacket() {
    return mpConnection->mpClanMemberListPacket;
}

nUserSession::CPacket_S2C_CLAN_SEARCH_RES* cNetGameServer::getClanSearchListPacket() {
    return mpConnection->mpClanSearchListPacket;
}

nUserSession::CPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES* cNetGameServer::getClanJoinRequestedListPacket() {
    return mpConnection->mpClanJoinRequestedListPacket;
}

nUserSession::CPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES* cNetGameServer::getClanApplyListPacket() {
    return mpConnection->mpClanApplyListPacket;
}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES* cNetGameServer::getClanScoutEntryListPacket() {
    return mpConnection->mpClanScoutEntryListPacket;
}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES* cNetGameServer::getClanInviteListPacket() {
    return mpConnection->mpClanInviteListPacket;
}

nUserSession::CPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES* cNetGameServer::getClanInvitedListPacket() {
    return mpConnection->mpClanInvitedListPacket;
}

nUserSession::CPacket_S2C_CLAN_BASE_GET_INFO_RES* cNetGameServer::getClanBaseGetInfoResPacket() {
    return mpConnection->mpClanBaseGetInfoResPacket;
}

nUserSession::CPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES* cNetGameServer::getClanConciergeGetListPacket() {
    return mpConnection->mpClanConciergeGetListPacket;
}

nUserSession::CPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES* cNetGameServer::getClanShopGetFunctionItemListPacket() {
    return mpConnection->mpClanShopGetFunctionItemListPacket;
}

nUserSession::CPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES* cNetGameServer::getClanShopGetBuffItemListPacket() {
    return mpConnection->mpClanShopGetBuffItemListPacket;
}

nUserSession::CPacket_S2C_CLAN_GET_HISTORY_RES* cNetGameServer::getClanGetHistoryPacket() {
    return mpConnection->mpClanGetHistoryPacket;
}

__attribute__((weak)) void cNetGameServer::clearClanMemberListPacket() {
    DDON_STUB("cNetGameServer::clearClanMemberListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanSearchListPacket() {
    DDON_STUB("cNetGameServer::clearClanSearchListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanJoinRequestedListPacket() {
    DDON_STUB("cNetGameServer::clearClanJoinRequestedListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanScoutEntryListPacket() {
    DDON_STUB("cNetGameServer::clearClanScoutEntryListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanInviteListPacket() {
    DDON_STUB("cNetGameServer::clearClanInviteListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanInvitedListPacket() {
    DDON_STUB("cNetGameServer::clearClanInvitedListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanBaseGetInfoResPacket() {
    DDON_STUB("cNetGameServer::clearClanBaseGetInfoResPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanConciergeGetListPacket() {
    DDON_STUB("cNetGameServer::clearClanConciergeGetListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanShopGetFunctionItemListPacket() {
    DDON_STUB("cNetGameServer::clearClanShopGetFunctionItemListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanShopGetBuffItemListPacket() {
    DDON_STUB("cNetGameServer::clearClanShopGetBuffItemListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanGetHistoryPacket() {
    DDON_STUB("cNetGameServer::clearClanGetHistoryPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setMyClanParam(const CClanParam& src) {
    DDON_STUB("cNetGameServer::setMyClanParam")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyClanParam(const CClanParam& src, CClanParam& dst) {
    DDON_STUB("cNetGameServer::copyClanParam")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearMyClanParam() {
    DDON_STUB("cNetGameServer::clearMyClanParam")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearClanParam(CClanParam& param) {
    DDON_STUB("cNetGameServer::clearClanParam")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setMyClanMemberList(const ClanMemberInfoVec& src) {
    DDON_STUB("cNetGameServer::setMyClanMemberList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::addClanMemberInfo(const CClanMemberInfo& src, ClanMemberInfoVec& dst) {
    DDON_STUB("cNetGameServer::addClanMemberInfo")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::removeClanMemberInfo(u32 characterId, ClanMemberInfoVec& dst) {
    DDON_STUB("cNetGameServer::removeClanMemberInfo")
    /* stub */
}

bool cNetGameServer::updateClanSetting(bool isNtc) {
    mStatus[305] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(305);
    mErrorCode[305] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SETTING_UPDATE_REQ(isNtc) != 0) {
                    mStatus[305] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(305);
                    mComTimer[305] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::addClanDirectInvitedInfo(const CClanScoutEntryInviteInfo& src) {
    DDON_STUB("cNetGameServer::addClanDirectInvitedInfo")
    return {};
}

__attribute__((weak)) void cNetGameServer::removeClanDirectInvitedInfo(u32 clanId) {
    DDON_STUB("cNetGameServer::removeClanDirectInvitedInfo")
    /* stub */
}

void cNetGameServer::clearClanDirectInvitedInfo() {
    if (mClanDirectInvitedList.mLength != 0) {
        u32 v0_0 = mClanDirectInvitedList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mClanDirectInvitedList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mClanDirectInvitedList.mpArray[i0_3];
                v1_0 = mClanDirectInvitedList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    mClanDirectInvitedList.mLength = 0;
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuClanDirectInvitedList), false)) {
        if (sMenu::getInstance()->mMenuClanDirectInvitedList.mpList != nullptr) {
            sMenu::getInstance()->mMenuClanDirectInvitedList.mpList->mReqRemake = true;
        }
    }
}

void cNetGameServer::setMyMoneyClanPoint(u32 moneyPoint) {
    mMyClanParam.m_ClanServerParam.m_unMoneyClanPoint = moneyPoint;
}

__attribute__((weak)) MT_CTSTR cNetGameServer::getClanShopLineupName(u32 lineup_id) {
    DDON_STUB("cNetGameServer::getClanShopLineupName")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setOnlineStatus(nCharacter::E_ONLINE_STATUS status, bool isSaveSetting) {
    DDON_STUB("cNetGameServer::setOnlineStatus")
    return {};
}

bool cNetGameServer::eventStartNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_EVENT_START_NTC() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::eventEndNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_EVENT_END_NTC() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::getFriendList() {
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
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendUpdate = false;
    mStatus[311] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(311);
    mErrorCode[311] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_FRIEND_LIST_REQ() != 0) {
                    mStatus[311] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(311);
                    mComTimer[311] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::applyFriend(u32 charId) {
    mStatus[312] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(312);
    mErrorCode[312] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_APPLY_FRIEND_REQ(charId) != 0) {
                    mStatus[312] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(312);
                    mComTimer[312] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cancelFriend(u32 charId) {
    mStatus[313] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(313);
    mErrorCode[313] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mCancelFriendCharacterId = charId;
                if (mpConnection->Send_C2S_CANCEL_FRIEND_APPLICATION_REQ(charId) != 0) {
                    mStatus[313] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(313);
                    mComTimer[313] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::approveFriend(u32 charId, bool isApprove) {
    mStatus[314] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(314);
    mErrorCode[314] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mIsFriendApprove = isApprove;
                if (mpConnection->Send_C2S_APPROVE_FRIEND_REQ(charId, static_cast<u8>(isApprove)) != 0) {
                    mStatus[314] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(314);
                    mComTimer[314] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::removeFriend(u32 friendNo) {
    mStatus[315] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(315);
    mErrorCode[315] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                mRemoveFriendNo = friendNo;
                if (mpConnection->Send_C2S_REMOVE_FRIEND_REQ(friendNo) != 0) {
                    mStatus[315] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(315);
                    mComTimer[315] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setFavoriteFriend(u32 friendNo, bool isFavorite) {
    mStatus[316] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(316);
    mErrorCode[316] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REGISTER_FAVORITE_FRIEND_REQ(friendNo, isFavorite) != 0) {
                    mStatus[316] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(316);
                    mComTimer[316] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::setFriendList(const FriendInfoVec& list) {
    DDON_STUB("cNetGameServer::setFriendList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setApplyingFriendList(const CommunityCharacterBaseInfoVec& list) {
    DDON_STUB("cNetGameServer::setApplyingFriendList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::setApprovingFriendList(const CommunityCharacterBaseInfoVec& list) {
    DDON_STUB("cNetGameServer::setApprovingFriendList")
    /* stub */
}

CFriendInfo* cNetGameServer::getFriendInfo(u32 friendNo) {
    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mLength;
    MtObject* v2_0;
    if (v0_0 == 0) {
        v2_0 = nullptr;
    } else {
        MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.getBuffer();
        for (unsigned int i0_1 = 0;;) {
            if (v0_2[static_cast<int>(i0_1)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_1)]) + 116)) == friendNo) {
                    v2_0 = v0_2[static_cast<int>(i0_1)];
                    break;
                }
            }
            if ((i0_1 + 1u) < v0_0) {
                i0_1 += 1u;
            } else {
                v2_0 = nullptr;
                break;
            }
        }
    }
    return static_cast<CFriendInfo*>(v2_0);
}

CFriendInfo* cNetGameServer::getFriendInfoCharId(u32 characterId) {
    u32 v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.mLength;
    MtObject* v2_0;
    if (v0_0 == 0) {
        v2_0 = nullptr;
    } else {
        MtObject* * v0_2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mFriendList.getBuffer();
        for (unsigned int i0_1 = 0;;) {
            if (v0_2[static_cast<int>(i0_1)] != nullptr) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[static_cast<int>(i0_1)]) + 24)) == characterId) {
                    v2_0 = v0_2[static_cast<int>(i0_1)];
                    break;
                }
            }
            if ((i0_1 + 1u) < v0_0) {
                i0_1 += 1u;
            } else {
                v2_0 = nullptr;
                break;
            }
        }
    }
    return static_cast<CFriendInfo*>(v2_0);
}

bool cNetGameServer::createEntryBoardItem(u64 BoardID, MtString& Password, const CEntryItemParam& Param) {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->mEntryBoardId = BoardID;
    snprintf(&mEntryPassword[0], 13ul, "%s", Password.ptr());
    mStatus[394] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(394);
    mErrorCode[394] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_CREATE_REQ(BoardID, Password.ptr(), Param) != 0) {
                    mStatus[394] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::mpInstance)->cancelReserveNetworkErrorDialog(394);
                    mComTimer[394] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::recreateEntryBoardItem() {
    DDON_STUB("cNetGameServer::recreateEntryBoardItem")
    return {};
}

bool cNetGameServer::getEntryBoardItemList(u64 BoardID, u32 Offset, u32 Num) {
    mStatus[396] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(396);
    mErrorCode[396] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_LIST_REQ(BoardID, Offset, Num, mEntryBoardFilterParam) != 0) {
                    mStatus[396] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(396);
                    mComTimer[396] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::joinEntryBoardItem(u64 BoardID, u32 EntryID, MT_CTSTR pPassword) {
    DDON_STUB("cNetGameServer::joinEntryBoardItem")
    return {};
}

bool cNetGameServer::leaveEntryBoardItem() {
    mStatus[398] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(398);
    mErrorCode[398] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ() != 0) {
                    mStatus[398] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(398);
                    mComTimer[398] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::readyEntryBoardItem() {
    mStatus[400] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(400);
    mErrorCode[400] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_READY_REQ() != 0) {
                    mStatus[400] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(400);
                    mComTimer[400] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::startEntryBoardItem() {
    mStatus[401] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(401);
    mErrorCode[401] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ() != 0) {
                    mStatus[401] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(401);
                    mComTimer[401] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::extendEntryBoardItem() {
    mStatus[402] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(402);
    mErrorCode[402] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ() != 0) {
                    mStatus[402] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(402);
                    mComTimer[402] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getEntryBoardItemInfo(u64 BoardID, u32 EntryID, bool serverIn) {
    DDON_STUB("cNetGameServer::getEntryBoardItemInfo")
    return {};
}

__attribute__((weak)) bool cNetGameServer::releaseEntryBoardItemPassword() {
    DDON_STUB("cNetGameServer::releaseEntryBoardItemPassword")
    return {};
}

__attribute__((weak)) bool cNetGameServer::changeEntryBoardItemComment(MtString& Comment) {
    DDON_STUB("cNetGameServer::changeEntryBoardItemComment")
    return {};
}

__attribute__((weak)) bool cNetGameServer::inviteEntryBoardItem(const MtTypedArray<CDataCommonU32>& characterIdList) {
    DDON_STUB("cNetGameServer::inviteEntryBoardItem")
    return {};
}

__attribute__((weak)) void cNetGameServer::copyEntryMemberList(EntryMemberDataVec& dstList, const EntryMemberDataVec& srcList) {
    DDON_STUB("cNetGameServer::copyEntryMemberList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyEntryRecruitList(EntryRecruitDataVec& dstList, const EntryRecruitDataVec& srcList) {
    DDON_STUB("cNetGameServer::copyEntryRecruitList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyEntryRecruitJob(EntryRecruitJobVec& dstList, const EntryRecruitJobVec& srcList) {
    DDON_STUB("cNetGameServer::copyEntryRecruitJob")
    /* stub */
}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES* cNetGameServer::getEntryBoardItemListPacket() {
    return mpConnection->mpEntryBoardItemListPacket;
}

nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES* cNetGameServer::getEntryBoardItemInfoPacket() {
    return mpConnection->mpEntryBoardItemInfoPacket;
}

__attribute__((weak)) void cNetGameServer::clearEntryBoardItemListPacket() {
    DDON_STUB("cNetGameServer::clearEntryBoardItemListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearEntryBoardItemInfoPacket() {
    DDON_STUB("cNetGameServer::clearEntryBoardItemInfoPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::reqGetSetContext(u32 id, u32 uniqueId, s32 stageNo, s32 encountArea, bool isLocal) {
    DDON_STUB("cNetGameServer::reqGetSetContext")
    return {};
}

__attribute__((weak)) bool cNetGameServer::reqSetContext(cContextInstance* pInst) {
    DDON_STUB("cNetGameServer::reqSetContext")
    return {};
}

__attribute__((weak)) void cNetGameServer::createSetContextPacket(CContextSetInfo& packet, cContextInstance* pInst, bool& isAdditional) {
    DDON_STUB("cNetGameServer::createSetContextPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copySetCreateContext(const CContextSetBase& base, const CContextSetAdditional* pAddi) {
    DDON_STUB("cNetGameServer::copySetCreateContext")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::reqMasterThrow(u32 uniqueId, s32 masterIndex) {
    DDON_STUB("cNetGameServer::reqMasterThrow")
    return {};
}

bool cNetGameServer::reqGetJobchangeList() {
    mStatus[391] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(391);
    mErrorCode[391] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_JOB_CHANGE_LIST_REQ() != 0) {
                    mStatus[391] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(391);
                    mComTimer[391] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqChangeJob(u8 job) {
    mChangeJob = static_cast<u32>(job);
    mStatus[392] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(392);
    mErrorCode[392] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_JOB_REQ(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 35408)) != 0) {
                    mStatus[392] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(392);
                    mComTimer[392] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqChangePawnJob(u32 pawnID, u8 job) {
    mChangeJobPawnId = pawnID;
    mChangeJob = static_cast<u32>(job);
    mStatus[393] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(393);
    mErrorCode[393] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHANGE_PAWN_JOB_REQ(mChangeJobPawnId, *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 35408)) != 0) {
                    mStatus[393] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(393);
                    mComTimer[393] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES* cNetGameServer::getGetJobChangeListPacket() {
    return mpConnection->mpGetJobChangeListPacket;
}

bool cNetGameServer::sendBadStatusNotice(u32 condition) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if ((condition - 4097u) > 30u) {
                    return false;
                } else {
                    return mpConnection->Send_C2S_CHARACTER_START_BAD_STATUS_NOTICE(condition - 4097u) != 0;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::getMailListHead() {
    mIsReceiveMail = false;
    mStatus[413] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(413);
    mErrorCode[413] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MAIL_GET_LIST_HEAD_REQ() != 0) {
                    mStatus[413] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(413);
                    mComTimer[413] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMailListData(u32 offset, u32 num) {
    mStatus[414] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(414);
    mErrorCode[414] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MAIL_GET_LIST_DATA_REQ(offset, num) != 0) {
                    mStatus[414] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(414);
                    mComTimer[414] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMailListFoot() {
    mStatus[415] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(415);
    mErrorCode[415] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MAIL_GET_LIST_FOOT_REQ() != 0) {
                    mStatus[415] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(415);
                    mComTimer[415] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getMailData(u64 mailId) {
    mStatus[416] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(416);
    mErrorCode[416] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MAIL_GET_TEXT_REQ(mailId) != 0) {
                    mStatus[416] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(416);
                    mComTimer[416] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::deleteMail(u64 mailId) {
    mStatus[417] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(417);
    mErrorCode[417] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MAIL_DELETE_REQ(mailId) != 0) {
                    mStatus[417] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(417);
                    mComTimer[417] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::sendMail(const CommonU32Vec& ToList, MT_CTSTR pMessage) {
    DDON_STUB("cNetGameServer::sendMail")
    return {};
}

bool cNetGameServer::getSysMailListHead() {
    mIsReceiveMail = false;
    mStatus[419] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(419);
    mErrorCode[419] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ() != 0) {
                    mStatus[419] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(419);
                    mComTimer[419] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSysMailListData(u32 offset, u32 num) {
    mStatus[420] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(420);
    mErrorCode[420] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ(offset, num) != 0) {
                    mStatus[420] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(420);
                    mComTimer[420] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSysMailListFoot() {
    mStatus[421] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(421);
    mErrorCode[421] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ() != 0) {
                    mStatus[421] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(421);
                    mComTimer[421] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSysMailData(u64 mailId) {
    mStatus[422] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(422);
    mErrorCode[422] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_GET_TEXT_REQ(mailId) != 0) {
                    mStatus[422] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(422);
                    mComTimer[422] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSysMailItemAll(u64 mailId) {
    mStatus[424] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(424);
    mErrorCode[424] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ(mailId) != 0) {
                    mStatus[424] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(424);
                    mComTimer[424] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::deleteSysMail(u64 mailId) {
    mStatus[425] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(425);
    mErrorCode[425] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SYSTEM_MAIL_DELETE_REQ(mailId) != 0) {
                    mStatus[425] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(425);
                    mComTimer[425] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::copyMailList(MailInfoVec& dstList, const MailInfoVec& srcList) {
    DDON_STUB("cNetGameServer::copyMailList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::copyMailInfo(CMailInfo& dstInfo, const CMailInfo& srcInfo) {
    DDON_STUB("cNetGameServer::copyMailInfo")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::addMailInfo(MailInfoVec& dstList, const CMailInfo& srcInfo) {
    DDON_STUB("cNetGameServer::addMailInfo")
    /* stub */
}

__attribute__((weak)) CMailInfo* cNetGameServer::getMailInfo(u64 mailId, s32* pMailType) {
    DDON_STUB("cNetGameServer::getMailInfo")
    return nullptr;
}

__attribute__((weak)) void cNetGameServer::eraseMailInfo(u64 mailId) {
    DDON_STUB("cNetGameServer::eraseMailInfo")
    /* stub */
}

__attribute__((weak)) u32 cNetGameServer::getUnreadMailNum() {
    DDON_STUB("cNetGameServer::getUnreadMailNum")
    return {};
}

bool cNetGameServer::isUnreadMail(CMailInfo* pInfo) {
    if (pInfo != nullptr) {
        if (pInfo->m_ucState != 2) {
            return static_cast<bool>((static_cast<unsigned long>(pInfo->m_ucItemState) & static_cast<unsigned long>((pInfo->m_ucItemState & 254) != 0)) & 1ul);
        } else {
            return true;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::isUnOpenedMail(CMailInfo* pInfo) {
    return (pInfo != nullptr) && (pInfo->m_ucState == 2);
}

__attribute__((weak)) u32 cNetGameServer::getUnGetItemMailNum() {
    DDON_STUB("cNetGameServer::getUnGetItemMailNum")
    return {};
}

bool cNetGameServer::isUnGetItemMail(CMailInfo* pInfo) {
    return (pInfo != nullptr) && (((pInfo->m_ucItemState & 1) != 0) && ((pInfo->m_ucItemState & 254) != 0));
}

bool cNetGameServer::withOptionCourseMail(CMailInfo* pInfo) {
    return (pInfo != nullptr) && ((pInfo->m_ucItemState & 8) != 0);
}

bool cNetGameServer::isExistNewMail() {
    if (mAddMailList.mLength == 0) {
        if (mAddSysMailList.mLength == 0) {
            return mEnableUpdateSysMail;
        }
    }
    return true;
}

bool cNetGameServer::isExistNewUserMail() {
    return mAddMailList.mLength != 0;
}

bool cNetGameServer::isExistNewSysMail() {
    if (mAddSysMailList.mLength == 0) {
        return mEnableUpdateSysMail;
    } else {
        return true;
    }
}

__attribute__((weak)) void cNetGameServer::clearMailDetail() {
    DDON_STUB("cNetGameServer::clearMailDetail")
    /* stub */
}

nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES* cNetGameServer::getUserMailPacket() {
    return mpConnection->mpMailGetTextPacket;
}

nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES* cNetGameServer::getSystemMailPacket() {
    return mpConnection->mpSysMailGetTextPacket;
}

void cNetGameServer::clearGetAttachmentList() {
    mGetAttachmentList.m_ItemList.mAutoDelete = true;
    mGetAttachmentList.m_GPList.mAutoDelete = true;
    mGetAttachmentList.m_OptionCourseList.mAutoDelete = true;
    mGetAttachmentList.m_LegendPawnList.mAutoDelete = true;
    if (mGetAttachmentList.m_ItemList.mLength != 0) {
        u32 v0_0 = mGetAttachmentList.m_ItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGetAttachmentList.m_ItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGetAttachmentList.m_ItemList.mpArray[i0_3];
                v1_0 = mGetAttachmentList.m_ItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAttachmentList.m_ItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAttachmentList.m_ItemList.mpArray));
    }
    mGetAttachmentList.m_ItemList.mpArray = nullptr;
    mGetAttachmentList.m_ItemList.mBufsiz = 0;
    mGetAttachmentList.m_ItemList.mLength = 0;
    if (mGetAttachmentList.m_GPList.mLength != 0) {
        u32 v3_0 = mGetAttachmentList.m_GPList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mGetAttachmentList.m_GPList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mGetAttachmentList.m_GPList.mpArray[i3_3];
                v4_0 = mGetAttachmentList.m_GPList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAttachmentList.m_GPList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAttachmentList.m_GPList.mpArray));
    }
    mGetAttachmentList.m_GPList.mpArray = nullptr;
    mGetAttachmentList.m_GPList.mBufsiz = 0;
    mGetAttachmentList.m_GPList.mLength = 0;
    if (mGetAttachmentList.m_OptionCourseList.mLength != 0) {
        u32 v6_0 = mGetAttachmentList.m_OptionCourseList.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mGetAttachmentList.m_OptionCourseList.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mGetAttachmentList.m_OptionCourseList.mpArray[i6_3];
                v7_0 = mGetAttachmentList.m_OptionCourseList.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAttachmentList.m_OptionCourseList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAttachmentList.m_OptionCourseList.mpArray));
    }
    mGetAttachmentList.m_OptionCourseList.mpArray = nullptr;
    mGetAttachmentList.m_OptionCourseList.mBufsiz = 0;
    mGetAttachmentList.m_OptionCourseList.mLength = 0;
    if (mGetAttachmentList.m_LegendPawnList.mLength != 0) {
        u32 v9_0 = mGetAttachmentList.m_LegendPawnList.mLength;
        unsigned int i9_3 = 0;
        u32 v10_0;
        for (;;) {
            if (mGetAttachmentList.m_LegendPawnList.mpArray[i9_3] == nullptr) {
                v10_0 = v9_0;
            } else {
                delete mGetAttachmentList.m_LegendPawnList.mpArray[i9_3];
                v10_0 = mGetAttachmentList.m_LegendPawnList.mLength;
            }
            if ((i9_3 + 1u) < v10_0) {
                v9_0 = v10_0;
                i9_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGetAttachmentList.m_LegendPawnList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGetAttachmentList.m_LegendPawnList.mpArray));
    }
    mGetAttachmentList.m_LegendPawnList.mpArray = nullptr;
    mGetAttachmentList.m_LegendPawnList.mBufsiz = 0;
    mGetAttachmentList.m_LegendPawnList.mLength = 0;
    mUnGetAttachmentList.m_ItemList.mAutoDelete = true;
    mUnGetAttachmentList.m_GPList.mAutoDelete = true;
    mUnGetAttachmentList.m_OptionCourseList.mAutoDelete = true;
    mUnGetAttachmentList.m_LegendPawnList.mAutoDelete = true;
    if (mUnGetAttachmentList.m_ItemList.mLength != 0) {
        u32 v12_0 = mUnGetAttachmentList.m_ItemList.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mUnGetAttachmentList.m_ItemList.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mUnGetAttachmentList.m_ItemList.mpArray[i12_3];
                v13_0 = mUnGetAttachmentList.m_ItemList.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mUnGetAttachmentList.m_ItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnGetAttachmentList.m_ItemList.mpArray));
    }
    mUnGetAttachmentList.m_ItemList.mpArray = nullptr;
    mUnGetAttachmentList.m_ItemList.mBufsiz = 0;
    mUnGetAttachmentList.m_ItemList.mLength = 0;
    if (mUnGetAttachmentList.m_GPList.mLength != 0) {
        u32 v15_0 = mUnGetAttachmentList.m_GPList.mLength;
        unsigned int i15_3 = 0;
        u32 v16_0;
        for (;;) {
            if (mUnGetAttachmentList.m_GPList.mpArray[i15_3] == nullptr) {
                v16_0 = v15_0;
            } else {
                delete mUnGetAttachmentList.m_GPList.mpArray[i15_3];
                v16_0 = mUnGetAttachmentList.m_GPList.mLength;
            }
            if ((i15_3 + 1u) < v16_0) {
                v15_0 = v16_0;
                i15_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mUnGetAttachmentList.m_GPList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnGetAttachmentList.m_GPList.mpArray));
    }
    mUnGetAttachmentList.m_GPList.mpArray = nullptr;
    mUnGetAttachmentList.m_GPList.mBufsiz = 0;
    mUnGetAttachmentList.m_GPList.mLength = 0;
    if (mUnGetAttachmentList.m_OptionCourseList.mLength != 0) {
        u32 v18_0 = mUnGetAttachmentList.m_OptionCourseList.mLength;
        unsigned int i18_3 = 0;
        u32 v19_0;
        for (;;) {
            if (mUnGetAttachmentList.m_OptionCourseList.mpArray[i18_3] == nullptr) {
                v19_0 = v18_0;
            } else {
                delete mUnGetAttachmentList.m_OptionCourseList.mpArray[i18_3];
                v19_0 = mUnGetAttachmentList.m_OptionCourseList.mLength;
            }
            if ((i18_3 + 1u) < v19_0) {
                v18_0 = v19_0;
                i18_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mUnGetAttachmentList.m_OptionCourseList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnGetAttachmentList.m_OptionCourseList.mpArray));
    }
    mUnGetAttachmentList.m_OptionCourseList.mpArray = nullptr;
    mUnGetAttachmentList.m_OptionCourseList.mBufsiz = 0;
    mUnGetAttachmentList.m_OptionCourseList.mLength = 0;
    if (mUnGetAttachmentList.m_LegendPawnList.mLength != 0) {
        u32 v21_0 = mUnGetAttachmentList.m_LegendPawnList.mLength;
        unsigned int i21_3 = 0;
        u32 v22_0;
        for (;;) {
            if (mUnGetAttachmentList.m_LegendPawnList.mpArray[i21_3] == nullptr) {
                v22_0 = v21_0;
            } else {
                delete mUnGetAttachmentList.m_LegendPawnList.mpArray[i21_3];
                v22_0 = mUnGetAttachmentList.m_LegendPawnList.mLength;
            }
            if ((i21_3 + 1u) < v22_0) {
                v21_0 = v22_0;
                i21_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mUnGetAttachmentList.m_LegendPawnList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnGetAttachmentList.m_LegendPawnList.mpArray));
    }
    mUnGetAttachmentList.m_LegendPawnList.mpArray = nullptr;
    mUnGetAttachmentList.m_LegendPawnList.mBufsiz = 0;
    mUnGetAttachmentList.m_LegendPawnList.mLength = 0;
}

__attribute__((weak)) bool cNetGameServer::isEnableMailUpdate() {
    DDON_STUB("cNetGameServer::isEnableMailUpdate")
    return {};
}

bool cNetGameServer::getRankingBoardList() {
    mStatus[426] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(426);
    mErrorCode[426] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RANKING_BOARD_LIST_REQ() != 0) {
                    mStatus[426] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(426);
                    mComTimer[426] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getRankingDataRank(const u32 id, const u32 rank, const u8 num) {
    DDON_STUB("cNetGameServer::getRankingDataRank")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getRankingDataRankByQuestScheduleId(const u32 id, const u32 rank, const u8 num) {
    DDON_STUB("cNetGameServer::getRankingDataRankByQuestScheduleId")
    return {};
}

__attribute__((weak)) bool cNetGameServer::getRankingDataCharacterId(const u32 id, const CommonU32Vec& charIdVec) {
    DDON_STUB("cNetGameServer::getRankingDataCharacterId")
    return {};
}

nUserSession::CPacket_S2C_RANKING_BOARD_LIST_RES* cNetGameServer::getRankingBoardListPacket() {
    return mpConnection->mpRankingBoardListPacket;
}

nUserSession::CPacket_S2C_RANKING_DATA_RANK_RES* cNetGameServer::getRankingDataRankPacket() {
    return mpConnection->mpRankingDataRankPacket;
}

nUserSession::CPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES* cNetGameServer::getRankingDataRankByQuestScheduleIdPacket() {
    return mpConnection->mpRankingDataRankByQuestScheduleIdPacket;
}

nUserSession::CPacket_S2C_RANKING_DATA_CHARACTER_ID_RES* cNetGameServer::getRankingDataCharacterIdPacket() {
    return mpConnection->mpRankingDataCharacterIdPacket;
}

__attribute__((weak)) void cNetGameServer::clearRankingBoardListPacket() {
    DDON_STUB("cNetGameServer::clearRankingBoardListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearRankingDataRankPacket() {
    DDON_STUB("cNetGameServer::clearRankingDataRankPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearRankingDataCharacterIdPacket() {
    DDON_STUB("cNetGameServer::clearRankingDataCharacterIdPacket")
    /* stub */
}

bool cNetGameServer::getBazaarCharacterInfo() {
    mStatus[430] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(430);
    mErrorCode[430] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_GET_CHARACTER_LIST_REQ() != 0) {
                    mStatus[430] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(430);
                    mComTimer[430] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::getBazaarItemList(CommonU32Vec& itemList) {
    DDON_STUB("cNetGameServer::getBazaarItemList")
    return {};
}

bool cNetGameServer::getBazaarItemInfo(u32 itemId) {
    mStatus[432] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(432);
    mErrorCode[432] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_GET_ITEM_INFO_REQ(itemId) != 0) {
                    mStatus[432] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(432);
                    mComTimer[432] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getBazaarItemHistory(u32 itemId) {
    mStatus[433] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(433);
    mErrorCode[433] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ(itemId) != 0) {
                    mStatus[433] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(433);
                    mComTimer[433] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::startBazaarExhibit(u8 storageType, ItemUIDListVec& itemList, u32 price) {
    DDON_STUB("cNetGameServer::startBazaarExhibit")
    return {};
}

bool cNetGameServer::restartBazaarExhibit(u64 bazaarId, u32 price) {
    mStatus[435] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(435);
    mErrorCode[435] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_RE_EXHIBIT_REQ(bazaarId, price) != 0) {
                    mStatus[435] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(435);
                    mComTimer[435] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::cancelBazaarExhibit(u64 bazaarId) {
    mStatus[436] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(436);
    mErrorCode[436] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_CANCEL_REQ(bazaarId) != 0) {
                    mStatus[436] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(436);
                    mComTimer[436] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::purchaseBazaarItem(u64 bazaarId, u32 itemId, u32 sequenceId, ItemStorageIndicateNumVec& itemList) {
    DDON_STUB("cNetGameServer::purchaseBazaarItem")
    return {};
}

bool cNetGameServer::getBazaarProceeds() {
    mStatus[438] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(438);
    mErrorCode[438] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ() != 0) {
                    mStatus[438] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(438);
                    mComTimer[438] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getBazaarItemPrimLimit(u32 itemId) {
    mStatus[439] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(439);
    mErrorCode[439] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ(itemId) != 0) {
                    mStatus[439] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(439);
                    mComTimer[439] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getBazaarExhibitPossibleNum() {
    mStatus[440] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(440);
    mErrorCode[440] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ() != 0) {
                    mStatus[440] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(440);
                    mComTimer[440] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getGroupChatMemberList() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mGroupChatUpdate = false;
    mStatus[441] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(441);
    mErrorCode[441] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ(0ul) != 0) {
                    mStatus[441] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(441);
                    mComTimer[441] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::inviteGroupChat(u32 characterId) {
    mStatus[442] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(442);
    mErrorCode[442] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ(0ul, characterId) != 0) {
                    mStatus[442] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(442);
                    mComTimer[442] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::leaveGroupChat() {
    mStatus[444] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(444);
    mErrorCode[444] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ(0ul) != 0) {
                    mStatus[444] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(444);
                    mComTimer[444] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::kickGroupChat(u32 characterId) {
    mStatus[443] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(443);
    mErrorCode[443] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GROUP_CHAT_KICK_CHARACTER_REQ(0ul, characterId) != 0) {
                    mStatus[443] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(443);
                    mComTimer[443] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::copyGroupChatMemberList(CharacterListElementVec& dstList, const CharacterListElementVec& srcList) {
    DDON_STUB("cNetGameServer::copyGroupChatMemberList")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::addGroupChatMember(CharacterListElementVec& dstList, const CCharacterListElement& srcInfo) {
    DDON_STUB("cNetGameServer::addGroupChatMember")
    /* stub */
}

bool cNetGameServer::getRecentList() {
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mRecentListStatusUpdate = false;
    mStatus[445] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(445);
    mErrorCode[445] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RECENT_CHARACTER_LIST_REQ() != 0) {
                    mStatus[445] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(445);
                    mComTimer[445] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::addRecentMember(CharacterListElementVec& dstList, const CCharacterListElement& srcInfo) {
    DDON_STUB("cNetGameServer::addRecentMember")
    /* stub */
}

bool cNetGameServer::getBlackList() {
    mStatus[446] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(446);
    mErrorCode[446] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_BLACK_LIST_REQ() != 0) {
                    mStatus[446] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(446);
                    mComTimer[446] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::addBlackList(CCommunityCharacterBaseInfo& info) {
    mStatus[447] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(447);
    mErrorCode[447] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ADD_BLACK_LIST_REQ(info) != 0) {
                    mStatus[447] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(447);
                    mComTimer[447] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::removeBlackList(u32 characterId) {
    mStatus[448] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(448);
    mErrorCode[448] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REMOVE_BLACK_LIST_REQ(characterId) != 0) {
                    mStatus[448] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(448);
                    mComTimer[448] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::addBlackMember(CommunityCharacterBaseInfoVec& dstList, const CCommunityCharacterBaseInfo& srcInfo) {
    DDON_STUB("cNetGameServer::addBlackMember")
    /* stub */
}

bool cNetGameServer::reqUpdateCommunityCharacterStatus() {
    mActiveListUpdate = false;
    mStatus[494] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(494);
    mErrorCode[494] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ(1u) != 0) {
                    mStatus[494] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(494);
                    mComTimer[494] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateLastBase(u32 baseId) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_UPDATE_LAST_BASE_NTC(baseId) != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::getReturnLocation() {
    mStatus[449] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(449);
    mErrorCode[449] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_RETURN_LOCATION_REQ() != 0) {
                    mStatus[449] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(449);
                    mComTimer[449] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES* cNetGameServer::getArisenCardBGListPacket() {
    return mpConnection->mpArisenCardBGListPacket;
}

__attribute__((weak)) void cNetGameServer::clearArisenCardBGListPacket() {
    DDON_STUB("cNetGameServer::clearArisenCardBGListPacket")
    /* stub */
}

bool cNetGameServer::getAchievementProgress() {
    mStatus[450] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(450);
    mErrorCode[450] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ() != 0) {
                    mStatus[450] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(450);
                    mComTimer[450] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAchievementReward() {
    mStatus[451] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(451);
    mErrorCode[451] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ() != 0) {
                    mStatus[451] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(451);
                    mComTimer[451] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getFurnitureReward() {
    mStatus[531] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(531);
    mErrorCode[531] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ() != 0) {
                    mStatus[531] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(531);
                    mComTimer[531] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getAchievementReceivableReward() {
    mStatus[532] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(532);
    mErrorCode[532] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ() != 0) {
                    mStatus[532] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(532);
                    mComTimer[532] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::achievementReceiveReward(const AchieveRewardCommonVec& reward_list) {
    mStatus[533] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(533);
    mErrorCode[533] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ(reward_list) != 0) {
                    mStatus[533] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(533);
                    mComTimer[533] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::sendPhotoTakeNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_PHOTO_TAKE_NTC() != 0;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::reqGetCaplinkAchieveReward(const char* filteringContentId, MtTypedArray<CDataCommonU32>& achievementId) {
    DDON_STUB("cNetGameServer::reqGetCaplinkAchieveReward")
    return {};
}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES* cNetGameServer::getAchievementGetProgressListPacket() {
    return mpConnection->mpAchievementGetProgressListPacket;
}

__attribute__((weak)) void cNetGameServer::clearAchievementGetProgressListPacket() {
    DDON_STUB("cNetGameServer::clearAchievementGetProgressListPacket")
    /* stub */
}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES* cNetGameServer::getAchievementGetRewardListPacket() {
    return mpConnection->mpAchievementGetRewardListPacket;
}

__attribute__((weak)) void cNetGameServer::clearAchievementGetRewardListPacket() {
    DDON_STUB("cNetGameServer::clearAchievementGetRewardListPacket")
    /* stub */
}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES* cNetGameServer::getAchievementGetFurnitureRewardListPacket() {
    return mpConnection->mpAchievementGetFurnitureRewardListPacket;
}

__attribute__((weak)) void cNetGameServer::clearAchievementGetFurnitureRewardListPacket() {
    DDON_STUB("cNetGameServer::clearAchievementGetFurnitureRewardListPacket")
    /* stub */
}

nUserSession::CPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES* cNetGameServer::getAchievementGetReceiveableRewardListPacket() {
    return mpConnection->mpAchievementGetReceiveableRewardListPacket;
}

__attribute__((weak)) void cNetGameServer::clearAchievementGetReceiveableRewardListPacket() {
    DDON_STUB("cNetGameServer::clearAchievementGetReceiveableRewardListPacket")
    /* stub */
}

nUserSession::CPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES* cNetGameServer::getAchievementRewardReceivePacket() {
    return mpConnection->mpAchievementRewardReceivePacket;
}

__attribute__((weak)) void cNetGameServer::clearAchievementRewardReceivePacket() {
    DDON_STUB("cNetGameServer::clearAchievementRewardReceivePacket")
    /* stub */
}

bool cNetGameServer::sendCharacterDownNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_CHARACTER_DOWN_NOTICE() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::sendCharacterDownCancelNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_CHARACTER_DOWN_CANCEL_NOTICE() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::sendCharacterDeadNotice() {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_CHARACTER_DEAD_NOTICE() != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::reqCharacterPointRevive(u32 maxHp) {
    cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        f32 t0 = pPlInfo->mBaseInfo.getFinalMaxHP();
        mStatus[452] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(452);
        mErrorCode[452] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_POINT_REVIVE_REQ(static_cast<unsigned int>(static_cast<long>(t0))) != 0) {
                        mStatus[452] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(452);
                        mComTimer[452] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    } else {
        mStatus[452] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(452);
        mErrorCode[452] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_POINT_REVIVE_REQ(maxHp) != 0) {
                        mStatus[452] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(452);
                        mComTimer[452] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    }
}

bool cNetGameServer::reqCharacterGoldenRevive(u32 maxHp) {
    cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        f32 t0 = pPlInfo->mNoBadHpMax_pri;
        mStatus[453] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(453);
        mErrorCode[453] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_GOLDEN_REVIVE_REQ(static_cast<unsigned int>(static_cast<long>(t0))) != 0) {
                        mStatus[453] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(453);
                        mComTimer[453] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    } else {
        mStatus[453] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(453);
        mErrorCode[453] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_GOLDEN_REVIVE_REQ(maxHp) != 0) {
                        mStatus[453] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(453);
                        mComTimer[453] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    }
}

bool cNetGameServer::reqCharacterPenaltyRevive(u32 maxHp) {
    cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (pPlInfo != nullptr) {
        f32 t0 = pPlInfo->mWeakHpMax_pri;
        mStatus[454] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(454);
        mErrorCode[454] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_PENALTY_REVIVE_REQ(static_cast<unsigned int>(static_cast<long>(t0))) != 0) {
                        mStatus[454] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(454);
                        mComTimer[454] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    } else {
        mStatus[454] = sNetworkExt::NET_STAT_ERROR;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(454);
        mErrorCode[454] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
        if (mpConnection != nullptr) {
            if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
                if (mpConnection->isLoginSuccess()) {
                    if (mpConnection->Send_C2S_CHARACTER_PENALTY_REVIVE_REQ(maxHp) != 0) {
                        mStatus[454] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(454);
                        mComTimer[454] = 0.0f;
                        return true;
                    }
                }
            }
        }
        return false;
    }
}

bool cNetGameServer::sendPawnDownNotice(unsigned int pawnId) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_PAWN_DOWN_NOTICE(pawnId) != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::sendPawnDownCancelNotice(unsigned int pawnId) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_PAWN_DOWN_CANCEL_NOTICE(pawnId) != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::sendPawnDeadNotice(unsigned int pawnId) {
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                return mpConnection->Send_C2S_PAWN_DEAD_NOTICE(pawnId) != 0;
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPawnPointRevive(unsigned int pawnId, u32 maxHp) {
    mStatus[455] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(455);
    mErrorCode[455] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getMyPawnContext(pawnId, 0u));
                if (pPlInfo != nullptr) {
                    f32 t0 = pPlInfo->mBaseInfo.getFinalMaxHP();
                    if (mpConnection->Send_C2S_PAWN_POINT_REVIVE_REQ(pawnId, static_cast<unsigned int>(static_cast<long>(t0))) != 0) {
                        mStatus[455] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(455);
                        mComTimer[455] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (mpConnection->Send_C2S_PAWN_POINT_REVIVE_REQ(pawnId, maxHp) != 0) {
                        mStatus[455] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(455);
                        mComTimer[455] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::reqPawnGoldenRevive(unsigned int pawnId, u32 maxHp) {
    mStatus[456] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(456);
    mErrorCode[456] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                cContextPlayerInfo* pPlInfo = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getMyPawnContext(pawnId, 0u));
                if (pPlInfo != nullptr) {
                    f32 t0 = pPlInfo->mBaseInfo.getFinalMaxHP();
                    if (mpConnection->Send_C2S_PAWN_GOLDEN_REVIVE_REQ(pawnId, static_cast<unsigned int>(static_cast<long>(t0))) != 0) {
                        mStatus[456] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(456);
                        mComTimer[456] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (mpConnection->Send_C2S_PAWN_GOLDEN_REVIVE_REQ(pawnId, maxHp) != 0) {
                        mStatus[456] = sNetworkExt::NET_STAT_REQ;
                        static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(456);
                        mComTimer[456] = 0.0f;
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::reqGetReviveChargeableTime() {
    mStatus[457] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(457);
    mErrorCode[457] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ() != 0) {
                    mStatus[457] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(457);
                    mComTimer[457] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqChargeRevivePoint() {
    mStatus[458] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(458);
    mErrorCode[458] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CHARGE_REVIVE_POINT_REQ() != 0) {
                    mStatus[458] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(458);
                    mComTimer[458] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqLoadingInfo() {
    mStatus[480] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(480);
    mErrorCode[480] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_LOADING_GET_INFO_REQ() != 0) {
                    mStatus[480] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(480);
                    mComTimer[480] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) const CLoadingInfoSchedule* cNetGameServer::getLoadingInfo() const {
    DDON_STUB("cNetGameServer::getLoadingInfo")
    return nullptr;
}

bool cNetGameServer::getStampBonusList() {
    mStatus[481] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(481);
    mErrorCode[481] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_STAMP_BONUS_GET_LIST_REQ() != 0) {
                    mStatus[481] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(481);
                    mComTimer[481] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::checkStampBonus() {
    mStatus[482] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(482);
    mErrorCode[482] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_STAMP_BONUS_CHECK_REQ() != 0) {
                    mStatus[482] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(482);
                    mComTimer[482] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::recieveStampBonus(u8 stampBonusType) {
    mStatus[483] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(483);
    mErrorCode[483] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_STAMP_BONUS_RECIEVE_REQ(stampBonusType) != 0) {
                    mStatus[483] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(483);
                    mComTimer[483] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::addStampBonusTotalNum() {
    mStatus[484] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(484);
    mErrorCode[484] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ() != 0) {
                    mStatus[484] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(484);
                    mComTimer[484] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_STAMP_BONUS_GET_LIST_RES* cNetGameServer::getStampBonusGetListPacket() {
    return mpConnection->mpStampBonusGetListPacket;
}

nUserSession::CPacket_S2C_STAMP_BONUS_CHECK_RES* cNetGameServer::getStampBonusCheckPacket() {
    return mpConnection->mpStampBonusCheckPacket;
}

__attribute__((weak)) void cNetGameServer::getCogSessionKey(MtString& dst) {
    DDON_STUB("cNetGameServer::getCogSessionKey")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::getItemStorageInfo(const MtTypedArray<CDataGameItemStorage>& in_GameItemStorageList) {
    DDON_STUB("cNetGameServer::getItemStorageInfo")
    return {};
}

nUserSession::CPacket_S2C_GET_ITEM_STORAGE_INFO_RES* cNetGameServer::getItemStorageInfoPacket() {
    return mpConnection->mpItemStorageInfo;
}

__attribute__((weak)) void cNetGameServer::clearItemStorageInfo() {
    DDON_STUB("cNetGameServer::clearItemStorageInfo")
    /* stub */
}

bool cNetGameServer::getEventCodeInput(MT_CTSTR pCode) {
    mStatus[486] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(486);
    mErrorCode[486] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_EVENT_CODE_INPUT_REQ(pCode) != 0) {
                    mStatus[486] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(486);
                    mComTimer[486] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getReportSiteAddress() {
    mStatus[485] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(485);
    mErrorCode[485] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_REPORT_SITE_GET_ADDRESS_REQ() != 0) {
                    mStatus[485] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(485);
                    mComTimer[485] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getSupportPointRateList() {
    mStatus[495] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(495);
    mErrorCode[495] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_SUPPORT_POINT_GET_RATE_REQ() != 0) {
                    mStatus[495] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(495);
                    mComTimer[495] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::useSupportPoint(UseSupportPointVec& list) {
    DDON_STUB("cNetGameServer::useSupportPoint")
    return {};
}

nUserSession::CPacket_S2C_SUPPORT_POINT_GET_RATE_RES* cNetGameServer::getSupportPointRatePacket() {
    return mpConnection->mpSupportPointRate;
}

nUserSession::CPacket_S2C_SUPPORT_POINT_USE_RES* cNetGameServer::getSupportPointUsePacket() {
    return mpConnection->mpSupportPointUse;
}

__attribute__((weak)) bool cNetGameServer::getItemSortData(CommonU32Vec& list) {
    DDON_STUB("cNetGameServer::getItemSortData")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setItemSortData(u32 index) {
    DDON_STUB("cNetGameServer::setItemSortData")
    return {};
}

nUserSession::CPacket_S2C_GET_DISPEL_ITEM_SETTING_RES* cNetGameServer::getDispelItemSettingPacket() {
    return mpConnection->mpDispelItemSetting;
}

nUserSession::CPacket_S2C_GET_DISPEL_ITEM_LIST_RES* cNetGameServer::getDispelItemListPacket() {
    return mpConnection->mpDispelItemList;
}

nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES* cNetGameServer::getExchangeDispelItemPacket() {
    return mpConnection->mpExchangeDispelItem;
}

__attribute__((weak)) void cNetGameServer::clearDispelItemSettingPacket() {
    DDON_STUB("cNetGameServer::clearDispelItemSettingPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearDispelItemListPacket() {
    DDON_STUB("cNetGameServer::clearDispelItemListPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearExchangeDispelItemPacket() {
    DDON_STUB("cNetGameServer::clearExchangeDispelItemPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::ping() {
    DDON_STUB("cNetGameServer::ping")
    return {};
}

bool cNetGameServer::getGameTimeBaseInfo() {
    mStatus[493] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(493);
    mErrorCode[493] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->Send_C2S_GAME_TIME_GET_BASEINFO_REQ() != 0) {
                mStatus[493] = sNetworkExt::NET_STAT_REQ;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(493);
                mComTimer[493] = 0.0f;
                return true;
            }
        }
    }
    return false;
}

bool cNetGameServer::getPhotoAuthAddressReq() {
    mStatus[500] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(500);
    mErrorCode[500] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                sScreenShot::getInstance()->mIsAuthAddrReqSucces = false;
                if (mpConnection->Send_C2S_PHOTO_GET_AUTH_ADDRESS_REQ() != 0) {
                    mStatus[500] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(500);
                    mComTimer[500] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES* cNetGameServer::getPawnExpeditionSallyInfoPacket() {
    return mpConnection->mpPawnExpeditionSallyInfo;
}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES* cNetGameServer::getPawnExpeditionMySallyInfoPacket() {
    return mpConnection->mpPawnExpeditionMySallyInfo;
}

nUserSession::CPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES* cNetGameServer::getPawnExpeditionSallyRewardPacket() {
    return mpConnection->mpPawnExpeditionSallyReward;
}

__attribute__((weak)) void cNetGameServer::clearPawnExpeditionSallyInfoPacket() {
    DDON_STUB("cNetGameServer::clearPawnExpeditionSallyInfoPacket")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearPawnExpeditionMySallyInfoPacket() {
    DDON_STUB("cNetGameServer::clearPawnExpeditionMySallyInfoPacket")
    /* stub */
}

__attribute__((weak)) bool cNetGameServer::copyContextParam(cContextInstHm* pContext, const CContextBase* pBase, const CContextPlayerInfo* pPl, const CContextResist* pResist, const CEditInfo* pEdit, bool IsPlayer, bool IsParty) {
    DDON_STUB("cNetGameServer::copyContextParam")
    return {};
}

__attribute__((weak)) bool cNetGameServer::copyContextParam(cContextInstHm* pContext, const CContextBase* pBase, const CContextPlayerInfo* pPl, const CContextPawnInfo* pPawn, const CContextResist* pResist, const CEditInfo* pEdit, bool IsPlayer, bool IsParty) {
    DDON_STUB("cNetGameServer::copyContextParam")
    return {};
}

__attribute__((weak)) void cNetGameServer::setFirstPawnAct(cContextInstHm* pContext) {
    DDON_STUB("cNetGameServer::setFirstPawnAct")
    /* stub */
}

bool cNetGameServer::reqDLCLineupBoughts() {
    mStatus[488] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(488);
    mErrorCode[488] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DLC_GET_BOUGHT_REQ() != 0) {
                    mStatus[488] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(488);
                    mComTimer[488] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

void cNetGameServer::clearDLCLineupBoughts() {
    if (mpConnection != nullptr) {
        DLCLineupBoughtVec* p_boughts = mpConnection->mpDLCLineupBoughts;
        if (p_boughts != nullptr) {
            if (p_boughts->mAutoDelete) {
                u32 v3_0;
                if (p_boughts->mLength != 0) {
                    u32 v0_0 = p_boughts->mLength;
                    unsigned int i0_3 = 0;
                    u32 v1_0;
                    for (;;) {
                        if (p_boughts->mpArray[i0_3] == nullptr) {
                            v1_0 = v0_0;
                        } else {
                            delete p_boughts->mpArray[i0_3];
                            v1_0 = p_boughts->mLength;
                        }
                        if ((i0_3 + 1u) < v1_0) {
                            v0_0 = v1_0;
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_0 = v1_0;
                } else {
                    v3_0 = 0;
                }
                memset(static_cast<void*>(p_boughts->mpArray), 0, static_cast<size_t>(v3_0) * 8);
            }
            p_boughts->mLength = 0;
        }
    }
}

bool cNetGameServer::reqDLCLineupUse(u32 dlcId) {
    mStatus[489] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(489);
    mErrorCode[489] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DLC_USE_REQ(dlcId) != 0) {
                    mStatus[489] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(489);
                    mComTimer[489] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqDLCLineupHistorys() {
    mStatus[490] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(490);
    mErrorCode[490] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_DLC_GET_HISTORY_REQ() != 0) {
                    mStatus[490] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(490);
                    mComTimer[490] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

void cNetGameServer::clearDLCLineupHistorys() {
    if (mpConnection != nullptr) {
        DLCLineupHistoryVec* p_history = mpConnection->mpDLCLineupHistorys;
        if (p_history != nullptr) {
            if (p_history->mAutoDelete) {
                u32 v3_0;
                if (p_history->mLength != 0) {
                    u32 v0_0 = p_history->mLength;
                    unsigned int i0_3 = 0;
                    u32 v1_0;
                    for (;;) {
                        if (p_history->mpArray[i0_3] == nullptr) {
                            v1_0 = v0_0;
                        } else {
                            delete p_history->mpArray[i0_3];
                            v1_0 = p_history->mLength;
                        }
                        if ((i0_3 + 1u) < v1_0) {
                            v0_0 = v1_0;
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_0 = v1_0;
                } else {
                    v3_0 = 0;
                }
                memset(static_cast<void*>(p_history->mpArray), 0, static_cast<size_t>(v3_0) * 8);
            }
            p_history->mLength = 0;
        }
    }
}

bool cNetGameServer::reqGetSessionKey(bool update) {
    mStatus[491] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(491);
    mErrorCode[491] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_COG_GET_SESSION_KEY_REQ(update) != 0) {
                    mStatus[491] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(491);
                    mComTimer[491] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

DLCLineupBoughtVec* cNetGameServer::getDLCLineupBoughts() {
    if (mpConnection != nullptr) {
        return mpConnection->mpDLCLineupBoughts;
    } else {
        return nullptr;
    }
}

DLCLineupHistoryVec* cNetGameServer::getDLCLineupHistorys() {
    if (mpConnection != nullptr) {
        return mpConnection->mpDLCLineupHistorys;
    } else {
        return nullptr;
    }
}

__attribute__((weak)) bool cNetGameServer::setDLCLineupBoughts(const MtTypedArray<CDataDLCLineupBought>& list) {
    DDON_STUB("cNetGameServer::setDLCLineupBoughts")
    return {};
}

__attribute__((weak)) bool cNetGameServer::setDLCLineupHistories(const MtTypedArray<CDataDLCLineupHistory>& list) {
    DDON_STUB("cNetGameServer::setDLCLineupHistories")
    return {};
}

bool cNetGameServer::reqScreenShotCategory() {
    mStatus[499] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(499);
    mErrorCode[499] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_SCREEN_SHOT_CATEGORY_REQ() != 0) {
                    mStatus[499] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(499);
                    mComTimer[499] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

void cNetGameServer::clearScreenShotCategory() {
    mStatus[499] = sNetworkExt::NET_STAT_NONE;
    mErrorCode[499] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        nUserSession::CPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES* p_res = mpConnection->mpScreenShotCategory;
        if (p_res != nullptr) {
            if (p_res->m_CategoryList.mAutoDelete) {
                u32 v3_0;
                if (p_res->m_CategoryList.mLength != 0) {
                    u32 v0_0 = p_res->m_CategoryList.mLength;
                    unsigned int i0_3 = 0;
                    u32 v1_0;
                    for (;;) {
                        if (p_res->m_CategoryList.mpArray[i0_3] == nullptr) {
                            v1_0 = v0_0;
                        } else {
                            delete p_res->m_CategoryList.mpArray[i0_3];
                            v1_0 = p_res->m_CategoryList.mLength;
                        }
                        if ((i0_3 + 1u) < v1_0) {
                            v0_0 = v1_0;
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                    v3_0 = v1_0;
                } else {
                    v3_0 = 0;
                }
                memset(static_cast<void*>(p_res->m_CategoryList.mpArray), 0, static_cast<size_t>(v3_0) * 8);
            }
            p_res->m_CategoryList.mLength = 0;
        }
    }
}

MtTypedArray<CDataScreenShotCategory>* cNetGameServer::getScreenShotCategory() {
    if (mStatus[499] == sNetworkExt::NET_STAT_SUCCESS) {
        if (mpConnection != nullptr) {
            return (mpConnection->mpScreenShotCategory == nullptr) ? static_cast<MtTypedArray<CDataScreenShotCategory>*>(nullptr) : (&mpConnection->mpScreenShotCategory->m_CategoryList);
        }
    }
    return nullptr;
}

__attribute__((weak)) bool cNetGameServer::reqServerUICommand(u32 uiid, u32 command, u32 argNum1, u32 argNum2) {
    DDON_STUB("cNetGameServer::reqServerUICommand")
    return {};
}

bool cNetGameServer::getDispelSetting() {
    mStatus[503] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(503);
    mErrorCode[503] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_DISPEL_ITEM_SETTING_REQ() != 0) {
                    mStatus[503] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(503);
                    mComTimer[503] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getDispelItemList(u8 category) {
    mStatus[504] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(504);
    mErrorCode[504] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_DISPEL_ITEM_LIST_REQ(category) != 0) {
                    mStatus[504] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(504);
                    mComTimer[504] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::exchangeDispelItem(const GetDispelItemVec& list) {
    mStatus[505] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(505);
    mErrorCode[505] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_EXCHANGE_DISPEL_ITEM_REQ(list) != 0) {
                    mStatus[505] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(505);
                    mComTimer[505] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::resetCraftPoint(u32 PawnID) {
    mStatus[507] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(507);
    mErrorCode[507] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_RESET_CRAFTPOINT_REQ(PawnID) != 0) {
                    mStatus[507] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(507);
                    mComTimer[507] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::reportCheat(u8 id) {
    DDON_STUB("cNetGameServer::reportCheat")
    return {};
}

__attribute__((weak)) bool cNetGameServer::reportCheat(u8 id, u32 param1) {
    DDON_STUB("cNetGameServer::reportCheat")
    return {};
}

__attribute__((weak)) bool cNetGameServer::reportCheat(u8 id, u32 param1, u32 param2, u32 param3) {
    DDON_STUB("cNetGameServer::reportCheat")
    return {};
}

__attribute__((weak)) bool cNetGameServer::addReportCheatQueue(cNetGameServer::stCheatInfo& info) {
    DDON_STUB("cNetGameServer::addReportCheatQueue")
    return {};
}

__attribute__((weak)) void cNetGameServer::getReportCheatQueueAll(MtTypedArray<CDataCheatInfo>& data) {
    DDON_STUB("cNetGameServer::getReportCheatQueueAll")
    /* stub */
}

bool cNetGameServer::getReportCheatQueue(CCheatInfo& info, u32 index) {
    if (scePthreadMutexLock(&mCSCheat.mCSection) != 0) {
        abort();
    }
    if (index < mReportCheatQueueIndex) {
        info.m_ucId = mReportCheatQueue[index].id;
        info.m_ucCount = mReportCheatQueue[index].count;
        info.m_unParam1 = mReportCheatQueue[index].param1;
        info.m_unParam2 = mReportCheatQueue[index].param2;
        info.m_unParam3 = mReportCheatQueue[index].param3;
        mReportCheatQueue[index].dataType = 0;
        mReportCheatQueue[index].count = 0;
        mReportCheatQueue[index].id = 0;
        mReportCheatQueue[index].param1 = 0;
        mReportCheatQueue[index].param2 = 0;
        mReportCheatQueue[index].param3 = 0;
        if (scePthreadMutexUnlock(&mCSCheat.mCSection) != 0) {
            abort();
        }
        return true;
    } else {
        if (scePthreadMutexUnlock(&mCSCheat.mCSection) != 0) {
            abort();
        }
        return false;
    }
}

__attribute__((weak)) bool cNetGameServer::sendGetCheatInfoRes() {
    DDON_STUB("cNetGameServer::sendGetCheatInfoRes")
    return {};
}

bool cNetGameServer::reqMyRoomRelease() {
    mStatus[512] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(512);
    mErrorCode[512] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MY_ROOM_RELEASE_REQ() != 0) {
                    mStatus[512] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(512);
                    mComTimer[512] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPartnerPawnNextPresentTime() {
    mStatus[525] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(525);
    mErrorCode[525] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ() != 0) {
                    mStatus[525] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(525);
                    mComTimer[525] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPresentForPartnerPawn(ItemUIDListVec& itemUIDList) {
    mStatus[526] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(526);
    mErrorCode[526] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PRESENT_FOR_PARTNER_PAWN_REQ(itemUIDList) != 0) {
                    mStatus[526] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(526);
                    mComTimer[526] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::setPartnerPawn(u32 pawnId) {
    mStatus[518] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(518);
    mErrorCode[518] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PARTNER_PAWN_SET_REQ(pawnId) != 0) {
                    mStatus[518] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(518);
                    mComTimer[518] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLikabilityRewardList() {
    mStatus[522] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(522);
    mErrorCode[522] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ() != 0) {
                    mStatus[522] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(522);
                    mComTimer[522] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLikabilityReward(MtTypedArray<CDataPartnerPawnReward>& rewardUidList, u64 updateHairUid) {
    mStatus[523] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(523);
    mErrorCode[523] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_LIKABILITY_REWARD_GET_REQ(rewardUidList, updateHairUid) != 0) {
                    mStatus[523] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(523);
                    mComTimer[523] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnLikabilityReleasedRewardList() {
    mStatus[524] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(524);
    mErrorCode[524] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ() != 0) {
                    mStatus[524] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(524);
                    mComTimer[524] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateMyRoomBgm(u32 bgmAcquirementNo) {
    mStatus[553] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(553);
    mErrorCode[553] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_MY_ROOM_BGM_UPDATE_REQ(bgmAcquirementNo) != 0) {
                    mStatus[553] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(553);
                    mComTimer[553] = 0.0f;
                    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom() != nullptr) {
                        static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageMyRoom()->mPlayBgmAcquirementNo = bgmAcquirementNo;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getWeatherForecast() {
    mStatus[554] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(554);
    mErrorCode[554] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_WEATHER_FORECAST_GET_REQ() != 0) {
                    mStatus[554] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(554);
                    mComTimer[554] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

nUserSession::CPacket_S2C_WEATHER_FORECAST_GET_RES* cNetGameServer::getWeatherForecastGetPacket() {
    return mpConnection->mpWeatherForecast;
}

__attribute__((weak)) void cNetGameServer::clearWeatherForecastGetPacket() {
    DDON_STUB("cNetGameServer::clearWeatherForecastGetPacket")
    /* stub */
}

bool cNetGameServer::reqPlayPointList() {
    mStatus[536] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(536);
    mErrorCode[536] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_GET_PLAY_POINT_LIST_REQ() != 0) {
                    mStatus[536] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(536);
                    mComTimer[536] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqUpdateExpMode(MtTypedArray<CDataJobExpMode>& list) {
    mStatus[535] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(535);
    mErrorCode[535] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_UPDATE_EXP_MODE_REQ(list) != 0) {
                    mStatus[535] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(535);
                    mComTimer[535] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPlayPointShopLineup(u8 jobId, u8 jobValueType) {
    mStatus[537] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(537);
    mErrorCode[537] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ(jobId, jobValueType) != 0) {
                    mStatus[537] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(537);
                    mComTimer[537] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cNetGameServer::reqPlayPointShopBuy(u8 jobId, u32 lineupId, u8 num, u8 storageType, u32 price) {
    DDON_STUB("cNetGameServer::reqPlayPointShopBuy")
    return {};
}

nUserSession::CPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES* cNetGameServer::getPlayPointShopLineup() {
    return mpConnection->mpPlayPointShopLineup;
}

nUserSession::CPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES* cNetGameServer::getPlayPointShopBuy() {
    return mpConnection->mpPlayPointShopBuy;
}

__attribute__((weak)) void cNetGameServer::clearPlayPointShopLineup() {
    DDON_STUB("cNetGameServer::clearPlayPointShopLineup")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::clearPlayPointShopBuy() {
    DDON_STUB("cNetGameServer::clearPlayPointShopBuy")
    /* stub */
}

bool cNetGameServer::reqClanBaseRelease() {
    mStatus[545] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(545);
    mErrorCode[545] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_BASE_RELEASE_REQ() != 0) {
                    mStatus[545] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(545);
                    mComTimer[545] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::updateClanConcierge(u32 npcId, u32 price) {
    mStatus[540] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(540);
    mErrorCode[540] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_CONCIERGE_UPDATE_REQ(npcId, price) != 0) {
                    mStatus[540] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(540);
                    mComTimer[540] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanConciergeList() {
    mStatus[541] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(541);
    mErrorCode[541] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_CONCIERGE_GET_LIST_REQ() != 0) {
                    mStatus[541] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(541);
                    mComTimer[541] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanShopFunctionItemList() {
    mStatus[546] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(546);
    mErrorCode[546] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ() != 0) {
                    mStatus[546] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(546);
                    mComTimer[546] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getClanShopBuffItemList() {
    mStatus[547] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(547);
    mErrorCode[547] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ() != 0) {
                    mStatus[547] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(547);
                    mComTimer[547] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::buyClanShopFunctionItem(u32 lineup_id) {
    mStatus[548] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(548);
    mErrorCode[548] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ(lineup_id) != 0) {
                    mStatus[548] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(548);
                    mComTimer[548] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::buyClanShopBuffItem(u32 lineup_id) {
    mStatus[549] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(549);
    mErrorCode[549] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ(lineup_id) != 0) {
                    mStatus[549] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(549);
                    mComTimer[549] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnExpeditionRewardDrop() {
    mStatus[550] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(550);
    mErrorCode[550] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ() != 0) {
                    mStatus[550] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(550);
                    mComTimer[550] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnExpeditionRewardDropItemList(s32 stageNo, s32 groupId, s32 unitId) {
    mStatus[551] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(551);
    mErrorCode[551] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                const u32 pawnRewardBoxId = sSetManager::getInstance()->getPawnExpeditionBoxId(static_cast<const u32>(groupId), static_cast<const u32>(unitId));
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ(pawnRewardBoxId) != 0) {
                    mStatus[551] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(551);
                    mComTimer[551] = 0.0f;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) bool cNetGameServer::getPawnExpeditionRewardDropItem(s32 stageNo, s32 groupId, s32 unitId, GatheringItemGetRequestVec& itemList) {
    DDON_STUB("cNetGameServer::getPawnExpeditionRewardDropItem")
    return {};
}

bool cNetGameServer::getPawnExpeditionGetSallyInfo() {
    mStatus[555] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(555);
    mErrorCode[555] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ() != 0) {
                    mStatus[555] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(555);
                    mComTimer[555] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::getPawnExpeditionGetMySallyInfo() {
    mStatus[556] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(556);
    mErrorCode[556] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ() != 0) {
                    mStatus[556] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(556);
                    mComTimer[556] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPawnExpeditionChargeSallyCount() {
    mStatus[557] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(557);
    mErrorCode[557] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                const CPawnExpeditionInformation& t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getPawnExpeditionInfo();
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ(t0.m_ucChargeSallyPrice) != 0) {
                    mStatus[557] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(557);
                    mComTimer[557] = 0.0f;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::reqPawnExpeditionSally(u32 area_id, u32 spot_id) {
    mStatus[558] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(558);
    mErrorCode[558] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_SALLY_REQ(area_id, spot_id) != 0) {
                    mStatus[558] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(558);
                    mComTimer[558] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPawnExpeditionChargeGoldenSally() {
    mStatus[559] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(559);
    mErrorCode[559] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                const CPawnExpeditionInformation& t0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getPawnExpeditionInfo();
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ(t0.m_ucGoldenSallyPrice) != 0) {
                    mStatus[559] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(559);
                    mComTimer[559] = 0.0f;
                    return true;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool cNetGameServer::getPawnExpeditionGetSallyReward() {
    mStatus[560] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(560);
    mErrorCode[560] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ() != 0) {
                    mStatus[560] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(560);
                    mComTimer[560] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

bool cNetGameServer::reqPawnExpeditionCancelSally() {
    mStatus[561] = sNetworkExt::NET_STAT_ERROR;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->reserveNetworkErrorDialog(561);
    mErrorCode[561] = nError::ERROR_CODE_CLIENT_REQ_ERROR;
    if (mpConnection != nullptr) {
        if (mpConnection->mConnStatus == cSeedServerConnection::CONN_CONNECTED) {
            if (mpConnection->isLoginSuccess()) {
                if (mpConnection->Send_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ() != 0) {
                    mStatus[561] = sNetworkExt::NET_STAT_REQ;
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->cancelReserveNetworkErrorDialog(561);
                    mComTimer[561] = 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}

__attribute__((weak)) void cNetGameServer::reqSpecialError(s32 errCode, s32 msgNo, bool isLogout, bool isReturnLauncher, bool isDisconnect) {
    DDON_STUB("cNetGameServer::reqSpecialError")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::reqErrorMessage(s32 errCode) {
    DDON_STUB("cNetGameServer::reqErrorMessage")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::reqSpecialErrorCore(s32 msgNo, MT_CTSTR pMsg, MtNetError* pErr, bool isLogout, bool isReturnLauncher, bool isDisconnect) {
    DDON_STUB("cNetGameServer::reqSpecialErrorCore")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::onConnectionClosed(s32 errCode) {
    DDON_STUB("cNetGameServer::onConnectionClosed")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_LOBBY_JOIN_RES(nUserSession::CPacket_S2C_LOBBY_JOIN_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_LOBBY_JOIN_RES")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_LOBBY_LEAVE_RES(nUserSession::CPacket_S2C_LOBBY_LEAVE_RES& packet) {
    if (mLobbyMembers.mLength != 0) {
        u32 v0_0 = mLobbyMembers.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mLobbyMembers.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mLobbyMembers.mpArray[i0_3];
                v1_0 = mLobbyMembers.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLobbyMembers.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLobbyMembers.mpArray));
    }
    mLobbyMembers.mpArray = nullptr;
    mLobbyMembers.mBufsiz = 0;
    mLobbyMembers.mLength = 0;
    if (mPartyMemberInfoVec.mLength != 0) {
        u32 v3_0 = mPartyMemberInfoVec.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mPartyMemberInfoVec.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mPartyMemberInfoVec.mpArray[i3_3];
                v4_0 = mPartyMemberInfoVec.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPartyMemberInfoVec.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPartyMemberInfoVec.mpArray));
    }
    mPartyMemberInfoVec.mpArray = nullptr;
    mPartyMemberInfoVec.mBufsiz = 0;
    mPartyMemberInfoVec.mLength = 0;
    (&static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->mListener[1])->onFinalize();
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_USER_LIST_LEAVE_NTC(nUserSession::CPacket_S2C_USER_LIST_LEAVE_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_USER_LIST_LEAVE_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_CREATE_RES(nUserSession::CPacket_S2C_PARTY_CREATE_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_CREATE_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_SEARCH_RES(nUserSession::CPacket_S2C_PARTY_SEARCH_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_SEARCH_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_INVITE_NTC(nUserSession::CPacket_S2C_PARTY_INVITE_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_INVITE_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_JOIN_NTC(nUserSession::CPacket_S2C_PARTY_JOIN_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_JOIN_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_LEAVE_NTC(nUserSession::CPacket_S2C_PARTY_LEAVE_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_LEAVE_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC(nUserSession::CPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_MEMBER_KICK_NTC(nUserSession::CPacket_S2C_PARTY_MEMBER_KICK_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_MEMBER_KICK_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_MEMBER_LOST_NTC(nUserSession::CPacket_S2C_PARTY_MEMBER_LOST_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_MEMBER_LOST_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PARTY_CHANGE_LEADER_NTC(nUserSession::CPacket_S2C_PARTY_CHANGE_LEADER_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PARTY_CHANGE_LEADER_NTC")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE(nUserSession::CPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE& packet) {
    sGame::getInstance()->startEndContents(packet.m_TimeGainQuestPlayStartData.m_Common.m_unQuestId);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsCycleContentsPlayStart = true;
    cContextPlayerInfo* t0 = cContextInterface::getContextPlayerInfo(sContextManager::getInstance()->getContextMyPlayer());
    if (t0 != nullptr) {
        t0->recoverOcdPlayStartContents();
    }
    u32 partyNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.size();
    if (partyNum != 0) {
        cNetGameServer* v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
        for (unsigned int i0_3 = 0;;) {
            cContextInstHm* t1 = sContextManager::getInstance()->getContextPartyPlayerFromMemberIndex(static_cast<s32>(static_cast<cPartyMemberInfo*>(v0_0->mPartyMemberInfoVec.getBuffer()[static_cast<int>(i0_3)])->m_nMemberIndex));
            if (cContextInterface::isPawnOwner(t1)) {
                cContextPlayerInfo* t2 = cContextInterface::getContextPlayerInfo(t1);
                if (t2 != nullptr) {
                    t2->recoverOcdPlayStartContents();
                }
            }
            if (partyNum == (i0_3 + 1u)) {
                break;
            } else {
                v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
                i0_3 += 1u;
            }
        }
    }
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GET_MYPAWN_LIST_RES(nUserSession::CPacket_S2C_GET_MYPAWN_LIST_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GET_MYPAWN_LIST_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_JOIN_PARTY_PAWN_NOTICE(nUserSession::CPacket_S2C_JOIN_PARTY_PAWN_NOTICE& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_JOIN_PARTY_PAWN_NOTICE")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_PAWN_LOST_RES(nUserSession::CPacket_S2C_PAWN_LOST_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_PAWN_LOST_RES")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES(nUserSession::CPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES& packet) {
    if (packet.m_unResult == 0) {
        if (static_cast<int>(packet.m_CharacterEquipList.mLength) > 0) {
            setEquipList(packet.m_CharacterEquipList, mRecvEquipList);
            setEquipJobItemList(packet.m_EquipJobItemList, mRecvEquipJobItemList);
            return;
        } else {
            if (mRecvEquipList.mLength != 0) {
                u32 v0_0 = mRecvEquipList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mRecvEquipList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mRecvEquipList.mpArray[i0_3];
                        v1_0 = mRecvEquipList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (mRecvEquipList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecvEquipList.mpArray));
        }
        mRecvEquipList.mpArray = nullptr;
        mRecvEquipList.mBufsiz = 0;
        mRecvEquipList.mLength = 0;
    }
}

void cNetGameServer::OnPacket_S2C_GET_PAWN_EQUIP_LIST_RES(nUserSession::CPacket_S2C_GET_PAWN_EQUIP_LIST_RES& packet) {
    if (packet.m_unResult == 0) {
        if (static_cast<int>(packet.m_CharacterEquipList.mLength) > 0) {
            setEquipList(packet.m_CharacterEquipList, mRecvEquipList);
            setEquipJobItemList(packet.m_EquipJobItemList, mRecvEquipJobItemList);
            return;
        } else {
            if (mRecvEquipList.mLength != 0) {
                u32 v0_0 = mRecvEquipList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mRecvEquipList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mRecvEquipList.mpArray[i0_3];
                        v1_0 = mRecvEquipList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (mRecvEquipList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecvEquipList.mpArray));
        }
        mRecvEquipList.mpArray = nullptr;
        mRecvEquipList.mBufsiz = 0;
        mRecvEquipList.mLength = 0;
    }
}

void cNetGameServer::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES(nUserSession::CPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES& packet) {
    if (packet.m_unResult == 0) {
        s32 num = packet.m_EquipJobItemList.mLength;
        cEquipData& eq_data = cContextInterface::getContextEquip(sContextManager::getInstance()->getContextMyPlayer());
        if (packet.m_EquipJobItemList.mLength != 0) {
            u32 v0_0 = packet.m_EquipJobItemList.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (packet.m_EquipJobItemList.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    eq_data.setArrowEquip(static_cast<nCharacterData::ARROW_EQUIP>(static_cast<CDataEquipJobItem*>(packet.m_EquipJobItemList.mpArray[i0_3])->m_ucEquipSlotNo), static_cast<CDataEquipJobItem*>(packet.m_EquipJobItemList.mpArray[i0_3])->m_unJobItemID);
                    v1_0 = packet.m_EquipJobItemList.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (num > 0) {
            setEquipJobItemList(packet.m_EquipJobItemList, mRecvChangeEquipJobItemList);
            return;
        } else {
            if (mRecvChangeEquipJobItemList.mLength != 0) {
                u32 v3_0 = mRecvChangeEquipJobItemList.mLength;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mRecvChangeEquipJobItemList.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mRecvChangeEquipJobItemList.mpArray[i3_3];
                        v4_0 = mRecvChangeEquipJobItemList.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (mRecvChangeEquipJobItemList.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecvChangeEquipJobItemList.mpArray));
        }
        mRecvChangeEquipJobItemList.mpArray = nullptr;
        mRecvChangeEquipJobItemList.mBufsiz = 0;
        mRecvChangeEquipJobItemList.mLength = 0;
    }
}

void cNetGameServer::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES(nUserSession::CPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES& packet) {
    if (packet.m_unResult == 0) {
        s32 num = packet.m_EquipJobItemList.mLength;
        cContextInstHm* t0 = sContextManager::getInstance()->getMyPawnContext(packet.PawnID(), 0u);
        if (t0 != nullptr) {
            cEquipData& v0_11 = cContextInterface::getContextEquip(t0);
            if (packet.m_EquipJobItemList.mLength != 0) {
                u32 v0_0 = packet.m_EquipJobItemList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (packet.m_EquipJobItemList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        v0_11.setArrowEquip(static_cast<nCharacterData::ARROW_EQUIP>(static_cast<CDataEquipJobItem*>(packet.m_EquipJobItemList.mpArray[i0_3])->m_ucEquipSlotNo), static_cast<CDataEquipJobItem*>(packet.m_EquipJobItemList.mpArray[i0_3])->m_unJobItemID);
                        v1_0 = packet.m_EquipJobItemList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (num > 0) {
            setEquipJobItemList(packet.m_EquipJobItemList, mRecvChangePawnEquipJobItemList);
            mRecvChangePawnEquipJobItemPawnId = packet.PawnID();
        } else {
            if (mRecvChangePawnEquipJobItemList.mLength != 0) {
                u32 v3_0 = mRecvChangePawnEquipJobItemList.mLength;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mRecvChangePawnEquipJobItemList.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mRecvChangePawnEquipJobItemList.mpArray[i3_3];
                        v4_0 = mRecvChangePawnEquipJobItemList.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mRecvChangePawnEquipJobItemList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRecvChangePawnEquipJobItemList.mpArray));
            }
            mRecvChangePawnEquipJobItemList.mpArray = nullptr;
            mRecvChangePawnEquipJobItemList.mBufsiz = 0;
            mRecvChangePawnEquipJobItemList.mLength = 0;
        }
    }
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_START_EQUIP_GRADE_UP_RES(nUserSession::CPacket_S2C_START_EQUIP_GRADE_UP_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_START_EQUIP_GRADE_UP_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_CLAN_GET_INFO_RES(nUserSession::CPacket_S2C_CLAN_GET_INFO_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_CLAN_GET_INFO_RES")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_GET_FRIEND_LIST_RES(nUserSession::CPacket_S2C_GET_FRIEND_LIST_RES& packet) {
    if (packet.m_nResult == 0) {
        if (static_cast<int>(packet.m_FriendInfoList.mLength) > 0) {
            setFriendList(packet.m_FriendInfoList);
        } else {
            if (mFriendList.mLength != 0) {
                u32 v0_0 = mFriendList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mFriendList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mFriendList.mpArray[i0_3];
                        v1_0 = mFriendList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mFriendList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFriendList.mpArray));
            }
            mFriendList.mpArray = nullptr;
            mFriendList.mBufsiz = 0;
            mFriendList.mLength = 0;
        }
        if (static_cast<int>(packet.m_ApplyingCharacterList.mLength) > 0) {
            setApplyingFriendList(packet.m_ApplyingCharacterList);
        } else {
            if (mApplyingFriendList.mLength != 0) {
                u32 v4_0 = mApplyingFriendList.mLength;
                unsigned int i4_3 = 0;
                u32 v5_0;
                for (;;) {
                    if (mApplyingFriendList.mpArray[i4_3] == nullptr) {
                        v5_0 = v4_0;
                    } else {
                        delete mApplyingFriendList.mpArray[i4_3];
                        v5_0 = mApplyingFriendList.mLength;
                    }
                    if ((i4_3 + 1u) < v5_0) {
                        v4_0 = v5_0;
                        i4_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mApplyingFriendList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mApplyingFriendList.mpArray));
            }
            mApplyingFriendList.mpArray = nullptr;
            mApplyingFriendList.mBufsiz = 0;
            mApplyingFriendList.mLength = 0;
        }
        if (static_cast<int>(packet.m_ApprovingCharacterList.mLength) > 0) {
            setApprovingFriendList(packet.m_ApprovingCharacterList);
            static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsAppliedFriend = true;
        } else {
            if (mApprovingFriendList.mLength != 0) {
                u32 v8_0 = mApprovingFriendList.mLength;
                unsigned int i8_3 = 0;
                u32 v9_0;
                for (;;) {
                    if (mApprovingFriendList.mpArray[i8_3] == nullptr) {
                        v9_0 = v8_0;
                    } else {
                        delete mApprovingFriendList.mpArray[i8_3];
                        v9_0 = mApprovingFriendList.mLength;
                    }
                    if ((i8_3 + 1u) < v9_0) {
                        v8_0 = v9_0;
                        i8_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mApprovingFriendList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mApprovingFriendList.mpArray));
            }
            mApprovingFriendList.mpArray = nullptr;
            mApprovingFriendList.mBufsiz = 0;
            mApprovingFriendList.mLength = 0;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->mIsAppliedFriend = false;
        }
    }
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_STAY_INN_RES(nUserSession::CPacket_S2C_STAY_INN_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_STAY_INN_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_STAY_PENALTY_HEAL_INN_RES(nUserSession::CPacket_S2C_STAY_PENALTY_HEAL_INN_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_STAY_PENALTY_HEAL_INN_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE(nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE(nUserSession::CPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_MAIL_GET_LIST_DATA_RES(nUserSession::CPacket_S2C_MAIL_GET_LIST_DATA_RES& packet) {
    if (packet.m_nResult == 0) {
        if (static_cast<int>(packet.m_MailInfo.mLength) > 0) {
            copyMailList(mMailList, packet.m_MailInfo);
            if (mAddMailList.mLength != 0) {
                u32 v0_0 = mAddMailList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mAddMailList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mAddMailList.mpArray[i0_3];
                        v1_0 = mAddMailList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mAddMailList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddMailList.mpArray));
            }
            mAddMailList.mpArray = nullptr;
            mAddMailList.mBufsiz = 0;
            mAddMailList.mLength = 0;
        } else {
            if (mMailList.mLength != 0) {
                u32 v3_0 = mMailList.mLength;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mMailList.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mMailList.mpArray[i3_3];
                        v4_0 = mMailList.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mMailList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMailList.mpArray));
            }
            mMailList.mpArray = nullptr;
            mMailList.mBufsiz = 0;
            mMailList.mLength = 0;
        }
    }
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_MAIL_GET_TEXT_RES(nUserSession::CPacket_S2C_MAIL_GET_TEXT_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_MAIL_GET_TEXT_RES")
    /* stub */
}

void cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES(nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES& packet) {
    if (packet.m_nResult == 0) {
        if (static_cast<int>(packet.m_MailInfo.mLength) > 0) {
            copyMailList(mSysMailList, packet.m_MailInfo);
            if (mAddSysMailList.mLength != 0) {
                u32 v0_0 = mAddSysMailList.mLength;
                unsigned int i0_3 = 0;
                u32 v1_0;
                for (;;) {
                    if (mAddSysMailList.mpArray[i0_3] == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        delete mAddSysMailList.mpArray[i0_3];
                        v1_0 = mAddSysMailList.mLength;
                    }
                    if ((i0_3 + 1u) < v1_0) {
                        v0_0 = v1_0;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mAddSysMailList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mAddSysMailList.mpArray));
            }
            mAddSysMailList.mpArray = nullptr;
            mAddSysMailList.mBufsiz = 0;
            mAddSysMailList.mLength = 0;
        } else {
            if (mSysMailList.mLength != 0) {
                u32 v3_0 = mSysMailList.mLength;
                unsigned int i3_3 = 0;
                u32 v4_0;
                for (;;) {
                    if (mSysMailList.mpArray[i3_3] == nullptr) {
                        v4_0 = v3_0;
                    } else {
                        delete mSysMailList.mpArray[i3_3];
                        v4_0 = mSysMailList.mLength;
                    }
                    if ((i3_3 + 1u) < v4_0) {
                        v3_0 = v4_0;
                        i3_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (mSysMailList.mpArray != nullptr) {
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSysMailList.mpArray));
            }
            mSysMailList.mpArray = nullptr;
            mSysMailList.mBufsiz = 0;
            mSysMailList.mLength = 0;
        }
        mEnableUpdateSysMail = false;
        mEnableUpdateSysMailTimer = sMain::getInstance()->mFps * static_cast<float>(static_cast<sNetworkExt*>(sNetwork::mpInstance)->getGameServer()->mpConnection->mpGetGameSettingPacket->m_GameSetting.m_unMailCacheExpireTime);
    }
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES(nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES(nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES(nUserSession::CPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES(nUserSession::CPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC(nUserSession::CPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC(nUserSession::CPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC(nUserSession::CPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_SEND_TELL_MSG_RES(nUserSession::CPacket_S2C_SEND_TELL_MSG_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_SEND_TELL_MSG_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GET_RECENT_CHARACTER_LIST_RES(nUserSession::CPacket_S2C_GET_RECENT_CHARACTER_LIST_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GET_RECENT_CHARACTER_LIST_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC(nUserSession::CPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GET_BLACK_LIST_RES(nUserSession::CPacket_S2C_GET_BLACK_LIST_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GET_BLACK_LIST_RES")
    /* stub */
}

__attribute__((weak)) void cNetGameServer::OnPacket_S2C_GET_ITEM_SORTDATA_BIN_RES(nUserSession::CPacket_S2C_GET_ITEM_SORTDATA_BIN_RES& packet) {
    DDON_STUB("cNetGameServer::OnPacket_S2C_GET_ITEM_SORTDATA_BIN_RES")
    /* stub */
}

inline cNetGameServer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetGameServer::MyDTI cNetGameServer::DTI("cNetGameServer", &::MtObject::DTI, 36248ul, 0u, 0u);

__attribute__((weak)) MtObject* cNetGameServer::MyDTI::newInstance() const {
    DDON_STUB("cNetGameServer::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cNetGameServer::cCtrlFlow::getDTI() const {
    return cNetGameServer::cCtrlFlow::DTI;
}

inline cNetGameServer::cCtrlFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetGameServer::cCtrlFlow::MyDTI cNetGameServer::cCtrlFlow::DTI("cNetGameServer::cCtrlFlow", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cNetGameServer::cCtrlFlow::MyDTI::newInstance() const {
    return new (16u) cNetGameServer::cCtrlFlow;
}

const MtDTI& cNetGameServer::cChatLog::getDTI() const {
    return cNetGameServer::cChatLog::DTI;
}

inline cNetGameServer::cChatLog::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cNetGameServer::cChatLog::MyDTI cNetGameServer::cChatLog::DTI("cNetGameServer::cChatLog", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cNetGameServer::cChatLog::MyDTI::newInstance() const {
    return new (16u) cNetGameServer::cChatLog;
}

const MtDTI& cPartyMemberInfo::getDTI() const {
    return cPartyMemberInfo::DTI;
}

inline cPartyMemberInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPartyMemberInfo::MyDTI cPartyMemberInfo::DTI("cPartyMemberInfo", &::MtObject::DTI, 136ul, 0u, 0u);

__attribute__((weak)) MtObject* cPartyMemberInfo::MyDTI::newInstance() const {
    DDON_STUB("cPartyMemberInfo::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cPawnListParam::getDTI() const {
    return cPawnListParam::DTI;
}

cPawnListParam::~cPawnListParam() {
    if (mpMyCacheData != nullptr) {
        delete mpMyCacheData;
        mpMyCacheData = nullptr;
    }
    if (mpRegisterdCacheData != nullptr) {
        delete mpRegisterdCacheData;
        mpRegisterdCacheData = nullptr;
    }
    if (mpRentedCacheData == nullptr) {
        return;
    }
    delete mpRentedCacheData;
    mpRentedCacheData = nullptr;
}

u8 cPawnListParam::getState() const {
    if (m_ucState != 6) {
        if (!sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(1), static_cast<u32>(m_nPawnId), true)) {
            if (!sContextManager::getInstance()->isExistPartyPawn(static_cast<u8>(2), static_cast<u32>(m_nPawnId), true)) {
                return m_ucState;
            }
        }
        return 5;
    } else {
        return 6;
    }
}

inline cPawnListParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnListParam::MyDTI cPawnListParam::DTI("cPawnListParam", &::MtObject::DTI, 144ul, 0u, 0u);

MtObject* cPawnListParam::MyDTI::newInstance() const {
    return new (16u) cPawnListParam;
}

const MtDTI& cPawnVoiceData::getDTI() const {
    return cPawnVoiceData::DTI;
}

inline cPawnVoiceData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnVoiceData::MyDTI cPawnVoiceData::DTI("cPawnVoiceData", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* cPawnVoiceData::MyDTI::newInstance() const {
    return new (16u) cPawnVoiceData;
}

const MtDTI& cSeedGameSvConnection::getDTI() const {
    return cSeedGameSvConnection::DTI;
}

__attribute__((weak)) void cSeedGameSvConnection::init() {
    DDON_STUB("cSeedGameSvConnection::init")
    /* stub */
}

__attribute__((noinline)) cSeedGameSvConnection::~cSeedGameSvConnection() {
    DDON_STUB("cSeedGameSvConnection::~cSeedGameSvConnection")
    /* stub */
}

void cSeedGameSvConnection::initialize() {
    this->cSeedServerConnection::initialize();
}

void cSeedGameSvConnection::disconnect(cSeedServerConnection::eConnStatus aNextStatus) {
    mGuardData.mIsLoginSuccess = false;
    mGuardData.mSessionKey[0] = 100;
    mGuardData.mSessionKey[1] = 117;
    mGuardData.mSessionKey[2] = 115;
    mGuardData.mSessionKey[3] = 116;
    mGuardData.mSessionKey[4] = 32;
    mGuardData.mSessionKey[5] = 107;
    mGuardData.mSessionKey[6] = 101;
    mGuardData.mSessionKey[7] = 121;
    mGuardData.mSessionKey[56] = 0;
    mGuardData.mSessionKey[57] = 0;
    mGuardData.mSessionKey[58] = 0;
    mGuardData.mSessionKey[59] = 0;
    mGuardData.mSessionKey[60] = 0;
    mGuardData.mSessionKey[61] = 0;
    mGuardData.mSessionKey[62] = 0;
    mGuardData.mSessionKey[63] = 0;
    mGuardData.mSessionKey[48] = 0;
    mGuardData.mSessionKey[49] = 0;
    mGuardData.mSessionKey[50] = 0;
    mGuardData.mSessionKey[51] = 0;
    mGuardData.mSessionKey[52] = 0;
    mGuardData.mSessionKey[53] = 0;
    mGuardData.mSessionKey[54] = 0;
    mGuardData.mSessionKey[55] = 0;
    mGuardData.mSessionKey[40] = 0;
    mGuardData.mSessionKey[41] = 0;
    mGuardData.mSessionKey[42] = 0;
    mGuardData.mSessionKey[43] = 0;
    mGuardData.mSessionKey[44] = 0;
    mGuardData.mSessionKey[45] = 0;
    mGuardData.mSessionKey[46] = 0;
    mGuardData.mSessionKey[47] = 0;
    mGuardData.mSessionKey[32] = 0;
    mGuardData.mSessionKey[33] = 0;
    mGuardData.mSessionKey[34] = 0;
    mGuardData.mSessionKey[35] = 0;
    mGuardData.mSessionKey[36] = 0;
    mGuardData.mSessionKey[37] = 0;
    mGuardData.mSessionKey[38] = 0;
    mGuardData.mSessionKey[39] = 0;
    mGuardData.mSessionKey[24] = 0;
    mGuardData.mSessionKey[25] = 0;
    mGuardData.mSessionKey[26] = 0;
    mGuardData.mSessionKey[27] = 0;
    mGuardData.mSessionKey[28] = 0;
    mGuardData.mSessionKey[29] = 0;
    mGuardData.mSessionKey[30] = 0;
    mGuardData.mSessionKey[31] = 0;
    mGuardData.mSessionKey[16] = 0;
    mGuardData.mSessionKey[17] = 0;
    mGuardData.mSessionKey[18] = 0;
    mGuardData.mSessionKey[19] = 0;
    mGuardData.mSessionKey[20] = 0;
    mGuardData.mSessionKey[21] = 0;
    mGuardData.mSessionKey[22] = 0;
    mGuardData.mSessionKey[23] = 0;
    mGuardData.mSessionKey[8] = 0;
    mGuardData.mSessionKey[9] = 0;
    mGuardData.mSessionKey[10] = 0;
    mGuardData.mSessionKey[11] = 0;
    mGuardData.mSessionKey[12] = 0;
    mGuardData.mSessionKey[13] = 0;
    mGuardData.mSessionKey[14] = 0;
    mGuardData.mSessionKey[15] = 0;
    this->cSeedServerConnection::disconnect(aNextStatus);
}

__attribute__((weak)) void cSeedGameSvConnection::onConnected(bool result) {
    DDON_STUB("cSeedGameSvConnection::onConnected")
    /* stub */
}

void cSeedGameSvConnection::onDisconnectedByPeer(s32 aMtNetError) {
    mpManager->onConnectionClosed(0);
}

void cSeedGameSvConnection::onSocketError(s32 aMtNetError) {
    mpManager->onConnectionClosed(aMtNetError);
}

void cSeedGameSvConnection::onHandshakeDone(bool result) {
    this->cSeedServerConnection::onHandshakeDone(result);
}

__attribute__((weak)) void cSeedGameSvConnection::partyPawnContextNoticeCommon(const CContextBase& base, const CContextPlayerInfo& pl, const CContextPawnInfo& pawn, const CEditInfo& edit) {
    DDON_STUB("cSeedGameSvConnection::partyPawnContextNoticeCommon")
    /* stub */
}

u32 cSeedGameSvConnection::getHandShakeSendCommandNo() {
    return 485;
}

u32 cSeedGameSvConnection::getHandShakeRecvCommandNo() {
    return 688;
}

u32 cSeedGameSvConnection::getLogoutRecvCommandNo() {
    return 3;
}

bool cSeedGameSvConnection::isCarryOver(u32 command) {
    return command == 68;
}

__attribute__((weak)) u32 cSeedGameSvConnection::calcWeather(s64 realTime) {
    DDON_STUB("cSeedGameSvConnection::calcWeather")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_NONE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PING_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PING_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOGIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOGIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOGOUT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOGOUT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LOGIN_ANNOUNCEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MOVE_IN_SERVER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MOVE_IN_SERVER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MOVE_OUT_SERVER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MOVE_OUT_SERVER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRITICAL_ERROR_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRITICAL_ERROR_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SERVER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SERVER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GAME_SETTING_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GAME_SETTING_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REAL_TIME_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REAL_TIME_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DECIDE_CHARACTER_ID_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DECIDE_CHARACTER_ID_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOBBY_JOIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOBBY_JOIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USER_LIST_JOIN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USER_LIST_JOIN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOBBY_LEAVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOBBY_LEAVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USER_LIST_LEAVE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USER_LIST_LEAVE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SESSION_STATUS_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SESSION_STATUS_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOBBY_CHAT_MSG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOBBY_CHAT_MSG_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_TELL_MSG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SEND_TELL_MSG_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_TELL_MSG_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOBBY_CHAT_MSG_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOBBY_CHAT_MSG_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOBBY_DATA_MSG_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOBBY_DATA_MSG_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_USER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_USER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USER_LIST_MAX_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USER_LIST_MAX_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RESERVE_SERVER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RESERVE_SERVER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_CREATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_CREATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CHARACTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CHARACTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_FAIL_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_FAIL_NTC")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_SUCCESS_NTC(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CANCEL_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_CANCEL_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_REFUSE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_REFUSE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_PREPARE_ACCEPT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ENTRY_CANCEL_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ACCEPT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_ACCEPT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_JOIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_JOIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_JOIN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_JOIN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_GET_CONTENT_NUMBER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_LEAVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_LEAVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_LEAVE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_LEAVE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SESSION_STATUS_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_KICK_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_KICK_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_KICK_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_KICK_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_LOST_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_LOST_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_BREAKUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_BREAKUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_BREAKUP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_BREAKUP_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_LEADER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_LEADER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_LEADER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_LEADER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_HOST_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_CHANGE_HOST_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_SEARCH_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_SEARCH_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SET_VALUE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SET_VALUE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_MEMBER_SET_VALUE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_QUEST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_CANCEL_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_CANCEL_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_ENTRY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_ENTRY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_REGISTER_QUEST_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_READY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_READY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_ENTRY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_ENTRY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_UNREADY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUICK_PARTY_UNREADY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CREATE_MYPAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CREATE_MYPAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DELETE_MYPAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DELETE_MYPAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MYPAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MYPAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MYPAWN_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MYPAWN_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_LIST_BY_CHARACTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REGISTERED_PAWN_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RENT_REGISTERED_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RENT_REGISTERED_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RENTED_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RENTED_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RENTED_PAWN_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RENTED_PAWN_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RETURN_RENTED_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RETURN_RENTED_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PAWN_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PAWN_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_PROFILE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_PROFILE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_HISTORY_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_HISTORY_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_TOTAL_SCORE_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_ORB_DEVOTE_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_MYPAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_MYPAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_RENTED_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_PAWN_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOIN_PARTY_PAWN_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_FAVORITE_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_FAVORITE_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_FAVORITE_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_FAVORITE_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DELETE_FAVORITE_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DELETE_FAVORITE_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_OFFICIAL_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LEGEND_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LEGEND_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LOST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LOST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LOST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LOST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LOST_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LOST_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_POINT_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_POINT_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_GOLDEN_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOST_PAWN_WALLET_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RENTAL_PAWN_LOST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RENTAL_PAWN_LOST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RENTAL_PAWN_LOST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RENTAL_PAWN_LOST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_RENTAL_PAWN_ADVENTURE_COUNT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_REACTION_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_REACTION_LIST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_SHARE_RANGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_HISTORY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_HISTORY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_TOTAL_SCORE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_TOTAL_SCORE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_NORA_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_NORA_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_FREE_RENTAL_PAWN_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_BIN_SAVEDATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_CHARACTER_BIN_SAVEDATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USE_BAG_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USE_BAG_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USE_BAG_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USE_BAG_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CONSUME_STORAGE_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CONSUME_STORAGE_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_USE_JOB_ITEMS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_USE_JOB_ITEMS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_STORAGE_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_STORAGE_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_POST_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_POST_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MOVE_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MOVE_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EQUIP_BIND_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EQUIP_BIND_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_ADD_WALLET_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_SUB_WALLET_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_CONTENTS_RELEASE_ELEMENT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_QUEST_UNRELEASED_AREA_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASE_SET_QUEST_AREA_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_ENABLE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_ENABLE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_ENABLE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_MASTER_DATA_RELOAD_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LIGHT_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LIGHT_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_LIST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_LIST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_LIST_END_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_TUTORIAL_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LOT_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LOT_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_TIME_LIMITED_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_WORLD_MANAGE_QUEST_LIST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_END_CONTENTS_GROUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_END_CONTENTS_GROUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_SCHEDULE_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOIN_LOBBY_QUEST_INFO_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MAIN_QUEST_COMPLETE_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RECOMMENDED_QUEST_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_NEWS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_BONUS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_BONUS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_ORDER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_ORDER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_ORDER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_ORDER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_PROGRESS_WORK_SAVE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEADER_QUEST_PROGRESS_REQUEST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LIGHT_QUEST_GP_COMPLETE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHECK_QUEST_DISTRIBUTION_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_CANCEL_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_CANCEL_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_COMPLETE_FLAG_CLEAR_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_END_DISTRIBUTION_QUEST_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_COMPLETE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_COMPLETE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_DETAIL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_DETAIL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_COMPLETE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_COMPLETE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRIORITY_QUEST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRIORITY_QUEST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CANCEL_PRIORITY_QUEST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CANCEL_PRIORITY_QUEST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRIORITY_QUEST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRIORITY_QUEST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PRIORITY_QUEST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PRIORITY_QUEST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_QUEST_OPEN_DATE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_NOTICE")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_END_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_END_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_STATE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_WAR_SITUATION_LEVEL_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_ENTRY_CANCEL_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_START_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_START_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_TIME_GAIN_QUEST_PLAY_START_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_START_TIMER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_START_TIMER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_START_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_START_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_ADD_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_ADD_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_STOP_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_STOP_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_RESTART_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_RESTART_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_TIMEUP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_TIMEUP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_ANSWER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_ANSWER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_INTERRUPT_RESULT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_FORCE_INTERRUPT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_END_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_END_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PLAY_END_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PLAY_END_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_START_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FORT_DEFENSE_PLAY_START_NOTICE")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_PLAY_START_NOTICE(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_BATTLE_SUCCESS_NOTICE(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_BATTLE_FAIL_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_PLAY_START_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_PLAY_START_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_END_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CYCLE_CONTENTS_PLAY_END_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_NOW_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CYCLE_CONTENTS_REWARD_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_REWARD_LIST_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_DUNGEON_REWARD_SELECT_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_PHASE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_PHASE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_LAYOUT_FLAG_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RECV_BINARY_MSG_ALL_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RECV_BINARY_MSG_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RECV_BINARY_MSG_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_QUEST_PARTY_BONUS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SEND_LEADER_WAIT_ORDER_QUEST_LIST_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_QUEST_LOG_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_QUEST_LOG_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_STAGE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_STAGE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_AREA_CHANGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_AREA_CHANGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_BREAK_REGION_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_BREAK_REGION_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ENEMY_SET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ENEMY_SET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_KILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_KILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_DIE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_DIE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_GROUP_DESTROY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_GROUP_DESTROY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_GROUP_RESET_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_GROUP_RESET_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_SUB_GROUP_APPEAR_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GATHERING_ENEMY_APPEAR_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_SET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_SET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GATHERING_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GATHERING_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GATHERING_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GATHERING_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_STAGE_BOSS_ANNIHILATE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_SET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_SET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_DROP_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_RAID_BOSS_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_RAID_BOSS_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_INFO_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_INFO_NOTICE")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_DAMAGE_NOTICE(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_RAID_BOSS_DEAD_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_POP_DROP_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_POP_DROP_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENEMY_REPOP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENEMY_REPOP_NOTICE")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_ENCOUNTER_PAWN_NOTICE(CPacket* pPacket) {
    nUserSession::CPacket_S2C_ENCOUNTER_PAWN_NOTICE packet;
    return packet.ReadPacket(pPacket) != 0;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_TRANING_ROOM_GET_ENEMY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_TRANING_ROOM_SET_ENEMY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_TRANING_ROOM_SET_ENEMY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OM_INSTANT_KEY_VALUE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OM_INSTANT_KEY_VALUE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_OM_INSTANT_KEY_VALUE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_Get_OM_INSTANT_KEY_VALUE_ALL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EXCHANGE_OM_INSTANT_KEY_VALUE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASE_WARP_POINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASE_WARP_POINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_WARP_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_WARP_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_WARP_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_WARP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_WARP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_FAVORITE_WARP_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FAVORITE_WARP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FAVORITE_WARP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REGISTER_FAVORITE_WARP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REGISTER_FAVORITE_WARP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEADER_WARP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEADER_WARP_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_WARP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_WARP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_WARP_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_WARP_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_AREA_WARP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_AREA_WARP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_UPDATE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_ONLINE_STATUS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_ONLINE_STATUS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_FRIEND_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_FRIEND_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_APPLY_FRIEND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_APPLY_FRIEND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_APPLY_FRIEND_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_APPLY_FRIEND_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_APPROVE_FRIEND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_APPROVE_FRIEND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_APPROVE_FRIEND_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_APPROVE_FRIEND_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REMOVE_FRIEND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REMOVE_FRIEND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REMOVE_FRIEND_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REMOVE_FRIEND_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REGISTER_FAVORITE_FRIEND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REGISTER_FAVORITE_FRIEND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CANCEL_FRIEND_APPLICATION_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CANCEL_FRIEND_APPLICATION_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CANCEL_FRIEND_APPLICATION_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RECENT_CHARACTER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RECENT_CHARACTER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_BLACK_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_BLACK_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ADD_BLACK_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ADD_BLACK_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REMOVE_BLACK_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REMOVE_BLACK_LIST_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_SEND_MSG_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_SEND_MSG_NTC(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_GET_MEMBER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_INVITE_CHARACTER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_LEAVE_CHARACTER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_KICK_CHARACTER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GROUP_CHAT_BREAKUP_GROUP_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_NORMAL_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ACQUIRABLE_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_NORMAL_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_NORMAL_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_NORMAL_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LEARN_PAWN_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LEARNED_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OFF_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OFF_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OFF_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OFF_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OFF_PAWN_SKILL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OFF_PAWN_SKILL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OFF_PAWN_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OFF_PAWN_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_SKILL_LIST_RES(CPacket* pPacket) {
    if (mpGetSetSkillListPacket != nullptr) {
        delete mpGetSetSkillListPacket;
        mpGetSetSkillListPacket = nullptr;
    }
    
    nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES& packet = *new (16u) nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES;
    auto* t2 = reinterpret_cast<unsigned char*>(&packet);
    auto& t3 = *reinterpret_cast<u16*>(t2 + 0x8);
    auto& t4 = *reinterpret_cast<s32*>(t2 + 0xc);
    auto& t5 = *reinterpret_cast<MtTypedArray<CDataSetAcquirementParam>*>(t2 + 0x10);
    auto& t6 = *reinterpret_cast<bool*>(t2 + 0x30);
    new (static_cast<void*>(&t5)) MtTypedArray<CDataSetAcquirementParam>;
    t6 = false;
    mpGetSetSkillListPacket = &packet;
    s32 tmpErr;
    
    if (nPacket::Read(*pPacket, t3)) {
        do {
            u16 t12;
            if (nPacket::Read(*pPacket, t4) && nPacket::Read(*pPacket, t5)) {
                t6 = true;
                t12 = t3;
                if (t12 == 0) {
                    tmpErr = t4;
                    break;
                }
            } else {
                t12 = t3;
                if (t12 == 0) {
                    if (mpGetSetSkillListPacket != nullptr) {
                        delete mpGetSetSkillListPacket;
                        mpGetSetSkillListPacket = nullptr;
                    }
                    return 0;
                }
            }
            tmpErr = t12;
        } while (false);
        cNetGameServer* t1 = mpManager;
        auto* t7 = reinterpret_cast<unsigned char*>(t1);
        auto* t8 = reinterpret_cast<nError::ERROR_CODE*>(t7 + 0x8d4);
        auto* t9 = reinterpret_cast<sNetworkExt::NET_STAT*>(t7 + 0x8);
        auto* t10 = reinterpret_cast<bool*>(t7 + 0x1a70);
        auto* t11 = reinterpret_cast<bool*>(t7 + 0x1ca3);
        t8[cNetGameServer::COM_GET_SET_SKILL_LIST] = static_cast<nError::ERROR_CODE>(tmpErr);
        if (tmpErr == 0) {
            t9[cNetGameServer::COM_GET_SET_SKILL_LIST] = sNetworkExt::NET_STAT_SUCCESS;
        } else {
            t9[cNetGameServer::COM_GET_SET_SKILL_LIST] = sNetworkExt::NET_STAT_ERROR;
            if (!t10[cNetGameServer::COM_GET_SET_SKILL_LIST]) {
                if (t11[cNetGameServer::COM_GET_SET_SKILL_LIST]) {
                    t11[cNetGameServer::COM_GET_SET_SKILL_LIST] = false;
                } else {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
                }
            }
        }
        t11[cNetGameServer::COM_GET_SET_SKILL_LIST] = false;
        return 1;
    }
    if (mpGetSetSkillListPacket != nullptr) {
        delete mpGetSetSkillListPacket;
        mpGetSetSkillListPacket = nullptr;
    }
    return 0;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CURRENT_SET_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CURRENT_SET_ABILITY_LIST_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_CURRENT_SET_SKILL_LIST_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_CURRENT_SET_ABILITY_LIST_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_SKILL_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_SKILL_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REGISTER_PRESET_ABILITY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REGISTER_PRESET_ABILITY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_NAME_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_NAME_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PRESET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PRESET_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PRESET_ABILITY_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ABILITY_COST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ABILITY_COST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_ABILITY_COST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_ABILITY_COST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACQUIREMENT_LEARN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACQUIREMENT_LEARN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_NORMAL_SKILL_LEARN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_NORMAL_SKILL_LEARN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CUSTOM_SKILL_SET_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CUSTOM_SKILL_SET_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ABILITY_SET_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ABILITY_SET_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_NORMAL_SKILL_LEARN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_CUSTOM_SKILL_SET_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_ABILITY_SET_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_ABILITY_SET_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_ABILITY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PRESET_PAWN_ABILITY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SHOP_GOODS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SHOP_GOODS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BUY_SHOP_GOODS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BUY_SHOP_GOODS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SELL_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SELL_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_STAY_PRICE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_STAY_PRICE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAY_INN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAY_INN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PENALTY_HEAL_STAY_PRICE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAY_PENALTY_HEAL_INN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAY_PENALTY_HEAL_INN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_MASTER_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_MASTER_INFO_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_REWARD_INFO_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_SUPPLY_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_SUPPLY_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_SUPPLY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_SUPPLY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_POINT_DEBUG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_POINT_DEBUG_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_RELEASE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_RELEASE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LEADER_AREA_RELEASE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_QUEST_HINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BUY_AREA_QUEST_HINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BUY_AREA_QUEST_HINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SPOT_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SPOT_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AREA_BASE_INFO_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AREA_BASE_INFO_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_AREA_POINT_UP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_AREA_POINT_UP_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_READY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_AREA_RANK_UP_READY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_JOB_MASTER_ORDER_PROGRESS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REPORT_JOB_ORDER_PROGRESS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACTIVATE_JOB_ORDER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACTIVATE_JOB_ORDER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOB_ORDER_COMPLETE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOB_ORDER_COMPLETE_NTC")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_ADD_JOB_ORDER_PROGRESS_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ALL_ORB_ELEMENT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RELEASE_ORB_ELEMENT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASE_ORB_ELEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASE_ORB_ELEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASE_PAWN_ORB_ELEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ORB_GAIN_EXTEND_PARAM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GAIN_CHARACTER_PARAM_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GAIN_CHARACTER_PARAM_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GAIN_PAWN_PARAM_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GAIN_PAWN_PARAM_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EXTEND_ITEM_SLOT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXTEND_EQUIP_SLOT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EXTEND_EQUIP_SLOT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EXTEND_MAIN_PAWN_SLOT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EXTEND_SUPPORT_PAWN_SLOT_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_PROFILE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MY_CHARACTER_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MY_CHARACTER_PROFILE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_AVAILABLE_BACKGROUND_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_STATUS_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_STATUS_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_SKILL_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_HISTORY_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_ACHIEVEMENT_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_ORB_DEVOTE_INFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_BINARY_STATUS_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_ARISEN_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_ARISEN_PROFILE_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ARISEN_PROFILE_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PROFILE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_PAWN_PROFILE_COMMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_ARISEN_PROFILE_SHARE_RANGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_RETURN_LOCATION_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_RETURN_LOCATION_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_PROGRESS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_COMPLETE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_COMPLETE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_RECEIVABLE_REWARD_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ACHIEVEMENT_REWARD_RECEIVE_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_EVENT_ACHIEVEMENT_LIST_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_EVENT_ACHIEVEMENT_CATEGORY_LIST_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_INSTANT_KEY_VALUE_UL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_INSTANT_KEY_VALUE_UL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_INSTANT_KEY_VALUE_STR_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_INSTANT_KEY_VALUE_STR_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_INSTANCE_AREA_RESET_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_INSTANCE_AREA_RESET_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GP_DETAIL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GP_DETAIL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_GP_PERIOD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_GP_PERIOD_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CAP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CAP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CAP_TO_GP_CHANGE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CAP_TO_GP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CAP_TO_GP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COG_GET_ID_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COG_GET_ID_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_GET_TYPE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_BUY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_DISPLAY_BUY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_COURSE_LINEUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_ITEM_LINEUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_PAWN_LINEUP_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_PAWN_VOICE_LINEUP_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_PICKUP_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_BUY_HISTORY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_AVAILABLE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_VALID_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_VALID_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_USE_FROM_AVAILABLE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_START_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_START_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_EXTEND_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_EXTEND_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_END_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_END_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_VERSION_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_GET_VERSION_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_START_PARTY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_START_PARTY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_END_PARTY_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_COURSE_END_PARTY_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_GET_VOICE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_GET_GP_PRICE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_EDIT_GET_GP_PRICE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_CAN_BUY_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_EXP_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_MEMBER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_JOB_LEVEL_UP_OTHER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_EXP_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_EXP_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_LEVEL_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_JOB_LEVEL_UP_MEMBER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_JOB_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_JOB_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PLAY_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PLAY_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHARACTER_EQUIP_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_STORAGE_EQUIP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_EQUIP_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PAWN_EQUIP_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_STORAGE_EQUIP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_LOBBY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_CHARACTER_EQUIP_JOB_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_EQUIP_JOB_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_HEAD_ARMOR_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_CHARACTER_LANTERN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_HIDE_PAWN_LANTERN_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE(CPacket* pPacket) {
    nUserSession::CPacket_S2C_UPDATE_EQUIP_HIDE_NOTICE packet;
    if (packet.ReadPacket(pPacket) != 0) {
        sItemManager::getInstance()->updateHideEquip(static_cast<void*>(&packet), 3u, 0u);
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_EQUIP_PRESET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_EQUIP_PRESET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_PRESET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_PRESET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_PRESET_NAME_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_LIST_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REWARD_BOX_LIST_NUM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REWARD_BOX_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_NUM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DELIVER_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DELIVER_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DELIVER_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DELIVER_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DECIDE_DELIVERY_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DECIDE_DELIVERY_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_QUEST_PROGRESS_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_QUEST_COMPLETE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_MAIN_QUEST_JUMP_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_MAIN_QUEST_JUMP_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_QUEST_RESET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_QUEST_RESET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_QUEST_RESET_ALL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_QUEST_RESET_ALL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_CYCLE_CONTENTS_POINT_UPLOAD_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_SET_QUEST_FLAG_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_GET_QUEST_FLAG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_GET_QUEST_FLAG_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_GET_QUEST_LAYOUT_FLAG_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_QUEST_COMPLETE_NUM_CHANGE_NOTICE(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_ENEMY_SET_PRESET_FIX_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PROGRESS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_CRAFT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_CRAFT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FINISH_CRAFT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FINISH_CRAFT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PRODUCT_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PRODUCT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_PRODUCT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CANCEL_CRAFT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CANCEL_CRAFT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_EQUIP_GRADE_UP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_EQUIP_GRADE_UP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_ATTACH_ELEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_ATTACH_ELEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_DETACH_ELEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_DETACH_ELEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_EQUIP_COLOR_CHANGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_EQUIP_COLOR_CHANGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRAFT_EXP_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRAFT_EXP_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRAFT_RANK_UP_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRAFT_RANK_UP_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRAFT_SKILL_UP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRAFT_SKILL_UP_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LIMIT_BREAK_RECIPE_RES(CPacket* pPacket) {
    return 1;
}

BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE(CPacket* pPacket) {
    nUserSession::CPacket_S2C_UPDATE_EQUIP_GRADE_NOTICE packet;
    return packet.ReadPacket(pPacket) != 0;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_ELEMENT_NOTICE")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE(CPacket* pPacket) {
    nUserSession::CPacket_S2C_UPDATE_EQUIP_COLOR_NOTICE packet;
    if (packet.ReadPacket(pPacket) != 0) {
        sItemManager::getInstance()->setEquipToServer(static_cast<void*>(&packet), 6u);
        return 1;
    } else {
        return 0;
    }
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_OBJECTIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_OBJECTIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_MATCHING_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_MATCHING_PROFILE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MATCHING_PROFILE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MATCHING_PROFILE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_MATCHING_PROFILE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_ITEM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_SHORTCUT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_SHORTCUT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SHORTCUT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SHORTCUT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_COMMUNICATION_SHORTCUT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_COMMUNICATION_SHORTCUT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_MESSAGE_SET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_MESSAGE_SET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_MESSAGE_SET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_MESSAGE_SET_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CAN_CREATE_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CREATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_CREATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_UPDATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_UPDATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MEMBER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MEMBER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_MEMBER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SEARCH_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SEARCH_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_REGISTER_JOIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_REGISTER_JOIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CANCEL_JOIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_CANCEL_JOIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CANCEL_JOIN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_CANCEL_JOIN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_JOIN_REQUESTED_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_JOIN_REQUEST_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_APPROVE_JOIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_APPROVE_JOIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_LEAVE_MEMBER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_LEAVE_MEMBER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_EXPEL_MEMBER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_EXPEL_MEMBER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_NEGOTIATE_MASTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_NEGOTIATE_MASTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SET_MEMBER_RANK_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SET_MEMBER_RANK_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MEMBER_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MEMBER_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_REGISTER_JOIN_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_REGISTER_JOIN_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_MEMBER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_MEMBER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_SELF_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_SELF_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_JOIN_DISAPPROVE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_LEAVE_MEMBER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_LEAVE_MEMBER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_NEGOTIATE_MASTER_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SET_MEMBER_RANK_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SET_MEMBER_RANK_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_UPDATE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_UPDATE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SETTING_UPDATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SETTING_UPDATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_ACCEPT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_INVITE_ACCEPT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_QUEST_CLEAR_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_QUEST_CLEAR_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_POINT_ADD_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_POINT_ADD_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_LEVEL_UP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_LEVEL_UP_NTC")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_UPDATE_COMMON_NTC(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_REGISTER_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_SEARCH_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_DISAPPROVE_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_CANCEL_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_MY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_APPROVE_INVITED_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_MY_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SCOUT_ENTRY_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_HISTORY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_GET_HISTORY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_GET_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_GET_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_RELEASE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_RELEASE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_SHOP_BUY_ITEM_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_BASE_RELEASE_STATE_UPDATE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANDOM_STAGE_GET_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANDOM_STAGE_GET_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANDOM_STAGE_CLEAR_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_JOB_CHANGE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_JOB_CHANGE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_JOB_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_JOB_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_JOB_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_JOB_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_JOB_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_JOB_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_JOB_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHANGE_PAWN_JOB_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_CREATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RECREATE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_ENTRY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_LEAVE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_CHANGE_MEMBER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_READY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_READY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_READY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_UNREADY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_RESERVE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_PARTY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_FORCE_START_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_MYSELF_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_TIMEOUT_TIMER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_LOCK_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INFO_CHANGE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INVITE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_ENTRY_BOARD_ITEM_INVITE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_LOBBY_PLAYER_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PLAYER_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_PLAYER_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ALL_PLAYER_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ALL_PLAYER_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_MYPAWN_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PARTY_RENTED_PAWN_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SET_CONTEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SET_CONTEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_CONTEXT_BASE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_CONTEXT_BASE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_CONTEXT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MASTER_CHANGE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MASTER_CHANGE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MASTER_INFO_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MASTER_INFO_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MASTER_THROW_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MASTER_THROW_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MASTER_THROW_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MASTER_THROW_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_LANTERN_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_LANTERN_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FINISH_LANTERN_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FINISH_LANTERN_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_LANTERN_OTHER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_LANTERN_OTHER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FINISH_LANTERN_OTHER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FINISH_LANTERN_OTHER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_DEATH_PENALTY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_DEATH_PENALTY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FINISH_DEATH_PENALTY_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FINISH_DEATH_PENALTY_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_START_DEATH_PENALTY_OTHER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_CHARACTER_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_EXHIBIT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_EXHIBIT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_RE_EXHIBIT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_RE_EXHIBIT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_CANCEL_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_CANCEL_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_PROCEEDS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_PROCEEDS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_PROCEEDS_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_PROCEEDS_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_RECEIVE_PROCEEDS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_TAX_PRICE_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_HEAD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_HEAD_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_FOOT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_LIST_FOOT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_TEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_GET_TEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_DELETE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_DELETE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_SEND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_SEND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MAIL_SEND_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MAIL_SEND_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_HEAD_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_LIST_FOOT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_TEXT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_DELETE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_DELETE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_SEND_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SYSTEM_MAIL_SEND_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANKING_BOARD_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANKING_BOARD_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_RANK_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_RANK_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_RANK_BY_QUEST_SCHEDULE_ID_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_CHARACTER_ID_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RANKING_DATA_CHARACTER_ID_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DEBUG_COMMAND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DEBUG_COMMAND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_TIME_UPDATE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_TIME_UPDATE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_WEATHER_UPDATE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_WEATHER_UPDATE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_WEATHER_FORECAST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_WEATHER_FORECAST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_POINT_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_POINT_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_GOLDEN_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_PENALTY_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_PENALTY_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_REVIVE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_REVIVE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_POINT_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_POINT_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_GOLDEN_REVIVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_GOLDEN_REVIVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_REVIVE_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_REVIVE_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REVIVE_CHARGEABLE_TIME_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARGE_REVIVE_POINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARGE_REVIVE_POINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_REVIVE_POINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_REVIVE_POINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_REVIVE_POINT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_REVIVE_POINT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GACHA_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GACHA_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GACHA_BUY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GACHA_BUY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_UNLOCKED_EDIT_PARTS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_UNLOCKED_PAWN_EDIT_PARTS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_CHARACTER_EDIT_PARAM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_PAWN_EDIT_PARAM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EDIT_PARAM_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_EDIT_PARAM_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_LOADING_GET_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_LOADING_GET_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GAME_SERVER_CERT_NOTICE(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GAME_SERVER_CERT_NOTICE")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLIENT_CHALLENGE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLIENT_CHALLENGE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_GET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_GET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_CHECK_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_CHECK_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_RECIEVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_RECIEVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_STAMP_BONUS_ADD_TOTAL_NUM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_NG_WORD_GET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_NG_WORD_GET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_REPORT_SITE_GET_ADDRESS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_REPORT_SITE_GET_ADDRESS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PHOTO_GET_AUTH_ADDRESS_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EVENT_CODE_INPUT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EVENT_CODE_INPUT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_URL_GET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_URL_GET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DLC_GET_BOUGHT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DLC_GET_BOUGHT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DLC_USE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DLC_USE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_DLC_GET_HISTORY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_DLC_GET_HISTORY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COG_LOGIN_SKIP_FLAG_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COG_LOGIN_SKIP_FLAG_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COG_LOGIN_SKIP_DISABLE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COG_GET_SESSION_KEY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COG_GET_SESSION_KEY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_COMMUNITY_CHARACTER_STATUS_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GAME_TIME_GET_BASEINFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GAME_TIME_GET_BASEINFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GAME_TIME_BASEINFO_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GAME_TIME_BASEINFO_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_WEATHER_LOOP_SCHEDULE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MOON_LOOP_SCHEDULE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MOON_LOOP_SCHEDULE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EJECTION_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_EJECTION_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SUPPORT_POINT_GET_RATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SUPPORT_POINT_GET_RATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SUPPORT_POINT_USE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SUPPORT_POINT_USE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_SORTDATA_BIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_SORTDATA_BIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_ITEM_SORTDATA_BIN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_ITEM_SORTDATA_BIN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_SCREEN_SHOT_CATEGORY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_STORAGE_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ITEM_STORAGE_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_DISPEL_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_DISPEL_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_EXCHANGE_DISPEL_ITEM_RES(CPacket* pPacket) {
    if (mpExchangeDispelItem != nullptr) {
        delete mpExchangeDispelItem;
        mpExchangeDispelItem = nullptr;
    }
    
    nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES& packet = *new (16u) nUserSession::CPacket_S2C_EXCHANGE_DISPEL_ITEM_RES;
    auto* t2 = reinterpret_cast<unsigned char*>(&packet);
    auto& t3 = *reinterpret_cast<u16*>(t2 + 0x8);
    auto& t4 = *reinterpret_cast<s32*>(t2 + 0xc);
    auto& t5 = *reinterpret_cast<MtTypedArray<CDataDispelResultInfo>*>(t2 + 0x10);
    auto& t6 = *reinterpret_cast<bool*>(t2 + 0x30);
    new (static_cast<void*>(&t5)) MtTypedArray<CDataDispelResultInfo>;
    t6 = false;
    mpExchangeDispelItem = &packet;
    s32 tmpErr;
    
    if (nPacket::Read(*pPacket, t3)) {
        do {
            u16 t12;
            if (nPacket::Read(*pPacket, t4) && nPacket::Read(*pPacket, t5)) {
                t6 = true;
                t12 = t3;
                if (t12 == 0) {
                    tmpErr = t4;
                    break;
                }
            } else {
                t12 = t3;
                if (t12 == 0) {
                    if (mpExchangeDispelItem != nullptr) {
                        delete mpExchangeDispelItem;
                        mpExchangeDispelItem = nullptr;
                    }
                    return 0;
                }
            }
            tmpErr = t12;
        } while (false);
        cNetGameServer* t1 = mpManager;
        auto* t7 = reinterpret_cast<unsigned char*>(t1);
        auto* t8 = reinterpret_cast<nError::ERROR_CODE*>(t7 + 0x8d4);
        auto* t9 = reinterpret_cast<sNetworkExt::NET_STAT*>(t7 + 0x8);
        auto* t10 = reinterpret_cast<bool*>(t7 + 0x1a70);
        auto* t11 = reinterpret_cast<bool*>(t7 + 0x1ca3);
        t8[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM] = static_cast<nError::ERROR_CODE>(tmpErr);
        if (tmpErr == 0) {
            t9[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM] = sNetworkExt::NET_STAT_SUCCESS;
        } else {
            t9[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM] = sNetworkExt::NET_STAT_ERROR;
            if (!t10[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM]) {
                if (t11[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM]) {
                    t11[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM] = false;
                } else {
                    static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(tmpErr);
                }
            }
        }
        t11[cNetGameServer::COM_EXCHANGE_DISPEL_ITEM] = false;
        return 1;
    }
    if (mpExchangeDispelItem != nullptr) {
        delete mpExchangeDispelItem;
        mpExchangeDispelItem = nullptr;
    }
    return 0;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_NETCAFE_ERROR_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_NETCAFE_ERROR_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RESET_JOBPOINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RESET_JOBPOINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RESET_CRAFTPOINT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RESET_CRAFTPOINT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CHEAT_INFO_REQ(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CHEAT_INFO_REQ")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_SETTING_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_SETTING_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRAFT_TIME_SAVE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRAFT_TIME_SAVE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_NORA_PAWN_DATA_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_NORA_PAWN_DATA_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_IR_COLLECTION_VALUE_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CHARACTER_SEARCH_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CHARACTER_SEARCH_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MY_ROOM_RELEASE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MY_ROOM_RELEASE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FURNITURE_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FURNITURE_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_FURNITURE_LAYOUT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_FURNITURE_LAYOUT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_MY_ROOM_BGM_UPDATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_MY_ROOM_BGM_UPDATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASED_CRAFT_RECIPE_LIST_GET_RES")
    return {};
}

BOOL cSeedGameSvConnection::OnPacket_S2C_OTHER_ROOM_LAYOUT_GET_RES(CPacket* pPacket) {
    return 1;
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTNER_PAWN_SET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTNER_PAWN_SET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASED_EDIT_PARTS_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASED_EMOTION_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASED_EMOTION_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASED_PAWN_TALK_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_REWARD_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_REWARD_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PRESENT_FOR_PARTNER_PAWN_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_UP_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_LIKABILITY_UP_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_RECIPE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_RECIPE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_RECIPE_DESIGNATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_GRADEUP_RECIPE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_JOB_ORB_TREE_STATUS_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_ALL_JOB_ORB_ELEMENT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_RELEASE_JOB_ORB_ELEMENT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CAPLINK_ACHIEVE_REWARD_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SWITCH_STORAGE_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SWITCH_STORAGE_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_OPEN_UI_NTC(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_OPEN_UI_NTC")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_SERVER_UI_COMMAND_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_SERVER_UI_COMMAND_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_DISPEL_ITEM_SETTING_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_DISPEL_ITEM_SETTING_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_BUY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_BUY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_RESET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_RESET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_DRAW_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_BOX_GACHA_DRAW_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_CRAFT_LOCKED_ELEMENT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CONCIERGE_UPDATE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_CONCIERGE_UPDATE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_CONCIERGE_GET_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_PARTNER_PAWN_LIST_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CLAN_PARTNER_PAWN_DATA_GET_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_CRAFT_SKILL_ANALYZE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_CRAFT_SKILL_ANALYZE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_SALLY_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_MY_SALLY_INFO_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_SALLY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_SALLY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_SALLY_REWARD_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_CANCEL_SALLY_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_EXP_MODE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_EXP_MODE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_UPDATE_EXP_MODE_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_UPDATE_EXP_MODE_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_GET_PLAY_POINT_LIST_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_GET_PLAY_POINT_LIST_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOB_VALUE_SHOP_GET_LINEUP_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::OnPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES(CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::OnPacket_S2C_JOB_VALUE_SHOP_BUY_ITEM_RES")
    return {};
}

__attribute__((weak)) BOOL cSeedGameSvConnection::callOnPacketFunc(u32 index, CPacket* pPacket) {
    DDON_STUB("cSeedGameSvConnection::callOnPacketFunc")
    return {};
}

u32 cSeedGameSvConnection::getOnPacketFuncNum() {
    return 781;
}

s32 cSeedGameSvConnection::Send_C2S_PING_REQ(const MtTypedArray<CDataCheatInfo>& in_Info) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(1)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Info) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_LOGOUT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(3)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LOGIN_ANNOUNCEMENT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(4)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_MOVE_OUT_SERVER_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(6)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SERVER_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(7)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_GAME_SETTING_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(8)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_WORLD_INFO_REQ(u32 in_WorldID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(9)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_WorldID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_WORLD_INFO_REQ(u32 in_WorldID, const CWorldInfo& in_WorldInfo) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SET_WORLD_INFO_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_REAL_TIME_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(11)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DECIDE_CHARACTER_ID_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(12)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_LOBBY_JOIN_REQ(u32 in_CharacterID, u32 in_UserListMaxNum) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(13)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    if (nPacket::Write(sendPacket, in_UserListMaxNum) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOBBY_LEAVE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(14)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOBBY_DATA_MSG_REQ(u8 in_Type, u32 in_CharacterID, const MtMemoryStream& in_Data) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_LOBBY_DATA_MSG_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_CREATE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(21)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_INVITE_CHARACTER_REQ(u32 in_CharacterId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(23)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_INVITE_CANCEL_REQ(u16 in_ServerId, u32 in_PartyId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(24)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ServerId) != 0) {
                    if (nPacket::Write(sendPacket, in_PartyId) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_INVITE_REFUSE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(25)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_INVITE_PREPARE_ACCEPT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(26)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_INVITE_ENTRY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(27)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_PARTY_JOIN_REQ(u32 in_PartyId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(29)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PartyId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_LEAVE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(31)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_MEMBER_KICK_REQ(u8 in_MemberIndex) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(32)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_MemberIndex) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_BREAKUP_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(33)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_CHANGE_LEADER_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(34)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_MEMBER_SET_VALUE_REQ(u8 in_Index, u8 in_Value) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(36)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Index) != 0) {
                    if (nPacket::Write(sendPacket, in_Value) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_QUICK_PARTY_REGISTER_QUEST_REQ(u32 in_QuestScheduleId, const CQuickPartyMatching& in_QuickPartyMatching) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(38)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    if (nPacket::Write(sendPacket, in_QuickPartyMatching.m_unParam1) != 0) {
                        if (nPacket::Write(sendPacket, in_QuickPartyMatching.m_unParam2) != 0) {
                            if (nPacket::Write(sendPacket, in_QuickPartyMatching.m_bIsJobBalance) != 0) {
                                if (nPacket::Write(sendPacket, in_QuickPartyMatching.m_bIsLevelBalance) != 0) {
                                    if (nPacket::Write(sendPacket, in_QuickPartyMatching.m_bIsLeader) != 0) {
                                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUICK_PARTY_CANCEL_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(39)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUICK_PARTY_ENTRY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(40)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUICK_PARTY_REFUSE_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(41)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CREATE_MYPAWN_REQ(u8 in_SlotNo, const CPawnInfo& in_PawnInfo) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_CREATE_MYPAWN_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DELETE_MYPAWN_REQ(u8 in_SlotNo, b8 in_IsKeepEquip) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(43)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    if (nPacket::Write(sendPacket, in_IsKeepEquip) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_MYPAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(44)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_MYPAWN_DATA_REQ(u8 in_SlotNo, s32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(45)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_REGISTERED_PAWN_LIST_REQ(const CPawnSearchParameter& in_SearchParam) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(46)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI24CDataPawnSearchParameterEEiR7CPacketRKT_(sendPacket, in_SearchParam) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_REGISTERED_PAWN_DATA_REQ(s32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(48)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RENTED_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(50)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_RENTED_PAWN_DATA_REQ(u8 in_SlotNo, s32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(51)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_RETURN_RENTED_PAWN_REQ(u8 in_SlotNo, const MtTypedArray<CDataPawnFeedback>& in_PawnFeedbackList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(52)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    if (nPacket::Write(sendPacket, in_PawnFeedbackList) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_JOIN_PARTY_MYPAWN_REQ(u8 in_SlotNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(54)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_JOIN_PARTY_RENTED_PAWN_REQ(u8 in_SlotNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(55)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_FAVORITE_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(56)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_FAVORITE_PAWN_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(57)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DELETE_FAVORITE_PAWN_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(58)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_OFFICIAL_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(59)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LEGEND_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(60)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_LOST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(61)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LOST_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(62)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOST_PAWN_REVIVE_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(63)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOST_PAWN_POINT_REVIVE_REQ(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(64)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOST_PAWN_GOLDEN_REVIVE_REQ(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(65)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RENTAL_PAWN_LOST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(67)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_PAWN_SHARE_RANGE_REQ(u32 in_PawnID, u8 in_ShareRange) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(69)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_ShareRange) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_HISTORY_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(70)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_TOTAL_SCORE_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(71)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_NORA_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(72)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_FREE_RENTAL_PAWN_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(73)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ(const u8(&in_Bin)[1024]) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SET_CHARACTER_BIN_SAVEDATA_REQ")
    return {};
}

s32 cSeedGameSvConnection::Send_C2S_USE_BAG_ITEM_REQ(const char* in_strUID, u32 in_Num) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(76)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_strUID) != 0) {
                    if (nPacket::Write(sendPacket, in_Num) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_USE_JOB_ITEMS_REQ(const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_USE_JOB_ITEMS_REQ")
    return {};
}

s32 cSeedGameSvConnection::Send_C2S_CONSUME_STORAGE_ITEM_REQ(const MtTypedArray<CDataStorageItemUIDList>& in_ConsumeItemList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(79)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ConsumeItemList) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_POST_ITEM_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(80)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LIGHT_QUEST_LIST_REQ(u32 in_BaseID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(82)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BaseID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SET_QUEST_LIST_REQ(u32 in_DistributeID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(83)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_DistributeID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_MAIN_QUEST_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(84)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_TUTORIAL_QUEST_LIST_REQ(u32 in_StageNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(85)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_StageNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LOT_QUEST_LIST_REQ(u32 in_LotQuestType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(86)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_LotQuestType) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_TIME_LIMITED_QUEST_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(87)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_WORLD_MANAGE_QUEST_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(88)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_END_CONTENTS_GROUP_REQ(u32 in_GroupID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(89)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GroupID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_QUEST_SCHEDULE_INFO_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(90)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_MAIN_QUEST_COMPLETE_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(91)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RECOMMENDED_QUEST_INFO_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(92)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SET_QUEST_INFO_LIST_REQ(u32 in_DistributeID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(93)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_DistributeID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_NEWS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(94)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_BONUS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(95)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUEST_ORDER_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(96)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LIGHT_QUEST_GP_COMPLETE_REQ(u32 in_BaseID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(99)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BaseID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHECK_QUEST_DISTRIBUTION_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(100)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUEST_CANCEL_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(101)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_END_DISTRIBUTION_QUEST_CANCEL_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(102)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUEST_COMPLETE_FLAG_CLEAR_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(103)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_QUEST_DETAIL_LIST_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(104)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_QUEST_COMPLETE_LIST_REQ(u8 in_QuestType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(105)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestType) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_PRIORITY_QUEST_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(106)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CANCEL_PRIORITY_QUEST_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(107)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PRIORITY_QUEST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(108)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SET_QUEST_OPEN_DATE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(109)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_QUEST_LAYOUT_FLAG_REQ(u32 in_FlagNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(110)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_FlagNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_STATE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(111)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_SITUATION_INFO_LIST_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(112)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_ENTRY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(113)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_ENTRY_CANCEL_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(114)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_START_REQ(u32 in_QuestScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(115)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_START_TIMER_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(116)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_INTERRUPT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(117)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_INTERRUPT_ANSWER_REQ(b8 in_IsInterrupt) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(118)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_IsInterrupt) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PLAY_END_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(119)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CYCLE_CONTENTS_PLAY_START_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(120)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CYCLE_CONTENTS_PLAY_END_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(121)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_POINT_LIST_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(122)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_NOW_POINT_LIST_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(123)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_BORDER_REWARD_LIST_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(124)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CYCLE_CONTENTS_RANKING_REWARD_LIST_REQ(u32 in_CycleContentsScheduleId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(125)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CycleContentsScheduleId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SEND_BINARY_MSG_ALL_NOTICE(const MtMemoryStream& in_Data) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SEND_BINARY_MSG_ALL_NOTICE")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SEND_BINARY_MSG_NOTICE(const MtTypedArray<CDataCommonU32>& in_CharacterIDList, const MtMemoryStream& in_Data) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SEND_BINARY_MSG_NOTICE")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_INFO_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(131)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_QUEST_PARTY_BONUS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(132)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ(const MtTypedArray<CDataOrderConditionInfo>& in_OrderConditionInfoList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SEND_LEADER_QUEST_ORDER_CONDITION_INFO_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PRT_READY_SET_RETURN_SESSION(b8 in_IsReturnSession) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(135)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_IsReturnSession) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_QUEST_LOG_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(136)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_STAGE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(137)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_AREA_CHANGE_REQ(u32 in_StageId, u32 in_JumpType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(138)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_StageId) != 0) {
                    if (nPacket::Write(sendPacket, in_JumpType) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_TRANING_ROOM_GET_ENEMY_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(152)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_TRANING_ROOM_SET_ENEMY_REQ(u32 in_ID, u32 in_LV) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(153)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ID) != 0) {
                    if (nPacket::Write(sendPacket, in_LV) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_OM_INSTANT_KEY_VALUE_REQ(const COmData& in_Data) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(155)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Data.m_ulKey) != 0) {
                    if (nPacket::Write(sendPacket, in_Data.m_ulValue) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_OM_INSTANT_KEY_VALUE_ALL_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(157)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_EXCHANGE_OM_INSTANT_KEY_VALUE_REQ(const COmData& in_Data) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(158)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Data.m_ulKey) != 0) {
                    if (nPacket::Write(sendPacket, in_Data.m_ulValue) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RELEASE_WARP_POINT_REQ(u32 in_WarpPointID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(159)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_WarpPointID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RELEASE_WARP_POINT_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(160)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_WARP_POINT_LIST_REQ(u32 in_CurrentPointID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(161)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CurrentPointID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_FAVORITE_WARP_POINT_LIST_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(163)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REGISTER_FAVORITE_WARP_REQ(u32 in_SlotNo, u32 in_WarpPointID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(165)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    if (nPacket::Write(sendPacket, in_WarpPointID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTY_WARP_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(166)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_WARP_POINT_LIST_REQ(u32 in_CurrentAreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(167)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CurrentAreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_WARP_END_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(169)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_SET_ONLINE_STATUS_REQ(u8 in_StatusID, b8 in_IsSaveSetting) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(170)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_StatusID) != 0) {
                    if (nPacket::Write(sendPacket, in_IsSaveSetting) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_EVENT_START_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(171)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_EVENT_END_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(172)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_FRIEND_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(173)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_APPLY_FRIEND_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(174)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_APPROVE_FRIEND_REQ(u32 in_CharacterID, u8 in_IsApproved) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(175)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    if (nPacket::Write(sendPacket, in_IsApproved) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REMOVE_FRIEND_REQ(u32 in_FriendNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(176)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_FriendNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REGISTER_FAVORITE_FRIEND_REQ(u32 in_FriendNo, b8 in_IsFavorite) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(177)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_FriendNo) != 0) {
                    if (nPacket::Write(sendPacket, in_IsFavorite) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CANCEL_FRIEND_APPLICATION_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(178)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RECENT_CHARACTER_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(179)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_BLACK_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(180)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ADD_BLACK_LIST_REQ(const CCommunityCharacterBaseInfo& in_CharacterInfo) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_ADD_BLACK_LIST_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REMOVE_BLACK_LIST_REQ(u32 in_CharacterId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(182)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GROUP_CHAT_GET_MEMBER_LIST_REQ(u64 in_GroupID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(183)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GroupID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GROUP_CHAT_INVITE_CHARACTER_REQ(u64 in_GroupID, u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(184)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GroupID) != 0) {
                    if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GROUP_CHAT_LEAVE_CHARACTER_REQ(u64 in_GroupID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(185)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GroupID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GROUP_CHAT_KICK_CHARACTER_REQ(u64 in_GroupID, u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(186)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GroupID) != 0) {
                    if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_ACQUIRABLE_SKILL_LIST_REQ(u8 in_Job) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(188)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Job) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_ACQUIRABLE_ABILITY_LIST_REQ(u8 in_Job) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(189)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Job) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LEARN_NORMAL_SKILL_REQ(u8 in_Job, u32 in_SkillNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(190)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Job) != 0) {
                    if (nPacket::Write(sendPacket, in_SkillNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LEARNED_NORMAL_SKILL_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(196)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LEARNED_SKILL_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(197)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LEARNED_ABILITY_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(198)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(199)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_LEARNED_SKILL_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(200)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_LEARNED_ABILITY_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(201)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_OFF_SKILL_REQ(u8 in_Job, u8 in_SlotNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(206)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Job) != 0) {
                    if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_OFF_ABILITY_REQ(u8 in_SlotNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(207)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_OFF_PAWN_ABILITY_REQ(u32 in_PawnID, u8 in_SlotNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(209)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_SlotNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SET_SKILL_LIST_REQ(u8 in_Job) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(210)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Job) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SET_ABILITY_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(211)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_SET_SKILL_LIST_REQ(u32 in_PawnID, u8 in_Job) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(212)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_Job) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_SET_ABILITY_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(213)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CURRENT_SET_SKILL_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(214)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RELEASE_SKILL_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(218)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RELEASE_ABILITY_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(219)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REGISTER_PRESET_ABILITY_REQ(u32 in_PawnID, u8 in_PresetNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(220)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_PresetNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_PRESET_ABILITY_NAME_REQ(u8 in_PresetNo, const char* in_strPresetName) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(221)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PresetNo) != 0) {
                    if (nPacket::Write(sendPacket, in_strPresetName) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PRESET_ABILITY_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(222)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_PRESET_ABILITY_LIST_REQ(u32 in_PawnID, u8 in_PresetNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(223)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_PresetNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_ABILITY_COST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(225)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_ABILITY_COST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(226)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SHOP_GOODS_LIST_REQ(u32 in_ShopID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(227)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ShopID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_SELL_ITEM_REQ(const MtTypedArray<CDataStorageItemUIDList>& in_SellItemList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(229)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SellItemList) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_STAY_PRICE_REQ(u32 in_InnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(230)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_InnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_HP_RECOVERY_COMPLETE_NOTICE() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(232)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(235)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_MASTER_INFO_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(237)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_AREA_RANK_UP_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(239)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_SUPPLY_INFO_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(240)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_LEADER_AREA_RELEASE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(245)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_QUEST_HINT_LIST_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(246)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BUY_AREA_QUEST_HINT_REQ(u32 in_AreaID, u32 in_QuestScheduleID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(247)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    if (nPacket::Write(sendPacket, in_QuestScheduleID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SPOT_INFO_LIST_REQ(u32 in_AreaID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(248)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AREA_BASE_INFO_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(249)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_JOB_MASTER_ORDER_PROGRESS_REQ(u8 in_JobID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(250)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_JobID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REPORT_JOB_ORDER_PROGRESS_REQ(u8 in_JobID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(251)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_JobID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RELEASE_ORB_ELEMENT_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(255)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RELEASE_ORB_ELEMENT_REQ(u32 in_ElementID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(256)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ElementID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_RELEASE_ORB_ELEMENT_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(257)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RELEASE_PAWN_ORB_ELEMENT_REQ(u32 in_PawnID, u32 in_ElementID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(258)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_ElementID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_ORB_GAIN_EXTEND_PARAM_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(259)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CHARACTER_PROFILE_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(260)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_MY_CHARACTER_PROFILE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(261)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_AVAILABLE_BACKGROUND_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(262)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_ARISEN_PROFILE_REQ(const CArisenProfile& in_ArisenProfile) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SET_ARISEN_PROFILE_REQ")
    return {};
}

s32 cSeedGameSvConnection::Send_C2S_SET_PAWN_PROFILE_COMMENT_REQ(u32 in_PawnId, const char* in_strComment) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(266)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    if (nPacket::Write(sendPacket, in_strComment) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ(u8 in_CharacterShareRange, u8 in_PawnShareRange) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(267)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterShareRange) != 0) {
                    if (nPacket::Write(sendPacket, in_PawnShareRange) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_LAST_BASE_NTC(u32 in_BaseID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(268)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BaseID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_RETURN_LOCATION_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(269)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_GET_PROGRESS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(270)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_GET_REWARD_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(271)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_GET_FURNITURE_REWARD_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(272)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_GET_RECEIVABLE_REWARD_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(273)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ(const MtTypedArray<CDataAchieveRewardCommon>& in_RewardList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_ACHIEVEMENT_REWARD_RECEIVE_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_GP_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(281)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_GP_DETAIL_REQ(b8 in_IsAll) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(282)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_IsAll) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_GP_PERIOD_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(283)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CAP_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(284)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CAP_TO_GP_CHANGE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(285)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_CAP_TO_GP_REQ(u32 in_ChangeListID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(286)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ChangeListID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_COG_GET_ID_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(287)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_DISPLAY_GET_TYPE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(288)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_DISPLAY_GET_LINEUP_REQ(u32 in_DisplayID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(289)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_DisplayID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_DISPLAY_BUY_REQ(u32 in_DisplayLineupId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(290)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_DisplayLineupId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_GET_BUY_HISTORY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(296)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_GET_CAP_CHARGE_URL_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(297)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_COURSE_GET_AVAILABLE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(298)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_COURSE_GET_VALID_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(299)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_COURSE_USE_FROM_AVAILABLE_REQ(u32 in_AvailableId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(300)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AvailableId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_EDIT_GET_VOICE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(303)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_EDIT_GET_GP_PRICE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(304)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_CAN_BUY_PAWN_REQ(u32 in_LineupId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(305)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_LineupId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GP_SHOP_CAN_BUY_PAWN_VOICE_REQ(u32 in_LineupId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(306)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_LineupId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CHARACTER_EQUIP_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(307)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_CHARACTER_EQUIP_REQ(const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(308)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ChangeCharacterEquipList) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_CHARACTER_STORAGE_EQUIP_REQ(const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(309)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ChangeCharacterEquipList) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PAWN_EQUIP_LIST_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(310)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_PAWN_EQUIP_REQ(u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(311)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_ChangeCharacterEquipList) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_PAWN_STORAGE_EQUIP_REQ(u32 in_PawnID, const MtTypedArray<CDataC2SChangeCharacterEquipInfo>& in_ChangeCharacterEquipList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(312)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_ChangeCharacterEquipList) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ(const MtTypedArray<CDataChangeEquipJobItem>& in_ChangeCharacterEquipJobItemList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_CHANGE_CHARACTER_EQUIP_JOB_ITEM_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_HIDE_CHARACTER_HEAD_ARMOR_REQ(b8 in_Hide) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(315)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Hide) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_HIDE_PAWN_HEAD_ARMOR_REQ(b8 in_Hide) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(316)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Hide) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_HIDE_CHARACTER_LANTERN_REQ(b8 in_Hide) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(317)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Hide) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_HIDE_PAWN_LANTERN_REQ(b8 in_Hide) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(318)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Hide) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_EQUIP_PRESET_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(319)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_EQUIP_PRESET_NAME_REQ(u32 in_PresetNo, const char* in_strPresetName) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(321)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PresetNo) != 0) {
                    if (nPacket::Write(sendPacket, in_strPresetName) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_REWARD_BOX_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(322)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_NOT_RECV_CYCLE_CONTENTS_REWARD_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(325)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DECIDE_DELIVERY_ITEM_REQ(u32 in_QuestScheduleId, u16 in_ProcessNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(329)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestScheduleId) != 0) {
                    if (nPacket::Write(sendPacket, in_ProcessNo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PARTY_QUEST_PROGRESS_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(330)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DEBUG_MAIN_QUEST_JUMP_REQ(u32 in_QuestId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(332)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DEBUG_QUEST_RESET_REQ(u32 in_QuestId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(333)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DEBUG_QUEST_RESET_ALL_REQ(u8 in_QuestType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(334)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_QuestType) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CRAFT_PROGRESS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(342)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_START_CRAFT_REQ(u32 in_RecipeID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, const char* in_strToppingUID, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList, u32 in_CreateCount) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_START_CRAFT_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CRAFT_PRODUCT_INFO_REQ(u32 in_CraftMainPawnID, u8 in_DebugFlag) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(344)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CraftMainPawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_DebugFlag) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CANCEL_CRAFT_REQ(u32 in_CraftMainPawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(346)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CraftMainPawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_START_EQUIP_GRADE_UP_REQ(const char* in_strEquipItemUID, const MtTypedArray<CDataCraftMaterial>& in_CraftMaterialList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_START_EQUIP_GRADE_UP_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_START_ATTACH_ELEMENT_REQ(const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_START_ATTACH_ELEMENT_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_START_DETACH_ELEMENT_REQ(const char* in_strEquipItemUID, const MtTypedArray<CDataCraftElement>& in_CraftElementList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_START_DETACH_ELEMENT_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_START_EQUIP_COLOR_CHANGE_REQ(const char* in_strEquipItemUID, u8 in_Color, const MtTypedArray<CDataCraftColorant>& in_CraftColorantList, u32 in_CraftMainPawnID, const MtTypedArray<CDataCraftSupportPawnID>& in_CraftSupportPawnIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_START_EQUIP_COLOR_CHANGE_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_MATCHING_PROFILE_REQ(const CMatchingProfile& in_MatchingProfile) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(355)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI20CDataMatchingProfileEEiR7CPacketRKT_(sendPacket, in_MatchingProfile) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_CLAN_CREATE_REQ(const CClanUserParam& in_CreateParam) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(364)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI18CDataClanUserParamEEiR7CPacketRKT_(sendPacket, in_CreateParam) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_CLAN_UPDATE_REQ(const CClanUserParam& in_CreateParam) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(365)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI18CDataClanUserParamEEiR7CPacketRKT_(sendPacket, in_CreateParam) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_MEMBER_LIST_REQ(u32 in_ClanID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(366)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ClanID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_MY_MEMBER_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(367)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SEARCH_REQ(const CClanSearchParam& in_SearchParam) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(368)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI20CDataClanSearchParamEEiR7CPacketRKT_(sendPacket, in_SearchParam) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_INFO_REQ(u32 in_ClanID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(369)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ClanID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_REGISTER_JOIN_REQ(u32 in_ClanID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(370)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ClanID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_CANCEL_JOIN_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(371)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_JOIN_REQUESTED_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(372)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_MY_JOIN_REQUEST_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(373)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_APPROVE_JOIN_REQ(u32 in_RequestID, b8 in_IsApprove) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(374)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_RequestID) != 0) {
                    if (nPacket::Write(sendPacket, in_IsApprove) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_LEAVE_MEMBER_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(375)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_EXPEL_MEMBER_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(376)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_NEGOTIATE_MASTER_REQ(u32 in_CharacterID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(377)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SETTING_UPDATE_REQ(b8 in_IsMemberNotice) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(380)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_IsMemberNotice) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_INVITE_REQ(u32 in_CharacterId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(381)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_CharacterId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_INVITE_ACCEPT_REQ(u32 in_ClanId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(382)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ClanId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_REGISTER_REQ(const CClanScoutEntryParam& in_Param) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(383)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (elf_u32_ZN7nPacket5WriteI24CDataClanScoutEntryParamEEiR7CPacketRKT_(sendPacket, in_Param) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_CANCEL_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(384)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_GET_MY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(385)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_SEARCH_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(386)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_INVITE_REQ(u32 in_ScoutEntryID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(387)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ScoutEntryID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_GET_INVITE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(388)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_CANCEL_INVITE_REQ(u32 in_InviteID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(389)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_InviteID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_GET_INVITED_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(390)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SCOUT_ENTRY_APPROVE_INVITED_REQ(u32 in_InviteID, b8 in_IsApprove) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(391)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_InviteID) != 0) {
                    if (nPacket::Write(sendPacket, in_IsApprove) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_MY_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(392)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_GET_HISTORY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(393)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_BASE_GET_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(394)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_BASE_RELEASE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(395)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(396)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SHOP_GET_BUFF_ITEM_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(397)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SHOP_BUY_FUNCTION_ITEM_REQ(u32 in_LineupId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(398)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_LineupId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_SHOP_BUY_BUFF_ITEM_REQ(u32 in_LineupId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(399)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_LineupId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_JOB_CHANGE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(402)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_JOB_REQ(u8 in_JobID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(403)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_JobID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHANGE_PAWN_JOB_REQ(u32 in_PawnID, u8 in_JobID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(404)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    if (nPacket::Write(sendPacket, in_JobID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_LIST_REQ(u64 in_ID, u32 in_Offset, u32 in_Num, const CEntryBoardItemSearchParameter& in_SearchParam) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_LIST_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_CREATE_REQ(u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_CREATE_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ(u64 in_BoardID, const char* in_strPassword, const CEntryItemParam& in_Param) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_RECREATE_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_LEAVE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(409)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_READY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(410)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_FORCE_START_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(411)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_INFO_REQ(u64 in_BoardID, u32 in_EntryID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(412)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BoardID) != 0) {
                    if (nPacket::Write(sendPacket, in_EntryID) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_INFO_MYSELF_REQ(b8 in_IsNotice) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(413)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_IsNotice) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_EXTEND_TIMEOUT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(414)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_ENTRY_BOARD_ITEM_INFO_CHANGE_REQ(const char* in_strPassword, const CEntryItemParam& in_Param) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(416)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_strPassword) != 0) {
                    if (elf_u32_ZN7nPacket5WriteI19CDataEntryItemParamEEiR7CPacketRKT_(sendPacket, in_Param) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_START_BAD_STATUS_NOTICE(u32 in_StatusID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(423)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_StatusID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_SET_CONTEXT_REQ(const CContextSetBase& in_ContextBase) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(425)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ContextBase.m_unID) != 0) {
                    if (nPacket::Write(sendPacket, in_ContextBase.m_unUniqueID) != 0) {
                        if (nPacket::Write(sendPacket, in_ContextBase.m_nStageNo) != 0) {
                            if (nPacket::Write(sendPacket, in_ContextBase.m_nEncountArea) != 0) {
                                if (nPacket::Write(sendPacket, in_ContextBase.m_nMasterIndex) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_SET_CONTEXT_BASE_NOTICE(const CContextSetBase& in_ContextBase) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(426)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ContextBase.m_unID) != 0) {
                    if (nPacket::Write(sendPacket, in_ContextBase.m_unUniqueID) != 0) {
                        if (nPacket::Write(sendPacket, in_ContextBase.m_nStageNo) != 0) {
                            if (nPacket::Write(sendPacket, in_ContextBase.m_nEncountArea) != 0) {
                                if (nPacket::Write(sendPacket, in_ContextBase.m_nMasterIndex) != 0) {
                                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SET_CONTEXT_NOTICE(const CContextSetInfo& in_Context) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_SET_CONTEXT_NOTICE")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MASTER_THROW_REQ(const MtTypedArray<CDataMasterInfo>& in_Info) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_MASTER_THROW_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_GET_CHARACTER_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(429)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_GET_ITEM_INFO_REQ(u32 in_ItemId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(431)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ItemId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_GET_ITEM_HISTORY_INFO_REQ(u32 in_ItemId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(432)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ItemId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_RE_EXHIBIT_REQ(u64 in_BazaarId, u32 in_Price) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(434)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BazaarId) != 0) {
                    if (nPacket::Write(sendPacket, in_Price) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_CANCEL_REQ(u64 in_BazaarId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(435)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BazaarId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_RECEIVE_PROCEEDS_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(437)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_GET_ITEM_PRICE_LIMIT_REQ(u32 in_ItemId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(438)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ItemId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(440)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MAIL_GET_LIST_HEAD_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(441)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MAIL_GET_LIST_DATA_REQ(u32 in_Offset, u32 in_Num) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(442)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Offset) != 0) {
                    if (nPacket::Write(sendPacket, in_Num) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MAIL_GET_LIST_FOOT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(443)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MAIL_GET_TEXT_REQ(u64 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(444)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MAIL_DELETE_REQ(u64 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(445)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(447)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ(u32 in_Offset, u32 in_Num) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(448)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Offset) != 0) {
                    if (nPacket::Write(sendPacket, in_Num) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_GET_LIST_FOOT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(449)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_GET_TEXT_REQ(u64 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(450)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ(u64 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(452)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SYSTEM_MAIL_DELETE_REQ(u64 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(453)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RANKING_BOARD_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(454)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GACHA_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(458)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_WEATHER_FORECAST_GET_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(463)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_DOWN_NOTICE() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(464)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_DOWN_CANCEL_NOTICE() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(465)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_DEAD_NOTICE() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(466)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_POINT_REVIVE_REQ(u32 in_HpMax) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(467)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_HpMax) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_GOLDEN_REVIVE_REQ(u32 in_HpMax) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(468)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_HpMax) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_PENALTY_REVIVE_REQ(u32 in_HpMax) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(469)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_HpMax) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_DOWN_NOTICE(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(470)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_DOWN_CANCEL_NOTICE(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(471)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_DEAD_NOTICE(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(472)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_POINT_REVIVE_REQ(u32 in_PawnId, u32 in_HpMax) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(473)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    if (nPacket::Write(sendPacket, in_HpMax) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_GOLDEN_REVIVE_REQ(u32 in_PawnId, u32 in_HpMax) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(474)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    if (nPacket::Write(sendPacket, in_HpMax) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_REVIVE_CHARGEABLE_TIME_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(475)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARGE_REVIVE_POINT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(476)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_UPDATE_CHARACTER_EDIT_PARAM_REQ(u8 in_UpdateType, const CEditInfo& in_EditInfo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(480)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_UpdateType) != 0) {
                    if (elf_u32_ZN7nPacket5WriteI13CDataEditInfoEEiR7CPacketRKT_(sendPacket, in_EditInfo) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PHOTO_TAKE_NTC() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(482)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PHOTO_GET_AUTH_ADDRESS_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(483)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_LOADING_GET_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(484)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_STAMP_BONUS_GET_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(486)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_STAMP_BONUS_CHECK_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(487)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_STAMP_BONUS_RECIEVE_REQ(u8 in_BonusType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(488)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BonusType) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_STAMP_BONUS_ADD_TOTAL_NUM_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(489)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_REPORT_SITE_GET_ADDRESS_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(491)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_EVENT_CODE_INPUT_REQ(const char* in_strCode) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(493)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_strCode) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DLC_GET_BOUGHT_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(495)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DLC_USE_REQ(u32 in_UseDLCLineupID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(496)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_UseDLCLineupID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_DLC_GET_HISTORY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(497)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_END_RETURN_PREPARE_NOTICE() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(498)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_COG_GET_SESSION_KEY_REQ(b8 in_Update) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(501)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Update) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_COMMUNITY_CHARACTER_STATUS_GET_REQ(u32 in_Type) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(502)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Type) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GAME_TIME_GET_BASEINFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(503)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_SUPPORT_POINT_GET_RATE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(504)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_SCREEN_SHOT_CATEGORY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(508)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_DISPEL_ITEM_LIST_REQ(u8 in_Category) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(0x1FE)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Category) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_EXCHANGE_DISPEL_ITEM_REQ(const MtTypedArray<CDataGetDispelItem>& in_GetDispelItemList) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(511)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_GetDispelItemList) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RESET_CRAFTPOINT_REQ(u32 in_PawnID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(513)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 cSeedGameSvConnection::Send_C2S_GET_CHEAT_INFO_RES(s32 in_Result, const MtTypedArray<CDataCheatInfo>& in_Info) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(514)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Result) != 0) {
                    if (nPacket::Write(sendPacket, in_Info) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CRAFT_SETTING_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(515)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CRAFT_IR_COLLECTION_VALUE_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(518)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CHARACTER_SEARCH_REQ(const CCharacterSearchParam& in_SearchParam) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(519)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_SearchParam.m_wstrFirstName) != 0) {
                    if (nPacket::Write(sendPacket, in_SearchParam.m_wstrLastName) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MY_ROOM_RELEASE_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(520)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_FURNITURE_LIST_GET_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(521)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_FURNITURE_LAYOUT_REQ(const MtTypedArray<CDataFurnitureLayoutData>& in_LayoutList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_FURNITURE_LAYOUT_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_MY_ROOM_BGM_UPDATE_REQ(u32 in_BgmAcquirementNo) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(523)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_BgmAcquirementNo) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTNER_PAWN_SET_REQ(u32 in_PawnId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(526)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_LIKABILITY_REWARD_LIST_GET_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(530)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_LIKABILITY_REWARD_GET_REQ(const MtTypedArray<CDataPartnerPawnReward>& in_RewardUidList, u64 in_UpdateHairUid) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(531)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_RewardUidList) != 0) {
                    if (nPacket::Write(sendPacket, in_UpdateHairUid) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_LIKABILITY_RELEASED_REWARD_LIST_GET_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(532)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PARTNER_PAWN_NEXT_PRESENT_TIME_GET_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(533)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PRESENT_FOR_PARTNER_PAWN_REQ(const MtTypedArray<CDataItemUIDList>& in_ItemUIDList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_PRESENT_FOR_PARTNER_PAWN_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_JOB_ORB_TREE_STATUS_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(538)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_ALL_JOB_ORB_ELEMENT_LIST_REQ(u8 in_JobID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(539)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_JobID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_RELEASE_JOB_ORB_ELEMENT_REQ(u32 in_ElementID) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(540)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_ElementID) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_DISPEL_ITEM_SETTING_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(543)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BOX_GACHA_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(544)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BOX_GACHA_RESET_REQ(u32 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(546)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_BOX_GACHA_DRAW_INFO_REQ(u32 in_Id) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(547)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Id) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_CRAFT_LOCKED_ELEMENT_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(548)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_CONCIERGE_UPDATE_REQ(u32 in_NpcId, u32 in_Price) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(549)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_NpcId) != 0) {
                    if (nPacket::Write(sendPacket, in_Price) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_CLAN_CONCIERGE_GET_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(550)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_GET_SALLY_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(554)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_GET_MY_SALLY_INFO_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(555)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_CHARGE_SALLY_COUNT_REQ(u8 in_Price) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(556)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Price) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_SALLY_REQ(u32 in_AreaId, u32 in_SpotId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(557)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_AreaId) != 0) {
                    if (nPacket::Write(sendPacket, in_SpotId) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_CHANGE_GOLDEN_SALLY_REQ(u8 in_Price) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(558)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_Price) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_GET_SALLY_REWARD_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(559)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_CANCEL_SALLY_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(560)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(561)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_PAWN_EXPEDITION_GET_REWARD_DROP_ITEM_LIST_REQ(u32 in_PawnRewardBoxId) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(562)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_PawnRewardBoxId) != 0) {
                    [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                    Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                    return 1;
                }
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_UPDATE_EXP_MODE_REQ(const MtTypedArray<CDataJobExpMode>& in_UpdateExpModeList) {
    DDON_STUB("cSeedGameSvConnection::Send_C2S_UPDATE_EXP_MODE_REQ")
    return {};
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_GET_PLAY_POINT_LIST_REQ() {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(566)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                return 1;
            }
        }
    }
    return 0;
}

__attribute__((weak)) s32 cSeedGameSvConnection::Send_C2S_JOB_VALUE_SHOP_GET_LINEUP_REQ(u8 in_JobId, u8 in_JobValueType) {
    CPacket sendPacket;
    if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
        if (nPacket::Write(sendPacket, static_cast<u16>(567)) != 0) {
            if (nPacket::Write(sendPacket, static_cast<u16>(0)) != 0) {
                if (nPacket::Write(sendPacket, in_JobId) != 0) {
                    if (nPacket::Write(sendPacket, in_JobValueType) != 0) {
                        [](unsigned short v, void* p) { typedef unsigned short t __attribute__((aligned(1))); *static_cast<t*>(p) = v; }(__builtin_bswap16(static_cast<unsigned short>(sendPacket.m_pWriter - sendPacket.m_pReader)), &(*sendPacket.m_pReader));
                        Send(reinterpret_cast<char*>(sendPacket.m_pReader), static_cast<DWORD>(sendPacket.m_pWriter - sendPacket.m_pReader));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

inline cSeedGameSvConnection::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSeedGameSvConnection::MyDTI cSeedGameSvConnection::DTI("cSeedGameSvConnection", &::cSeedServerConnection::DTI, 1600ul, 0u, 0u);

__attribute__((weak)) MtObject* cSeedGameSvConnection::MyDTI::newInstance() const {
    DDON_STUB("cSeedGameSvConnection::MyDTI::newInstance")
    return nullptr;
}

