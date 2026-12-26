// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cNetSessionManager.h"
#include "../../generated/shared/ChatMsgType.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtNetSession.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "Protocol/PacketData/Party.h"
#include "Protocol/UserSession/S2C.h"
#include "aCharacterEdit.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cGUIUtility.h"
#include "cHumanAction.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetSerializer.h"
#include "cPRTManager.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../XFramework/nNetworkSession.h"
#include "../../XFramework/nNetworkSessionDriver.h"
#include "../../XFramework/nNetworkSessionListener.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "sSoundManager.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nSessionManager::MyListener::getDTI() const {
    return nSessionManager::MyListener::DTI;
}

void nSessionManager::MyListener::onCreateComplete(bool flag, MtNetError* err) {
    if ((static_cast<unsigned int>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mCommand) & 0xFFFF0000u) != 0x10000) {
        return;
    }
    if (flag) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_SUCCESS;
    } else {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_ERROR;
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mResult.mError = *err;
    }
}

void nSessionManager::MyListener::onSearchComplete(bool flag, MtNetError* err) {
    if ((static_cast<unsigned int>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mCommand) & 0xFFFF0000u) != 0x20000) {
        return;
    }
    if (flag) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_SUCCESS;
    } else {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_ERROR;
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mResult.mError = *err;
    }
}

__attribute__((weak)) void nSessionManager::MyListener::onJoinComplete(bool flag, MtNetError* err) {
    DDON_STUB("nSessionManager::MyListener::onJoinComplete")
    /* stub */
}

void nSessionManager::MyListener::onJoinMember(s32 index, MtNetSession::Member* member) {
}

__attribute__((weak)) void nSessionManager::MyListener::onEntryMember(s32 index, bool entry) {
    DDON_STUB("nSessionManager::MyListener::onEntryMember")
    /* stub */
}

void nSessionManager::MyListener::onLeaveMember(s32 index, MtNetSession::Member* member) {
}

void nSessionManager::MyListener::onDrop(MtNetError* err) {
    nSessionManager::cNetSessionManager* t0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager();
    t0->requestSessionCommand(::nNet::cProgress::CMD_FINAL_GAME, ::nNet::cProgress::CTRL_IDX_FINAL_SESSION_GAME, false, 0u);
    t0->requestSessionCommand(::nNet::cProgress::CMD_FINAL_LOBBY, ::nNet::cProgress::CTRL_IDX_FINAL_LOBBY, false, 0u);
}

void nSessionManager::MyListener::onFinalize() {
    if ((static_cast<unsigned int>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mCommand) & 0xFFFF0000u) != 0x90000) {
        return;
    }
    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState == ::nNet::STATE_INIT) {
        return;
    }
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_SUCCESS;
}

void nSessionManager::MyListener::onGameStart(bool flag, MtNetError* err) {
    if ((static_cast<unsigned int>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mCommand) & 0xFFFF0000u) != 0x70000) {
        return;
    }
    if (flag) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_SUCCESS;
    } else {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mState = ::nNet::STATE_ERROR;
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->getSessionManager_ProgExe()->mResult.mError = *err;
    }
}

void nSessionManager::MyListener::onLobbyChatMsgNotice(u32 handleId, const CCommunityCharacterBaseInfo& charInfo, s32 type, MT_CTSTR str) {
    u32 characterId = charInfo.m_unCharacterID;
    if (type != nChatMsgType::CHAT_MSG_TYPE_TELL || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId != handleId) {
        for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBlackListRef().length(); i++) {
            CCommunityCharacterBaseInfo* pInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBlackListRef()[i];
            if (pInfo != nullptr) {
                if (pInfo->m_unCharacterID == characterId) {
                    return;
                }
            }
        }
    }
    sChat::stMsgQueue queue;
    sChat::getInstance()->clearMsgQueue(queue);
    s32 memberIndex = -1;
    cPartyMemberInfo* pInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyMemberInfoFromCharacterId(characterId);
    if (pInfo != nullptr) {
        memberIndex = pInfo->m_nMemberIndex;
    }
    if (sChat::getInstance()->analyzeMessage(queue.msg, str, sizeof(queue.msg), memberIndex, type)) {
        return;
    }
    queue.characterId = characterId;
    queue.mFirstName = charInfo.m_CharacterName.m_wstrFirstName;
    queue.mLastName = charInfo.m_CharacterName.m_wstrLastName;
    queue.mClanName = charInfo.m_wstrClanName;
    switch (type) {
    case nChatMsgType::CHAT_MSG_TYPE_TELL:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_TELL;
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId == handleId) {
            queue.attr |= sChat::MSG_ATTR_MY_TELL;
        }
        break;
    case nChatMsgType::CHAT_MSG_TYPE_SHOUT:
    case nChatMsgType::CHAT_MSG_TYPE_SHOUT_ALL:
    default:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_SHOUT;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_SAY:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_SAY;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_SYSTEM:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_SERVER_SYSTEM;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_SYSTEM_INFO, str, nullptr, nullptr, true);
        break;
    case nChatMsgType::CHAT_MSG_TYPE_PARTY:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_PARTY;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_GROUP:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_GROUP_01;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_CLAN:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_CLAN;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_CLAN_NOTICE:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_CLAN_NTC;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_ENTRYBOARD:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_ENTRYBOARD;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_MANAGEMENT_GUIDE_C:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_SERVER_SYSTEM;
        break;
    case nChatMsgType::CHAT_MSG_TYPE_MANAGEMENT_GUIDE_N:
    case nChatMsgType::CHAT_MSG_TYPE_MANAGEMENT_ALERT_N:
        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(sGUIExt::INFO_FLAG_SYSTEM_INFO, str, nullptr, nullptr, true);
        return;
    case nChatMsgType::CHAT_MSG_TYPE_MANAGEMENT_ALERT_C:
        queue.filterGroup = sChat::CHAT_FILTER_GROUP_SERVER_ALERT;
        break;
    }
    sChat::getInstance()->addMsgQueue(queue);
}

void nSessionManager::MyListener::onLobbyInviteMsgNotice(bool isLeader) {
    auto* t1 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager();
    auto* t2 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer();
    t1->setPartyInvitedTimer(t2->getInvitedTimeOutFrame());
    if (isLeader) {
        t1->mIsPartyInvited = true;
        t1->mIsPartyInvitedAnnounce = true;
        MtString charName;
        // workaround
        CClientPartyListInfo& partyInfo = *reinterpret_cast<CClientPartyListInfo*>(reinterpret_cast<char*>(t2) + 0x5690);
        cGUIUtility::makeCharName(charName, static_cast<nGUIExt::NAME_TYPE>(0x11),
            partyInfo.m_LeaderBaseInfo.m_CharacterName.m_wstrFirstName.ptr(),
            partyInfo.m_LeaderBaseInfo.m_CharacterName.m_wstrLastName.ptr(), nullptr);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestInfomation(
            sGUIExt::INFO_FLAG_PARTY, charName.ptr(), nullptr);
    }
}

__attribute__((weak)) void nSessionManager::MyListener::onLobbyInviteCancelMsgNotice(s32 errCode) {
    DDON_STUB("nSessionManager::MyListener::onLobbyInviteCancelMsgNotice")
    /* stub */
}

__attribute__((weak)) void nSessionManager::MyListener::onLobbyInviteDeclineMsgNotice(u32 serverId, u32 partyId, s32 errCode) {
    DDON_STUB("nSessionManager::MyListener::onLobbyInviteDeclineMsgNotice")
    /* stub */
}

MtObject* nSessionManager::MyListener::MyDTI::newInstance() const {
    return new (16u) ::nSessionManager::MyListener;
}

const MtDTI& nSessionManager::cLobbyDataMessage::getDTI() const {
    return nSessionManager::cLobbyDataMessage::DTI;
}

void nSessionManager::cLobbyDataMessage::serialize(BitWriter& w) const {
    w.writeS32(0);
    w.writeS32(static_cast<s32>(mMsgType));
}

void nSessionManager::cLobbyDataMessage::deserialize(BitReader& r) {
    if (r.readS32() == 0) {
        mMsgType = static_cast<nSessionManager::cLobbyDataMessage::LOBBY_MSG_TYPE>(r.readS32());
    } else {
        mMsgType = LOBBY_MSG_TYPE_RPC;
    }
}

MtObject* nSessionManager::cLobbyDataMessage::MyDTI::newInstance() const {
    return new (16u) ::nSessionManager::cLobbyDataMessage;
}

const MtDTI& nSessionManager::cNetSessionManager::getDTI() const {
    return nSessionManager::cNetSessionManager::DTI;
}

void* nSessionManager::cNetSessionManager::operator new(size_t sz, u32 align) {
    return ::nSessionManager::cNetSessionManager::getAllocator()->memAlloc(sz, align, ::nSessionManager::cNetSessionManager::DTI.getID());
}

nSessionManager::cNetSessionManager::cNetSessionManager() {
    mEntryBit = 0u;
    mStartBit = 0u;
    mIsPartyInvited = false;
    mIsPartyInvitedAnnounce = false;
    mIsNowQuickMatch = false;
    mQuickMatchRno = QUICK_MATCH_RNO_IDLE;
    mIsQuickMatchReadyWaitAnnounce = false;
    mNetworkAbortReq = false;
    for (u32 i = 0; i < 8; i++) {
        mSesMngProgress[i].setCommand(nNet::cProgress::CMD_ERROR);
        mSesMngProgress[i].setCtrlIdx(nNet::cProgress::CTRL_IDX_NONE);
        mSesMngProgress[i].setState(nNet::STATE_DEAD);
        mSesMngProgress[i].mResult.init();
    }
    mpExeProgress = mSesMngProgress;
    mPartyMemberMaxNum = 8;
    mNormalPartyMemberMaxNum = 4;
    mLobbyMemberMaxNum = 100;
    mSessionChannel = 0u;
}

__attribute__((noinline)) nSessionManager::cNetSessionManager::~cNetSessionManager() {
    DDON_STUB("nSessionManager::cNetSessionManager::~cNetSessionManager")
    /* stub */
}

bool nSessionManager::cNetSessionManager::isPartyReqOk(s32 partyListIndex, bool onlyOne, bool large) {
    if (static_cast<unsigned int>(partyListIndex) < static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mPartyListInfoVec.mLength) {
        if (onlyOne && (static_cast<CDataClientPartyListInfo*>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mPartyListInfoVec.mpArray[partyListIndex])->m_MemberList.mLength != 1)) {
            return false;
        }
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void nSessionManager::cNetSessionManager::sendInvite(const CDataPartyListInfo& info) {
    DDON_STUB("nSessionManager::cNetSessionManager::sendInvite")
    /* stub */
}

void nSessionManager::cNetSessionManager::sendInviteCancel(u32 serverNo, u32 partyID) {
    if (partyID == 0xFFFFFFFFu) {
        return;
    }
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->cancelInviteParty(serverNo, partyID);
}

void nSessionManager::cNetSessionManager::sendInviteCancelAll() {
    unsigned int i3_10;
    if (getPartyMemberMaxNum() <= 0) {
        i3_10 = 0;
    } else {
        s32 v0_0 = getPartyMemberMaxNum();
        s32 i = 0;
        u32* v0_8 = &mPartyReqInfo[0].m_unServerId;
        s32 v1_0;
        for (;;) {
            if (v0_8[16] == 0) {
                v1_0 = v0_0;
            } else {
                if (v0_8[1] == 0xFFFFFFFFu) {
                    v1_0 = v0_0;
                } else {
                    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->cancelInviteParty(*v0_8, v0_8[1]);
                    v1_0 = getPartyMemberMaxNum();
                }
            }
            if ((i + 1) < v1_0) {
                v0_0 = v1_0;
                i += 1;
                v0_8 += 28;
            } else {
                break;
            }
        }
        i3_10 = 0;
    }
    u32 v4_0;
    unsigned int i4_7;
    u32 v5_0;
    for (;;) {
        mPartyReqInfo[i3_10].m_LeaderBaseInfo.m_unCharacterID = 0;
        if (mPartyReqInfo[i3_10].m_MemberList.mLength != 0) {
            v4_0 = mPartyReqInfo[i3_10].m_MemberList.mLength;
            i4_7 = 0;
            for (;;) {
                if (mPartyReqInfo[i3_10].m_MemberList.mpArray[i4_7] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete mPartyReqInfo[i3_10].m_MemberList.mpArray[i4_7];
                    v5_0 = mPartyReqInfo[i3_10].m_MemberList.mLength;
                }
                if ((i4_7 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mPartyReqInfo[i3_10].m_MemberList.mpArray != nullptr) {
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mPartyReqInfo[i3_10].m_MemberList.mpArray));
        }
        mPartyReqInfo[i3_10].m_MemberList.mpArray = nullptr;
        mPartyReqInfo[i3_10].m_MemberList.mBufsiz = 0;
        mPartyReqInfo[i3_10].m_MemberList.mLength = 0;
        if ((i3_10 + 1u) != 8) {
            i3_10 = i3_10 + 1u;
        } else {
            break;
        }
    }
}

void nSessionManager::cNetSessionManager::sendInviteDecline(u32 characterID) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->refuseInviteParty();
}

void nSessionManager::cNetSessionManager::sendRpc(s32 sessionId, u8* data_ptr, u32 data_size, s32 sendMemberType, u32 characterId, u32 protocol) {
    if (sessionId == 2) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendLobbyMessage(1, sendMemberType, characterId, data_ptr, data_size);
    } else {
        if (sessionId == 0) {
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendBinary(sendMemberType, characterId, data_ptr, data_size);
        }
    }
}

bool nSessionManager::cNetSessionManager::isSessionOnline(s32 session_id) {
    if (session_id == 1) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(1, nNet::cProgress::CMD_ORDER_FINAL)) {
            return false;
        }
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLobbyMemberList();
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->checkSessionCommandRequest(0, nNet::cProgress::CMD_ORDER_FINAL)) {
        return false;
    }
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isJoinParty();
}

bool nSessionManager::cNetSessionManager::isGameSessionMySelf(s32 memberIndex) {
    return static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mSelfMemberIndex == memberIndex;
}

bool nSessionManager::cNetSessionManager::isPartyLeader(u32 characterId) {
    return static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == characterId;
}

bool nSessionManager::cNetSessionManager::isPartyLeader() {
    return static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLobbyCharacterId;
}

bool nSessionManager::cNetSessionManager::isPartyLarge(bool checkOnline) {
    sNetwork* v0_0 = ::sNetwork::mpInstance;
    cNetGameServer* v3_0;
    if (checkOnline) {
        nNet::cProgress* p0_1 = &static_cast<sNetworkExt*>(v0_0)->mpSessionManager->mSesMngProgress[0];
        for (unsigned int i0_2 = 0; i0_2 <= 7u; p0_1 += 1, i0_2 += 1u) {
            if (p0_1->mState != ::nNet::STATE_DEAD) {
                if ((static_cast<unsigned int>(p0_1->mCommand) & 0xFFFF00FFu) == 0x90000) {
                    return false;
                }
            }
        }
        if (!static_cast<sNetworkExt*>(v0_0)->getGameServer()->isJoinParty()) {
            return false;
        } else {
            v3_0 = static_cast<sNetworkExt*>(v0_0)->getGameServer();
        }
    } else {
        v3_0 = static_cast<sNetworkExt*>(v0_0)->getGameServer();
    }
    return ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_0) + 21708)) - 3u) <= 2u;
}

u32 nSessionManager::cNetSessionManager::getPartyMemberCharId(s32 memberIndex) {
    u32 v0_3 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mLength;
    unsigned int v2_0;
    if (static_cast<int>(v0_3) <= 0) {
        v2_0 = 0;
    } else {
        MtObject* * v0_1 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.mpArray;
        for (int i0_2 = 0;;) {
            cPartyMemberInfo* pInfo = static_cast<cPartyMemberInfo*>(v0_1[i0_2]);
            if (pInfo->m_nMemberIndex != static_cast<unsigned char>(memberIndex)) {
                if ((i0_2 + 1) < static_cast<int>(v0_3)) {
                    i0_2 = i0_2 + 1;
                } else {
                    break;
                }
            } else {
                if (pInfo == nullptr) {
                    v2_0 = 0;
                } else {
                    v2_0 = pInfo->m_CharacterListElement.m_BaseInfo.m_unCharacterID;
                }
                return v2_0;
            }
        }
        v2_0 = 0;
    }
    return v2_0;
}

s32 nSessionManager::cNetSessionManager::getSelfIndex(s32 session_id) {
    if (session_id != 1) {
        return static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getSelfIndex();
    } else {
        return 0;
    }
}

s32 nSessionManager::cNetSessionManager::getGameSessionMemberNum(bool isBeforeJoinMember) {
    s32 num = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mPartyMemberInfoVec.size();
    if (isBeforeJoinMember) {
        return static_cast<s32>(num + static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberPacket()->m_MemberMinimum.mLength);
    } else {
        return num;
    }
}

s32 nSessionManager::cNetSessionManager::getGameSessionPlayerMemberNum(bool isBeforeJoinMember) {
    s32 num = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyPlayerMemberNum(nParty::JOIN_STATE_NONE);
    if (isBeforeJoinMember) {
        num += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyInviteJoinPlayerMemberNum();
    }
    return num;
}

__attribute__((weak)) s32 nSessionManager::cNetSessionManager::getGameSessionPawnMemberNum(bool isBeforeJoinMember) {
    DDON_STUB("nSessionManager::cNetSessionManager::getGameSessionPawnMemberNum")
    return {};
}

void nSessionManager::cNetSessionManager::setup() {
    if (::sNetwork::getInstance()->mpSession[0] != nullptr) {
        ::sNetwork::getInstance()->mpSession[0]->::nNetwork::Session::addListener(static_cast<nNetwork::SessionListener*>(&mListener[0]));
    }
    mListener[0].mSessionId = 0;
    mListener[1].mSessionId = 1;
}

void nSessionManager::cNetSessionManager::move() {
    moveSessionManager();
}

void nSessionManager::cNetSessionManager::remove() {
}

bool nSessionManager::cNetSessionManager::createFlow(nNet::cProgress& progress) {
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqCreateParty(::sGame::getInstance()->mCharData.mCharData.mMatchProfile.mInviteWait)) {
                progress.mResult.init();
                progress.mState = ::nNet::STATE_WAIT;
                return false;
            } else {
                progress.mState = ::nNet::STATE_ERROR;
                progress.mResult.mError.mNative = 0;
                progress.mResult.mError.mCause = 0;
                progress.mResult.mError.mNo = 0;
                return false;
            }
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->createPartyFlow();
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
}

bool nSessionManager::cNetSessionManager::joinFlow(nNet::cProgress& progress) {
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            if (progress.mValue != 0) {
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqJoinParty()) {
                    progress.mState = ::nNet::STATE_WAIT;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            } else {
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqJoinInviteParty()) {
                    progress.mState = ::nNet::STATE_WAIT;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            }
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->joinPartyFlow();
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
}

bool nSessionManager::cNetSessionManager::startFlow(nNet::cProgress& progress) {
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->requestGetServerRealTime();
            if (progress.mValue == 1) {
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->playStartCycleContents()) {
                    progress.mState = ::nNet::STATE_WAIT;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            } else {
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->startPlay()) {
                    progress.mState = ::nNet::STATE_WAIT;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            }
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
}

bool nSessionManager::cNetSessionManager::finalFlow(nNet::cProgress& progress) {
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            unsigned char t0 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(&progress) + 8);
            if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchRno != 0) {
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mIsNowQuickMatch = false;
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchTimer = 0.0f;
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchRno = 0;
                initFinalFlow(t0, progress.mFlag);
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqFinalParty(true)) {
                    progress.mResult.init();
                    progress.mState = ::nNet::STATE_WAIT;
                    progress.mTimer = 0.0f;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            } else {
                initFinalFlow(t0, progress.mFlag);
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqFinalParty(true)) {
                    progress.mResult.init();
                    progress.mState = ::nNet::STATE_WAIT;
                    progress.mTimer = 0.0f;
                    return false;
                } else {
                    progress.mState = ::nNet::STATE_ERROR;
                    progress.mResult.mError.mNative = 0;
                    progress.mResult.mError.mCause = 0;
                    progress.mResult.mError.mNo = 0;
                    return false;
                }
            }
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->finalPartyFlow();
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
}

bool nSessionManager::cNetSessionManager::joinLobbyFlow(nNet::cProgress& progress) {
    // Approximate from the ELF
    nSessionManager::cNetSessionManager* v0_1;
    unsigned int i0_3;
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            v0_1 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager();
            i0_3 = 0;
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
    u32 v1_0;
    unsigned int i1_7;
    for (;;) {
        v0_1->mPartyReqInfo[i0_3].m_LeaderBaseInfo.m_unCharacterID = 0;
        if (v0_1->mPartyReqInfo[i0_3].m_MemberList.mLength != 0) {
            v1_0 = v0_1->mPartyReqInfo[i0_3].m_MemberList.mLength;
            i1_7 = 0;
            for (;;) {
                if (v0_1->mPartyReqInfo[i0_3].m_MemberList.mpArray[i1_7] != nullptr) {
                    delete v0_1->mPartyReqInfo[i0_3].m_MemberList.mpArray[i1_7];
                    if ((i1_7 + 1u) < v0_1->mPartyReqInfo[i0_3].m_MemberList.mLength) {
                        v1_0 = v0_1->mPartyReqInfo[i0_3].m_MemberList.mLength;
                        i1_7 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if ((i1_7 + 1u) < v1_0) {
                        i1_7 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        if (v0_1->mPartyReqInfo[i0_3].m_MemberList.mpArray != nullptr) {
            ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v0_1->mPartyReqInfo[i0_3].m_MemberList.mpArray));
        }
        v0_1->mPartyReqInfo[i0_3].m_MemberList.mpArray = nullptr;
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mPartyReqInfo[i0_3].m_MemberList.mBufsiz = 0;
        v0_1->mPartyReqInfo[i0_3].m_MemberList.mLength = 0;
        if ((i0_3 + 1u) != 8) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
    nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* v4_12 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberPacket();
    if (v4_12->m_MemberMinimum.mLength != 0) {
        u32 v4_0 = v4_12->m_MemberMinimum.mLength;
        for (unsigned int i4_3 = 0;;) {
            if (v4_12->m_MemberMinimum.mpArray[i4_3] != nullptr) {
                delete v4_12->m_MemberMinimum.mpArray[i4_3];
                if ((i4_3 + 1u) < v4_12->m_MemberMinimum.mLength) {
                    v4_0 = v4_12->m_MemberMinimum.mLength;
                    i4_3 += 1u;
                } else {
                    break;
                }
            } else {
                if ((i4_3 + 1u) < v4_0) {
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (v4_12->m_MemberMinimum.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v4_12->m_MemberMinimum.mpArray));
    }
    v4_12->m_MemberMinimum.mpArray = nullptr;
    v4_12->m_MemberMinimum.mBufsiz = 0;
    v4_12->m_MemberMinimum.mLength = 0;
    v4_12->m_MemberMinimum.mAutoDelete = true;
    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->joinLobbyRequest(-1)) {
        progress.mState = ::nNet::STATE_WAIT;
    } else {
        progress.mState = ::nNet::STATE_ERROR;
        progress.mResult.mError.mNative = 0;
        progress.mResult.mError.mCause = 0;
        progress.mResult.mError.mNo = 0;
    }
    ::sPlayerManager::getInstance()->mIsLobbyJoin = true;
    return false;
}

bool nSessionManager::cNetSessionManager::finalLobbyFlow(nNet::cProgress& progress) {
    switch (progress.mState) {
        case ::nNet::STATE_INIT:
        {
            if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchRno != 0) {
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mIsNowQuickMatch = false;
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchTimer = 0.0f;
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mQuickMatchRno = 0;
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLobbyMembers.mLength != 0) {
                    initFinalFlow(1, false);
                    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->leaveLobbyRequest()) {
                        progress.mResult.init();
                        progress.mState = ::nNet::STATE_WAIT;
                        progress.mTimer = 0.0f;
                        return false;
                    } else {
                        progress.mState = ::nNet::STATE_ERROR;
                        progress.mResult.mError.mNative = 0;
                        progress.mResult.mError.mCause = 0;
                        progress.mResult.mError.mNo = 0;
                        return false;
                    }
                } else {
                    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->leaveLobbyRequest()) {
                        progress.mResult.init();
                        progress.mState = ::nNet::STATE_WAIT;
                        progress.mTimer = 0.0f;
                        return false;
                    } else {
                        progress.mState = ::nNet::STATE_ERROR;
                        progress.mResult.mError.mNative = 0;
                        progress.mResult.mError.mCause = 0;
                        progress.mResult.mError.mNo = 0;
                        return false;
                    }
                }
            } else {
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLobbyMembers.mLength != 0) {
                    initFinalFlow(1, false);
                    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->leaveLobbyRequest()) {
                        progress.mResult.init();
                        progress.mState = ::nNet::STATE_WAIT;
                        progress.mTimer = 0.0f;
                        return false;
                    } else {
                        progress.mState = ::nNet::STATE_ERROR;
                        progress.mResult.mError.mNative = 0;
                        progress.mResult.mError.mCause = 0;
                        progress.mResult.mError.mNo = 0;
                        return false;
                    }
                } else {
                    if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->leaveLobbyRequest()) {
                        progress.mResult.init();
                        progress.mState = ::nNet::STATE_WAIT;
                        progress.mTimer = 0.0f;
                        return false;
                    } else {
                        progress.mState = ::nNet::STATE_ERROR;
                        progress.mResult.mError.mNative = 0;
                        progress.mResult.mError.mCause = 0;
                        progress.mResult.mError.mNo = 0;
                        return false;
                    }
                }
            }
            break;
        }
        case ::nNet::STATE_WAIT:
        {
            if (progress.getCancelFlag()) {
                progress.mState = ::nNet::STATE_ERROR;
                return false;
            } else {
                return false;
            }
            break;
        }
        case ::nNet::STATE_SUCCESS:
        {
            progress.mResult.success();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        case ::nNet::STATE_ERROR:
        {
            progress.mResult.error();
            progress.mState = ::nNet::STATE_END;
            return false;
        }
        default:
        {
            if (!progress.getWaitFlag()) {
                return true;
            } else {
                return false;
            }
            break;
        }
    }
}

void nSessionManager::cNetSessionManager::initFinalFlow(s32 session_id, bool noAreaJump) {
    // Approximate from the ELF
    if (session_id == 1) {
        sNetwork* v0_0 = ::sNetwork::mpInstance;
        nSessionManager::cNetSessionManager* v0_4 = static_cast<sNetworkExt*>(v0_0)->getSessionManager();
        nNet::cProgress* p0_1 = &v0_4->mSesMngProgress[0];
        unsigned int i0_2 = 0;
        nSessionManager::cNetSessionManager* v1_5;
        for (;;) {
            if (p0_1->mState != ::nNet::STATE_DEAD) {
                if ((static_cast<unsigned int>(p0_1->mCommand) & 0xFFFF00FFu) == 0x90000) {
                    v1_5 = v0_4;
                    break;
                }
            }
            if ((i0_2 + 1u) <= 7u) {
                p0_1 += 1;
                i0_2 += 1u;
            } else {
                if (!static_cast<sNetworkExt*>(v0_0)->getGameServer()->isJoinParty()) {
                    v1_5 = v0_4;
                } else {
                    v0_4->requestSessionCommand(::nNet::cProgress::CMD_FINAL_GAME, ::nNet::cProgress::CTRL_IDX_FINAL_SESSION_GAME, false, 0u);
                    v1_5 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager();
                }
                break;
            }
        }
        v1_5->abortSessionCommand(::nNet::cProgress::CTRL_IDX_CREATE_SESSION);
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->abortSessionCommand(::nNet::cProgress::CTRL_IDX_JOIN_SESSION);
        ::sGame::getInstance()->callbackLeaveLobby(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getCharacterId(), 0u);
        cNetGameServer* v2_10 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer();
        if (v2_10->mLobbyMembers.size() != 0) {
            u32 v2_0 = v2_10->mLobbyMembers.size();
            for (unsigned int i2_3 = 0;;) {
                if (v2_10->mLobbyMembers.mpArray[i2_3] != nullptr) {
                    delete v2_10->mLobbyMembers.mpArray[i2_3];
                    if ((i2_3 + 1u) < v2_10->mLobbyMembers.mLength) {
                        v2_0 = v2_10->mLobbyMembers.mLength;
                        i2_3 += 1u;
                    } else {
                        break;
                    }
                } else {
                    if ((i2_3 + 1u) < v2_0) {
                        i2_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            if (v2_10->mLobbyMembers.mpArray != nullptr) {
                ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v2_10->mLobbyMembers.mpArray));
            }
            v2_10->mLobbyMembers.mpArray = nullptr;
            v2_10->mLobbyMembers.mBufsiz = 0;
            v2_10->mLobbyMembers.mLength = 0;
        }
    } else {
        if (session_id == 0) {
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mIsPartyInvited = false;
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mIsPartyInvitedAnnounce = false;
            *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(::sNetwork::getInstance()) + 5761) = 0;
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->mLeaveOnTheWayBusy = false;
            ::sGame::getInstance()->callbackLeaveParty(0);
            ::sGame::getInstance()->callbackLeaveParty(1);
            ::sGame::getInstance()->callbackLeaveParty(2);
            ::sGame::getInstance()->callbackLeaveParty(3);
            ::sGame::getInstance()->callbackLeaveParty(4);
            ::sGame::getInstance()->callbackLeaveParty(5);
            ::sGame::getInstance()->callbackLeaveParty(6);
            ::sGame::getInstance()->callbackLeaveParty(7);
            nSessionManager::cNetSessionManager* v4_1 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager();
            unsigned int i4_3 = 0;
            u32 v5_0;
            unsigned int i5_9;
            for (;;) {
                v4_1->mPartyReqInfo[i4_3].m_LeaderBaseInfo.m_unCharacterID = 0;
                if (v4_1->mPartyReqInfo[i4_3].m_MemberList.mLength != 0) {
                    v5_0 = v4_1->mPartyReqInfo[i4_3].m_MemberList.mLength;
                    i5_9 = 0;
                    for (;;) {
                        if (v4_1->mPartyReqInfo[i4_3].m_MemberList.mpArray[i5_9] != nullptr) {
                            delete v4_1->mPartyReqInfo[i4_3].m_MemberList.mpArray[i5_9];
                            if ((i5_9 + 1u) < v4_1->mPartyReqInfo[i4_3].m_MemberList.mLength) {
                                v5_0 = v4_1->mPartyReqInfo[i4_3].m_MemberList.mLength;
                                i5_9 += 1u;
                            } else {
                                break;
                            }
                        } else {
                            if ((i5_9 + 1u) < v5_0) {
                                i5_9 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
                if (v4_1->mPartyReqInfo[i4_3].m_MemberList.mpArray != nullptr) {
                    ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v4_1->mPartyReqInfo[i4_3].m_MemberList.mpArray));
                }
                v4_1->mPartyReqInfo[i4_3].m_MemberList.mpArray = nullptr;
                static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->mPartyReqInfo[i4_3].m_MemberList.mBufsiz = 0;
                v4_1->mPartyReqInfo[i4_3].m_MemberList.mLength = 0;
                if ((i4_3 + 1u) != 8) {
                    i4_3 = i4_3 + 1u;
                } else {
                    break;
                }
            }
            nUserSession::CPacket_S2C_PARTY_INVITE_JOIN_MEMBER_NTC* v8_12 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getPartyInviteJoinMemberPacket();
            if (v8_12->m_MemberMinimum.mLength != 0) {
                u32 v8_0 = v8_12->m_MemberMinimum.mLength;
                for (unsigned int i8_3 = 0;;) {
                    if (v8_12->m_MemberMinimum.mpArray[i8_3] != nullptr) {
                        delete v8_12->m_MemberMinimum.mpArray[i8_3];
                        if ((i8_3 + 1u) < v8_12->m_MemberMinimum.mLength) {
                            v8_0 = v8_12->m_MemberMinimum.mLength;
                            i8_3 += 1u;
                        } else {
                            break;
                        }
                    } else {
                        if ((i8_3 + 1u) < v8_0) {
                            i8_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
            if (v8_12->m_MemberMinimum.mpArray != nullptr) {
                ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v8_12->m_MemberMinimum.mpArray));
            }
            v8_12->m_MemberMinimum.mpArray = nullptr;
            v8_12->m_MemberMinimum.mBufsiz = 0;
            v8_12->m_MemberMinimum.mLength = 0;
            v8_12->m_MemberMinimum.mAutoDelete = true;
            cNetGameServer* v10_12 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer();
            if (v10_12->mPartyMemberInfoVec.size() != 0) {
                u32 v10_0 = v10_12->mPartyMemberInfoVec.size();
                for (unsigned int i10_3 = 0;;) {
                    if (v10_12->mPartyMemberInfoVec.mpArray[i10_3] != nullptr) {
                        delete v10_12->mPartyMemberInfoVec.mpArray[i10_3];
                        if ((i10_3 + 1u) < v10_12->mPartyMemberInfoVec.mLength) {
                            v10_0 = v10_12->mPartyMemberInfoVec.mLength;
                            i10_3 += 1u;
                        } else {
                            break;
                        }
                    } else {
                        if ((i10_3 + 1u) < v10_0) {
                            i10_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (v10_12->mPartyMemberInfoVec.mpArray != nullptr) {
                    ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(v10_12->mPartyMemberInfoVec.mpArray));
                }
                v10_12->mPartyMemberInfoVec.mpArray = nullptr;
                v10_12->mPartyMemberInfoVec.mBufsiz = 0;
                v10_12->mPartyMemberInfoVec.mLength = 0;
            }
            if (!static_cast<sAreaExt*>(::sArea::getInstance())->isLobby()) {
                if (!noAreaJump) {
                    if (!::sMenu::getInstance()->isReadyWait()) {
                        requestJumpLobbyNoParty();
                        return;
                    }
                }
            }
        }
    }
}

void nSessionManager::cNetSessionManager::requestJumpLobbyNoParty() {
    sGame* t0 = ::sGame::getInstance();
    s32 t1 = t0->getSelfMemberIndex();
    bool t3 = t0->mIsParty[t1];
    if (!t3) {
        sArea* t4 = ::sArea::getInstance();
        if (!static_cast<sAreaExt*>(t4)->isLobby()) {
            sNetwork* v0_0 = ::sNetwork::mpInstance;
            nNet::cProgress* p0_1 = &static_cast<sNetworkExt*>(v0_0)->mpSessionManager->mSesMngProgress[0];
            for (unsigned int i0_2 = 0; i0_2 <= 7u; p0_1 += 1, i0_2 += 1u) {
                if (p0_1->mState != ::nNet::STATE_DEAD) {
                    if ((static_cast<unsigned int>(p0_1->mCommand) & 0xFFFF00FFu) == 0x90001) {
                        return;
                    }
                }
            }
            cNetGameServer* t5 = static_cast<sNetworkExt*>(v0_0)->getGameServer();
            u32 t6 = t5->mLobbyMembers.mLength;
            if (t6 != 0) {
                sArea* t7 = ::sArea::getInstance();
                if (static_cast<sAreaExt*>(t7)->getCurrentArea() != nullptr) {
                    sArea* t9 = ::sArea::getInstance();
                    cArea* t10 = static_cast<sAreaExt*>(t9)->getCurrentArea();
                    unsigned long t12 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t10) + 0);
                    const MtDTI& t0_ = t10->getDTI();
                    MT_CTSTR v3_1 = ::aCharacterEditGame::DTI.mName;
                    for (const MtDTI* v3_0 = &t0_;;) {
                        if (v3_1 == v3_0->mName) {
                            return;
                        } else {
                            if (v3_0->mpParent != nullptr) {
                                v3_0 = v3_0->mpParent;
                            } else {
                                break;
                            }
                        }
                    }
                }
                for (unsigned int i5_0 = 0; i5_0 <= 7u; i5_0 += 1u) {
                    if (mSesMngProgress[i5_0].mState != ::nNet::STATE_DEAD) {
                        if ((static_cast<unsigned int>(mSesMngProgress[i5_0].mCommand) & 0xFFFF00FFu) == 0x90001) {
                            return;
                        }
                    }
                }
                sArea* t13 = ::sArea::getInstance();
                cArea* t14 = t13->mpArea[2];
                if (t14 != nullptr) {
                    static_cast<aStage*>(t14)->requestStageJump(200, 0u, 0u, false);
                    return;
                }
            }
        }
    }
}

__attribute__((weak)) bool nSessionManager::cNetSessionManager::isEnableQuickParty() {
    DDON_STUB("nSessionManager::cNetSessionManager::isEnableQuickParty")
    return {};
}

__attribute__((weak)) void nSessionManager::cNetSessionManager::reqQuickPartyDisableAnnounce() {
    DDON_STUB("nSessionManager::cNetSessionManager::reqQuickPartyDisableAnnounce")
    /* stub */
}

void nSessionManager::cNetSessionManager::startQuickMatch(nNet::QUICK_MATCH_TYPE type, CQuickPartyMatching& matching) {
    mQuickMatchTimer = 0.0f;
    mQuickMatchRno = 1;
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqQuickMatchParty(type, matching);
    mQuickMatchJob = ::cContextInterface::getJob(::sContextManager::getInstance()->getContextMyPlayer());
}

void nSessionManager::cNetSessionManager::cancelQuickMatch(bool isReqServer) {
    if (mQuickMatchRno == 0) {
        return;
    }
    mIsNowQuickMatch = false;
    mQuickMatchTimer = 0.0f;
    if (isReqServer) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->reqQuickPartyCancel();
    }
    mQuickMatchRno = 0;
}

void nSessionManager::cNetSessionManager::unreadyQuickMatch() {
    mIsNowQuickMatch = true;
    mQuickMatchTimer = 0.0f;
    mQuickMatchRno = 1;
}

void nSessionManager::cNetSessionManager::endQuickMatch() {
    mIsNowQuickMatch = false;
    mQuickMatchTimer = 0.0f;
    mQuickMatchRno = 0;
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->mReserveJoinParty = true;
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->mIsQuickPartyJoin = true;
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->mReserveJob = getQuickMatchJob();
    static_cast<aStage*>(::sArea::getInstance()->mpArea[2])->requestStageJump(static_cast<s32>(static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getInvitedStageNo()), static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mInvitedPosNo + (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getInvitedPosOffset() & 3u), 0u, false);
    ::sGame::getInstance()->mIsReqChangeServer = true;
}

void nSessionManager::cNetSessionManager::moveQuickMatch() {
    switch (static_cast<unsigned int>(mQuickMatchRno - 1)) {
        case 0:
        {
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->quickMatchPartyFlow();
            if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mFlow[4].mCommand == 1) {
                mQuickMatchRno = 2;
                mIsQuickMatchReadyWaitAnnounce = true;
                static_cast<sGUIExt*>(::sGUI::getInstance())->requestInfomation(::sGUIExt::INFO_FLAG_QUICK_READY, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
                if (static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLeaderCharacterId == static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
                    s32 mainMsgId = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getLastQuickMainPurposeMsgId();
                    MT_CTSTR pSubStr = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getLastQuickSubPurposeMsg();
                    if (mainMsgId != -1) {
                        if (pSubStr != nullptr) {
                            sChat* t0 = ::sChat::getInstance();
                            MT_CTSTR t1 = static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgSystemLog(), 237u);
                            t0->addMessage(t1, 20, static_cast<MT_CTSTR>(nullptr), true, static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(::sGUI::getInstance())->getMsgCommonDialog(), static_cast<u32>(mainMsgId)), pSubStr, 0, 0, 0u, 0u, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), 0);
                        }
                    }
                }
            }
            break;
        }
        case 1:
        {
            static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->quickMatchPartyFlow();
            if (mQuickMatchRno != 2) {
                mIsQuickMatchReadyWaitAnnounce = false;
                if (static_cast<int>(mQuickMatchTimer) != 0) {
                    mQuickMatchTimer = mQuickMatchTimer - ::sMain::getInstance()->mDeltaTime;
                    if (0.0f > mQuickMatchTimer) {
                        mQuickMatchTimer = 0.0f;
                    }
                }
            } else {
                if (static_cast<int>(mQuickMatchTimer) != 0) {
                    mQuickMatchTimer = mQuickMatchTimer - ::sMain::getInstance()->mDeltaTime;
                    if (0.0f > mQuickMatchTimer) {
                        mQuickMatchTimer = 0.0f;
                    }
                }
            }
            break;
        }
        case 2:
        {
            mQuickMatchRno = 0;
            break;
        }
        case 3:
        {
            if (::sMenu::getInstance()->mQuickMatchRetry.moveQuickMatchRetry() == ::nMenu::MENU_RET_CANCEL) {
                mQuickMatchRno = 0;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

u32 nSessionManager::cNetSessionManager::getInvitePartyLeaderId() {
    return static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->getInviteLeaderCharacterId();
}

bool nSessionManager::cNetSessionManager::isExistLeaderChangeArea() {
    if (static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        for (u32 i = 0; i < 8; i++) {
            const cContextInstHm* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
            if (pInst != nullptr && !static_cast<sAreaExt*>(sArea::getInstance())->isLobby(cContextInterface::getStageNo(pInst, nullptr))) {
                return false;
            }
        }
        return true;
    }
    aStage* t0 = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (t0 != nullptr && t0->isBase()) {
        for (u32 i = 0; i < 8; i++) {
            const cContextInstHm* pInst = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
            if (pInst != nullptr && cContextInterface::getStageNo(pInst, nullptr) != sGame::getInstance()->mStageNo) {
                return false;
            }
        }
        return true;
    }
    return false;
}

__attribute__((weak)) bool nSessionManager::cNetSessionManager::isEnableLeaderChange() {
    DDON_STUB("nSessionManager::cNetSessionManager::isEnableLeaderChange")
    return {};
}

bool nSessionManager::cNetSessionManager::isEnableReady(bool withPawn, bool pawnOnly) {
    if (sSoundManager::getInstance()->getBattleState() == sBattleState::SYS_STATE_BATTLE) {
        return false;
    }
    if (sArea::getInstance()->getArea(2) != nullptr && static_cast<aStage*>(sArea::getInstance()->getArea(2))->mGuardData.mJmpStatus != 0) {
        return false;
    }
    if (sQuestManagerExt::getInstance()->getPRTMgr()->getReady()) {
        return false;
    }
    if (!pawnOnly) {
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl == nullptr) {
            return false;
        }
        if (!pPl->isCanSetEmotion()) {
            return false;
        }
    }
    if (withPawn && !static_cast<sAreaExt*>(sArea::getInstance())->isLobby()) {
        for (s32 i = 0; i < 8u; i++) {
            const cContextInstHm* pContext = sContextManager::getInstance()->getContextPartyPlayerIndex(i, true);
            if (cContextInterface::isPawnOwner(pContext)) {
                uHuman* pPawn = sPlayerManager::getInstance()->getPlayer(pContext);
                if (pPawn == nullptr || !pPawn->isEnable() || !pPawn->isCanSetEmotion()) {
                    return false;
                }
            }
        }
    }
    return true;
}

void nSessionManager::cNetSessionManager::setReadyAction(bool withPawn) {
    ::sFlag::getInstance()->setFlag(4u, 14u, true, true, false);
    if (::sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        if (::sPlayerManager::getInstance()->getMyPlayer()->isCanSetEmotion()) {
            ::sPlayerManager::getInstance()->getMyPlayer()->requestHumanHighPriorityAction(373u);
        }
    }
    if (withPawn) {
        for (unsigned int i0_3 = 0; i0_3 != 8; i0_3 += 1u) {
            cContextInstHm* t0 = ::sContextManager::getInstance()->getContextPartyPlayerIndex(i0_3, true);
            if (::cContextInterface::isPawnOwner(t0)) {
                uHuman* t1 = ::sPlayerManager::getInstance()->getPlayer(t0);
                if (t1 != nullptr) {
                    if (t1->isEnable()) {
                        if (t1->isCanSetEmotion()) {
                            t1->requestHumanHighPriorityAction(373u);
                        }
                    }
                }
            }
        }
    }
}

bool nSessionManager::cNetSessionManager::isSetReadyAction() {
    if ((::sPlayerManager::getInstance()->getMyPlayer() != nullptr) && (::nHumanActUtility::getActionNo(*::sPlayerManager::getInstance()->getMyPlayer()) == 373)) {
        return true;
    }
    return false;
}

void nSessionManager::cNetSessionManager::endReadyAction() {
    ::sFlag::getInstance()->setFlag(4u, 14u, false, true, false);
    uPlayer* t0 = ::sPlayerManager::getInstance()->getMyPlayer();
    if (t0 != nullptr) {
        if (t0->getActMgrPtr() != nullptr) {
            if (t0->getActMgrPtr()->getActionNo() == 373) {
                t0->getActionRequestPtr()->mRequestActionReq = 374;
            }
        }
    }
    for (unsigned int i0_11 = 0; i0_11 != 8; i0_11 += 1u) {
        cContextInstHm* t1 = ::sContextManager::getInstance()->getContextPartyPlayerIndex(i0_11, true);
        if (::cContextInterface::isPawnOwner(t1)) {
            uHuman* t2 = ::sPlayerManager::getInstance()->getPlayer(t1);
            if (t2 != nullptr) {
                if (t2->isEnable()) {
                    if (t2->getActMgrPtr() != nullptr) {
                        if (t2->getActMgrPtr()->getActionNo() == 373) {
                            t2->getActionRequestPtr()->mRequestActionReq = 374;
                        }
                    }
                }
            }
        }
    }
}

void nSessionManager::cNetSessionManager::clearPartyReqInfo(s32 index) {
    mPartyReqInfo[index].m_LeaderBaseInfo.m_unCharacterID = 0;
    if (mPartyReqInfo[index].m_MemberList.mLength != 0) {
        u32 v0_0 = mPartyReqInfo[index].m_MemberList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPartyReqInfo[index].m_MemberList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPartyReqInfo[index].m_MemberList.mpArray[i0_3];
                v1_0 = mPartyReqInfo[index].m_MemberList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPartyReqInfo[index].m_MemberList.mpArray != nullptr) {
        ::MtMemoryAllocator::getAllocator(::MtArray::DTI)->memFree(static_cast<void*>(mPartyReqInfo[index].m_MemberList.mpArray));
    }
    mPartyReqInfo[index].m_MemberList.mpArray = nullptr;
    mPartyReqInfo[index].m_MemberList.mBufsiz = 0;
    mPartyReqInfo[index].m_MemberList.mLength = 0;
}

__attribute__((weak)) bool nSessionManager::cNetSessionManager::setPartyReqInfo(const CDataPartyListInfo& info) {
    DDON_STUB("nSessionManager::cNetSessionManager::setPartyReqInfo")
    return {};
}

__attribute__((weak)) s32 nSessionManager::cNetSessionManager::getPartySpaceNum() {
    DDON_STUB("nSessionManager::cNetSessionManager::getPartySpaceNum")
    return {};
}

bool nSessionManager::cNetSessionManager::isNowPartyReq() {
    for (s32 i = 0; i < getPartyMemberMaxNum(); i++) {
        if (mPartyReqInfo[i].m_LeaderBaseInfo.m_unCharacterID != 0) {
            return true;
        }
    }
    return false;
}

CPartyMember* nSessionManager::cNetSessionManager::getInvitedLeaderInfo() {
    cNetGameServer* v0_4 = static_cast<sNetworkExt*>(::sNetwork::mpInstance)->getGameServer();
    u32 v0_1 = v0_4->mInvitePartyListInfo.m_MemberList.size();
    MtObject* v2_0;
    if (v0_1 == 0) {
        v2_0 = nullptr;
    } else {
        MtObject* * v0_2 = v0_4->mInvitePartyListInfo.m_MemberList.mpArray;
        for (u32 i = 0;;) {
            if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_2[i]) + 125)) == 0) {
                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v0_2[i]) + 24)) == v0_4->mInvitePartyListInfo.m_LeaderBaseInfo.m_unCharacterID) {
                    v2_0 = v0_2[i];
                    break;
                }
            }
            if ((i + 1u) < v0_1) {
                i = i + 1u;
            } else {
                v2_0 = nullptr;
                break;
            }
        }
    }
    return static_cast<CPartyMember*>(v2_0);
}

void nSessionManager::cNetSessionManager::sendChatLobby(MT_CTSTR str, nChatMsgType::E_CHAT_MSG_TYPE type) {
    if (static_cast<unsigned int>(type) <= 1) {
        static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(static_cast<u32>(type), str, 0u);
    }
}

void nSessionManager::cNetSessionManager::sendChatParty(MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(4u, str, 0u);
}

void nSessionManager::cNetSessionManager::sendChatTell(CCommunityCharacterBaseInfo& charInfo, MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendTellChatMessage(str, charInfo);
}

void nSessionManager::cNetSessionManager::sendChatGroup(MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(6u, str, 0u);
}

void nSessionManager::cNetSessionManager::sendChatClan(MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(7u, str, 0u);
}

void nSessionManager::cNetSessionManager::sendChatClanNtc(MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(13u, str, 0u);
}

void nSessionManager::cNetSessionManager::sendChatEntryBoard(MT_CTSTR str) {
    static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->sendChatMessage(8u, str, 0u);
}

void nSessionManager::cNetSessionManager::moveSessionManager() {
    // Approximate from the ELF
    nNet::cProgress* v0_9 = mpExeProgress;
    bool v0_0;
    bool v5_0;
    nNet::cProgress* v7_7;
    if (v0_9->getState() == ::nNet::STATE_DEAD) {
        nNet::cProgress* t0 = v0_9->mpNext;
        if (t0 != nullptr) {
            v0_9->mpNext = nullptr;
            mpExeProgress = t0;
        }
        goto region_38e34b;
    } else {
        if (static_cast<unsigned char>(v0_9->getCommand()) != 0) {
            if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) == 0x90000) {
                v5_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->finalLobbyFlow(*v0_9);
            } else {
                if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x30000) {
                    v7_7 = v0_9;
                    goto region_38e343;
                }
                v5_0 = joinLobbyFlow(*v0_9);
            }
            goto region_38e2a4;
        } else {
            if ((v0_9->getCommand() & -65536) <= 589823) {
                if ((v0_9->getCommand() & -65536) <= 458751) {
                    if ((v0_9->getCommand() & -65536) <= 0x1FFFF) {
                        if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x10000) {
                            v7_7 = v0_9;
                            goto region_38e343;
                        } else {
                            v5_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->createFlow(*v0_9);
                            goto region_38e2a4;
                        }
                    } else {
                        if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x20000) {
                            if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) == 0x30000) {
                                v5_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->joinFlow(*v0_9);
                                goto region_38e2a4;
                            } else {
                                if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x40000) {
                                    v7_7 = v0_9;
                                    goto region_38e343;
                                } else {
                                    switch (v0_9->getState()) {
                                        case ::nNet::STATE_INIT:
                                        {
                                            if (v0_9->mFlag) {
                                                v0_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->entryPlay();
                                            } else {
                                                v0_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->entryCancelPlay();
                                            }
                                            break;
                                        }
                                        case ::nNet::STATE_WAIT:
                                        {
                                            if (!v0_9->getCancelFlag()) {
                                                goto region_38e34b;
                                            } else {
                                                v0_9->mState = ::nNet::STATE_ERROR;
                                                goto region_38e34b;
                                            }
                                            break;
                                        }
                                        case ::nNet::STATE_SUCCESS:
                                        {
                                            goto region_38e388;
                                        }
                                        case ::nNet::STATE_ERROR:
                                        {
                                            goto region_38e39b;
                                        }
                                        default:
                                        {
                                            goto region_38e335;
                                        }
                                    }
                                }
                            }
                        } else {
                            switch (v0_9->getState()) {
                                case ::nNet::STATE_INIT:
                                {
                                    if (!static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->searchParty()) {
                                        goto region_38e3e9;
                                    } else {
                                        v0_9->mState = ::nNet::STATE_WAIT;
                                        goto region_38e34b;
                                    }
                                    break;
                                }
                                case ::nNet::STATE_RETRY:
                                {
                                    if (!static_cast<sNetworkExt*>(::sNetwork::getInstance())->getGameServer()->searchParty()) {
                                        goto region_38e3e9;
                                    } else {
                                        v0_9->mState = ::nNet::STATE_WAIT;
                                        goto region_38e34b;
                                    }
                                    break;
                                }
                                case ::nNet::STATE_WAIT:
                                {
                                    if (!v0_9->getCancelFlag()) {
                                        goto region_38e34b;
                                    } else {
                                        v0_9->mState = ::nNet::STATE_ERROR;
                                        goto region_38e34b;
                                    }
                                    break;
                                }
                                case ::nNet::STATE_SUCCESS:
                                {
                                    goto region_38e388;
                                }
                                case ::nNet::STATE_ERROR:
                                {
                                    goto region_38e39b;
                                }
                                default:
                                {
                                    goto region_38e335;
                                }
                            }
                        }
                    }
                } else {
                    if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x70000) {
                        v7_7 = v0_9;
                        goto region_38e343;
                    } else {
                        v5_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->startFlow(*v0_9);
                        goto region_38e2a4;
                    }
                }
            } else {
                if ((static_cast<unsigned int>(v0_9->mCommand) & 0xFFFF0000u) != 0x90000) {
                    v7_7 = v0_9;
                    goto region_38e343;
                } else {
                    v5_0 = static_cast<sNetworkExt*>(::sNetwork::getInstance())->getSessionManager()->finalFlow(*v0_9);
                    goto region_38e2a4;
                }
            }
        }
    }
    if (!v0_0) {
        goto region_38e3e9;
    } else {
        v0_9->mState = ::nNet::STATE_WAIT;
        goto region_38e34b;
    }
    region_38e39b:;
    v0_9->mResult.error();
    v0_9->mState = ::nNet::STATE_END;
    goto region_38e34b;
    region_38e388:;
    v0_9->mResult.success();
    v0_9->mState = ::nNet::STATE_END;
    goto region_38e34b;
    region_38e3e9:;
    v0_9->mState = ::nNet::STATE_ERROR;
    v0_9->mResult.mError.mNative = 0;
    v0_9->mResult.mError.mCause = 0;
    v0_9->mResult.mError.mNo = 0;
    goto region_38e34b;
    region_38e335:;
    if (v0_9->getWaitFlag()) {
        goto region_38e34b;
    } else {
        goto region_38e33c;
    }
    region_38e2a4:;
    if (!v5_0) {
        goto region_38e34b;
    }
    region_38e33c:;
    v7_7 = mpExeProgress;
    region_38e343:;
    v7_7->mState = ::nNet::STATE_DEAD;
    region_38e34b:;
    mSesMngProgress[0].mWaitFlag = false;
    mSesMngProgress[1].mWaitFlag = false;
    mSesMngProgress[2].mWaitFlag = false;
    mSesMngProgress[3].mWaitFlag = false;
    mSesMngProgress[4].mWaitFlag = false;
    mSesMngProgress[5].mWaitFlag = false;
    mSesMngProgress[6].mWaitFlag = false;
    mSesMngProgress[7].mWaitFlag = false;
}

void nSessionManager::cNetSessionManager::createGameSessionRequest() {
    requestSessionCommand(static_cast<const nNet::cProgress::CMD>(65536), static_cast<const nNet::cProgress::CTRL_IDX>(0), false, 0u);
}

void nSessionManager::cNetSessionManager::searchGameSessionRequest() {
    requestSessionCommand(static_cast<const nNet::cProgress::CMD>(131072), static_cast<const nNet::cProgress::CTRL_IDX>(1), false, 0u);
}

void nSessionManager::cNetSessionManager::joinGameSessionRequest(u32 value) {
    requestSessionCommand(::nNet::cProgress::CMD_JOIN_GAME, ::nNet::cProgress::CTRL_IDX_JOIN_SESSION, false, value);
}

void nSessionManager::cNetSessionManager::joinLobbySessionRequest() {
    requestSessionCommand(static_cast<const nNet::cProgress::CMD>(196609), static_cast<const nNet::cProgress::CTRL_IDX>(9), true, 0u);
}

void nSessionManager::cNetSessionManager::startGameSessionRequest(u32 value) {
    requestSessionCommand(::nNet::cProgress::CMD_START_GAME, ::nNet::cProgress::CTRL_IDX_START_SESSION, false, value);
}

void nSessionManager::cNetSessionManager::finalGameSessionRequest(bool noAreaJump) {
    requestSessionCommand(::nNet::cProgress::CMD_FINAL_GAME, ::nNet::cProgress::CTRL_IDX_FINAL_SESSION_GAME, noAreaJump, 0u);
}

void nSessionManager::cNetSessionManager::finalLobbySessionRequest() {
    requestSessionCommand(static_cast<const nNet::cProgress::CMD>(589825), static_cast<const nNet::cProgress::CTRL_IDX>(10), false, 0u);
}

void nSessionManager::cNetSessionManager::finalAllSessionRequest() {
    requestSessionCommand(::nNet::cProgress::CMD_FINAL_GAME, ::nNet::cProgress::CTRL_IDX_FINAL_SESSION_GAME, false, 0u);
    requestSessionCommand(::nNet::cProgress::CMD_FINAL_LOBBY, ::nNet::cProgress::CTRL_IDX_FINAL_LOBBY, false, 0u);
}

__attribute__((weak)) void nSessionManager::cNetSessionManager::abortSessionCommand(const nNet::cProgress::CTRL_IDX ctrlIdx) {
    DDON_STUB("nSessionManager::cNetSessionManager::abortSessionCommand")
    /* stub */
}

void nSessionManager::cNetSessionManager::abortAllSessionCommand() {
    if (mSesMngProgress[0].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[0].mCancelFlag = true;
    }
    if (mSesMngProgress[1].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[1].mCancelFlag = true;
    }
    if (mSesMngProgress[2].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[2].mCancelFlag = true;
    }
    if (mSesMngProgress[3].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[3].mCancelFlag = true;
    }
    if (mSesMngProgress[4].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[4].mCancelFlag = true;
    }
    if (mSesMngProgress[5].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[5].mCancelFlag = true;
    }
    if (mSesMngProgress[6].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[6].mCancelFlag = true;
    }
    if (mSesMngProgress[7].mState != ::nNet::STATE_DEAD) {
        mSesMngProgress[7].mCancelFlag = true;
    }
}

void nSessionManager::cNetSessionManager::waitSessionManager(const nNet::cProgress::CTRL_IDX ctrlIdx, nNet::cResult& result) {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    for (nNet::cProgress::CTRL_IDX* v0_1 = &mSesMngProgress[0].mCtrlIdx; i0_0 <= 7u; i0_0 = i0_0 + 1u, v0_1 += 18) {
        if ((*v0_1) == ctrlIdx) {
            mSesMngProgress[i0_0].mWaitFlag = true;
            if ((static_cast<unsigned int>(mSesMngProgress[i0_0].mState) & 0xFFFFFFFEu) == 6) {
                result = mSesMngProgress[i0_0].mResult;
            }
            return;
        }
    }
    result.abort();
}

bool nSessionManager::cNetSessionManager::checkSessionCommandRequest(s32 session_id, u32 order) {
    for (u32 i = 0; i < 8; i++) {
        nNet::cProgress* pProg = &mSesMngProgress[i];
        if (pProg->getState() == nNet::STATE_DEAD) {
            continue;
        }
        if (session_id < 0) {
            return true;
        }
        if (getSessionIdFromCommand(pProg->getCommand()) == session_id && (order == nNet::cProgress::CMD_ORDER_NONE || (pProg->getCommand() & nNet::cProgress::CMD_ORDER_MASK) == order)) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void nSessionManager::cNetSessionManager::requestSessionCommand(const nNet::cProgress::CMD cmd, const nNet::cProgress::CTRL_IDX ctrlIdx, const bool flag, const u32 value) {
    DDON_STUB("nSessionManager::cNetSessionManager::requestSessionCommand")
    /* stub */
}

MtObject* nSessionManager::cNetSessionManager::MyDTI::newInstance() const {
    return new (16u) ::nSessionManager::cNetSessionManager;
}

inline nSessionManager::cNetSessionManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSessionManager::cNetSessionManager::MyDTI nSessionManager::cNetSessionManager::DTI("cNetSessionManager", &::MtObject::DTI, 1600ul, 0u, 0u);

inline nSessionManager::cLobbyDataMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSessionManager::cLobbyDataMessage::MyDTI nSessionManager::cLobbyDataMessage::DTI("cLobbyDataMessage", &::MtObject::DTI, 16ul, 0u, 0u);

inline nSessionManager::MyListener::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nSessionManager::MyListener::MyDTI nSessionManager::MyListener::DTI("MyListener", &::nNetwork::SessionListener::DTI, 16ul, 0u, 0u);

