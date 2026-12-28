// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cpCorePointCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cChildRegionStatus.h"
#include "cContextInterface.h"
#include "cCorePointMsg.h"
#include "cDelegate.h"
#include "cEfcHandle.h"
#include "cParentRegionStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpErosionEnemy.h"
#include "cpErosionEnemyBase.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "cpRootComponent.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nRegionStatus.h"
#include "../../generated/shared/nSound.constants.h"
#include "rEffectProvider.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sWorkRate.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cCorePointReqestInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointReqestInfo;
}

MtObject* cCorePointInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointInfo;
}

void cCorePointInfo::init() {
    if (mpCorePointCtrl == nullptr || mpEnemy == nullptr) {
        return;
    }
    cChildRegionStatus* pRegion = nullptr;
    if (mpCorePointCtrl->mpEnemy != nullptr && mpCorePointCtrl->mpEnemy->getHpDamageCtrlPtr() != nullptr) {
        pRegion = mpCorePointCtrl->mpEnemy->getHpDamageCtrlPtr()->findChildRegionFromNo(mRegionNo);
    }
    if (pRegion == nullptr) {
        mEraseFlag = true;
        return;
    }
    
    mParentRegionNo = pRegion->mParentNo[0];
    rEffectProvider* pEPV = mpEnemy->mpEffectProvider->getResource(cpEffectProvider::EPV_TYPE_COMMON);
    s32 JointNo = pRegion->mCoreJointNo;
    s32 IndexNo = pRegion->mCoreEpvIndex;
    s32 ElementNo = pRegion->mCoreEpvElementNo;
    sEffectExt::EfcParam param;
    mpEnemy->getWorldMatrix(JointNo);
    param.setParent(mpEnemy, JointNo);
    param.setPos(pRegion->mCoreJointOffset);
    mpEfcHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(pEPV, IndexNo, ElementNo, param, mpEnemy);
    if (!nRegionStatus::isCorePointErosionTentacle(mCorePointType)) {
        static_cast<sSoundExt*>(sSound::getInstance())->requestSe(
            static_cast<sSoundExt*>(sSound::getInstance())->getGameBuffResource(), 2400u,
            reinterpret_cast<uintptr>(mpEnemy), mpEnemy, JointNo, 0u, nullptr, nullptr);
    }
}

void cCorePointInfo::move() {
    mActiveTimer -= sWorkRate::getInstance()->getGameDeltaTime();
    if (mActiveTimer < 0.0f) {
        mActiveTimer = 0.0f;
        requestErase();
    } else if (!mpCorePointCtrl->isEnableCorePointActive(mCorePointType)) {
        requestErase();
    }
}

void cCorePointInfo::eraseMyMsgFromContext() {
    if (mpEnemy != nullptr && mpCorePointCtrl != nullptr) {
        cContextInterface& context = mpEnemy->mContextInterface;
        s32 MyIndex = findMyIndexFromContext();
        if (MyIndex >= 0) {
            cContextInterface::eraseCorePointMsg(context.mpContextInstance, context.mpContextCharacter, MyIndex);
        }
    }
}

MtObject* cpCorePointCtrl::MyDTI::newInstance() const {
    return new (16u) cpCorePointCtrl;
}

void* cpCorePointCtrl::operator new(size_t sz, u32 align) {
    return cpCorePointCtrl::getAllocator()->memAlloc(sz, align, cpCorePointCtrl::DTI.getID());
}

cpCorePointCtrl::cpCorePointCtrl() : mpEnemy(nullptr), mIsEnableCorePointReq(true), mIsEnableCorePointReqOld(true), mIsReceiveMsg(false), mIsWaitTimerActive(false), mSlaveMsgWaitTimer(0.0f), mSlaveMsgWaitTimeMax(30.0f) {
    mActiveCorePointArray.clear(true);
    mActiveCorePointArray.setAutoDelete(true);
    mSlaveMsgMode = MODE_NONE;
    clearReqestInfo();
}

cpCorePointCtrl::~cpCorePointCtrl() {
}

void cpCorePointCtrl::setup() {
    cpComponent::setup();
    if (mpEnemy != nullptr) {
        uDDOModel* pModel = mpEnemy;
        pModel->before.add(this, &cpCorePointCtrl::before, "");
        pModel->update.add(this, &cpCorePointCtrl::update, "");
    }
    cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
    if (pRootComponent != nullptr) {
        pRootComponent->compMoveAfter.add(this, &cpCorePointCtrl::compMoveAfter, "");
    }
}

void cpCorePointCtrl::before() {
}

void cpCorePointCtrl::update() {
    if (mpEnemy == nullptr) {
        return;
    }
    checkCorePointID();
    checkOwnerStatus();
    checkErase();
    checkSlaveMsg();
    checkRequest();
    clearReqestInfo();
    if (mIsReceiveMsg) {
        checkReceiveMsg();
        mIsReceiveMsg = false;
    }
    callUpdate();
}

void cpCorePointCtrl::compMoveAfter() {
    mIsEnableCorePointReqOld = mIsEnableCorePointReq;
    mIsEnableCorePointReq = true;
}

void cpCorePointCtrl::kill() {
    if (static_cast<int>(mActiveCorePointArray.mLength) > 0) {
        u32 v0_0 = mActiveCorePointArray.mLength;
        s32 i = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mActiveCorePointArray.getBuffer()[i];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                if (static_cast<cCorePointInfo*>(t0)->mpEfcHandle == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(static_cast<cCorePointInfo*>(t0)->mpEfcHandle, 1u);
                    static_cast<cCorePointInfo*>(t0)->mpEfcHandle = nullptr;
                    v1_0 = mActiveCorePointArray.mLength;
                }
            }
            if ((i + 1) < static_cast<int>(v1_0)) {
                v0_0 = v1_0;
                i = i + 1;
            } else {
                break;
            }
        }
    }
    uEnemy* t1 = mpEnemy;
    if (t1 != nullptr) {
        cContextInterface::clearCorePointSlaveMsgAll(t1->mContextInterface.mpContextInstance, t1->mContextInterface.mpContextCharacter);
        cContextInterface::sendCorePointSlaveFlag_Off(t1->mContextInterface.mpContextInstance, t1->mContextInterface.mpContextCharacter);
    }
}

void cpCorePointCtrl::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpEnemy = static_cast<uEnemy*>(pOwner);
}

void cpCorePointCtrl::updatePtr() {
    cpComponent::updatePtr();
    nDDOUtility::updateUnitPtr<uEnemy>(&mpEnemy);
    for (s32 i = 0; i < static_cast<s32>(mActiveCorePointArray.length()); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        mActiveCorePointArray[i]->updatePtr();
    }
}

void cpCorePointCtrl::updateEfcHandle() {
    if (static_cast<int>(mActiveCorePointArray.mLength) > 0) {
        for (s32 i = 0;;) {
            MtObject* t0 = mActiveCorePointArray.getBuffer()[i];
            if (t0 != nullptr) {
                if (static_cast<cCorePointInfo*>(t0)->mpEfcHandle != nullptr) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(static_cast<cCorePointInfo*>(t0)->mpEfcHandle)) {
                        static_cast<cCorePointInfo*>(t0)->mpEfcHandle->mpOwner = nullptr;
                        static_cast<cCorePointInfo*>(t0)->mpEfcHandle = nullptr;
                    }
                }
            }
            if ((i + 1) < static_cast<int>(mActiveCorePointArray.mLength)) {
                i = i + 1;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cpCorePointCtrl::checkOwnerStatus() {
    DDON_STUB("cpCorePointCtrl::checkOwnerStatus")
    /* stub */
}

void cpCorePointCtrl::checkSlaveMsg() {
    if (mIsWaitTimerActive) {
        f32 t0 = sWorkRate::getInstance()->calc(3u);
        mSlaveMsgWaitTimer = mSlaveMsgWaitTimer - t0;
        if (0.0f > mSlaveMsgWaitTimer) {
            mSlaveMsgWaitTimer = mSlaveMsgWaitTimeMax;
            mIsWaitTimerActive = false;
        }
        if (mpEnemy->isMaster()) {
            cContextInterface::clearCorePointSlaveMsgAll(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
            mSlaveMsgMode = MODE_NONE;
            mIsWaitTimerActive = false;
            mSlaveMsgWaitTimer = mSlaveMsgWaitTimeMax;
        } else {
            if (mSlaveMsgMode == MODE_REQUEST) {
                if (!mIsWaitTimerActive) {
                    cContextInterface::sendCorePointSlaveFlag_On(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
                    mSlaveMsgMode = MODE_NONE;
                    mIsWaitTimerActive = true;
                }
            }
        }
    } else {
        if (mpEnemy->isMaster()) {
            cContextInterface::clearCorePointSlaveMsgAll(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
            mSlaveMsgMode = MODE_NONE;
            mIsWaitTimerActive = false;
            mSlaveMsgWaitTimer = mSlaveMsgWaitTimeMax;
        } else {
            if (mSlaveMsgMode == MODE_REQUEST) {
                if (!mIsWaitTimerActive) {
                    cContextInterface::sendCorePointSlaveFlag_On(mpEnemy->mContextInterface.mpContextInstance, mpEnemy->mContextInterface.mpContextCharacter);
                    mSlaveMsgMode = MODE_NONE;
                    mIsWaitTimerActive = true;
                }
            }
        }
    }
}

bool cpCorePointCtrl::isCorePointActive(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const {
    for (u32 i = 0; i < mActiveCorePointArray.length(); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        const cCorePointInfo* pInfo = mActiveCorePointArray[i];
        if (pInfo->mRegionNo != regionNo) {
            continue;
        }
        switch (coreType) {
        case nRegionStatus::CORE_POINT_TYPE_ALL:
            return true;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_ALL:
            if (nRegionStatus::isCorePointErosion(pInfo->mCorePointType)) {
                return true;
            }
            break;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL:
            if (nRegionStatus::isCorePointErosionTentacle(pInfo->mCorePointType)) {
                return true;
            }
            break;
        }
        if (pInfo->mCorePointType == coreType) {
            return true;
        }
    }
    return false;
}

bool cpCorePointCtrl::isCorePointActive(nRegionStatus::CORE_POINT_TYPE coreType) const {
    for (u32 i = 0; i < mActiveCorePointArray.length(); i++) {
        if (mActiveCorePointArray[i] == nullptr) {
            continue;
        }
        const cCorePointInfo* pInfo = mActiveCorePointArray[i];
        switch (coreType) {
        case nRegionStatus::CORE_POINT_TYPE_ALL:
            return true;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_ALL:
            if (nRegionStatus::isCorePointErosion(pInfo->mCorePointType)) {
                return true;
            }
            break;
        case nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL:
            if (nRegionStatus::isCorePointErosionTentacle(pInfo->mCorePointType)) {
                return true;
            }
            break;
        }
        if (pInfo->mCorePointType == coreType) {
            return true;
        }
    }
    return false;
}

bool cpCorePointCtrl::isCorePoint(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const {
    cpHpDamageCtrl* pHpDamageCtrl = findHpDamageCtrl();
    if (pHpDamageCtrl == nullptr) {
        return false;
    }
    cChildRegionStatus* pRegion = pHpDamageCtrl->findChildRegionFromNo(regionNo);
    if (pRegion == nullptr) {
        return false;
    }
    return isCorePoint(pRegion, coreType);
}

__attribute__((weak)) u32 cpCorePointCtrl::getCorePointNum(nRegionStatus::CORE_POINT_TYPE coreType) const {
    DDON_STUB("cpCorePointCtrl::getCorePointNum")
    return {};
}

u32 cpCorePointCtrl::getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE coreType) const {
    u32 v0_9 = mActiveCorePointArray.mLength;
    u32 b0_8;
    if (v0_9 == 0) {
        b0_8 = 0;
    } else {
        u32 i = 0;
        b0_8 = 0;
        for (;;) {
            MtObject* * t0 = mActiveCorePointArray.mpArray;
            MtObject* t1 = t0[i];
            if (t1 != nullptr) {
                cCorePointInfo* p_info = static_cast<cCorePointInfo*>(t1);
                s32 t2 = p_info->mRegionNo;
                nRegionStatus::CORE_POINT_TYPE t3 = p_info->mCorePointType;
                bool t4 = isCorePointActive(static_cast<u32>(t2), t3);
                b0_8 = b0_8 + t4;
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return b0_8;
}

const cCorePointInfo* cpCorePointCtrl::getActiveCorePointFromIndex(u32 index) const {
    if (index < mActiveCorePointArray.mLength) {
        return static_cast<const cCorePointInfo*>(mActiveCorePointArray.mpArray[index]);
    } else {
        return nullptr;
    }
}

u32 cpCorePointCtrl::getActiveCorePointArrayNum() const {
    return mActiveCorePointArray.mLength;
}

MtVector3 cpCorePointCtrl::getActiveCorePointPos(const cCorePointInfo* pInfo) const {
    if (pInfo == nullptr) {
        return MtVector3::Zero;
    }
    cEfcHandle* p_handle = pInfo->mpEfcHandle;
    if (p_handle == nullptr) {
        return MtVector3::Zero;
    }
    return static_cast<sEffectExt*>(sEffect::getInstance())->epvGetPos(p_handle);
}

void cpCorePointCtrl::requestCorePointActive(const cCorePointReqestInfo& info) {
    if (mpEnemy == nullptr) {
        return;
    }
    if (!mIsEnableCorePointReq) {
        return;
    }
    cChildRegionStatus* pRegion = findChildRegion(info.mRegionNo);
    if (pRegion == nullptr) {
        return;
    }
    if (nRegionStatus::isCorePointErosion(pRegion->mCorePointType)) {
        return;
    }
    if (!isEnableCorePointActive(pRegion->mCorePointType)) {
        return;
    }
    if (mpEnemy->isMaster()) {
        if (mCorePointReqestNum >= 8) {
            return;
        }
        for (u32 i = 0; i < 8; i++) {
            if (mReqCashArray[i].mRegionNo == info.mRegionNo) {
                return;
            }
        }
        mReqCashArray[mCorePointReqestNum].copy(info);
        mReqCashArray[mCorePointReqestNum].mCreatedTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLocalSystemTime();
        mCorePointReqestNum++;
    } else {
        cContextInterface& context = mpEnemy->mContextInterface;
        nRegionStatus::stCorePointSlaveMsg slaveMsg;
        composeToSlaveMsg(info, &slaveMsg);
        context.addCorePointSlaveMsg(slaveMsg);
        mSlaveMsgMode = MODE_REQUEST;
    }
}

void cpCorePointCtrl::reqCorePointAllActive(f32 times, nRegionStatus::CORE_POINT_TYPE coreType) {
    if (mpEnemy == nullptr) {
        return;
    }
    if (!mIsEnableCorePointReq) {
        return;
    }
    cpHpDamageCtrl* pCpHp = mpEnemy->getHpDamageCtrlPtr();
    cpObjCollisionBase* pCpObjCol = mpEnemy->getObjCollisionPtr();
    if (pCpHp == nullptr || pCpObjCol == nullptr) {
        return;
    }
    u32 regionNum = pCpHp->getChildRegionNum();
    for (u32 i = 0; i < regionNum; i++) {
        const cChildRegionStatus* pRegion = pCpHp->getChildRegion(i);
        if (pRegion == nullptr) {
            continue;
        }
        if (coreType != nRegionStatus::CORE_POINT_TYPE_ALL) {
            if (coreType == nRegionStatus::CORE_POINT_TYPE_CORE_POINT) {
                if (!isCorePoint(pRegion->mNo, coreType)) {
                    continue;
                }
            }
            if (nRegionStatus::isCorePointErosionTentacle(coreType)) {
                if (!isCorePoint(pRegion->mNo, coreType)) {
                    continue;
                }
            }
        }
        if (!pCpObjCol->isCollisionGeomActive(pRegion->mNo)) {
            continue;
        }
        if (!isEnableCorePointActive(pRegion->mCorePointType)) {
            continue;
        }
        cCorePointReqestInfo reqInfo;
        reqInfo.mRegionNo = pRegion->mNo;
        reqInfo.mActiveTime = times;
        if (mpEnemy->isMaster()) {
            if (mCorePointReqestNum >= 8) {
                continue;
            }
            mReqCashArray[mCorePointReqestNum].copy(reqInfo);
            mReqCashArray[mCorePointReqestNum].mCreatedTime = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLocalSystemTime();
            mCorePointReqestNum++;
        } else {
            cContextInterface& context = mpEnemy->mContextInterface;
            nRegionStatus::stCorePointSlaveMsg slaveMsg;
            composeToSlaveMsg(reqInfo, &slaveMsg);
            context.addCorePointSlaveMsg(slaveMsg);
            mSlaveMsgMode = MODE_REQUEST;
        }
    }
}

void cpCorePointCtrl::requestCorePointAddTime(u32 regionNo, f32 addTime) {
    if (addTime < FLT_EPSILON) {
        return;
    }
    if (!isCorePointActive(regionNo, nRegionStatus::CORE_POINT_TYPE_ALL)) {
        return;
    }
    const cCorePointInfo* pInfo = findActiveCorePoint(regionNo);
    if (pInfo == nullptr) {
        return;
    }
    f32 reqTime = addTime + pInfo->mActiveTimer;
    if (reqTime > pInfo->mActiveTimerMax) {
        reqTime = pInfo->mActiveTimerMax;
    }
    cCorePointReqestInfo reqInfo;
    reqInfo.mActiveTime = reqTime;
    reqInfo.mRegionNo = regionNo;
    requestCorePointActive(reqInfo);
}

void cpCorePointCtrl::checkRequestCore(const cCorePointReqestInfo& info, bool isSend) {
    s32 regionNo = info.mRegionNo;
    const cChildRegionStatus* pRegion = findChildRegion(regionNo);
    if (pRegion == nullptr) {
        return;
    }
    s32 index = findActiveCorePointIndex(regionNo);
    cCorePointInfo* pCorePoint = findActiveCorePointFromIndex(index);
    if (pCorePoint == nullptr) {
        registActiveCorePoint(info, pRegion->mCorePointID, pRegion->mCorePointType, isSend);
        return;
    }
    if (pRegion->mCorePointID == pCorePoint->mCorePointID) {
        reNewActiveCorePoint(pCorePoint, info, isSend);
    }
}

void cpCorePointCtrl::registActiveCorePoint(const cCorePointReqestInfo& info, s32 corePointID, nRegionStatus::CORE_POINT_TYPE coreType, bool isSend) {
    if (!isCorePoint(info.mRegionNo, nRegionStatus::CORE_POINT_TYPE_ALL)) {
        return;
    }
    
    cCorePointInfo* pNewPoint = new (16u) cCorePointInfo();
    if (pNewPoint == nullptr) {
        return;
    }
    
    pNewPoint->mpCorePointCtrl = this;
    pNewPoint->mpEnemy = mpEnemy;
    pNewPoint->mRegionNo = info.mRegionNo;
    pNewPoint->mCorePointID = corePointID;
    pNewPoint->mCorePointType = coreType;
    pNewPoint->mActiveTimer = info.mActiveTime;
    pNewPoint->mActiveTimerMax = info.mActiveTime;
    pNewPoint->mCreatedTime = info.mCreatedTime;
    
    mActiveCorePointArray.add(pNewPoint);
    
    if (isSend) {
        addCorePointMsgToCotext(pNewPoint);
    }
    
    pNewPoint->init();
}

void cpCorePointCtrl::reNewActiveCorePoint(cCorePointInfo* pOldInfo, const cCorePointReqestInfo& info, bool isSend) {
    if (pOldInfo == nullptr) {
        return;
    }
    if (!isCorePoint(info.mRegionNo, nRegionStatus::CORE_POINT_TYPE_ALL)) {
        return;
    }
    if (pOldInfo->mActiveTimer > info.mActiveTime) {
        return;
    }
    pOldInfo->eraseMyMsgFromContext();
    pOldInfo->mActiveTimer = info.mActiveTime;
    if (pOldInfo->mActiveTimer > pOldInfo->mActiveTimerMax) {
        pOldInfo->mActiveTimerMax = pOldInfo->mActiveTimer;
    }
    pOldInfo->mCreatedTime = info.mCreatedTime;
    if (isSend) {
        addCorePointMsgToCotext(pOldInfo);
    }
}

void cpCorePointCtrl::eraseActiveCorePointFromIndex(s32 index) {
    if (index < 0) {
        return;
    }
    mActiveCorePointArray[index]->final();
    mActiveCorePointArray[index]->executeErase();
    mActiveCorePointArray.erase(index);
}

void cpCorePointCtrl::receiveCorePointMsg(bool recvFlag) {
    if (mpEnemy == nullptr) {
        return;
    }
    cContextInterface& context = mpEnemy->mContextInterface;
    if (recvFlag) {
        u32 num = context.getUnSendedCorePointMsgNum();
        for (u32 i = 0; i < num; i++) {
            cCorePointMsg* pMsg = context.getUnSendedTopCorePointMsg();
            if (pMsg != nullptr) {
                receiveCorePointMsgSub(pMsg);
            }
        }
    } else {
        u32 num = context.getCorePointMsgNum();
        for (u32 i = 0; i < num; i++) {
            cCorePointMsg* pMsg = context.getCorePointMsg(i);
            if (pMsg != nullptr) {
                receiveCorePointMsgSub(pMsg);
            }
        }
    }
    for (s32 i = 0; i < static_cast<s32>(context.getCorePointMsgNum()); i++) {
        cCorePointMsg* pMsg = context.getCorePointMsg(i);
        if (pMsg != nullptr && pMsg->isEraceRequest()) {
            context.eraseCorePointMsg(i);
            i--;
        }
    }
}

void cpCorePointCtrl::receiveCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& msg) {
    cCorePointReqestInfo info;
    info.mRegionNo = msg.mRegionCorePointID >> 8;
    info.mActiveTime = static_cast<f32>(msg.mActiveTimer) * sMain::getInstance()->getFps();
    requestCorePointActive(info);
}

u32 cpCorePointCtrl::getCorePointColNum(nRegionStatus::CORE_POINT_TYPE coreType) {
    if (mpEnemy == nullptr) {
        return 0;
    }
    cpHpDamageCtrl* pCpHp = mpEnemy->getHpDamageCtrlPtr();
    cpObjCollisionBase* pCpObjCol = mpEnemy->getObjCollisionPtr();
    if (pCpHp == nullptr || pCpObjCol == nullptr) {
        return 0;
    }
    u32 ret_num = 0;
    u32 regionNum = pCpHp->getChildRegionNum();
    for (u32 i = 0; i < regionNum; i++) {
        const cChildRegionStatus* pRegion = pCpHp->getChildRegion(i);
        if (pRegion == nullptr) {
            continue;
        }
        if (!isCorePoint(pRegion->mNo, coreType)) {
            continue;
        }
        if (pCpObjCol->isCollisionGeomActive(pRegion->mNo)) {
            ret_num++;
        }
    }
    return ret_num;
}

const MtDTI& cpCorePointCtrl::getDTI() const {
    return cpCorePointCtrl::DTI;
}

const MtDTI& cCorePointInfo::getDTI() const {
    return cCorePointInfo::DTI;
}

const MtDTI& cCorePointReqestInfo::getDTI() const {
    return cCorePointReqestInfo::DTI;
}

inline cCorePointReqestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointReqestInfo::MyDTI cCorePointReqestInfo::DTI("cCorePointReqestInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline cCorePointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointInfo::MyDTI cCorePointInfo::DTI("cCorePointInfo", &::MtObject::DTI, 72ul, 0u, 0u);

inline cpCorePointCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCorePointCtrl::MyDTI cpCorePointCtrl::DTI("cpCorePointCtrl", &::cpComponent::DTI, 784ul, 0u, 0u);

template MtTypedArray<cCorePointInfo>::~MtTypedArray();

