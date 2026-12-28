// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "cGUIExtNetMgr.h"
#include "Protocol/PacketData/Achievement.h"
#include "Protocol/PacketData/CharacterCommon.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Item.h"
#include "Protocol/PacketData/JobMaster.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Skill.h"
#include "cNetGameServer.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAcquirement.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cGUIExtNetMgr::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIExtNetMgr::MyDTI cGUIExtNetMgr::DTI("cGUIExtNetMgr", &::MtObject::DTI, 11088ul, 0u, 0u);

MtObject* cGUIExtNetMgr::MyDTI::newInstance() const {
    return new (16u) cGUIExtNetMgr;
}

cGUIExtNetMgr::cGUIExtNetMgr() : mIsComplete(true), mServerCommandId(0), mRequestId(0) {
}

cGUIExtNetMgr::~cGUIExtNetMgr() {
}

void cGUIExtNetMgr::move() {
    if (mIsComplete) {
        return;
    }
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
        return;
    }
    if (mServerCommandId != 0) {
        moveWaitServer();
        if (mServerCommandId == 0) {
            moveNextRequest();
        }
    } else {
        moveNextRequest();
    }
}

__attribute__((weak)) void cGUIExtNetMgr::moveWaitServer() {
    DDON_STUB("cGUIExtNetMgr::moveWaitServer")
    /* stub */
}

__attribute__((weak)) void cGUIExtNetMgr::moveNextRequest() {
    DDON_STUB("cGUIExtNetMgr::moveNextRequest")
    /* stub */
}

void cGUIExtNetMgr::initCustomSkill(cGUIExtNetMgr::_REQData* pData) {
    const u32 job_index = sGUIExt::getJobArrayIndex(pData->Param);
    SkillParamVec& skill_list = mData.CustomSkillParam[job_index];
    skill_list.deleteAll(true);
    const nUserSession::CPacket_S2C_GET_ACQUIRABLE_SKILL_LIST_RES* pList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetAcquirableSkillListPacket();
    if (pList != nullptr) {
        const SkillParamVec& list = pList->m_SkillParamList;
        const CDataSkillParam* pParam = nullptr;
        CDataSkillParam* pAddParam = nullptr;
        for (u32 i = 0; i < list.length(); i++) {
            pParam = list[i];
            if (pParam != nullptr) {
                pAddParam = new (16u) CDataSkillParam(*pParam);
                pAddParam->m_Param.clear(true);
                pAddParam->m_Param.setAutoDelete(true);
                for (u32 j = 0; j < pParam->m_Param.length(); j++) {
                    pAddParam->m_Param.add(new (16u) CDataSkillLevelParam(*pParam->m_Param[j]));
                }
                skill_list.add(pAddParam);
            }
        }
    }
    mData.ReceiveCustomSkillParam[job_index] = true;
}

__attribute__((weak)) void cGUIExtNetMgr::initAbility(cGUIExtNetMgr::_REQData* pData) {
    DDON_STUB("cGUIExtNetMgr::initAbility")
    /* stub */
}

void cGUIExtNetMgr::initSetCustomSkill(cGUIExtNetMgr::_REQData* pData) {
    SetAcquirementParamVec& set_skill_list = mData.SetCustomSkill[sGUIExt::getJobArrayIndex(pData->Param)];
    set_skill_list.deleteAll(true);
    const nUserSession::CPacket_S2C_GET_SET_SKILL_LIST_RES* pList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetSetSkillListPacket();
    if (pList != nullptr) {
        const SetAcquirementParamVec& list = pList->m_SetAcquirementParamList;
        for (u32 i = 0; i < list.length(); i++) {
            set_skill_list.add(new (16u) CDataSetAcquirementParam(*list[i]));
        }
    }
    mData.ReceiveSetCustomSkill |= 1 << pData->Param;
}

void cGUIExtNetMgr::initPawnSetCustomSkill(cGUIExtNetMgr::_REQData* pData) {
    SetAcquirementParamVec& set_skill_list = mData.PawnSetCustomSkill[sGUIExt::getJobArrayIndex(pData->Param)];
    set_skill_list.deleteAll(true);
    const nUserSession::CPacket_S2C_GET_PAWN_SET_SKILL_LIST_RES* pList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPawnSetSkillListPacket();
    if (pList != nullptr) {
        const SetAcquirementParamVec& list = pList->m_SetAcquirementParamList;
        for (u32 i = 0; i < list.length(); i++) {
            set_skill_list.add(new (16u) CDataSetAcquirementParam(*list[i]));
        }
    }
    mData.ReceivePawnSetCustomSkill |= 1 << pData->Param;
}

const SkillParamVec& cGUIExtNetMgr::getCustomSkillParam(u32 JobId) {
    return mData.CustomSkillParam[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(JobId))];
}

bool cGUIExtNetMgr::isReceiveCustomSkillParam(u32 JobId) {
    return mData.ReceiveCustomSkillParam[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(JobId))];
}

const cGUIExtNetMgr::BasicAbilityInfo& cGUIExtNetMgr::getAbilityParam(u32 abilityId) {
    if (abilityId <= 499u) {
        return mData.AbilityParam[abilityId];
    } else {
        return mData.AbilityParam[0];
    }
}

void cGUIExtNetMgr::setupAbilityParam(rAcquirement::rAbilityData* pData) {
    u32 pawn_disable_ability_index = 0;
    memset(mData.PawnDisableAbility, 0, sizeof(mData.PawnDisableAbility));
    if (pData != nullptr) {
        const u32 data_num = pData->getDataNum();
        for (u32 i = 0; i < data_num; i++) {
            const rAcquirement::cAbilityData* pAbilityData = pData->getData(i);
            if (pAbilityData != nullptr && pAbilityData->mId != 0 && pAbilityData->mId < BasicAbilityMax) {
                BasicAbilityInfo& info = mData.AbilityParam[pAbilityData->mId];
                info.mMsgIndex = pAbilityData->mMsgNameIndex;
                info.mIconId = pAbilityData->mIconId;
                info.mCost = pAbilityData->mCost;
                info.mSortNo = pAbilityData->mSortNo;
                if (pAbilityData->mIsPawnDisable && pawn_disable_ability_index < PawnDisableAbilityMax) {
                    mData.PawnDisableAbility[pawn_disable_ability_index++] = pAbilityData->mId;
                }
            }
        }
    }
}

const LearnedAcquirementParamVec& cGUIExtNetMgr::getLearnedCustomSkill() {
    const nUserSession::CPacket_S2C_GET_LEARNED_SKILL_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetLearnedSkillListPacket();
    return *((pData == nullptr) ? (&dummy_learned_custom_skill) : (&pData->m_LearnedAcquirementParamList));
}

const NormalSkillParamVec& cGUIExtNetMgr::getLearnedNormalSkill() {
    const nUserSession::CPacket_S2C_GET_LEARNED_NORMAL_SKILL_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetLearnedNormalSkillListPacket();
    return *((pData == nullptr) ? (&dummy_learned_normal_skill) : (&pData->m_NormalSkillParamList));
}

const LearnedAcquirementParamVec& cGUIExtNetMgr::getLearnedAbility() {
    const nUserSession::CPacket_S2C_GET_LEARNED_ABILITY_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetLearnedAbilityList();
    return *((pData == nullptr) ? (&dummy_learned_ability) : (&pData->m_LearnedAcquirementParamList));
}

const SetAcquirementParamVec& cGUIExtNetMgr::getSetCustomSkill(u32 JobId) {
    return mData.SetCustomSkill[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(JobId))];
}

const SetAcquirementParamVec& cGUIExtNetMgr::getSetAbility() {
    const nUserSession::CPacket_S2C_GET_SET_ABILITY_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetSetAbilityList();
    return *((pData == nullptr) ? (&dummy_set_ability) : (&pData->m_SetAcquirementParamList));
}

const PresetAbilityParamVec& cGUIExtNetMgr::getPresetAbility() {
    const nUserSession::CPacket_S2C_GET_PRESET_ABILITY_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPresetAbilityListPacket();
    return *((pData == nullptr) ? (&dummy_preset_ability) : (&pData->m_PresetAbilityParamList));
}

u32 cGUIExtNetMgr::getAbilityCost() {
    const nUserSession::CPacket_S2C_GET_ABILITY_COST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getAbilityCostPacket();
    if (pData != nullptr) {
        return pData->CostMax();
    } else {
        return 9999;
    }
}

const JobChangeInfoVec& cGUIExtNetMgr::getJobChangeList() {
    const nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetJobChangeListPacket();
    return *((pData == nullptr) ? (&dummy_jobchange_list) : (&pData->m_JobChangeInfo));
}

const JobChangeInfoVec& cGUIExtNetMgr::getJobReleaseList() {
    const nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetJobChangeListPacket();
    return *((pData == nullptr) ? (&dummy_jobchange_list) : (&pData->m_JobReleaseInfo));
}

const PawnJobChangeInfoVec& cGUIExtNetMgr::getPawnJobChangeList() {
    const nUserSession::CPacket_S2C_GET_JOB_CHANGE_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetJobChangeListPacket();
    return *((pData == nullptr) ? (&dummy_pawn_jobchange_list) : (&pData->m_PawnJobChangeInfoList));
}

u32 cGUIExtNetMgr::getDogmaOrbPageParcent(u32 Page) const {
    return calcDogmaOrbPageParcent(&mData.DogmaOrb[Page]);
}

u32 cGUIExtNetMgr::calcDogmaOrbPageParcent(const cGUIExtNetMgr::DogmaOrbInfo* pInfo) const {
    u32 num = pInfo->Tree.calcBitNum();
    for (u32 idx = 0; idx < 4; idx++) {
        num += pInfo->Branch[idx].calcBitNum();
    }
    return num * 100 / 37;
}

u32 cGUIExtNetMgr::getPawnDogmaOrbPageParcent(u32 Page) const {
    return calcDogmaOrbPageParcent(&mData.PawnDogmaOrb[Page]);
}

const LearnedAcquirementParamVec& cGUIExtNetMgr::getPawnLearnedCustomSkill() {
    const nUserSession::CPacket_S2C_GET_PAWN_LEARNED_SKILL_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPawnLearnedSkillListPacket();
    return *((pData == nullptr) ? (&dummy_learned_custom_skill) : (&pData->m_LearnedAcquirementParamList));
}

const NormalSkillParamVec& cGUIExtNetMgr::getPawnLearnedNormalSkill() {
    const nUserSession::CPacket_S2C_GET_PAWN_LEARNED_NORMAL_SKILL_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPawnLearnedNormalSkillListPacket();
    return *((pData == nullptr) ? (&dummy_learned_normal_skill) : (&pData->m_NormalSkillParamList));
}

const LearnedAcquirementParamVec& cGUIExtNetMgr::getPawnLearnedAbility() {
    const nUserSession::CPacket_S2C_GET_PAWN_LEARNED_ABILITY_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPawnLearnedAbilityList();
    return *((pData == nullptr) ? (&dummy_learned_ability) : (&pData->m_LearnedAcquirementParamList));
}

const SetAcquirementParamVec& cGUIExtNetMgr::getPawnSetCustomSkill(u32 JobId) {
    return mData.PawnSetCustomSkill[nHuman::getJobArrayIndex(static_cast<nHuman::JOB_ENUM>(JobId))];
}

const SetAcquirementParamVec& cGUIExtNetMgr::getPawnSetAbility() {
    const nUserSession::CPacket_S2C_GET_PAWN_SET_ABILITY_LIST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetPawnSetAbilityList();
    return *((pData == nullptr) ? (&dummy_set_ability) : (&pData->m_SetAcquirementParamList));
}

u32 cGUIExtNetMgr::getPawnAbilityCost() {
    const nUserSession::CPacket_S2C_GET_PAWN_ABILITY_COST_RES* pData = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnAbilityCostPacket();
    if (pData != nullptr) {
        return pData->CostMax();
    } else {
        return 9999;
    }
}

void cGUIExtNetMgr::setupPresetEquipList(const EquipPresetVec& List) {
    for (u32 i = 0; i < PresetEquipMax; i++) {
        PresetEquipInfo& info = mData.PresetEquipList[i];
        info.JobId = 0;
        info.Name = nullptr;
        for (u32 j = 0; j < 17; j++) {
            PresetEquip& equip = info.Equip[j];
            equip.UID = nullptr;
            equip.ItemId = 0;
        }
    }
    for (u32 i = 0; i < List.length(); i++) {
        setupPresetEquipInfo(List[i]);
    }
}

void cGUIExtNetMgr::setupPresetEquipInfo(const CEquipPreset* pData) {
    if (pData == nullptr) {
        return;
    }
    if (pData->m_unPresetNo != 0 && pData->m_unPresetNo <= PresetEquipMax) {
    PresetEquipInfo& info = mData.PresetEquipList[pData->m_unPresetNo - 1];
    info.JobId = pData->m_ucJob;
    info.Name = pData->m_wstrPresetName;
    for (u32 i = 0; i < 17; i++) {
        info.Equip[i].UID = "";
        info.Equip[i].ItemId = 0;
    }
    const MtTypedArray<CDataPresetEquipInfo>& list = pData->m_PresetEquipInfoList;
    for (u32 i = 0; i < list.length(); i++) {
        const CDataPresetEquipInfo* pList = list[i];
        if (pList != nullptr) {
            const u32 index = static_cast<sGUIExt*>(sGUI::getInstance())->getEquipSlotTableIndexFromEquipSlotType(pList->m_ucEquipSlotNo);
            if (index < 17) {
                info.Equip[index].UID = pList->m_wstrItemUID;
                info.Equip[index].ItemId = pList->m_unItemID;
            }
        }
    }
    const MtTypedArray<CDataEquipJobItem>& list2 = pData->m_PresetJobItemList;
    for (u32 i = 0; i < list2.length(); i++) {
        const CDataEquipJobItem* pList = list2[i];
        if (pList != nullptr && (pList->m_ucEquipSlotNo == 1 || pList->m_ucEquipSlotNo == 2)) {
            const u32 slot_type = pList->m_ucEquipSlotNo == 1 ? 17 : 18;
            const u32 index = static_cast<sGUIExt*>(sGUI::getInstance())->getEquipSlotTableIndexFromEquipSlotType(slot_type);
            if (index < 17) {
                info.Equip[index].ItemId = pList->m_unJobItemID;
            }
        }
    }
    }
}

void cGUIExtNetMgr::setPresetEquipName(s32 PresetNo, MT_CTSTR Name) {
    if (PresetNo == 0) {
        return;
    }
    if (PresetNo <= 10) {
        if (Name != mData.PresetEquipList[PresetNo - 1].Name.ptr()) {
            if (mData.PresetEquipList[PresetNo - 1].Name.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mData.PresetEquipList[PresetNo - 1].Name.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mData.PresetEquipList[PresetNo - 1].Name.value));
                }
                mData.PresetEquipList[PresetNo - 1].Name.value = nullptr;
            }
            if (Name != nullptr) {
                size_t t0 = strlen(Name);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                    mData.PresetEquipList[PresetNo - 1].Name.value = static_cast<MtString::STRING*>(t1);
                    mData.PresetEquipList[PresetNo - 1].Name.value->ref = 1;
                    mData.PresetEquipList[PresetNo - 1].Name.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mData.PresetEquipList[PresetNo - 1].Name.value->str), Name);
                } else {
                    mData.PresetEquipList[PresetNo - 1].Name.value = nullptr;
                }
            } else {
                mData.PresetEquipList[PresetNo - 1].Name.value = nullptr;
            }
        }
    }
}

const cGUIExtNetMgr::PresetEquipInfo& cGUIExtNetMgr::getPresetEquipInfo(u32 PresetNo) {
    if (PresetNo != 0) {
        if (PresetNo <= 10u) {
            return mData.PresetEquipList[PresetNo - 1u];
        }
    }
    return mData.PresetEquipList[0];
}

void cGUIExtNetMgr::setupWarpPointList(const CommonU32Vec& List) {
    WarpPoint& warp_point = mData.WarpPointList;
    memset(&warp_point, 0, sizeof(warp_point));
    for (u32 i = 0; i < List.length(); i++) {
        CDataCommonU32* pParam = List[i];
        if (pParam != nullptr) {
            addWarpPointList(pParam->m_unvalue);
        }
    }
}

void cGUIExtNetMgr::addWarpPointList(u32 Id) {
    WarpPoint& warp_point = mData.WarpPointList;
    if (warp_point.Num >= WarpPointMax) {
        return;
    }
    for (u32 i = 0; i < warp_point.Num; i++) {
        if (warp_point.Id[i] == Id) {
            return;
        }
    }
    warp_point.Id[warp_point.Num] = Id;
    warp_point.Num++;
}

void cGUIExtNetMgr::setArisenCardProfile(const CDataArisenProfile& Profile) {
    mArisenCardData.m_ucBackgroundID = Profile.m_ucBackgroundID;
    mArisenCardData.m_Title.m_unIndex = Profile.m_Title.m_unIndex;
    mArisenCardData.m_Title.m_unUid = Profile.m_Title.m_unUid;
    mArisenCardData.m_usMotionID = Profile.m_usMotionID;
    mArisenCardData.m_unMotionFrameNo = Profile.m_unMotionFrameNo;
}

void cGUIExtNetMgr::setArisenCardComment(MtString& Comment) {
    mArisenCardComment = Comment;
}

bool cGUIExtNetMgr::isExitRequest(u32 ReqID) {
    return this->mIsComplete || checkAfterRequest(this->mRequestId, ReqID) == this->mRequestId;
}

u32 cGUIExtNetMgr::checkAfterRequest(u32 ReqID1, u32 ReqID2) {
    return (ReqID2 < ReqID1) ? ReqID1 : ReqID2;
}

const MtDTI& cGUIExtNetMgr::getDTI() const {
    return cGUIExtNetMgr::DTI;
}

cGUIExtNetMgr::_DLData::_DLData() : ReceiveAbilityParam(0u), ReceiveSetCustomSkill(0u), ReceivePawnSetCustomSkill(0u), ReceiveSkillAbilityPawnId(0u), ReceiveCustomSkill(false), ReceiveNormalSkill(false), ReceiveAbility(false), ReceiveSetAbility(false), ReceivePresetAbility(false), ReceiveAbilityCost(false), ReceiveDogmaOrb(false), ReceiveOrbGainExtendParam(false), ReceivePawnDogmaOrb(false), ReceivePawnCustomSkill(false), ReceivePawnNormalSkill(false), ReceivePawnAbility(false), ReceivePawnSetAbility(false), ReceivePawnAbilityCost(false), ReceivePresetEquip(false), ReceiveGetCogId(false), DogmaOrb(), PawnDogmaOrb(), ReleasedJobBit(0u) {
    for (u32 i = 0; i < 10; i++) {
        CustomSkillParam[i].setAutoDelete(true);
        SetCustomSkill[i].setAutoDelete(true);
        PawnSetCustomSkill[i].setAutoDelete(true);
    }
    memset(PawnDisableAbility, 0, sizeof(PawnDisableAbility));
}

void cGUIExtNetMgr::clearReceiveFlags() {
    mData.ReceiveAbilityParam = 0;
    mData.ReceiveSetCustomSkill = 0;
    mData.ReceivePawnDogmaOrb = false;
    mData.ReceivePawnSetCustomSkill = 0;
    mData.ReceiveDogmaOrb = false;
    mData.ReceivePresetAbility = false;
    mData.ReceiveAbilityCost = false;
    mData.ReceiveCustomSkill = false;
    mData.ReceiveNormalSkill = false;
    mData.ReceiveAbility = false;
    mData.ReceiveSetAbility = false;
    mData.ReceiveGetCogId = false;
    mData.ReceivePawnAbilityCost = false;
    mData.ReceivePresetEquip = false;
    mData.ReceivePawnCustomSkill = false;
    mData.ReceivePawnNormalSkill = false;
    mData.ReceivePawnAbility = false;
    mData.ReceivePawnSetAbility = false;
    u32 idx = 0;
    u32 v1_0;
    unsigned int i1_3;
    u32 v2_0;
    u32 v4_0;
    unsigned int i4_7;
    u32 v5_0;
    u32 v7_0;
    unsigned int i7_3;
    u32 v8_0;
    for (;;) {
        mData.ReceiveCustomSkillParam[idx] = false;
        if (mData.CustomSkillParam[idx].mLength != 0) {
            v1_0 = mData.CustomSkillParam[idx].mLength;
            i1_3 = 0;
            for (;;) {
                if (mData.CustomSkillParam[idx].mpArray[i1_3] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mData.CustomSkillParam[idx].mpArray[i1_3];
                    v2_0 = mData.CustomSkillParam[idx].mLength;
                }
                if ((i1_3 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mData.CustomSkillParam[idx].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mData.CustomSkillParam[idx].mpArray));
        }
        mData.CustomSkillParam[idx].mpArray = nullptr;
        mData.CustomSkillParam[idx].mBufsiz = 0;
        mData.CustomSkillParam[idx].mLength = 0;
        if (mData.SetCustomSkill[idx].mLength != 0) {
            v4_0 = mData.SetCustomSkill[idx].mLength;
            i4_7 = 0;
            for (;;) {
                if (mData.SetCustomSkill[idx].mpArray[i4_7] == nullptr) {
                    v5_0 = v4_0;
                } else {
                    delete mData.SetCustomSkill[idx].mpArray[i4_7];
                    v5_0 = mData.SetCustomSkill[idx].mLength;
                }
                if ((i4_7 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mData.SetCustomSkill[idx].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mData.SetCustomSkill[idx].mpArray));
        }
        mData.SetCustomSkill[idx].mpArray = nullptr;
        mData.SetCustomSkill[idx].mBufsiz = 0;
        mData.SetCustomSkill[idx].mLength = 0;
        if (mData.PawnSetCustomSkill[idx].mLength != 0) {
            v7_0 = mData.PawnSetCustomSkill[idx].mLength;
            i7_3 = 0;
            for (;;) {
                if (mData.PawnSetCustomSkill[idx].mpArray[i7_3] == nullptr) {
                    v8_0 = v7_0;
                } else {
                    delete mData.PawnSetCustomSkill[idx].mpArray[i7_3];
                    v8_0 = mData.PawnSetCustomSkill[idx].mLength;
                }
                if ((i7_3 + 1u) < v8_0) {
                    v7_0 = v8_0;
                    i7_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mData.PawnSetCustomSkill[idx].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mData.PawnSetCustomSkill[idx].mpArray));
        }
        mData.PawnSetCustomSkill[idx].mpArray = nullptr;
        mData.PawnSetCustomSkill[idx].mBufsiz = 0;
        mData.PawnSetCustomSkill[idx].mLength = 0;
        if ((idx + 1u) != 10) {
            idx = idx + 1u;
        } else {
            break;
        }
    }
}

template MtTypedArray<CDataNormalSkillParam>::~MtTypedArray();

template MtTypedArray<CDataPawnJobChangeInfo>::~MtTypedArray();

template MtTypedArray<CDataJobChangeInfo>::~MtTypedArray();

template MtTypedArray<CDataPresetAbilityParam>::~MtTypedArray();

template MtTypedArray<CDataSetAcquirementParam>::~MtTypedArray();

template MtTypedArray<CDataLearnedAcquirementParam>::~MtTypedArray();

template MtTypedArray<CDataSkillLevelParam>::~MtTypedArray();

template MtTypedArray<CDataSkillParam>::~MtTypedArray();

