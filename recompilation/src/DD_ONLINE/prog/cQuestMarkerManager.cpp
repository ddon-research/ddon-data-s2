// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cQuestMarkerManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cEndContentsManager.h"
#include "cGUIFloorManager.h"
#include "cQuestEventArg.h"
#include "cQuestEventManager.h"
#include "cQuestFunctionManagerBAse.h"
#include "cQuestManagerBase.h"
#include "cQuestTask.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nMarker.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rFieldAreaList.h"
#include "rFieldAreaMarkerInfo.h"
#include "rQuestMarkerInfo.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sControlManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMarker.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uNpc.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
bool sortMarkerData(const cQuestMarkerManager::cMarkerData* pDataA, const cQuestMarkerManager::cMarkerData* pDataB, u32 param);

cQuestMarkerManager* cQuestMarkerManager::cMarkerTask::mpParent;

MtObject* cQuestMarkerManager::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager;
}

void* cQuestMarkerManager::operator new(size_t sz, u32 align) {
    return cQuestMarkerManager::getAllocator()->memAlloc(sz, align, cQuestMarkerManager::DTI.getID());
}

__attribute__((weak)) void cQuestMarkerManager::callbackChangeFieldArea(const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo) {
    DDON_STUB("cQuestMarkerManager::callbackChangeFieldArea")
    /* stub */
}

void cQuestMarkerManager::callbackChangeResourceCore(cQuestMarkerManager::DATA_TYPE dataType, u32 stageNo) {
    const u32 dataNum = mMarkerData[dataType].length();
    for (u32 i = 0; i < dataNum; i++) {
        mSetupMarkerData.erase(mMarkerData[dataType][i]);
        mSetupMapGroupNo.erase(mMarkerData[dataType][i]);
    }
    mpNpcUnitMarkerData[dataType] = nullptr;
    mMarkerData[dataType].deleteAll(true);
    mMarkerDispList[dataType].clear(true);
    const u32 taskNum = mMarkerTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cMarkerTask* pTask = mMarkerTask[i];
        if (pTask == nullptr) {
            continue;
        }
        cMarkerData* pMarkerData = new (16u) cMarkerData(pTask, static_cast<u8>(dataType));
        if (pMarkerData == nullptr) {
            continue;
        }
        loadQuestSetMarker(pTask->getQuestId());
        mMarkerData[dataType].add(pMarkerData);
        mSetupMarkerData.add(pMarkerData);
        if (pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_NPC_UNIT) {
            if (mpNpcUnitMarkerData[dataType] == nullptr) {
                mpNpcUnitMarkerData[dataType] = pMarkerData;
            }
        }
    }
    modifyPriority();
}

void cQuestMarkerManager::callbackChangeStage(s32 stageNo) {
    DATA_TYPE dataType = DATA_TYPE_MINIMAP;
    if (mCurrentStageNo == stageNo) {
        return;
    }
    mCurrentStageNo = stageNo;
    const u32 infoNum = mQuestListMarker[dataType].length();
    for (u32 i = 0; i < infoNum; i++) {
        mSetupQuestListMarker.erase(mQuestListMarker[dataType][i]);
    }
    mQuestListMarker[dataType].deleteAll(true);
    const u32 questNum = mQuestList.length();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::QUEST_ID* pQuestId = mQuestList[i];
        if (pQuestId == nullptr) {
            continue;
        }
        cQuestSetMarkerInfoBase* pInfo = new (16u) cQuestSetMarkerInfoStage(*pQuestId, getCurrentStageNo());
        if (pInfo == nullptr) {
            continue;
        }
        mQuestListMarker[dataType].add(pInfo);
        mSetupQuestListMarker.add(pInfo);
    }
    callbackChangeResourceCore(dataType, questNum);
}

__attribute__((weak)) void cQuestMarkerManager::loadQuestSetMarker(nQuest::QUEST_ID questId) {
    DDON_STUB("cQuestMarkerManager::loadQuestSetMarker")
    /* stub */
}

void cQuestMarkerManager::addDispMarkerList(nQuest::QuestMarkerArray& dispMarkerList, const cQuestMarkerManager::MarkerDataArray& src, bool enableQuestMarker) const {
    const u32 markerDataNum = src.length();
    for (u32 i = 0; i < markerDataNum; i++) {
        cMarkerData* pMarkerData = src[i];
        if (pMarkerData->getTask()->getQuestType() == nQuest::QUEST_TYPE_WORLD_SETTING) {
            continue;
        }
        if (!enableQuestMarker && !nQuest::isContents(pMarkerData->getTask()->getQuestType())) {
            continue;
        }
        const u32 markerNum = pMarkerData->mMarker.length();
        for (u32 j = 0; j < markerNum; j++) {
            nQuest::cQuestMarker* pMarker = static_cast<const cMarkerData*>(pMarkerData)->mMarker[j];
            if (pMarker->isActive()) {
                dispMarkerList.add(pMarker);
            }
        }
    }
}

void cQuestMarkerManager::releaseQuestSetMarker(nQuest::QUEST_ID questId) {
    sQuestManagerExt::getInstance()->csLock();
    const u32 questNum = mQuestList.length();
    for (u32 i = 0; i < questNum; i++) {
        nQuest::QUEST_ID* pQuestId = mQuestList[i];
        if (pQuestId == nullptr) {
            continue;
        }
        if (*pQuestId != questId) {
            continue;
        }
        mQuestList.erase(pQuestId);
        delete pQuestId;
        break;
    }
    for (u32 i = 0; i < DATA_TYPE_NUM; i++) {
        cQuestSetMarkerInfoBase* pMarkerInfo = getMarkerInfoForQuest(static_cast<DATA_TYPE>(i), questId);
        if (pMarkerInfo != nullptr) {
            mSetupQuestListMarker.erase(pMarkerInfo);
            mQuestListMarker[i].erase(pMarkerInfo);
            delete pMarkerInfo;
        }
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

const MtTypedArray<nQuest::cQuestMarker>& cQuestMarkerManager::getQuestMarker() const {
    return mMarkerDispList[0];
}

const MtTypedArray<nQuest::cQuestMarker>& cQuestMarkerManager::getQuestMarkerForMap() const {
    return mMarkerDispList[1];
}

void cQuestMarkerManager::removeMarker(nQuest::SCHEDULE_ID scheduleId) {
    removeMarker(scheduleId, -1);
}

void cQuestMarkerManager::removeMarker(nQuest::SCHEDULE_ID scheduleId, s32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    u32 markerNum = mMarkerTask.length();
    for (u32 i = 0; i < markerNum; i++) {
        cMarkerTask* pTask = mMarkerTask[i];
        if (pTask->getScheduleId() != scheduleId) {
            continue;
        }
        if (processNo != -1 && pTask->getProcessNo() != static_cast<u32>(processNo)) {
            continue;
        }
        for (u32 j = 0; j < DATA_TYPE_NUM; j++) {
            u32 num = mMarkerData[j].length();
            for (u32 k = 0; k < num; k++) {
                cMarkerData* pMarkerData = mMarkerData[j][k];
                if (pMarkerData == nullptr) {
                    continue;
                }
                if (pMarkerData->getTask() != pTask) {
                    continue;
                }
                if (pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_NPC_UNIT) {
                    if (mpNpcUnitMarkerData[j] == pMarkerData) {
                        mpNpcUnitMarkerData[j] = nullptr;
                    }
                }
                mMarkerData[j].erase(pMarkerData);
                mSetupMarkerData.erase(pMarkerData);
                mSetupMapGroupNo.erase(pMarkerData);
                delete pMarkerData;
                num--;
                k--;
            }
        }
        mMarkerTask.erase(pTask);
        markerNum--;
        i--;
    }
    calcPriority();
    sortMarkerDataList();
    updateDisp();
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::updateDisp() {
    if (mMarkerDispList[0].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerDispList[0].mpArray));
    }
    mMarkerDispList[0].mpArray = nullptr;
    mMarkerDispList[0].mLength = 0;
    mMarkerDispList[0].mBufsiz = 0;
    u32 v0_8 = mMarkerData[0].mLength;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (static_cast<cMarkerData*>(mMarkerData[0].getBuffer()[static_cast<int>(i0_3)])->mIsSetup) {
                static_cast<cQuestMarkerManager::cMarkerData*>(mMarkerData[0].getBuffer()[static_cast<int>(i0_3)])->updateDisp();
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
        addDispMarkerList(mMarkerDispList[0], mMarkerData[0], false);
    } else {
        addDispMarkerList(mMarkerDispList[0], mMarkerData[0], !static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow());
    }
    if (mMarkerDispList[1].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerDispList[1].mpArray));
    }
    mMarkerDispList[1].mpArray = nullptr;
    mMarkerDispList[1].mLength = 0;
    mMarkerDispList[1].mBufsiz = 0;
    u32 v3_10 = mMarkerData[1].mLength;
    if (v3_10 != 0) {
        for (unsigned int i3_3 = 0;;) {
            if (static_cast<cMarkerData*>(mMarkerData[1].mpArray[static_cast<int>(i3_3)])->mIsSetup) {
                static_cast<cQuestMarkerManager::cMarkerData*>(mMarkerData[1].mpArray[static_cast<int>(i3_3)])->updateDisp();
            }
            if (v3_10 != (i3_3 + 1u)) {
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (sQuestManagerExt::getInstance()->isCycleContentsPlayNow()) {
        addDispMarkerList(mMarkerDispList[1], mMarkerData[1], false);
    } else {
        addDispMarkerList(mMarkerDispList[1], mMarkerData[1], !static_cast<cEndContentsManager*>(sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS))->isPlayNow());
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.mIsUpdateQuestMarker = true;
}

void cQuestMarkerManager::removeMarkerAtReturnAreaPos(nQuest::SCHEDULE_ID scheduleId, s32 processNo, u32 stageNo, u32 groupNo) {
    sQuestManagerExt::getInstance()->csLock();
    
    u32 markerNum = mMarkerTask.length();
    for (u32 i = 0; i < markerNum; i++) {
        cMarkerTask* pTask = mMarkerTask[i];
        if (pTask->getScheduleId() != scheduleId) {
            continue;
        }
        if (processNo != -1 && pTask->mProcessNo != static_cast<u32>(processNo)) {
            continue;
        }
    
        const u32 isEncountAreaMarker = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA;
        const u32 isEncountAreaMarkerGmMain = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_MAIN;
        const u32 isEncountAreaMarkerGmSub = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_SUB;
        if (!isEncountAreaMarker && !isEncountAreaMarkerGmMain && !isEncountAreaMarkerGmSub) {
            continue;
        }
    
        if (pTask->mStageNo != stageNo) {
            continue;
        }
        if (pTask->mGroupNo != groupNo) {
            continue;
        }
    
        for (u32 j = 0; j < DATA_TYPE_NUM; j++) {
            u32 num = mMarkerData[j].length();
            for (u32 k = 0; k < num; k++) {
                cMarkerData* pMarkerData = mMarkerData[j][k];
                if (pMarkerData == nullptr) {
                    continue;
                }
                if (pMarkerData->mpParent != pTask) {
                    continue;
                }
                if (pTask->mTargetType == nQuest::MARKER_DISP_TYPE_NPC_UNIT) {
                    if (mpNpcUnitMarkerData[j] == pMarkerData) {
                        mpNpcUnitMarkerData[j] = nullptr;
                    }
                }
                mMarkerData[j].erase(pMarkerData);
                mSetupMarkerData.erase(pMarkerData);
                mSetupMapGroupNo.erase(pMarkerData);
                delete pMarkerData;
                num--;
                k--;
            }
        }
    
        mMarkerTask.erase(pTask);
        markerNum--;
        i--;
    }
    
    calcPriority();
    sortMarkerDataList();
    updateDisp();
    
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtNpcPos(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 npcNo) {
    if (npcNo == 7100) {
        return;
    }
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_LAYOUT_NPC).setProcessNo(processNo).setStageNo(stageNo).setUniqueId(npcNo);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerTask(cQuestMarkerManager::cMarkerTask* pTask) {
    if (pTask == nullptr) {
        return;
    }
    mMarkerTask.add(pTask);
    loadQuestSetMarker(pTask->getTargetQuestId());
    for (u32 i = 0; i < DATA_TYPE_NUM; i++) {
        cMarkerData* pMarkerData = new (16u) cMarkerData(pTask, i);
        if (pMarkerData != nullptr) {
            mMarkerData[i].add(pMarkerData);
            mSetupMarkerData.add(pMarkerData);
            if (pTask->mTargetType == nQuest::MARKER_DISP_TYPE_NPC_UNIT) {
                if (mpNpcUnitMarkerData[i] == nullptr) {
                    mpNpcUnitMarkerData[i] = pMarkerData;
                }
            }
        }
    }
    modifyPriority();
}

void cQuestMarkerManager::addMarkerAtNpcPosQuestSet(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 groupNo, u32 setNo, u32 setQuestId) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_QUEST_NPC).setProcessNo(processNo).setStageNo(stageNo).setGroupNo(groupNo).setSetNo(setNo).setUniqueId(setQuestId);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtNpcUnit(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 groupNo, u32 setNo, u32 setQuestId) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_NPC_UNIT).setProcessNo(processNo).setStageNo(stageNo).setGroupNo(groupNo).setSetNo(setNo).setUniqueId(setQuestId);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtScenarioPos(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 sceNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_SCENARIO).setProcessNo(processNo).setStageNo(stageNo).setUniqueId(sceNo);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtReturnAreaPos(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 groupNo, u32 markerDispType) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(static_cast<nQuest::MARKER_DISP_TYPE>(markerDispType)).setProcessNo(processNo).setStageNo(stageNo).setGroupNo(groupNo);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtQuestOmPos(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 groupNo, u32 setNo, u32 questId) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_QUEST_OM).setProcessNo(processNo).setStageNo(stageNo).setGroupNo(groupNo).setSetNo(setNo).setUniqueId(questId);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtLayoutOmPos(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, u32 groupNo, u32 setNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_LAYOUT_OM).setProcessNo(processNo).setStageNo(stageNo).setGroupNo(groupNo).setSetNo(setNo);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtStage(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_STAGE).setProcessNo(processNo).setStageNo(stageNo);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtPrt(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 stageNo, const MtVector3& pos) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_PRT).setProcessNo(processNo).setStageNo(stageNo).setPos(pos);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtWhiteDragon(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_WHITE_DRAGON).setProcessNo(processNo).setStageNo(201).setPos(MtVector3(-2805.0f, 9369.0f, -5.0f));
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtQuestBoard(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_QUEST_BOARD).setProcessNo(processNo).setStageNo(200).setPos(MtVector3(-523.0f, 11706.0f, -7376.0f));
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtWarpPoint(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo, u32 warpPointId) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16) cMarkerTask(questType, scheduleId);
    if (pTask == nullptr) {
        sQuestManagerExt::getInstance()->csUnlock();
        return;
    }
    const struct {
        u32 baseId;
        u32 stageNo;
        MtVector3 pos;
    } WARP_POINT_MARKER_INFO_LIST[] = {
        {0, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {1, 200, MtVector3(200.0f, 12289.0f, 0.0f)},
        {2, 100, MtVector3(-114700.0f, 4114.0f, -61361.0f)},
        {3, 100, MtVector3(-204457.0f, 3348.0f, -75913.0f)},
        {4, 412, MtVector3(-929.0f, 101.0f, -1401.0f)},
        {5, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {6, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {7, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {8, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {9, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {10, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {11, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {12, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {13, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {14, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {15, 0, MtVector3(0.0f, 0.0f, 0.0f)},
        {16, 110, MtVector3(11278.0f, 5417.0f, -23016.0f)},
        {17, 121, MtVector3(-54494.0f, 5522.0f, 49349.0f)},
        {18, 120, MtVector3(-41860.0f, -180.0f, -13389.0f)},
        {19, 123, MtVector3(-56738.0f, -61.0f, -35115.0f)},
        {20, 122, MtVector3(18880.0f, 1432.0f, -57807.0f)},
        {21, 882, MtVector3(0.0f, -468.0f, -4300.0f)},
    };
    const u32 LIST_NUM = sizeof(WARP_POINT_MARKER_INFO_LIST) / sizeof(WARP_POINT_MARKER_INFO_LIST[0]);
    u32 idx = 0;
    for (u32 i = 0; i < LIST_NUM; i++) {
        if (WARP_POINT_MARKER_INFO_LIST[i].baseId == warpPointId) {
            idx = i;
            break;
        }
    }
    pTask->setTargetType(nQuest::MARKER_DISP_TYPE_WARP_POINT).setProcessNo(processNo).setStageNo(WARP_POINT_MARKER_INFO_LIST[idx].stageNo).setPos(WARP_POINT_MARKER_INFO_LIST[idx].pos).setUniqueId(idx);
    addMarkerTask(pTask);
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtArchibald(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_LAYOUT_NPC).setProcessNo(processNo).setStageNo(200).setUniqueId(1028);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtWarehouse(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_WAREHOUSE).setProcessNo(processNo).setStageNo(200).setPos(MtVector3(1217.0f, 11796.0f, -8971.0f));
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtMyRoomRimStone(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_MYROOM_RIMSTONE).setProcessNo(processNo).setStageNo(211).setPos(MtVector3(-382.0f, 0.0f, 226.0f));
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtMyRoomPartner(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_MYROOM_PARTERPAWN).setProcessNo(processNo).setStageNo(211).setUniqueId(7100);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtClanQuestBoard(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_CLAN_QUEST_BOARD).setProcessNo(processNo).setStageNo(200).setPos(MtVector3(-4541.0f, 12140.0f, -13083.0f));
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

void cQuestMarkerManager::addMarkerAtRenten(nQuest::QUEST_TYPE questType, nQuest::SCHEDULE_ID scheduleId, u32 processNo) {
    sQuestManagerExt::getInstance()->csLock();
    cMarkerTask* pTask = new (16u) cMarkerTask(questType, scheduleId);
    if (pTask != nullptr) {
        pTask->setTargetType(nQuest::MARKER_DISP_TYPE_LAYOUT_NPC).setProcessNo(processNo).setStageNo(200).setUniqueId(1029);
        addMarkerTask(pTask);
    }
    sQuestManagerExt::getInstance()->csUnlock();
}

bool cQuestMarkerManager::hasMarkerNpc(nQuest::SCHEDULE_ID scheduleId, u32 npcId, nQuest::QUEST_ID setQuestId) const {
    const u32 taskNum = mMarkerTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cMarkerTask* pTask = mMarkerTask[i];
        const bool isTypeLayoutNpc = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_LAYOUT_NPC;
        const bool isTypeNpcQuest = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_QUEST_NPC;
        const bool isTypeNpcUnit = pTask->getTargetType() == nQuest::MARKER_DISP_TYPE_NPC_UNIT;
        if (!isTypeLayoutNpc && !isTypeNpcQuest && !isTypeNpcUnit) {
            continue;
        }
        if (scheduleId != pTask->getScheduleId()) {
            continue;
        }
        if (isTypeLayoutNpc) {
            if (pTask->getUniqueId() == npcId) {
                if (pTask->getStageNo() == 0 || pTask->getStageNo() == static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo()) {
                    return true;
                }
            }
        } else if (isTypeNpcQuest || isTypeNpcUnit) {
            if (pTask->getStageNo() != static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo()) {
                continue;
            }
            nQuest::QUEST_ID qid2seq = pTask->getQuestId();
            if (pTask->getUniqueId()) {
                qid2seq = nQuest::QUEST_ID(pTask->getUniqueId());
            }
            if (!(setQuestId != qid2seq)) {
                u32 uniqueId = nLayout::createUniqueIDQuestSet(qid2seq, static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo(), pTask->getGroupNo(), pTask->getSetNo());
                uControl* pCtrlNpc = sControlManager::getInstance()->getUnitFromUniqueId(uniqueId);
                if (pCtrlNpc && pCtrlNpc->getNpcId() == npcId) {
                    return true;
                }
            }
        }
    }
    return false;
}

nQuest::SCHEDULE_ID cQuestMarkerManager::getScheduleIdFromMarkerType(nQuest::MARKER_DISP_TYPE type) const {
    nQuest::SCHEDULE_ID scheduleId;
    u32 priority = 0;
    const u32 taskNum = mMarkerTask.length();
    for (u32 i = 0; i < taskNum; i++) {
        cMarkerTask* pTask = mMarkerTask[i];
        const bool isSameType = pTask->getTargetType() == type;
        if (isSameType) {
            if (priority < nQuest::getQuestDispPriority(pTask->getScheduleId())) {
                scheduleId = pTask->getScheduleId();
                priority = nQuest::getQuestDispPriority(pTask->getScheduleId());
            }
        }
    }
    return scheduleId;
}

nQuest::SCHEDULE_ID cQuestMarkerManager::getScheduleIdFromMarkerWarpPoint(u32 warpPointId) const {
    if (mMarkerTask.mLength != 0) {
        u32 i = 0;
        do {
            cMarkerTask* pTask = static_cast<cMarkerTask*>(mMarkerTask.mpArray[i]);
            if (pTask->mTargetType == 10) {
                if (pTask->mUniqueId == warpPointId) {
                    return pTask->mScheduleId;
                }
            }
            i += 1u;
        } while (i < mMarkerTask.mLength);
    }
    return nQuest::INVALID_SCHEDULE_ID;
}

nQuest::cQuestMarker* cQuestMarkerManager::getQuestMarkerEm(nQuest::SCHEDULE_ID scheduleId, uCharacter* pEm) const {
    const u32 num = mMarkerDispList[0].length();
    for (u32 i = 0; i < num; i++) {
        nQuest::cQuestMarker* pMarker = mMarkerDispList[0][i];
        if (pMarker == nullptr) {
            continue;
        }
        if (scheduleId != pMarker->getScheduleId()) {
            continue;
        }
        const u32 type = pMarker->getTargetType();
        const bool isTypeEnemyEncoutArea = type == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA;
        const bool isTypeEnemyEncoutAreaGmMain = type == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_MAIN;
        const bool isTypeEnemyEncoutAreaGmSub = type == nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_SUB;
        if (isTypeEnemyEncoutArea || isTypeEnemyEncoutAreaGmMain || isTypeEnemyEncoutAreaGmSub) {
            if (pEm->getLayoutId().mGroup == pMarker->getGroupNo()) {
                return pMarker;
            }
        }
    }
    return nullptr;
}

nQuest::QUEST_ID cQuestMarkerManager::cMarkerTask::getTargetQuestId() const {
    nQuest::QUEST_ID questId = mQuestId;
    switch (getTargetType()) {
        case nQuest::MARKER_DISP_TYPE_QUEST_NPC:
            questId = nQuest::QUEST_ID(getUniqueId());
            break;
        case nQuest::MARKER_DISP_TYPE_NPC_UNIT:
            questId = nQuest::QUEST_ID(getUniqueId());
            break;
        case nQuest::MARKER_DISP_TYPE_QUEST_OM:
            questId = nQuest::QUEST_ID(getUniqueId());
            break;
        default:
            break;
    }
    if (questId == nQuest::INVALID_QUEST_ID) {
        questId = mQuestId;
    }
    return questId;
}

bool sortMarkerData(const cQuestMarkerManager::cMarkerData* pDataA, const cQuestMarkerManager::cMarkerData* pDataB, u32 param) {
    const u32 prioA = pDataA->getTask()->getPriority(), prioB = pDataB->getTask()->getPriority();
    const u32 idA = pDataA->getTask()->getScheduleIdU32(), idB = pDataB->getTask()->getScheduleIdU32();
    const bool isSortPriority = prioA < prioB;
    const bool isSortScheduleId = isSortPriority || (prioA == prioB && idA < idB);
    const bool isSortProcessNo = isSortScheduleId || (prioA == prioB && idA == idB && pDataA->getTask()->getProcessNo() < pDataB->getTask()->getProcessNo());
    const bool isSortResult = isSortProcessNo;
    return isSortResult;
}

void cQuestMarkerManager::move() {
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage() || !sArea::getInstance()->getArea(2) || !sArea::getInstance()->getArea(2)->isInit()) {
        return;
    }
    bool canUpdateDisp = false;
    s32 setupNum = mSetupQuestListMarker.length();
    const s32 prevNum = setupNum;
    for (s32 i = 0; i < setupNum; i++) {
        cQuestSetMarkerInfoBase* pInfo = mSetupQuestListMarker[i];
        if (pInfo != nullptr) {
            pInfo->move();
            if (pInfo->isFinishedLoading()) {
                mSetupQuestListMarker.erase(pInfo);
                setupNum--;
                i--;
            }
        }
    }
    s32 num = mSetupMapGroupNo.length();
    const uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (num && pPl) {
        s32 plGroupNo = cGUIFloorManager::DISABLE_FLOOR;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(pPl->getPos(), plGroupNo);
        if (plGroupNo != cGUIFloorManager::DISABLE_FLOOR) {
            for (s32 i = 0; i < num; i++) {
                cMarkerData* pData = mSetupMapGroupNo[i];
                if (pData->mMarker.length()) {
                    nQuest::cQuestMarker* pMarker = pData->mMarker[0];
                    if (pMarker->getMarkerInfo().getPosList().length()) {
                        MtVector3 pos = *pMarker->getMarkerInfo().getPosList()[0];
                        s32 targetGroupNo = cGUIFloorManager::DISABLE_GROUP;
                        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(pos, targetGroupNo);
                        pData->setMapGroupNo(targetGroupNo);
                        num--;
                        i--;
                    }
                }
            }
        }
    }
    s32 setupNumData = mSetupMarkerData.length();
    const s32 prevNumData = setupNumData;
    for (s32 i = 0; i < setupNumData; i++) {
        cMarkerData* pData = mSetupMarkerData[i];
        if (pData != nullptr) {
            pData->setup();
            if (pData->isSetup()) {
                mSetupMarkerData.erase(pData);
                setupNumData--;
                i--;
            }
        }
    }
    if (setupNum != prevNum && setupNum == 0) {
        canUpdateDisp = true;
    }
    if (setupNumData != prevNumData && setupNumData == 0) {
        canUpdateDisp = true;
    }
    if (canUpdateDisp) {
        calcPriority();
        sortMarkerDataList();
        updateDisp();
    }
    for (u32 i = 0; i < DATA_TYPE_NUM; i++) {
        if (mpNpcUnitMarkerData[i] != nullptr) {
            mpNpcUnitMarkerData[i]->updateDisp();
        }
    }
}

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::setup() {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setup")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::updateDisp() {
    DDON_STUB("cQuestMarkerManager::cMarkerData::updateDisp")
    /* stub */
}

void cQuestMarkerManager::callbackActiveQuest(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

void cQuestMarkerManager::callbackOrderQuest(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

void cQuestMarkerManager::callbackBuyHint(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

void cQuestMarkerManager::callbackKilledEnemy(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

void cQuestMarkerManager::callbackContentsPlayStart(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

void cQuestMarkerManager::callbackUpdateCache(cQuestEventArg* pArg) {
    calcPriority();
    sortMarkerDataList();
    updateDisp();
}

cQuestMarkerManager::cQuestMarkerManager() : mCurrentStageNo(0u), mIsModifiedPriority(false) {
    cQuestMarkerManager::cMarkerTask::setManager(this);
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(1u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackActiveQuest));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(2u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackActiveQuest));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(3u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackOrderQuest));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(4u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackBuyHint));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(5u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackKilledEnemy));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(6u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackContentsPlayStart));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(7u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackContentsPlayStart));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(13u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackUpdateCache));
    sQuestManagerExt::getInstance()->csUnlock();
    sQuestManagerExt::getInstance()->csLock();
    sQuestManagerExt::getInstance()->getQuestEventMgr()->addListener(14u, this, static_cast<cQuestEventManager::PFUNC>(&::cQuestMarkerManager::callbackUpdateCache));
    sQuestManagerExt::getInstance()->csUnlock();
    mMarkerTask.setAutoDelete(true);
    mCurrentStageNo = 0u;
    memset(mpNpcUnitMarkerData, 0, sizeof(mpNpcUnitMarkerData));
}

cQuestMarkerManager::~cQuestMarkerManager() {
    mSetupQuestListMarker.clear(true);
    mSetupMarkerData.clear(true);
    mSetupMapGroupNo.clear(true);
    for (u32 i = 0; i < 2; i++) {
        mpNpcUnitMarkerData[i] = nullptr;
        mQuestListMarker[i].deleteAll(true);
        mMarkerData[i].deleteAll(true);
        mMarkerDispList[i].clear(true);
    }
    mQuestList.deleteAll(true);
    mMarkerTask.deleteAll(true);
}

void cQuestMarkerManager::createProperty(MtPropertyList& s) {
}

MtUI* cQuestMarkerManager::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cQuestMarkerManager::release() {
    if (mSetupQuestListMarker.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetupQuestListMarker.mpArray));
    }
    mSetupQuestListMarker.mpArray = nullptr;
    mSetupQuestListMarker.mLength = 0;
    mSetupQuestListMarker.mBufsiz = 0;
    if (mSetupMarkerData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetupMarkerData.mpArray));
    }
    mSetupMarkerData.mpArray = nullptr;
    mSetupMarkerData.mLength = 0;
    mSetupMarkerData.mBufsiz = 0;
    if (mSetupMapGroupNo.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSetupMapGroupNo.mpArray));
    }
    mSetupMapGroupNo.mpArray = nullptr;
    mSetupMapGroupNo.mBufsiz = 0;
    mSetupMapGroupNo.mLength = 0;
    mCurrentStageNo = 0;
    mpNpcUnitMarkerData[0] = nullptr;
    if (mMarkerData[0].mLength != 0) {
        u32 v0_0 = mMarkerData[0].mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMarkerData[0].mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMarkerData[0].mpArray[i0_3];
                v1_0 = mMarkerData[0].mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMarkerData[0].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerData[0].mpArray));
    }
    mMarkerData[0].mpArray = nullptr;
    mMarkerData[0].mBufsiz = 0;
    mMarkerData[0].mLength = 0;
    if (mMarkerDispList[0].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerDispList[0].mpArray));
    }
    mMarkerDispList[0].mpArray = nullptr;
    mMarkerDispList[0].mBufsiz = 0;
    mMarkerDispList[0].mLength = 0;
    mpNpcUnitMarkerData[1] = nullptr;
    if (mMarkerData[1].mLength != 0) {
        u32 v3_0 = mMarkerData[1].mLength;
        unsigned int i3_3 = 0;
        u32 v4_0;
        for (;;) {
            if (mMarkerData[1].mpArray[i3_3] == nullptr) {
                v4_0 = v3_0;
            } else {
                delete mMarkerData[1].mpArray[i3_3];
                v4_0 = mMarkerData[1].mLength;
            }
            if ((i3_3 + 1u) < v4_0) {
                v3_0 = v4_0;
                i3_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMarkerData[1].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerData[1].mpArray));
    }
    mMarkerData[1].mpArray = nullptr;
    mMarkerData[1].mBufsiz = 0;
    mMarkerData[1].mLength = 0;
    if (mMarkerDispList[1].mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerDispList[1].mpArray));
    }
    mMarkerDispList[1].mpArray = nullptr;
    mMarkerDispList[1].mLength = 0;
    mMarkerDispList[1].mBufsiz = 0;
    if (mMarkerTask.mLength != 0) {
        u32 v6_0 = mMarkerTask.mLength;
        unsigned int i6_3 = 0;
        u32 v7_0;
        for (;;) {
            if (mMarkerTask.mpArray[i6_3] == nullptr) {
                v7_0 = v6_0;
            } else {
                delete mMarkerTask.mpArray[i6_3];
                v7_0 = mMarkerTask.mLength;
            }
            if ((i6_3 + 1u) < v7_0) {
                v6_0 = v7_0;
                i6_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMarkerTask.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarkerTask.mpArray));
    }
    mMarkerTask.mpArray = nullptr;
    mMarkerTask.mBufsiz = 0;
    mMarkerTask.mLength = 0;
}

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoBase::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoBase;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoBase::getMarkerInfoForNpc() const {
    return nullptr;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoBase::getMarkerInfoForOm() const {
    return nullptr;
}

void cQuestMarkerManager::cQuestSetMarkerInfoBase::move() {
}

cQuestMarkerManager::cQuestSetMarkerInfoBase::~cQuestSetMarkerInfoBase() {
}

void cQuestMarkerManager::cQuestSetMarkerInfoBase::createProperty(MtPropertyList& s) {
}

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoStage::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoStage;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoStage::getMarkerInfoForNpc() const {
    return mpMarkerInfoNpc;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoStage::getMarkerInfoForOm() const {
    return mpMarkerInfoOm;
}

void cQuestMarkerManager::cQuestSetMarkerInfoStage::move() {
    if (mIsFinishedLoading) {
        return;
    }
    if (!sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(getQuestId())) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    }
    MtString arcName;
    MtString resId;
    arcName.format("q%08d", getQuestId().toU32());
    resId.format("RES_ID_MARKER_ST%04d_NPC", mStageNo);
    mpMarkerInfoNpc = static_cast<rQuestMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resId.ptr(), 0x80, false));
    resId.format("RES_ID_MARKER_ST%04d_OM", mStageNo);
    mpMarkerInfoOm = static_cast<rQuestMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resId.ptr(), 0x80, false));
    mIsFinishedLoading = true;
}

cQuestMarkerManager::cQuestSetMarkerInfoStage::~cQuestSetMarkerInfoStage() {
    if (mpMarkerInfoNpc != nullptr) {
        mpMarkerInfoNpc->release();
        mpMarkerInfoNpc = nullptr;
    }
    if (mpMarkerInfoOm == nullptr) {
        return;
    }
    mpMarkerInfoOm->release();
    mpMarkerInfoOm = nullptr;
}

void cQuestMarkerManager::cQuestSetMarkerInfoStage::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
}

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoFieldArea;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getMarkerInfoForNpc() const {
    return mpMarkerInfoNpc;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getMarkerInfoForOm() const {
    return mpMarkerInfoOm;
}

void cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::move() {
    if (mIsFinishedLoading) {
        return;
    }
    if (!sQuestManagerExt::getInstance()->isFinishedLoadingQuestResource(getQuestId())) {
        return;
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
        return;
    }
    MtString arcName;
    MtString resId;
    arcName.format("q%08d", getQuestId().toU32());
    resId.format("RES_ID_MARKER_FA%03d_NPC", mFieldAreaId);
    mpMarkerInfoNpc = static_cast<rFieldAreaMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resId.ptr(), 0x80, false));
    resId.format("RES_ID_MARKER_FA%03d_OM", mFieldAreaId);
    mpMarkerInfoOm = static_cast<rFieldAreaMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resId.ptr(), 0x80, false));
    mIsFinishedLoading = true;
}

cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::~cQuestSetMarkerInfoFieldArea() {
    if (mpMarkerInfoNpc != nullptr) {
        mpMarkerInfoNpc->release();
        mpMarkerInfoNpc = nullptr;
    }
    if (mpMarkerInfoOm == nullptr) {
        return;
    }
    mpMarkerInfoOm->release();
    mpMarkerInfoOm = nullptr;
}

void cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mFieldAreaId", &mFieldAreaId, 0u, 0u);
}

MtObject* cQuestMarkerManager::cMarkerTask::MyDTI::newInstance() const {
    return new (16u) cMarkerTask;
}

cQuestMarkerManager::cMarkerTask::~cMarkerTask() {
}

void cQuestMarkerManager::cMarkerTask::createProperty(MtPropertyList& s) {
}

MtUI* cQuestMarkerManager::cMarkerTask::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cQuestMarkerManager::cMarkerData::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cMarkerData;
}

bool cQuestMarkerManager::cMarkerData::isDispSameStage() {
    const cMarkerTask* pMarkerTask = getTask();
    if (pMarkerTask == nullptr) {
        return false;
    }
    switch (pMarkerTask->getTargetType()) {
        case nQuest::MARKER_DISP_TYPE_NPC_UNIT:
            if (static_cast<sAreaExt*>(sArea::getInstance())->isStage() && mMarker.length() != 0) {
                MtVector3 pos;
                setupMarkerAtNpcUnit(pos);
                if (mMarker[0]->getMarkerInfo().getPosList().length() != 0) {
                    nMarker::cMarkerInfo::cVector3* pPos = mMarker[0]->getMarkerInfo().getPosList()[0];
                    *pPos = nMarker::cMarkerInfo::cVector3(pos);
                }
            }
            break;
        case nQuest::MARKER_DISP_TYPE_STAGE:
            return false;
        default:
            break;
    }
    return true;
}

bool cQuestMarkerManager::cMarkerData::setupMarkerAtNpcUnit(MtVector3& pos) const {
    nQuest::QUEST_ID searchQuestId(getTask()->getTargetQuestId());
    u32 t0 = nLayout::createUniqueIDQuestSet(searchQuestId.nQuest::QUEST_ID::operator unsigned int(), static_cast<s32>(getTask()->getStageNo()), getTask()->getGroupNo(), getTask()->getSetNo());
    const uBaseModel* pModel = sNpcManager::getInstance()->getLayoutUnit(t0);
    if (pModel != nullptr) {
        const MtDTI& t2 = pModel->getDTI();
        MT_CTSTR v0_1 = uNpc::DTI.mName;
        for (const MtDTI* v0_0 = &t2;;) {
            if (v0_1 == v0_0->mName) {
                pos.x = pModel->mPos.x;
                pos.y = pModel->mPos.y;
                pos.z = pModel->mPos.z;
                pos.pad_ = 0.0f;
                return true;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    setupMarkerAtQuestNpc(pos);
    return false;
}

void cQuestMarkerManager::cMarkerData::setupSameStage(nQuest::QuestMarkerArray& marker) {
    MtVector3 pos(MtVector3::Zero);
    bool isFailed = false;
    switch (getTask()->getTargetType()) {
    case nQuest::MARKER_DISP_TYPE_LAYOUT_NPC:
    case nQuest::MARKER_DISP_TYPE_MYROOM_PARTERPAWN:
        isFailed = !setupMarkerAtLayoutNpc(pos); break;
    case nQuest::MARKER_DISP_TYPE_QUEST_NPC: isFailed = !setupMarkerAtQuestNpc(pos); break;
    case nQuest::MARKER_DISP_TYPE_NPC_UNIT: isFailed = !setupMarkerAtNpcUnit(pos); break;
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA:
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_MAIN:
    case nQuest::MARKER_DISP_TYPE_ENEMY_ENCOUNT_AREA_GM_SUB: isFailed = !setupMarkerAtEnemyEncountArea(pos); break;
    case nQuest::MARKER_DISP_TYPE_SCENARIO: isFailed = !setupMarkerAtScenario(pos); break;
    case nQuest::MARKER_DISP_TYPE_QUEST_OM: isFailed = !setupMarkerAtQuestOm(pos); break;
    case nQuest::MARKER_DISP_TYPE_LAYOUT_OM: isFailed = !setupMarkerAtLayoutOm(pos); break;
    case nQuest::MARKER_DISP_TYPE_STAGE:
    case nQuest::MARKER_DISP_TYPE_PRT:
    case nQuest::MARKER_DISP_TYPE_WHITE_DRAGON:
    case nQuest::MARKER_DISP_TYPE_QUEST_BOARD:
    case nQuest::MARKER_DISP_TYPE_WARP_POINT:
    case nQuest::MARKER_DISP_TYPE_WAREHOUSE:
    case nQuest::MARKER_DISP_TYPE_MYROOM_RIMSTONE:
    case nQuest::MARKER_DISP_TYPE_CLAN_QUEST_BOARD:
    case nQuest::MARKER_DISP_TYPE_PHOTO: setupMarkerAtDirect(pos); break;
    default: break;
    }
    nQuest::cQuestMarker* pMarker = new (16u) nQuest::cQuestMarker();
    if (pMarker) {
        if (isFailed) {
            pMarker->setActive(false);
        }
        marker.add(pMarker);
        pMarker->setActive(true);
        pMarker->setQuestId(getTask()->getQuestId());
        pMarker->setScheduleId(getTask()->getScheduleId());
        pMarker->setTargetType(getTask()->getTargetType());
        pMarker->setIsOrder(getTask()->isOrder());
        pMarker->setStageNo(getTask()->getStageNo());
        pMarker->setGroupNo(getTask()->getGroupNo());
        pMarker->setPosition(pos);
        pMarker->setQuestType(getTask()->getQuestType());
        cMarkerTask::getManager()->mSetupMapGroupNo.add(this);
    }
}

void cQuestMarkerManager::cMarkerData::setupOtherStage(nQuest::QuestMarkerArray& marker, u32 goalStage) const {
    nQuest::cQuestMarker* pMarker = new (16u) nQuest::cQuestMarker;
    if (pMarker == nullptr) {
        return;
    }
    pMarker->setPosition(MtVector3::Zero);
    pMarker->setQuestType(getTask()->getQuestType());
    pMarker->setActive(true);
    pMarker->setQuestId(getTask()->getQuestId());
    pMarker->setScheduleId(getTask()->getScheduleId());
    pMarker->setTargetType(getTask()->getTargetType());
    pMarker->setIsOrder(getTask()->isOrder());
    pMarker->setStageNo(goalStage);
    pMarker->setMapGroupNo(getTask()->getMapGroupNo());
    marker.add(pMarker);
}

bool cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutNpc(MtVector3& pos) const {
    const cResource* pInfo = nullptr;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        pInfo = sMarker::getInstance()->getStageMarkerInfo(rQuestMarkerInfo::RES_TYPE_NPC);
        break;
    case DATA_TYPE_MAP:
        pInfo = sMarker::getInstance()->getFieldAreaMarkerInfo(rQuestMarkerInfo::RES_TYPE_NPC);
        break;
    default:
        break;
    }
    if (pInfo == nullptr) {
        return false;
    }
    u32 t0;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        t0 = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList.length();
        break;
    case DATA_TYPE_MAP:
        t0 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList().length();
        break;
    default:
        t0 = 0;
        break;
    }
    const u32 nodeNum = t0;
    for (u32 i = 0; i < nodeNum; i++) {
        u32 t1;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t1 = static_cast<const rQuestMarkerInfo*>(pInfo)->mStageNo;
            break;
        case DATA_TYPE_MAP:
            t1 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mStageNo;
            break;
        default:
            t1 = 0;
            break;
        }
        if (t1 != getTask()->getStageNo()) {
            continue;
        }
        u32 t2;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t2 = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mUniqueId;
            break;
        case DATA_TYPE_MAP:
            t2 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mUniqueId;
            break;
        default:
            t2 = 0;
            break;
        }
        if (t2 != getTask()->getUniqueId()) {
            continue;
        }
        const MtVector3* t3;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t3 = &static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mPos;
            break;
        case DATA_TYPE_MAP:
            t3 = &static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mPos;
            break;
        default:
            t3 = &MtVector3::Zero;
            break;
        }
        pos = *t3;
        return true;
    }
    return false;
}

__attribute__((weak)) bool cQuestMarkerManager::cMarkerData::setupMarkerAtQuestNpc(MtVector3& pos) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupMarkerAtQuestNpc")
    return {};
}

bool cQuestMarkerManager::cMarkerData::setupMarkerAtEnemyEncountArea(MtVector3& pos) const {
    const cResource* pInfo = nullptr;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        pInfo = sMarker::getInstance()->getStageMarkerInfo(rQuestMarkerInfo::RES_TYPE_RETURNAREA);
        break;
    case DATA_TYPE_MAP:
        pInfo = sMarker::getInstance()->getFieldAreaMarkerInfo(rQuestMarkerInfo::RES_TYPE_RETURNAREA);
        break;
    default:
        break;
    }
    if (pInfo == nullptr) {
        return false;
    }
    u32 t0;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        t0 = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList.length();
        break;
    case DATA_TYPE_MAP:
        t0 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList().length();
        break;
    default:
        t0 = 0;
        break;
    }
    const u32 nodeNum = t0;
    for (u32 i = 0; i < nodeNum; i++) {
        u32 t1;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t1 = static_cast<const rQuestMarkerInfo*>(pInfo)->mStageNo;
            break;
        case DATA_TYPE_MAP:
            t1 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mStageNo;
            break;
        default:
            t1 = 0;
            break;
        }
        if (t1 != getTask()->getStageNo()) {
            continue;
        }
        u32 t2;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t2 = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mGroupNo;
            break;
        case DATA_TYPE_MAP:
            t2 = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mGroupNo;
            break;
        default:
            t2 = 0;
            break;
        }
        if (t2 != getTask()->getGroupNo()) {
            continue;
        }
        const MtVector3* t3;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            t3 = &static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mPos;
            break;
        case DATA_TYPE_MAP:
            t3 = &static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mPos;
            break;
        default:
            t3 = &MtVector3::Zero;
            break;
        }
        pos = *t3;
        return true;
    }
    return false;
}

bool cQuestMarkerManager::cMarkerData::setupMarkerAtScenario(MtVector3& pos) const {
    const cResource* pInfo = nullptr;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        pInfo = sMarker::getInstance()->getStageMarkerInfo(rQuestMarkerInfo::RES_TYPE_SCE_HIT);
        break;
    case DATA_TYPE_MAP:
        pInfo = sMarker::getInstance()->getFieldAreaMarkerInfo(rQuestMarkerInfo::RES_TYPE_SCE_HIT);
        break;
    default:
        break;
    }
    if (pInfo == nullptr) {
        return false;
    }
    u32 num;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        num = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList.length();
        break;
    case DATA_TYPE_MAP:
        num = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList().length();
        break;
    default:
        num = 0;
        break;
    }
    const u32 nodeNum = num;
    for (u32 i = 0; i < nodeNum; i++) {
        u32 stageNo;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            stageNo = static_cast<const rQuestMarkerInfo*>(pInfo)->mStageNo;
            break;
        case DATA_TYPE_MAP:
            stageNo = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mStageNo;
            break;
        default:
            stageNo = 0;
            break;
        }
        if (stageNo != getTask()->getStageNo()) {
            continue;
        }
        u32 uniqueId;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            uniqueId = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mUniqueId;
            break;
        case DATA_TYPE_MAP:
            uniqueId = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mUniqueId;
            break;
        default:
            uniqueId = 0;
            break;
        }
        if (uniqueId != getTask()->getUniqueId()) {
            continue;
        }
        const MtVector3* pPos;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            pPos = &static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mPos;
            break;
        case DATA_TYPE_MAP:
            pPos = &static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mPos;
            break;
        default:
            pPos = &MtVector3::Zero;
            break;
        }
        pos = *pPos;
        return true;
    }
    return false;
}

__attribute__((weak)) bool cQuestMarkerManager::cMarkerData::setupMarkerAtQuestOm(MtVector3& pos) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupMarkerAtQuestOm")
    return {};
}

bool cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutOm(MtVector3& pos) const {
    const cResource* pInfo = nullptr;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        pInfo = sMarker::getInstance()->getStageMarkerInfo(rQuestMarkerInfo::RES_TYPE_OM);
        break;
    case DATA_TYPE_MAP:
        pInfo = sMarker::getInstance()->getFieldAreaMarkerInfo(rQuestMarkerInfo::RES_TYPE_OM);
        break;
    default:
        break;
    }
    if (pInfo == nullptr) {
        return false;
    }
    u32 num;
    switch (getDataType()) {
    case DATA_TYPE_MINIMAP:
        num = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList.length();
        break;
    case DATA_TYPE_MAP:
        num = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList().length();
        break;
    default:
        num = 0;
        break;
    }
    const u32 nodeNum = num;
    for (u32 i = 0; i < nodeNum; i++) {
        u32 stageNo;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            stageNo = static_cast<const rQuestMarkerInfo*>(pInfo)->mStageNo;
            break;
        case DATA_TYPE_MAP:
            stageNo = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mStageNo;
            break;
        default:
            stageNo = 0;
            break;
        }
        if (stageNo != getTask()->getStageNo()) {
            continue;
        }
        u32 groupNo;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            groupNo = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mGroupNo;
            break;
        case DATA_TYPE_MAP:
            groupNo = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mGroupNo;
            break;
        default:
            groupNo = 0;
            break;
        }
        if (groupNo != getTask()->getGroupNo()) {
            continue;
        }
        u32 setNo;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            setNo = static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mUniqueId;
            break;
        case DATA_TYPE_MAP:
            setNo = static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mUniqueId;
            break;
        default:
            setNo = 0;
            break;
        }
        if (setNo != getTask()->getSetNo()) {
            continue;
        }
        const MtVector3* pPos;
        switch (getDataType()) {
        case DATA_TYPE_MINIMAP:
            pPos = &static_cast<const rQuestMarkerInfo*>(pInfo)->mInfoList[i]->mPos;
            break;
        case DATA_TYPE_MAP:
            pPos = &static_cast<const rFieldAreaMarkerInfo*>(pInfo)->getMarkerInfoList()[i]->mPos;
            break;
        default:
            pPos = &MtVector3::Zero;
            break;
        }
        pos = *pPos;
        return true;
    }
    return false;
}

cQuestMarkerManager::cMarkerData::~cMarkerData() {
    if (mMarker.mLength != 0) {
        u32 v0_0 = mMarker.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mMarker.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mMarker.mpArray[i0_3];
                v1_0 = mMarker.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mMarker.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mMarker.mpArray));
    }
    mMarker.mpArray = nullptr;
    mMarker.mBufsiz = 0;
    mMarker.mLength = 0;
    mpParent = nullptr;
}

void cQuestMarkerManager::cMarkerData::createProperty(MtPropertyList& s) {
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoBase::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoBase::DTI;
}

const MtDTI& cQuestMarkerManager::cMarkerData::getDTI() const {
    return cQuestMarkerManager::cMarkerData::DTI;
}

const MtDTI& cQuestMarkerManager::getDTI() const {
    return cQuestMarkerManager::DTI;
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoStage::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoStage::DTI;
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::DTI;
}

const MtDTI& cQuestMarkerManager::cMarkerTask::getDTI() const {
    return cQuestMarkerManager::cMarkerTask::DTI;
}

inline cQuestMarkerManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::MyDTI cQuestMarkerManager::DTI("cQuestMarkerManager", &::cQuestFunctionManagerBase::DTI, 384ul, 0u, 0u);

inline cQuestMarkerManager::cQuestSetMarkerInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::cQuestSetMarkerInfoBase::MyDTI cQuestMarkerManager::cQuestSetMarkerInfoBase::DTI("cQuestMarkerManager::cQuestSetMarkerInfoBase", &::MtObject::DTI, 32ul, 0u, 0u);

inline cQuestMarkerManager::cQuestSetMarkerInfoStage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::cQuestSetMarkerInfoStage::MyDTI cQuestMarkerManager::cQuestSetMarkerInfoStage::DTI("cQuestMarkerManager::cQuestSetMarkerInfoStage", &::cQuestMarkerManager::cQuestSetMarkerInfoBase::DTI, 56ul, 0u, 0u);

inline cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::MyDTI cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::DTI("cQuestMarkerManager::cQuestSetMarkerInfoFieldArea", &::cQuestMarkerManager::cQuestSetMarkerInfoBase::DTI, 56ul, 0u, 0u);

inline cQuestMarkerManager::cMarkerTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::cMarkerTask::MyDTI cQuestMarkerManager::cMarkerTask::DTI("cQuestMarkerManager::cMarkerTask", &::MtObject::DTI, 96ul, 0u, 0u);

inline cQuestMarkerManager::cMarkerData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestMarkerManager::cMarkerData::MyDTI cQuestMarkerManager::cMarkerData::DTI("cQuestMarkerManager::cMarkerData", &::MtObject::DTI, 56ul, 0u, 0u);

inline s32 cQuestMarkerManager::cMarkerTask::getMapGroupNo() const {
    return mMapGroupNo;
}

inline const MtVector3& cQuestMarkerManager::cMarkerTask::getPos() const {
    // unproven
    return mPos;
}

template MtTypedArray<nQuest::cQuestMarker>::~MtTypedArray();

template MtTypedArray<cQuestMarkerManager::cMarkerData>::~MtTypedArray();

template MtTypedArray<cQuestMarkerManager::cQuestSetMarkerInfoBase>::~MtTypedArray();

template MtTypedArray<cQuestMarkerManager::cMarkerTask>::~MtTypedArray();

