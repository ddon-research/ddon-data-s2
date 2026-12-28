// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <system_error>
#include <ymath.h>
#include "cCameraGameLock.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cCamInterporate.h"
#include "cpCharacterEdit.h"
#include "../../generated/shared/nCameraGame.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sUnitManager.h"
#include "sWorkRate.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCamera.h"
#include "uCameraBase.h"
#include "uCameraGame.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cCamExParamLock::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cCamExParamLock::DTI)->memFree(p_addr);
}

inline cCamExParamLock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamExParamLock::MyDTI cCamExParamLock::DTI("cCamExParamLock", &::cCamExParam::DTI, 592ul, 0u, 0u);

inline cCamImpLock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCamImpLock::MyDTI cCamImpLock::DTI("cCamImpLock", &::cCamImpBase::DTI, 352ul, 0u, 0u);

MtObject* cCamExParamLock::MyDTI::newInstance() const {
    return new (16u) cCamExParamLock;
}

void* cCamExParamLock::operator new(size_t sz, u32 align) {
    return cCamExParamLock::getAllocator()->memAlloc(sz, align, cCamExParamLock::DTI.getID());
}

MtObject* cCamImpLock::MyDTI::newInstance() const {
    return new (16u) cCamImpLock;
}

cCamImpLock::~cCamImpLock() {
    return;
}

void cCamImpLock::createProperty(MtPropertyList& s) {
}

void cCamImpLock::initSub(MtVector3& cameraPos, MtVector3& targetPos, f32& angX, f32& angY) {
    mpParamLock = static_cast<const cCamExParamLock*>(getParam());
    mRevWait = 0.0f;
    mIdealRotX = mIdealRotY = 0.0f;
    mInterLockX.initialize(0.0f, 0.0f, 0.1f);
    mInterLockY.initialize(0.0f, 0.0f, 0.25f);
    calcTargetPos();
    mLockOnPosInit = mLockOnPos;
    mInitLock = false;
    mInterLockPos.initialize(mLockOnPos, MtVector3::Zero, mpParamLock->mLockOnPosInterRate);
    moveSub(cameraPos, targetPos, angX, angY);
    initInterParam(mpParamLock->mInterCamRate, mpParamLock->mMarginAdjPow);
}

void cCamImpLock::calcTargetPos() {
    switch (mpParamLock->mTargetType) {
    case nCameraGame::TARGET_TYPE_PLAYER:
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            mLockOnPos = mpParamLock->mTargetOffset.transformNormal(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(-1));
            mLockOnPos += MtVector3(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(mpParamLock->mTargetJoint).m[3]);
        }
        return;
    case nCameraGame::TARGET_TYPE_WORLD:
        mLockOnPos = mpParamLock->mTargetOffset;
        return;
    case nCameraGame::TARGET_TYPE_REQ_OWNER:
        if (mpC->getCameraReqOwner() != nullptr) {
            uDDOModel* pTarget = const_cast<uDDOModel*>(mpC->getCameraReqOwner());
            mLockOnPos = mpParamLock->mTargetOffset.transformNormal(pTarget->getWorldMatrix(-1));
            mLockOnPos += MtVector3(pTarget->getWorldMatrix(mpParamLock->mTargetJoint).m[3]);
            return;
        }
        break;
    case nCameraGame::TARGET_TYPE_SET_OM: {
        u32 uniqueId = nLayout::createUniqueID(nLayout::U_OM, mpParamLock->mTargetGroup, mpParamLock->mTargetId, sGame::getInstance()->getStageNo());
        uBaseModel* pTarget = sOmManager::getInstance()->getLayoutUnit(uniqueId);
        if (pTarget != nullptr) {
            mLockOnPos = mpParamLock->mTargetOffset.transform(pTarget->getWorldMatrix(0));
            return;
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_EM: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), mpParamLock->mTargetGroup);
        uBaseModel* pTarget = sEnemyManager::getInstance()->sUnitManager::getLayoutUnit(layoutID, mpParamLock->mTargetId);
        if (pTarget != nullptr) {
            mLockOnPos = mpParamLock->mTargetOffset.transformNormal(pTarget->getWorldMatrix(0));
            mLockOnPos += MtVector3(pTarget->getWorldMatrix(mpParamLock->mTargetJoint).m[3]);
            return;
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_SET_NPC: {
        nLayout::stLayoutID layoutID(sGame::getInstance()->getStageNo(), mpParamLock->mTargetGroup);
        uDDOModel* pTarget = static_cast<uDDOModel*>(sNpcManager::getInstance()->sUnitManager::getLayoutUnit(layoutID, mpParamLock->mTargetId));
        if (pTarget != nullptr) {
            mLockOnPos = mpParamLock->mTargetOffset.transformNormal(pTarget->getWorldMatrix(-1));
            mLockOnPos += MtVector3(pTarget->getWorldMatrix(mpParamLock->mTargetJoint).m[3]);
            return;
        }
        break;
    }
    case nCameraGame::TARGET_TYPE_PL_EX:
        mLockOnPos = sPlayerManager::getInstance()->getMyPlayer()->getCameraExPos();
        return;
    default:
        break;
    }
    if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
        mLockOnPos = mpParamLock->mTargetOffset.transform(sPlayerManager::getInstance()->getMyPlayer()->getWorldMatrix(-1));
    } else {
        mLockOnPos = MtVector3::Zero;
    }
    mIsActEnd = true;
}

void cCamImpLock::ctrlSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if ((mpParamLock->mCtrlOption & 1) != 0) {
        return;
    }
    f32 rotSpd = mpC->getRotationSpeed();
    bool ctrlY = false;
    bool ctrlX = false;
    ctrlY = nCameraGame::addAnlgAngle(mIdealRotX, static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRy(), rotSpd, mpC->mIsRevX, sWorkRate::getInstance()->calc(1));
    ctrlX = nCameraGame::addAnlgAngle(mIdealRotY, static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoRx(), rotSpd, !mpC->mIsRevY, sWorkRate::getInstance()->calc(1));
    f32 fov = mpC->getFov() * 0.7f * 0.0174532942f;
    if (mIdealRotY > fov) {
        mIdealRotY = fov;
    }
    if (mIdealRotY < -fov) {
        mIdealRotY = -fov;
    }
    fov *= 0.56f;
    if (mIdealRotX > fov) {
        mIdealRotX = fov;
    }
    if (mIdealRotX < -fov) {
        mIdealRotX = -fov;
    }
    if (ctrlY || ctrlX) {
        mRevWait = 0.0f;
    } else {
        mRevWait -= sWorkRate::getInstance()->calc(1);
        if (mRevWait < 0.0f) {
            f32 maxTime = 0.0f;
            mRevWait = maxTime;
            if (mIdealRotX > 0.0f) {
                f32 rot = mIdealRotX - rotSpd * sWorkRate::getInstance()->calc(1);
                mIdealRotX = rot > 0.0f ? rot : 0.0f;
            }
            if (mIdealRotX < 0.0f) {
                f32 rot = mIdealRotX + rotSpd * sWorkRate::getInstance()->calc(1);
                mIdealRotX = rot < 0.0f ? rot : 0.0f;
            }
            if (mIdealRotY > 0.0f) {
                f32 rot = mIdealRotY - rotSpd * sWorkRate::getInstance()->calc(1);
                mIdealRotY = rot > 0.0f ? rot : 0.0f;
            }
            if (mIdealRotY < 0.0f) {
                f32 rot = mIdealRotY + rotSpd * sWorkRate::getInstance()->calc(1);
                mIdealRotY = rot < 0.0f ? rot : 0.0f;
            }
        }
    }
}

void cCamImpLock::moveSub(MtVector3& idealCam, MtVector3& idealTar, f32& angX, f32& angY) {
    if (!mpParamLock->isTalkAdjust || !mpC->isPresetInterEnd()) {
        calcTargetPos();
        f32 fov = mpParamLock->mFov * 0.0174532942f;
        MtVector3 lPos;
        MtMatrix vmat;
        vmat.setLookAtRH(getCameraTargetPos(), mLockOnPos, MtVector3::AxisY);
        lPos = mLockOnPos.transform(vmat);
        MtMatrix mat;
        f32 aX = nDDOMath::clampRadian(mIdealRotX + fov * mpParamLock->mOffsetV);
        f32 aY = nDDOMath::clampRadian(mIdealRotY + fov * mpParamLock->mOffsetH);
        mat.setRotateX(aX);
        mat.mulRotateY(aY);
        lPos = lPos.transform(mat);
        mLockOnPos = lPos.transform(vmat.inverse());
        mLockOnPos = mInterLockPos.interporateTransform(mLockOnPos, vmat, mpParamLock->mLockOnPosMargin, sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL));
    }
    idealTar = getCameraTargetPos();
    if (mpParamLock->mOptionFlag & cCamExParamLock::OP_ADJUST_TARGET_HEIGHT) {
        idealTar.y = mLockOnPos.y;
    } else {
        idealTar.y += mpParamLock->mHeight;
        if (!(mpParamLock->mOptionFlag & cCamExParamLock::OP_NO_EDIT_ADJUST)) {
            if (sPlayerManager::getInstance()->getMyPlayer()) {
                f32 scale = 0.0f;
                cpCharacterEdit* pEdit = sPlayerManager::getInstance()->getMyPlayer()->mpCharacterEdit;
                if (pEdit) {
                    scale = pEdit->getHeightScale();
                    scale = scale * 180.0f - 180.0f;
                }
                f32 addHeight = adjustAddPlayerHeight(scale);
                idealTar.y += addHeight;
            }
        }
    }
    f32 aX, aY;
    MtVector3 vec = mLockOnPos - idealTar;
    uCameraBase::calcAngle(aX, aY, vec);
    if (aX > mpParamLock->mAngLimitX) {
        aX = mpParamLock->mAngLimitX;
    }
    if (aX < -mpParamLock->mAngLimitX) {
        aX = -mpParamLock->mAngLimitX;
    }
    if (mpC->isAngInterEnd() && mpC->isPresetInterEnd() && mInitLock) {
        f32 fov = mpC->getFov() * 0.0174532942f;
        f32 marginV = fov * mpParamLock->mMarginV;
        f32 marginH = fov * mpParamLock->mMarginH;
        if (mpParamLock->mMarginChangeAngV < fabs(aX)) {
            marginV += fabs(aX) - mpParamLock->mMarginChangeAngV;
            f32 limit = fov * mpParamLock->mMarginHLimit;
            if (marginV > limit) {
                marginV = limit;
            }
        }
        if (mMarginWait > 0.0f) {
            f32 rate = MtEaseCurve::Smooth.easeIn(mMarginWait / mpParamLock->mMarginInterTime);
            marginV -= marginV * rate;
            marginH -= marginH * rate;
            mMarginWait -= sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL);
        }
        if (mpParamLock->isTalkAdjust) {
            if (mpC->isInter()) {
                marginV = 0.0f;
                marginH = 0.0f;
            }
        }
        aX = mInterLockX.interporateRangeAng(aX, marginV, sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL));
        aY = mInterLockY.interporateRangeAng(aY, marginH, sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL));
    } else {
        mMarginWait = mpParamLock->mMarginInterTime;
        mInterLockX.initialize(aX, 0.0f, 0.1f);
        mInterLockY.initialize(aY, 0.0f, 0.25f);
        mInitLock = true;
    }
    {
        f32 ofsX = mpParamLock->mOffsetX;
        MtMatrix mat;
        mat.setRotateX(aX);
        mat.mulRotateY(aY);
        mat.m[0].setLength(ofsX);
        idealTar += MtVector3(mat.m[0]);
    }
    nCameraGame::calcCameraPos(mLockOnPos, idealTar, aX, aY, vec.length());
    if (mpParamLock->isTalkAdjust) {
        MtVector3 vecCamLockXZ = idealTar - mLockOnPos;
        vecCamLockXZ.y = 0.0f;
        f32 lenXZ = vecCamLockXZ.length();
        if (lenXZ < 250.0f && vecCamLockXZ.lengthSq() > FLT_EPSILON) {
            vecCamLockXZ.setLength(250.0f);
            idealTar = MtVector3(mLockOnPos.x + vecCamLockXZ.x, idealTar.y, mLockOnPos.z + vecCamLockXZ.z);
        }
    }
    idealCam = idealTar - mLockOnPos;
    idealCam.setLength(mpParamLock->mDistance);
    if (mpParamLock->mOptionFlag & cCamExParamLock::OP_LOCK2CAM_DIST) {
        idealCam += mLockOnPos;
    } else {
        idealCam += idealTar;
    }
}

void cCamImpLock::interporateSub(MtVector3& cameraPos, MtVector3& targetPos) {
}

void cCamImpLock::adjustSub(MtVector3& cameraPos, MtVector3& targetPos, MtVector3& idealCam, MtVector3& idealTar) {
    mpC->dodgeScroll();
}

void cCamImpLock::finalSub() {
}

void cCamImpLock::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mLockOnPos.x = offset.x + mLockOnPos.x;
    mLockOnPos.y = offset.y + mLockOnPos.y;
    mLockOnPos.z = offset.z + mLockOnPos.z;
    mLockOnPosInit.x = offset.x + mLockOnPosInit.x;
    mLockOnPosInit.y = offset.y + mLockOnPosInit.y;
    mLockOnPosInit.z = offset.z + mLockOnPosInit.z;
    mInterLockPos.mNow.x = offset.x + mInterLockPos.mNow.x;
    mInterLockPos.mNow.y = offset.y + mInterLockPos.mNow.y;
    mInterLockPos.mNow.z = offset.z + mInterLockPos.mNow.z;
}

const MtDTI& cCamImpLock::getDTI() const {
    return cCamImpLock::DTI;
}

nCameraGame::CAMERA_TYPE cCamImpLock::getType() const {
    return nCameraGame::TYPE_LOCK;
}

void cCamExParamLock::createProperty(MtPropertyList& s) {
    createPropertyCommon(s);
    createPropertyCameraTarget(s);
    createPropertyCoord(s);
    createPropertyInterporate(s);
    createPropertyCtrl(s);
    createPropertyChangeInterporate(s);
    createPropertyAdjust(s);
    createPropertyEx(s);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetType", reinterpret_cast<s32*>(&mTargetType), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetGroup", &mTargetGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetId", &mTargetId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetJoint", &mTargetJoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTargetOffset", &mTargetOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOptionFlag", &mOptionFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetH", &mOffsetH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetV", &mOffsetV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginH", &mMarginH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginV", &mMarginV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAngLimitX", &mAngLimitX, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginChangeAngV", &mMarginChangeAngV, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginHLimit", &mMarginHLimit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMarginInterTime", &mMarginInterTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLockOnPosMargin", &mLockOnPosMargin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLockOnPosInterRate", &mLockOnPosInterRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isTalkAdjust", &isTalkAdjust, 0u, 0u);
}

const MtDTI& cCamExParamLock::getDTI() const {
    return cCamExParamLock::DTI;
}

cCamImpBase* cCamExParamLock::createCamImpInstance(uCameraGame* pCamera) const {
    cCamImpBase* pImp = new (16u) cCamImpLock;
    pImp->setParam(this);
    pImp->setUp(pCamera);
    return pImp;
}

void cCamExParamLock::copy(const cCamExParam* pParam) {
    this->cCamExParam::copy(pParam);
    const cCamExParamLock* pParamLock = static_cast<const cCamExParamLock*>(pParam);
    mTargetType = pParamLock->mTargetType;
    mTargetGroup = pParamLock->mTargetGroup;
    mTargetId = pParamLock->mTargetId;
    mTargetJoint = pParamLock->mTargetJoint;
    mTargetOffset = pParamLock->mTargetOffset;
    mOptionFlag = pParamLock->mOptionFlag;
    mOffsetH = pParamLock->mOffsetH;
    mOffsetV = pParamLock->mOffsetV;
    mMarginH = pParamLock->mMarginH;
    mMarginV = pParamLock->mMarginV;
    mAngLimitX = pParamLock->mAngLimitX;
    mMarginChangeAngV = pParamLock->mMarginChangeAngV;
    mMarginHLimit = pParamLock->mMarginHLimit;
    mMarginInterTime = pParamLock->mMarginInterTime;
    mLockOnPosMargin = pParamLock->mLockOnPosMargin;
    mLockOnPosInterRate = pParamLock->mLockOnPosInterRate;
    isTalkAdjust = pParamLock->isTalkAdjust;
}

