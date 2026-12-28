// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cEfcMotSync.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cpMotionHistory.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cEfcMotSync::SyncManageFactor::MyDTI::newInstance() const {
    return new (16u) cEfcMotSync::SyncManageFactor;
}

void cEfcMotSync::SyncManageFactor::createProperty(MtPropertyList& s) {
}

MtObject* cEfcMotSync::MyDTI::newInstance() const {
    return new (16u) cEfcMotSync;
}

void* cEfcMotSync::operator new(size_t sz, u32 align) {
    return cEfcMotSync::getAllocator()->memAlloc(sz, align, cEfcMotSync::DTI.getID());
}

cEfcMotSync::cEfcMotSync() {
    mpSyncManageList = nullptr;
    mSyncManageNum = 0;
}

cEfcMotSync::~cEfcMotSync() {
    if (mpSyncManageList != nullptr) {
        delete[] mpSyncManageList;
        mpSyncManageList = nullptr;
    }
    mSyncManageNum = 0;
}

void cEfcMotSync::setupFromProv(rEffectProvider* pEPV) {
    if (pEPV == nullptr) {
        return;
    }
    
    rEffectProvider::INFO_EFFECT* pEfcInfo = pEPV->getEffectInfo();
    clear();
    u32 num = 0;
    u32 motSyncNum = pEfcInfo->getMotSyncListNum();
    for (u32 i = 0; i < motSyncNum; i++) {
        rEffectProvider::EffectMotSyncParam* pSyncParam = pEfcInfo->getMotSyncList(i);
        if (pSyncParam != nullptr) {
            num++;
        }
    }
    if (num == 0) {
        return;
    }
    mpSyncManageList = new (16u) SyncManageFactor[num];
    u32 index = 0;
    for (u32 i = 0; i < motSyncNum; i++) {
        rEffectProvider::EffectMotSyncParam* pSyncParam = pEfcInfo->getMotSyncList(i);
        if (pSyncParam != nullptr) {
            SyncManageFactor* pFactor = &mpSyncManageList[index];
            if (pFactor != nullptr) {
                pFactor->setMotionNo(pSyncParam->getMotionNo());
                pFactor->setBlendIndex(pSyncParam->getBlendIndex());
                pFactor->setStartFrame(pSyncParam->getStartFrame(), pSyncParam->getInterval());
                pFactor->setEndFrame(pSyncParam->getEndFrame());
                pFactor->setLeaveFlag(pSyncParam->getLeaveFlag());
                pFactor->setSetOnceFlag(pSyncParam->getSetOnceFlag());
                pFactor->setEfcIndexNo(pSyncParam->getEfcIndexNo());
                pFactor->setEfcElementNo(pSyncParam->getEfcElementNo());
                pFactor->setResource(pEPV);
                rEffectProvider::EffectParam* eftParam = pEfcInfo->getEffectElement(pSyncParam->getEfcIndexNo(), pSyncParam->getEfcElementNo())->getEffectParam();
                u32 relationFlag = eftParam->getParentRelationFlag();
                pFactor->setFreeScaleFlag((relationFlag & rEffectProvider::EFC_PRF_SCALE) == 0);
                pFactor->setFreeOffsetFlag((relationFlag & rEffectProvider::EFC_PRF_OFFSET) == 0);
                pFactor->setFreeSpeedFlag((relationFlag & rEffectProvider::EFC_PRF_SPEED) == 0);
            }
            index++;
        }
    }
    mSyncManageNum = num;
}

void cEfcMotSync::moveSync(uDDOModel* pChar) {
    if (pChar == nullptr) {
        return;
    }
    u32 syncMngrNum = mSyncManageNum;
    if (syncMngrNum == 0) {
        return;
    }
    u32 motBlendNum = pChar->getBlendNum();
    if (motBlendNum == 0) {
        return;
    }
    
    u32 historyStartNo;
    u32 historyNum;
    cpMotionHistory* pMotionHistory = pChar->mpMotionHistory;
    if (pMotionHistory == nullptr) {
        historyStartNo = 0xff;
        historyNum = 0;
    } else if (pMotionHistory->isSetHistory()) {
        historyStartNo = pMotionHistory->getHistoryMotTypeStartNo();
        historyNum = pMotionHistory->getHistoryMotTypeNum();
    } else {
        historyNum = 0;
        historyStartNo = 0xff;
    }
    
    for (u32 blendCnt = 0; blendCnt < (motBlendNum < 8 ? motBlendNum : 8); blendCnt++) {
        uModel::Motion* pMotion = &pChar->mMotion[blendCnt];
        const u32 MotionNo = pMotion->getMotionNo();
        if (blendCnt >= historyStartNo && historyNum != 0 && blendCnt < historyStartNo + historyNum) {
            continue;
        }
        for (u32 syncCnt = 0; syncCnt < syncMngrNum; syncCnt++) {
            if (mpSyncManageList == nullptr) {
                continue;
            }
            cEfcMotSync::SyncManageFactor* pFactor = &mpSyncManageList[syncCnt];
            const u32 blendIndex = pFactor->getBlendIndex();
            if (blendIndex != 0xff && blendIndex != blendCnt) {
                continue;
            }
            if (MotionNo == pFactor->getMotionNo()) {
                if (pMotion->getFrame() < pFactor->getOldFrame(blendCnt)
                    && pFactor->getStartFrame() >= pMotion->getLoopFrame()
                    && !pFactor->getSetOnceFlag()) {
                    pFactor->setSetFlag(0, blendCnt);
                    pFactor->resetStartFrameEx();
                }
    
                bool isSet = false;
                if (pFactor->getSetFlag(blendCnt) == 0) {
                    if (pMotion->getFrame() >= pFactor->getStartFrame()) {
                        pFactor->resetStartFrameEx();
                        isSet = true;
                    }
                }
                if (pFactor->getInterval() > 0.0f) {
                    if ((pFactor->getEndFrame() == 0.0f || pFactor->getEndFrame() > pFactor->getStartFrameEx())
                        && pMotion->getFrame() >= pFactor->getStartFrameEx()) {
                        pFactor->updateStartFrameEx();
                        isSet = true;
                    }
                }
                if (isSet) {
                    pFactor->setSetFlag(1, blendCnt);
                    sEffectExt::EfcParam efcParam;
                    efcParam.setParent(pChar, -1);
                    u32 optionFlag = 0;
                    if (!pFactor->getFreeSpeedFlag()) {
                        optionFlag |= sEffectExt::EfcParam::EFC_OPTION_PARENT_SPEED;
                    }
                    if (!pFactor->getFreeScaleFlag()) {
                        optionFlag |= sEffectExt::EfcParam::EFC_OPTION_PARENT_SCALE;
                    }
                    if (!pFactor->getFreeOffsetFlag()) {
                        optionFlag |= sEffectExt::EfcParam::EFC_OPTION_PARENT_SCALE_OFFSET;
                    }
                    optionFlag |= sEffectExt::EfcParam::EFC_OPTION_EVENT_OFF;
                    efcParam.setOptionFlag(optionFlag);
    
                    efcParam.setMotSyncFlag(true);
                    efcParam.setMotSyncStartFrame(pFactor->getStartFrame());
                    efcParam.setMotSyncMotionNo(pFactor->getMotionNo());
                    efcParam.setMotSyncBlendIndex(blendCnt);
                    efcParam.setMotSyncEndFrame(pFactor->getEndFrame());
                    efcParam.setMotSyncLeaveFlag(pFactor->getLeaveFlag());
                    efcParam.setMotSyncFreeSpeedFlag(pFactor->getFreeSpeedFlag());
    
                    static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
                        pFactor->getResource(),
                        pFactor->getEfcIndexNo(),
                        pFactor->getEfcElementNo(),
                        efcParam,
                        pChar);
                }
                pFactor->setOldFrame(pMotion->getFrame(), blendCnt);
            } else {
                pFactor->setSetFlag(0, blendCnt);
                pFactor->setOldFrame(-1.0f, blendCnt);
            }
        }
    }
}

const MtDTI& cEfcMotSync::SyncManageFactor::getDTI() const {
    return cEfcMotSync::SyncManageFactor::DTI;
}

const MtDTI& cEfcMotSync::getDTI() const {
    return cEfcMotSync::DTI;
}

inline cEfcMotSync::SyncManageFactor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEfcMotSync::SyncManageFactor::MyDTI cEfcMotSync::SyncManageFactor::DTI("cEfcMotSync::SyncManageFactor", &::MtObject::DTI, 128ul, 0u, 0u);

inline cEfcMotSync::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEfcMotSync::MyDTI cEfcMotSync::DTI("cEfcMotSync", &::MtObject::DTI, 24ul, 0u, 0u);

