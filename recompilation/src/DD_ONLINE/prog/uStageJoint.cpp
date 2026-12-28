// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uStageJoint.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtGeomAABB.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtStlAllocator.h"
#include "../../MT/MtStlCustom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "cArcLoader.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "../../XFramework/cDraw.h"
#include "cOmControl.h"
#include "cResPath.h"
#include "../../XFramework/cResource.h"
#include "cScenario.h"
#include "cSplitBase.h"
#include "cStageEpvCtrl.h"
#include "../../XFramework/cUnit.h"
#include "cZoneIndoorHandle.h"
#include "../../XFramework/cZoneLayout.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nStage.h"
#include "../../generated/shared/nStageSetUtility.h"
#include "../../generated/shared/nZoneUnitCtrl.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rCollision.h"
#include "rEffectProvider.h"
#include "../../XFramework/rNavigationMesh.h"
#include "rPlantTree.h"
#include "rScenario.h"
#include "../../XFramework/rScheduler.h"
#include "rSoundAreaInfo.h"
#include "rStageInfo.h"
#include "rStageJoint.h"
#include "../../XFramework/rZone.h"
#include "res_ptr.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "sGame.h"
#include "sOmManager.h"
#include "sPlayerManager.h"
#include "sScenario.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sWorldOffset.h"
#include "sZoneStatus.h"
#include "sZoneUnitCtrl.h"
#include "../../XFramework/uCoord.h"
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

MtObject* uStageJointMdl::MyDTI::newInstance() const {
    return new (16u) uStageJointMdl;
}

__attribute__((weak)) void uStageJointMdl::setup() {
    DDON_STUB("uStageJointMdl::setup")
    /* stub */
}

__attribute__((weak)) void uStageJointMdl::move() {
    DDON_STUB("uStageJointMdl::move")
    /* stub */
}

void uStageJointMdl::loadResource() {
    if (mpParent == nullptr || mpInfo == nullptr) {
        return;
    }
    MT_CTSTR str;
    str = mpInfo->getModelName();
    if (str[0] != '\0') {
        mpMdlRsrc = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, str, 1u, false));
    }
    str = mpInfo->getLightName();
    if (str[0] != '\0') {
        mpLightSdlRsrc = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, str, 1u, false));
    }
    rCollision* pCol;
    MtMatrix wmat;
    for (u32 i = 0; i < 3; i++) {
        str = mpInfo->mScrSbc[i];
        if (str[0] != '\0') {
            pCol = static_cast<rCollision*>(sArchiveManager::getInstance()->createRes(rCollision::DTI, str, 1u, false));
            if (pCol != nullptr) {
                sCollision::getInstance()->reserveRegistResource(pCol, mScrSbcHandle[i], 4u, 0);
                sCollision::getInstance()->setActive(mScrSbcHandle[i], false);
                pCol->release();
            }
        }
        str = mpInfo->mEffSbc[i];
        if (str[0] != '\0') {
            pCol = static_cast<rCollision*>(sArchiveManager::getInstance()->createRes(rCollision::DTI, str, 1u, false));
            if (pCol != nullptr) {
                sCollision::getInstance()->reserveRegistResource(pCol, mEffSbcHandle[i], 8u, 0);
                sCollision::getInstance()->setActive(mEffSbcHandle[i], false);
                pCol->release();
            }
        }
    }
    setSbcStatus(SBC_STATUS_LOADING);
    str = mpInfo->getSndInfoName();
    if (str[0] != '\0') {
        rSoundAreaInfo* pSndAreaInfo = static_cast<rSoundAreaInfo*>(sArchiveManager::getInstance()->createRes(rSoundAreaInfo::DTI, str, 1u, false));
        if (pSndAreaInfo != nullptr) {
            mpSoundAreaInfo = pSndAreaInfo;
            pSndAreaInfo->addRef();
            if (isPersistentArea()) {
                static_cast<sSoundExt*>(sSound::getInstance())->loadBgmResource(false, true, pSndAreaInfo);
            } else {
                static_cast<sSoundExt*>(sSound::getInstance())->loadBgmSplitAreaResource(pSndAreaInfo, static_cast<s8>(mAreaNo), reinterpret_cast<uintptr>(this));
            }
            pSndAreaInfo->release();
        }
    }
    str = mpInfo->getPlantTreeName();
    if (str[0] != '\0') {
        mpPlantTree = static_cast<rPlantTree*>(sArchiveManager::getInstance()->createRes(rPlantTree::DTI, str, 1u, false));
    }
    str = mpInfo->getEpvName();
    if (str[0] != '\0') {
        rEffectProvider* p_epv = static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes(rEffectProvider::DTI, str, 1u, false));
        mStageEpvCtrl.setEffectProvider(p_epv);
        if (p_epv != nullptr) {
            p_epv->release();
        }
        if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
            mStageEpvCtrl.setOfsPos(sWorldOffset::getInstance()->getWorldAbsoluteOffset());
        }
        mStageEpvCtrl.setEffectProviderIndex(mpInfo->mEpvIndexAlways, mpInfo->mEpvIndexDay, mpInfo->mEpvIndexNight);
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo() != nullptr) {
        MT_CHAR path[64];
        rScenario* pSce;
        u32 load_flag = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageInfo()->getSceLoadFlag();
        const u32 loadMode = 129;
        if (load_flag & rStageInfo::LOAD_FLAG_SCE_DOOR) {
            snprintf(path, sizeof(path), "scr\\st%04d\\etc\\st%04d_door_%02d", sGame::getInstance()->getStageNo(), sGame::getInstance()->getStageNo(), mAreaNo);
            pSce = static_cast<rScenario*>(sArchiveManager::getInstance()->createRes(rScenario::DTI, path, loadMode, true));
            if (pSce != nullptr) {
                sScenario::getInstance()->addResourceField(pSce, mSceArray);
                pSce->release();
            }
        }
        if (load_flag & rStageInfo::LOAD_FLAG_SCE_FSM) {
            snprintf(path, sizeof(path), "scr\\st%04d\\etc\\st%04d_fsm_%02d", sGame::getInstance()->getStageNo(), sGame::getInstance()->getStageNo(), mAreaNo);
            pSce = static_cast<rScenario*>(sArchiveManager::getInstance()->createRes(rScenario::DTI, path, loadMode, true));
            if (pSce != nullptr) {
                sScenario::getInstance()->addResourceField(pSce, mSceArray);
                pSce->release();
            }
        }
    }
}

void uStageJointMdl::setResource() {
    if (mpMdlRsrc != nullptr) {
        mpMdlSchdl = new (16u) uScheduler;
        if (mpMdlSchdl != nullptr) {
            mpMdlSchdl->setData(mpMdlRsrc);
            sUnit::getInstance()->addBottom(LINE_1, mpMdlSchdl, u64(0));
            mpMdlSchdl->setPause(true);
            mpMdlSchdl->setPauseToFullStop(true);
        }
        if (mpMdlRsrc != nullptr) {
            mpMdlRsrc->release();
            mpMdlRsrc = nullptr;
        }
    }
    if (mpLightSdlRsrc != nullptr) {
        mpLightSchdl = new (16u) uScheduler;
        if (mpLightSchdl != nullptr) {
            mpLightSchdl->setData(mpLightSdlRsrc);
            mpLightSchdl->setPause(true);
            sUnit::getInstance()->addBottom(LINE_1, mpLightSchdl, u64(0));
        }
        if (mpLightSdlRsrc != nullptr) {
            mpLightSdlRsrc->release();
            mpLightSdlRsrc = nullptr;
        }
    }
    mIsSetResource = true;
}

void uStageJointMdl::reserveSbcReposition() {
    MtMatrix wmat(MtMatrix::Identity);
    wmat.setTranslate(mPos);
    bool hasSbc = false;
    for (u32 i = 0; i < 3; ++i) {
        if (mScrSbcHandle[i] != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->setType(mScrSbcHandle[i], 1);
            sCollision::getInstance()->reserveMatrixAll(mScrSbcHandle[i], wmat, true);
            hasSbc = true;
        }
        if (mEffSbcHandle[i] != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->setType(mEffSbcHandle[i], 2);
            sCollision::getInstance()->reserveMatrixAll(mEffSbcHandle[i], wmat, true);
            hasSbc = true;
        }
    }
    if (!hasSbc) {
        setSbcStatus(SBC_STATUS_NO_SBC);
    }
}

void uStageJointMdl::finishSbcReposition() {
    if (mScrSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mScrSbcHandle[0], true);
    }
    if (mEffSbcHandle[0] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mEffSbcHandle[0], true);
    }
    if (mScrSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mScrSbcHandle[1], true);
    }
    if (mEffSbcHandle[1] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mEffSbcHandle[1], true);
    }
    if (mScrSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mScrSbcHandle[2], true);
    }
    if (mEffSbcHandle[2] != 0xFFFFFFFFu) {
        sCollision::getInstance()->setActive(mEffSbcHandle[2], true);
    }
    if (mSbcStatus == 1) {
        mSbcStatus = 2;
    }
    if (mpSbcGeometry != nullptr) {
        mpSbcGeometry->kill();
        mpSbcGeometry = nullptr;
    }
}

void uStageJointMdl::movePlantTree() {
    if (mpPlantTree == nullptr) {
        return;
    } else {
        if (mpParent == nullptr) {
            return;
        } else {
            if (mTreeRno == 1) {
                initPlantTree(mpPlantTree);
                mIsSetTree = true;
            } else {
                u32 v1_0;
                if (mTreeRno != 0) {
                    return;
                } else {
                    if (mOmCtrl.mLength == 0) {
                        v1_0 = 0;
                    } else {
                        for (unsigned int i0_3 = 0;;) {
                            sOmManager::getInstance()->releaseTreeInsCtrl(static_cast<cOmTreeControl*>(mOmCtrl.getBuffer()[static_cast<int>(i0_3)]));
                            if ((i0_3 + 1u) < mOmCtrl.mLength) {
                                i0_3 += 1u;
                            } else {
                                v1_0 = mOmCtrl.mLength;
                                break;
                            }
                        }
                    }
                }
                if (mOmCtrl.mAutoDelete) {
                    u32 v5_0;
                    if (v1_0 != 0) {
                        u32 v2_0 = v1_0;
                        unsigned int i2_3 = 0;
                        u32 v3_0;
                        for (;;) {
                            if (mOmCtrl.mpArray[i2_3] == nullptr) {
                                v3_0 = v2_0;
                            } else {
                                delete mOmCtrl.mpArray[i2_3];
                                v3_0 = mOmCtrl.mLength;
                            }
                            if ((i2_3 + 1u) < v3_0) {
                                v2_0 = v3_0;
                                i2_3 += 1u;
                            } else {
                                break;
                            }
                        }
                        v5_0 = v3_0;
                    } else {
                        v5_0 = 0;
                    }
                    memset(static_cast<void*>(mOmCtrl.mpArray), 0, static_cast<size_t>(v5_0) * 8);
                }
                mOmCtrl.mLength = 0;
            }
        }
    }
    mTreeRno = static_cast<unsigned char>(mTreeRno + 1);
}

void uStageJointMdl::updateGrassReceiver() {
    if (mpGrassReceiver == nullptr) {
        return;
    }
    
    uPlayer* t1 = sPlayerManager::getInstance()->getMyPlayer();
    if (t1 != nullptr) {
        MtVector4 t11;
        // workaround
        t11 = *reinterpret_cast<const MtFloat4*>(&static_cast<const uCoord*>(t1)->mWmat.m[3]);
        // workaround
        MtVector3& pos = reinterpret_cast<MtVector3&>(t11);
        if (static_cast<u32>(mAreaNo) != static_cast<sAreaExt*>(sArea::getInstance())->getStageAreaNo(pos)) {
            cUnit* t2 = reinterpret_cast<cUnit*>(mpGrassReceiver);
            u32& t3 = *reinterpret_cast<u32*>(reinterpret_cast<char*>(t2) + 0x10);
            const u32 t4 = t3 & ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | 7u);
            t3 &= ~(cUnit::UATTR_DRAW << 10);
            if (t4 == ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | cUnit::BEFLAG_MOVE)) {
                t2->callbackChangeVisibleTrueToFalse();
            }
            return;
        }
    }
    
    const u32 t5 = mGrassReceiverTime;
    // workaround
    const u32 t6 = *reinterpret_cast<const u32*>(reinterpret_cast<const char*>(sArea::getInstance()) + 0x7090);
    cUnit* t7 = reinterpret_cast<cUnit*>(mpGrassReceiver);
    u32& t8 = *reinterpret_cast<u32*>(reinterpret_cast<char*>(t7) + 0x10);
    const u32 t9 = t8;
    const u32 t10 = t9 & ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | 7u);
    if (t5 > t6) {
        t8 = t9 | (cUnit::UATTR_DRAW << 10);
        if (t10 == ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | cUnit::BEFLAG_MOVE) &&
            (t8 & ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | 7u)) !=
                ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | cUnit::BEFLAG_MOVE)) {
            t7->callbackChangeVisibleTrueToFalse();
        }
        mGrassReceiverTime = 0;
    } else {
        t8 = t9 & ~(cUnit::UATTR_DRAW << 10);
        if (t10 == ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10 | cUnit::BEFLAG_MOVE)) {
            t7->callbackChangeVisibleTrueToFalse();
        }
    }
    ++mGrassReceiverTime;
}

void uStageJointMdl::kill() {
    cUnit::kill();
    for (u32 i = 0; i < 3; i++) {
        if (mScrSbcHandle[i] != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->reserveUnregistResource(mScrSbcHandle[i]);
            mScrSbcHandle[i] = sCollision::INVALID_HANDLE;
        }
        if (mEffSbcHandle[i] != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->reserveUnregistResource(mEffSbcHandle[i]);
            mEffSbcHandle[i] = sCollision::INVALID_HANDLE;
        }
    }
    if (mpMdlRsrc != nullptr) {
        mpMdlRsrc->release();
        mpMdlRsrc = nullptr;
    }
    if (mpMdlSchdl != nullptr) {
        mpMdlSchdl->kill();
        mpMdlSchdl = nullptr;
    }
    if (mpLightSdlRsrc != nullptr) {
        mpLightSdlRsrc->release();
        mpLightSdlRsrc = nullptr;
    }
    if (mpLightSchdl != nullptr) {
        mpLightSchdl->kill();
        mpLightSchdl = nullptr;
    }
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZone(mEfcColorHandle, 0);
    mEfcColorHandle = cZoneLayout::INVALID_HANDLE;
    static_cast<sEffectExt*>(sEffect::getInstance())->releaseEfcZone(mEfcCtrlHandle, 2);
    static_cast<sEffectExt*>(sEffect::getInstance())->eraseZoneEffectProvider(mEfcCtrlHandle);
    mEfcCtrlHandle = cZoneLayout::INVALID_HANDLE;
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
    mLightAndFogZoneHandle = cZoneLayout::INVALID_HANDLE;
    for (u32 i = 0; i < 3; i++) {
        sZoneUnitCtrl::getInstance()->eraseZoneUnitCtrl(static_cast<ZONE_UNIT_CTRL_TYPE>(i), mZoneUnitCtrlHandle[i]);
    }
    sZoneStatus::getInstance()->eraseZoneStatus(mZoneStatusHandle);
    static_cast<sSoundExt*>(sSound::getInstance())->releaseBgmSplitAreaResource(reinterpret_cast<uintptr>(this));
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
    releaseInstancing();
    if (mpPlantTree != nullptr) {
        mpPlantTree->release();
        mpPlantTree = nullptr;
    }
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isKeepArchive()) {
        if (mArcTicket != sArchiveManager::INVALID_TICKET && mArcTicket->getArcPtr(0) != nullptr) {
            sGame::getInstance()->keepArc(mArcTicket->getArcPtr(0));
        }
    }
    if (mArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = sArchiveManager::INVALID_TICKET;
    }
    mStageEpvCtrl.releaseEpvCtrl();
    mpGrassReceiver = nullptr;
    for (u32 i = 0; i < mSceArray.length(); i++) {
        cScenario* p = static_cast<cScenario*>(mSceArray[i]);
        if (p != nullptr) {
            sScenario::getInstance()->release(p);
            mSceArray[i] = nullptr;
        }
    }
    mSceArray.clear(true);
    if (mpSbcGeometry != nullptr) {
        mpSbcGeometry->kill();
        mpSbcGeometry = nullptr;
    }
}

void uStageJointMdl::updatePtr() {
    if (mpMdlSchdl != nullptr) {
        if (!mpMdlSchdl->isEnable()) {
            mpMdlSchdl = nullptr;
        }
    }
    if (mpLightSchdl != nullptr) {
        if (!mpLightSchdl->isEnable()) {
            mpLightSchdl = nullptr;
        }
    }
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
    mStageEpvCtrl.updatePtr();
}

bool uStageJointMdl::initPlantTree(rPlantTree* pRes) {
    if (pRes) {
        for (u32 i = 0; i < pRes->getTreeNum(); i++) {
            rPlantTree::Tree* pTree = pRes->getTree(i);
            if (pTree && pTree->getOmId() && pTree->getPointListNum()) {
                s32 omNumber = pTree->getOmId();
                u32 num = pTree->getPointListNum();
                for (u32 j = 0; j < num; j++) {
                    rPlantTree::Tree::Point* pPnt = pTree->getPointList(j);
                    if (pPnt) {
                        cOmTreeControl* pctrl = sOmManager::getInstance()->createTreeInsCtrl(omNumber);
                        if (pctrl) {
                            MtQuaternion quat;
                            MtMatrix mat;
                            mat.setRotateZXY(pPnt->mAngle);
                            quat.setRotationMatrix(mat);
                            if (quat.w < 0.0f) {
                                quat *= -1.0f;
                            }
                            pctrl->mOmID = omNumber;
                            pctrl->mPos = pPnt->mPosition;
                            pctrl->mQuat = quat;
                            mOmCtrl.add(pctrl);
                        }
                    }
                }
            }
        }
    }
    return true;
}

MtObject* uStageJointCtrl::MyDTI::newInstance() const {
    return new (16u) uStageJointCtrl;
}

void* uStageJointCtrl::operator new(size_t sz, u32 align) {
    return uStageJointCtrl::getAllocator()->memAlloc(sz, align, uStageJointCtrl::DTI.getID());
}

uStageJointCtrl::uStageJointCtrl() : mPlayerCurrentAreaNo(-1), mIsSetup(false), mpJointArea(static_cast<rStageJoint*>(nullptr)), mpPersistentMdl(static_cast<uStageJointMdl*>(nullptr)), mNaviMeshArea(-1), mpNaviMesh(static_cast<rNavigationMesh*>(nullptr)) {
    mOldX = -1;
    mOldZ = -1;
    mNowX = -1;
    mNowZ = -1;
    if (mJointMdlAry.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mJointMdlAry.mpArray));
    }
    mJointMdlAry.mpArray = nullptr;
    mJointMdlAry.mLength = 0;
    mJointMdlAry.mBufsiz = 0;
    mSplitData.mStageNo = sGame::getInstance()->getStageNo();
    mSplitData.mStartPosX = -300000.0f;
    mSplitData.mStartPosZ = -500000.0f;
    mSplitData.mSplitNumX = 50;
    mSplitData.mSplitNumZ = 80;
    mSplitData.mLengthX = 10000.0f;
    mSplitData.mLengthZ = 10000.0f;
    if (mSplitLotAry.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSplitLotAry.mpArray));
    }
    mSplitLotAry.mpArray = nullptr;
    mSplitLotAry.mBufsiz = 0;
    mSplitLotAry.mLength = 0;
    mSplitLotAry.mAutoDelete = true;
    if (mSplitArcAry.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mSplitArcAry.mpArray));
    }
    mSplitArcAry.mpArray = nullptr;
    mSplitArcAry.mBufsiz = 0;
    mSplitArcAry.mLength = 0;
    mSplitArcAry.mAutoDelete = true;
}

void uStageJointCtrl::setup() {
    cUnit::setup();
    if (mpJointArea == nullptr) {
        return;
    }
    mSplitData.mStageNo = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getStageNo();
    mSplitData.mStartPosX = mpJointArea->mParam.mStartX;
    mSplitData.mStartPosZ = mpJointArea->mParam.mStartZ;
    mSplitData.mSplitNumX = mpJointArea->mParam.mAreaNumX;
    mSplitData.mSplitNumZ = mpJointArea->mParam.mAreaNumZ;
    mSplitData.mLengthX = mpJointArea->mParam.mDeltaX;
    mSplitData.mLengthZ = mpJointArea->mParam.mDeltaZ;
    const rStageJoint::Info* pPersistentInfo = mpJointArea->getPersistentInfo();
    if (pPersistentInfo->hasInfo()) {
        mpPersistentMdl = new (16u) uStageJointMdl(this, rStageJoint::PERSISTENT_MDL_AREA_NO, pPersistentInfo);
    }
    if (mpPersistentMdl != nullptr) {
        sUnit::getInstance()->addBottom(LINE_5, mpPersistentMdl, static_cast<u64>(0));
        mJointMdlAry.add(mpPersistentMdl);
    }
    MtVector3 pos = getMyPlayerPos();
    createStageMdl(pos, false);
    if (updateLot(true, false)) {
        setLotResource();
    }
    setDraw(false);
}

bool uStageJointCtrl::createStageMdl(const MtVector3& pos, bool isBlocking) {
    if (mpJointArea == nullptr) {
        return false;
    }
    s32 x;
    s32 z;
    if (!calcJointArea(pos, x, z)) {
        return false;
    }
    mOldX = mNowX;
    mOldZ = mNowZ;
    mNowX = x;
    mNowZ = z;
    s8 areaNo = mpJointArea->mParam.getAreaData(z, x);
    uStageJointMdl* pMdl;
    for (u32 i = 0; i < mJointMdlAry.length(); i++) {
        pMdl = mJointMdlAry[i];
        if (pMdl != nullptr && pMdl->getAreaNo() == areaNo) {
            return true;
        }
    }
    pMdl = new (16u) uStageJointMdl(this, areaNo, mpJointArea->getInfo(areaNo));
    if (pMdl != nullptr) {
        sUnit::getInstance()->addBottom(LINE_5, pMdl, static_cast<u64>(0));
        mJointMdlAry.add(pMdl);
    }
    return true;
}

bool uStageJointCtrl::updateLot(bool isBlocking, bool update) {
    bool ans = false;
    s32 x;
    s32 z;
    s32 xmin;
    s32 xmax;
    s32 zmin;
    s32 zmax;
    cSplitLot* pSplitLot;
    
    calcEnableSplitAreaRange(mNowX, mNowZ, xmin, xmax, zmin, zmax);
    
    u32 idx = 0;
    while (idx < mSplitLotAry.length()) {
        pSplitLot = mSplitLotAry[idx];
        if (pSplitLot != nullptr) {
            if (pSplitLot->getStatus() == cSplitBase::STATUS_LOADING) {
                if (pSplitLot->updateLotSbcResourceUsage()) {
                    pSplitLot->setLotResource();
                }
            } else if (pSplitLot->getStatus() == cSplitBase::STATUS_USAGE) {
                pSplitLot->setLotResource();
            }
    
            if (pSplitLot->getStatus() >= cSplitBase::STATUS_COMPLETE) {
                bool outside = false;
                x = pSplitLot->getX();
                z = pSplitLot->getZ();
                if (x < xmin || x > xmax || z < zmin || z > zmax) {
                    outside = true;
                } else if (!checkPlayerRange(x, z)) {
                    outside = true;
                }
    
                if (!outside && pSplitLot->getStatus() != cSplitBase::STATUS_ERASE && pSplitLot->getStatus() != cSplitBase::STATUS_KILL) {
                    idx++;
                    continue;
                }
                switch (pSplitLot->getStatus()) {
                case cSplitBase::STATUS_COMPLETE:
                    pSplitLot->setStatus(cSplitBase::STATUS_ERASE);
                    pSplitLot->eraseInsListUnit();
                    break;
                case cSplitBase::STATUS_ERASE:
                    pSplitLot->eraseWait();
                    break;
                case cSplitBase::STATUS_KILL:
                    mCS.lock();
                    mSplitLotAry.erase(idx);
                    mCS.unlock();
                    continue;
                default:
                    continue;
                }
            }
        }
        idx++;
    }
    
    for (x = xmin; x <= xmax; x++) {
        for (z = zmin; z <= zmax; z++) {
            bool setEnable = true;
            for (u32 i = 0; i < mSplitLotAry.length(); i++) {
                pSplitLot = mSplitLotAry[i];
                if (pSplitLot != nullptr && pSplitLot->getX() == x && pSplitLot->getZ() == z) {
                    setEnable = false;
                    break;
                }
            }
            if (setEnable) {
                setEnable = isBlockArcLoadOk(x, z);
                if (setEnable && mIsSetup) {
                    setEnable = checkPlayerRange(x, z);
                }
                if (setEnable) {
                    pSplitLot = new (16u) cSplitLot;
                    if (pSplitLot != nullptr) {
                        pSplitLot->setStatus(isBlocking ? cSplitBase::STATUS_USAGE : cSplitBase::STATUS_LOADING);
                        pSplitLot->setXZ(x, z);
                        mCS.lock();
                        mSplitLotAry.add(pSplitLot);
                        mCS.unlock();
                        sSetManager::getInstance()->createSplitUnitSet(rLayout::TYPE_NPC, x, z, isBlocking);
                        sSetManager::getInstance()->createSplitUnitSet(rLayout::TYPE_SCR, x, z, isBlocking);
                        sSetManager::getInstance()->createSplitUnitSet(rLayout::TYPE_PLAN, x, z, isBlocking);
                        sSetManager::getInstance()->createSplitUnitSet(rLayout::TYPE_TARGET, x, z, isBlocking);
                        ans = true;
                    }
                }
            }
        }
    }
    
    return ans;
}

void uStageJointCtrl::move() {
    updateXZ();
    updatePlayerCurrentArea();
    bool update = false;
    updateArc(false, update);
    updateStageMdl(false, update);
    updateLot(true, update);
    updateNaviMesh(false, update);
    mIsSetup = true;
}

void uStageJointCtrl::updateXZ() {
    mOldX = mNowX;
    mOldZ = mNowZ;
    MtVector3 pos;
    if (sWorldOffset::getInstance()->isWorldOffset()) {
        mNowX = sWorldOffset::getInstance()->getX();
        mNowZ = sWorldOffset::getInstance()->getZ();
    } else {
        pos = getMyPlayerPos();
        calcJointArea(pos, mNowX, mNowZ);
    }
}

void uStageJointCtrl::updatePlayerCurrentArea() {
    MtVector3 pos = sWorldOffset::getInstance()->getRealPos(getMyPlayerPos());
    mPlayerCurrentAreaNo = getInsideAreaNo(pos);
}

__attribute__((weak)) bool uStageJointCtrl::updateArc(bool isBlocking, bool update) {
    DDON_STUB("uStageJointCtrl::updateArc")
    return {};
}

void uStageJointCtrl::updateNaviMesh(bool isBlocking, bool update) {
    if (mpJointArea != nullptr) {
        if (mNowX > -1) {
            if (mNowZ > -1) {
                s8 t0 = mpJointArea->mParam.getAreaData(static_cast<u32>(mNowZ), static_cast<u32>(mNowX));
                if (t0 > -1) {
                    if (mNaviMeshArea != static_cast<int>(t0)) {
                        if (mpJointArea->getInfo(t0) != nullptr) {
                            u32 v0_0 = mJointMdlAry.mLength;
                            if (v0_0 != 0) {
                                MtObject* * v0_1 = mJointMdlAry.getBuffer();
                                unsigned int i0_2 = 0;
                                for (unsigned int v0_9 = t0;;) {
                                    uStageJointMdl* pMdl = static_cast<uStageJointMdl*>(v0_1[static_cast<int>(i0_2)]);
                                    if (pMdl != nullptr) {
                                        if (pMdl->mAreaNo == static_cast<int>(v0_9)) {
                                            if (pMdl->mIsSetResource) {
                                                if (pMdl->mSbcStatus == 2) {
                                                    if (mpJointArea->getInfo(v0_9)->mNaviMesh[0] != 0) {
                                                        if (mpNaviMesh != nullptr) {
                                                            mpNaviMesh->release();
                                                            mpNaviMesh = nullptr;
                                                        }
                                                        sArchiveManager* t1 = sArchiveManager::getInstance();
                                                        cResource* t2 = t1->createRes(rNavigationMesh::DTI, &mpJointArea->getInfo(v0_9)->mNaviMesh[0], 1u, false);
                                                        if ((mpNaviMesh = static_cast<rNavigationMesh*>(t2)) != nullptr) {
                                                            if (t2->isUsage()) {
                                                                static_cast<sAIExt*>(sAI::getInstance())->resetNavigationMeshAll();
                                                                if (static_cast<sAIExt*>(sAI::getInstance())->setNavigationMesh(static_cast<void*>(this), mpNaviMesh, MtVector3::Zero) != -1) {
                                                                    mNaviMeshArea = static_cast<s32>(v0_9);
                                                                }
                                                            }
                                                        }
                                                    }
                                                    return;
                                                }
                                            }
                                        }
                                    }
                                    if ((i0_2 + 1u) < v0_0) {
                                        i0_2 += 1u;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uStageJointCtrl::draw(cDraw* pDraw) {
}

void uStageJointCtrl::setResource(s32 stageNo) {
    if (mpJointArea != nullptr) {
        mpJointArea->release();
        mpJointArea = nullptr;
    }
    MT_CHAR path[1024];
    snprintf(path, 1024ul, "scr\\st%04d\\etc\\st%04d", stageNo, stageNo);
    mpJointArea = static_cast<rStageJoint*>(sArchiveManager::getInstance()->createRes(rStageJoint::DTI, path, 1u, false));
}

bool uStageJointCtrl::calcJointArea(const MtVector3& pos, s32& outX, s32& outZ) {
    if (mpJointArea != nullptr) {
        if (mpJointArea->mParam.mStartX > pos.x) {
            outZ = 0;
            outX = 0;
            return false;
        } else {
            if (mpJointArea->mParam.mStartZ > pos.z) {
                outZ = 0;
                outX = 0;
                return false;
            } else {
                outX = static_cast<int>((pos.x - mpJointArea->mParam.mStartX) / mpJointArea->mParam.mDeltaX);
                outZ = static_cast<int>((pos.z - mpJointArea->mParam.mStartZ) / mpJointArea->mParam.mDeltaZ);
                return true;
            }
        }
    } else {
        return false;
    }
}

void uStageJointCtrl::removeJointMdlsOutsideLoadedArea(const MtStlVector<int, MtStlAllocator<int> >& loadedAreas) {
    u32 idx = 0;
    while (idx < mJointMdlAry.length()) {
        uStageJointMdl* pMdl = mJointMdlAry[idx];
        if (pMdl == nullptr) {
            mJointMdlAry.erase(idx);
            continue;
        }
        if (!pMdl->isSetResource()) {
            idx++;
            continue;
        }
        const s32 mdlAreaNo = pMdl->getAreaNo();
        bool mdlIsInLoadedArea = false;
        for (u32 i = 0; i < loadedAreas.size(); i++) {
            if (loadedAreas[i] == mdlAreaNo) {
                mdlIsInLoadedArea = true;
                break;
            }
        }
        if (!mdlIsInLoadedArea && !pMdl->isPersistentArea()) {
            pMdl->kill();
            mJointMdlAry.erase(idx);
            continue;
        }
        idx++;
    }
}

void uStageJointCtrl::addJointMdlsInsideLoadedArea(const MtStlVector<int, MtStlAllocator<int> >& loadedAreas, bool isBlocking) {
    for (u32 i = 0; i < loadedAreas.size(); i++) {
        s32 areaNo = loadedAreas[i];
        bool isNotYetSet = true;
        for (u32 i = 0; i < mJointMdlAry.length(); i++) {
            uStageJointMdl* pExistingMdl = mJointMdlAry[i];
            if (pExistingMdl && pExistingMdl->getAreaNo() == areaNo) {
                isNotYetSet = false;
                break;
            }
        }
        if (isNotYetSet) {
            uStageJointMdl* pNewMdl = new (16u) uStageJointMdl(this, areaNo, mpJointArea->getInfo(areaNo));
            if (pNewMdl) {
                sUnit::getInstance()->addBottom(LINE_5, pNewMdl, static_cast<u64>(0));
                mJointMdlAry.add(pNewMdl);
            }
        }
    }
}

MtStlVector<int, MtStlAllocator<int> > uStageJointCtrl::getJointAreaList(s32 areaX, s32 areaZ) {
    MtStlVector<s32, MtStlAllocator<int> > jointAreas;
    if (mpJointArea == nullptr) {
        return jointAreas;
    }
    if (areaX >= mpJointArea->getParam()->mAreaNumX || areaZ >= mpJointArea->getParam()->mAreaNumZ) {
        return jointAreas;
    }
    const s8 areaIdx = mpJointArea->getParam()->getAreaData(areaZ, areaX);
    if (areaIdx >= 0) {
        jointAreas.push_back(areaIdx);
        rStageJoint::Info* info = mpJointArea->getInfo(areaIdx);
        if (info != nullptr) {
            for (u32 i = 0; i < 16; i++) {
                if (info->mJoint[i] >= 0) {
                    jointAreas.push_back(info->mJoint[i]);
                }
            }
        }
    }
    return jointAreas;
}

s32 uStageJointCtrl::getInsideAreaNo(MtVector3& realPos) {
    if (mpJointArea != nullptr) {
        if (mpJointArea->mParam.mStartX > realPos.x) {
            return -1;
        } else {
            if (mpJointArea->mParam.mStartZ > realPos.z) {
                return -1;
            } else {
                return mpJointArea->mParam.getAreaData(static_cast<u32>(static_cast<int>((realPos.z - mpJointArea->mParam.mStartZ) / mpJointArea->mParam.mDeltaZ)), static_cast<u32>(static_cast<int>((realPos.x - mpJointArea->mParam.mStartX) / mpJointArea->mParam.mDeltaX)));
            }
        }
    } else {
        return -1;
    }
}

void uStageJointCtrl::kill() {
    cUnit::kill();
    u32 idx = 0;
    while (idx < mJointMdlAry.length()) {
        uStageJointMdl* pMdl = mJointMdlAry[idx];
        if (pMdl != nullptr) {
            pMdl->kill();
            mJointMdlAry.erase(idx);
        } else {
            idx++;
        }
    }
    mJointMdlAry.deleteAll(true);
    mpPersistentMdl = nullptr;
    if (mpJointArea != nullptr) {
        mpJointArea->release();
        mpJointArea = nullptr;
    }
    if (mpNaviMesh != nullptr) {
        mpNaviMesh->release();
        mpNaviMesh = nullptr;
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
        cSplitArc* pSplitArc = mSplitArcAry[idx];
        if (pSplitArc != nullptr) {
            mSplitArcAry.erase(idx);
        } else {
            idx++;
        }
    }
}

void uStageJointCtrl::updatePtr() {
    for (u32 i = 0; i < mJointMdlAry.length(); i++) {
        if (mJointMdlAry[i] != nullptr) {
            nDDOUtility::updateUnitPtr(&mJointMdlAry[i]);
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

bool uStageJointCtrl::isSetup() {
    if (!mIsSetup || mJointMdlAry.length() == 0) {
        return false;
    }
    for (u32 idx = 0; idx < mJointMdlAry.length(); idx++) {
        uStageJointMdl* pModel = mJointMdlAry[idx];
        if (pModel != nullptr && !pModel->isSetResource()) {
            return false;
        }
    }
    return true;
}

void uStageJointCtrl::sbcSetMatrix() {
    if (sArea::getInstance()->mpArea[2] == nullptr) {
        return;
    }
    for (u32 i = 0; i < mJointMdlAry.length(); i++) {
        uStageJointMdl* pMod = mJointMdlAry[i];
        if (pMod == nullptr || pMod->mSbcStatus != 2) {
            continue;
        }
        MtVector3 vec(MtVector3::Zero);
        if (sWorldOffset::getInstance()->getStatus() != 0) {
            vec.x += sWorldOffset::getInstance()->getWorldAbsoluteOffset().x;
            vec.z += sWorldOffset::getInstance()->getWorldAbsoluteOffset().z;
        }
        MtQuaternion quat(MtQuaternion::Identity);
        MtMatrix wmat(MtMatrix::Zero);
        wmat.setRotateQuaternion(quat);
        wmat.m[3] = MtVector4(vec, 1.0f);
        for (u32 j = 0; j < 3; j++) {
            if (pMod->getSbcHandleScr(j) != sCollision::INVALID_HANDLE) {
                sCollision::getInstance()->setMatrixAll(pMod->getSbcHandleScr(j), &wmat, true);
            }
            if (pMod->getSbcHandleEff(j) != sCollision::INVALID_HANDLE) {
                sCollision::getInstance()->setMatrixAll(pMod->getSbcHandleEff(j), &wmat, true);
            }
        }
    }
}

bool uStageJointCtrl::isSbc(s32 x, s32 z) {
    if (mpJointArea != nullptr) {
        s8 areaNo = mpJointArea->getParam()->getAreaData(z, x);
        if (areaNo >= 0) {
            return isSbc(areaNo);
        }
    }
    return false;
}

bool uStageJointCtrl::isSbc(s32 areaNo) {
    uStageJointMdl* pMdl;
    for (u32 i = 0; i < mJointMdlAry.length(); i++) {
        pMdl = mJointMdlAry[i];
        if (pMdl != nullptr && pMdl->mAreaNo == areaNo && pMdl->isSetResource()) {
            return true;
        }
    }
    return false;
}

cSplitBgm* uStageJointCtrl::getSplitBgmInfo() {
    if (mpJointArea != nullptr) {
        s8 areaNo = mpJointArea->mParam.getAreaData(static_cast<u32>(mNowZ), static_cast<u32>(mNowX));
        return static_cast<sSoundExt*>(sSound::getInstance())->getSplitAreaBgmInfo(areaNo);
    } else {
        return nullptr;
    }
}

cSplitBgm* uStageJointCtrl::getSplitBgmInfo(const MtVector3& targetPos) {
    if (mpJointArea != nullptr) {
        MtVector3 frame56(sWorldOffset::getInstance()->getRealPos(targetPos));
        if (mpJointArea != nullptr) {
            if (mpJointArea->mParam.mStartX > frame56.x) {
                return nullptr;
            } else {
                if (mpJointArea->mParam.mStartZ > frame56.z) {
                    return nullptr;
                } else {
                    s8 areaNo = mpJointArea->mParam.getAreaData(static_cast<u32>(static_cast<int>((frame56.z - mpJointArea->mParam.mStartZ) / mpJointArea->mParam.mDeltaZ)), static_cast<u32>(static_cast<int>((frame56.x - mpJointArea->mParam.mStartX) / mpJointArea->mParam.mDeltaX)));
                    return static_cast<sSoundExt*>(sSound::getInstance())->getSplitAreaBgmInfo(areaNo);
                }
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

bool uStageJointCtrl::checkPlayerRange(s32 x, s32 z) {
    MtVector3 plPos = getMyPlayerPos();
    plPos = sWorldOffset::getInstance()->getRealPos(plPos);
    return checkPlayerRangePos(x, z, plPos);
}

bool uStageJointCtrl::checkPlayerRangePos(s32 x, s32 z, MtVector3& pos) const {
    const MtVector3 offset(mSplitData.mLengthX * 0.5f, 0.0f, mSplitData.mLengthZ * 0.5f);
    const MtVector3 split = sWorldOffset::getInstance()->getRealOffset(x, z);
    const MtVector3 splitCenter = split + offset;
    f32 enableLength = mSplitData.mLengthX * 1.25f;
    const MtVector3 plXZPos(pos.x, 0.0f, pos.z);
    const MtVector3 plPos = plXZPos.normalize();
    const MtVector3 splitPos = splitCenter.normalize();
    const MtVector3 baseVector(0.0f, 0.0f, 1.0f);
    MtVector3 ar = plPos - splitPos;
    MtVector3 subvec = ar.normalize();
    f32 tc = subvec.innerProduct(baseVector);
    f32 rad_atc = nDDOMath::dd_acos(tc);
    rad_atc *= 2.0f;
    f32 ts = fabs(sinf(rad_atc));
    f32 Compensation = mSplitData.mLengthX * 1.41421354f - mSplitData.mLengthX;
    f32 ex = ts * Compensation;
    enableLength += ex;
    f32 length = nDDOMath::getLengthXZ(splitCenter, pos);
    return length < enableLength;
}

void uStageJointCtrl::setBlockArcLoad(s32 stageNo, MtVector3& plPos) {
    s32 nowX = 0;
    s32 nowZ = 0;
    s32 x;
    s32 z;
    s32 xmin;
    s32 xmax;
    s32 zmin;
    s32 zmax;
    calcJointArea(plPos, nowX, nowZ);
    calcEnableSplitAreaRange(nowX, nowZ, xmin, xmax, zmin, zmax);
    for (x = xmin; x <= xmax; x++) {
        if (zmin > zmax) {
            continue;
        }
        for (z = zmin; z <= zmax; z++) {
            if (checkPlayerRangePos(x, z, plPos)) {
                cSplitArc* pSplitArc = new (16u) cSplitArc;
                if (pSplitArc != nullptr) {
                    pSplitArc->setArcTicket(stageNo, x, z, nullptr, -1);
                    mSplitArcAry.add(pSplitArc);
                }
            }
        }
    }
}

bool uStageJointCtrl::isBlockArcLoadOk() {
    for (u32 i = 0; i < mSplitArcAry.length(); i++) {
        cSplitArc* pSplitArc = mSplitArcAry[i];
        if (pSplitArc != nullptr && pSplitArc->mArcTicket != sArchiveManager::INVALID_TICKET && !sArchiveManager::getInstance()->isTicketLoadFinish(pSplitArc->mArcTicket)) {
            return false;
        }
    }
    return true;
}

uSoundOcclusion* uStageJointCtrl::getSoundOcclusion() {
    if (mpJointArea != nullptr) {
        const s8 areaNo = mpJointArea->getParam()->getAreaData(mNowZ, mNowX);
        for (u32 i = 0; i < mJointMdlAry.length(); i++) {
            uStageJointMdl* pMdl = mJointMdlAry[i];
            if (pMdl != nullptr && pMdl->isEnable() && pMdl->mAreaNo == areaNo) {
                return pMdl->getSoundOcclusion();
            }
        }
    }
    return nullptr;
}

void uStageJointCtrl::stopMoveUnitLight(bool sleep) {
    if (mJointMdlAry.mLength != 0) {
        u32 v0_0 = mJointMdlAry.mLength;
        unsigned int i0_9 = 0;
        unsigned int i1_3;
        u32 v4_0;
        for (;;) {
            if (mJointMdlAry.getBuffer()[static_cast<int>(i0_9)] == nullptr) {
                v4_0 = v0_0;
            } else {
                uScheduler* pSchdl = static_cast<uStageJointMdl*>(mJointMdlAry.getBuffer()[static_cast<int>(i0_9)])->getLightSdl();
                if (pSchdl == nullptr) {
                    v4_0 = v0_0;
                } else {
                    if (pSchdl->getUnitNum() != 0) {
                        i1_3 = 0;
                        for (;;) {
                            cUnit* t0 = pSchdl->getUnit(i1_3);
                            if (t0 != nullptr) {
                                if (t0->isEnable()) {
                                    if (sleep) {
                                        sUnit::getInstance()->setUnitGroup(t0, 55u);
                                    } else {
                                        sUnit::getInstance()->removeUnitGroup(t0, 55u);
                                    }
                                }
                            }
                            if ((i1_3 + 1u) < pSchdl->getUnitNum()) {
                                i1_3 += 1u;
                            } else {
                                break;
                            }
                        }
                    }
                    v4_0 = mJointMdlAry.mLength;
                }
            }
            if ((i0_9 + 1u) < v4_0) {
                v0_0 = v4_0;
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
}

void uStageJointCtrl::releaseAllMdlInstancing() {
    const u32 mdlCount = mJointMdlAry.length();
    for (u32 i = 0; i < mdlCount; i++) {
        uStageJointMdl* pMdl = mJointMdlAry.at(i);
        if (pMdl != nullptr) {
            pMdl->releaseInstancing();
        }
    }
}

const MtDTI& uStageJointMdl::getDTI() const {
    return uStageJointMdl::DTI;
}

const MtDTI& uStageJointCtrl::getDTI() const {
    return uStageJointCtrl::DTI;
}

inline uStageJointMdl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageJointMdl::MyDTI uStageJointMdl::DTI("uStageJointMdl", &::uCoord::DTI, 752ul, 0u, 0u);

inline uStageJointCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageJointCtrl::MyDTI uStageJointCtrl::DTI("uStageJointCtrl", &::cUnit::DTI, 256ul, 0u, 0u);

template MtTypedArray<uStageJointMdl>::~MtTypedArray();

#ifdef _CPPLIB_VER
template void std::vector<int, MtStlAllocator<int> >::_Reserve(long unsigned int);
#endif

#ifdef _CPPLIB_VER
template void std::vector<uStageJointMdl::TileCoordAndDirection, MtStlAllocator<uStageJointMdl::TileCoordAndDirection> >::_Reserve(long unsigned int);
#endif

#ifdef _CPPLIB_VER
template void std::vector<uStageJointMdl::TileCoordAndDirection, MtStlAllocator<uStageJointMdl::TileCoordAndDirection> >::_Xlen() const;
#endif
