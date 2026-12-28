// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uShlStick.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInterface.h"
#include "../../XFramework/cUnit.h"
#include "cpObjCollision.h"
#include "cpShlShotCtrl.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nShlBase.h"
#include "nShlStick.h"
#include "../../generated/shared/nSound.constants.h"
#include "sSetManager.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void cShlParamStick::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamStick::DTI)->memFree(p_addr);
}

inline void cShlParamStickCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(cShlParamStickCtrl::DTI)->memFree(p_addr);
}

MtObject* uShlStickCtrl::MyDTI::newInstance() const {
    return new (16u) uShlStickCtrl;
}

MtObject* uShlStick::MyDTI::newInstance() const {
    return new (16u) uShlStick;
}

MtObject* cShlParamStickCtrl::MyDTI::newInstance() const {
    return new (16u) cShlParamStickCtrl;
}

MtObject* cShlParamStick::MyDTI::newInstance() const {
    return new (16u) cShlParamStick;
}

void uShlStickCtrl::setup() {
    this->uShlBase::setup();
    if (static_cast<int>(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 356)) > -1) {
        if (mShotReqInfo.mLockOnIndex == -1) {
            createNextShl(*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(getShlParamBase()) + 356), 0u, false);
            requestKill();
            mIsAlreadyKill = true;
        }
    }
}

void uShlStickCtrl::sync() {
    if (getShlParam()->isInheritStickInfo && isMaster() && !mIsOnce && mpOwner != nullptr) {
        mIsOnce = true;
        cpShlShotCtrl::cShlShotReqInfo info;
        info.mShotGroup = getShlParamGroup();
        info.mShotIndex = getShlParam()->stickShlNo;
        if (getShlParam()->isControl) {
            info.addShotSts(cpShlShotCtrl::SHL_NET_STS_CONTROLER);
        }
        info.mDirection = mStickObjCtrl.mTgtQuat.getDirection();
        uShlBase* pShl = mpOwner->getShlShotCtrlPtr()->requestShotShell(info, true);
        if (pShl != nullptr) {
            uShlStick* pStick = static_cast<uShlStick*>(pShl->cast(uShlStick::DTI));
            if (pStick != nullptr) {
                pStick->setSitckObjectData(mStickObjCtrl);
            }
            nShlBase::cShlStickContextInfo stickInfo;
            if (getShlParam()->isControl) {
                stickInfo.mIsStickCreateControl = true;
                stickInfo.mStickShlUniqueId = pStick->getUnitParam();
            }
            stickInfo.mStickUniqueId = mStickObjCtrl.mTargetUID;
            stickInfo.mStickJointNo = mStickObjCtrl.mJoint0;
            stickInfo.mStickJointOffset = mStickObjCtrl.mOffset0;
            stickInfo.mStickShlGroup = getShlParamGroup();
            stickInfo.mStickShlIndex = getShlParam()->stickShlNo;
            stickInfo.mStickDirection = mStickObjCtrl.mTgtQuat.getDirection();
            if (sSetManager::getInstance()->getLayoutUnit(mStickObjCtrl.mTargetUID) != nullptr) {
                mpOwner->getContextInterface().addShlStickInfo(&stickInfo);
            }
        }
        requestKill();
    }
    uShlBase::sync();
}

void uShlStickCtrl::update() {
    uShlBase::update();
    if (getShlParam()->isCallNotHitEndShl && getShlParam()->isTimeDie) {
        f32 dieFrame = getShlParam()->dieFrame + mExtendDieTime;
        bool isTimeDieSkip = (getShlParam()->shlOption & cShlParamBase::SO_SLAVE_KILL_SYNC) != 0 && !isMaster();
        if (!isTimeDieSkip && mTimer >= dieFrame * dieFrameRate) {
            getContextInterface().setSlaveKillSyncSts(1);
            if (getShlParam()->stickShlNo != 0) {
                if (!mIsOnce) {
                    createNextShl(getShlParam()->noConstShlNo, 0, false);
                    requestKill();
                    mIsAlreadyKill = true;
                }
            } else {
                requestKill();
            }
        }
    }
}

__attribute__((weak)) void uShlStickCtrl::callbackAttackTest(cHitInfo* pHitInfo) {
    DDON_STUB("uShlStickCtrl::callbackAttackTest")
    /* stub */
}

void uShlStick::initSub() {
    uBaseModel* pBase = sSetManager::getInstance()->getLayoutUnit(mStickObjCtrl.mTargetUID);
    if (pBase != nullptr) {
        uDDOModel* pMod = static_cast<uDDOModel*>(pBase->cast(uDDOModel::DTI));
        mStickObjCtrl.mpStickModel = pMod;
    }
    if (mStickObjCtrl.mpStickModel == nullptr) {
        kill();
        return;
    }
    updateStickPos();
    mWmat.m[3] = MtVector4(mPos, 1.0f);
    if ((getShlParam()->stickOption & cShlParamStick::SSO_HIT_STICK_OWNER_ONLY) != 0) {
        mGuardComponent.mpObjCollision->mGripAttackOnly.add(mStickObjCtrl.mpStickModel);
    }
    if ((getShlParam()->stickOption & cShlParamStick::SSO_NO_HIT_STICK_OWNER) != 0) {
        mGuardComponent.mpObjCollision->mIgnoreList.add(mStickObjCtrl.mpStickModel);
    }
}

void uShlStick::updateSub() {
    if (mStickObjCtrl.mpStickModel == nullptr) {
        if (mpOwner != nullptr) {
            if (mpOwner->isMaster()) {
                requestKill();
            } else {
                kill();
            }
        }
        return;
    }
    if ((getShlParam()->stickOption & cShlParamStick::SSO_STICK_OWNER_DEAD_KILL) != 0 && mStickObjCtrl.mpStickModel->isDead()) {
        kill();
    }
    updateStickPos();
    updateStickAngle();
}

void uShlStick::updateStickPos() {
    MtMatrix worldmat = mStickObjCtrl.mpStickModel->getWorldMatrix(mStickObjCtrl.mJoint0);
    MtVector3 targetPos = mStickObjCtrl.mOffset0.transformCoord(worldmat);
    setPos(targetPos);
}

__attribute__((weak)) void uShlStick::updateStickAngle() {
    DDON_STUB("uShlStick::updateStickAngle")
    /* stub */
}

void cShlParamStick::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "stickOption", &stickOption, 0u, 0u);
}

void cShlParamStickCtrl::createProperty(MtPropertyList& s) {
    this->cShlParamBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "stickShlNo", &stickShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isControl", &isControl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "noConstShlNo", &noConstShlNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isInheritStickInfo", &isInheritStickInfo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "isCallNotHitEndShl", &isCallNotHitEndShl, 0u, 0u);
}

const MtDTI& uShlStickCtrl::getDTI() const {
    return uShlStickCtrl::DTI;
}

const MtDTI& uShlStick::getDTI() const {
    return uShlStick::DTI;
}

const MtDTI& cShlParamStick::getDTI() const {
    return cShlParamStick::DTI;
}

MtDTI& cShlParamStick::getShlDTI() const {
    return uShlStick::DTI;
}

void cShlParamStick::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamStick* pParam = static_cast<const cShlParamStick*>(pParamBase);
    stickOption = pParam->stickOption;
}

const MtDTI& cShlParamStickCtrl::getDTI() const {
    return cShlParamStickCtrl::DTI;
}

MtDTI& cShlParamStickCtrl::getShlDTI() const {
    return uShlStickCtrl::DTI;
}

void cShlParamStickCtrl::copy(const cShlParamBase* pParamBase) {
    this->cShlParamBase::copy(pParamBase);
    const cShlParamStickCtrl* pParam = static_cast<const cShlParamStickCtrl*>(pParamBase);
    stickShlNo = pParam->stickShlNo;
    isControl = pParam->isControl;
    isInheritStickInfo = pParam->isInheritStickInfo;
    noConstShlNo = pParam->noConstShlNo;
    isCallNotHitEndShl = pParam->isCallNotHitEndShl;
}

inline uShlStickCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlStickCtrl::MyDTI uShlStickCtrl::DTI("uShlStickCtrl", &::uShlBase::DTI, 10944ul, 0u, 0u);

inline uShlStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uShlStick::MyDTI uShlStick::DTI("uShlStick", &::uShlBase::DTI, 10928ul, 0u, 0u);

inline cShlParamStickCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamStickCtrl::MyDTI cShlParamStickCtrl::DTI("cShlParamStickCtrl", &::cShlParamBase::DTI, 368ul, 0u, 0u);

inline cShlParamStick::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cShlParamStick::MyDTI cShlParamStick::DTI("cShlParamStick", &::cShlParamBase::DTI, 368ul, 0u, 0u);

