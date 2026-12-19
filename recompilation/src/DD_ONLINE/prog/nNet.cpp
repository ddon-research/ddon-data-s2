// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include "nNet.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "Protocol/PacketData/EntryBoard.h"
#include "../../generated/shared/Job.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtNetObject.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Party.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& CDataClientPartyListInfo::getDTI() const {
    return CDataClientPartyListInfo::DTI;
}

inline CDataClientPartyListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataClientPartyListInfo::MyDTI CDataClientPartyListInfo::DTI("CDataClientPartyListInfo", &::CDataPartyListInfo::DTI, 112ul, 0u, 0u);

MtObject* CDataClientPartyListInfo::MyDTI::newInstance() const {
    return new (16u) CDataClientPartyListInfo;
}

void nNet::clearBaseInfo(CCommunityCharacterBaseInfo& info) {
    info.m_unCharacterID = 0;
    if (info.m_CharacterName.m_wstrFirstName.value != nullptr) {
        if ("" != info.m_CharacterName.m_wstrFirstName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.m_CharacterName.m_wstrFirstName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.m_CharacterName.m_wstrFirstName.value));
            }
            info.m_CharacterName.m_wstrFirstName.value = nullptr;
        }
    }
    if (info.m_CharacterName.m_wstrLastName.value != nullptr) {
        if ("" != info.m_CharacterName.m_wstrLastName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.m_CharacterName.m_wstrLastName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.m_CharacterName.m_wstrLastName.value));
            }
            info.m_CharacterName.m_wstrLastName.value = nullptr;
        }
    }
    if (info.m_wstrClanName.value != nullptr) {
        if ("" != info.m_wstrClanName.ptr()) {
            if (sceAtomicAdd32Relaxed(&info.m_wstrClanName.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(info.m_wstrClanName.value));
            }
            info.m_wstrClanName.value = nullptr;
        }
    }
}

bool nNet::isOnline(u8 onlineStatus) {
    // Approximate from the ELF
    if (onlineStatus <= 12) {
        return static_cast<bool>((2042ul >> static_cast<unsigned long>(onlineStatus & 31)) & 1ul);
    } else {
        return true;
    }
}

__attribute__((weak)) void nNet::resetClanParam(CClanParam& param) {
    DDON_STUB("nNet::resetClanParam")
    /* stub */
}

__attribute__((weak)) void nNet::copyClanParam2Emblem(const CClanParam& param, nNet::stClanEmblem& emblem) {
    DDON_STUB("nNet::copyClanParam2Emblem")
    /* stub */
}

__attribute__((weak)) void nNet::copyEmblem2ClanParam(nNet::stClanEmblem& emblem, CClanParam& param) {
    DDON_STUB("nNet::copyEmblem2ClanParam")
    /* stub */
}

__attribute__((weak)) void nNet::resetClanScoutEntryParam(CClanScoutEntryParam& param) {
    DDON_STUB("nNet::resetClanScoutEntryParam")
    /* stub */
}

__attribute__((weak)) void nNet::setRollBit(u32& itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    DDON_STUB("nNet::setRollBit")
    /* stub */
}

__attribute__((weak)) void nNet::resetEntryBoardInfo(nNet::stEntryBoardItemInfo& info) {
    DDON_STUB("nNet::resetEntryBoardInfo")
    /* stub */
}

__attribute__((weak)) void nNet::setEntryBoardMemberNum(nNet::stEntryBoardItemInfo& info, u32 num, u32 numMin) {
    DDON_STUB("nNet::setEntryBoardMemberNum")
    /* stub */
}

__attribute__((weak)) bool nNet::compareEntryBoardMember(nNet::stEntryBoardItemInfo& info, nNet::stEntryBoardItemInfo& infoCom, u32 index) {
    DDON_STUB("nNet::compareEntryBoardMember")
    return {};
}

__attribute__((weak)) nHuman::ROLE_ENUM nNet::getCompareRole(nNet::stEntryBoardItemInfo& info, u32 index) {
    DDON_STUB("nNet::getCompareRole")
    return {};
}

__attribute__((weak)) void nNet::setupRecommendEntryBoardMember(nNet::stEntryBoardItemInfo& info, u32 num, u32 numMin) {
    DDON_STUB("nNet::setupRecommendEntryBoardMember")
    /* stub */
}

__attribute__((weak)) u32 nNet::getRecruitJobBit(MtTypedArray<CDataEntryRecruitData>& RecruitList, u32 no) {
    DDON_STUB("nNet::getRecruitJobBit")
    return {};
}

__attribute__((weak)) void nNet::convBoardItemInfo(nNet::stEntryBoardItemInfo& info, const CEntryItem& item, MT_CTSTR password) {
    DDON_STUB("nNet::convBoardItemInfo")
    /* stub */
}

__attribute__((weak)) u32 nNet::getAllJobbit() {
    DDON_STUB("nNet::getAllJobbit")
    return {};
}

__attribute__((weak)) void nNet::convBoardItemInfoToParam(CEntryItemParam& param, nNet::stEntryBoardItemInfo& info) {
    DDON_STUB("nNet::convBoardItemInfoToParam")
    /* stub */
}

const CEntryMemberData* nNet::getMemberInfo(nNet::stEntryBoardItemInfo& info, u32 characterId) {
    // Approximate from the ELF
    if (info.MemberList.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(info.MemberList.getBuffer()[static_cast<int>(i)]) + 32)) == characterId) {
                return static_cast<const CEntryMemberData*>(info.MemberList.getBuffer()[static_cast<int>(i)]);
            }
            i += 1u;
        } while (i < info.MemberList.mLength);
    }
    return nullptr;
}

__attribute__((weak)) void nNet::addMemberBoardItem(nNet::stEntryBoardItemInfo& info, const CEntryMemberData& member) {
    DDON_STUB("nNet::addMemberBoardItem")
    /* stub */
}

__attribute__((weak)) void nNet::removeMemberBoardItem(nNet::stEntryBoardItemInfo& info, const CEntryMemberData& member) {
    DDON_STUB("nNet::removeMemberBoardItem")
    /* stub */
}

void nNet::setBoardItemInfoRecommend(nNet::stEntryBoardItemInfo& info) {
    // Approximate from the ELF
    cContextInstHm* pInstHm = sContextManager::getInstance()->getContextMyPlayer();
    s32 nowLv = cContextInterface::getLv(static_cast<const cContextInstance*>(pInstHm), static_cast<const cContextCharacter*>(nullptr));
    info.jobLevelMin = (nowLv <= 3) ? 1u : static_cast<unsigned int>(nowLv - 3);
    info.jobLevelMax = (nowLv < (sGame::getInstance()->mLimitJobLevel - 3)) ? static_cast<unsigned int>(nowLv + 3) : sGame::getInstance()->mLimitJobLevel;
    info.isJobLevelSetting = true;
    info.isRecruitSetting = true;
    info.isItemRankSetting = true;
    info.requiredItemRank = static_cast<unsigned short>(cContextInterface::getContextEquipConst(pInstHm).getItemRankAverage());
    info.itemRankType = 1;
    info.itemRankCheckRoleType = 14;
    nNet::setEntryBoardMemberNum(info, info.memberNum, info.memberNumMin);
    nNet::setupRecommendEntryBoardMember(info, info.memberNum, info.memberNumMin);
}

__attribute__((weak)) void nNet::copyEntryBoardItemInfo(nNet::stEntryBoardItemInfo& to, const nNet::stEntryBoardItemInfo& from) {
    DDON_STUB("nNet::copyEntryBoardItemInfo")
    /* stub */
}

__attribute__((weak)) void nNet::clearRollBit(u32& itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    DDON_STUB("nNet::clearRollBit")
    /* stub */
}

bool nNet::checkRollBit(u32 itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    // Approximate from the ELF
    return ((static_cast<unsigned long>(itemRankCheckRoleType) >> static_cast<unsigned long>(rollType & 31)) & 1ul) != 0;
}

__attribute__((weak)) void nNet::resetPawnFeedback(nNet::stPawnFeedback& feedback) {
    DDON_STUB("nNet::resetPawnFeedback")
    /* stub */
}

u32 nNet::getClientVersion() {
    // Approximate from the ELF
    return static_cast<u32>(static_cast<unsigned long>(static_cast<unsigned short>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSessionChannel() * 256u)) | 0x20200012);
}

nNet::cProgress::~cProgress() {
}

nNet::cResult::~cResult() {
}

void nNet::cResult::init() {
    mError.mCause = 0;
    mError.mNative = 0;
    mState = ::nNet::STATE_INIT;
    mError.mNo = 0;
}

void nNet::cResult::success() {
    mState = ::nNet::STATE_SUCCESS;
}

void nNet::cResult::error() {
    mState = ::nNet::STATE_ERROR;
}

void nNet::cResult::abort() {
    mState = ::nNet::STATE_ABORT;
}

nNet::stEntryBoardItemInfo::stEntryBoardItemInfo() {
    ::nNet::resetEntryBoardInfo(*this);
}

