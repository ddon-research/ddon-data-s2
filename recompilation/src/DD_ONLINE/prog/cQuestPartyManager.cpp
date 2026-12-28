// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestPartyManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cMainQuestManager.h"
#include "cNetGameServer.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestManagerBase.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestSyncDataManager.h"
#include "cQuestTask.h"
#include "cSetQuestManager.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestPartyManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPartyManager::MyDTI cQuestPartyManager::DTI("cQuestPartyManager", &::cQuestFunctionManagerBase::DTI, 48ul, 0u, 0u);

inline cQuestPartyManager::cLeaderScheduleInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestPartyManager::cLeaderScheduleInfo::MyDTI cQuestPartyManager::cLeaderScheduleInfo::DTI("cQuestPartyManager::cLeaderScheduleInfo", &::nQuest::cScheduleInfo::DTI, 48ul, 0u, 0u);

MtObject* cQuestPartyManager::MyDTI::newInstance() const {
    return new (16u) cQuestPartyManager;
}

void* cQuestPartyManager::operator new(size_t sz, u32 align) {
    return cQuestPartyManager::getAllocator()->memAlloc(sz, align, cQuestPartyManager::DTI.getID());
}

void cQuestPartyManager::move() {
    if (!mIsReqGetPartyQuestInfo) {
        return;
    }
    if (!sQuestManagerExt::getInstance()->isJoinLeader()) {
        return;
    }
    cQuestSvRequest* pReq = cQuestSvRequestManager::pushRequest(cQuestSvReqGetPartyQuestProgressInfo::DTI);
    if (pReq != nullptr) {
        pReq->setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&::cQuestPartyManager::callbackGetPartyQuestProgressInfo));
    }
    mIsReqGetPartyQuestInfo = false;
}

__attribute__((weak)) void cQuestPartyManager::callbackGetPartyQuestProgressInfo(u32 errorCode) {
    DDON_STUB("cQuestPartyManager::callbackGetPartyQuestProgressInfo")
    /* stub */
}

void cQuestPartyManager::callbackEntryParty() {
    static_cast<cSetQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(static_cast<nQuest::QUEST_TYPE>(1)))->resetPartyMemberInfo();
    if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        this->setHelperState();
        this->requestGetLeaderQuestInfo();
        this->mHasLeaderQuestInfo = false;
    }
}

void cQuestPartyManager::setHelperState() {
    unsigned int i0_10 = 0;
    unsigned int i1_3;
    for (;;) {
        if (!nQuest::isSoloQuest(static_cast<nQuest::QUEST_TYPE>(i0_10))) {
            if (!nQuest::isCycleContents(static_cast<nQuest::QUEST_TYPE>(i0_10))) {
                cQuestManagerBase* v1_10 = sQuestManagerExt::getInstance()->getQuestManager(static_cast<nQuest::QUEST_TYPE>(i0_10));
                if (v1_10 != nullptr) {
                    u32 v1_12 = v1_10->getQuestNum();
                    if (v1_12 != 0) {
                        i1_3 = 0;
                        for (;;) {
                            cQuestTask* t0 = v1_10->getQuestTask(i1_3);
                            if (t0 != nullptr) {
                                if (!t0->isSoloQuest()) {
                                    if (t0->isMyOrder()) {
                                        t0->pushHelper();
                                        t0->setHelper(true);
                                    }
                                }
                            }
                            if (v1_12 != (i1_3 + 1u)) {
                                i1_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
        if ((i0_10 + 1u) != 12) {
            i0_10 += 1u;
        } else {
            break;
        }
    }
}

void cQuestPartyManager::requestGetLeaderQuestInfo() {
    sQuestManagerExt* t0 = sQuestManagerExt::getInstance();
    cQuestManagerBase* t1 = t0->getQuestManager(nQuest::QUEST_TYPE_SET);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t1) + 0);
    const u32 taskNum = t1->getQuestNum();
    sQuestManagerExt* t5 = sQuestManagerExt::getInstance();
    cQuestManagerBase* t6 = t5->getQuestManager(nQuest::QUEST_TYPE_SET);
    cQuestManagerBase* v2_0;
    if (taskNum == 0) {
        v2_0 = t6;
    } else {
        cQuestManagerBase* v0_0 = t6;
        for (unsigned int i0_3 = 0;;) {
            unsigned long t8 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 0);
            cQuestTask* pTask = v0_0->getQuestTask(i0_3);
            if (!pTask->isMyOrder()) {
                pTask->forceDelete();
            }
            sQuestManagerExt* t12 = sQuestManagerExt::getInstance();
            cQuestManagerBase* t13 = t12->getQuestManager(nQuest::QUEST_TYPE_SET);
            if (taskNum != (i0_3 + 1u)) {
                v0_0 = t13;
                i0_3 += 1u;
            } else {
                v2_0 = t13;
                break;
            }
        }
    }
    v2_0->move();
    mIsReqGetPartyQuestInfo = true;
}

void cQuestPartyManager::callbackLeaveParty() {
    sQuestManagerExt::getInstance()->getQuestSvNoticeMgr()->popNotice(cQuestSvNotQuestProgress::DTI);
    sQuestManagerExt::getInstance()->getQuestSvNoticeMgr()->popNotice(cQuestSvNotPartyQuestProgress::DTI);
    static_cast<cSetQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET))->resetPartyMemberInfo();
    static_cast<cMainQuestManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_MAIN))->resetSyncData(true);
    bool isReqCancel = false;
    const u32 questNum = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET)->getQuestNum();
    for (u32 i = 0; i < questNum; i++) {
        isReqCancel = false;
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET)->getQuestTask(i);
        if (pTask == nullptr) {
            continue;
        }
        if (pTask->isMyOrder()) {
            if (pTask->isWaitOrder()) {
                sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET)->cancelWaitOrder(pTask, isReqCancel);
            }
        } else {
            if (pTask->isWaitOrder()) {
                sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_SET)->cancelWaitOrder(pTask, isReqCancel);
            }
            if (isReqCancel) {
                pTask->requestCancel();
            } else {
                pTask->forceDelete();
            }
        }
    }
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        cQuestManagerBase* pMgr = sQuestManagerExt::getInstance()->getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pMgr == nullptr) {
            continue;
        }
        const u32 questNum = pMgr->getQuestNum();
        for (u32 j = 0; j < questNum; j++) {
            cQuestTask* pTask = pMgr->getQuestTask(j);
            if (pTask == nullptr) {
                continue;
            }
            pTask->pushHelper();
            pTask->setHelper(false);
            pTask->setLeaderOrder(false);
        }
    }
    mLeaderQuestArray.deleteAll(true);
}

void cQuestPartyManager::cancelWaitOrderQuest() {
    cQuestManagerBase* pMgr = sQuestManagerExt::getInstance()->getQuestManager(static_cast<nQuest::QUEST_TYPE>(1));
    if (pMgr == nullptr) {
        return;
    }
    bool isReqCancel = false;
    const u32 questNum = pMgr->getQuestNum();
    for (u32 j = 0; j < questNum; j++) {
        isReqCancel = false;
        cQuestTask* pTask = pMgr->getQuestTask(j);
        if (pTask != nullptr) {
            if (pTask->isWaitOrder()) {
                pMgr->cancelWaitOrder(pTask, isReqCancel);
                if (!pTask->isMyOrder()) {
                    if (isReqCancel) {
                        pTask->requestCancel();
                    } else {
                        pTask->forceDelete();
                    }
                }
            }
        }
    }
}

void cQuestPartyManager::addLeaderOrderedQuest(nQuest::QUEST_ID questId, nQuest::SCHEDULE_ID scheduleId, bool hasOrdered) {
    cLeaderScheduleInfo* pQuest = getLeadersQuestSchedule(scheduleId);
    if (pQuest == nullptr) {
        pQuest = new (16u) cLeaderScheduleInfo(questId, scheduleId);
        if (pQuest == nullptr) {
            return;
        }
        mLeaderQuestArray.add(pQuest);
        sQuestManagerExt::getInstance()->loadQuestResource(questId);
    }
    if (hasOrdered) {
        pQuest->order();
    }
}

void cQuestPartyManager::callbackPartyQuestProgress(void* pPacket) {
    if (pPacket == nullptr || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader()) {
        return;
    }
    nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE* pNoticePacket = static_cast<nUserSession::CPacket_S2C_PARTY_QUEST_PROGRESS_NOTICE*>(pPacket);
    const u32 questNum = pNoticePacket->m_PartyQuestProgressInfo.m_QuestOrderList.length();
    for (u32 i = 0; i < questNum; i++) {
        CQuestOrderList* pOrder = pNoticePacket->m_PartyQuestProgressInfo.m_QuestOrderList[i];
        cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(nQuest::SCHEDULE_ID(pOrder->m_unQuestScheduleId));
        if (pTask != nullptr && pTask->isSoloQuest()) {
            continue;
        }
        if (pTask == nullptr) {
            pTask = sQuestManagerExt::getInstance()->addHelperTask(pOrder);
            if (pTask != nullptr) {
                pTask->setLeaderQuest(true);
            }
            continue;
        }
        if (!pTask->isHelper()) {
            pTask->setHelperCopyMyData(true);
        }
        const u32 processNum = pOrder->m_QuestProcessStateList.length();
        for (u32 i = 0; i < processNum; i++) {
            CQuestProcessState* pProcState = pOrder->m_QuestProcessStateList[i];
            pTask->addProcessStateForParty(pProcState);
        }
    }
}

__attribute__((weak)) void cQuestPartyManager::callbackPartyQuestComplete(void* pPacket) {
    DDON_STUB("cQuestPartyManager::callbackPartyQuestComplete")
    /* stub */
}

void cQuestPartyManager::removeLeaderOrderedQuest(nQuest::SCHEDULE_ID scheduleId) {
    cLeaderScheduleInfo* pQuest = getLeadersQuestSchedule(scheduleId);
    if (pQuest != nullptr) {
        mLeaderQuestArray.erase(pQuest);
        delete pQuest;
    }
}

__attribute__((weak)) void cQuestPartyManager::callbackPartyChangeLeader(void* pPacket) {
    DDON_STUB("cQuestPartyManager::callbackPartyChangeLeader")
    /* stub */
}

u32 cQuestPartyManager::getLeaderQuestNum() const {
    u32 b0_0;
    if (mLeaderQuestArray.mLength == 0) {
        b0_0 = 0;
    } else {
        b0_0 = 0;
        u32 v0_1 = mLeaderQuestArray.mLength;
        for (MtObject* * p0_2 = mLeaderQuestArray.mpArray;;) {
            cLeaderScheduleInfo* pQuest = static_cast<cLeaderScheduleInfo*>(*p0_2);
            if (pQuest != nullptr) {
                b0_0 = b0_0 + pQuest->mHasOrdered;
            }
            if ((v0_1 - 1u) != 0) {
                v0_1 += 0xFFFFFFFFu;
                p0_2 += 1;
            } else {
                break;
            }
        }
    }
    return b0_0;
}

bool cQuestPartyManager::hasLeaderQuestInfo() const {
    if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLeaderCharacterId != static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->mLobbyCharacterId) {
        return mHasLeaderQuestInfo;
    } else {
        return true;
    }
}

nQuest::QUEST_ID cQuestPartyManager::getQuestId(nQuest::SCHEDULE_ID scheduleId) {
    nQuest::cScheduleInfo* pQuest = getLeadersQuestSchedule(scheduleId);
    if (pQuest == nullptr) {
        return nQuest::INVALID_QUEST_ID;
    }
    return pQuest->getQuestId();
}

nQuest::SCHEDULE_ID cQuestPartyManager::getLeaderQuestScheduleId(u32 Idx) {
    if (Idx < mLeaderQuestArray.mLength) {
        if (mLeaderQuestArray.getBuffer()[static_cast<int>(Idx)] != nullptr) {
            if (static_cast<cLeaderScheduleInfo*>(mLeaderQuestArray.getBuffer()[static_cast<int>(Idx)])->mHasOrdered) {
                return static_cast<nQuest::cScheduleInfo*>(mLeaderQuestArray.getBuffer()[static_cast<int>(Idx)])->getScheduleId();
            }
        }
    }
    return nQuest::SCHEDULE_ID(0u);
}

cQuestPartyManager::cQuestPartyManager() {
    mIsReqGetPartyQuestInfo = false;
    mHasLeaderQuestInfo = false;
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotPartyQuestProgress::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cQuestPartyManager::callbackPartyQuestProgress));
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotPartyQuestComplete::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cQuestPartyManager::callbackPartyQuestComplete));
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotPartyChangeLeader::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cQuestPartyManager::callbackPartyChangeLeader));
}

cQuestPartyManager::~cQuestPartyManager() {
    if (mLeaderQuestArray.mLength != 0) {
        u32 v0_0 = mLeaderQuestArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mLeaderQuestArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mLeaderQuestArray.mpArray[i0_3];
                v1_0 = mLeaderQuestArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLeaderQuestArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLeaderQuestArray.mpArray));
    }
    mLeaderQuestArray.mpArray = nullptr;
    mLeaderQuestArray.mBufsiz = 0;
    mLeaderQuestArray.mLength = 0;
}

void cQuestPartyManager::createProperty(MtPropertyList& s) {
}

MtObject* cQuestPartyManager::cLeaderScheduleInfo::MyDTI::newInstance() const {
    return new (16u) cQuestPartyManager::cLeaderScheduleInfo;
}

void cQuestPartyManager::cLeaderScheduleInfo::createProperty(MtPropertyList& s) {
    this->nQuest::cScheduleInfo::createProperty(s);
}

const MtDTI& cQuestPartyManager::cLeaderScheduleInfo::getDTI() const {
    return cQuestPartyManager::cLeaderScheduleInfo::DTI;
}

const MtDTI& cQuestPartyManager::getDTI() const {
    return cQuestPartyManager::DTI;
}

template MtTypedArray<cQuestPartyManager::cLeaderScheduleInfo>::~MtTypedArray();

