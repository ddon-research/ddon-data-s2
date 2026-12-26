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

const MtDTI& cQuestMarkerManager::getDTI() const {
    return cQuestMarkerManager::DTI;
}

void* cQuestMarkerManager::operator new(size_t sz, u32 align) {
    return cQuestMarkerManager::getAllocator()->memAlloc(sz, align, cQuestMarkerManager::DTI.getID());
}

__attribute__((weak)) void cQuestMarkerManager::callbackChangeFieldArea(const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo) {
    DDON_STUB("cQuestMarkerManager::callbackChangeFieldArea")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::callbackChangeStage(s32 stageNo) {
    DDON_STUB("cQuestMarkerManager::callbackChangeStage")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::callbackChangeResourceCore(cQuestMarkerManager::DATA_TYPE dataType, u32 stageNo) {
    DDON_STUB("cQuestMarkerManager::callbackChangeResourceCore")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::loadQuestSetMarker(nQuest::QUEST_ID questId) {
    DDON_STUB("cQuestMarkerManager::loadQuestSetMarker")
    /* stub */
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

__attribute__((weak)) void cQuestMarkerManager::removeMarker(nQuest::SCHEDULE_ID scheduleId, s32 processNo) {
    DDON_STUB("cQuestMarkerManager::removeMarker")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::removeMarkerAtReturnAreaPos(nQuest::SCHEDULE_ID scheduleId, s32 processNo, u32 stageNo, u32 groupNo) {
    DDON_STUB("cQuestMarkerManager::removeMarkerAtReturnAreaPos")
    /* stub */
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

__attribute__((weak)) bool cQuestMarkerManager::hasMarkerNpc(nQuest::SCHEDULE_ID scheduleId, u32 npcId, nQuest::QUEST_ID setQuestId) const {
    DDON_STUB("cQuestMarkerManager::hasMarkerNpc")
    return {};
}

__attribute__((weak)) nQuest::SCHEDULE_ID cQuestMarkerManager::getScheduleIdFromMarkerType(nQuest::MARKER_DISP_TYPE type) const {
    DDON_STUB("cQuestMarkerManager::getScheduleIdFromMarkerType")
    __builtin_unreachable();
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

__attribute__((weak)) void cQuestMarkerManager::addMarkerTask(cQuestMarkerManager::cMarkerTask* pTask) {
    DDON_STUB("cQuestMarkerManager::addMarkerTask")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::addDispMarkerList(nQuest::QuestMarkerArray& dispMarkerList, const cQuestMarkerManager::MarkerDataArray& src, bool enableQuestMarker) const {
    DDON_STUB("cQuestMarkerManager::addDispMarkerList")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::move() {
    DDON_STUB("cQuestMarkerManager::move")
    /* stub */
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

MtObject* cQuestMarkerManager::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager;
}

const MtDTI& cQuestMarkerManager::cMarkerTask::getDTI() const {
    return cQuestMarkerManager::cMarkerTask::DTI;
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

cQuestMarkerManager::cMarkerTask::~cMarkerTask() {
}

void cQuestMarkerManager::cMarkerTask::createProperty(MtPropertyList& s) {
}

MtUI* cQuestMarkerManager::cMarkerTask::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

cQuestMarkerManager* cQuestMarkerManager::cMarkerTask::mpParent;

MtObject* cQuestMarkerManager::cMarkerTask::MyDTI::newInstance() const {
    return new (16u) cMarkerTask;
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoBase::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoBase::DTI;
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

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoBase::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoBase;
}

const MtDTI& cQuestMarkerManager::cMarkerData::getDTI() const {
    return cQuestMarkerManager::cMarkerData::DTI;
}

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::updateDisp() {
    DDON_STUB("cQuestMarkerManager::cMarkerData::updateDisp")
    /* stub */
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

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::setup() {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setup")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::setupSameStage(nQuest::QuestMarkerArray& marker) {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupSameStage")
    /* stub */
}

__attribute__((weak)) void cQuestMarkerManager::cMarkerData::setupOtherStage(nQuest::QuestMarkerArray& marker, u32 goalStage) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupOtherStage")
    /* stub */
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

__attribute__((weak)) bool cQuestMarkerManager::cMarkerData::setupMarkerAtScenario(MtVector3& pos) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupMarkerAtScenario")
    return {};
}

__attribute__((weak)) bool cQuestMarkerManager::cMarkerData::setupMarkerAtQuestOm(MtVector3& pos) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupMarkerAtQuestOm")
    return {};
}

__attribute__((weak)) bool cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutOm(MtVector3& pos) const {
    DDON_STUB("cQuestMarkerManager::cMarkerData::setupMarkerAtLayoutOm")
    return {};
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

MtObject* cQuestMarkerManager::cMarkerData::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cMarkerData;
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoStage::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoStage::DTI;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoStage::getMarkerInfoForNpc() const {
    return mpMarkerInfoNpc;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoStage::getMarkerInfoForOm() const {
    return mpMarkerInfoOm;
}

__attribute__((weak)) void cQuestMarkerManager::cQuestSetMarkerInfoStage::move() {
    DDON_STUB("cQuestMarkerManager::cQuestSetMarkerInfoStage::move")
    /* stub */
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

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoStage::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoStage;
}

const MtDTI& cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getDTI() const {
    return cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::DTI;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getMarkerInfoForNpc() const {
    return mpMarkerInfoNpc;
}

cResource* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::getMarkerInfoForOm() const {
    return mpMarkerInfoOm;
}

__attribute__((weak)) void cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::move() {
    DDON_STUB("cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::move")
    /* stub */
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

MtObject* cQuestMarkerManager::cQuestSetMarkerInfoFieldArea::MyDTI::newInstance() const {
    return new (16u) cQuestMarkerManager::cQuestSetMarkerInfoFieldArea;
}

__attribute__((weak)) bool sortMarkerData(const cQuestMarkerManager::cMarkerData* pDataA, const cQuestMarkerManager::cMarkerData* pDataB, u32 param) {
    DDON_STUB("sortMarkerData")
    return {};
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

template MtTypedArray<cQuestMarkerManager::cMarkerData>::~MtTypedArray();

template MtTypedArray<cQuestMarkerManager::cMarkerTask>::~MtTypedArray();

template MtTypedArray<cQuestMarkerManager::cQuestSetMarkerInfoBase>::~MtTypedArray();

template MtTypedArray<nQuest::cQuestMarker>::~MtTypedArray();

