// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlShiftCircleBit.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sControlManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCameraGame.h"
#include "uControl.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamShiftCircleBit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamShiftCircleBit::DTI)->memFree(p_addr);
}

MtObject* uShlShiftCircleBit::MyDTI::newInstance() const {
    return new (16u) uShlShiftCircleBit;
}

void uShlShiftCircleBit::setup() {
    this->uShlBase::setup();
    mShiftCircleBitTimer = 0.0f;
}

void uShlShiftCircleBit::update() {
    uShlBase::update();
    if (mTargetUId != 0) {
        uControl* pControl = sControlManager::getInstance()->getUnitFromUniqueId(mTargetUId);
        if (pControl != nullptr) {
            uDDOModel* pTag = pControl->getObjModel();
            setTarget(pTag);
            if (pTag != nullptr && pTag->isHuman()) {
                uHuman* pHm = static_cast<uHuman*>(pTag);
                uModel::Joint* pJnt = pHm->getJointFromNo(0);
                f32 tempTime = pHm->getCircleShiftTimer();
                tempTime += getBitPos(*pHm);
                if (tempTime > 360.0f) {
                    tempTime -= 360.0f;
                }
                MtVector3 pos;
                MtVector3 opos = pHm->mPos;
                if (pJnt != nullptr) {
                    opos = pJnt->getWorldPos();
                }
                pos.x = opos.x + MtMath::sinT(tempTime * 3.14159274f / 180.0f) * getShlParam()->mShiftCircleBitDistance;
                pos.z = opos.z + MtMath::cosT(tempTime * 3.14159274f / 180.0f) * getShlParam()->mShiftCircleBitDistance;
                pos.y = opos.y + 100.0f;
                if (pJnt != nullptr) {
                    pos.y = pJnt->mWmat.m[3].y;
                }
                setPos(pos);
            }
        }
        uCameraGame* pCamera = static_cast<sCameraExt*>(sCamera::getInstance())->getGameCamera();
        if (pCamera != nullptr) {
            f32 len = MtMath::absf((getWorldPos() - pCamera->getCameraPos()).length());
            if (getShlParam()->mTransparencyDistance > len && getShlParam()->mTransparencyDistance != 0.0f && len != 0.0f) {
                f32 range;
                f32 rate;
                if (getShlParam()->mTransparencyDistanceMax > len) {
                    rate = getShlParam()->mTransparencyMin;
                } else {
                    range = len - getShlParam()->mTransparencyDistanceMax;
                    rate = range / getShlParam()->mTransparencyDistance;
                    if (rate < getShlParam()->mTransparencyMin) {
                        rate = getShlParam()->mTransparencyMin;
                    } else if (rate > getShlParam()->mTransparencyMax) {
                        rate = getShlParam()->mTransparencyMax;
                    }
                }
                setTransparency(rate);
            } else {
                setTransparency(1.0f);
            }
        }
    } else {
        kill();
    }
}

MtObject* cShlParamShiftCircleBit::MyDTI::newInstance() const {
    return new (16u) cShlParamShiftCircleBit;
}

void cShlParamShiftCircleBit::createProperty(MtPropertyList& proplist) {
    this->cShlParamBase::createProperty(proplist);
    proplist << MtProperty(static_cast<MtObject*>(this), "mShiftCircleBitDistance", &mShiftCircleBitDistance, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mShiftCircleBitPos", &mShiftCircleBitPos, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mTransparencyDistance", &mTransparencyDistance, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mTransparencyDistanceMax", &mTransparencyDistanceMax, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mTransparencyMax", &mTransparencyMax, 0u, 0u);
    proplist << MtProperty(static_cast<MtObject*>(this), "mTransparencyMin", &mTransparencyMin, 0u, 0u);
}

const MtDTI& uShlShiftCircleBit::getDTI() const {
    return uShlShiftCircleBit::DTI;
}

const MtDTI& cShlParamShiftCircleBit::getDTI() const {
    return cShlParamShiftCircleBit::DTI;
}

MtDTI& cShlParamShiftCircleBit::getShlDTI() const {
    return uShlShiftCircleBit::DTI;
}

void cShlParamShiftCircleBit::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamShiftCircleBit* pParam = static_cast<const cShlParamShiftCircleBit*>(pParamBase);
    mShiftCircleBitDistance = pParam->mShiftCircleBitDistance;
    mShiftCircleBitPos = pParam->mShiftCircleBitPos;
    mTransparencyDistance = pParam->mTransparencyDistance;
    mTransparencyDistanceMax = pParam->mTransparencyDistanceMax;
    mTransparencyMax = pParam->mTransparencyMax;
    mTransparencyMin = pParam->mTransparencyMin;
}

inline uShlShiftCircleBit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlShiftCircleBit::MyDTI uShlShiftCircleBit::DTI("uShlShiftCircleBit", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline cShlParamShiftCircleBit::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamShiftCircleBit::MyDTI cShlParamShiftCircleBit::DTI("cShlParamShiftCircleBit", &::cShlParamBase::DTI, 384ul, 0u, 0u);

