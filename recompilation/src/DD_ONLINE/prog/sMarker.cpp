// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "sMarker.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cGUIFloorManager.h"
#include "cQuestMarkerManager.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMarker.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rDungeonMarker.h"
#include "rFieldAreaAdjoinList.h"
#include "rFieldAreaList.h"
#include "rFieldAreaMarkerInfo.h"
#include "../../XFramework/rGUIMessage.h"
#include "rQuestMarkerInfo.h"
#include "rStageAdjoinList.h"
#include "rStageConnect.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uCoord.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sMarker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMarker::MyDTI sMarker::DTI("sMarker", &::cSystem::DTI, 352ul, 0u, 0u);

sMarker* sMarker::mpInstance;

inline sMarker::cLoadResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMarker::cLoadResource::MyDTI sMarker::cLoadResource::DTI("sMarker::cLoadResource", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sMarker::MyDTI::newInstance() const {
    return new (16u) sMarker;
}

void* sMarker::operator new(size_t sz, u32 align) {
    return sMarker::getAllocator()->memAlloc(sz, align, sMarker::DTI.getID());
}

const nMarker::cMarkerInfo* sMarker::getMarkerInfoStage(const nQuest::cQuestMarker* pMarker) {
    if (pMarker == nullptr || sArea::getInstance()->getArea(2) == nullptr) {
        return nullptr;
    }
    const nMarker::cMarkerInfo* pMarkerInfo = getMarkerInfoStageWarp(pMarker);
    if (pMarkerInfo != nullptr) {
        return pMarkerInfo;
    }
    if (pMarker->getStageNo() == static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo()) {
        return pMarker->getMarkerInfoPtr();
    }
    if (mpDungeonMarker != nullptr) {
        const u32 num = mDungeonAdjoinMarkerInfoList.length();
        for (u32 i = 0; i < num; i++) {
            nMarker::cMarkerInfo* pInfo = mDungeonAdjoinMarkerInfoList[i];
            if (pInfo->getStageNo() == pMarker->getStageNo()) {
                return pInfo;
            }
        }
        uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
        if (pPl != nullptr) {
            s32 plGroupNo = cGUIFloorManager::DISABLE_GROUP;
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(pPl->getPos(), plGroupNo);
            const u32 num = mpDungeonMarker->getWarpPosNum(plGroupNo, pMarker->getStageNo(), pMarker->getMapGroupNo());
            if (num != 0) {
                nMarker::cMarkerInfo* pResult = new (16u) nMarker::cMarkerInfo;
                pResult->setStageNo(pMarker->getStageNo());
                pResult->setIsAdjoin(true);
                mDungeonAdjoinMarkerInfoList.add(pResult);
                for (u32 i = 0; i < num; i++) {
                    pResult->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, pMarker->getStageNo(), pMarker->getMapGroupNo(), i));
                }
                return pResult;
            }
        }
    }
    return getStageAdjoinMarkerInfo(pMarker->getStageNo());
}

const nMarker::cMarkerInfo* sMarker::getMarkerInfoStageWarp(const nQuest::cQuestMarker* pMarker) {
    if (pMarker->getMarkerInfo().getPosList().length() == 0) {
        return nullptr;
    }
    cGUIFloorManager* pfloorMng = static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorManager();
    if (pfloorMng == nullptr || pfloorMng->getPartsLength() == 0) {
        return nullptr;
    }
    const s32 nowGroupNo = pfloorMng->getHitFloorGroupNo();
    if (nowGroupNo == -1) {
        return nullptr;
    }
    if (mMapFloorGroupNo != nowGroupNo) {
        updateMarkerInfoStageWarpCache();
        mMapFloorGroupNo = nowGroupNo;
    }
    if (pMarker->getStageNo() != static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo()) {
        nMarker::cWarpMarkerInfoStage* pResult = getWarpAdjoinMarkerinfoStageList(pMarker);
        if (pResult != nullptr) {
            return pResult;
        }
        return cacheWarpAdjoinMarkerInfoStageList(pMarker);
    } else {
        nMarker::cWarpMarkerInfo* pResult = getWarpAdjoinMarkerinfo(pMarker);
        if (pResult != nullptr) {
            return pResult;
        }
        return cacheWarpAdjoinMarkerInfo(pMarker);
    }
}

const nMarker::cMarkerInfo* sMarker::getStageAdjoinMarkerInfo(s32 stageNo) {
    u32 v0_9 = mStageAdjoinMarkerInfoList.mLength;
    MtObject* v6_8;
    if (v0_9 != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* * t0 = mStageAdjoinMarkerInfoList.getBuffer();
            MtObject* t1 = t0[static_cast<int>(i0_3)];
            if (t1 != nullptr) {
                if (stageNo == static_cast<int>(static_cast<nMarker::cMarkerInfo*>(t1)->getStageNo())) {
                    v6_8 = t1;
                    return static_cast<const nMarker::cMarkerInfo*>(v6_8);
                }
            }
            if ((i0_3 + 1u) < v0_9) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    rStageAdjoinList* t2 = mpStageAdjoinListRes;
    if (t2 == nullptr) {
        v6_8 = nullptr;
    } else {
        rStageAdjoinList::cAdjoinInfo* pAdjoinInfo = t2->getNextStageAdjoinInfo(stageNo);
        if (pAdjoinInfo == nullptr) {
            v6_8 = nullptr;
        } else {
            nMarker::cMarkerInfo* pInfo = new (16u) nMarker::cMarkerInfo;
            if (pInfo == nullptr) {
                v6_8 = nullptr;
            } else {
                pInfo->setStageNo(static_cast<short>(stageNo));
                pInfo->setIsAdjoin(true);
                u32 v3_12 = pAdjoinInfo->mIndex.mLength;
                if (v3_12 != 0) {
                    for (unsigned int i3_3 = 0;;) {
                        MtObject* * t7 = pAdjoinInfo->mIndex.getBuffer();
                        MtObject* t8 = t7[static_cast<int>(i3_3)];
                        u16 t9 = static_cast<rStageAdjoinList::cAdjoinInfo::cIndex*>(t8)->mIndex;
                        rStageAdjoinList* t10 = mpStageAdjoinListRes;
                        rStageAdjoinList::cJumpPosition* pPos = t10->getJumpPosition(t9);
                        if (pPos != nullptr) {
                            pInfo->addPosition(pPos->mPos);
                        }
                        if (v3_12 != (i3_3 + 1u)) {
                            i3_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                u32 t12 = mStageAdjoinMarkerInfoList.mLength;
                u32 t13 = mStageAdjoinMarkerInfoList.mBufsiz;
                if (t12 < t13) {
                    mStageAdjoinMarkerInfoList.mLength = t12 + 1u;
                    MtObject* * t14 = mStageAdjoinMarkerInfoList.mpArray;
                    t14[t12] = static_cast<MtObject*>(pInfo);
                } else {
                    MtAllocator* t15 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                    unsigned long t17 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t15) + 0);
                    void* t18 = t15->memAlloc(static_cast<size_t>(t13 + 32u) * 8, 16u);
                    memset(t18, 0, static_cast<size_t>(t13 + 32u) * 8);
                    MtObject* * t21 = mStageAdjoinMarkerInfoList.mpArray;
                    u32 t22 = mStageAdjoinMarkerInfoList.mLength;
                    memcpy(t18, static_cast<const void*>(t21), static_cast<size_t>(t22) * 8);
                    MtAllocator* t24 = MtMemoryAllocator::getAllocator(MtArray::DTI);
                    unsigned long t26 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t24) + 0);
                    MtObject* * t27 = mStageAdjoinMarkerInfoList.mpArray;
                    t24->memFree(static_cast<void*>(t27));
                    mStageAdjoinMarkerInfoList.mpArray = static_cast<MtObject* *>(t18);
                    mStageAdjoinMarkerInfoList.mBufsiz = t13 + 32u;
                    u32 t28 = mStageAdjoinMarkerInfoList.mLength;
                    mStageAdjoinMarkerInfoList.mLength = t28 + 1u;
                    mStageAdjoinMarkerInfoList.mpArray[t28] = static_cast<MtObject*>(pInfo);
                }
                v6_8 = pInfo;
            }
        }
    }
    return static_cast<const nMarker::cMarkerInfo*>(v6_8);
}

const nMarker::cMarkerInfo* sMarker::getMarkerInfoFieldArea(const nQuest::cQuestMarker* pMarker) {
    if (pMarker != nullptr) {
        if (mpFieldAreaList != nullptr) {
            s32 t0 = mFieldAreaId;
            s32 t1 = pMarker->getStageNo();
            if (mpFieldAreaList != nullptr) {
                if (t0 == static_cast<int>(mpFieldAreaList->getFieldAreaIdFromStageList(t1))) {
                    return pMarker->getMarkerInfoPtr();
                }
            } else {
                if (t0 == 0) {
                    return pMarker->getMarkerInfoPtr();
                }
            }
            return getFieldAreaAdjoinMarkerInfo(pMarker->getStageNo());
        }
    }
    return nullptr;
}

s32 sMarker::getLoadFieldAreaId() const {
    return mFieldAreaId;
}

u32 sMarker::getFieldAreaIdFromStageList(s32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getFieldAreaIdFromStageList(stageNo);
    } else {
        return 0;
    }
}

const nMarker::cMarkerInfo* sMarker::getFieldAreaAdjoinMarkerInfo(s32 stageNo) {
    const nMarker::cMarkerInfo* pReturnInfo = getFieldAreaAdjoinMarkerInfoFromCache(stageNo);
    if (pReturnInfo != nullptr) {
        return pReturnInfo;
    }
    
    if (hasCachedFieldAreaAdjoinMarkerInfo(stageNo)) {
        return nullptr;
    }
    
    if (mpFieldAreaAdjoinListRes == nullptr) {
        return nullptr;
    }
    
    const u32 infoNum = mpFieldAreaAdjoinListRes->getNextStageAdjoinInfoNum(stageNo);
    for (u32 i = 0; i < infoNum; i++) {
        rFieldAreaAdjoinList::cAdjoinInfo* pAdjoinInfo = mpFieldAreaAdjoinListRes->getNextStageAdjoinInfo(stageNo, static_cast<u8>(i));
        if (pAdjoinInfo == nullptr) {
            continue;
        }
    
        nMarker::cMarkerInfo* pInfo = new (16u) nMarker::cMarkerInfo();
        if (pInfo == nullptr) {
            continue;
        }
    
        pInfo->setStageNo(static_cast<s16>(stageNo));
        pInfo->setIsAdjoin(true);
    
        const u32 num = pAdjoinInfo->mPositions.length();
        for (u32 j = 0; j < num; j++) {
            rFieldAreaAdjoinList::cAdjoinInfo::cVector3* pPos = pAdjoinInfo->mPositions[j];
            if (pPos == nullptr) {
                continue;
            }
    
            pInfo->addPosition(pPos->mPos);
            pInfo->addCtrlFlag(pPos->mQuestId, pPos->mFlagId);
        }
    
        mFieldAreaAdjoinMarkerInfoList.add(pInfo);
    }
    
    return getFieldAreaAdjoinMarkerInfoFromCache(stageNo);
}

void sMarker::getStageWarpAdjoinMarkerInfo(const MtVector3& targetPos, nMarker::cMarkerInfo& markerInfo) {
    markerInfo.setStageNo(static_cast<short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(sGame::getInstance()) + 28)));
    if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageConnect() != nullptr) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            MtVector3 plPos;
            plPos.x = sPlayerManager::getInstance()->getMyPlayer()->mPos.x;
            plPos.y = sPlayerManager::getInstance()->getMyPlayer()->mPos.y;
            plPos.z = sPlayerManager::getInstance()->getMyPlayer()->mPos.z;
            MtVector3 markerPos;
            markerPos.x = targetPos.x;
            markerPos.y = targetPos.y;
            markerPos.z = targetPos.z;
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageConnect()->getMarKerPos(plPos, markerPos, markerInfo) != 0) {
                markerInfo.setIsAdjoin(true);
            } else {
                markerInfo.addPosition(targetPos);
            }
        } else {
            markerInfo.addPosition(targetPos);
        }
    } else {
        markerInfo.addPosition(targetPos);
    }
}

const nMarker::cMarkerInfo* sMarker::getFieldAreaAdjoinMarkerInfoFromCache(s32 stageNo) {
    const u32 num = mFieldAreaAdjoinMarkerInfoList.length();
    for (u32 i = 0; i < num; i++) {
        nMarker::cMarkerInfo* pInfo = mFieldAreaAdjoinMarkerInfoList[i];
        if (pInfo == nullptr) {
            continue;
        }
        if (pInfo->getStageNo() != stageNo) {
            continue;
        }
        bool isContinue = false;
        const u32 ctrlFlagNum = pInfo->getCtrlFlagList().length();
        for (u32 j = 0; j < ctrlFlagNum; j++) {
            nMarker::cMarkerInfo::cCtrlFlag* pFlag = pInfo->getCtrlFlagList()[j];
            if (!sQuestManagerExt::getInstance()->isQuestFlag(pFlag->getFalgNo(), nQuest::QUEST_ID(pFlag->getQuestId()))) {
                isContinue = true;
                break;
            }
        }
        if (isContinue) {
            continue;
        }
        return pInfo;
    }
    return nullptr;
}

s32 sMarker::getStageNo() const {
    return mStageNo;
}

s32 sMarker::getStageNoFromFieldAreaId(u32 idx, u32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getStageNoFromFieldAreaId(idx, stageNo);
    } else {
        return 0;
    }
}

u32 sMarker::getDispFieldAreaNumFromStageNo(u32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        u32 fieldId = mpFieldAreaList->getFieldAreaIdFromBelongStage(static_cast<s32>(stageNo));
        if (mpFieldAreaList != nullptr) {
            s32 t0 = mpFieldAreaList->getStageNoFromFieldAreaId(fieldId, 0u);
            u32 t1 = sGame::getInstance()->getArea(t0, static_cast<MtVector3*>(nullptr));
            u32 t2 = sGame::getInstance()->getLandId(t1);
            return mpFieldAreaList->getDispFieldAreaNum(t2, t1);
        } else {
            u32 t1 = sGame::getInstance()->getArea(0, static_cast<MtVector3*>(nullptr));
            u32 t2 = sGame::getInstance()->getLandId(t1);
            return mpFieldAreaList->getDispFieldAreaNum(t2, t1);
        }
    } else {
        return 0;
    }
}

u32 sMarker::getDispFieldAreaIdFromLandId(u32 landId) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getDispFieldAreaId(landId, 0u, 0u);
    } else {
        return 0;
    }
}

u32 sMarker::getDispLandFieldAreaId() const {
    if (mpFieldAreaList != nullptr) {
        u32 landId = sGame::getInstance()->getLandId();
        return mpFieldAreaList->getDispFieldAreaId(landId, 0u, 0u);
    } else {
        return 0;
    }
}

u32 sMarker::getFieldAreaIdFromBelongStage(s32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getFieldAreaIdFromBelongStage(stageNo);
    } else {
        return 0;
    }
}

s32 sMarker::getStageNoFromDispFieldAreaIdx(u32 dispStageNo, u32 idx) const {
    if (mpFieldAreaList != nullptr) {
        const u32 fieldId = mpFieldAreaList->getFieldAreaIdFromBelongStage(static_cast<s32>(dispStageNo));
        if (mpFieldAreaList != nullptr) {
            const s32 stageNo = mpFieldAreaList->getStageNoFromFieldAreaId(fieldId, 0u);
            const u32 areaId = sGame::getInstance()->getArea(stageNo, static_cast<MtVector3*>(nullptr));
            const u32 landId = sGame::getInstance()->getLandId(areaId);
            const u32 dispFieldId = mpFieldAreaList->getDispFieldAreaId(landId, areaId, idx);
            if (mpFieldAreaList != nullptr) {
                return mpFieldAreaList->getStageNoFromFieldAreaId(dispFieldId, dispStageNo);
            } else {
                return 0;
            }
        } else {
            const u32 areaId = sGame::getInstance()->getArea(0, static_cast<MtVector3*>(nullptr));
            const u32 landId = sGame::getInstance()->getLandId(areaId);
            const u32 dispFieldId = mpFieldAreaList->getDispFieldAreaId(landId, areaId, idx);
            if (mpFieldAreaList != nullptr) {
                return mpFieldAreaList->getStageNoFromFieldAreaId(dispFieldId, dispStageNo);
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

const rFieldAreaList::cFieldAreaInfo* sMarker::getFieldAreaInfo(u32 landId) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getFieldAreaInfoFromLandArea(landId, 0u, 0u);
    } else {
        return nullptr;
    }
}

MT_CTSTR sMarker::getFieldAreaName(u32 fieldAreaId) const {
    if (mpFieldAreaName != nullptr) {
        const rFieldAreaList::cFieldAreaInfo* pInfo = mpFieldAreaList->getFieldAreaInfo(fieldAreaId);
        if (pInfo != nullptr) {
            rGUIMessage* t0 = mpFieldAreaName;
            return t0->getMessage(pInfo->getGMDIndex());
        } else {
            return "";
        }
    } else {
        return "";
    }
}

void sMarker::updateMarkerInfoStageWarpCache() {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return;
    }
    
    s32 plGroupNo = cGUIFloorManager::DISABLE_GROUP;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(pPl->getPos(), plGroupNo);
    
    MtVector3 plPos = pPl->getPos();
    const u32 warpNum = mWarpAdjoinMarkerInfoList.length();
    for (u32 i = 0; i < warpNum; i++) {
        nMarker::cWarpMarkerInfo* pWarpInfo = mWarpAdjoinMarkerInfoList[i];
        pWarpInfo->clearPosList();
    
        if (pWarpInfo->getTargetPosList().length() == 0) {
            continue;
        }
    
        MtVector3 markerPos = *pWarpInfo->getTargetPosList()[0];
        if (!getConnectPos(plPos, markerPos, *pWarpInfo)) {
            if (plGroupNo != pWarpInfo->getTargetFloorGroupNo() && mpDungeonMarker != nullptr) {
                const u32 warpNum = mpDungeonMarker->getWarpPosNum(plGroupNo, pWarpInfo->getStageNo(), pWarpInfo->getTargetFloorGroupNo());
                for (u32 i = 0; i < warpNum; i++) {
                    pWarpInfo->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, pWarpInfo->getStageNo(), pWarpInfo->getTargetFloorGroupNo(), i));
                }
            }
        }
    }
    
    const u32 warpStageNum = mWarpAdjoinMarkerInfoStageList.length();
    for (u32 i = 0; i < warpStageNum; i++) {
        nMarker::cWarpMarkerInfoStage* pWarpInfoStage = mWarpAdjoinMarkerInfoStageList[i];
        pWarpInfoStage->clearPosList();
    
        const u32 targetInfoNum = pWarpInfoStage->getTargetInfoList().length();
        for (u32 j = 0; j < targetInfoNum; j++) {
            nMarker::cWarpMarkerInfoStage::cTargetInfo* pTargetInfo = pWarpInfoStage->getTargetInfoList()[j];
            MtVector3 markerPos = pTargetInfo->getTargetPos();
    
            s32 targetGroupNo = cGUIFloorManager::DISABLE_GROUP;
            static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(markerPos, targetGroupNo);
            if (plGroupNo == targetGroupNo) {
                pWarpInfoStage->addPosition(markerPos);
            } else {
                nMarker::cMarkerInfo cache;
                if (!getConnectPos(plPos, markerPos, cache)) {
                    if (mpDungeonMarker != nullptr) {
                        const u32 warpNum = mpDungeonMarker->getWarpPosNum(plGroupNo, getStageNo(), targetGroupNo);
                        for (u32 i = 0; i < warpNum; i++) {
                            pWarpInfoStage->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, getStageNo(), targetGroupNo, i));
                        }
                    }
                } else {
                    const u32 cachePosNum = cache.getPosList().length();
                    for (u32 j = 0; j < cachePosNum; j++) {
                        pWarpInfoStage->addPosition(*cache.getPosList()[j]);
                    }
                }
            }
        }
    }
}

nMarker::cWarpMarkerInfoStage* sMarker::cacheWarpAdjoinMarkerInfoStageList(const nQuest::cQuestMarker* pMarker) {
    if (pMarker->getMarkerInfo().getPosList().length() == 0) {
        return nullptr;
    }
    
    const nMarker::cMarkerInfo* pTargetMarkerInfo = getStageAdjoinMarkerInfo(pMarker->getStageNo());
    if (pTargetMarkerInfo == nullptr) {
        return nullptr;
    }
    
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return nullptr;
    }
    
    nMarker::cWarpMarkerInfoStage* pResult = new (16u) nMarker::cWarpMarkerInfoStage();
    pResult->setTargetStageNo(pMarker->getStageNo());
    mWarpAdjoinMarkerInfoStageList.add(pResult);
    
    s32 plGroupNo = cGUIFloorManager::DISABLE_GROUP;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(pPl->getPos(), plGroupNo);
    if (mpDungeonMarker != nullptr) {
        const u32 num = mpDungeonMarker->getWarpPosNum(plGroupNo, pMarker->getStageNo(), pMarker->getMapGroupNo());
        if (num > 0) {
            for (u32 i = 0; i < num; i++) {
                pResult->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, pMarker->getStageNo(), pMarker->getMapGroupNo(), i));
            }
            return pResult;
        }
    }
    
    const u32 posNum = pTargetMarkerInfo->getPosList().length();
    for (u32 i = 0; i < posNum; i++) {
        const MtVector3 markerPos = *pTargetMarkerInfo->getPosList()[i];
        s32 targetGroupNo = cGUIFloorManager::DISABLE_GROUP;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(markerPos, targetGroupNo);
        if (plGroupNo == targetGroupNo) {
            pResult->addTargetInfo(markerPos);
            pResult->addPosition(markerPos);
        } else {
            pResult->addTargetInfo(markerPos);
            nMarker::cMarkerInfo cache;
            if (!getConnectPos(pPl->getPos(), markerPos, cache)) {
                if (mpDungeonMarker != nullptr) {
                    const u32 warpNum = mpDungeonMarker->getWarpPosNum(plGroupNo, getStageNo(), targetGroupNo);
                    for (u32 i = 0; i < warpNum; i++) {
                        pResult->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, getStageNo(), targetGroupNo, i));
                    }
                }
            } else {
                const u32 cachePosNum = cache.getPosList().length();
                for (u32 j = 0; j < cachePosNum; j++) {
                    pResult->addPosition(*cache.getPosList()[j]);
                }
            }
        }
    }
    return pResult;
}

nMarker::cWarpMarkerInfo* sMarker::getWarpAdjoinMarkerinfo(const nQuest::cQuestMarker* pMarker) const {
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return nullptr;
    }
    MtVector3 plPos = pPl->mPos;
    MtVector3 markerPos = *pMarker->getMarkerInfo().getPosList()[0];
    s32 targetGroupNo = cGUIFloorManager::DISABLE_GROUP;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(markerPos, targetGroupNo);
    s32 plGroupNo = cGUIFloorManager::DISABLE_GROUP;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(plPos, plGroupNo);
    if (targetGroupNo == plGroupNo) {
        return nullptr;
    }
    const u32 num = mWarpAdjoinMarkerInfoList.length();
    for (u32 i = 0; i < num; i++) {
        nMarker::cWarpMarkerInfo* pWarpInfo = mWarpAdjoinMarkerInfoList[i];
        if (pWarpInfo->hasTargetPos(markerPos)) {
            return pWarpInfo;
        }
    }
    return nullptr;
}

nMarker::cWarpMarkerInfo* sMarker::cacheWarpAdjoinMarkerInfo(const nQuest::cQuestMarker* pMarker) {
    if (pMarker->getMarkerInfo().getPosList().length() == 0) {
        return nullptr;
    }
    uPlayer* pPl = sPlayerManager::getInstance()->getMyPlayer();
    if (pPl == nullptr) {
        return nullptr;
    }
    MtVector3 plPos = pPl->mPos;
    nMarker::cWarpMarkerInfo* pResult;
    MtVector3 markerPos = *pMarker->getMarkerInfo().getPosList()[0];
    s32 targetGroupNo = cGUIFloorManager::DISABLE_GROUP;
    static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(markerPos, targetGroupNo);
    const u32 num = mWarpAdjoinMarkerInfoList.length();
    for (u32 i = 0; i < num; i++) {
        nMarker::cWarpMarkerInfo* pWarpInfo = mWarpAdjoinMarkerInfoList[i];
        if (pWarpInfo->getTargetFloorGroupNo() == targetGroupNo) {
            pWarpInfo->addTargetPos(markerPos);
            if (pWarpInfo->getPosList().length() == 0) {
                return nullptr;
            }
            return pWarpInfo;
        }
    }
    pResult = new (16u) nMarker::cWarpMarkerInfo();
    pResult->addTargetPos(markerPos);
    pResult->setStageNo(pMarker->getStageNo());
    pResult->setTargetFloorGroupNo(targetGroupNo);
    mWarpAdjoinMarkerInfoList.add(pResult);
    if (!getConnectPos(pPl->mPos, markerPos, *pResult)) {
        s32 plGroupNo = cGUIFloorManager::DISABLE_GROUP;
        static_cast<sGUIExt*>(sGUI::getInstance())->mMap.getFloorIdFromPos(plPos, plGroupNo);
        if (plGroupNo == targetGroupNo || mpDungeonMarker == nullptr) {
            return nullptr;
        }
        const u32 warpNum = mpDungeonMarker->getWarpPosNum(plGroupNo, pResult->getStageNo(), targetGroupNo);
        for (u32 i = 0; i < warpNum; i++) {
            pResult->addPosition(mpDungeonMarker->getWarpPos(plGroupNo, pResult->getStageNo(), targetGroupNo, i));
        }
    }
    return pResult;
}

void sMarker::initStage() {
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2)) == nullptr) {
        return;
    }
    const bool isSameStage = (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo() == mStageNo);
    if (isSameStage) {
        return;
    }
    changeFieldAreaResource(getDispLandFieldAreaId());
    mMapFloorGroupNo = cGUIFloorManager::DISABLE_GROUP;
    mDungeonAdjoinMarkerInfoList.deleteAll(true);
    mStageAdjoinMarkerInfoList.deleteAll(true);
    mWarpAdjoinMarkerInfoStageList.deleteAll(true);
    mWarpAdjoinMarkerInfoList.deleteAll(true);
    mStageNo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo();
    if (mpStageAdjoinListRes != nullptr) {
        mpStageAdjoinListRes->release();
        mpStageAdjoinListRes = nullptr;
    }
    if (mpDungeonMarker != nullptr) {
        mpDungeonMarker->release();
        mpDungeonMarker = nullptr;
    }
    if (mTicket[DATA_TYPE_STAGE] != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket[DATA_TYPE_STAGE]);
        mTicket[DATA_TYPE_STAGE] = sArchiveManager::INVALID_TICKET;
    }
    MtString arcName;
    arcName.format("st%04d_marker", getStageNo());
    mTicket[DATA_TYPE_STAGE] = sArchiveManager::getInstance()->IssueTicket();
    sArchiveManager::getInstance()->addTagEx(mTicket[DATA_TYPE_STAGE], rArchiveListArray::convTagId(arcName));
    sArchiveManager::getInstance()->attestationTicket(mTicket[DATA_TYPE_STAGE]);
    mIsFinishLoad[DATA_TYPE_STAGE] = false;
    mLoadResourceList.add(new (16u) cLoadResource(DATA_TYPE_STAGE));
}

bool sMarker::changeFieldAreaResource(s32 fieldAreaId) {
    if (mpFieldAreaList == nullptr) {
        return false;
    }
    const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = mpFieldAreaList->getFieldAreaInfo(fieldAreaId);
    if (pFieldAreaInfo == nullptr) {
        return false;
    }
    if (mpFieldAreaAdjoinListRes != nullptr && mpFieldAreaAdjoinListRes->getFieldAreaId() == fieldAreaId) {
        return false;
    }
    mFieldAreaAdjoinMarkerInfoList.deleteAll(true);
    mFieldAreaId = fieldAreaId;
    if (mpFieldAreaAdjoinListRes != nullptr) {
        mpFieldAreaAdjoinListRes->release();
        mpFieldAreaAdjoinListRes = nullptr;
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpFieldAreaMarkerInfo[i] != nullptr) {
            mpFieldAreaMarkerInfo[i]->release();
            mpFieldAreaMarkerInfo[i] = nullptr;
        }
    }
    if (mTicket[DATA_TYPE_FIELD_AREA] != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket[DATA_TYPE_FIELD_AREA]);
        mTicket[DATA_TYPE_FIELD_AREA] = sArchiveManager::INVALID_TICKET;
    }
    MtString arcName;
    arcName.format("FieldArea%03d_marker", getLoadFieldAreaId());
    mTicket[DATA_TYPE_FIELD_AREA] = sArchiveManager::getInstance()->IssueTicket();
    sArchiveManager::getInstance()->addTagEx(mTicket[DATA_TYPE_FIELD_AREA], rArchiveListArray::convTagId(arcName));
    sArchiveManager::getInstance()->attestationTicket(mTicket[DATA_TYPE_FIELD_AREA]);
    mIsFinishLoad[DATA_TYPE_FIELD_AREA] = false;
    mLoadResourceList.add(new (16u) cLoadResource(DATA_TYPE_FIELD_AREA));
    return true;
}

void sMarker::initGame() {
    mpFieldAreaList = static_cast<rFieldAreaList*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_FIELD_AREA_LIST", 1u, false));
    mpFieldAreaName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_FIELD_AREA_NAME", 1u, false));
}

void sMarker::finalGame() {
    if (mDungeonAdjoinMarkerInfoList.mLength != 0) {
        u32 v0_0 = mDungeonAdjoinMarkerInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDungeonAdjoinMarkerInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDungeonAdjoinMarkerInfoList.mpArray[i0_3];
                v1_0 = mDungeonAdjoinMarkerInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDungeonAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDungeonAdjoinMarkerInfoList.mpArray));
    }
    mDungeonAdjoinMarkerInfoList.mpArray = nullptr;
    mDungeonAdjoinMarkerInfoList.mBufsiz = 0;
    mDungeonAdjoinMarkerInfoList.mLength = 0;
    if (mStageAdjoinMarkerInfoList.mLength != 0) {
        u32 v4_0 = mStageAdjoinMarkerInfoList.mLength;
        unsigned int i4_3 = 0;
        u32 v5_0;
        for (;;) {
            if (mStageAdjoinMarkerInfoList.mpArray[i4_3] == nullptr) {
                v5_0 = v4_0;
            } else {
                delete mStageAdjoinMarkerInfoList.mpArray[i4_3];
                v5_0 = mStageAdjoinMarkerInfoList.mLength;
            }
            if ((i4_3 + 1u) < v5_0) {
                v4_0 = v5_0;
                i4_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStageAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageAdjoinMarkerInfoList.mpArray));
    }
    mStageAdjoinMarkerInfoList.mpArray = nullptr;
    mStageAdjoinMarkerInfoList.mBufsiz = 0;
    mStageAdjoinMarkerInfoList.mLength = 0;
    if (mFieldAreaAdjoinMarkerInfoList.mLength != 0) {
        u32 v8_0 = mFieldAreaAdjoinMarkerInfoList.mLength;
        unsigned int i8_3 = 0;
        u32 v9_0;
        for (;;) {
            if (mFieldAreaAdjoinMarkerInfoList.mpArray[i8_3] == nullptr) {
                v9_0 = v8_0;
            } else {
                delete mFieldAreaAdjoinMarkerInfoList.mpArray[i8_3];
                v9_0 = mFieldAreaAdjoinMarkerInfoList.mLength;
            }
            if ((i8_3 + 1u) < v9_0) {
                v8_0 = v9_0;
                i8_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFieldAreaAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFieldAreaAdjoinMarkerInfoList.mpArray));
    }
    mFieldAreaAdjoinMarkerInfoList.mpArray = nullptr;
    mFieldAreaAdjoinMarkerInfoList.mBufsiz = 0;
    mFieldAreaAdjoinMarkerInfoList.mLength = 0;
    if (mWarpAdjoinMarkerInfoList.mLength != 0) {
        u32 v12_0 = mWarpAdjoinMarkerInfoList.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mWarpAdjoinMarkerInfoList.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mWarpAdjoinMarkerInfoList.mpArray[i12_3];
                v13_0 = mWarpAdjoinMarkerInfoList.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWarpAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mWarpAdjoinMarkerInfoList.mpArray));
    }
    mWarpAdjoinMarkerInfoList.mpArray = nullptr;
    mWarpAdjoinMarkerInfoList.mBufsiz = 0;
    mWarpAdjoinMarkerInfoList.mLength = 0;
    if (mLoadResourceList.mLength != 0) {
        u32 v16_0 = mLoadResourceList.mLength;
        unsigned int i16_3 = 0;
        u32 v17_0;
        for (;;) {
            if (mLoadResourceList.mpArray[i16_3] == nullptr) {
                v17_0 = v16_0;
            } else {
                delete mLoadResourceList.mpArray[i16_3];
                v17_0 = mLoadResourceList.mLength;
            }
            if ((i16_3 + 1u) < v17_0) {
                v16_0 = v17_0;
                i16_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLoadResourceList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLoadResourceList.mpArray));
    }
    mLoadResourceList.mpArray = nullptr;
    mLoadResourceList.mBufsiz = 0;
    mLoadResourceList.mLength = 0;
    if (mpStageAdjoinListRes != nullptr) {
        mpStageAdjoinListRes->release();
        mpStageAdjoinListRes = nullptr;
    }
    if (mpFieldAreaAdjoinListRes != nullptr) {
        mpFieldAreaAdjoinListRes->release();
        mpFieldAreaAdjoinListRes = nullptr;
    }
    if (mpFieldAreaList != nullptr) {
        mpFieldAreaList->release();
        mpFieldAreaList = nullptr;
    }
    if (mpFieldAreaName != nullptr) {
        mpFieldAreaName->release();
        mpFieldAreaName = nullptr;
    }
    mStageNo = -1;
    mFieldAreaId = -1;
    if (mpStageMarkerInfo[0] != nullptr) {
        mpStageMarkerInfo[0]->cResource::release();
        mpStageMarkerInfo[0] = nullptr;
    }
    if (mpStageMarkerInfo[1] != nullptr) {
        mpStageMarkerInfo[1]->cResource::release();
        mpStageMarkerInfo[1] = nullptr;
    }
    if (mpStageMarkerInfo[2] != nullptr) {
        mpStageMarkerInfo[2]->cResource::release();
        mpStageMarkerInfo[2] = nullptr;
    }
    if (mpStageMarkerInfo[3] != nullptr) {
        mpStageMarkerInfo[3]->cResource::release();
        mpStageMarkerInfo[3] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[0] != nullptr) {
        mpFieldAreaMarkerInfo[0]->cResource::release();
        mpFieldAreaMarkerInfo[0] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[1] != nullptr) {
        mpFieldAreaMarkerInfo[1]->cResource::release();
        mpFieldAreaMarkerInfo[1] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[2] != nullptr) {
        mpFieldAreaMarkerInfo[2]->cResource::release();
        mpFieldAreaMarkerInfo[2] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[3] != nullptr) {
        mpFieldAreaMarkerInfo[3]->cResource::release();
        mpFieldAreaMarkerInfo[3] = nullptr;
    }
    cArcLoaderBase* v32_3 = sArchiveManager::INVALID_TICKET;
    if (v32_3 != mTicket[0]) {
        sArchiveManager::getInstance()->returnTicket(mTicket[0]);
        mTicket[0] = v32_3;
    }
    mIsFinishLoad[0] = false;
    if (v32_3 != mTicket[1]) {
        sArchiveManager::getInstance()->returnTicket(mTicket[1]);
        mTicket[1] = v32_3;
    }
    mIsFinishLoad[1] = false;
}

bool sMarker::hasChangedFieldAreaResource() const {
    return mIsFinishLoad[1];
}

bool sMarker::isLoadFieldAreaResource(s32 stageNo) const {
    const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = mpFieldAreaList->getFieldAreaInfoFromStageNo(stageNo);
    if (pFieldAreaInfo != nullptr) {
        return mFieldAreaId == static_cast<int>(pFieldAreaInfo->mFieldAreaId);
    } else {
        return false;
    }
}

const rQuestMarkerInfo* sMarker::getStageMarkerInfo(rQuestMarkerInfo::RES_TYPE resType) const {
    if (resType <= 3) {
        return mpStageMarkerInfo[resType];
    } else {
        return nullptr;
    }
}

const rFieldAreaMarkerInfo* sMarker::getFieldAreaMarkerInfo(rQuestMarkerInfo::RES_TYPE resType) const {
    if (resType <= 3) {
        return mpFieldAreaMarkerInfo[resType];
    } else {
        return nullptr;
    }
}

void sMarker::loadResourceStage() {
    MtString arcName;
    arcName.format("st%04d_marker", getStageNo());
    mpStageAdjoinListRes = static_cast<rStageAdjoinList*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), "RES_ID_ADJ", 128u, false));
    mIsFinishLoad[0] = true;
    static const char* const sResIds[4] = {
        "RES_ID_NPC",
        "RES_ID_SCE",
        "RES_ID_ECT",
        "RES_ID_OM",
    };
    for (u32 i = 0; i < 4; ++i) {
        if (mpStageMarkerInfo[i] != nullptr) {
            mpStageMarkerInfo[i]->release();
            mpStageMarkerInfo[i] = nullptr;
        }
        mpStageMarkerInfo[i] = static_cast<rQuestMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), sResIds[i], 128u, false));
    }
    mpDungeonMarker = static_cast<rDungeonMarker*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), "RES_ID_DUNGEON", 128u, false));
    sQuestManagerExt::getInstance()->getQuestMarkerMgr()->callbackChangeStage(getStageNo());
}

void sMarker::loadResourceFieldArea() {
    MtString arcName;
    arcName.format("FieldArea%03d_marker", getLoadFieldAreaId());
    mpFieldAreaAdjoinListRes = static_cast<rFieldAreaAdjoinList*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), "RES_ID_ADJ", 0x80, false));
    for (u32 i = 0; i < 4; i++) {
        if (mpFieldAreaMarkerInfo[i] != nullptr) {
            mpFieldAreaMarkerInfo[i]->release();
            mpFieldAreaMarkerInfo[i] = nullptr;
        }
        mpFieldAreaMarkerInfo[i] = static_cast<rFieldAreaMarkerInfo*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), rFieldAreaMarkerInfo::getFileResId(i), 0x80, false));
    }
    mIsFinishLoad[DATA_TYPE_FIELD_AREA] = true;
    const rFieldAreaList::cFieldAreaInfo* pInfo = mpFieldAreaList->getFieldAreaInfo(getLoadFieldAreaId());
    sQuestManagerExt::getInstance()->getQuestMarkerMgr()->callbackChangeFieldArea(pInfo);
}

bool sMarker::changeFieldAreaResourceFromStageNo(s32 stageNo) {
    if (mpFieldAreaList == nullptr) {
        return false;
    }
    const rFieldAreaList::cFieldAreaInfo* pFieldAreaInfo = mpFieldAreaList->getFieldAreaInfoFromStageNo(stageNo);
    if (pFieldAreaInfo == nullptr) {
        return false;
    }
    if (mpFieldAreaAdjoinListRes != nullptr && mpFieldAreaAdjoinListRes->getFieldAreaId() == pFieldAreaInfo->mFieldAreaId) {
        return false;
    }
    mFieldAreaAdjoinMarkerInfoList.deleteAll(true);
    mFieldAreaId = pFieldAreaInfo->mFieldAreaId;
    if (mpFieldAreaAdjoinListRes != nullptr) {
        mpFieldAreaAdjoinListRes->release();
        mpFieldAreaAdjoinListRes = nullptr;
    }
    for (u32 i = 0; i < 4; i++) {
        if (mpFieldAreaMarkerInfo[i] != nullptr) {
            mpFieldAreaMarkerInfo[i]->release();
            mpFieldAreaMarkerInfo[i] = nullptr;
        }
    }
    if (mTicket[DATA_TYPE_FIELD_AREA] != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mTicket[DATA_TYPE_FIELD_AREA]);
        mTicket[DATA_TYPE_FIELD_AREA] = sArchiveManager::INVALID_TICKET;
    }
    MtString arcName;
    arcName.format("FieldArea%03d_marker", getLoadFieldAreaId());
    mTicket[DATA_TYPE_FIELD_AREA] = sArchiveManager::getInstance()->IssueTicket();
    sArchiveManager::getInstance()->addTagEx(mTicket[DATA_TYPE_FIELD_AREA], rArchiveListArray::convTagId(arcName));
    sArchiveManager::getInstance()->attestationTicket(mTicket[DATA_TYPE_FIELD_AREA]);
    mIsFinishLoad[DATA_TYPE_FIELD_AREA] = false;
    mLoadResourceList.add(new (16u) cLoadResource(DATA_TYPE_FIELD_AREA));
    return true;
}

sMarker::sMarker() {
    mpFieldAreaAdjoinListRes = nullptr;
    mpStageAdjoinListRes = nullptr;
    mpFieldAreaList = nullptr;
    mpDungeonMarker = nullptr;
    mpFieldAreaName = nullptr;
    mStageNo = -1;
    mFieldAreaId = -1;
    mMapFloorGroupNo = cGUIFloorManager::DISABLE_GROUP;
    sMarker::mpInstance = this;
    for (u32 i = 0; i < 4; ++i) {
        mpFieldAreaMarkerInfo[i] = nullptr;
    }
    for (u32 i = 0; i < 4; ++i) {
        mpStageMarkerInfo[i] = nullptr;
    }
    mTicket[0] = sArchiveManager::INVALID_TICKET;
    mTicket[1] = sArchiveManager::INVALID_TICKET;
    mIsFinishLoad[0] = false;
    mIsFinishLoad[1] = false;
}

sMarker::~sMarker() {
    if (mDungeonAdjoinMarkerInfoList.mLength != 0) {
        u32 v0_0 = mDungeonAdjoinMarkerInfoList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDungeonAdjoinMarkerInfoList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDungeonAdjoinMarkerInfoList.mpArray[i0_3];
                v1_0 = mDungeonAdjoinMarkerInfoList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDungeonAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDungeonAdjoinMarkerInfoList.mpArray));
    }
    mDungeonAdjoinMarkerInfoList.mpArray = nullptr;
    mDungeonAdjoinMarkerInfoList.mBufsiz = 0;
    mDungeonAdjoinMarkerInfoList.mLength = 0;
    if (mStageAdjoinMarkerInfoList.mLength != 0) {
        u32 v4_0 = mStageAdjoinMarkerInfoList.mLength;
        unsigned int i4_3 = 0;
        u32 v5_0;
        for (;;) {
            if (mStageAdjoinMarkerInfoList.mpArray[i4_3] == nullptr) {
                v5_0 = v4_0;
            } else {
                delete mStageAdjoinMarkerInfoList.mpArray[i4_3];
                v5_0 = mStageAdjoinMarkerInfoList.mLength;
            }
            if ((i4_3 + 1u) < v5_0) {
                v4_0 = v5_0;
                i4_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mStageAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mStageAdjoinMarkerInfoList.mpArray));
    }
    mStageAdjoinMarkerInfoList.mpArray = nullptr;
    mStageAdjoinMarkerInfoList.mBufsiz = 0;
    mStageAdjoinMarkerInfoList.mLength = 0;
    if (mFieldAreaAdjoinMarkerInfoList.mLength != 0) {
        u32 v8_0 = mFieldAreaAdjoinMarkerInfoList.mLength;
        unsigned int i8_3 = 0;
        u32 v9_0;
        for (;;) {
            if (mFieldAreaAdjoinMarkerInfoList.mpArray[i8_3] == nullptr) {
                v9_0 = v8_0;
            } else {
                delete mFieldAreaAdjoinMarkerInfoList.mpArray[i8_3];
                v9_0 = mFieldAreaAdjoinMarkerInfoList.mLength;
            }
            if ((i8_3 + 1u) < v9_0) {
                v8_0 = v9_0;
                i8_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mFieldAreaAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mFieldAreaAdjoinMarkerInfoList.mpArray));
    }
    mFieldAreaAdjoinMarkerInfoList.mpArray = nullptr;
    mFieldAreaAdjoinMarkerInfoList.mBufsiz = 0;
    mFieldAreaAdjoinMarkerInfoList.mLength = 0;
    if (mWarpAdjoinMarkerInfoList.mLength != 0) {
        u32 v12_0 = mWarpAdjoinMarkerInfoList.mLength;
        unsigned int i12_3 = 0;
        u32 v13_0;
        for (;;) {
            if (mWarpAdjoinMarkerInfoList.mpArray[i12_3] == nullptr) {
                v13_0 = v12_0;
            } else {
                delete mWarpAdjoinMarkerInfoList.mpArray[i12_3];
                v13_0 = mWarpAdjoinMarkerInfoList.mLength;
            }
            if ((i12_3 + 1u) < v13_0) {
                v12_0 = v13_0;
                i12_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWarpAdjoinMarkerInfoList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mWarpAdjoinMarkerInfoList.mpArray));
    }
    mWarpAdjoinMarkerInfoList.mpArray = nullptr;
    mWarpAdjoinMarkerInfoList.mBufsiz = 0;
    mWarpAdjoinMarkerInfoList.mLength = 0;
    if (mWarpAdjoinMarkerInfoStageList.mLength != 0) {
        u32 v16_0 = mWarpAdjoinMarkerInfoStageList.mLength;
        unsigned int i16_3 = 0;
        u32 v17_0;
        for (;;) {
            if (mWarpAdjoinMarkerInfoStageList.mpArray[i16_3] == nullptr) {
                v17_0 = v16_0;
            } else {
                delete mWarpAdjoinMarkerInfoStageList.mpArray[i16_3];
                v17_0 = mWarpAdjoinMarkerInfoStageList.mLength;
            }
            if ((i16_3 + 1u) < v17_0) {
                v16_0 = v17_0;
                i16_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mWarpAdjoinMarkerInfoStageList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mWarpAdjoinMarkerInfoStageList.mpArray));
    }
    mWarpAdjoinMarkerInfoStageList.mpArray = nullptr;
    mWarpAdjoinMarkerInfoStageList.mBufsiz = 0;
    mWarpAdjoinMarkerInfoStageList.mLength = 0;
    if (mLoadResourceList.mLength != 0) {
        u32 v20_0 = mLoadResourceList.mLength;
        unsigned int i20_3 = 0;
        u32 v21_0;
        for (;;) {
            if (mLoadResourceList.mpArray[i20_3] == nullptr) {
                v21_0 = v20_0;
            } else {
                delete mLoadResourceList.mpArray[i20_3];
                v21_0 = mLoadResourceList.mLength;
            }
            if ((i20_3 + 1u) < v21_0) {
                v20_0 = v21_0;
                i20_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mLoadResourceList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLoadResourceList.mpArray));
    }
    mLoadResourceList.mpArray = nullptr;
    mLoadResourceList.mBufsiz = 0;
    mLoadResourceList.mLength = 0;
    if (mpStageAdjoinListRes != nullptr) {
        mpStageAdjoinListRes->release();
        mpStageAdjoinListRes = nullptr;
    }
    if (mpFieldAreaAdjoinListRes != nullptr) {
        mpFieldAreaAdjoinListRes->release();
        mpFieldAreaAdjoinListRes = nullptr;
    }
    if (mpFieldAreaList != nullptr) {
        mpFieldAreaList->release();
        mpFieldAreaList = nullptr;
    }
    if (mpFieldAreaName != nullptr) {
        mpFieldAreaName->release();
        mpFieldAreaName = nullptr;
    }
    if (mpDungeonMarker != nullptr) {
        mpDungeonMarker->release();
        mpDungeonMarker = nullptr;
    }
    if (mpStageMarkerInfo[0] != nullptr) {
        mpStageMarkerInfo[0]->cResource::release();
        mpStageMarkerInfo[0] = nullptr;
    }
    if (mpStageMarkerInfo[1] != nullptr) {
        mpStageMarkerInfo[1]->cResource::release();
        mpStageMarkerInfo[1] = nullptr;
    }
    if (mpStageMarkerInfo[2] != nullptr) {
        mpStageMarkerInfo[2]->cResource::release();
        mpStageMarkerInfo[2] = nullptr;
    }
    if (mpStageMarkerInfo[3] != nullptr) {
        mpStageMarkerInfo[3]->cResource::release();
        mpStageMarkerInfo[3] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[0] != nullptr) {
        mpFieldAreaMarkerInfo[0]->cResource::release();
        mpFieldAreaMarkerInfo[0] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[1] != nullptr) {
        mpFieldAreaMarkerInfo[1]->cResource::release();
        mpFieldAreaMarkerInfo[1] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[2] != nullptr) {
        mpFieldAreaMarkerInfo[2]->cResource::release();
        mpFieldAreaMarkerInfo[2] = nullptr;
    }
    if (mpFieldAreaMarkerInfo[3] != nullptr) {
        mpFieldAreaMarkerInfo[3]->cResource::release();
        mpFieldAreaMarkerInfo[3] = nullptr;
    }
    cArcLoaderBase* v37_8 = sArchiveManager::INVALID_TICKET;
    if (v37_8 != mTicket[0]) {
        sArchiveManager::getInstance()->returnTicket(mTicket[0]);
        mTicket[0] = v37_8;
    }
    mIsFinishLoad[0] = false;
    if (v37_8 != mTicket[1]) {
        sArchiveManager::getInstance()->returnTicket(mTicket[1]);
        mTicket[1] = v37_8;
    }
    mIsFinishLoad[1] = false;
    sMarker::mpInstance = nullptr;
}

void sMarker::createProperty(MtPropertyList& s) {
}

MtUI* sMarker::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

void sMarker::move() {
    u32 num = mLoadResourceList.length();
    for (u32 i = 0; i < num;) {
        cLoadResource* pLoadRes = mLoadResourceList[i];
        if (pLoadRes == nullptr) {
            i++;
            continue;
        }
        const bool isFinishLoadArc = isFinishedLoadingArchive(pLoadRes->getDataType());
        const bool isFinishLoadRes = isFinishedLoadingResource(pLoadRes->getDataType());
        if (!isFinishLoadArc || isFinishLoadRes) {
            i++;
            continue;
        }
        switch (pLoadRes->getDataType()) {
        case DATA_TYPE_STAGE:
            loadResourceStage();
            break;
        case DATA_TYPE_FIELD_AREA:
            loadResourceFieldArea();
            break;
        default:
            break;
        }
        mLoadResourceList.erase(pLoadRes);
        delete pLoadRes;
        num--;
    }
}

MtObject* sMarker::cLoadResource::MyDTI::newInstance() const {
    return new (16u) sMarker::cLoadResource;
}

const MtDTI& sMarker::getDTI() const {
    return sMarker::DTI;
}

const MtDTI& sMarker::cLoadResource::getDTI() const {
    return sMarker::cLoadResource::DTI;
}

template MtTypedArray<sMarker::cLoadResource>::~MtTypedArray();

template MtTypedArray<nMarker::cWarpMarkerInfoStage>::~MtTypedArray();

template MtTypedArray<nMarker::cWarpMarkerInfo>::~MtTypedArray();

template MtTypedArray<nMarker::cMarkerInfo>::~MtTypedArray();

