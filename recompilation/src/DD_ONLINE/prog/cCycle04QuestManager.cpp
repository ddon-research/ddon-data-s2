// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cCycle04QuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cCycleQuestManagerBase.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cNetGameServer.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rNamedParam.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "uCharacter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
bool sortClearTimeBonus(const cCycle04QuestManager::cClearTimeBonus* pObjA, const cCycle04QuestManager::cClearTimeBonus* pObjB, u32 param);

inline cCycle04QuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycle04QuestManager::MyDTI cCycle04QuestManager::DTI("cCycle04QuestManager", &::cCycleQuestManagerBase::DTI, 312ul, 0u, 0u);

inline cCycle04QuestManager::cClearTimeBonus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycle04QuestManager::cClearTimeBonus::MyDTI cCycle04QuestManager::cClearTimeBonus::DTI("cCycle04QuestManager::cClearTimeBonus", &::MtObject::DTI, 16ul, 0u, 0u);

inline cCycle04QuestManager::cRegionBreakReward::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycle04QuestManager::cRegionBreakReward::MyDTI cCycle04QuestManager::cRegionBreakReward::DTI("cCycle04QuestManager::cRegionBreakReward", &::MtObject::DTI, 16ul, 0u, 0u);

bool sortClearTimeBonus(const cCycle04QuestManager::cClearTimeBonus* pObjA, const cCycle04QuestManager::cClearTimeBonus* pObjB, u32 param) {
    return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pObjB) + 8)) >= pObjA->getSeconds();
}

MtObject* cCycle04QuestManager::MyDTI::newInstance() const {
    return new (16u) cCycle04QuestManager;
}

void* cCycle04QuestManager::operator new(size_t sz, u32 align) {
    return cCycle04QuestManager::getAllocator()->memAlloc(sz, align, cCycle04QuestManager::DTI.getID());
}

u32 cCycle04QuestManager::getMainStageNo(nQuest::SCHEDULE_ID cycleContentsScheduleId) const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 3002)) {
            case 0:
            {
                return 416;
            }
            case 1:
            {
                return 409;
            }
            case 2:
            {
                return 424;
            }
            case 3:
            {
                return 416;
            }
            case 4:
            {
                return 114;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

nQuest::CYCLE_CONTENTS_CATEGORY cCycle04QuestManager::getCycleContentsCategory() const {
    return nQuest::CYCLE_CONTENTS_CATEGORY_RAID_BOSS;
}

void cCycle04QuestManager::callbackPhase(void* pPacket) {
    nUserSession::CPacket_S2C_RAID_BOSS_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_RAID_BOSS_NOTICE*>(pPacket);
    nQuest::CYCLE_CONTENTS_PERIOD oldPeriod = nQuest::CYCLE_CONTENTS_PERIOD_NONE;
    nQuest::SCHEDULE_ID cycleContentsScheduleId = nQuest::INVALID_SCHEDULE_ID;
    if (pNoticePacket->RaidBossNoticeDataList().length() != 0) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory = static_cast<nQuest::CYCLE_CONTENTS_SUB_CATEGORY>(pNoticePacket->RaidBossNoticeDataList()[0]->m_Common.m_unCategoryType);
        cycleContentsScheduleId = nQuest::SCHEDULE_ID(pNoticePacket->RaidBossNoticeDataList()[0]->m_Common.m_unCycleContentsScheduleId);
        oldPeriod = getCycleContentsPeriodFromSubCategory(subCategory);
        setCycleContentsPeriod(subCategory, nQuest::CYCLE_CONTENTS_PERIOD_NONE);
        cCycleQuestSubCategoryManager* pSubCategory = getSubCategoryMgr(subCategory);
        if (pSubCategory == nullptr) {
            pSubCategory = new (16u) cCycleQuestSubCategoryManager();
            if (pSubCategory != nullptr) {
                pSubCategory->setParent(this);
                pSubCategory->setSubCategoryType(subCategory);
                pSubCategory->setCycleContentsScheduleId(cycleContentsScheduleId);
                mSubCategory.add(pSubCategory);
            }
        }
        if (pSubCategory != nullptr) {
            pSubCategory->registTask(pNoticePacket->RaidBossNoticeDataList());
        }
    }
    setRewardNothing(false);
    const u32 listNum = pNoticePacket->RaidBossNoticeDataList().length();
    for (u32 i = 0; i < listNum; i++) {
        CDataRaidBossNoticeData* pRaidBoss = pNoticePacket->RaidBossNoticeDataList()[i];
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory = static_cast<nQuest::CYCLE_CONTENTS_SUB_CATEGORY>(pRaidBoss->m_Common.m_unCategoryType);
        setCycleContentsScheduleId(subCategory, nQuest::SCHEDULE_ID(pRaidBoss->m_Common.m_unCycleContentsScheduleId));
        if (pRaidBoss->m_Common.m_ucNoticeType <= nQuest::CYCLE_CONTENTS_PERIOD_RECEIVING) {
            if (oldPeriod != nQuest::CYCLE_CONTENTS_PERIOD_NONE && oldPeriod != pRaidBoss->m_Common.m_ucNoticeType) {
                sQuestManagerExt::getInstance()->releaseEntryBoardChangePhase(nQuest::SCHEDULE_ID(pRaidBoss->m_Common.m_unCycleContentsScheduleId));
            }
            setCycleContentsPeriod(subCategory, static_cast<nQuest::CYCLE_CONTENTS_PERIOD>(pRaidBoss->m_Common.m_ucNoticeType));
            setAcceptReward(pRaidBoss->m_Common.m_bIsGetReward);
        }
    }
    registSituationInfo(cycleContentsScheduleId, pNoticePacket->QuestContentsSituationInfoDetailList());
}

void cCycle04QuestManager::setClearTimeBonus(const ClearTimePointBonusVec& clearTimePointBonus) {
    mClearTimeBonusList.deleteAll(true);
    const u32 num = clearTimePointBonus.length();
    for (u32 i = 0; i < num; i++) {
        const CDataClearTimePointBonus* pBonus = clearTimePointBonus[i];
        if (pBonus != nullptr) {
            cClearTimeBonus* pTimeBonus = new (16u) cClearTimeBonus(pBonus->m_unSeconds, pBonus->m_unRatio);
            if (pTimeBonus != nullptr) {
                mClearTimeBonusList.add(pTimeBonus);
            }
        }
    }
    mClearTimeBonusList.sort(::sortClearTimeBonus, 0);
}

void cCycle04QuestManager::setRaidBossEnemyParam(const CRaidBossEnemyParam& enemyParam) {
    mRaidBossId = enemyParam.m_unRaidBossId;
    mpRaidBossEnemyParam->mHpRate = enemyParam.m_unRateHp;
    mpRaidBossEnemyParam->mHpSub = enemyParam.m_usRateHpPart;
    mpRaidBossEnemyParam->mShrinkEnduranceMain = enemyParam.m_usRateShrinkDef;
    mpRaidBossEnemyParam->mShrinkEnduranceSub = enemyParam.m_usRateShrinkDefPart;
    mpRaidBossEnemyParam->mBlowEnduranceMain = enemyParam.m_usRateBlowDef;
    mpRaidBossEnemyParam->mBlowEnduranceSub = enemyParam.m_usRateBlowDefPart;
    mpRaidBossEnemyParam->mOcdEndurance = enemyParam.m_usRateOcdDef;
    mpRaidBossEnemyParam->mAilmentDamage = enemyParam.m_usRateOcdAtk;
    mpRaidBossEnemyParam->mShakeEnduranceMain = enemyParam.m_usRateShakeDef;
    mpRaidBossEnemyParam->mDownEnduranceMain = enemyParam.m_usRateDownDef;
    mpRaidBossEnemyParam->mPower = enemyParam.m_usRateStr;
    mpRaidBossEnemyParam->mAttackBasePhys = enemyParam.m_usRatePhyAtkBase;
    mpRaidBossEnemyParam->mAttackBaseMagic = enemyParam.m_usRateMagAtkBase;
    mpRaidBossEnemyParam->mDefenceBasePhys = enemyParam.m_usRatePhyDefBase;
    mpRaidBossEnemyParam->mDefenceBaseMagic = enemyParam.m_usRateMagDefBase;
}

void cCycle04QuestManager::setRaidBossHasRegionBreakReward(const HasRegionBreakRewardVec& regionBreakRewardList) {
    mRegionBreakRewardList.deleteAll(true);
    const u32 num = regionBreakRewardList.length();
    for (u32 i = 0; i < num; i++) {
        const CDataHasRegionBreakReward* pReward = regionBreakRewardList[i];
        if (pReward != nullptr) {
            cRegionBreakReward* pBRReward = new (16) cRegionBreakReward(pReward->m_ucRegionNo);
            mRegionBreakRewardList.add(pBRReward);
        }
    }
}

cNamedParam* cCycle04QuestManager::getRaidBossEnemyParam(u32 raidBossId) const {
    if (mRaidBossId == raidBossId) {
        return mpRaidBossEnemyParam;
    } else {
        return nullptr;
    }
}

u32 cCycle04QuestManager::getStartDemoStageNo() const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 3002)) {
            case 0:
            {
                return 416;
            }
            case 1:
            {
                return 409;
            }
            case 2:
            {
                return 424;
            }
            case 3:
            {
                return 416;
            }
            case 4:
            {
                return 114;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

u32 cCycle04QuestManager::getStartDemoNo() const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 3002)) {
            case 0:
            {
                return 5;
            }
            case 3:
            {
                return 300;
            }
            case 4:
            {
                return 0;
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

void cCycle04QuestManager::calcResultPointEx() {
    u32 resultPointEx = 0;
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestDeliveryPointList.length(); i++) {
        resultPointEx += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestDeliveryPointList.at(i)->m_unPoint;
    }
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestPointList.length(); i++) {
        resultPointEx += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestPointList.at(i)->m_unPoint;
    }
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestEnemyPointList.length(); i++) {
        resultPointEx += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestEnemyPointList.at(i)->m_unPoint;
    }
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestPointList.length(); i++) {
        resultPointEx += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestPointList.at(i)->m_unPoint;
    }
    for (u32 i = 0; i < static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestRegionBreakPointList.length(); i++) {
        resultPointEx += static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGetRaidBossPointPacket()->m_QuestPointDetail.m_QuestRegionBreakPointList.at(i)->m_unPoint;
    }
    mNowResultPointEx = resultPointEx;
}

void cCycle04QuestManager::callbackBreakRegion(uCharacter* pCharacter, u32 regionNo) {
    if (pCharacter == nullptr) {
        return;
    }
    bool getsReward = false;
    const u32 rewardNum = mRegionBreakRewardList.length();
    for (u32 i = 0; i < rewardNum; i++) {
        cRegionBreakReward* pReward = mRegionBreakRewardList[i];
        if (pReward == nullptr) {
            continue;
        }
        if (pReward->mRegionNo == regionNo) {
            getsReward = true;
            break;
        }
    }
    if (getsReward) {
        nGUIExt::StringEnemyName enemyName;
        static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyName(enemyName, pCharacter);
        sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 232), nQuest::INVALID_QUEST_ID, enemyName, "", true, 20, false);
    } else {
        nGUIExt::StringEnemyName enemyName;
        static_cast<sGUIExt*>(sGUI::getInstance())->getEnemyName(enemyName, pCharacter);
        sQuestManagerExt::getInstance()->addSystemLog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 234), nQuest::INVALID_QUEST_ID, enemyName, "", true, 20, false);
    }
}

cCycle04QuestManager::cCycle04QuestManager() : cCycleQuestManagerBase("Grand Mission:Raid Boss") {
    mpRaidBossEnemyParam = new (16u) cNamedParam;
    mRaidBossId = 0;
    mRaidBossPlayEndDist = 100.0f;
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotCycle04Phase::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cCycle04QuestManager::callbackPhase));
}

cCycle04QuestManager::~cCycle04QuestManager() {
    if (mClearTimeBonusList.mLength != 0) {
        u32 v0_0 = mClearTimeBonusList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mClearTimeBonusList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mClearTimeBonusList.mpArray[i0_3];
                v1_0 = mClearTimeBonusList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mClearTimeBonusList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mClearTimeBonusList.mpArray));
    }
    mClearTimeBonusList.mpArray = nullptr;
    mClearTimeBonusList.mBufsiz = 0;
    mClearTimeBonusList.mLength = 0;
    if (mRegionBreakRewardList.mLength != 0) {
        u32 v3_0 = mRegionBreakRewardList.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mRegionBreakRewardList.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mRegionBreakRewardList.mpArray[i3_3];
                v4_0 = mRegionBreakRewardList.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mRegionBreakRewardList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mRegionBreakRewardList.mpArray));
    }
    mRegionBreakRewardList.mpArray = nullptr;
    mRegionBreakRewardList.mBufsiz = 0;
    mRegionBreakRewardList.mLength = 0;
    release();
    if (mpRaidBossEnemyParam != nullptr) {
        delete mpRaidBossEnemyParam;
        mpRaidBossEnemyParam = nullptr;
    }
}

MtObject* cCycle04QuestManager::cClearTimeBonus::MyDTI::newInstance() const {
    return new (16u) cCycle04QuestManager::cClearTimeBonus;
}

cCycle04QuestManager::cClearTimeBonus::~cClearTimeBonus() {
}

void cCycle04QuestManager::cClearTimeBonus::createProerty(MtPropertyList& s) {
}

MtObject* cCycle04QuestManager::cRegionBreakReward::MyDTI::newInstance() const {
    return new (16u) cCycle04QuestManager::cRegionBreakReward;
}

const MtDTI& cCycle04QuestManager::getDTI() const {
    return cCycle04QuestManager::DTI;
}

u32 cCycle04QuestManager::getQuestManagerType() const {
    return 7;
}

const MtDTI& cCycle04QuestManager::cClearTimeBonus::getDTI() const {
    return cCycle04QuestManager::cClearTimeBonus::DTI;
}

const MtDTI& cCycle04QuestManager::cRegionBreakReward::getDTI() const {
    return cCycle04QuestManager::cRegionBreakReward::DTI;
}

template MtTypedArray<cCycle04QuestManager::cRegionBreakReward>::~MtTypedArray();

template MtTypedArray<cCycle04QuestManager::cClearTimeBonus>::~MtTypedArray();

