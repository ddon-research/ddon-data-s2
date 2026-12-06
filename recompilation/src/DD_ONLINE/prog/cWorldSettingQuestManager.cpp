// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cWorldSettingQuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cQuestManagerBase.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "nQuest.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cWorldSettingQuestManager::getDTI() const {
    return cWorldSettingQuestManager::DTI;
}

void* cWorldSettingQuestManager::operator new(size_t sz, u32 align) {
    return cWorldSettingQuestManager::getAllocator()->memAlloc(sz, align, cWorldSettingQuestManager::DTI.getID());
}

u32 cWorldSettingQuestManager::getQuestManagerType() const {
    return 5;
}

void cWorldSettingQuestManager::onQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::onMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onMyLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::offQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::offMyQuestLayoutFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offMyLayoutFlag(flagNo);
}

void cWorldSettingQuestManager::onQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onFlag(flagNo);
}

void cWorldSettingQuestManager::onMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->onMyFlag(flagNo);
}

void cWorldSettingQuestManager::offQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offFlag(flagNo);
}

void cWorldSettingQuestManager::offMyQuestFlag(nQuest::QUEST_ID questId, u32 flagNo) {
    cQuestTask* pTask = getQuestTask(questId);
    if (pTask == nullptr) {
        return;
    }
    pTask->offMyFlag(flagNo);
}

__attribute__((weak)) void cWorldSettingQuestManager::getQuestList() {
    DDON_STUB("cWorldSettingQuestManager::getQuestList")
    /* stub */
}

__attribute__((weak)) void cWorldSettingQuestManager::registQuestList() {
    DDON_STUB("cWorldSettingQuestManager::registQuestList")
    /* stub */
}

__attribute__((weak)) void cWorldSettingQuestManager::registTask(const WorldManageQuestOrderListVec& list) {
    DDON_STUB("cWorldSettingQuestManager::registTask")
    /* stub */
}

__attribute__((weak)) void cWorldSettingQuestManager::callbackGetWorldManageQuestList(void* pPacket) {
    DDON_STUB("cWorldSettingQuestManager::callbackGetWorldManageQuestList")
    /* stub */
}

cWorldSettingQuestManager::cWorldSettingQuestManager() : cQuestManagerBase("World setting") {
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotGetWorldMangeQuestLit::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cWorldSettingQuestManager::callbackGetWorldManageQuestList));
}

cWorldSettingQuestManager::~cWorldSettingQuestManager() {
}

inline cWorldSettingQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cWorldSettingQuestManager::MyDTI cWorldSettingQuestManager::DTI("cWorldSettingQuestManager", &::cQuestManagerBase::DTI, 48ul, 0u, 0u);

MtObject* cWorldSettingQuestManager::MyDTI::newInstance() const {
    return new (16u) cWorldSettingQuestManager;
}

