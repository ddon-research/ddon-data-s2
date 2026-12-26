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

const MtDTI& uStageFieldCtrl::getDTI() const {
    return uStageFieldCtrl::DTI;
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

__attribute__((weak)) void uStageFieldCtrl::move() {
    DDON_STUB("uStageFieldCtrl::move")
    /* stub */
}

void uStageFieldCtrl::draw(cDraw* pDraw) {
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

__attribute__((weak)) void uStageFieldCtrl::sbcSetMatrix() {
    DDON_STUB("uStageFieldCtrl::sbcSetMatrix")
    /* stub */
}

__attribute__((weak)) void uStageFieldCtrl::setBlockArcLoad(s32 stageNo, MtVector3& plPos) {
    DDON_STUB("uStageFieldCtrl::setBlockArcLoad")
    /* stub */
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

__attribute__((weak)) void uStageFieldCtrl::updateXZ() {
    DDON_STUB("uStageFieldCtrl::updateXZ")
    /* stub */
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

__attribute__((weak)) bool uStageFieldCtrl::updateLot(bool isBlocking, bool update) {
    DDON_STUB("uStageFieldCtrl::updateLot")
    return {};
}

__attribute__((weak)) bool uStageFieldCtrl::updateArc(bool isBlocking, bool update) {
    DDON_STUB("uStageFieldCtrl::updateArc")
    return {};
}

inline uStageFieldCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uStageFieldCtrl::MyDTI uStageFieldCtrl::DTI("uStageFieldCtrl", &::cUnit::DTI, 192ul, 0u, 0u);

alignas(4) unsigned char uStageFieldCtrl_mSplitDataTbl_bytes[48] __asm__("_ZN15uStageFieldCtrl13mSplitDataTblE") = {0x6e, 0x00, 0x00, 0x00, 0x00, 0x50, 0x43, 0xc7, 0x00, 0x40, 0x9c, 0xc7, 0x0a, 0x00, 0x0a, 0x00, 0x00, 0x40, 0x1c, 0x46, 0x00, 0x40, 0x1c, 0x46, 0x78, 0x00, 0x00, 0x00, 0x00, 0x24, 0x74, 0xc8, 0x00, 0x50, 0x43, 0xc8, 0x32, 0x00, 0x2d, 0x00, 0x00, 0x40, 0x1c, 0x46, 0x00, 0x40, 0x1c, 0x46};

MtObject* uStageFieldCtrl::MyDTI::newInstance() const {
    return new (16u) uStageFieldCtrl;
}

template MtTypedArray<cSplitArc>::~MtTypedArray();

template MtTypedArray<cSplitLot>::~MtTypedArray();

