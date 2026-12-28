// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "uStageField.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "../../XFramework/cDraw.h"
#include "cSplitBase.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "nStage.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sCollision.h"
#include "sContextManager.h"
#include "sGame.h"
#include "sPlayerManager.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uLightExt.h"
#include "uPlayer.h"
#include "../../XFramework/uScheduler.h"
#include "uScrModel.h"
#include "uSkyWaterModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uStageFieldCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageFieldCtrl::MyDTI uStageFieldCtrl::DTI("uStageFieldCtrl", &::cUnit::DTI, 192ul, 0u, 0u);

alignas(4) unsigned char uStageFieldCtrl_mSplitDataTbl_bytes[48] __asm__("_ZN15uStageFieldCtrl13mSplitDataTblE") = {0x6e, 0x00, 0x00, 0x00, 0x00, 0x50, 0x43, 0xc7, 0x00, 0x40, 0x9c, 0xc7, 0x0a, 0x00, 0x0a, 0x00, 0x00, 0x40, 0x1c, 0x46, 0x00, 0x40, 0x1c, 0x46, 0x78, 0x00, 0x00, 0x00, 0x00, 0x24, 0x74, 0xc8, 0x00, 0x50, 0x43, 0xc8, 0x32, 0x00, 0x2d, 0x00, 0x00, 0x40, 0x1c, 0x46, 0x00, 0x40, 0x1c, 0x46};

MtObject* uStageFieldCtrl::MyDTI::newInstance() const {
    return new (16u) uStageFieldCtrl;
}

void* uStageFieldCtrl::operator new(size_t sz, u32 align) {
    return uStageFieldCtrl::getAllocator()->memAlloc(sz, align, uStageFieldCtrl::DTI.getID());
}

uStageFieldCtrl::uStageFieldCtrl() : mIsSetup(false), mIsSetupOffsetModel(false), mIsSetupOffsetLight(false) {
    mOldZ = -1;
    mNowZ = -1;
    mOldX = -1;
    mAreaNo = -1;
    mNowX = -1;
    mSplitData.mStageNo = 100;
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

void uStageFieldCtrl::setup() {
    this->cUnit::setup();
    if (updateLot(true, false)) {
        if (mSplitLotAry.mLength != 0) {
            u32 v0_0 = mSplitLotAry.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mSplitLotAry.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<cSplitLot*>(mSplitLotAry.getBuffer()[static_cast<int>(i0_3)])->setLotResource();
                    v1_0 = mSplitLotAry.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
    if ((t0 & 18439u) == 18434) {
        callbackChangeVisibleTrueToFalse();
    }
}

bool uStageFieldCtrl::updateLot(bool isBlocking, bool update) {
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
                if (pSplitLot != nullptr) {
                    if (pSplitLot->getX() == x && pSplitLot->getZ() == z) {
                        setEnable = false;
                        break;
                    }
                }
            }
            if (setEnable) {
                setEnable = isBlockArcLoadOk(x, z);
                if (setEnable && mIsSetup) {
                    setEnable = checkPlayerRange(x, z);
                }
            }
            if (setEnable) {
                pSplitLot = new (16u) cSplitLot();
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
    
    return ans;
}

void uStageFieldCtrl::move() {
    updateXZ();
    bool update = false;
    updateArc(false, update);
    updateLot(true, update);
    if (!mIsSetupOffsetModel) {
        uScheduler* pMdlSchdl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getScrSchdl();
        if (pMdlSchdl && pMdlSchdl->getUnitNum()) {
            u32 num = 0;
            MtVector3 ofsPos(MtVector3::Zero);
            if (sWorldOffset::getInstance()->getStatus() == sWorldOffset::ST_MOVE) {
                ofsPos = sWorldOffset::getInstance()->getWorldAbsoluteOffset();
            }
            for (u32 i = 0; i < pMdlSchdl->getUnitNum(); i++) {
                cUnit* punit = pMdlSchdl->getUnit(i);
                if (punit && punit->isEnable()) {
                    if (punit->isKindOf(uScrModel::DTI)) {
                        static_cast<uScrModel*>(punit)->setOffsetPos(ofsPos);
                    } else if (punit->isKindOf(uScrBaseModel::DTI)) {
                        static_cast<uScrBaseModel*>(punit)->setOffsetPos(ofsPos);
                    } else if (punit->isKindOf(uSkyWaterModel::DTI)) {
                        static_cast<uSkyWaterModel*>(punit)->setOffsetPos(ofsPos);
                    }
                    num++;
                }
            }
            if (num == pMdlSchdl->getUnitNum()) {
                pMdlSchdl->setMove(false);
                pMdlSchdl->setPause(true);
                mIsSetupOffsetModel = true;
            }
        }
    }
    if (!mIsSetupOffsetLight) {
        uScheduler* pLightSchdl = static_cast<aStage*>(sArea::getInstance()->getArea(2))->getLightSchdl();
        if (pLightSchdl && pLightSchdl->getUnitNum()) {
            if (pLightSchdl->getUnitNum()) {
                u32 num = 0;
                for (u32 i = 0; i < pLightSchdl->getUnitNum(); i++) {
                    cUnit* punit = pLightSchdl->getUnit(i);
                    if (punit && punit->isEnable()) {
                        if (punit->isKindOf(uPointLightExt::DTI)) {
                            static_cast<uPointLightExt*>(punit)->setEnableSchedulerWorldOffset(true);
                        } else if (punit->isKindOf(uSpotLightExt::DTI)) {
                            static_cast<uSpotLightExt*>(punit)->setEnableSchedulerWorldOffset(true);
                        }
                        num++;
                    }
                }
                if (num == pLightSchdl->getUnitNum()) {
                    mIsSetupOffsetLight = true;
                }
            }
        }
    }
    mIsSetup = true;
}

void uStageFieldCtrl::updateXZ() {
    mOldX = mNowX;
    mOldZ = mNowZ;
    if (sWorldOffset::getInstance()->isWorldOffset()) {
        mNowX = sWorldOffset::getInstance()->getX();
        mNowZ = sWorldOffset::getInstance()->getZ();
        return;
    }
    MtVector3 pos = getMyPlayerPos();
    calcFieldArea(pos, mNowX, mNowZ);
}

bool uStageFieldCtrl::updateArc(bool isBlocking, bool update) {
    bool ans = false;
    s32 x;
    s32 z;
    s32 xmin;
    s32 xmax;
    s32 zmin;
    s32 zmax;
    cSplitArc* pSplitArc;
    calcEnableSplitAreaRange(mNowX, mNowZ, xmin, xmax, zmin, zmax);
    u32 idx = 0;
    while (idx < mSplitArcAry.length()) {
        pSplitArc = mSplitArcAry[idx];
        if (pSplitArc != nullptr) {
            bool outside = false;
            x = pSplitArc->getX();
            z = pSplitArc->getZ();
            if (x < xmin || x > xmax || z < zmin || z > zmax) {
                outside = true;
            } else if (!checkPlayerRange(x, z)) {
                outside = true;
            }
            if (outside) {
                mSplitArcAry.erase(idx);
                continue;
            }
        }
        idx++;
    }
    for (x = xmin; x <= xmax; x++) {
        for (z = zmin; z <= zmax; z++) {
            bool setEnable = true;
            for (u32 i = 0; i < mSplitArcAry.length(); i++) {
                pSplitArc = mSplitArcAry[i];
                if (pSplitArc != nullptr && pSplitArc->getX() == x && pSplitArc->getZ() == z) {
                    setEnable = false;
                    break;
                }
            }
            if (setEnable && mIsSetup) {
                setEnable = checkPlayerRange(x, z);
            }
            if (setEnable) {
                pSplitArc = new (16u) cSplitArc;
                if (pSplitArc != nullptr) {
                    pSplitArc->setArcTicket(sGame::getInstance()->getStageNo(), x, z, nullptr, -1);
                    mSplitArcAry.add(pSplitArc);
                }
            }
        }
    }
    return ans;
}

void uStageFieldCtrl::draw(cDraw* pDraw) {
}

void uStageFieldCtrl::initSplitData(s32 stageNo) {
    // Approximate from the ELF
    u32 i = 0;
    const stStageSplitData* p1 = uStageFieldCtrl::mSplitDataTbl;
    do {
        if (p1 != nullptr) {
            if (stageNo >= p1->mStageNo) {
                if (stageNo < (p1->mStageNo + 10)) {
                    mSplitData.mStageNo = stageNo;
                    mSplitData.mStartPosX = uStageFieldCtrl::mSplitDataTbl[i].mStartPosX;
                    mSplitData.mStartPosZ = uStageFieldCtrl::mSplitDataTbl[i].mStartPosZ;
                    mSplitData.mSplitNumX = uStageFieldCtrl::mSplitDataTbl[i].mSplitNumX;
                    mSplitData.mSplitNumZ = uStageFieldCtrl::mSplitDataTbl[i].mSplitNumZ;
                    mSplitData.mLengthX = uStageFieldCtrl::mSplitDataTbl[i].mLengthX;
                    mSplitData.mLengthZ = uStageFieldCtrl::mSplitDataTbl[i].mLengthZ;
                    return;
                }
            }
        }
        i += 1u;
        p1 += static_cast<int>(1);
    } while (i <= 1u);
}

bool uStageFieldCtrl::calcFieldArea(const MtVector3& pos, s32& outX, s32& outZ) {
    if (mSplitData.mStartPosX > pos.x) {
        outZ = 0;
        outX = 0;
        return false;
    } else {
        if (mSplitData.mStartPosZ > pos.z) {
            outZ = 0;
            outX = 0;
            return false;
        } else {
            outX = static_cast<int>((pos.x - mSplitData.mStartPosX) / mSplitData.mLengthX);
            outZ = static_cast<int>((pos.z - mSplitData.mStartPosZ) / mSplitData.mLengthZ);
            return true;
        }
    }
}

void uStageFieldCtrl::kill() {
    cUnit::kill();
    u32 idx = 0;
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

void uStageFieldCtrl::updatePtr() {
    u32 idx = 0;
    if (mSplitLotAry.mLength != 0) {
        do {
            if (mSplitLotAry.getBuffer()[static_cast<int>(idx)] != nullptr) {
                static_cast<cSplitLot*>(mSplitLotAry.getBuffer()[static_cast<int>(idx)])->updatePtr();
            }
            idx += 1u;
        } while (idx < mSplitLotAry.mLength);
    }
}

void uStageFieldCtrl::sbcSetMatrix() {
    if (sArea::getInstance()->getArea(2) == nullptr) {
        return;
    }
    MtVector3 vec(MtVector3::Zero);
    if (sWorldOffset::getInstance()->getStatus() != sWorldOffset::ST_NONE) {
        vec.x += sWorldOffset::getInstance()->getWorldAbsoluteOffset().x;
        vec.z += sWorldOffset::getInstance()->getWorldAbsoluteOffset().z;
    }
    MtQuaternion quat(MtQuaternion::Identity);
    MtMatrix wmat(MtMatrix::Zero);
    wmat.setRotateQuaternion(quat);
    wmat.m[3] = MtVector4(vec, 1.0f);
    for (u32 j = 0; j < 3; ++j) {
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getScrSbcHandle(j) != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->setMatrixAll(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getScrSbcHandle(j), &wmat, true);
        }
        if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->getEffSbcHandle(j) != sCollision::INVALID_HANDLE) {
            sCollision::getInstance()->setMatrixAll(static_cast<aStage*>(sArea::getInstance()->getArea(2))->getEffSbcHandle(j), &wmat, true);
        }
    }
}

bool uStageFieldCtrl::checkPlayerRange(s32 x, s32 z) {
    MtVector3 plPos = getMyPlayerPos();
    plPos = sWorldOffset::getInstance()->getRealPos(plPos);
    return checkPlayerRangePos(x, z, plPos);
}

bool uStageFieldCtrl::checkPlayerRangePos(s32 x, s32 z, MtVector3& pos) const {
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

void uStageFieldCtrl::setBlockArcLoad(s32 stageNo, MtVector3& plPos) {
    s32 nowX;
    s32 nowZ;
    s32 x;
    s32 z;
    s32 xmin;
    s32 xmax;
    s32 zmin;
    s32 zmax;
    calcFieldArea(plPos, nowX, nowZ);
    calcEnableSplitAreaRange(nowX, nowZ, xmin, xmax, zmin, zmax);
    for (x = xmin; x <= xmax; x++) {
        for (z = zmin; z <= zmax; z++) {
            if (checkPlayerRangePos(x, z, plPos)) {
                cSplitArc* pSplitArc = new (16u) cSplitArc();
                if (pSplitArc != nullptr) {
                    pSplitArc->setArcTicket(stageNo, x, z, nullptr, -1);
                    mSplitArcAry.add(pSplitArc);
                }
            }
        }
    }
}

bool uStageFieldCtrl::isBlockArcLoadOk() {
    for (u32 i = 0; i < mSplitArcAry.length(); i++) {
        cSplitArc* pSplitArc = mSplitArcAry[i];
        if (pSplitArc != nullptr && pSplitArc->mArcTicket != sArchiveManager::INVALID_TICKET && !sArchiveManager::getInstance()->isTicketLoadFinish(pSplitArc->mArcTicket)) {
            return false;
        }
    }
    return true;
}

const MtDTI& uStageFieldCtrl::getDTI() const {
    return uStageFieldCtrl::DTI;
}

template MtTypedArray<cSplitArc>::~MtTypedArray();

template MtTypedArray<cSplitLot>::~MtTypedArray();

