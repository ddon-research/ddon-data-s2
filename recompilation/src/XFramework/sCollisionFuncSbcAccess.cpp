// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <ymath.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtSynchronize.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "nPhysicsThread.h"
#include "rCollision.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void sCollision::setSlopeDegree(f32 deg) {
    do {
        mSlopeDegree = deg;
        mSlopeSin = sinf((90.0f - deg) * 0.0174532942f);
        deg = mSlopeDegree;
        if (!(deg > mWallDegree)) {
            break;
        }
        mWallDegree = deg;
        mWallSin = sinf((90.0f - deg) * 0.0174532942f);
    } while (mSlopeDegree > mWallDegree);
}

void sCollision::setWallDegree(f32 deg) {
    mWallDegree = deg;
    mWallSin = _FSin(0.017453294f * (90.0f - deg), 0u, 0);
    if (mSlopeDegree > mWallDegree) {
        setSlopeDegree(deg);
    }
}

void sCollision::setCeilingDegree(f32 deg) {
    mCeilingDegree = deg;
    mCeilingSin = _FSin(0.017453294f * deg, 0u, 0);
}

void sCollision::setActive(sCollision::SBC_HANDLE SbcHandle, bool bActive) {
    if (SbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (SbcHandle < mSbcArray.mLength) {
        Sbc* p = static_cast<Sbc*>(mSbcArray.mpArray[SbcHandle]);
        if (p != nullptr) {
            p->mActive = bActive;
        }
    }
}

bool sCollision::getActive(sCollision::SBC_HANDLE SbcHandle) {
    if (SbcHandle != 0xFFFFFFFFu) {
        if (SbcHandle < mSbcArray.mLength) {
            Sbc* p = static_cast<Sbc*>(mSbcArray.mpArray[SbcHandle]);
            if (p != nullptr) {
                return p->mActive;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void sCollision::setType(sCollision::SBC_HANDLE SbcHandle, u32 NewType) {
    if (SbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (SbcHandle < mSbcArray.mLength) {
        Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[SbcHandle]);
        if (pSbc != nullptr) {
            pSbc->mScrFilter.mScrType = NewType;
        }
    }
}

u32 sCollision::getType(sCollision::SBC_HANDLE SbcHandle) {
    if (SbcHandle != 0xFFFFFFFFu) {
        if (SbcHandle < mSbcArray.mLength) {
            Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[SbcHandle]);
            if (pSbc != nullptr) {
                return pSbc->mScrFilter.mScrType;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

bool sCollision::getPartsActive(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetPartsIndex) {
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
            if (pSbc != nullptr) {
                return pSbc->mpPartsArray[TargetPartsIndex].mFlgActive;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void sCollision::setPartsActive(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetPartsIndex, bool FlagNextActive) {
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        Sbc* pSbc = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
        if (pSbc != nullptr) {
            if (TargetPartsIndex < pSbc->mPartsArrayNum) {
                if ((&pSbc->mpPartsArray[TargetPartsIndex]) != nullptr) {
                    pSbc->mpPartsArray[TargetPartsIndex].mFlgActive = FlagNextActive;
                }
            }
        }
    }
}

void sCollision::setPartsActiveID(sCollision::SBC_HANDLE TargetSbcHandle, u32 TargetResourcePartsID, bool FlagNextActive) {
    Sbc* pSbc = nullptr;
    if (TargetSbcHandle != INVALID_HANDLE && TargetSbcHandle < mSbcArray.size()) {
        pSbc = static_cast<Sbc*>(mSbcArray[TargetSbcHandle]);
    }
    if (pSbc == nullptr) {
        return;
    }
    pSbc->setPartsActiveID(TargetResourcePartsID, FlagNextActive);
}

void sCollision::setPartsActiveByIndex(u32 TargetSbcIndex, u32 TargetPartsIndex, bool FlagNextActive) {
    if (TargetSbcIndex == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcIndex < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcIndex] != nullptr) {
            if (TargetPartsIndex < (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 152))) {
                if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) != 0) {
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mSbcArray.mpArray[TargetSbcIndex]) + 144)) + (static_cast<unsigned long>(TargetPartsIndex) * 120)) + 24) = static_cast<unsigned char>(FlagNextActive);
                }
            }
        }
    }
}

bool sCollision::setMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex, MtMatrix* pmat, bool reset) {
    SBC_HANDLE SbcHandle = SbcIndex;
    return setMatrixByIndex(SbcHandle, PartsIndex, pmat, reset);
}

bool sCollision::setMatrixAll(sCollision::SBC_HANDLE SbcHandle, MtMatrix* pmat, bool reset) {
    return setMatrixAllByIndex(SbcHandle, pmat, reset);
}

bool sCollision::setMatrixAllByIndex(u32 SbcIndex, MtMatrix* pmat, bool reset) {
    if (SbcIndex >= mSbcArray.length()) {
        return false;
    }
    sCollision::Sbc* pSbc = static_cast<sCollision::Sbc*>(mSbcArray[SbcIndex]);
    if (pSbc == nullptr) {
        return false;
    }
    if (pSbc->mpRSbc == nullptr) {
        return false;
    }
    if (pmat != nullptr) {
        sCollision::cSbcMoveReserveInfoAll ReserveInfo;
        if (!ReserveInfo.registReserveInfo(*pSbc, *pmat, reset)) {
            return false;
        }
        mSbcArray.runReserveInfoRCollisionMatrixAll(ReserveInfo);
    } else {
        sCollision::cSbcMoveResetReserveInfoAll ReserveInfo;
        if (!ReserveInfo.registReserveInfo(*pSbc)) {
            return false;
        }
        mSbcArray.runReserveInfoRCollisionMatrixIdentityAll(ReserveInfo);
    }
    return true;
}

bool sCollision::reserveMatrixById(sCollision::SBC_HANDLE SbcHandle, u32 PartsID, const MtMatrix& MoveMat, bool reset) {
    const u32 SbcIndex = SbcHandle;
    Sbc* pSbc = SbcIndex < mSbcArray.size() ? static_cast<Sbc*>(mSbcArray[SbcIndex]) : nullptr;
    if (pSbc == nullptr) {
        return false;
    }
    rCollision* pRSbc = pSbc->getResourceSbc();
    if (pRSbc == nullptr) {
        return false;
    }
    bool ret = true;
    const u32 PartsNum = pRSbc->mHeader.PartsInfoNum;
    for (u32 i = 0; i < PartsNum; i++) {
        if (pRSbc->mpPartsInfo[i].Id == PartsID) {
            if (!reserveMatrixByIndexWithIndex(SbcIndex, i, MoveMat, reset)) {
                ret = false;
            }
        }
    }
    return ret;
}

bool sCollision::reserveMatrixByIdRotTransQt(sCollision::SBC_HANDLE SbcHandle, u32 PartsID, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    MtMatrix mat;
    mat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    mat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    mat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    mat.m[0].w = 0.0f;
    mat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    mat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    mat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    mat.m[1].w = 0.0f;
    mat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    mat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    mat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    mat.m[2].w = 0.0f;
    mat.m[3].x = trans.x;
    mat.m[3].y = trans.y;
    mat.m[3].z = trans.z;
    mat.m[3].w = 1.0f;
    return reserveMatrixById(SbcHandle, PartsID, mat, reset);
}

bool sCollision::reserveMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex, const MtMatrix& MoveMat, bool reset) {
    Sbc* pSbc = SbcIndex < mSbcArray.size() ? static_cast<Sbc*>(mSbcArray[SbcIndex]) : nullptr;
    if (pSbc == nullptr) {
        return false;
    }
    Sbc::Parts* pSbcParts = pSbc->getParts(PartsIndex);
    if (pSbcParts == nullptr) {
        return false;
    }
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    cSbcMoveReserveInfo ReserveInfo;
    if (!ReserveInfo.registReserveInfo(*pSbc, *pSbcParts, MoveMat, reset)) {
        return false;
    }
    cSbcMoveReserveArray& reserveArray = mSbcMoveReserveArray[ThreadIndex];
    if (reserveArray.mLength >= reserveArray.mBufsiz) {
        reserveArray.extendBuffer(reserveArray.mBufsiz + 1);
    }
    cSbcMoveReserveInfo* pArray = static_cast<cSbcMoveReserveInfo*>(reserveArray.mpParam);
    pArray[reserveArray.mLength++] = ReserveInfo;
    sceAtomicIncrement32(&mSbcMoveReserveArrayNowFrameRegistCount);
    return true;
}

bool sCollision::reserveMatrixByIndexWithIndexRotTransQt(u32 SbcIndex, u32 PartsIndex, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    MtMatrix mat;
    mat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    mat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    mat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    mat.m[0].w = 0.0f;
    mat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    mat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    mat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    mat.m[1].w = 0.0f;
    mat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    mat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    mat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    mat.m[2].w = 0.0f;
    mat.m[3].x = trans.x;
    mat.m[3].y = trans.y;
    mat.m[3].z = trans.z;
    mat.m[3].w = 1.0f;
    return reserveMatrixByIndexWithIndex(SbcIndex, PartsIndex, mat, reset);
}

bool sCollision::reserveMatrixAll(sCollision::SBC_HANDLE SbcHandle, const MtMatrix& MoveMat, bool reset) {
    return reserveMatrixAllByIndex(SbcHandle, MoveMat, reset);
}

bool sCollision::reserveMatrixAllByIndex(u32 SbcIndex, const MtMatrix& MoveMat, bool reset) {
    Sbc* pSbc = SbcIndex < mSbcArray.size() ? static_cast<Sbc*>(mSbcArray[SbcIndex]) : nullptr;
    if (pSbc == nullptr) {
        return false;
    }
    if (pSbc->getResourceSbc() == nullptr) {
        return false;
    }
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    cSbcMoveReserveInfoAll ReserveInfo;
    if (!ReserveInfo.registReserveInfo(*pSbc, MoveMat, reset)) {
        return false;
    }
    cSbcMoveReserveAllArray& reserveArray = mSbcMoveAllReserveArray[ThreadIndex];
    if (reserveArray.mLength >= reserveArray.mBufsiz) {
        reserveArray.extendBuffer(reserveArray.mBufsiz + 1);
    }
    cSbcMoveReserveInfoAll* pArray = static_cast<cSbcMoveReserveInfoAll*>(reserveArray.mpParam);
    pArray[reserveArray.mLength++] = ReserveInfo;
    sceAtomicIncrement32(&mSbcMoveAllReserveArrayNowFrameRegistCount);
    return true;
}

bool sCollision::reserveMatrixAllRotTransQt(sCollision::SBC_HANDLE SbcHandle, const MtVector3& trans, const MtQuaternion& qt, bool reset) {
    MtMatrix SetMat;
    SetMat.m[0].x = 1.0f - ((qt.y * (qt.y + qt.y)) + (qt.z * (qt.z + qt.z)));
    SetMat.m[0].y = (qt.x * (qt.y + qt.y)) + (qt.w * (qt.z + qt.z));
    SetMat.m[0].z = (qt.x * (qt.z + qt.z)) - (qt.w * (qt.y + qt.y));
    SetMat.m[0].w = 0.0f;
    SetMat.m[1].x = (qt.x * (qt.y + qt.y)) - (qt.w * (qt.z + qt.z));
    SetMat.m[1].y = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.z * (qt.z + qt.z)));
    SetMat.m[1].z = (qt.y * (qt.z + qt.z)) + (qt.w * (qt.x + qt.x));
    SetMat.m[1].w = 0.0f;
    SetMat.m[2].x = (qt.x * (qt.z + qt.z)) + (qt.w * (qt.y + qt.y));
    SetMat.m[2].y = (qt.y * (qt.z + qt.z)) - (qt.w * (qt.x + qt.x));
    SetMat.m[2].z = 1.0f - ((qt.x * (qt.x + qt.x)) + (qt.y * (qt.y + qt.y)));
    SetMat.m[2].w = 0.0f;
    SetMat.m[3].x = trans.x;
    SetMat.m[3].y = trans.y;
    SetMat.m[3].z = trans.z;
    SetMat.m[3].w = 1.0f;
    return reserveMatrixAllByIndex(SbcHandle, SetMat, reset);
}

bool sCollision::reserveResetMatrixById(sCollision::SBC_HANDLE handle, u32 PartsID) {
    return reserveResetMatrixByIdWithIndex(handle, PartsID);
}

bool sCollision::reserveResetMatrixByIdWithIndex(u32 SbcIndex, u32 PartsID) {
    Sbc* pSbc = getSbc(SbcIndex);
    if (pSbc == nullptr) {
        return false;
    }
    const rCollision* pRSbc = pSbc->getResourceSbc();
    if (pRSbc == nullptr) {
        return false;
    }
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    cSbcMoveResetReserveInfoAll ReserveInfo;
    ReserveInfo.registReserveInfo(*pSbc);
    mSbcMoveResetAllReserveArray[ThreadIndex].add(ReserveInfo);
    sceAtomicIncrement32(&mSbcMoveResetAllReserveArrayNowFrameRegistCount);
    return true;
}

bool sCollision::reserveResetMatrixByIndexWithIndex(u32 SbcIndex, u32 PartsIndex) {
    Sbc* pSbc = getSbc(SbcIndex);
    if (pSbc == nullptr) {
        return false;
    }
    Sbc::Parts* pSbcParts = pSbc->getParts(PartsIndex);
    if (pSbcParts == nullptr) {
        return false;
    }
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    cSbcMoveResetReserveInfo ReserveInfo;
    if (!ReserveInfo.registReserveInfo(*pSbc, *pSbcParts)) {
        return false;
    }
    mSbcMoveResetReserveArray[ThreadIndex].add(ReserveInfo);
    sceAtomicIncrement32(&mSbcMoveResetReserveArrayNowFrameRegistCount);
    return true;
}

bool sCollision::reserveResetMatrixAll(sCollision::SBC_HANDLE SbcHandle) {
    return reserveResetMatrixAllByIndex(SbcHandle);
}

bool sCollision::reserveResetMatrixAllByIndex(u32 SbcIndex) {
    Sbc* pSbc = getSbc(SbcIndex);
    if (pSbc == nullptr) {
        return false;
    }
    if (pSbc->getResourceSbc() == nullptr) {
        return false;
    }
    u32 ThreadIndex = sMain::getInstance()->getJobThreadIndex();
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
        if (ThreadIndex != 0xffffffff) {
            ThreadIndex += 6;
        } else {
            ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
            ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
        }
    }
    cSbcMoveResetReserveInfoAll ReserveInfo;
    ReserveInfo.registReserveInfo(*pSbc);
    mSbcMoveResetAllReserveArray[ThreadIndex].add(ReserveInfo);
    sceAtomicIncrement32(&mSbcMoveResetAllReserveArrayNowFrameRegistCount);
    return true;
}

u32 sCollision::getSbcSize() {
    return mSbcArray.mLength;
}

bool sCollision::getMatrixById(sCollision::SBC_HANDLE SbcHandle, u32 id, MtMatrix* pOutputMatrix) {
    if (pOutputMatrix != nullptr && SbcHandle != static_cast<SBC_HANDLE>(-1)) {
        if (static_cast<u32>(SbcHandle) < mSbcArray.length()) {
            Sbc* pTargetSbc = static_cast<Sbc*>(mSbcArray[static_cast<u32>(SbcHandle)]);
            if (pTargetSbc != nullptr) {
                rCollision* pRSbc = getDataFromHandle(SbcHandle);
                if (pRSbc != nullptr) {
                    const u32 PartsNum = pRSbc->mHeader.PartsInfoNum;
                    const rCollision::PartsInfo* pRPartsInfo = pRSbc->mpPartsInfo;
                    for (u32 i = 0; i < PartsNum; i++) {
                        if (pRPartsInfo[i].Id == id) {
                            *pOutputMatrix = *pTargetSbc->mpPartsArray[i].mMatrixInfo.mpaMatrix[0];
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void sCollision::setSbcOwnerFromHandle(MtObject* pOwnerObj, sCollision::SBC_HANDLE handle) {
    if (handle == INVALID_HANDLE) {
        return;
    }
    const u32 index = handle;
    if (index < mSbcArray.length() && mSbcArray[index] != nullptr) {
        static_cast<Sbc*>(mSbcArray[index])->mpOwner = pOwnerObj;
    }
}

void sCollision::setSbcActiveFromHandle(bool FlgNextActiveSetting, sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        Sbc* pTarget = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
        if (pTarget != nullptr) {
            pTarget->mActive = FlgNextActiveSetting;
        }
    }
}

bool sCollision::isSbcActiveFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            Sbc* pTarget = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
            if (pTarget != nullptr) {
                return pTarget->mActive;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 sCollision::getSbcTypeFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            Sbc* pTarget = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
            if (pTarget != nullptr) {
                return pTarget->mScrFilter.mScrType;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void sCollision::setSbcGroupByBitFromHandle(u32 NewFilterGroupBit, sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle == 0xFFFFFFFFu) {
        return;
    }
    if (TargetSbcHandle < mSbcArray.mLength) {
        if (mSbcArray.mpArray[TargetSbcHandle] != nullptr) {
            static_cast<sCollision::Sbc*>(mSbcArray.mpArray[TargetSbcHandle])->setGroupByBit(NewFilterGroupBit);
        }
    }
}

u32 sCollision::getSbcGroupByBitFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            Sbc* pTarget = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
            if (pTarget != nullptr) {
                return pTarget->mScrFilter.mScrGroup;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 sCollision::getSbcGroupByIndexFromHandle(sCollision::SBC_HANDLE TargetSbcHandle) {
    if (TargetSbcHandle != 0xFFFFFFFFu) {
        if (TargetSbcHandle < mSbcArray.mLength) {
            Sbc* pTarget = static_cast<Sbc*>(mSbcArray.mpArray[TargetSbcHandle]);
            if (pTarget != nullptr) {
                return pTarget->mScrFilter.mScrGroupIndex;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

bool sCollision::isTargetPolygon(u32 TargetPolygonAttribute, const rCollision::MaterialInfo& RSbcPolygonMaterial, u32 scr_type) {
    if ((TargetPolygonAttribute & 0x40000000u) != 0) {
        if ((RSbcPolygonMaterial.attribute & 0x40000000u) != 0) {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) == 0) {
                return false;
            }
        } else {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return false;
            }
        }
        return true;
    } else {
        if ((RSbcPolygonMaterial.attribute & 0x40000000u) != 0) {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return false;
            } else {
                return true;
            }
        } else {
            if (((TargetPolygonAttribute & RSbcPolygonMaterial.attribute) & 0x3FFFFFFFu) != 0) {
                return true;
            } else {
                return false;
            }
        }
    }
}

sCollision::cSbcHeightField::cHeightField* sCollision::getSbcHeightFieldByIndex(u32 SbcHeightFieldIndex) {
    return mSbcHeightField.getArrayElementByIndex(SbcHeightFieldIndex);
}

sCollision::cSbcHeightField::cHeightField* sCollision::getSbcHeightFieldByHandle(sCollision::SBC_HANDLE_HF SbcHeightFieldHandle) {
    return mSbcHeightField.getArrayElementByHandle(SbcHeightFieldHandle);
}

u32 sCollision::getSbcHeightFieldNum() {
    return static_cast<const sCollision::cSbcHeightField&>(mSbcHeightField).getArrayLength();
}

inline bool sCollision::setMatrixByIndex(sCollision::SBC_HANDLE SbcHandle, u32 PartsIndex, MtMatrix* pSetMatrix, bool reset) {
    if (SbcHandle == 0xffffffff) {
        return false;
    }
    if (SbcHandle >= mSbcArray.size()) {
        return false;
    }
    Sbc* pSbc = static_cast<Sbc*>(mSbcArray[SbcHandle]);
    if (pSbc == nullptr) {
        return false;
    }
    if (pSetMatrix != nullptr && pSbc->mpRSbc == nullptr) {
        return false;
    }
    return setMatrixCore(*pSbc, PartsIndex, pSetMatrix, reset);
}

inline sCollision::Sbc::Parts::Parts(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    initialize(pSbc, PartsIndex);
}

inline void sCollision::Sbc::Parts::initialize(sCollision::Sbc* pSbc, u32 PartsIndex) {
    // unproven
    mpDBVTNode = nullptr;
    mDBVTType = sCollision::Sbc::DBVT_TYPE_NONE;
    mFlgActive = true;
    mpOwnerSbc = pSbc;
    mPartsIndex = PartsIndex;
}

