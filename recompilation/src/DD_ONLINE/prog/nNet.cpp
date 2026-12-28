// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <stdio.h>
#include <string.h>
#include <system_error>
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
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "sContextManager.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using CCharacterListElement = CDataCharacterListElement;
namespace nNet { namespace CharElement { bool isOnline(const CCharacterListElement& elem); } }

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

bool nNet::CharElement::isOnline(const CCharacterListElement& elem) {
    if (elem.m_ucOnlineStatus <= 12) {
        return static_cast<bool>((2042u >> (elem.m_ucOnlineStatus & 31)) & 1u);
    } else {
        return true;
    }
}

bool nNet::isOnline(u8 onlineStatus) {
    if (onlineStatus <= 12) {
        return static_cast<bool>((2042u >> (onlineStatus & 31)) & 1u);
    } else {
        return true;
    }
}

void nNet::resetClanParam(CClanParam& param) {
    param.m_ClanServerParam.m_unID = 0;
    param.m_ClanUserParam.m_wstrName = "";
    param.m_ClanUserParam.m_wstrShortName = "";
    param.m_ClanServerParam.m_usLv = 1;
    param.m_ClanUserParam.m_ucEmblemMarkType = 1;
    param.m_ClanUserParam.m_ucEmblemBaseType = 1;
    param.m_ClanUserParam.m_ucEmblemBaseMainColor = 1;
    param.m_ClanUserParam.m_ucEmblemBaseSubColor = 2;
    param.m_ClanUserParam.m_unMotto = 2;
    param.m_ClanUserParam.m_unActiveDays = 2;
    param.m_ClanUserParam.m_unActiveTime = 2;
    param.m_ClanUserParam.m_unCharacteristic = 2;
    param.m_ClanUserParam.m_wstrComment = "";
    param.m_ClanUserParam.m_wstrBoardMessage = "";
}

void nNet::copyClanParam2Emblem(const CClanParam& param, nNet::stClanEmblem& emblem) {
    emblem.mark = param.m_ClanUserParam.m_ucEmblemMarkType;
    emblem.base = param.m_ClanUserParam.m_ucEmblemBaseType;
    emblem.baseMainColor = param.m_ClanUserParam.m_ucEmblemBaseMainColor;
    emblem.baseSubColor = param.m_ClanUserParam.m_ucEmblemBaseSubColor;
}

void nNet::copyEmblem2ClanParam(nNet::stClanEmblem& emblem, CClanParam& param) {
    param.m_ClanUserParam.m_ucEmblemMarkType = emblem.mark;
    param.m_ClanUserParam.m_ucEmblemBaseType = emblem.base;
    param.m_ClanUserParam.m_ucEmblemBaseMainColor = emblem.baseMainColor;
    param.m_ClanUserParam.m_ucEmblemBaseSubColor = emblem.baseSubColor;
}

void nNet::resetClanScoutEntryParam(CClanScoutEntryParam& param) {
    param.m_usLv = 1;
    param.m_usMemberNum = 1;
    param.m_unMotto = 2;
    param.m_unActiveDays = 2;
    param.m_unActiveTime = 2;
    param.m_unCharacteristic = 2;
    if (param.m_wstrComment.value == nullptr) {
        return;
    }
    if (static_cast<const void*>("") == static_cast<const void*>(param.m_wstrComment.value->str)) {
        return;
    }
    if (sceAtomicAdd32Relaxed(&param.m_wstrComment.value->ref, -1) == 1) {
        (MtString::mpAllocator)->memFree(static_cast<void*>(param.m_wstrComment.value));
    }
    param.m_wstrComment.value = nullptr;
}

nNet::stEntryBoardItemInfo::stEntryBoardItemInfo() {
    ::nNet::resetEntryBoardInfo(*this);
}

void nNet::resetEntryBoardInfo(nNet::stEntryBoardItemInfo& info) {
    memset(&info, 0, 136);
    info.jobLevelMin = 1;
    if (sGame::getInstance() != nullptr) {
        // workaround
        info.jobLevelMax = sGame::getInstance()->getLimitJobLevel();
    } else {
        info.jobLevelMax = 1;
    }
    info.isJobLevelSetting = true;
    info.itemRankMin = 0;
    info.isItemRankSetting = true;
    info.requiredItemRank = 1;
    info.itemRankType = 1;
    info.itemRankCheckRoleType = 0;
    setRollBit(info.itemRankCheckRoleType, nJob::ROLE_TYPE_TANK);
    setRollBit(info.itemRankCheckRoleType, nJob::ROLE_TYPE_ATTACKER);
    setRollBit(info.itemRankCheckRoleType, nJob::ROLE_TYPE_HEALER);
    info.MemberList.setAutoDelete(true);
    info.MemberList.deleteAll(true);
    info.RecruitList.setAutoDelete(true);
    info.RecruitList.deleteAll(true);
    info.isRecruitSetting = true;
}

void nNet::setRollBit(u32& itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    itemRankCheckRoleType |= getRollBit(rollType);
}

void nNet::setEntryBoardMemberNum(nNet::stEntryBoardItemInfo& info, u32 num, u32 numMin) {
    info.RecruitList.deleteAll(true);
    for (u32 i = 0; i < num; i++) {
        CDataEntryRecruitData* pNewData = new (16u) CDataEntryRecruitData;
        if (pNewData != nullptr) {
            pNewData->m_usID = i + 1;
            pNewData->m_EnableJobList.setAutoDelete(true);
            for (u32 j = nHuman::JOB_ID_TOP; j < nHuman::JOB_ID_END; j++) {
                if (cGUIUtility::GetValidJobIndex(static_cast<nHuman::JOB_ENUM>(j)) != -1) {
                    CDataEntryRecruitJob* pNewJob = new (16u) CDataEntryRecruitJob;
                    if (pNewJob != nullptr) {
                        pNewJob->m_ucjob = j;
                        pNewData->m_EnableJobList.add(pNewJob);
                    }
                }
            }
            info.RecruitList.add(pNewData);
        }
    }
    info.memberNum = info.RecruitList.length();
    if (info.memberNum < numMin) {
        numMin = info.memberNum;
    }
    info.memberNumMin = numMin;
}

bool nNet::compareEntryBoardMember(nNet::stEntryBoardItemInfo& info, nNet::stEntryBoardItemInfo& infoCom, u32 index) {
    if (info.RecruitList.length() != infoCom.RecruitList.length()) {
        return false;
    }
    if (info.RecruitList[index]->m_usID != infoCom.RecruitList[index]->m_usID) {
        return false;
    }
    if (info.RecruitList[index]->m_EnableJobList.length() != infoCom.RecruitList[index]->m_EnableJobList.length()) {
        return false;
    }
    for (u32 i = 0; i < info.RecruitList[index]->m_EnableJobList.length(); i++) {
        bool comp = false;
        for (u32 j = 0; j < infoCom.RecruitList[index]->m_EnableJobList.length(); j++) {
            if (info.RecruitList[index]->m_EnableJobList[i]->m_ucjob == infoCom.RecruitList[index]->m_EnableJobList[j]->m_ucjob) {
                comp = true;
            }
        }
        if (!comp) {
            return false;
        }
    }
    for (u32 i = 0; i < infoCom.RecruitList[index]->m_EnableJobList.length(); i++) {
        bool comp = false;
        for (u32 j = 0; j < info.RecruitList[index]->m_EnableJobList.length(); j++) {
            if (infoCom.RecruitList[index]->m_EnableJobList[i]->m_ucjob == info.RecruitList[index]->m_EnableJobList[j]->m_ucjob) {
                comp = true;
            }
        }
        if (!comp) {
            return false;
        }
    }
    return true;
}

nHuman::ROLE_ENUM nNet::getCompareRole(nNet::stEntryBoardItemInfo& info, u32 index) {
    u32 recruit_num = 0;
    for (u32 j = 0; j < info.RecruitList[index]->m_EnableJobList.length(); j++) {
        if (info.RecruitList[index]->m_EnableJobList[j]->m_ucjob != 0) {
            recruit_num++;
        }
    }
    for (s32 i = nHuman::ROLE_ID_TOP; i < nHuman::ROLE_ID_END; i++) {
        u32 job_num = 0;
        const u32* job_list = sGame::getInstance()->getFromRoleToJob(static_cast<nHuman::ROLE_ENUM>(i), &job_num);
        if (job_num == recruit_num) {
            bool compareRoll = true;
            for (u32 j = 0; j < recruit_num; j++) {
                bool compareJob = false;
                for (u32 k = 0; k < recruit_num; k++) {
                    if (info.RecruitList[index]->m_EnableJobList[j]->m_ucjob == job_list[k]) {
                        compareJob = true;
                    }
                }
                if (!compareJob) {
                    compareRoll = false;
                }
            }
            if (compareRoll) {
                return static_cast<nHuman::ROLE_ENUM>(i);
            }
        }
    }
    return nHuman::ROLE_ID_NONE;
}

void nNet::setupRecommendEntryBoardMember(nNet::stEntryBoardItemInfo& info, u32 num, u32 numMin) {
    info.RecruitList.deleteAll(true);
    cContextInstHm* pContext = sContextManager::getInstance()->getContextMyPlayer();
    cContextPlayerInfo* pInfo = cContextInterface::getContextPlayerInfo(pContext);
    u32 myRole = nHuman::ROLE_ID_ERROR;
    if (pInfo != nullptr) {
        myRole = sGame::getInstance()->getFromJobToRole(static_cast<nHuman::JOB_ENUM>(pInfo->getCurrentJob()));
    }
    u32 recommendList[3];
    for (u32 i = 0; i < 3; i++) {
        if (num == 8) {
            recommendList[i] = (i == 0) ? 4 : 2;
        } else {
            recommendList[i] = (i == 0) ? 2 : 1;
        }
    }
    recommendList[nHuman::getRoleArrayIndex(static_cast<nHuman::ROLE_ENUM>(myRole))]--;
    for (u32 i = 0; i < num; i++) {
        if (i == 0) {
            CDataEntryRecruitData* pNewData = new (16u) CDataEntryRecruitData;
            if (pNewData != nullptr) {
                pNewData->m_usID = 0;
                pNewData->m_EnableJobList.setAutoDelete(true);
                for (u32 j = nHuman::JOB_ID_TOP; j < nHuman::JOB_ID_END; j++) {
                    CDataEntryRecruitJob* pNewJob = new (16u) CDataEntryRecruitJob;
                    if (pNewJob != nullptr) {
                        pNewJob->m_ucjob = j;
                        pNewData->m_EnableJobList.add(pNewJob);
                    }
                }
                info.RecruitList.add(pNewData);
            }
        } else {
            CDataEntryRecruitData* pNewData = new (16u) CDataEntryRecruitData;
            if (pNewData != nullptr) {
                pNewData->m_usID = i + 1;
                pNewData->m_EnableJobList.setAutoDelete(true);
                u32 settingRoleId = nHuman::ROLE_ID_ERROR;
                {
                    u32 j = 0;
                    do {
                        u32 n = recommendList[j];
                        j++;
                        if (n != 0) {
                            recommendList[j - 1] = n - 1;
                            settingRoleId = j;
                            break;
                        }
                    } while (j < 3);
                }
                u32 job_num = 0;
                const u32* job_list = sGame::getInstance()->getFromRoleToJob(static_cast<nHuman::ROLE_ENUM>(settingRoleId), &job_num);
                for (u32 j = nHuman::JOB_ID_TOP; j < nHuman::JOB_ID_END; j++) {
                    CDataEntryRecruitJob* pNewJob = new (16u) CDataEntryRecruitJob;
                    if (pNewJob != nullptr) {
                        pNewJob->m_ucjob = 0;
                        for (u32 k = 0; k < job_num; k++) {
                            if (j == job_list[k]) {
                                pNewJob->m_ucjob = j;
                            }
                        }
                        pNewData->m_EnableJobList.add(pNewJob);
                    }
                }
                info.RecruitList.add(pNewData);
            }
        }
    }
    info.memberNum = info.RecruitList.length();
    if (info.memberNum < numMin) {
        numMin = info.memberNum;
    }
    info.memberNumMin = numMin;
}

void nNet::convBoardItemInfo(nNet::stEntryBoardItemInfo& info, const CEntryItem& item, MT_CTSTR password) {
    resetEntryBoardInfo(info);
    info.entryId = item.m_unID;
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryMemberList(info.MemberList, item.m_EntryMemberList);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(info.RecruitList, item.m_Param.m_EntryRecruitList);
    info.memberNum = info.RecruitList.length();
    u32 numMin = item.m_Param.m_usMinEntryNum;
    if (info.memberNum < numMin) {
        numMin = info.memberNum;
    }
    info.memberNumMin = numMin;
    memset(info.comment, 0, sizeof(info.comment));
    snprintf(info.comment, sizeof(info.comment), "%s", item.m_Param.m_wstrComment.ptr());
    snprintf(info.password, sizeof(info.password), "%s", password);
    info.pawn = item.m_Param.m_bPawnOn;
    info.isPassword = item.m_Param.m_bPasswordOn;
    info.jobLevelMin = item.m_Param.m_nBottomEntryJobLevel;
    info.jobLevelMax = item.m_Param.m_nTopEntryJobLevel;
    if (info.jobLevelMin == 0 || info.jobLevelMax == 0) {
        info.isJobLevelSetting = false;
    }
    info.isRecruitSetting = false;
    for (u32 i = 0; i < info.RecruitList.length(); i++) {
        u32 jobListSize = info.RecruitList[i]->m_EnableJobList.length();
        if (jobListSize == cGUIUtility::GetValidJobNum()) {
            break;
        }
        u32 jobBit = getRecruitJobBit(info.RecruitList, i);
        for (u32 j = 1; j <= 10; j++) {
            if ((jobBit & (1 << j)) == 0) {
                info.isRecruitSetting = true;
                break;
            }
        }
        if (info.isRecruitSetting) {
            break;
        }
    }
    info.itemRankMin = item.m_usBoardRequiredAvgItemRank;
    info.requiredItemRank = item.m_Param.m_usRequiredItemRank;
    info.itemRankType = item.m_Param.m_ucItemRankType;
    info.isItemRankSetting = info.itemRankType != 0;
    info.itemRankCheckRoleType = item.m_Param.m_unItemRankCheckRoleType;
}

u32 nNet::getRecruitJobBit(MtTypedArray<CDataEntryRecruitData>& RecruitList, u32 no) {
    u32 retJob = 0;
    for (u32 i = 0; i < RecruitList.length(); i++) {
        if (RecruitList[i] != nullptr && RecruitList[i]->m_usID == no) {
            EntryRecruitJobVec& recruitJob = RecruitList[i]->m_EnableJobList;
            for (u32 j = 0; j < recruitJob.length(); j++) {
                if (recruitJob[j] != nullptr && recruitJob[j]->m_ucjob != 0) {
                    retJob |= 1 << recruitJob[j]->m_ucjob;
                }
            }
            break;
        }
    }
    return retJob;
}

u32 nNet::getAllJobbit() {
    u32 jobbit = 0;
    for (u32 j = nHuman::JOB_ID_01; j <= nHuman::JOB_ID_10; j++) {
        if (cGUIUtility::GetValidJobIndex(static_cast<nHuman::JOB_ENUM>(j)) != -1) {
            jobbit += 1 << j;
        }
    }
    return jobbit;
}

void nNet::convBoardItemInfoToParam(CEntryItemParam& param, nNet::stEntryBoardItemInfo& info) {
    param.m_bPawnOn = info.pawn;
    if (info.isJobLevelSetting) {
        param.m_nBottomEntryJobLevel = info.jobLevelMin;
        param.m_nTopEntryJobLevel = info.jobLevelMax;
    } else {
        param.m_nBottomEntryJobLevel = 0;
        param.m_nTopEntryJobLevel = 0;
    }
    if (info.isItemRankSetting) {
        param.m_usRequiredItemRank = info.requiredItemRank;
        param.m_ucItemRankType = info.itemRankType;
        param.m_unItemRankCheckRoleType = info.itemRankCheckRoleType;
    } else {
        param.m_usRequiredItemRank = 0;
        param.m_ucItemRankType = 0;
        param.m_unItemRankCheckRoleType = 0;
    }
    param.m_usMinEntryNum = info.memberNumMin;
    param.m_usMaxEntryNum = info.memberNum;
    param.m_wstrComment.copy(info.comment);
    MtTypedArray<CDataEntryRecruitData>* pRecruit;
    nNet::stEntryBoardItemInfo tmpInfo;
    if (info.isRecruitSetting) {
        for (u32 i = 0; i < info.RecruitList.length(); i++) {
            bool blank = true;
            for (u32 j = 0; j < info.RecruitList.at(i)->m_EnableJobList.length(); j++) {
                if (info.RecruitList.at(i)->m_EnableJobList.at(j)->m_ucjob != 0) {
                    blank = false;
                    break;
                }
            }
            if (blank) {
                u32 count = 0;
                for (u32 j = nHuman::JOB_ID_TOP; j < nHuman::JOB_ID_END; j++) {
                    if (cGUIUtility::GetValidJobIndex(static_cast<nHuman::JOB_ENUM>(j)) != -1) {
                        if (count < info.RecruitList.at(i)->m_EnableJobList.length()) {
                            if (info.RecruitList.at(i)->m_EnableJobList[count] != nullptr) {
                                info.RecruitList.at(i)->m_EnableJobList[count]->m_ucjob = j;
                            }
                            count++;
                        }
                    }
                }
                for (u32 j = count; j < info.RecruitList.at(i)->m_EnableJobList.length(); j++) {
                    if (info.RecruitList.at(i)->m_EnableJobList[j] != nullptr) {
                        info.RecruitList.at(i)->m_EnableJobList[j]->m_ucjob = 0;
                    }
                }
            }
        }
        pRecruit = &info.RecruitList;
    } else {
        nNet::resetEntryBoardInfo(tmpInfo);
        nNet::setEntryBoardMemberNum(tmpInfo, info.memberNum, info.memberNumMin);
        pRecruit = &tmpInfo.RecruitList;
    }
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->copyEntryRecruitList(param.m_EntryRecruitList, *pRecruit);
}

const CEntryMemberData* nNet::getMemberInfo(nNet::stEntryBoardItemInfo& info, u32 characterId) {
    if (info.MemberList.mLength != 0) {
        u32 i = 0;
        do {
            CEntryMemberData* pMember = static_cast<CEntryMemberData*>(info.MemberList.getBuffer()[static_cast<int>(i)]);
            if (pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID == characterId) {
                return pMember;
            }
            i += 1u;
        } while (i < info.MemberList.mLength);
    }
    return nullptr;
}

void nNet::addMemberBoardItem(nNet::stEntryBoardItemInfo& info, const CEntryMemberData& member) {
    u32 v0_4 = info.MemberList.mLength;
    if (v0_4 != 0) {
        MtObject* * v0_5 = info.MemberList.getBuffer();
        u16 v0_0 = member.m_usID;
        for (unsigned int i0_2 = 0;;) {
            CEntryMemberData* pMember = static_cast<CEntryMemberData*>(v0_5[static_cast<int>(i0_2)]);
            if (pMember->m_usID == v0_0) {
                pMember->m_CharacterListElement = member.m_CharacterListElement;
                return;
            } else {
                if ((i0_2 + 1u) < v0_4) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void nNet::removeMemberBoardItem(nNet::stEntryBoardItemInfo& info, const CEntryMemberData& member) {
    u32 v0_5 = info.MemberList.mLength;
    if (v0_5 != 0) {
        MtObject* * v0_1 = info.MemberList.getBuffer();
        u16 v0_3 = member.m_usID;
        for (unsigned int i0_2 = 0;;) {
            CEntryMemberData* pMember = static_cast<CEntryMemberData*>(v0_1[static_cast<int>(i0_2)]);
            if (pMember->m_usID != v0_3) {
                if ((i0_2 + 1u) < v0_5) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            } else {
                pMember->m_CharacterListElement.m_BaseInfo.m_unCharacterID = 0;
                return;
            }
        }
    }
}

void nNet::setBoardItemInfoRecommend(nNet::stEntryBoardItemInfo& info) {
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

void nNet::copyEntryBoardItemInfo(nNet::stEntryBoardItemInfo& to, const nNet::stEntryBoardItemInfo& from) {
    resetEntryBoardInfo(to);
    to.memberNum = from.memberNum;
    to.memberNumMin = from.memberNumMin;
    to.entryId = from.entryId;
    strcpy(to.password, from.password);
    strcpy(to.comment, from.comment);
    to.pawn = from.pawn;
    to.isPassword = from.isPassword;
    to.jobLevelMin = from.jobLevelMin;
    to.jobLevelMax = from.jobLevelMax;
    to.isJobLevelSetting = from.isJobLevelSetting;
    to.MemberList.setAutoDelete(true);
    to.MemberList.deleteAll(true);
    for (u32 i = 0; i < from.MemberList.length(); i++) {
        CDataEntryMemberData* pData = new (16u) CDataEntryMemberData;
        to.MemberList.add(pData);
        pData->m_bIsReady = from.MemberList.at(i)->m_bIsReady;
        pData->m_usID = from.MemberList.at(i)->m_usID;
        pData->m_CharacterListElement = from.MemberList.at(i)->m_CharacterListElement;
    }
    to.RecruitList.setAutoDelete(true);
    to.RecruitList.deleteAll(true);
    for (u32 i = 0; i < from.RecruitList.length(); i++) {
        CDataEntryRecruitData* pData = new (16u) CDataEntryRecruitData;
        to.RecruitList.add(pData);
        pData->m_usID = from.RecruitList.at(i)->m_usID;
        pData->m_EnableJobList.setAutoDelete(true);
        pData->m_EnableJobList.deleteAll(true);
        for (u32 j = 0; j < from.RecruitList.at(i)->m_EnableJobList.length(); j++) {
            CDataEntryRecruitJob* pJob = new (16u) CDataEntryRecruitJob;
            pData->m_EnableJobList.add(pJob);
            pJob->m_ucjob = from.RecruitList.at(i)->m_EnableJobList.at(j)->m_ucjob;
        }
    }
    to.isRecruitSetting = from.isRecruitSetting;
    to.itemRankMin = from.itemRankMin;
    to.isItemRankSetting = from.isItemRankSetting;
    to.requiredItemRank = from.requiredItemRank;
    to.itemRankType = from.itemRankType;
    to.itemRankCheckRoleType = from.itemRankCheckRoleType;
}

void nNet::clearRollBit(u32& itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    itemRankCheckRoleType &= ~getRollBit(rollType);
}

bool nNet::checkRollBit(u32 itemRankCheckRoleType, nJob::E_ROLE_TYPE rollType) {
    return ((itemRankCheckRoleType >> (rollType & 31)) & 1u) != 0;
}

void nNet::resetPawnFeedback(nNet::stPawnFeedback& feedback) {
    feedback.mFeedbackData[0].mIsValid = false;
    feedback.mFeedbackData[0].mRank = 3;
    feedback.mFeedbackData[0].mComment = static_cast<unsigned char>((MtRandom::instance.nrand() % 3u) + 1u);
    feedback.mFeedbackData[1].mIsValid = false;
    feedback.mFeedbackData[1].mRank = 3;
    feedback.mFeedbackData[1].mComment = static_cast<unsigned char>((MtRandom::instance.nrand() % 3u) + 1u);
    feedback.mFeedbackData[2].mIsValid = false;
    feedback.mFeedbackData[2].mRank = 3;
    feedback.mFeedbackData[2].mComment = static_cast<unsigned char>((MtRandom::instance.nrand() % 3u) + 1u);
}

u32 nNet::getClientVersion() {
    return static_cast<u32>(static_cast<unsigned short>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->getSessionChannel() * 256u) | 538968082);
}

nNet::cProgress::~cProgress() {
}

