// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cpShlShotCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cDelegate.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpErosionEnemyBase.h"
#include "cpLockOn.h"
#include "cpObjCollision.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nHumanMsg.h"
#include "../../generated/shared/nSound.constants.h"
#include "rShlParamList.h"
#include "rShotReqInfo.h"
#include "rShotReqInfo2.h"
#include "../../XFramework/sArea.h"
#include "sLockOnManager.h"
#include "../../XFramework/sMain.h"
#include "sObjCondition.h"
#include "sSetManager.h"
#include "sShlManager.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uShlBase.h"
#include "uShlHoming.h"
#include "uShlSpeed.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpShlShotCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlShotCtrl::MyDTI cpShlShotCtrl::DTI("cpShlShotCtrl", &::cpComponent::DTI, 352ul, 0u, 0u);

inline cpShlShotCtrl::cShlShotReqInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpShlShotCtrl::cShlShotReqInfo::MyDTI cpShlShotCtrl::cShlShotReqInfo::DTI("cpShlShotCtrl::cShlShotReqInfo", &::MtObject::DTI, 208ul, 0u, 0u);

MtObject* cpShlShotCtrl::MyDTI::newInstance() const {
    return new (16u) cpShlShotCtrl;
}

void* cpShlShotCtrl::operator new(size_t sz, u32 align) {
    return cpShlShotCtrl::getAllocator()->memAlloc(sz, align, cpShlShotCtrl::DTI.getID());
}

MtObject* cpShlShotCtrl::cShlShotReqInfo::MyDTI::newInstance() const {
    return new (16u) cpShlShotCtrl::cShlShotReqInfo;
}

cpShlShotCtrl::~cpShlShotCtrl() {
    mShlShotReqArray.deleteAll(true);
    if (mprShlParamList != nullptr) {
        mprShlParamList->release();
        mprShlParamList = nullptr;
    }
    if (mpCommonShlParamList != nullptr) {
        mpCommonShlParamList->release();
        mpCommonShlParamList = nullptr;
    }
    if (mprShotReqInfo != nullptr) {
        mprShotReqInfo->release();
        mprShotReqInfo = nullptr;
    }
    if (mprShotReqInfo2 != nullptr) {
        mprShotReqInfo2->release();
        mprShotReqInfo2 = nullptr;
    }
}

void cpShlShotCtrl::createProperty(MtPropertyList& s) {
}

void cpShlShotCtrl::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpShlOwner == nullptr) {
        return;
    }
    if (mpShlOwner->isEnable()) {
        return;
    }
    mpShlOwner = nullptr;
}

void cpShlShotCtrl::setup() {
    this->cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(mpOwner);
    mpShlOwner = mpModel;
    if (mpShlOwner == nullptr) {
        return;
    }
    if (mpOwner->isKindOf(uDDOModel::DTI)) {
        uDDOModel* pModel = static_cast<uDDOModel*>(mpOwner);
        if (pModel != nullptr) {
            pModel->after.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpShlShotCtrl::after, "");
        }
    }
    if (mpShlOwner == nullptr) {
        return;
    }
    if (!mpShlOwner->mIsShlBase) {
        return;
    }
    mpShlOwner = static_cast<uShlBase*>(mpShlOwner)->getOwner();
}

void cpShlShotCtrl::after() {
    mShotCnt = mFastShotCnt;
    mFastShotCnt = 0;
    bool isEventSkip = false;
    aStage* t0 = static_cast<aStage*>(sArea::getInstance()->getArea(2));
    if (t0 != nullptr && t0->mEventBusy) {
        isEventSkip = true;
    }
    if (isEventSkip) {
        return;
    }
    u32 shlReqNum = mShlShotReqArray.length();
    for (u32 i = 0; i < shlReqNum; i++) {
        cShlShotReqInfo* pInfo = mShlShotReqArray.at(i);
        if (pInfo != nullptr) {
            if (pInfo->mShotTimer <= 0.0f && mShotCnt < 8) {
                shotShell(pInfo);
                mShlShotReqArray.erase(i);
                i--;
                shlReqNum--;
                mShotCnt++;
            } else if (mpModel != nullptr) {
                pInfo->mShotTimer -= mpModel->getDeltaTime();
            }
        }
    }
}

void cpShlShotCtrl::move() {
    mShotCnt = 0;
    cContextInterface& pCon = mpModel->getContextInterface();
    if (!mpModel->isMaster()) {
        for (u32 i = 0; i < MAX_SAME_SHOT_NUM; i++) {
            if (pCon.isShlReqSlave(i)) {
                cShlShotReqInfo info;
                info.setShotStsPrivate(pCon.getShlNetSts(i));
                info.mPos = pCon.getShlPos(i);
                info.mTargetPos = pCon.getShlTarget(i);
                info.mTargetUId = pCon.getShlTargetUId(i);
                info.mShlUId = pCon.getShlUniqueId(i);
                info.mDirection = pCon.getShlDir(i);
                info.mShotGroup = pCon.getShlGroup(i);
                info.mShotIndex = pCon.getShlIndex(i);
                info.mShotTimer = 0.0f;
                if (info.mShotSts_Guard & SHL_NET_STS_DIR_CALC) {
                    info.mIsCalcDirTargetPos = true;
                }
                requestShotShell(info, false);
                pCon.setShlNetSts(0, i);
                pCon.setIsShlReqSlave(false, i);
                pCon.setShlGroup(-1, i);
                pCon.setShlIndex(-1, i);
            }
        }
    } else {
        pCon.setIsShotReqNoAct(false);
        for (u32 i = 0; i < MAX_SAME_SHOT_NUM; i++) {
            pCon.setShlNetSts(0, i);
            pCon.setIsShlReqSlave(false, i);
            pCon.setShlGroup(-1, i);
            pCon.setShlIndex(-1, i);
        }
    }
    checkShellRequest();
}

uShlBase* cpShlShotCtrl::requestShotShell(cpShlShotCtrl::cShlShotReqInfo& info, bool isNow) {
    mCS.lock();
    if (info.mpTarget != nullptr) {
        info.mTargetUId = info.mpTarget->getUnitParam();
    }
    if (!isNow || info.mShotTimer > 0.0f || mFastShotCnt >= MAX_SAME_SHOT_NUM) {
        cShlShotReqInfo* pInfo = new (16u) cShlShotReqInfo();
        if (pInfo != nullptr) {
            pInfo->copyParam(info);
            mShlShotReqArray.add(pInfo);
            mCS.unlock();
            return nullptr;
        }
    } else {
        uShlBase* pShl = shotShell(&info);
        mFastShotCnt++;
        mCS.unlock();
        return pShl;
    }
    mCS.unlock();
    return nullptr;
}

void cpShlShotCtrl::checkShellRequest() {
    if (mpShlOwner && mpShlOwner->isMaster()) {
        for (u32 i = 0; i < 8; ++i) {
            if (!mShlReqArray[i].isSeted()) {
                continue;
            }
            const nHuman::stShellRequestMsg& msg = mShlReqArray[i].getReqMsg();
            if (msg.mShlOwnerUID != mpShlOwner->getUnitParam()) {
                continue;
            }
            cShlShotReqInfo info;
            info.mShotGroup = msg.mShotGroup;
            info.mShotIndex = msg.mShotIndex;
            info.mTargetUId = msg.mTargetUID;
            info.mLockOnIndex = msg.mLockOnIndex;
            info.setShotSts(static_cast<SHL_NET_STS>(msg.mShotSys));
            mpShlOwner->getShlShotCtrlPtr()->requestShotShell(info, false);
        }
    }
    clearShellRequestArray();
}

__attribute__((weak)) uShlBase* cpShlShotCtrl::shotShell(cpShlShotCtrl::cShlShotReqInfo* pInfo) {
    DDON_STUB("cpShlShotCtrl::shotShell")
    return nullptr;
}

void cpShlShotCtrl::requestShotShellFromResource(u32 index) {
    bool isEventSkip = true;
    if (isEventSkip) {
        if (sArea::getInstance()->getArea(2) && static_cast<aStage*>(sArea::getInstance()->getArea(2))->isEventBusy()) {
            return;
        }
    }
    if (mprShotReqInfo2) {
        bool isShot = requestShotShellFromResource2(index);
        if (isShot) {
            return;
        }
    }
    if (mprShotReqInfo == nullptr) {
        return;
    }
    if (mprShotReqInfo->getDataNum() <= index) {
        return;
    }
    cShotReqInfo* pSri = mprShotReqInfo->getData(index);
    if (pSri == nullptr) {
        return;
    }
    cShlShotReqInfo info;
    info.mShotGroup = pSri->mShotGroup;
    info.mShotIndex = pSri->mShotIndex;
    if (mpModel == nullptr) {
        return;
    }
    uDDOModel* pMod = pSri->mSetTarget ? mpModel->getTarget() : mpModel;
    if (pMod && pMod->isEnable()) {
        MtMatrix mat;
        MtVector3 vec;
        vec.x = pSri->mOffsetDir.x * 0.0174532942f;
        vec.y = pSri->mOffsetDir.y * 0.0174532942f;
        vec.z = pSri->mOffsetDir.z * 0.0174532942f;
        mat.setRotateZXY(vec);
        MtQuaternion quat;
        quat.setRotationMatrix(mat);
        if (quat.w < 0.0f) {
            quat *= -1.0f;
        }
        if (pSri->mJointNo != 255 && pMod->getJointFromNo(pSri->mJointNo)) {
            if (pSri->mIsConst) {
                info.mIsConst = pSri->mIsConst;
                info.mConstUId = pMod->getUnitParam();
                info.mConstJoint = pSri->mJointNo;
                info.mPos = pSri->mOffsetPos;
                info.mDirection = quat.getDirection().normalizeFast();
            } else {
                MtMatrix mat2 = pMod->getWorldMatrix(-1);
                mat2.m[3] = MtVector4::Zero;
                MtVector4 offset = pSri->mOffsetPos.transform(mat2);
                info.mPos = pMod->getJointFromNo(pSri->mJointNo)->getWorldPos() + offset;
                quat *= pMod->mQuat;
                info.mDirection = quat.getDirection().normalizeFast();
            }
        } else {
            MtMatrix mat2 = pMod->getWorldMatrix(-1);
            mat2.m[3] = MtVector4::Zero;
            MtVector4 offset = pSri->mOffsetPos.transform(mat2);
            info.mPos = pMod->getWorldPos() + offset;
            quat *= pMod->mQuat;
            info.mDirection = quat.getDirection().normalizeFast();
        }
        info.mpTarget = mpModel->getTarget();
        info.mTargetPos = mpModel->getTargetPos();
        if (pSri->mIsLockOnTarget) {
            cpLockOn::cLockOnTarget* pLockOn = sLockOnManager::getInstance()->getLockOnTarget(info.mpTarget);
            if (pLockOn) {
                info.mLockOnIndex = pLockOn->mObjectID;
            }
        }
        info.addShotSts(SHL_NET_FILTER_DIR);
    } else {
        MtQuaternion quat;
        info.mPos = mpModel->getTargetPos();
        quat = mpModel->mQuat;
        info.mDirection = quat.getDirection().normalizeFast();
        info.mpTarget = mpModel->getTarget();
        info.mTargetPos = mpModel->getTargetPos();
        info.addShotSts(SHL_NET_FILTER_DIR);
    }
    if (mpModel->getObjCollisionPtr()) {
        mpModel->getObjCollisionPtr()->makeSharedUID();
        info.copySharedUID(mpModel->getObjCollisionPtr());
    }
    requestShotShell(info, false);
}

__attribute__((weak)) bool cpShlShotCtrl::requestShotShellFromResource2(u32 index) {
    DDON_STUB("cpShlShotCtrl::requestShotShellFromResource2")
    return {};
}

void cpShlShotCtrl::cShlShotReqInfo::copySharedUID(cpObjCollisionBase* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    mSharedUID[0] = pSrc->mSharedUID[0];
    mSharedUID[1] = pSrc->mSharedUID[1];
    mSharedUID[2] = pSrc->mSharedUID[2];
    mSharedUID[3] = pSrc->mSharedUID[3];
    mSharedUID[4] = pSrc->mSharedUID[4];
    mSharedUID[5] = pSrc->mSharedUID[5];
    mSharedUID[6] = pSrc->mSharedUID[6];
    mSharedUID[7] = pSrc->mSharedUID[7];
}

__attribute__((weak)) bool cpShlShotCtrl::selectShotInfo(u32 index, cShotReqInfo2::SHOT_REQ_INFO* info) {
    DDON_STUB("cpShlShotCtrl::selectShotInfo")
    return {};
}

void cpShlShotCtrl::cShlShotReqInfo::copyParam(const cpShlShotCtrl::cShlShotReqInfo& info) {
    mPos.x = info.mPos.x;
    mPos.y = info.mPos.y;
    mPos.z = info.mPos.z;
    mPos.pad_ = 0.0f;
    mDirection.x = info.mDirection.x;
    mDirection.y = info.mDirection.y;
    mDirection.z = info.mDirection.z;
    mDirection.pad_ = 0.0f;
    mTargetPos.x = info.mTargetPos.x;
    mTargetPos.y = info.mTargetPos.y;
    mTargetPos.z = info.mTargetPos.z;
    mTargetPos.pad_ = 0.0f;
    mTargetUId = info.mTargetUId;
    mLockOnIndex = info.mLockOnIndex;
    mShlUId = info.mShlUId;
    mShotGroup = info.mShotGroup;
    mShotIndex = info.mShotIndex;
    mShotTimer = info.mShotTimer;
    mIsCalcDirTargetPos = info.mIsCalcDirTargetPos;
    mShotSts_Guard = info.getShotStsPrivate();
    mIsInherit = info.mIsInherit;
    mIsNotifyDelete = info.mIsNotifyDelete;
    mWork = info.mWork;
    const bool t0 = info.mIsUseShotCoordMatrix;
    mIsUseShotCoordMatrix = t0;
    if (t0) {
        mShlMatrix.m[0].x = info.mShlMatrix.m[0].x;
        mShlMatrix.m[0].y = info.mShlMatrix.m[0].y;
        mShlMatrix.m[0].z = info.mShlMatrix.m[0].z;
        mShlMatrix.m[0].w = info.mShlMatrix.m[0].w;
        mShlMatrix.m[1] = info.mShlMatrix.m[1];
        mShlMatrix.m[2] = info.mShlMatrix.m[2];
        mShlMatrix.m[3] = info.mShlMatrix.m[3];
    }
    mIsConst = info.mIsConst;
    mConstUId = info.mConstUId;
    mConstJoint = info.mConstJoint;
    mSharedUID[0] = info.mSharedUID[0];
    mSharedUID[1] = info.mSharedUID[1];
    mSharedUID[2] = info.mSharedUID[2];
    mSharedUID[3] = info.mSharedUID[3];
    mSharedUID[4] = info.mSharedUID[4];
    mSharedUID[5] = info.mSharedUID[5];
    mSharedUID[6] = info.mSharedUID[6];
    mSharedUID[7] = info.mSharedUID[7];
}

void cpShlShotCtrl::setShlParamList(rShlParamList* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprShlParamList) {
        return;
    }
    if (mprShlParamList != nullptr) {
        mprShlParamList->release();
        mprShlParamList = nullptr;
    }
    mprShlParamList = pParam;
    pParam->addRef();
}

void cpShlShotCtrl::setCommonShlParamList(rShlParamList* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mpCommonShlParamList) {
        return;
    }
    if (mpCommonShlParamList != nullptr) {
        mpCommonShlParamList->release();
        mpCommonShlParamList = nullptr;
    }
    mpCommonShlParamList = pParam;
    pParam->addRef();
}

void cpShlShotCtrl::setShotReqInfo(rShotReqInfo* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprShotReqInfo) {
        return;
    }
    if (mprShotReqInfo != nullptr) {
        mprShotReqInfo->release();
        mprShotReqInfo = nullptr;
    }
    mprShotReqInfo = pParam;
    pParam->addRef();
}

void cpShlShotCtrl::setShotReqInfo2(rShotReqInfo2* pParam) {
    if (pParam == nullptr) {
        return;
    }
    if (pParam == mprShotReqInfo2) {
        return;
    }
    if (mprShotReqInfo2 != nullptr) {
        mprShotReqInfo2->release();
        mprShotReqInfo2 = nullptr;
    }
    mprShotReqInfo2 = pParam;
    pParam->addRef();
}

void cpShlShotCtrl::cShlShotReqInfo::createProperty(MtPropertyList& s) {
}

void cpShlShotCtrl::registShellRequestMsg(const nHuman::stShellRequestMsg& srcMsg) {
    for (u32 i = 0; i < mShlReqArray.size(); i++) {
        if (mShlReqArray[i].isSeted()) {
            continue;
        }
        mShlReqArray[i].setReqMsg(srcMsg);
        break;
    }
}

const MtDTI& cpShlShotCtrl::cShlShotReqInfo::getDTI() const {
    return cpShlShotCtrl::cShlShotReqInfo::DTI;
}

const MtDTI& cpShlShotCtrl::getDTI() const {
    return cpShlShotCtrl::DTI;
}

template MtTypedArray<cpShlShotCtrl::cShlShotReqInfo>::~MtTypedArray();

