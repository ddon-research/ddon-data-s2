// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "nMarker.h"
#include "nQuest.h"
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

const MtDTI& sMarker::getDTI() const {
    return sMarker::DTI;
}

void* sMarker::operator new(size_t sz, u32 align) {
    return sMarker::getAllocator()->memAlloc(sz, align, sMarker::DTI.getID());
}

__attribute__((weak)) const nMarker::cMarkerInfo* sMarker::getMarkerInfoStage(const nQuest::cQuestMarker* pMarker) {
    DDON_STUB("sMarker::getMarkerInfoStage")
    return nullptr;
}

const nMarker::cMarkerInfo* sMarker::getMarkerInfoFieldArea(const nQuest::cQuestMarker* pMarker) {
    // Approximate from the ELF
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

__attribute__((weak)) void sMarker::getStageWarpAdjoinMarkerInfo(const MtVector3& targetPos, nMarker::cMarkerInfo& markerInfo) {
    DDON_STUB("sMarker::getStageWarpAdjoinMarkerInfo")
    /* stub */
}

__attribute__((weak)) const nMarker::cMarkerInfo* sMarker::getStageAdjoinMarkerInfo(s32 stageNo) {
    DDON_STUB("sMarker::getStageAdjoinMarkerInfo")
    return nullptr;
}

__attribute__((weak)) const nMarker::cMarkerInfo* sMarker::getFieldAreaAdjoinMarkerInfo(s32 stageNo) {
    DDON_STUB("sMarker::getFieldAreaAdjoinMarkerInfo")
    return nullptr;
}

__attribute__((weak)) const nMarker::cMarkerInfo* sMarker::getFieldAreaAdjoinMarkerInfoFromCache(s32 stageNo) {
    DDON_STUB("sMarker::getFieldAreaAdjoinMarkerInfoFromCache")
    return nullptr;
}

s32 sMarker::getStageNo() const {
    return mStageNo;
}

s32 sMarker::getLoadFieldAreaId() const {
    return mFieldAreaId;
}

u32 sMarker::getDispFieldAreaNumFromStageNo(u32 stageNo) const {
    // Approximate from the ELF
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

u32 sMarker::getFieldAreaIdFromStageList(s32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getFieldAreaIdFromStageList(stageNo);
    } else {
        return 0;
    }
}

s32 sMarker::getStageNoFromFieldAreaId(u32 idx, u32 stageNo) const {
    if (mpFieldAreaList != nullptr) {
        return mpFieldAreaList->getStageNoFromFieldAreaId(idx, stageNo);
    } else {
        return 0;
    }
}

s32 sMarker::getStageNoFromDispFieldAreaIdx(u32 dispStageNo, u32 idx) const {
    // Approximate from the ELF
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

__attribute__((weak)) const nMarker::cMarkerInfo* sMarker::getMarkerInfoStageWarp(const nQuest::cQuestMarker* pMarker) {
    DDON_STUB("sMarker::getMarkerInfoStageWarp")
    return nullptr;
}

__attribute__((weak)) void sMarker::updateMarkerInfoStageWarpCache() {
    DDON_STUB("sMarker::updateMarkerInfoStageWarpCache")
    /* stub */
}

__attribute__((weak)) nMarker::cWarpMarkerInfo* sMarker::getWarpAdjoinMarkerinfo(const nQuest::cQuestMarker* pMarker) const {
    DDON_STUB("sMarker::getWarpAdjoinMarkerinfo")
    return nullptr;
}

__attribute__((weak)) nMarker::cWarpMarkerInfo* sMarker::cacheWarpAdjoinMarkerInfo(const nQuest::cQuestMarker* pMarker) {
    DDON_STUB("sMarker::cacheWarpAdjoinMarkerInfo")
    return nullptr;
}

__attribute__((weak)) nMarker::cWarpMarkerInfoStage* sMarker::cacheWarpAdjoinMarkerInfoStageList(const nQuest::cQuestMarker* pMarker) {
    DDON_STUB("sMarker::cacheWarpAdjoinMarkerInfoStageList")
    return nullptr;
}

__attribute__((weak)) void sMarker::initStage() {
    DDON_STUB("sMarker::initStage")
    /* stub */
}

void sMarker::initGame() {
    mpFieldAreaList = static_cast<rFieldAreaList*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_FIELD_AREA_LIST", 1u, false));
    mpFieldAreaName = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes("game_common", "RES_ID_FIELD_AREA_NAME", 1u, false));
}

void sMarker::finalGame() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

__attribute__((weak)) void sMarker::loadResourceStage() {
    DDON_STUB("sMarker::loadResourceStage")
    /* stub */
}

__attribute__((weak)) void sMarker::loadResourceFieldArea() {
    DDON_STUB("sMarker::loadResourceFieldArea")
    /* stub */
}

__attribute__((weak)) bool sMarker::changeFieldAreaResource(s32 fieldAreaId) {
    DDON_STUB("sMarker::changeFieldAreaResource")
    return {};
}

__attribute__((weak)) bool sMarker::changeFieldAreaResourceFromStageNo(s32 stageNo) {
    DDON_STUB("sMarker::changeFieldAreaResourceFromStageNo")
    return {};
}

sMarker::sMarker() {
    DDON_STUB("sMarker::sMarker")
    /* stub */
}

__attribute__((noinline)) sMarker::~sMarker() {
    // Approximate from the ELF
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

__attribute__((weak)) void sMarker::createProperty(MtPropertyList& s) {
}

MtUI* sMarker::createUI(MtProperty& prop) {
    return this->cSystem::createUI(prop);
}

__attribute__((weak)) void sMarker::move() {
    DDON_STUB("sMarker::move")
    /* stub */
}

inline sMarker::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMarker::MyDTI sMarker::DTI("sMarker", &::cSystem::DTI, 352ul, 0u, 0u);

sMarker* sMarker::mpInstance;

__attribute__((weak)) MtObject* sMarker::MyDTI::newInstance() const {
    DDON_STUB("sMarker::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& sMarker::cLoadResource::getDTI() const {
    return sMarker::cLoadResource::DTI;
}

inline sMarker::cLoadResource::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sMarker::cLoadResource::MyDTI sMarker::cLoadResource::DTI("sMarker::cLoadResource", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* sMarker::cLoadResource::MyDTI::newInstance() const {
    return new (16u) sMarker::cLoadResource;
}

template MtTypedArray<nMarker::cMarkerInfo>::~MtTypedArray();

template MtTypedArray<nMarker::cWarpMarkerInfo>::~MtTypedArray();

template MtTypedArray<nMarker::cWarpMarkerInfoStage>::~MtTypedArray();

template MtTypedArray<sMarker::cLoadResource>::~MtTypedArray();

