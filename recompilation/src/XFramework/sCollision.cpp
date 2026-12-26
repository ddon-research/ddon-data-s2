// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "sCollision.h"
#include "../MT/MtCollection.h"
#include "../MT/MtCollision.h"
#include "../MT/MtCollisionAllocator.h"
#include "../MT/MtCollisionMath.h"
#include "../MT/MtCollisionUtil.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomLineSegment.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeomTriangle.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSynchronize.h"
#include "cBVHCollision.h"
#include "cDynamicBVHCollision.h"
#include "cSystem.h"
#include "nCollision.h"
#include "nCollisionNode.h"
#include "rCollision.h"
#include "rCollisionHeightField.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sCollision::getDTI() const {
    return sCollision::DTI;
}

__attribute__((noinline)) sCollision::~sCollision() {
    DDON_STUB("sCollision::~sCollision")
    /* stub */
}

void sCollision::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Show Model", reinterpret_cast<MT_MFUNC>(&::sCollision::getDebugDisp), reinterpret_cast<MT_MFUNC>(&::sCollision::setDebugDisp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Show Model Triangle", reinterpret_cast<MT_MFUNC>(&::sCollision::getDebugDispTriangle), reinterpret_cast<MT_MFUNC>(&::sCollision::setDebugDispTriangle), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void sCollision::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    MtVector3 UserAbsoluteOffset;
    if (absolute_offset == MtVector3::Zero) {
        mTotalApplyWorldOffset += offset;
        UserAbsoluteOffset = mTotalApplyWorldOffset;
    } else {
        mTotalApplyWorldOffset = absolute_offset;
        UserAbsoluteOffset = absolute_offset;
    }
    struct PartsWork {
        MtMatrix MatrixNow;
        MtMatrix MatrixOld;
    };
    PartsWork* pPartsWork = nullptr;
    u32 PartsWorkNum = 0;
    MtMatrix matNow;
    MtMatrix matOld;
    const u32 SbcNum = getSbcSize();
    Sbc* pSbc;
    for (u32 i = 0; i < SbcNum; i++) {
        pSbc = getSbc(i);
        if (pSbc == nullptr) {
            continue;
        }
        const u32 PartsNum = pSbc->getPartsNum();
        const bool FlgStartStopAllParts = pSbc->mMovePartsNum == 0;
        if (!FlgStartStopAllParts && PartsWorkNum < PartsNum) {
            if (pPartsWork != nullptr) {
                MtMemoryAllocator::getAllocator(DTI)->memFree(pPartsWork);
            }
            const size_t t0 = sizeof(PartsWork) * PartsNum;
            pPartsWork = static_cast<PartsWork*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(t0, 16));
            PartsWorkNum = PartsNum;
        }
        if (pSbc->isSbcMove()) {
            matNow = pSbc->getSbcMatrix();
            matNow.setPos(UserAbsoluteOffset);
            if (!pSbc->isSbcMatResetSet()) {
                const MtVector3 MoveOffset = pSbc->getSbcMatrixFromID(nCollision::cScrCollisionMoveMatrix::MAT_ID_OLD).m[3] - pSbc->getSbcMatrix().m[3];
                matOld = pSbc->getSbcMatrixFromID(nCollision::cScrCollisionMoveMatrix::MAT_ID_OLD);
                matOld.setPos(MoveOffset + UserAbsoluteOffset);
                setMatrixAllByIndex(i, &matOld, true);
                setMatrixAllByIndex(i, &matNow, true);
            } else {
                setMatrixAllByIndex(i, &matNow, true);
            }
        } else {
            matNow.setTranslate(UserAbsoluteOffset);
            setMatrixAllByIndex(i, &matNow, true);
        }
        if (!FlgStartStopAllParts) {
            for (u32 j = 0; j < PartsNum; j++) {
                Sbc::Parts* pParts = pSbc->getParts(j);
                if (pParts->isMove()) {
                    pPartsWork[j].MatrixNow = pParts->getMatrix();
                    pPartsWork[j].MatrixNow.setPos(UserAbsoluteOffset);
                    if (!pParts->isMatResetSet()) {
                        setMatrixByIndexWithIndex(i, j, &pPartsWork[j].MatrixOld, true);
                        setMatrixByIndexWithIndex(i, j, &pPartsWork[j].MatrixNow, true);
                    } else {
                        setMatrixByIndexWithIndex(i, j, &pPartsWork[j].MatrixNow, true);
                    }
                }
            }
        }
    }
    if (pPartsWork != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(pPartsWork);
    }
    mSbcObject.applyWorldOffset(UserAbsoluteOffset);
}

void sCollision::reset() {
    unregistResourceAll();
    mCollider.setNodeListBufSize(0u, 0u, 0u);
}

void sCollision::move() {
    bool FlgRunLock = false;
    if (mFlgMoveLock) {
        lock();
        FlgRunLock = true;
    }
    mSbcObject.move();
    runReservedSbcProgram();
    mSbcSkinMesh.move();
    if (mFlgRunColliderInSystem) {
        mCollider.move();
    }
    mbSetup = false;
    mbMove = true;
    if (FlgRunLock) {
        unlock();
    }
}

void sCollision::sync() {
    mCollider.sync();
    mCollider.draw();
}

void sCollision::setup() {
    mbSetup = true;
    mbMove = false;
    mCollider.setup();
    if (mFlgMoveLock) {
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexLock(&mCS.mCSection) != 0) {
                abort();
            }
        }
        mSbcObject.setup();
        mSbcSkinMesh.setup();
        if (mThreadSafe || (cSystem::mJobSafe)) {
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mSbcObject.setup();
        mSbcSkinMesh.setup();
    }
}

void sCollision::setEnableMoveLock() {
    mFlgMoveLock = true;
}

bool sCollision::isEnableMoveLock() const {
    return mFlgMoveLock;
}

void sCollision::lockSystem() {
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexLock(&mCS.mCSection) != 0) {
        abort();
    }
}

void sCollision::unlockSystem() {
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

bool sCollision::setMatrixCore(sCollision::Sbc& TargetSbc, u32 TargetPartsIndex, MtMatrix* pSetMatrix, bool FlgResetSet) {
    if (pSetMatrix != nullptr) {
        if (TargetSbc.mpRSbc != nullptr) {
            if (TargetPartsIndex < TargetSbc.mPartsArrayNum) {
                Sbc::Parts* t0 = TargetSbc.mpPartsArray;
                if ((&t0[TargetPartsIndex]) != nullptr) {
                    cSbcMoveReserveInfo cRegisterInfo;
                    if (cRegisterInfo.registReserveInfo(TargetSbc, t0[TargetPartsIndex], *pSetMatrix, FlgResetSet)) {
                        mSbcArray.runReserveInfoRCollisionMatrix(cRegisterInfo);
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        if (TargetPartsIndex < TargetSbc.mPartsArrayNum) {
            Sbc::Parts* t0 = TargetSbc.mpPartsArray;
            if ((&t0[TargetPartsIndex]) != nullptr) {
                cSbcMoveResetReserveInfo UnRegistInfo;
                if (UnRegistInfo.registReserveInfo(TargetSbc, t0[TargetPartsIndex])) {
                    mSbcArray.runReserveInfoRCollisionMatrixIdentity(UnRegistInfo);
                    return true;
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
}

__attribute__((weak)) void sCollision::runReservedSbcProgram() {
    DDON_STUB("sCollision::runReservedSbcProgram")
    /* stub */
}

void sCollision::updateScrollCollisionNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo, u32 MoveCode) {
    mSbcObject.updateScrCollisionGeometry(RegisterInfo, MoveCode);
}

void sCollision::unregisterScrollCollisionNode(sCollision::SbcObject::cRegisterInfo& RegisterInfo) {
    mSbcObject.reserveUnregisterNode(RegisterInfo);
}

__attribute__((weak)) u32 sCollision::canSetCastConvexInfoCheckAttribute(f32 toi, MtVector3& ContactNormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoCastConvex& CollisionInfo, const MtVector3& triNormal, f32 epsilon, f32 diff) {
    DDON_STUB("sCollision::canSetCastConvexInfoCheckAttribute")
    return {};
}

bool sCollision::canSetCastConvexInfo(f32 toi, MtVector3& ContactNormal, const sCollision::SbcInfo& info, sCollision::ScrCollisionInfoCastConvex& CollisionInfo, const MtVector3& triNormal, f32 epsilon) {
    if (toi == 0.0f) {
        return false;
    }
    if (CollisionInfo.deepestDistance != 3.40282347e+38f) {
        return false;
    }
    if (toi > CollisionInfo.NearestToi) {
        const f32 diff = toi - CollisionInfo.NearestToi;
        switch (canSetCastConvexInfoCheckAttribute(toi, ContactNormal, info, CollisionInfo, triNormal, epsilon, diff)) {
        case 1:
            return false;
        case 2:
            return true;
        default:
            break;
        }
        if (!CollisionInfo.FlgEdgeHit) {
            return false;
        }
        if (ContactNormal != -triNormal) {
            return false;
        }
        if (diff > epsilon) {
            return false;
        }
    } else {
        const f32 diff = CollisionInfo.NearestToi - toi;
        switch (canSetCastConvexInfoCheckAttribute(toi, ContactNormal, info, CollisionInfo, triNormal, epsilon, diff)) {
        case 1:
            return false;
        case 2:
            return true;
        default:
            break;
        }
    }
    return true;
}

sCollision* sCollision::mpInstance;

MtObject* sCollision::MyDTI::newInstance() const {
    return new (16u) sCollision(false, static_cast<sCollision::cSystemInitializeParam*>(nullptr));
}

const MtDTI& sCollision::cColArray::getDTI() const {
    return sCollision::cColArray::DTI;
}

sCollision::cColArray::cColArray() {
    setAutoDelete(true);
}

sCollision::cColArray::~cColArray() {
}

MtObject* sCollision::cColArray::MyDTI::newInstance() const {
    return new (16u) sCollision::cColArray;
}

const MtDTI& sCollision::cSbcMoveMatrix::getDTI() const {
    return sCollision::cSbcMoveMatrix::DTI;
}

sCollision::cSbcMoveMatrix::cSbcMoveMatrix() {
}

sCollision::cSbcMoveMatrix::~cSbcMoveMatrix() {
}

MtObject* sCollision::cSbcMoveMatrix::MyDTI::newInstance() const {
    return new (16u) sCollision::cSbcMoveMatrix;
}

__attribute__((weak)) MtVector3 sCollision::SbcInfo::getNormal() const {
    DDON_STUB("sCollision::SbcInfo::getNormal")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 sCollision::SbcInfo::getNormalW() const {
    DDON_STUB("sCollision::SbcInfo::getNormalW")
    __builtin_unreachable();
}

void sCollision::SbcInfo::getSbcTriangleW(MtVector3& p0, MtVector3& p1, MtVector3& p2) const {
    getSbcTriangle(p0, p1, p2);
    if (!FlgMove) {
        return;
    }
    sCollision::Sbc* pTargetSbc = getSbc();
    if (pTargetSbc == nullptr) {
        return;
    }
    sCollision::Sbc::Parts* pTargetParts = pTargetSbc->getParts(PartsNo);
    const MtMatrix* pUseMatrix;
    if (pTargetParts->isMove()) {
        pUseMatrix = &pTargetParts->getMatrix();
    } else {
        pUseMatrix = &pTargetSbc->getSbcMatrix();
    }
    // workaround
    const MtVector3 t0 = MtCollisionUtil::calcVec3MtxTransformPos(p0, *pUseMatrix);
    __builtin_memcpy(&p0, &t0, sizeof(MtVector3));
    const MtVector3 t1 = MtCollisionUtil::calcVec3MtxTransformPos(p1, *pUseMatrix);
    __builtin_memcpy(&p1, &t1, sizeof(MtVector3));
    const MtVector3 t2 = MtCollisionUtil::calcVec3MtxTransformPos(p2, *pUseMatrix);
    __builtin_memcpy(&p2, &t2, sizeof(MtVector3));
}

const MtDTI& sCollision::Param::getDTI() const {
    return sCollision::Param::DTI;
}

sCollision::PreTraverseInfo::PreTraverseInfo() {
    pData = nullptr;
    DataNum = 0;
    FlgFailed = false;
}

sCollision::PreTraverseInfo::~PreTraverseInfo() {
    if ((sCollision::mpInstance) == nullptr) {
        return;
    }
    (sCollision::mpInstance)->mPreTraverseAllocator.MtCollisionUtil::MtLocalBlockAllocator::memFree(static_cast<void*>(pData));
    DataNum = 0;
}

const MtDTI& sCollision::cSystemInitializeParam::getDTI() const {
    return sCollision::cSystemInitializeParam::DTI;
}

sCollision::cSystemInitializeParam::cSystemInitializeParam() {
    mSbcMaxNum = DEFAULT_SBCMAXNUM;
    for (u32 i = 0; i < 32; i++) {
        mDBVTReserveBufferNum_SbcNoMoveAll[i] = DEFAULT_DBVTRESERVEBUFFERNUM_SBCNOMOVEALL;
        mDBVTReserveBufferNum_SbcStopAll[i] = DEFAULT_DBVTRESERVEBUFFERNUM_SBCSTOPALL;
        mDBVTReserveBufferNum_SbcMoveAll[i] = DEFAULT_DBVTRESERVEBUFFERNUM_SBCMOVEALL;
        mDBVTReserveBufferNum_SbcStopParts[i] = DEFAULT_DBVTRESERVEBUFFERNUM_SBCSTOPPARTS;
        mDBVTReserveBufferNum_SbcMoveParts[i] = DEFAULT_DBVTRESERVEBUFFERNUM_SBCMOVEPARTS;
    }
    mSbcMoveReserveArrayReserveNum = 0;
    mSbcMoveResetReserveArrayReserveNum = 0;
    mSbcRegistReserveArrayReserveNum = 0;
    mSbcUnregistArrayReserveNum = 0;
    mSbcMoveAllReserveArrayReserveNum = 0;
    mSbcMoveResetAllReserveArrayReserveNum = 0;
    mColliderNodeListMaxNum = DEFAULT_COLLIDERNODELISTMAXNUM;
}

sCollision::cSystemInitializeParam::~cSystemInitializeParam() {
}

void sCollision::cSystemInitializeParam::setSbcMaxNum(u32 SbcNum) {
    mSbcMaxNum = SbcNum;
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcNoMoveAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcNoMoveAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcStopAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcStopAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcMoveAll(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcMoveAll[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcStopParts(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcStopParts[SbcGroupIndex];
    } else {
        return 0;
    }
}

u32 sCollision::cSystemInitializeParam::getDBVTReserveBufferNum_SbcMoveParts(u32 SbcGroupIndex) const {
    if (SbcGroupIndex <= 31u) {
        return mDBVTReserveBufferNum_SbcMoveParts[SbcGroupIndex];
    } else {
        return 0;
    }
}

void sCollision::cSystemInitializeParam::setColliderNodeListMaxNum(u32 ColliderNodeListNum) {
    mColliderNodeListMaxNum = ColliderNodeListNum;
}

MtObject* sCollision::cSystemInitializeParam::MyDTI::newInstance() const {
    return new (16u) sCollision::cSystemInitializeParam;
}

inline sCollision::cSystemInitializeParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSystemInitializeParam::MyDTI sCollision::cSystemInitializeParam::DTI("sCollision::cSystemInitializeParam", &::MtObject::DTI, 680ul, 0u, 0u);

inline sCollision::cSbcMoveMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cSbcMoveMatrix::MyDTI sCollision::cSbcMoveMatrix::DTI("sCollision::cSbcMoveMatrix", &::nCollision::cScrCollisionMoveMatrix::DTI, 72ul, 0u, 0u);

inline sCollision::cColArray::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::cColArray::MyDTI sCollision::cColArray::DTI("sCollision::cColArray", &::MtCollisionUtil::MtArrayEx::DTI, 56ul, 0u, 0u);

inline sCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sCollision::MyDTI sCollision::DTI("sCollision", &::cSystem::DTI, 0x11660ul, 0u, 0u);

inline void sCollision::NodeList::setup() {
    for (u32 i = 0; i < 19; i++) {
        mNodePtrArray[i].clear(false);
        mActiveNodeNoUseArray[i].add(mActiveNodeArray[i]);
        mActiveNodeArray[i].clear(false);
    }
}

inline void* sCollision::cSystemInitializeParam::operator new(size_t sz, u32 align) {
    // unproven
    return MtMemoryAllocator::getAllocator(::sCollision::cSystemInitializeParam::DTI)->memAlloc(sz, align, ::sCollision::cSystemInitializeParam::DTI.::MtDTI::mID);
}

template void MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveReserveInfo, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveReserveInfoAll, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveResetReserveInfo, false, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveResetReserveInfoAll, false, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<sCollision::cSbcRegistReserveInfo, true, 1>::clear();

template void MtCollisionUtil::MtArrayTemplate<unsigned int, false, 1>::clear();

template MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveReserveInfo, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveReserveInfoAll, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveResetReserveInfo, false, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<sCollision::cSbcMoveResetReserveInfoAll, false, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<sCollision::cSbcRegistReserveInfo, true, 1>::~MtArrayTemplate();

template MtCollisionUtil::MtArrayTemplate<unsigned int, false, 1>::~MtArrayTemplate();

