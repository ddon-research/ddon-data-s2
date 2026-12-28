// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlAlchemyObj.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInterface.h"
#include "cEfcHandle.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpJob09.h"
#include "cpObjCollision.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "rObjCollision.h"
#include "rShlParamList.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamAlchemyObj::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamAlchemyObj::DTI)->memFree(p_addr);
}

MtObject* uShlAlchemyObj::MyDTI::newInstance() const {
    return new (16u) uShlAlchemyObj;
}

MtObject* cShlParamAlchemyObj::MyDTI::newInstance() const {
    return new (16u) cShlParamAlchemyObj;
}

uShlAlchemyObj::uShlAlchemyObj() {
    mHp = 1;
    mFinalAngY = 0.0f;
    mAngleRotateRno = ARR_STOP;
    mKillWaitFrame = -1.0f;
    mpEfcAreaHandle = nullptr;
    mCameraShakeOnce = false;
    mFlgRequestActiveEffect = false;
    mFlgRequestActiveSe = false;
    mpRequestActiveSeTarget = nullptr;
    mLandHomingPosY = 0.0f;
    mLandHomingRno = 0u;
}

uShlAlchemyObj::~uShlAlchemyObj() {
}

void uShlAlchemyObj::setup() {
    uShlBase::setup();
    const cShlParamAlchemyObj* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    mHp = pParam->mHp;
    s32 add_collision = pParam->mPushCollisionNo;
    setAddCollision(add_collision);
    if (pParam->isFuwaMove) {
        mFuwaMove.init(MtVector3(pParam->fuwaPeriod), MtVector3(pParam->fuwaScale), MtVector3(pParam->fuwaRandom));
    }
    if (pParam->mFlgUseAreaEffect && mpOwner->isHuman()) {
        uHuman* pHuman = static_cast<uHuman*>(mpOwner);
        if (pHuman != nullptr && pHuman->getJob() == nHuman::JOB_ID_09 && pHuman->mpJob09 != nullptr) {
            mpEfcAreaHandle = pHuman->mpJob09->requestAreaEffect(pParam->mAreaEffectTime, this);
        }
    }
}

void uShlAlchemyObj::kill() {
    if (mpEfcAreaHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcAreaHandle, 4u);
        mpEfcAreaHandle = nullptr;
    }
    this->uShlBase::kill();
}

void uShlAlchemyObj::updatePtr() {
    this->uShlBase::updatePtr();
    if (mpRequestActiveSeTarget == nullptr) {
        return;
    }
    if (mpRequestActiveSeTarget->isEnable()) {
        return;
    }
    mpRequestActiveSeTarget = nullptr;
}

void uShlAlchemyObj::updateSub() {
    this->uShlBase::updateSub();
    if (static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->isFuwaMove) {
        mFuwaMove.update(getDeltaTime());
        mPos.x = mFuwaMove.mDisplace.x + mPos.x;
        mPos.y = mFuwaMove.mDisplace.y + mPos.y;
        mPos.z = mFuwaMove.mDisplace.z + mPos.z;
    }
    if (mFlgRequestActiveEffect) {
        mFlgRequestActiveEffect = false;
        requestActiveEffectCore();
    }
    if (mFlgRequestActiveSe) {
        mFlgRequestActiveSe = false;
        requestActiveSeCore();
    }
    if (mpOwner != nullptr) {
        if (static_cast<const cShlParamAlchemyObj*>(mpShlParam2) != nullptr) {
            if (0.0f > static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mKillDistance) {
            } else {
                if ((static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mKillDistance * static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mKillDistance) >= ((((getWorldPos().x - mpOwner->getWorldPos().x) * (getWorldPos().x - mpOwner->getWorldPos().x)) + ((getWorldPos().y - mpOwner->getWorldPos().y) * (getWorldPos().y - mpOwner->getWorldPos().y))) + ((getWorldPos().z - mpOwner->getWorldPos().z) * (getWorldPos().z - mpOwner->getWorldPos().z)))) {
                } else {
                    requestKill();
                }
            }
        }
    }
    updateLandHoming();
    f32 v4_9 = mKillWaitFrame;
    if (v4_9 >= 0.0f) {
        mKillWaitFrame = v4_9 - mDeltaTime;
        if (0.0f > mKillWaitFrame) {
            if (!isMaster()) {
                if ((static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->shlOption & 16u) != 0) {
                    if (!mIsBreakSlaveSync) {
                        mIsBreakSlaveSync = true;
                        cContextInterface::setIsShlSlaveKill(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, true);
                    }
                } else {
                    requestKill();
                }
            } else {
                if ((static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->shlOption & 16u) != 0) {
                    cContextInterface::setSlaveKillSyncSts(mContextInterface.mpContextInstance, mContextInterface.mpContextCharacter, static_cast<u8>(2));
                }
                requestKill();
            }
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

void uShlAlchemyObj::updateLandHoming() {
    const cShlParamAlchemyObj* pParam = getShlParam();
    if (pParam == nullptr) {
        return;
    }
    
    f32 check_length = pParam->mLimitHeight;
    if (check_length <= 0.0f) {
        return;
    }
    
    switch (mLandHomingRno) {
    case 0:
    {
        MtLineSegment ls;
        ls.p0 = getWorldPos();
        ls.p1 = ls.p0 - MtVector3(0.0f, check_length, 0.0f);
        sCollision::Param param(sCollision::TYPE_ALL, sCollision::FILTER_ALL, nullptr, 0, 10, nullptr, true, 1, sCollision::MODE_AUTO, true);
        sCollision::TriangleInfo info;
        param.setCollisionTarget(1, 0x20070000, 1, true);
        if (static_cast<sCollisionExt*>(sCollision::getInstance())->findIntersectionEx(ls, false, &info, param) != 0) {
            mLandHomingPosY = check_length + info.hit_pos.y;
            mLandHomingRno = 1;
        } else {
            mLandHomingRno = 100;
            break;
        }
    }
    case 1:
    {
        f32 delta = mLandHomingPosY - getWorldPos().y;
        if (delta <= 0.0f) {
            mLandHomingRno = 100;
            break;
        }
        if (delta <= pParam->mLimitHeightSpeed) {
            mPos.y = mLandHomingPosY;
            mLandHomingRno = 100;
            break;
        }
        mPos.y += pParam->mLimitHeightSpeed;
        break;
    }
    }
}

void uShlAlchemyObj::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    this->uShlBase::applyWorldOffset(offset, absolute_offset);
    mFuwaMove.mPos.x = offset.x + mFuwaMove.mPos.x;
    mFuwaMove.mPos.y = offset.y + mFuwaMove.mPos.y;
    mFuwaMove.mPos.z = offset.z + mFuwaMove.mPos.z;
}

void uShlAlchemyObj::callbackDamage(cHitInfo* pInfo) {
    this->uShlBase::callbackDamage(pInfo);
    const cShlParamAlchemyObj* t0 = static_cast<const cShlParamAlchemyObj*>(mpShlParam2);
    if (t0 == nullptr) {
        return;
    }
    if (!t0->mDamageActive) {
        return;
    }
    mDamage = 0.0f;
    if (!mIsCreateDamageShl) {
        return;
    }
    if (mKillWaitFrame > 0.0f) {
    } else {
        mFlgRequestActiveEffect = true;
        uDDOModel* t1 = pInfo->mpAtkModel;
        mFlgRequestActiveSe = true;
        mpRequestActiveSeTarget = t1;
        s32 t2 = mHp;
        mHp = t2 - 1;
        if (t2 <= 0) {
            if (t0->mIsWaitForKill) {
                mKillWaitFrame = t0->mWaitForKillFrame;
                mExtendDieTime = mExtendDieTime + 3.4028235e38f;
                getObjCollisionPtr()->killNode(0u, static_cast<u32>(mCreateSeqNo));
                uDDOModel* pModel = pInfo->getAttackerUnitPtr();
                if (pModel != nullptr) {
                    if (pModel->isMaster()) {
                        if (pModel->mIsPlayer) {
                            if (mCameraShakeOnce) {
                                if (t0->mDamageCameraShake2 > -1) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake2), 6ul, pModel->mPos);
                                }
                            } else {
                                if (t0->mDamageCameraShake > -1) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake), 6ul, pModel->mPos);
                                }
                                mCameraShakeOnce = true;
                            }
                        }
                    }
                }
            } else {
                requestKill();
                uDDOModel* pModel = pInfo->getAttackerUnitPtr();
                if (pModel != nullptr) {
                    if (pModel->isMaster()) {
                        if (pModel->mIsPlayer) {
                            if (mCameraShakeOnce) {
                                if (t0->mDamageCameraShake2 > -1) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake2), 6ul, pModel->mPos);
                                }
                            } else {
                                if (t0->mDamageCameraShake > -1) {
                                    static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake), 6ul, pModel->mPos);
                                }
                                mCameraShakeOnce = true;
                            }
                        }
                    }
                }
            }
        } else {
            uDDOModel* pModel = pInfo->getAttackerUnitPtr();
            if (pModel != nullptr) {
                if (pModel->isMaster()) {
                    if (pModel->mIsPlayer) {
                        if (mCameraShakeOnce) {
                            if (t0->mDamageCameraShake2 > -1) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake2), 6ul, pModel->mPos);
                            }
                        } else {
                            if (t0->mDamageCameraShake > -1) {
                                static_cast<sCameraExt*>(sCamera::getInstance())->setQuakePos(static_cast<u32>(t0->mDamageCameraShake), 6ul, pModel->mPos);
                            }
                            mCameraShakeOnce = true;
                        }
                    }
                }
            }
        }
    }
}

void uShlAlchemyObj::progKillRequest() {
    if (static_cast<const cShlParamAlchemyObj*>(mpShlParam2) == nullptr) {
        return;
    }
    if (static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mIsWaitForKill) {
        mKillWaitFrame = static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mWaitForKillFrame;
        mExtendDieTime = mExtendDieTime + 3.4028235e38f;
        getObjCollisionPtr()->killNode(0u, static_cast<u32>(mCreateSeqNo));
    } else {
        requestKill();
    }
}

void uShlAlchemyObj::requestActiveEffectCore() {
    if (mprEpv == nullptr) {
        return;
    }
    if (mpOwner != nullptr && !mpOwner->mIsPlayer &&
        (getShlParamBase()->efOption & cShlParamBase::EO_PL_ONLY) != 0) {
        return;
    }
    if (static_cast<const cShlParamAlchemyObj*>(getShlParamBase())->mActiveEffect < 0) {
        return;
    }
    
    sEffectExt::EfcParam param;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_SHL_CONST) != 0) {
        param.setParent(getEfctParent(), -1);
    } else {
        param.setPos(mPos);
    }
    uDDOModel* pOrigin = this;
    if ((getShlParamBase()->efOption & cShlParamBase::EO_ORIGIN_ONER) != 0) {
        pOrigin = mpOwner;
    }
    param.setMaterialFlag(mMaterialFlag);
    if (mpEfcHandle != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(mpEfcHandle, 4u);
        mpEfcHandle = nullptr;
    }
    mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(
        mprEpv, getEpvIndex(), static_cast<const cShlParamAlchemyObj*>(getShlParamBase())->mActiveEffect, param, pOrigin);
}

__attribute__((weak)) void uShlAlchemyObj::requestActiveSeCore() {
    uDDOModel* v0_0 = mpRequestActiveSeTarget;
    s32 reqNo;
    rSoundRequest* v0_2;
    unsigned int v1_1;
    sSound* v1_3;
    if (v0_0 != nullptr) {
        v0_2 = mprSE;
        if (v0_2 != nullptr) {
            if (static_cast<const cShlParamAlchemyObj*>(mpShlParam2) != nullptr) {
                reqNo = static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->mActiveSe;
                if (reqNo <= -1) {
                    return;
                } else {
                    if (mpOwner != nullptr) {
                        if ((static_cast<const cShlParamAlchemyObj*>(mpShlParam2)->getGroupParam()->seOption & 1u) != 0) {
                            if (mpOwner->mIsEnemy) {
                                v1_1 = reqNo + 100;
                                v1_3 = sSound::getInstance();
                                goto region_cbb09e;
                            }
                        }
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
    v1_1 = reqNo;
    v1_3 = sSound::getInstance();
    region_cbb09e:;
    static_cast<sSoundExt*>(v1_3)->requestSeEx(v0_2, v1_1, static_cast<MtObject*>(v0_0), mPos);
}

void uShlAlchemyObj::updateEfcHandle() {
    this->uShlBase::updateEfcHandle();
    if (mpEfcAreaHandle == nullptr) {
        return;
    }
    if (!static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(mpEfcAreaHandle)) {
        return;
    }
    mpEfcAreaHandle->mpOwner = nullptr;
    mpEfcAreaHandle = nullptr;
}

void uShlAlchemyObj::requestAngle(const MtQuaternion& quat) {
    mQuat = quat;
}

void cShlParamAlchemyObj::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mHp", &mHp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPushCollisionNo", &mPushCollisionNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPushGroup", &mPushGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamageActive", &mDamageActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isFuwaMove", &isFuwaMove, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaPeriod", &fuwaPeriod, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaScale", &fuwaScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "fuwaRandom", &fuwaRandom, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsWaitForKill", &mIsWaitForKill, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaitForKillFrame", &mWaitForKillFrame, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mKillDistance", &mKillDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamageCameraShake", &mDamageCameraShake, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamageCameraShake2", &mDamageCameraShake2, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitHeight", &mLimitHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitHeightSpeed", &mLimitHeightSpeed, 0u, 0u);
}

void cShlParamAlchemyObj::createPropertyEffect(MtPropertyList& s) {
    this->cShlParamBase::createPropertyEffect(s);
    s << MtProperty(static_cast<MtObject*>(this), "mActiveEffect", &mActiveEffect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgUseAreaEffect", &mFlgUseAreaEffect, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAreaEffectTime", &mAreaEffectTime, 0u, 0u);
}

void cShlParamAlchemyObj::createPropertySE(MtPropertyList& s) {
    this->cShlParamBase::createPropertySE(s);
    s << MtProperty(static_cast<MtObject*>(this), "mActiveSe", &mActiveSe, 0u, 0u);
}

const MtDTI& cShlParamAlchemyObj::getDTI() const {
    return cShlParamAlchemyObj::DTI;
}

MtDTI& cShlParamAlchemyObj::getShlDTI() const {
    return uShlAlchemyObj::DTI;
}

void cShlParamAlchemyObj::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamAlchemyObj* pParam = static_cast<const cShlParamAlchemyObj*>(pParamBase);
    mHp = pParam->mHp;
    mPushCollisionNo = pParam->mPushCollisionNo;
    mPushGroup = pParam->mPushGroup;
    mActiveEffect = pParam->mActiveEffect;
    mActiveSe = pParam->mActiveSe;
    mDamageActive = pParam->mDamageActive;
    isFuwaMove = pParam->isFuwaMove;
    fuwaPeriod = pParam->fuwaPeriod;
    fuwaScale = pParam->fuwaScale;
    fuwaRandom = pParam->fuwaRandom;
    mIsWaitForKill = pParam->mIsWaitForKill;
    mWaitForKillFrame = pParam->mWaitForKillFrame;
    mKillDistance = pParam->mKillDistance;
    mFlgUseAreaEffect = pParam->mFlgUseAreaEffect;
    mAreaEffectTime = pParam->mAreaEffectTime;
    mDamageCameraShake = pParam->mDamageCameraShake;
    mDamageCameraShake2 = pParam->mDamageCameraShake2;
    mLimitHeight = pParam->mLimitHeight;
    mLimitHeightSpeed = pParam->mLimitHeightSpeed;
}

const MtDTI& uShlAlchemyObj::getDTI() const {
    return uShlAlchemyObj::DTI;
}

inline uShlAlchemyObj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlAlchemyObj::MyDTI uShlAlchemyObj::DTI("uShlAlchemyObj", &::uShlBase::DTI, 11136ul, 0u, 0u);

inline cShlParamAlchemyObj::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamAlchemyObj::MyDTI cShlParamAlchemyObj::DTI("cShlParamAlchemyObj", &::cShlParamBase::DTI, 432ul, 0u, 0u);

