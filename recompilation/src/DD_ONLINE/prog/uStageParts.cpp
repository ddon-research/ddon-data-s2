// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uStageParts.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFilePath.h"
#include "../../MT/MtGeomAABB.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cContextInterface.h"
#include "../../XFramework/cDraw.h"
#include "cPartsGroupList.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "cSplitBase.h"
#include "cStageCtrl.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../generated/shared/nZoneUnitCtrl.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rCollision.h"
#include "rEffectProvider.h"
#include "../../XFramework/rNavigationMesh.h"
#include "rOccluderExt.h"
#include "../../XFramework/rScheduler.h"
#include "rSoundAreaInfo.h"
#include "rStageCustom.h"
#include "rStageCustomParts.h"
#include "rStageCustomPartsEx.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "../../XFramework/sOccluder.h"
#include "sOccluderExt.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sZoneStatus.h"
#include "sZoneUnitCtrl.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGrass.h"
#include "../../XFramework/uGrassReceiver.h"
#include "uLightExt.h"
#include "uPlayer.h"
#include "../../XFramework/uScheduler.h"
#include "uScrModel.h"
#include "../../XFramework/uScrollCollisionGeometry.h"
#include "uSkyWaterModel.h"
#include "uSoundGenerator.h"
#include "uSoundOcclusion.h"
#include "uSoundTrigger.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uStagePartsCtrl::getDTI() const {
    return uStagePartsCtrl::DTI;
}

void* uStagePartsCtrl::operator new(size_t sz, u32 align) {
    return uStagePartsCtrl::getAllocator()->memAlloc(sz, align, uStagePartsCtrl::DTI.getID());
}

uStagePartsCtrl::uStagePartsCtrl() : mNowX(-1), mNowZ(-1), mCurrentPartZStart(0), mCurrentPartZEnd(0), mOldX(-1), mOldZ(-1), mStartX(-1), mStartZ(-1), mOffsetY(0.0f), mOffset(MtVector3::Zero), mIsSetup(false), mIsReqJump(false) {
    mpFltrSchdl = nullptr;
    mpFltrRsrc = nullptr;
    mSplitLotAry.clear(true);
    mSplitLotAry.setAutoDelete(true);
    mSplitArcAry.clear(true);
    mSplitArcAry.setAutoDelete(true);
    mIsLightFogZone = false;
    mpColorFog = nullptr;
    mpHemiSphereLight = nullptr;
    mpInfinityLight = nullptr;
    mpOccluder = nullptr;
    mpStageResource = nullptr;
}

uStagePartsCtrl::~uStagePartsCtrl() {
    mPartsGroupSm.deleteAll(true);
    mPartsGroupOm.deleteAll(true);
    if (mpOccluder != nullptr) {
        mpOccluder->release();
        mpOccluder = nullptr;
    }
}

void uStagePartsCtrl::setup() {
    this->cUnit::setup();
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
    uStageCustomCtrlSetup();
}

void uStagePartsCtrl::move() {
    updateXZ();
    if (mOldX == mNowX) {
        s32 t0 = mOldZ;
        s32 t1 = mNowZ;
        uStageCustomCtrlUpdateArc(false, t0 != t1);
        uStageCustomCtrlUpdateStageMdl(true, t0 != t1);
        uStageCustomCtrlUpdateLot(true, false);
        uStageCustomCtrlUpdateLightFog(false, true);
        uStageCustomCtrlUpdateOccluder(false, true);
    } else {
        uStageCustomCtrlUpdateArc(false, true);
        uStageCustomCtrlUpdateStageMdl(true, true);
        uStageCustomCtrlUpdateLot(true, false);
        uStageCustomCtrlUpdateLightFog(false, true);
        uStageCustomCtrlUpdateOccluder(false, true);
    }
    mIsSetup = true;
}

void uStagePartsCtrl::draw(cDraw* pDraw) {
}

void uStagePartsCtrl::kill() {
    cUnit::kill();
    u32 idx = 0;
    while (idx < mPartsDataAry.length()) {
        uStagePartsMdl* pMdl = mPartsDataAry[idx];
        if (pMdl != nullptr) {
            pMdl->kill();
            mPartsDataAry.erase(idx);
        } else {
            idx++;
        }
    }
    mPartsDataAry.deleteAll(true);
    if (mpFltrRsrc != nullptr) {
        mpFltrRsrc->release();
        mpFltrRsrc = nullptr;
    }
    if (mpFltrSchdl != nullptr) {
        mpFltrSchdl->kill();
        mpFltrSchdl = nullptr;
    }
    idx = 0;
    while (idx < mSplitLotAry.length()) {
        cSplitLot* pSplitLot = mSplitLotAry[idx];
        if (pSplitLot != nullptr) {
            mCS.lock();
            mSplitLotAry.erase(idx);
            mCS.unlock();
        } else {
            idx++;
        }
    }
    idx = 0;
    while (idx < mSplitArcAry.length()) {
        cSplitArc* pSplitMdl = mSplitArcAry[idx];
        if (pSplitMdl != nullptr) {
            mSplitArcAry.erase(idx);
        } else {
            idx++;
        }
    }
    if (mpStageResource != nullptr) {
        mpStageResource->release();
        mpStageResource = nullptr;
    }
    uStageCustomCtrlKill();
}

void uStagePartsCtrl::updatePtr() {
    nDDOUtility::updateUnitPtr(&mpFltrSchdl);
    for (u32 i = 0; i < mPartsDataAry.length(); i++) {
        if (mPartsDataAry[i] != nullptr) {
            nDDOUtility::updateUnitPtr(&mPartsDataAry[i]);
        }
    }
    u32 idx = 0;
    while (idx < mSplitLotAry.length()) {
        cSplitLot* pSplitLot = mSplitLotAry[idx];
        if (pSplitLot != nullptr) {
            pSplitLot->updatePtr();
        }
        idx++;
    }
}

void uStagePartsCtrl::setResource(s32 stageNo) {
    if (mpStageResource != nullptr) {
        mpStageResource->release();
        mpStageResource = nullptr;
    }
    MT_CHAR path[1024];
    snprintf(path, 1024ul, "scr\\st%04d\\etc\\st%04d", stageNo, stageNo);
    mpStageResource = static_cast<rStageCustom*>(sArchiveManager::getInstance()->createRes(rStageCustom::DTI, path, 1u, false));
}

void uStagePartsCtrl::setBlockArcLoad(s32 stageNo, const MtVector3& plPos) {
    uStageCustomCtrlSetBlockArcLoad(stageNo, plPos);
}

bool uStagePartsCtrl::isBlockArcLoadOk() {
    for (u32 i = 0; i < mSplitArcAry.length(); i++) {
        cSplitArc* pSplitArc = mSplitArcAry[i];
        if (pSplitArc != nullptr && pSplitArc->mArcTicket != sArchiveManager::INVALID_TICKET && !sArchiveManager::getInstance()->isTicketLoadFinish(pSplitArc->mArcTicket)) {
            return false;
        }
    }
    return true;
}

__attribute__((weak)) void uStagePartsCtrl::addAndLoadSplitArc(const s32 stageNo, const s32 splitX, const s32 splitZ) {
    DDON_STUB("uStagePartsCtrl::addAndLoadSplitArc")
    /* stub */
}

bool uStagePartsCtrl::isSetup() {
    if (!mIsSetup) {
        return false;
    }
    if (mPartsDataAry.mLength == 0) {
        return false;
    }
    u32 idx = 0;
    do {
        if (mPartsDataAry.getBuffer()[static_cast<int>(idx)] != nullptr) {
            if (!static_cast<uStagePartsMdl*>(mPartsDataAry.getBuffer()[static_cast<int>(idx)])->isSetResource()) {
                return false;
            }
        }
        idx += 1u;
    } while (idx < mPartsDataAry.mLength);
    return true;
}

s32 uStagePartsCtrl::getAreaNo(u32 idx) const {
    if (mpStageResource != nullptr) {
        if (idx < mpStageResource->getAreaNum()) {
            return mpStageResource->getAreaNo(static_cast<s32>(idx));
        }
    }
    return -1;
}

bool uStagePartsCtrl::isSbc(const s32 x, const s32 z) const {
    if (z > -1) {
        if (mpStageResource != nullptr) {
            if (static_cast<unsigned int>(z) < mpStageResource->getAreaNum()) {
                if (mpStageResource->getAreaNo(z) > -1) {
                    u32 v0_1 = mPartsDataAry.mLength;
                    if (v0_1 != 0) {
                        MtObject* * v0_2 = mPartsDataAry.mpArray;
                        for (u32 i = 0;;) {
                            uStagePartsMdl* pMdl = static_cast<uStagePartsMdl*>(v0_2[i]);
                            if (pMdl != nullptr) {
                                if (pMdl->mAreaIdx == z) {
                                    if (pMdl->mIsSetResource) {
                                        return true;
                                    }
                                }
                            }
                            if ((i + 1u) < v0_1) {
                                i = i + 1u;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

u32 uStagePartsCtrl::getAreaSize(u32 areaNo) const {
    if (mpStageResource != nullptr) {
        rStageCustomParts::Info* pinfo = mpStageResource->getAreaInfo(static_cast<s32>(areaNo));
        if (pinfo != nullptr) {
            return pinfo->mSize;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

__attribute__((weak)) bool uStagePartsCtrl::calcPartsArea(const MtVector3& pos, s32& outX, s32& outZ) const {
    DDON_STUB("uStagePartsCtrl::calcPartsArea")
    return {};
}

bool uStagePartsCtrl::getPartsEdgePos(u32 partsIdx, MtVector3& start_pos, MtVector3& end_pos) const {
    if (mpStageResource == nullptr || mpStageResource->getParts() == nullptr) {
        return false;
    }
    rStageCustomParts* pParts = mpStageResource->getParts();
    if (mpStageResource->getAreaNum() <= partsIdx) {
        return false;
    }
    u32 depth = 0;
    for (u32 i = 0; i < partsIdx; i++) {
        rStageCustom::Area* area = mpStageResource->getArea(i);
        if (area != nullptr) {
            rStageCustomParts::Info* info = getInfo(area->mAreaNo);
            if (info != nullptr) {
                depth += info->mSize;
            }
        }
    }
    start_pos.x = 0.0f;
    start_pos.y = partsIdx * pParts->mParam.mOffsetY;
    start_pos.z = depth * pParts->mParam.mDelta;
    end_pos = start_pos;
    end_pos.y += pParts->mParam.mOffsetY;
    rStageCustom::Area* now = mpStageResource->getArea(partsIdx);
    if (now != nullptr) {
        rStageCustomParts::Info* info = getInfo(now->mAreaNo);
        if (info != nullptr) {
            end_pos.z += info->mSize * pParts->mParam.mDelta;
        }
    }
    return true;
}

s32 uStagePartsCtrl::getPartsIndexNo(const MtVector3& pos) const {
    s32 x = 0, z = 0;
    if (calcPartsArea(pos, x, z)) {
        return z;
    }
    return -1;
}

s32 uStagePartsCtrl::getPartsGroupNo(const MtVector3& pos) const {
    s32 x = 0;
    s32 z = 0;
    if (calcPartsArea(pos, x, z)) {
        rStageCustom::Area* pArea = mpStageResource->getArea(static_cast<u32>(z));
        if (pArea != nullptr) {
            return pArea->mGroupNo;
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

MtVector3 uStagePartsCtrl::getStartPos(u32 areaIdx) const {
    MtVector3 pos(MtVector3::Zero);
    if (mpStageResource != nullptr && mpStageResource->getParts() != nullptr) {
        rStageCustomParts* pParts = mpStageResource->getParts();
        if (mpStageResource->getAreaNum() <= areaIdx) {
            return MtVector3::Zero;
        }
        u32 depth = 0;
        for (u32 i = 0; i < areaIdx; i++) {
            rStageCustom::Area* area = mpStageResource->getArea(i);
            if (area != nullptr) {
                rStageCustomParts::Info* info = getInfo(area->mAreaNo);
                if (info != nullptr) {
                    depth += info->mSize;
                }
            }
        }
        pos.y += areaIdx * pParts->mParam.mOffsetY;
        pos.z = depth * pParts->mParam.mDelta;
    }
    return pos;
}

u32 uStagePartsCtrl::getPartsNum() const {
    if (mpStageResource != nullptr) {
        return mpStageResource->getAreaNum();
    } else {
        return 0;
    }
}

MT_CTSTR uStagePartsCtrl::getMdlSdlPath(s32 areaNo) const {
    if (mpStageResource != nullptr) {
        rStageCustomParts::Info* pinfo = mpStageResource->getAreaInfo(areaNo);
        return (pinfo == nullptr) ? static_cast<char*>(nullptr) : (&pinfo->mModel[0]);
    } else {
        return nullptr;
    }
}

cSplitBgm* uStagePartsCtrl::getSplitBgmInfo(const MtVector3& targetPos) const {
    // Approximate from the ELF
    s32 posX = 0;
    s32 posZ = 0;
    if (calcPartsArea(targetPos, posX, posZ)) {
        rStageCustom* t1 = mpStageResource;
        if (t1 != nullptr) {
            s32 t2 = posZ;
            if (static_cast<unsigned int>(t2) < t1->getAreaNum()) {
                rStageCustom* t4 = mpStageResource;
                s32 t5 = t4->getAreaNo(t2);
                sSound* t7 = sSound::getInstance();
                return static_cast<sSoundExt*>(t7)->getSplitAreaBgmInfo(static_cast<signed char>(t5));
            } else {
                sSound* t7 = sSound::getInstance();
                return static_cast<sSoundExt*>(t7)->getSplitAreaBgmInfo(static_cast<s8>(-1));
            }
        } else {
            sSound* t7 = sSound::getInstance();
            return static_cast<sSoundExt*>(t7)->getSplitAreaBgmInfo(static_cast<s8>(-1));
        }
    } else {
        return nullptr;
    }
}

uSoundOcclusion* uStagePartsCtrl::getSoundOcclusion() const {
    if (mpStageResource == nullptr) {
        return nullptr;
    }
    if (mPartsDataAry.mLength == 0) {
        return nullptr;
    }
    u32 j = 0;
    do {
        uStagePartsMdl* pMdl = static_cast<uStagePartsMdl*>(mPartsDataAry.mpArray[j]);
        if (pMdl != nullptr) {
            if (pMdl->isEnable()) {
                if (pMdl->getAreaIdx() == mNowZ) {
                    return pMdl->getSoundOcclusion();
                }
            }
        }
        j += 1u;
    } while (j < mPartsDataAry.mLength);
    return nullptr;
}

s32 uStagePartsCtrl::getPartsIndexNo(cAISvNavPathFinding* pNavPath) {
    s32 num = mPartsDataAry.mLength;
    s32 i = 0;
    if (num > 0) {
        do {
            MtObject* * t0 = mPartsDataAry.getBuffer();
            MtObject* t1 = t0[i];
            if (t1 != nullptr) {
                uStagePartsMdl* p_mdl = static_cast<uStagePartsMdl*>(t1);
                rNavigationMesh* t2 = p_mdl->mpNaviMesh;
                if (t2 != nullptr) {
                    sAI* t3 = sAI::getInstance();
                    s32 t4 = p_mdl->getNaviMeshHandle();
                    cAISvNavPathFinding* p_mdl_nav_path = static_cast<sAIExt*>(t3)->getNavigationMeshService(static_cast<void*>(t1), t4);
                    if (pNavPath == p_mdl_nav_path) {
                        return p_mdl->mAreaIdx;
                    }
                }
            }
            i += 1;
        } while (i < num);
    }
    return -1;
}

void uStagePartsCtrl::stopMoveUnitLight(bool sleep) {
    for (u32 i = 0; i < mPartsDataAry.mLength; i++) {
        uStagePartsMdl* pMdl = static_cast<uStagePartsMdl*>(mPartsDataAry.getBuffer()[static_cast<int>(i)]);
        if (pMdl != nullptr) {
            uScheduler* pSchdl = pMdl->getLightSdl();
            if (pSchdl != nullptr) {
                for (u32 i = 0; i < pSchdl->getUnitNum(); i++) {
                    cUnit* pUnit = pSchdl->getUnit(i);
                    if (pUnit != nullptr && pUnit->isEnable()) {
                        if (sleep) {
                            sUnit::getInstance()->setUnitGroup(pUnit, 55u);
                        } else {
                            sUnit::getInstance()->removeUnitGroup(pUnit, 55u);
                        }
                    }
                }
            }
        }
    }
}

void uStagePartsCtrl::updateXZ() {
    s32& t1 = mNowX;
    mOldX = t1;
    s32& t2 = mNowZ;
    mOldZ = t2;
    
    MtVector4 t3;
    MtVector3 pos = MtVector3::Zero;
    if (uPlayer* t4 = sPlayerManager::getInstance()->getMyPlayer()) {
        const auto t5 = _mm_loadu_ps(&t4->mWmat.m[3].x);
        pos = MtVector3(t5[0], t5[1], t5[2]);
    } else {
        if (cContextInstHm* t6 = sContextManager::getInstance()->getContextMyPlayer()) {
            // workaround
            pos = *::new (&t3) MtVector3(cContextInterface::getNetPos(static_cast<const cContextInstance*>(t6), nullptr));
        }
    }
    calcPartsArea(pos, t1, t2);
}

__attribute__((weak)) void uStagePartsCtrl::uStageCustomCtrlSetup() {
    DDON_STUB("uStagePartsCtrl::uStageCustomCtrlSetup")
    /* stub */
}

void uStagePartsCtrl::uStageCustomCtrlSetBlockArcLoad(s32 stageNo, const MtVector3& plPos) {
    s32 nowX = 0;
    s32 nowZ = 0;
    calcPartsArea(plPos, nowX, nowZ);
    s32 areaList[32];
    memset(areaList, 0xff, sizeof(areaList));
    u32 areaNum = uStageCustomCtrlGetCustomAreaList(nowZ, areaList, sizeof(areaList));
    for (u32 i = 0; i < areaNum; i++) {
        const s32 x = 0;
        const s32 z = areaList[i];
        if (z >= 0) {
            addAndLoadSplitArc(stageNo, x, z);
        }
    }
}

__attribute__((weak)) void uStagePartsCtrl::uStageCustomCtrlUpdateStageMdl(bool isBlocking, bool update) {
    DDON_STUB("uStagePartsCtrl::uStageCustomCtrlUpdateStageMdl")
    /* stub */
}

void uStagePartsCtrl::uStageCustomCtrlUpdateArc(bool isBlocking, bool update) {
    if (!update) {
        return;
    }
    s32 areaList[8];
    memset(areaList, 0xff, sizeof(areaList));
    u32 areaNum = uStageCustomCtrlGetCustomAreaList(mNowZ, areaList, sizeof(areaList));
    u32 splitArcIdx = 0;
    while (splitArcIdx < mSplitArcAry.length()) {
        const cSplitArc* pLoadedArc = mSplitArcAry[splitArcIdx];
        if (pLoadedArc != nullptr) {
            bool isArchiveForLoadedArea = false;
            for (u32 i = 0; i < areaNum; i++) {
                if (areaList[i] == pLoadedArc->getZ()) {
                    isArchiveForLoadedArea = true;
                    break;
                }
            }
            if (!isArchiveForLoadedArea) {
                mSplitArcAry.erase(splitArcIdx);
                continue;
            }
        }
        splitArcIdx++;
    }
    const s32 splitX = 0;
    for (u32 i = 0; i < areaNum; i++) {
        const s32 splitZ = areaList[i];
        if (splitZ < 0) {
            continue;
        }
        bool isAlreadyLoadedArchive = false;
        for (u32 i = 0; i < mSplitArcAry.length(); i++) {
            const cSplitArc* pAlreadyLoadedArc = mSplitArcAry[i];
            if (pAlreadyLoadedArc != nullptr && pAlreadyLoadedArc->hasSameXZ(splitX, splitZ)) {
                isAlreadyLoadedArchive = true;
                break;
            }
        }
        if (!isAlreadyLoadedArchive) {
            addAndLoadSplitArc(sGame::getInstance()->getStageNo(), splitX, splitZ);
        }
    }
}

__attribute__((weak)) bool uStagePartsCtrl::uStageCustomCtrlUpdateLot(bool isBlocking, bool update) {
    DDON_STUB("uStagePartsCtrl::uStageCustomCtrlUpdateLot")
    return {};
}

__attribute__((weak)) void uStagePartsCtrl::uStageCustomCtrlUpdateLightFog(bool isBlocking, bool update) {
    DDON_STUB("uStagePartsCtrl::uStageCustomCtrlUpdateLightFog")
    /* stub */
}

__attribute__((weak)) void uStagePartsCtrl::uStageCustomCtrlUpdateOccluder(bool isBlocking, bool update) {
    DDON_STUB("uStagePartsCtrl::uStageCustomCtrlUpdateOccluder")
    /* stub */
}

MtObject* uStagePartsCtrl::MyDTI::newInstance() const {
    return new (16u) uStagePartsCtrl;
}

const MtDTI& uStagePartsMdl::getDTI() const {
    return uStagePartsMdl::DTI;
}

__attribute__((weak)) void uStagePartsMdl::setup() {
    DDON_STUB("uStagePartsMdl::setup")
    /* stub */
}

__attribute__((weak)) void uStagePartsMdl::move() {
    DDON_STUB("uStagePartsMdl::move")
    /* stub */
}

void uStagePartsMdl::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    if (mScrSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mScrSbcHandle[0]);
        mScrSbcHandle[0] = 0xFFFFFFFF;
    }
    if (mEffSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mEffSbcHandle[0]);
        mEffSbcHandle[0] = 0xFFFFFFFF;
    }
    if (mScrSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mScrSbcHandle[1]);
        mScrSbcHandle[1] = 0xFFFFFFFF;
    }
    if (mEffSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mEffSbcHandle[1]);
        mEffSbcHandle[1] = 0xFFFFFFFF;
    }
    if (mScrSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mScrSbcHandle[2]);
        mScrSbcHandle[2] = 0xFFFFFFFF;
    }
    if (mEffSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->reserveUnregistResource(mEffSbcHandle[2]);
        mEffSbcHandle[2] = 0xFFFFFFFF;
    }
    static_cast<sAIExt*>(sAI::getInstance())->resetNavigationMesh(static_cast<void*>(this), mNavMeshSetHandle);
    mNavMeshSetHandle = -1;
    if (mpNaviMesh != nullptr) {
        mpNaviMesh->release();
        mpNaviMesh = nullptr;
    }
    if (mpSdlRsrc != nullptr) {
        mpSdlRsrc->release();
        mpSdlRsrc = nullptr;
    }
    if (mpScrSchdl != nullptr) {
        mpScrSchdl->kill();
        mpScrSchdl = nullptr;
    }
    if (mpLightSdlRsrc != nullptr) {
        mpLightSdlRsrc->release();
        mpLightSdlRsrc = nullptr;
    }
    if (mpLightSchdl != nullptr) {
        mpLightSchdl->kill();
        mpLightSchdl = nullptr;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->releaseBgmSplitAreaResource(reinterpret_cast<uintptr>(this));
    mStageEpvCtrl.releaseEpvCtrl();
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mArcTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = t0;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZone(mEfcColorHandle, 0u);
    u32 v13_9 = cZoneLayout::INVALID_HANDLE;
    mEfcColorHandle = v13_9;
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZone(mEfcCtrlHandle, 2u);
    static_cast<sEffectExt*>(sEffect::getInstance())->eraseZoneEffectProvider(mEfcCtrlHandle);
    mEfcCtrlHandle = v13_9;
    if (mpEfcColorZone != nullptr) {
        mpEfcColorZone->release();
        mpEfcColorZone = nullptr;
    }
    if (mpEfcCtrlZone != nullptr) {
        mpEfcCtrlZone->release();
        mpEfcCtrlZone = nullptr;
    }
    sWeatherManager::getInstance()->eraseZoneIndoorRes(mIndoorZoneHandle);
    sWeatherManager::getInstance()->eraseLightZoneRes(mLightAndFogZoneHandle);
    mLightAndFogZoneHandle = v13_9;
    sZoneUnitCtrl::getInstance()->eraseZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_OM, mZoneUnitCtrlHandle[0]);
    mZoneUnitCtrlHandle[0] = v13_9;
    sZoneUnitCtrl::getInstance()->eraseZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_LIGHT, mZoneUnitCtrlHandle[1]);
    mZoneUnitCtrlHandle[1] = v13_9;
    sZoneUnitCtrl::getInstance()->eraseZoneUnitCtrl(ZONE_UNIT_CTRL_TYPE_SCRL, mZoneUnitCtrlHandle[2]);
    mZoneUnitCtrlHandle[2] = v13_9;
    sZoneStatus::getInstance()->eraseZoneStatus(mZoneStatusHandle);
    mZoneStatusHandle = v13_9;
    if (mpSoundAreaInfo != nullptr) {
        mpSoundAreaInfo->release();
        mpSoundAreaInfo = nullptr;
    }
    if (mpSoundTrigger != nullptr) {
        mpSoundTrigger->kill();
        mpSoundTrigger = nullptr;
    }
    if (mpSoundGenerator != nullptr) {
        mpSoundGenerator->kill();
        mpSoundGenerator = nullptr;
    }
    if (mpSoundOcclusion != nullptr) {
        mpSoundOcclusion->kill();
        mpSoundOcclusion = nullptr;
    }
    mpGrassReceiver = nullptr;
    if (mpSbcGeometry != nullptr) {
        mpSbcGeometry->kill();
        mpSbcGeometry = nullptr;
    }
}

void uStagePartsMdl::updatePtr() {
    if (mpScrSchdl != nullptr) {
        if (!mpScrSchdl->isEnable()) {
            mpScrSchdl = nullptr;
        }
    }
    if (mpLightSchdl != nullptr) {
        if (!mpLightSchdl->isEnable()) {
            mpLightSchdl = nullptr;
        }
    }
    mStageEpvCtrl.updatePtr();
    if (mpSoundTrigger != nullptr) {
        if (!mpSoundTrigger->isEnable()) {
            mpSoundTrigger = nullptr;
        }
    }
    if (mpSoundGenerator != nullptr) {
        if (!mpSoundGenerator->isEnable()) {
            mpSoundGenerator = nullptr;
        }
    }
    if (mpSoundOcclusion != nullptr) {
        if (!mpSoundOcclusion->isEnable()) {
            mpSoundOcclusion = nullptr;
        }
    }
}

__attribute__((weak)) void uStagePartsMdl::loadResource() {
    DDON_STUB("uStagePartsMdl::loadResource")
    /* stub */
}

__attribute__((weak)) void uStagePartsMdl::setResource() {
    DDON_STUB("uStagePartsMdl::setResource")
    /* stub */
}

void uStagePartsMdl::setCollisionType() {
    if (mScrSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mScrSbcHandle[0], 1u);
    }
    if (mEffSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mEffSbcHandle[0], 2u);
    }
    if (mScrSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mScrSbcHandle[1], 1u);
    }
    if (mEffSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mEffSbcHandle[1], 2u);
    }
    if (mScrSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mScrSbcHandle[2], 1u);
    }
    if (mEffSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setType(mEffSbcHandle[2], 2u);
    }
    if (mpSbcGeometry != nullptr) {
        mpSbcGeometry->kill();
        mpSbcGeometry = nullptr;
    }
    mIsSetResource = true;
}

MtObject* uStagePartsMdl::MyDTI::newInstance() const {
    return new (16u) uStagePartsMdl(nullptr, 0, 0, true);
}

inline uStagePartsMdl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStagePartsMdl::MyDTI uStagePartsMdl::DTI("uStagePartsMdl", &::uCoord::DTI, 688ul, 0u, 0u);

inline uStagePartsCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStagePartsCtrl::MyDTI uStagePartsCtrl::DTI("uStagePartsCtrl", &::cUnit::DTI, 368ul, 0u, 0u);

template MtTypedArray<cPartsGroupList>::~MtTypedArray();

template MtTypedArray<uStagePartsMdl>::~MtTypedArray();

