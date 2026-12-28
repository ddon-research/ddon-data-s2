// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestDeliverManager.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/Quest.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestManagerBase.h"
#include "cQuestSvNotice.h"
#include "cQuestSvNoticeManager.h"
#include "cQuestSvRequest.h"
#include "cQuestSvRequestManager.h"
#include "cQuestTask.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sQuestManagerExt.h"
#include "sTalkManager.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cQuestDeliverManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestDeliverManager::MyDTI cQuestDeliverManager::DTI("cQuestDeliverManager", &::cQuestFunctionManagerBase::DTI, 80ul, 0u, 0u);

MtObject* cQuestDeliverManager::MyDTI::newInstance() const {
    return new (16u) cQuestDeliverManager;
}

void* cQuestDeliverManager::operator new(size_t sz, u32 align) {
    return cQuestDeliverManager::getAllocator()->memAlloc(sz, align, cQuestDeliverManager::DTI.getID());
}

bool cQuestDeliverManager::isReqDeliverItem() const {
    return mIsReqDeliverItem;
}

const nQuest::cQuestDeliverRequestInfo* cQuestDeliverManager::getQuestDeliverRequestInfo(const nQuest::SCHEDULE_ID& scheduleId) const {
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(scheduleId);
    if (pTask != nullptr) {
        if (!pTask->isWaitDeliver() && !pTask->isPreWaitDeliver()) {
            return nullptr;
        }
        return pTask->getDeliverRequestInfo();
    } else {
        return nullptr;
    }
}

nQuest::cQuestDeliveredInfo* cQuestDeliverManager::getQuestDeliveredInfo(const nQuest::SCHEDULE_ID& scheduleId) const {
    const u32 delInfoNum = mDeliverInfo.length();
    for (u32 i = 0; i < delInfoNum; i++) {
        if (scheduleId != mDeliverInfo[i]->mScheduleId) {
            continue;
        }
        return mDeliverInfo[i];
    }
    return nullptr;
}

__attribute__((weak)) bool cQuestDeliverManager::fulfillDeliverItem(nQuest::SCHEDULE_ID scheduleId, u32 itemId) const {
    DDON_STUB("cQuestDeliverManager::fulfillDeliverItem")
    return {};
}

void cQuestDeliverManager::deliverItem(const nQuest::SCHEDULE_ID& scheduleId, ItemUIDListVec& itemUIDList) {
    const u32 listNum = itemUIDList.length();
    if (listNum == 0) {
        return;
    }
    for (u32 i = 0; i < listNum; i++) {
        CDataItemUIDList* pDest = new (16u) CDataItemUIDList();
        const CDataItemUIDList* pSrc = itemUIDList[i];
        pDest->m_wstrUID = pSrc->m_wstrUID;
        pDest->m_unNum = pSrc->m_unNum;
        mDeliverItemList.add(pDest);
    }
    cQuestTask* pTask = sQuestManagerExt::getInstance()->getQuestTask(scheduleId);
    if (pTask == nullptr) {
        return;
    }
    s32 processNo = 0;
    uControl* pCtrl = sTalkManager::getInstance()->getNpcCtrl();
    if (pCtrl != nullptr) {
        processNo = pTask->getRequestDeliverProcessNo(pCtrl);
        if (processNo == -1) {
            processNo = 0;
        }
    }
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
    if (pBag == nullptr) {
        return;
    }
    const bool isRequestSucceeded = pBag->deliverItemsReq(scheduleId, mDeliverItemList, processNo, &cQuestDeliverManager::callbackDeliverItem, this);
    if (isRequestSucceeded) {
        mIsReqDeliverItem = true;
    }
}

void cQuestDeliverManager::callbackDeliverItem(void* pParam) {
    mIsReqDeliverItem = false;
    if (mDeliverItemList.mLength != 0) {
        u32 v0_0 = mDeliverItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDeliverItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDeliverItemList.mpArray[i0_3];
                v1_0 = mDeliverItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDeliverItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliverItemList.mpArray));
    }
    mDeliverItemList.mpArray = nullptr;
    mDeliverItemList.mBufsiz = 0;
    mDeliverItemList.mLength = 0;
}

__attribute__((weak)) void cQuestDeliverManager::updateDeliveredInfo(nQuest::SCHEDULE_ID scheduleId, u32 charcterId, const MtTypedArray<CDataDeliveredItem>& deliveredList) {
    DDON_STUB("cQuestDeliverManager::updateDeliveredInfo")
    /* stub */
}

void cQuestDeliverManager::decideDeliverItem(nQuest::SCHEDULE_ID scheduleId, u32 itemId) {
    if (fulfillDeliverItem(scheduleId, itemId)) {
        cQuestSvReqDecideDeliveryItem* pDecideDeliveryItem = static_cast<cQuestSvReqDecideDeliveryItem*>(
            cQuestSvRequestManager::pushRequest(cQuestSvReqDecideDeliveryItem::DTI));
        if (pDecideDeliveryItem != nullptr) {
            pDecideDeliveryItem->setFromClass(this);
            nQuest::SCHEDULE_ID t1 = scheduleId;
            // workaround
            *reinterpret_cast<nQuest::SCHEDULE_ID*>(&reinterpret_cast<char*>(pDecideDeliveryItem)[0x28]) = t1;
        }
    }
}

void cQuestDeliverManager::release() {
    if (mDeliverItemList.mLength != 0) {
        u32 v0_0 = mDeliverItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDeliverItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDeliverItemList.mpArray[i0_3];
                v1_0 = mDeliverItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDeliverItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliverItemList.mpArray));
    }
    mDeliverItemList.mpArray = nullptr;
    mDeliverItemList.mBufsiz = 0;
    mDeliverItemList.mLength = 0;
    if (mDeliverInfo.mLength != 0) {
        u32 v3_0 = mDeliverInfo.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mDeliverInfo.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mDeliverInfo.mpArray[i3_3];
                v4_0 = mDeliverInfo.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDeliverInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliverInfo.mpArray));
    }
    mDeliverInfo.mpArray = nullptr;
    mDeliverInfo.mBufsiz = 0;
    mDeliverInfo.mLength = 0;
    mIsReqDeliverItem = false;
}

void cQuestDeliverManager::deleteDeliveredInfo(nQuest::SCHEDULE_ID scheduleId, u32 itemId) {
    nQuest::cQuestDeliveredInfo* pQstDelInfo = getQuestDeliveredInfo(scheduleId);
    if (pQstDelInfo == nullptr) {
        return;
    }
    const u32 num = pQstDelInfo->mItemList.length();
    for (u32 i = 0; i < num; i++) {
        nQuest::cDeliveredItemInfo* pItemInfo = pQstDelInfo->mItemList[i];
        if (pItemInfo == nullptr) {
            continue;
        }
        if (pItemInfo->mItemId == itemId) {
            pQstDelInfo->mItemList.erase(pItemInfo);
            break;
        }
        if (itemId == 0) {
            u32 charnum = pItemInfo->mCharacterDeliverInfo.length();
            for (u32 j = 0; j < charnum; j++) {
                nQuest::cDeliveredItemInfo::cDeliverCharacterInfo* pCharInfo = pItemInfo->mCharacterDeliverInfo[j];
                if (pCharInfo == nullptr) {
                    continue;
                }
                if (pCharInfo->mCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId()) {
                    pItemInfo->mCharacterDeliverInfo.erase(pCharInfo);
                    if (pItemInfo->mCharacterDeliverInfo.length() == 0) {
                        pQstDelInfo->mItemList.erase(pItemInfo);
                        if (pQstDelInfo->mItemList.length() == 0) {
                            mDeliverInfo.erase(pQstDelInfo);
                            delete pQstDelInfo;
                            pQstDelInfo = nullptr;
                        }
                    }
                    break;
                }
            }
        }
    }
}

void cQuestDeliverManager::callbackLeaveParty() {
    const u32 infoNum = mDeliverInfo.length();
    for (u32 i = 0; i < infoNum; i++) {
        nQuest::cQuestDeliveredInfo* pInfo = mDeliverInfo[i];
        if (pInfo == nullptr) {
            continue;
        }
        const u32 itemNum = pInfo->mItemList.length();
        for (u32 j = 0; j < itemNum; j++) {
            nQuest::cDeliveredItemInfo* pDelInfo = pInfo->mItemList[j];
            if (pDelInfo == nullptr) {
                continue;
            }
            u32 charNum = pDelInfo->mCharacterDeliverInfo.length();
            for (u32 k = 0; k < charNum;) {
                nQuest::cDeliveredItemInfo::cDeliverCharacterInfo* pCharInfo = pDelInfo->mCharacterDeliverInfo[k];
                if (pCharInfo == nullptr) {
                    k++;
                    continue;
                }
                if (pCharInfo->mCharacterId == static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCharacterId()) {
                    k++;
                    continue;
                }
                pDelInfo->mCharacterDeliverInfo.erase(pCharInfo);
                charNum--;
            }
        }
    }
}

void cQuestDeliverManager::callbackLeaveParty(u32 characterId) {
    const u32 infoNum = mDeliverInfo.length();
    for (u32 i = 0; i < infoNum; i++) {
        nQuest::cQuestDeliveredInfo* pInfo = mDeliverInfo[i];
        if (pInfo == nullptr) {
            continue;
        }
        const u32 itemNum = pInfo->mItemList.length();
        for (u32 j = 0; j < itemNum; j++) {
            nQuest::cDeliveredItemInfo* pDelInfo = pInfo->mItemList[j];
            if (pDelInfo == nullptr) {
                continue;
            }
            u32 charNum = pDelInfo->mCharacterDeliverInfo.length();
            for (u32 k = 0; k < charNum;) {
                nQuest::cDeliveredItemInfo::cDeliverCharacterInfo* pCharInfo = pDelInfo->mCharacterDeliverInfo[k];
                if (pCharInfo == nullptr) {
                    k++;
                    continue;
                }
                if (pCharInfo->mCharacterId != characterId) {
                    k++;
                    continue;
                }
                pDelInfo->mCharacterDeliverInfo.erase(pCharInfo);
                charNum--;
            }
        }
    }
}

void cQuestDeliverManager::callbackDecideDeliveryItem(void* pPacket) {
    if (pPacket == nullptr) {
        return;
    }
    
    nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE* pNoticePacket =
        static_cast<nUserSession::CPacket_S2C_DECIDE_DELIVERY_ITEM_NOTICE*>(pPacket);
    
    for (u32 i = 0; i < nQuest::QUEST_TYPE_MANAGER_NUM; i++) {
        cQuestManagerBase* pManager =
            sQuestManagerExt::getInstance()->getQuestManager(static_cast<nQuest::QUEST_TYPE>(i));
        if (pManager != nullptr) {
            pManager->noticeDecideDeliverItem(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
        }
    }
    
    cQuestTask* pTask =
        sQuestManagerExt::getInstance()->getQuestTask(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()));
    if (pTask != nullptr) {
        nQuest::cQuestDeliverRequestInfo* pReqInfo = pTask->getDeliverRequestInfo();
        if (pReqInfo != nullptr && pReqInfo->mItemList.length() != 0) {
            deleteDeliveredInfo(
                nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId()),
                pReqInfo->mItemList[0]->mItemId
            );
        }
    }
    
    static_cast<sNetworkExt*>(sNetwork::getInstance())->requestAward(sNetworkExt::AWARD_DELIVER);
    
    sQuestManagerExt::getInstance()->addSystemLog(
        static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(
            static_cast<sGUIExt*>(sGUI::getInstance())->getMsgSystemLog(),
            0xe0
        ),
        sQuestManagerExt::getInstance()->getQuestId(nQuest::SCHEDULE_ID(pNoticePacket->QuestScheduleId())),
        nullptr,
        nullptr,
        false,
        0x14,
        false
    );
}

cQuestDeliverManager::cQuestDeliverManager() {
    mIsReqDeliverItem = false;
    cQuestSvNoticeManager::addCallbackFunc(cQuestSvNoticeCallback::DTI, cQuestSvNotDecideDeliveryItem::DTI)->cQuestSvNoticeCallback::setFromClass(static_cast<MtObject*>(this)).setCallbackFunc(static_cast<cQuestSvNoticeCallback::PCallbackFunc>(&::cQuestDeliverManager::callbackDecideDeliveryItem));
}

cQuestDeliverManager::~cQuestDeliverManager() {
    if (mDeliverItemList.mLength != 0) {
        u32 v0_0 = mDeliverItemList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDeliverItemList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDeliverItemList.mpArray[i0_3];
                v1_0 = mDeliverItemList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDeliverItemList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliverItemList.mpArray));
    }
    mDeliverItemList.mpArray = nullptr;
    mDeliverItemList.mBufsiz = 0;
    mDeliverItemList.mLength = 0;
    if (mDeliverInfo.mLength != 0) {
        u32 v3_0 = mDeliverInfo.mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mDeliverInfo.mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mDeliverInfo.mpArray[i3_3];
                v4_0 = mDeliverInfo.mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDeliverInfo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDeliverInfo.mpArray));
    }
    mDeliverInfo.mpArray = nullptr;
    mDeliverInfo.mBufsiz = 0;
    mDeliverInfo.mLength = 0;
}

void cQuestDeliverManager::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestDeliverManager::getDTI() const {
    return cQuestDeliverManager::DTI;
}

template MtTypedArray<nQuest::cQuestDeliveredInfo>::~MtTypedArray();

template sItemManager::stRequest* sItemManager::cItemBag::deliverItemsReq<cQuestDeliverManager>(unsigned int, MtTypedArray<CDataItemUIDList>&, unsigned short, void(cQuestDeliverManager::*)(void*), void*);

