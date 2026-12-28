// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpVibration.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rVibration.h"
#include "sArchiveManager.h"
#include "sInputManager.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sVibration.h"
#include "sVibrationExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpVibration::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpVibration::MyDTI cpVibration::DTI("cpVibration", &::cpComponent::DTI, 152ul, 0u, 0u);

MtObject* cpVibration::MyDTI::newInstance() const {
    return new (16u) cpVibration;
}

void* cpVibration::operator new(size_t sz, u32 align) {
    return cpVibration::getAllocator()->memAlloc(sz, align, cpVibration::DTI.getID());
}

cpVibration::cpVibration() {
    mIsSeqCtrl = false;
    mpSeqCtrlModel = nullptr;
    mpViewModel = nullptr;
    mpOwnerModel = nullptr;
    mSeqPage = 2;
    mSeqVibReqType = 0;
    mSeqNoFlag = 0x3800000;
    mprVibration[3] = nullptr;
    mprVibration[2] = nullptr;
    mprVibration[1] = nullptr;
    mprVibration[0] = nullptr;
    mPriority = 255;
}

cpVibration::~cpVibration() {
    if (mprVibration[0] != nullptr) {
        mprVibration[0]->cResource::release();
        mprVibration[0] = nullptr;
    }
    if (mprVibration[1] != nullptr) {
        mprVibration[1]->cResource::release();
        mprVibration[1] = nullptr;
    }
    if (mprVibration[2] != nullptr) {
        mprVibration[2]->cResource::release();
        mprVibration[2] = nullptr;
    }
    if (mprVibration[3] == nullptr) {
        return;
    }
    mprVibration[3]->cResource::release();
    mprVibration[3] = nullptr;
}

void cpVibration::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpOwnerModel == nullptr) {
        return;
    }
    if (mpOwnerModel->isEnable()) {
        return;
    }
    mpOwnerModel = nullptr;
}

void cpVibration::setVibration(rVibration* pVibration, u32 ResType) {
    if (ResType <= 3u) {
        if (mprVibration[ResType] != nullptr) {
            mprVibration[ResType]->cResource::release();
            mprVibration[ResType] = nullptr;
        }
        if (pVibration != nullptr) {
            mprVibration[ResType] = pVibration;
            pVibration->addRef();
        }
    }
}

void cpVibration::setVibrationByArc(ARC_TAGID ArchiveTagId, s32 SearchId, u32 ResType) {
    if (ResType <= 3u) {
        if (mprVibration[ResType] != nullptr) {
            mprVibration[ResType]->cResource::release();
            mprVibration[ResType] = nullptr;
            cResource* t0 = sArchiveManager::getInstance()->createRes(ArchiveTagId, static_cast<ARC_SEARCHID>(SearchId), 1u, false);
            if (t0 != nullptr) {
                if (mprVibration[ResType] != nullptr) {
                    mprVibration[ResType]->cResource::release();
                    mprVibration[ResType] = nullptr;
                }
                mprVibration[ResType] = static_cast<rVibration*>(t0);
                t0->addRef();
                t0->release();
            }
        } else {
            cResource* t0 = sArchiveManager::getInstance()->createRes(ArchiveTagId, static_cast<ARC_SEARCHID>(SearchId), 1u, false);
            if (t0 != nullptr) {
                if (mprVibration[ResType] != nullptr) {
                    mprVibration[ResType]->cResource::release();
                    mprVibration[ResType] = nullptr;
                }
                mprVibration[ResType] = static_cast<rVibration*>(t0);
                t0->addRef();
                t0->release();
            }
        }
    }
}

void cpVibration::reqVibration(u32 ResType, u32 ListNo, u32 Priority) {
    if (sVibration::getInstance() == nullptr) {
        return;
    }
    
    sSavedata* t1 = sSavedata::getInstance();
    if (t1 != nullptr && !static_cast<sSavedataExt*>(t1)->getStorageData().mOptionSys.mPadVibration) {
        return;
    }
    
    if (sInputManager::getInstance()->getInputMode() != 0u) {
        return;
    }
    if (ResType >= RESOURCE_TYPE_NUM || mprVibration[ResType] == nullptr) {
        return;
    }
    
    alignas(sVibration::VibFlag) u8 t2[sizeof(sVibration::VibFlag)];
    // workaround
    (sVibration::getInstance()->*reinterpret_cast<s32 (sVibration::*)(u32, u32, sVibration::VibFlag&, rVibration*)>(
        static_cast<s32 (sVibration::*)(u32, u32, sVibration::VibFlag, rVibration*)>(&sVibration::reqVib)))(
        ListNo, Priority, *::new (t2) sVibration::VibFlag(sVibrationExt::getGamePadVibFlag()), mprVibration[ResType]);
}

void cpVibration::reqVibrationDistance(u32 ResType, u32 ListNo, u32 Priority) {
    if (sVibration::getInstance() == nullptr) {
        return;
    }
    if (sSavedata::getInstance() != nullptr) {
        if (!static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mPadVibration) {
            return;
        }
    }
    if (sInputManager::getInstance()->getInputMode() != 0) {
        return;
    }
    if (ResType >= RESOURCE_TYPE_NUM) {
        return;
    }
    if (mprVibration[ResType] == nullptr) {
        return;
    }
    if (mpOwnerModel == nullptr) {
        return;
    }
    sVibration* t0 = sVibration::getInstance();
    const MtVector3& t1 = mpOwnerModel->getWorldPos();
    alignas(sVibration::VibFlag) u8 t2[sizeof(sVibration::VibFlag)];
    // workaround
    (t0->*reinterpret_cast<s32 (sVibration::*)(u32, u32, const MtVector3&, uCoord*, s32, sVibration::VibFlag&, rVibration*)>(
        static_cast<s32 (sVibration::*)(u32, u32, const MtVector3&, uCoord*, s32, sVibration::VibFlag, rVibration*)>(&sVibration::reqVib)))(
        ListNo, Priority, t1, mpViewModel, -1, *::new (t2) sVibration::VibFlag(sVibrationExt::getGamePadVibFlag()), mprVibration[ResType]);
}

void cpVibration::reqVibrationPos(u32 ResType, u32 ListNo, const MtVector3& pos, u32 Priority) {
    if (sVibration::getInstance() == nullptr) {
        return;
    }
    if (sSavedata::getInstance() != nullptr) {
        if (!static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mPadVibration) {
            return;
        }
    }
    if (sInputManager::getInstance()->getInputMode() != 0) {
        return;
    }
    if (ResType >= RESOURCE_TYPE_NUM) {
        return;
    }
    if (mprVibration[ResType] == nullptr) {
        return;
    }
    if (mpOwnerModel == nullptr) {
        return;
    }
    alignas(sVibration::VibFlag) u8 t2[sizeof(sVibration::VibFlag)];
    // workaround
    (sVibration::getInstance()->*reinterpret_cast<s32 (sVibration::*)(u32, u32, const MtVector3&, uCoord*, s32, sVibration::VibFlag&, rVibration*)>(
        static_cast<s32 (sVibration::*)(u32, u32, const MtVector3&, uCoord*, s32, sVibration::VibFlag, rVibration*)>(&sVibration::reqVib)))(
        ListNo, Priority, pos, mpOwnerModel, -1, *::new (t2) sVibration::VibFlag(sVibrationExt::getGamePadVibFlag()), mprVibration[ResType]);
}

void cpVibration::updateSequence() {
    if (!mActive) {
        return;
    }
    if (!mIsSeqCtrl) {
        return;
    }
    if (mpSeqCtrlModel == nullptr) {
        return;
    }
    for (u32 i = 0; i < mpSeqCtrlModel->getBlendNum(); i++) {
        uModel::Motion* pMotion = mpSeqCtrlModel->getMotion(static_cast<MOT_TYPE>(i));
        u32 now = pMotion->getSequence(mSeqPage);
        u32 old = pMotion->getPrevSequence(mSeqPage);
        u32 seqFlag = now & ~old;
        u32 seqNo = 0;
        u32 flag = mSeqNoFlag;
        while (flag != 0) {
            if ((flag & seqFlag & 1) != 0) {
                u16 work = pMotion->getSequenceWork(mSeqPage, seqNo);
                u32 resType = work / 1000;
                u32 listNo = work % 1000;
                if (getVibration(resType) != nullptr) {
                    if (mSeqVibReqType == 1) {
                        reqVibrationDistance(resType, listNo, mPriority);
                    } else {
                        reqVibration(resType, listNo, mPriority);
                    }
                }
            }
            flag >>= 1;
            seqFlag >>= 1;
            seqNo++;
        }
    }
}

const MtDTI& cpVibration::getDTI() const {
    return cpVibration::DTI;
}

