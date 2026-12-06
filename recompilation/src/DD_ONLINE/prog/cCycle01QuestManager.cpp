// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nQuest.h"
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

const MtDTI& cCycle01QuestManager::getDTI() const {
    return cCycle01QuestManager::DTI;
}

void* cCycle01QuestManager::operator new(size_t sz, u32 align) {
    return cCycle01QuestManager::getAllocator()->memAlloc(sz, align, cCycle01QuestManager::DTI.getID());
}

__attribute__((weak)) u32 cCycle01QuestManager::getMainStageNo(nQuest::SCHEDULE_ID cycleContentsScheduleId) const {
    DDON_STUB("cCycle01QuestManager::getMainStageNo")
    return {};
}

u32 cCycle01QuestManager::getQuestManagerType() const {
    return 6;
}

nQuest::CYCLE_CONTENTS_CATEGORY cCycle01QuestManager::getCycleContentsCategory() const {
    return nQuest::CYCLE_CONTENTS_CATEGORY_FORT_DEFENSE;
}

__attribute__((weak)) u32 cCycle01QuestManager::getStartDemoStageNo() const {
    DDON_STUB("cCycle01QuestManager::getStartDemoStageNo")
    return {};
}

__attribute__((weak)) u32 cCycle01QuestManager::getStartDemoNo() const {
    DDON_STUB("cCycle01QuestManager::getStartDemoNo")
    return {};
}

__attribute__((weak)) void cCycle01QuestManager::callbackPhase(void* pPacket) {
    DDON_STUB("cCycle01QuestManager::callbackPhase")
    /* stub */
}

__attribute__((weak)) void cCycle01QuestManager::mainMove() {
    DDON_STUB("cCycle01QuestManager::mainMove")
    /* stub */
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

inline cCycle01QuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCycle01QuestManager::MyDTI cCycle01QuestManager::DTI("cCycle01QuestManager", &::cCycleQuestManagerBase::DTI, 240ul, 0u, 0u);

MtObject* cCycle01QuestManager::MyDTI::newInstance() const {
    return new (16u) cCycle01QuestManager;
}

