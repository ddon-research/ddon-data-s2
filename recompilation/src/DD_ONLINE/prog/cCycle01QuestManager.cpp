// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cCycle01QuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cCycleQuestManagerBase.h"
#include "cCycleQuestSubCategoryManager.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cState.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sChat.h"
#include "sControlManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sQuestManagerExt.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cCycle01QuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycle01QuestManager::MyDTI cCycle01QuestManager::DTI("cCycle01QuestManager", &::cCycleQuestManagerBase::DTI, 240ul, 0u, 0u);

MtObject* cCycle01QuestManager::MyDTI::newInstance() const {
    return new (16u) cCycle01QuestManager;
}

void* cCycle01QuestManager::operator new(size_t sz, u32 align) {
    return cCycle01QuestManager::getAllocator()->memAlloc(sz, align, cCycle01QuestManager::DTI.getID());
}

u32 cCycle01QuestManager::getMainStageNo(nQuest::SCHEDULE_ID cycleContentsScheduleId) const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(cycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 1001)) {
            case 0:
            {
                return 405;
            }
            case 1:
            {
                return 407;
            }
            case 2:
            {
                return 437;
            }
            case 3:
            {
                return 433;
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

nQuest::CYCLE_CONTENTS_CATEGORY cCycle01QuestManager::getCycleContentsCategory() const {
    return nQuest::CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE;
}

u32 cCycle01QuestManager::getStartDemoStageNo() const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 1001)) {
            case 0:
            {
                return 405;
            }
            case 2:
            {
                return 437;
            }
            case 3:
            {
                return 433;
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

u32 cCycle01QuestManager::getStartDemoNo() const {
    cCycleQuestSubCategoryManager* pMgr = getSubCategoryMgr(mPlayCycleContentsScheduleId);
    if (pMgr != nullptr) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY t0 = pMgr->getSubCategoryType();
        switch (static_cast<unsigned int>(t0 - 1001)) {
            case 0:
            {
                return 300;
            }
            case 1:
            {
                return 300;
            }
            case 3:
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

void cCycle01QuestManager::callbackPhase(void* pPacket) {
    nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_FORT_DEFENSE_NOTICE*>(pPacket);
    nQuest::CYCLE_CONTENTS_PERIOD oldPeriod = nQuest::CYCLE_CONTENTS_PERIOD_NONE;
    nQuest::SCHEDULE_ID cycleContentsScheduleId = nQuest::INVALID_SCHEDULE_ID;
    if (pNoticePacket->FortDefenseNoticeDataList().length() > 0) {
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory = static_cast<nQuest::CYCLE_CONTENTS_SUB_CATEGORY>(pNoticePacket->FortDefenseNoticeDataList()[0]->m_Common.m_unCategoryType);
        cycleContentsScheduleId = nQuest::SCHEDULE_ID(pNoticePacket->FortDefenseNoticeDataList()[0]->m_Common.m_unCycleContentsScheduleId);
        oldPeriod = getCycleContentsPeriodFromSubCategory(subCategory);
        setCycleContentsPeriod(subCategory, nQuest::CYCLE_CONTENTS_PERIOD_NONE);
        cCycleQuestSubCategoryManager* pSubCategory = getSubCategoryMgr(subCategory);
        if (pSubCategory == nullptr) {
            pSubCategory = new (16u) cCycleQuestSubCategoryManager;
            if (pSubCategory != nullptr) {
                pSubCategory->setParent(this);
                pSubCategory->setSubCategoryType(subCategory);
                pSubCategory->setCycleContentsScheduleId(cycleContentsScheduleId);
                mSubCategory.add(pSubCategory);
            }
        }
        if (pSubCategory != nullptr) {
            pSubCategory->registTask(pNoticePacket->FortDefenseNoticeDataList());
        }
    }
    setRewardNothing(false);
    const u32 listNum = pNoticePacket->FortDefenseNoticeDataList().length();
    for (u32 i = 0; i < listNum; i++) {
        CDataFortDefenseNoticeData* pFortDef = pNoticePacket->FortDefenseNoticeDataList()[i];
        nQuest::CYCLE_CONTENTS_SUB_CATEGORY subCategory = static_cast<nQuest::CYCLE_CONTENTS_SUB_CATEGORY>(pFortDef->m_Common.m_unCategoryType);
        setCycleContentsScheduleId(subCategory, nQuest::SCHEDULE_ID(pFortDef->m_Common.m_unCycleContentsScheduleId));
        if (pFortDef->m_Common.m_ucNoticeType != nQuest::CYCLE_CONTENTS_NOTICE_TYPE_THROUGHOUT) {
            if (oldPeriod != nQuest::CYCLE_CONTENTS_PERIOD_NONE && oldPeriod != pFortDef->m_Common.m_ucNoticeType) {
                sQuestManagerExt::getInstance()->releaseEntryBoardChangePhase(nQuest::SCHEDULE_ID(pFortDef->m_Common.m_unCycleContentsScheduleId));
            }
            setCycleContentsPeriod(subCategory, static_cast<nQuest::CYCLE_CONTENTS_PERIOD>(pFortDef->m_Common.m_ucNoticeType));
            setAcceptReward(pFortDef->m_Common.m_bIsGetReward);
        }
    }
    registSituationInfo(cycleContentsScheduleId, pNoticePacket->QuestContentsSituationInfoDetailList());
}

cCycle01QuestManager::cCycle01QuestManager() : cCycleQuestManagerBase("Grand Mission:Fort Defense") {
    mWarLevel = 0;
    mAttendHPRateOld = 100.0f;
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotCycle01Phase::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cCycle01QuestManager::callbackPhase));
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotCycle01SituationLevel::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cCycleQuestManagerBase::setDistributSituation));
}

cCycle01QuestManager::~cCycle01QuestManager() {
    this->cCycleQuestManagerBase::release();
}

void cCycle01QuestManager::mainMove() {
    f32 rateHP = 100.0f;
    u32 num = sControlManager::getInstance()->getUnitNum();
    for (u32 i = 0; i < num; i++) {
        uControl* pControl = sControlManager::getInstance()->getUnitDirect(i);
        if (pControl == nullptr || pControl->mCtrlType != 16) {
            continue;
        }
        if (pControl->getObjModel() == nullptr || !pControl->getObjModel()->isSetupPassed()) {
            continue;
        }
        uControlNpc* pControlNpc = static_cast<uControlNpc*>(pControl);
        if (!pControlNpc->isAttend()) {
            continue;
        }
        u32 state = cContextInterface::getStateLive(pControlNpc->getContextInst(), nullptr);
        if (state == cState::STATE_INJURED || state == cState::STATE_LOST || state == cState::STATE_LOST_END) {
            setFailedQuestAnnounce(245);
            failedCycleQuest();
            continue;
        }
        HP_DATATYPE maxHP = cContextInterface::getHpMax(pControlNpc->getContextInst(), nullptr, 0);
        HP_DATATYPE nowHP = cContextInterface::getHp(pControlNpc->getContextInst(), nullptr, 0);
        if (maxHP == 0) {
            continue;
        }
        rateHP = static_cast<f64>(nowHP) / static_cast<f64>(maxHP);
        if (mAttendHPRateOld > 0.2f && rateHP <= 0.2f) {
            sChat::getInstance()->addMessage(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(), 163), sChat::CHAT_FILTER_GROUP_LOCAL_SYSTEM, nullptr, true, nullptr, nullptr, 0, 0, 0, 0, nullptr, nullptr, nullptr, 0);
        }
    }
    mAttendHPRateOld = rateHP;
    cCycleQuestManagerBase::mainMove();
}

const MtDTI& cCycle01QuestManager::getDTI() const {
    return cCycle01QuestManager::DTI;
}

u32 cCycle01QuestManager::getQuestManagerType() const {
    return 6;
}

