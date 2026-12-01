// Reconstructed from the game's DWARF debug information.
#include <new>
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
#include "cParentRegionStatus.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpEffectProvider.h"
#include "cpErosionEnemyBase.h"
#include "cpHpDamageCtrl.h"
#include "cpObjCollision.h"
#include "nDDOUtility.h"
#include "nRegionStatus.h"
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

__attribute__((weak)) void cCorePointInfo::init() {
    DDON_STUB("cCorePointInfo::init")
    /* stub */
}

__attribute__((weak)) void cCorePointInfo::move() {
    DDON_STUB("cCorePointInfo::move")
    /* stub */
}

__attribute__((weak)) void cCorePointInfo::eraseMyMsgFromContext() {
    DDON_STUB("cCorePointInfo::eraseMyMsgFromContext")
    /* stub */
}

inline cCorePointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointInfo::MyDTI cCorePointInfo::DTI("cCorePointInfo", &::MtObject::DTI, 72ul, 0u, 0u);

MtObject* cCorePointInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointInfo;
}

const MtDTI& cCorePointReqestInfo::getDTI() const {
    return cCorePointReqestInfo::DTI;
}

inline cCorePointReqestInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCorePointReqestInfo::MyDTI cCorePointReqestInfo::DTI("cCorePointReqestInfo", &::MtObject::DTI, 40ul, 0u, 0u);

MtObject* cCorePointReqestInfo::MyDTI::newInstance() const {
    return new (16u) cCorePointReqestInfo;
}

const MtDTI& cpCorePointCtrl::getDTI() const {
    return cpCorePointCtrl::DTI;
}

void* cpCorePointCtrl::operator new(size_t sz, u32 align) {
    return cpCorePointCtrl::getAllocator()->memAlloc(sz, align, cpCorePointCtrl::DTI.getID());
}

cpCorePointCtrl::cpCorePointCtrl() {
    DDON_STUB("cpCorePointCtrl::cpCorePointCtrl")
    /* stub */
}

cpCorePointCtrl::~cpCorePointCtrl() {
}

__attribute__((weak)) void cpCorePointCtrl::setup() {
    DDON_STUB("cpCorePointCtrl::setup")
    /* stub */
}

void cpCorePointCtrl::kill() {
    // Approximate from the ELF
    if (static_cast<int>(mActiveCorePointArray.mLength) > 0) {
        u32 v0_0 = mActiveCorePointArray.mLength;
        s32 i = 0;
        u32 v1_0;
        for (;;) {
            MtObject* t0 = mActiveCorePointArray.getBuffer()[i];
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8)) == 0) {
                    v1_0 = v0_0;
                } else {
                    static_cast<sEffectExt*>(sEffect::getInstance())->endEffect(reinterpret_cast<cEfcHandle*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8)), 1u);
                    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8) = 0;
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
    // Approximate from the ELF
    if (static_cast<int>(mActiveCorePointArray.mLength) > 0) {
        for (s32 i = 0;;) {
            MtObject* t0 = mActiveCorePointArray.getBuffer()[i];
            if (t0 != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8)) != 0) {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->isInvalidHandle(reinterpret_cast<cEfcHandle*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8)))) {
                        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8)) + 96) = 0;
                        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 8) = 0;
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

__attribute__((weak)) void cpCorePointCtrl::before() {
}

__attribute__((weak)) void cpCorePointCtrl::update() {
    DDON_STUB("cpCorePointCtrl::update")
    /* stub */
}

void cpCorePointCtrl::compMoveAfter() {
    mIsEnableCorePointReqOld = mIsEnableCorePointReq;
    mIsEnableCorePointReq = true;
}

__attribute__((weak)) bool cpCorePointCtrl::isCorePoint(u32 regionNo, nRegionStatus::CORE_POINT_TYPE coreType) const {
    DDON_STUB("cpCorePointCtrl::isCorePoint")
    return {};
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
                    if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 32)) != regionNo) {
                        v9_1 = v8_1;
                    } else {
                        if (nRegionStatus::isCorePointErosionTentacle(static_cast<nRegionStatus::CORE_POINT_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 48)))) {
                            b12_0 = true;
                            return b12_0;
                        } else {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 48)) == 13) {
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
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 32)) != regionNo) {
                            v1_1 = v0_1;
                        } else {
                            if (nRegionStatus::isCorePointErosion(static_cast<nRegionStatus::CORE_POINT_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)))) {
                                b12_0 = true;
                                return b12_0;
                            } else {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)) == 12) {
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
                        if (v3_2[i3_3] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v3_2[i3_3]) + 32)) == regionNo) {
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
                        if (v6_3[i6_4] != nullptr) {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_3[i6_4]) + 32)) == regionNo) {
                                if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v6_3[i6_4]) + 48)) == static_cast<unsigned int>(coreType)) {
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
                        if (nRegionStatus::isCorePointErosion(static_cast<nRegionStatus::CORE_POINT_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)))) {
                            b5_0 = true;
                            return b5_0;
                        } else {
                            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)) == static_cast<unsigned int>(coreType)) {
                                b5_0 = true;
                                return b5_0;
                            } else {
                                v3_1 = mActiveCorePointArray.mLength;
                            }
                        }
                    } else {
                        if ((coreType == nRegionStatus::CORE_POINT_TYPE_EROSION_TENTACLE_ALL) && nRegionStatus::isCorePointErosionTentacle(static_cast<nRegionStatus::CORE_POINT_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)))) {
                            b5_0 = true;
                            return b5_0;
                        }
                        if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 48)) == static_cast<unsigned int>(coreType)) {
                            b5_0 = true;
                            return b5_0;
                        } else {
                            v3_1 = mActiveCorePointArray.mLength;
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

__attribute__((weak)) u32 cpCorePointCtrl::getCorePointActiveNum(nRegionStatus::CORE_POINT_TYPE coreType) const {
    DDON_STUB("cpCorePointCtrl::getCorePointActiveNum")
    return {};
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

__attribute__((weak)) void cpCorePointCtrl::eraseActiveCorePointFromIndex(s32 index) {
    DDON_STUB("cpCorePointCtrl::eraseActiveCorePointFromIndex")
    /* stub */
}

__attribute__((weak)) void cpCorePointCtrl::checkOwnerStatus() {
    DDON_STUB("cpCorePointCtrl::checkOwnerStatus")
    /* stub */
}

void cpCorePointCtrl::checkSlaveMsg() {
    // Approximate from the ELF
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

__attribute__((weak)) void cpCorePointCtrl::receiveCorePointSlaveMsg(const nRegionStatus::stCorePointSlaveMsg& msg) {
    DDON_STUB("cpCorePointCtrl::receiveCorePointSlaveMsg")
    /* stub */
}

inline cpCorePointCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpCorePointCtrl::MyDTI cpCorePointCtrl::DTI("cpCorePointCtrl", &::cpComponent::DTI, 784ul, 0u, 0u);

__attribute__((weak)) MtObject* cpCorePointCtrl::MyDTI::newInstance() const {
    DDON_STUB("cpCorePointCtrl::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<cCorePointInfo>::~MtTypedArray();

