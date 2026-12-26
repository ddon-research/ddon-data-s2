// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cPawnQuestManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/PacketData/Quest.h"
#include "../../XFramework/cArea.h"
#include "cNetGameServer.h"
#include "cQuestManagerBase.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cPawnQuestManager::getDTI() const {
    return cPawnQuestManager::DTI;
}

void* cPawnQuestManager::operator new(size_t sz, u32 align) {
    return cPawnQuestManager::getAllocator()->memAlloc(sz, align, cPawnQuestManager::DTI.getID());
}

u32 cPawnQuestManager::getQuestManagerType() const {
    return 10;
}

cPawnQuestManager::cPawnQuestInfo* cPawnQuestManager::getPawnQuestInfo(nQuest::SCHEDULE_ID scheduleId) const {
    const u32 num = mPawnQuestInfoList.length();
    for (u32 i = 0; i < num; i++) {
        cPawnQuestInfo* pInfo = mPawnQuestInfoList[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getScheduleId() != scheduleId) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

void cPawnQuestManager::switchTalk(s8 type) {
    mSwtichTalkType = type;
}

s8 cPawnQuestManager::getSwitchTalkType() const {
    return mSwtichTalkType;
}

__attribute__((weak)) void cPawnQuestManager::getQuestList() {
    DDON_STUB("cPawnQuestManager::getQuestList")
    /* stub */
}

void cPawnQuestManager::release() {
    this->cQuestManagerBase::release();
    if (mPawnQuestInfoList.mLength != 0) {
        u32 v0_0 = mPawnQuestInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPawnQuestInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPawnQuestInfoList.mpArray[i0_3];
                v1_0 = mPawnQuestInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPawnQuestInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPawnQuestInfoList.mpArray));
    }
    mPawnQuestInfoList.mpArray = nullptr;
    mPawnQuestInfoList.mBufsiz = 0;
    mPawnQuestInfoList.mLength = 0;
}

__attribute__((weak)) void cPawnQuestManager::registQuestList() {
    DDON_STUB("cPawnQuestManager::registQuestList")
    /* stub */
}

__attribute__((weak)) void cPawnQuestManager::registTask(const LotQuestOrderListVec& list) {
    DDON_STUB("cPawnQuestManager::registTask")
    /* stub */
}

void cPawnQuestManager::requestOrderQuest(nQuest::SCHEDULE_ID scheduleId) {
    cQuestSvReqQuestOrder* pQuestOrder = static_cast<cQuestSvReqQuestOrder*>(cQuestSvRequestManager::pushRequest(cQuestSvReqQuestOrder::DTI));
    if (pQuestOrder != nullptr) {
        pQuestOrder->setFromClass(this);
        pQuestOrder->setFromClass(this);
        pQuestOrder->setCallbackFunc(static_cast<cQuestSvRequest::PCallbackFunc>(&cPawnQuestManager::callbackOrder));
        pQuestOrder->setScheduleId(scheduleId);
    }
    mIsReqOrderQuest = true;
}

void cPawnQuestManager::callbackOrder(u32 errorCode) {
    const bool isSucceeded = errorCode == 0;
    mIsReqOrderQuest = false;
    if (isSucceeded) {
        switchTalk(-1);
        QuestProcessStateVec* pProcessList = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getQuestProcessStateList();
        if (pProcessList) {
            const u32 listNum = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef().length();
            for (u32 i = 0; i < listNum; i++) {
                CDataLightQuestList* pNode = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLightQuestListRef()[i];
                if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getRequestQuestScheduleId() == pNode->m_Param.m_unQuestScheduleId) {
                    cQuestTask* pTask = getQuestTask(nQuest::SCHEDULE_ID(pNode->m_Param.m_unQuestScheduleId));
                    if (pTask) {
                        const u32 processNum = pProcessList->length();
                        for (u32 j = 0; j < processNum; j++) {
                            CDataQuestProcessState* pProcess = pProcessList->at(j);
                            pTask->addProcessState(pProcess);
                        }
                    }
                }
            }
        }
        sQuestManagerExt::getInstance()->notifyOrderPawnQuest();
    }
}

cPawnQuestManager::cPawnQuestManager() : cQuestManagerBase("Pawn quest") {
    mSwtichTalkType = -1;
    mIsReqOrderQuest = false;
}

cPawnQuestManager::~cPawnQuestManager() {
    if (mPawnQuestInfoList.mLength != 0) {
        u32 v0_0 = mPawnQuestInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mPawnQuestInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mPawnQuestInfoList.mpArray[i0_3];
                v1_0 = mPawnQuestInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mPawnQuestInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mPawnQuestInfoList.mpArray));
    }
    mPawnQuestInfoList.mpArray = nullptr;
    mPawnQuestInfoList.mBufsiz = 0;
    mPawnQuestInfoList.mLength = 0;
}

inline cPawnQuestManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnQuestManager::MyDTI cPawnQuestManager::DTI("cPawnQuestManager", &::cQuestManagerBase::DTI, 88ul, 0u, 0u);

MtObject* cPawnQuestManager::MyDTI::newInstance() const {
    return new (16u) cPawnQuestManager;
}

const MtDTI& cPawnQuestManager::cPawnQuestInfo::getDTI() const {
    return cPawnQuestManager::cPawnQuestInfo::DTI;
}

u32 cPawnQuestManager::cPawnQuestInfo::getItemId() const {
    return mParam01;
}

u32 cPawnQuestManager::cPawnQuestInfo::getItemNum() const {
    return mParam02;
}

u32 cPawnQuestManager::cPawnQuestInfo::getEnemyGroupId() const {
    return mParam01;
}

u32 cPawnQuestManager::cPawnQuestInfo::getEnemyLv() const {
    return mParam02;
}

u32 cPawnQuestManager::cPawnQuestInfo::getEnemyNum() const {
    return mParam03;
}

u8 cPawnQuestManager::cPawnQuestInfo::getType() const {
    return mType;
}

void cPawnQuestManager::cPawnQuestInfo::setEnemyInfo(u32 enemyGroupId, u32 enemyLv, u32 enemyNum) {
    mType = 1;
    mParam01 = enemyGroupId;
    mParam02 = enemyLv;
    mParam03 = enemyNum;
}

void cPawnQuestManager::cPawnQuestInfo::setDeliverInfo(u32 itemId, u32 itemNum) {
    mType = 2;
    mParam01 = itemId;
    mParam02 = itemNum;
}

cPawnQuestManager::cPawnQuestInfo::~cPawnQuestInfo() {
}

inline cPawnQuestManager::cPawnQuestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnQuestManager::cPawnQuestInfo::MyDTI cPawnQuestManager::cPawnQuestInfo::DTI("cPawnQuestManager::cPawnQuestInfo", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cPawnQuestManager::cPawnQuestInfo::MyDTI::newInstance() const {
    return new (16u) cPawnQuestManager::cPawnQuestInfo;
}

template MtTypedArray<cPawnQuestManager::cPawnQuestInfo>::~MtTypedArray();

