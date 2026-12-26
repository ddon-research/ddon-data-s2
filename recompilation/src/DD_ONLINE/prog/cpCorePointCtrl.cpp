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

const MtDTI& cCorePointInfo::getDTI() const {
    return cCorePointInfo::DTI;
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

__attribute__((weak)) void cCorePointInfo::move() {
    DDON_STUB("cCorePointInfo::move")
    /* stub */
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

MtObject* cCorePointInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointInfo;
}

const MtDTI& cCorePointReqestInfo::getDTI() const {
    return cCorePointReqestInfo::DTI;
}

MtObject* cCorePointReqestInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointReqestInfo;
}

const MtDTI& cpCorePointCtrl::getDTI() const {
    return cpCorePointCtrl::DTI;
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
    // Approximate from the ELF
    this->cpComponent::setup();
    uEnemy* t1 = mpEnemy;
    if (t1 != nullptr) {
        t1->uDDOModel::before.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpCorePointCtrl::before, "");
        t1->uDDOModel::update.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpCorePointCtrl::update, "");
        cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
        if (pRootComponent != nullptr) {
            pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpCorePointCtrl::compMoveAfter, "");
        }
    } else {
        cpRootComponent* pRootComponent = static_cast<cpRootComponent*>(getRootComponent());
        if (pRootComponent != nullptr) {
            pRootComponent->compMoveAfter.cDelegateCore<void, void (MtObject::*)()>::add(static_cast<MtObject*>(this), &::cpCorePointCtrl::compMoveAfter, "");
        }
    }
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
    // Approximate from the ELF
    this->cpComponent::updatePtr();
    if (mpEnemy != nullptr) {
        if (!mpEnemy->isEnable()) {
            mpEnemy = nullptr;
        }
    }
    u32 v0_0 = mActiveCorePointArray.mLength;
    if (static_cast<int>(v0_0) > 0) {
        for (s32 i = 0;;) {
            if (mActiveCorePointArray.getBuffer()[i] != nullptr) {
                if (static_cast<cCorePointInfo*>(mActiveCorePointArray.getBuffer()[i])->mpEnemy != nullptr) {
                    if (!static_cast<cCorePointInfo*>(mActiveCorePointArray.getBuffer()[i])->mpEnemy->isEnable()) {
                        static_cast<cCorePointInfo*>(mActiveCorePointArray.getBuffer()[i])->mpEnemy = nullptr;
                    }
                }
            }
            if ((i + 1) < static_cast<int>(v0_0)) {
                i = i + 1;
            } else {
                break;
            }
        }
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

void cpCorePointCtrl::before() {
}

__attribute__((weak)) void cpCorePointCtrl::update() {
    DDON_STUB("cpCorePointCtrl::update")
    /* stub */
}

void cpCorePointCtrl::compMoveAfter() {
    mIsEnableCorePointReqOld = mIsEnableCorePointReq;
    mIsEnableCorePointReq = true;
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

bool cpCorePointCtrl::isCorePointActive(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const {
    // Approximate from the ELF
    u32 v3_1 = mActiveCorePointArray.mLength;
    bool b12_0;
    if (v3_1 == 0) {
        b12_0 = false;
    } else {
        if (coreType == nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL) {
            u32 v8_1 = v3_1;
            unsigned int i8_3 = 0;
            u32 v9_1;
            for (;;) {
                MtObject* t1 = mActiveCorePointArray.mpArray[i8_3];
                if (t1 == nullptr) {
                    v9_1 = v8_1;
                } else {
                    const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(t1);
                    if (pInfo->mRegionNo != static_cast<int>(regionNo)) {
                        v9_1 = v8_1;
                    } else {
                        if (nRegionStatus::isCorePointErosionTentacle(pInfo->mCorePointType)) {
                            b12_0 = true;
                            return b12_0;
                        } else {
                            if (pInfo->mCorePointType == nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL) {
                                b12_0 = true;
                                return b12_0;
                            } else {
                                v9_1 = mActiveCorePointArray.mLength;
                            }
                        }
                    }
                }
                if ((i8_3 + 1u) < v9_1) {
                    v8_1 = v9_1;
                    i8_3 += 1u;
                } else {
                    break;
                }
            }
        } else {
            if (coreType == nRegionStatus::CORE_POINT_TYPE_EROSION_ALL) {
                u32 v0_1 = v3_1;
                unsigned int i0_3 = 0;
                u32 v1_1;
                for (;;) {
                    MtObject* t0 = mActiveCorePointArray.mpArray[i0_3];
                    if (t0 == nullptr) {
                        v1_1 = v0_1;
                    } else {
                        const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(t0);
                        if (pInfo->mRegionNo != static_cast<int>(regionNo)) {
                            v1_1 = v0_1;
                        } else {
                            if (nRegionStatus::isCorePointErosion(pInfo->mCorePointType)) {
                                b12_0 = true;
                                return b12_0;
                            } else {
                                if (pInfo->mCorePointType == nRegionStatus::CORE_POINT_TYPE_EROSION_ALL) {
                                    b12_0 = true;
                                    return b12_0;
                                } else {
                                    v1_1 = mActiveCorePointArray.mLength;
                                }
                            }
                        }
                    }
                    if ((i0_3 + 1u) < v1_1) {
                        v0_1 = v1_1;
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            } else {
                if (coreType == nRegionStatus::CORE_POINT_TYPE_ALL) {
                    MtObject* * v3_2 = mActiveCorePointArray.mpArray;
                    for (unsigned int i3_3 = 0;;) {
                        const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(v3_2[i3_3]);
                        if (pInfo != nullptr) {
                            if (pInfo->mRegionNo == static_cast<int>(regionNo)) {
                                b12_0 = true;
                                return b12_0;
                            }
                        }
                        if ((i3_3 + 1u) < v3_1) {
                            i3_3 = i3_3 + 1u;
                        } else {
                            break;
                        }
                    }
                } else {
                    MtObject* * v6_3 = mActiveCorePointArray.mpArray;
                    for (unsigned int i6_4 = 0;;) {
                        const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(v6_3[i6_4]);
                        if (pInfo != nullptr) {
                            if (pInfo->mRegionNo == static_cast<int>(regionNo)) {
                                if (pInfo->mCorePointType == coreType) {
                                    b12_0 = true;
                                    return b12_0;
                                }
                            }
                        }
                        if ((i6_4 + 1u) < v3_1) {
                            i6_4 = i6_4 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        b12_0 = false;
    }
    return b12_0;
}

bool cpCorePointCtrl::isCorePointActive(nRegionStatus::CORE_POINT_TYPE coreType) const {
    // Approximate from the ELF
    u32 v0_1 = mActiveCorePointArray.mLength;
    bool b5_0;
    if (v0_1 == 0) {
        b5_0 = false;
    } else {
        if (coreType != nRegionStatus::CORE_POINT_TYPE_ALL) {
            u32 v2_1 = v0_1;
            unsigned int i2_3 = 0;
            u32 v3_1;
            for (;;) {
                MtObject* t0 = mActiveCorePointArray.mpArray[i2_3];
                if (t0 == nullptr) {
                    v3_1 = v2_1;
                } else {
                    if (coreType == nRegionStatus::CORE_POINT_TYPE_EROSION_ALL) {
                        const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(t0);
                        if (nRegionStatus::isCorePointErosion(pInfo->mCorePointType)) {
                            b5_0 = true;
                            return b5_0;
                        } else {
                            if (pInfo->mCorePointType == coreType) {
                                b5_0 = true;
                                return b5_0;
                            } else {
                                v3_1 = mActiveCorePointArray.mLength;
                            }
                        }
                    } else {
                        if (coreType == nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL) {
                            const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(t0);
                            if (nRegionStatus::isCorePointErosionTentacle(pInfo->mCorePointType)) {
                                b5_0 = true;
                                return b5_0;
                            } else {
                                if (pInfo->mCorePointType == coreType) {
                                    b5_0 = true;
                                    return b5_0;
                                } else {
                                    v3_1 = mActiveCorePointArray.mLength;
                                }
                            }
                        } else {
                            const cCorePointInfo* pInfo = static_cast<const cCorePointInfo*>(t0);
                            if (pInfo->mCorePointType == coreType) {
                                b5_0 = true;
                                return b5_0;
                            } else {
                                v3_1 = mActiveCorePointArray.mLength;
                            }
                        }
                    }
                }
                if ((i2_3 + 1u) < v3_1) {
                    v2_1 = v3_1;
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        } else {
            MtObject* * v0_2 = mActiveCorePointArray.mpArray;
            for (unsigned int i0_3 = 0;;) {
                if (v0_2[i0_3] != nullptr) {
                    b5_0 = true;
                    return b5_0;
                } else {
                    if ((i0_3 + 1u) < v0_1) {
                        i0_3 = i0_3 + 1u;
                    } else {
                        break;
                    }
                }
            }
        }
        b5_0 = false;
    }
    return b5_0;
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

__attribute__((weak)) MtVector3 cpCorePointCtrl::getActiveCorePointPos(const cCorePointInfo* pInfo) const {
    DDON_STUB("cpCorePointCtrl::getActiveCorePointPos")
    __builtin_unreachable();
}

__attribute__((weak)) void cpCorePointCtrl::requestCorePointActive(const cCorePointReqestInfo& info) {
    DDON_STUB("cpCorePointCtrl::requestCorePointActive")
    /* stub */
}

__attribute__((weak)) void cpCorePointCtrl::reqCorePointAllActive(f32 times, nRegionStatus::CORE_POINT_TYPE coreType) {
    DDON_STUB("cpCorePointCtrl::reqCorePointAllActive")
    /* stub */
}

__attribute__((weak)) void cpCorePointCtrl::requestCorePointAddTime(u32 regionNo, f32 addTime) {
    DDON_STUB("cpCorePointCtrl::requestCorePointAddTime")
    /* stub */
}

__attribute__((weak)) u32 cpCorePointCtrl::getCorePointColNum(nRegionStatus::CORE_POINT_TYPE coreType) {
    DDON_STUB("cpCorePointCtrl::getCorePointColNum")
    return {};
}

__attribute__((weak)) void cpCorePointCtrl::registActiveCorePoint(const cCorePointReqestInfo& info, s32 corePointID, nRegionStatus::CORE_POINT_TYPE coreType, bool isSend) {
    DDON_STUB("cpCorePointCtrl::registActiveCorePoint")
    /* stub */
}

__attribute__((weak)) void cpCorePointCtrl::reNewActiveCorePoint(cCorePointInfo* pOldInfo, const cCorePointReqestInfo& info, bool isSend) {
    DDON_STUB("cpCorePointCtrl::reNewActiveCorePoint")
    /* stub */
}

void cpCorePointCtrl::eraseActiveCorePointFromIndex(s32 index) {
    if (index < 0) {
        return;
    }
    mActiveCorePointArray[index]->final();
    mActiveCorePointArray[index]->executeErase();
    mActiveCorePointArray.erase(index);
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

__attribute__((weak)) void cpCorePointCtrl::checkRequestCore(const cCorePointReqestInfo& info, bool isSend) {
    DDON_STUB("cpCorePointCtrl::checkRequestCore")
    /* stub */
}

__attribute__((weak)) void cpCorePointCtrl::receiveCorePointMsg(bool recvFlag) {
    DDON_STUB("cpCorePointCtrl::receiveCorePointMsg")
    /* stub */
}

void cpCorePointCtrl::receiveCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& msg) {
    cCorePointReqestInfo info;
    info.mRegionNo = msg.mRegionCorePointID >> 8;
    info.mActiveTime = static_cast<f32>(msg.mActiveTimer) * sMain::getInstance()->getFps();
    requestCorePointActive(info);
}

MtObject* cpCorePointCtrl::MyDTI::newInstance() const {
    return new (16u) cpCorePointCtrl;
}

inline cCorePointReqestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointReqestInfo::MyDTI cCorePointReqestInfo::DTI("cCorePointReqestInfo", &::MtObject::DTI, 40ul, 0u, 0u);

inline cCorePointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointInfo::MyDTI cCorePointInfo::DTI("cCorePointInfo", &::MtObject::DTI, 72ul, 0u, 0u);

inline cpCorePointCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCorePointCtrl::MyDTI cpCorePointCtrl::DTI("cpCorePointCtrl", &::cpComponent::DTI, 784ul, 0u, 0u);

template MtTypedArray<cCorePointInfo>::~MtTypedArray();

