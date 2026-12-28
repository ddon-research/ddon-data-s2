// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGridCollision.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const u32 cGridCollision::MAGIC = 0x6f637267;
const u32 cGridCollision::VERSION = 0x77c09c94;

inline cGridCollision::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGridCollision::MyDTI cGridCollision::DTI("cGridCollision", &::MtObject::DTI, 336ul, 0u, 0u);

MtObject* cGridCollision::MyDTI::newInstance() const {
    return new (16u) cGridCollision;
}

void* cGridCollision::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cGridCollision::DTI)->memAlloc(sz, align, cGridCollision::DTI.mID);
}

void* cGridCollision::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGridCollision::cGridCollision() {
    mMagic = 0;
    mVersion = 0;
    mFlgOutsideMemoryAllocate = false;
    mpGridInfo = nullptr;
    mGridSize = MtVector3::One;
    mGridSizeInv = MtVector3::One;
    mOffset = MtVector3::One;
    mGridNumX = 0;
    mGridNumZ = 0;
    mCellMode = 0;
    mTotalRegistNum = 0;
    mFlgStaticMode = false;
    mpStaticGridInfo = nullptr;
    mStaticGridRegistParamNum = 0;
    mpStaticGridRegistParam = nullptr;
    memset(mTraverseRefCount, 0, sizeof(mTraverseRefCount));
    memset(mTraverseNest, 0, sizeof(mTraverseNest));
}

cGridCollision::~cGridCollision() {
    clear();
}

void cGridCollision::clear() {
    if (mpGridInfo != nullptr) {
        for (u32 i = 0; i < static_cast<u32>(mGridNumX * mGridNumZ); i++) {
            mpGridInfo[i].clear();
        }
        delete[] mpGridInfo;
        mpGridInfo = nullptr;
    }
    if (mFlgOutsideMemoryAllocate) {
        mpStaticGridInfo = nullptr;
        mpStaticGridRegistParam = nullptr;
    } else {
        if (mpStaticGridInfo != nullptr) {
            memFree(mpStaticGridInfo);
            mpStaticGridInfo = nullptr;
        }
        if (mpStaticGridRegistParam != nullptr) {
            memFree(mpStaticGridRegistParam);
            mpStaticGridRegistParam = nullptr;
        }
    }
    mFlgOutsideMemoryAllocate = false;
}

void cGridCollision::initialize(const MtAABB& aabb, u32 GridNumX, u32 GridNumZ, u32 CellMode) {
    clear();
    const MtVector3 aabbSize = aabb.maxpos - aabb.minpos;
    mMagic = MAGIC;
    mVersion = VERSION;
    mGridSize = MtVector3(aabbSize.x / GridNumX, 0.0f, aabbSize.z / GridNumZ);
    mGridSizeInv = MtVector3(1.0f / mGridSize.x, 0.0f, 1.0f / mGridSize.z);
    mOffset = aabb.minpos;
    mGridNumX = GridNumX;
    mGridNumZ = GridNumZ;
    mBoundingAABB = aabb;
    memset(mTraverseRefCount, 0, sizeof(mTraverseRefCount));
    memset(mTraverseNest, 0, sizeof(mTraverseNest));
    mCellMode = CellMode;
    if (!mFlgStaticMode) {
        switch (mCellMode) {
        case 0:
            mpGridInfo = new cU32Array[static_cast<u32>(static_cast<u16>(GridNumX) * static_cast<u16>(GridNumZ))];
            break;
        case 1:
            mpGridInfo = new cU16Array[static_cast<u32>(static_cast<u16>(GridNumX) * static_cast<u16>(GridNumZ))];
            break;
        case 2:
            mpGridInfo = nullptr;
            break;
        }
    }
}

bool cGridCollision::getCellDataStaticU32(const MtVector3& pos, const u32* & pOutputRootU32, u32& OutputCellDataNum) const {
    if (!mFlgStaticMode) {
        return false;
    }
    if (mCellMode != CELLMODE_U32) {
        return false;
    }
    u32 t0 = 0;
    if (pos.x > mBoundingAABB.maxpos.x) {
        t0 = 1;
    }
    if (mBoundingAABB.minpos.x > pos.x) {
        t0 = 1;
    }
    if (mBoundingAABB.minpos.z > pos.z) {
        t0 = 1;
    }
    u32 t1 = t0 != 0;
    if (pos.z > mBoundingAABB.maxpos.z) {
        t1 = 1;
    }
    if (t1 != 0) {
        return false;
    }
    const s16 x = static_cast<s16>((pos.x - mBoundingAABB.minpos.x) * mGridSizeInv.x);
    const s16 z = static_cast<s16>((pos.z - mBoundingAABB.minpos.z) * mGridSizeInv.z);
    const StaticGridInfo* pGridInfo = getGridStaticInfoConst(x, z);
    if (pGridInfo == nullptr) {
        return false;
    }
    const u32* pGridRegistParam = static_cast<const u32*>(mpStaticGridRegistParam);
    const u32* pGridRegistParamRootPtr = &pGridRegistParam[pGridInfo->mLeafStart];
    pOutputRootU32 = pGridRegistParamRootPtr;
    OutputCellDataNum = pGridInfo->mLeafNum;
    return true;
}

u32 cGridCollision::traverse(const MtGeometry& TraverseGeometry, MtObject* pObject, nCollision::TRAVERSE_CALLBACK pCallbackFunc, uintptr SendParamU32, u32 ThreadIndex) {
    TraverseCompatibileInfo CompatibleInfo;
    CompatibleInfo.pObject = pObject;
    CompatibleInfo.pCallbackFunc = pCallbackFunc;
    CompatibleInfo.SendParamU32 = SendParamU32;
    return traverseCore(TraverseGeometry, this, static_cast<TRAVERSE_CALLBACK>(&cGridCollision::traveseCallbackForCompatible), reinterpret_cast<uintptr>(&CompatibleInfo), ThreadIndex, false);
}

__attribute__((weak)) u32 cGridCollision::traverseCore(const MtGeometry& TraverseGeometry, MtObject* pObject, cGridCollision::TRAVERSE_CALLBACK pCallbackFunc, uintptr SendParamU32, u32 ThreadIndex, bool FlgOneHitEnd) {
    DDON_STUB("cGridCollision::traverseCore")
    return {};
}

u32 cGridCollision::traveseCallbackForCompatible(u32 x, u32 z, u32 LeafID, uintptr UserParam, uintptr SystemParam) {
    cGridCollision::TraverseCompatibileInfo& CompatibleInfo = *reinterpret_cast<cGridCollision::TraverseCompatibileInfo*>(UserParam);
    return (CompatibleInfo.pObject->*CompatibleInfo.pCallbackFunc)(CompatibleInfo.SendParamU32, LeafID, SystemParam);
}

u32 cGridCollision::traverseOnce(const MtGeometry& TraverseGeometry, MtObject* pObject, nCollision::TRAVERSE_CALLBACK pCallbackFunc, uintptr SendParamU32, u32 ThreadIndex) {
    TraverseCompatibileInfo CompatibleInfo;
    CompatibleInfo.pObject = pObject;
    CompatibleInfo.pCallbackFunc = pCallbackFunc;
    CompatibleInfo.SendParamU32 = SendParamU32;
    return traverseCore(TraverseGeometry, this, static_cast<TRAVERSE_CALLBACK>(&cGridCollision::traveseCallbackForCompatible), reinterpret_cast<uintptr>(&CompatibleInfo), ThreadIndex, true);
}

u32 cGridCollision::traverseAdvance(const MtGeometry& TraverseGeometry, MtObject* pObject, cGridCollision::TRAVERSE_CALLBACK pCallbackFunc, uintptr SendParamU32, u32 ThreadIndex) {
    return traverseCore(TraverseGeometry, pObject, pCallbackFunc, SendParamU32, ThreadIndex, false);
}

u32 cGridCollision::getGridStaticInfoLeafIndex(const cGridCollision::StaticGridInfo& GridInfo, u32 GridLeafIndex) {
    switch (mCellMode) {
        case CELLMODE_U16:
            return static_cast<const u16*>(mpStaticGridRegistParam)[GridInfo.mLeafStart + GridLeafIndex];
        case CELLMODE_U32:
            return static_cast<const u32*>(mpStaticGridRegistParam)[GridInfo.mLeafStart + GridLeafIndex];
    }
    return 0;
}

cGridCollisionRegistInfo::cGridCollisionRegistInfo() {
    mRegistParam = 0xFFFFFFFF;
}

cGridCollisionRegistInfo::~cGridCollisionRegistInfo() {
}

const MtDTI& cGridCollision::getDTI() const {
    return cGridCollision::DTI;
}

u32 cGridCollision::traverseCoreMainStaticNoneOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    if (getGridStaticInfo(x, z) == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t0 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    return (t0.pObject->*t0.pCallbackFunc)(x, z, NOREGIST_WORK_PARAM, t0.UserParam, t0.SystemParam);
}

u32 cGridCollision::traverseCoreMainStaticNoneDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    if (getGridStaticInfo(x, z) == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t0 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    return (t0.pObject->*t0.pCallbackFunc)(x, z, NOREGIST_WORK_PARAM, t0.UserParam, t0.SystemParam);
}

u32 cGridCollision::traverseCoreMainStaticHalfOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    StaticGridInfo* t0 = getGridStaticInfo(x, z);
    if (t0 == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t1 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    const u16* t2 = &static_cast<const u16*>(mpStaticGridRegistParam)[t0->mLeafStart];
    for (u32 i = 0; i < t0->mLeafNum; i++) {
        const u32 t3 = (t1.pObject->*t1.pCallbackFunc)(x, z, t2[i], t1.UserParam, t1.SystemParam);
        if (t3 != 0) {
            return t3;
        }
    }
    return 0;
}

u32 cGridCollision::traverseCoreMainStaticHalfDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    StaticGridInfo* t0 = getGridStaticInfo(x, z);
    if (t0 == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t1 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    const u16* t2 = &static_cast<const u16*>(mpStaticGridRegistParam)[t0->mLeafStart];
    u32 t3 = 0;
    for (u32 i = 0; i < t0->mLeafNum; i++) {
        t3 |= (t1.pObject->*t1.pCallbackFunc)(x, z, t2[i], t1.UserParam, t1.SystemParam);
    }
    return t3;
}

u32 cGridCollision::traverseCoreMainStaticFullOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    StaticGridInfo* t0 = getGridStaticInfo(x, z);
    if (t0 == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t1 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    const u32* t2 = &static_cast<const u32*>(mpStaticGridRegistParam)[t0->mLeafStart];
    for (u32 i = 0; i < t0->mLeafNum; i++) {
        const u32 t3 = (t1.pObject->*t1.pCallbackFunc)(x, z, t2[i], t1.UserParam, t1.SystemParam);
        if (t3 != 0) {
            return t3;
        }
    }
    return 0;
}

u32 cGridCollision::traverseCoreMainStaticFullDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    StaticGridInfo* t0 = getGridStaticInfo(x, z);
    if (t0 == nullptr) {
        return 0;
    }
    const TraverseCallbackInfo t1 = *reinterpret_cast<const TraverseCallbackInfo*>(TraverseCallbackInfoPtr);
    const u32* t2 = &static_cast<const u32*>(mpStaticGridRegistParam)[t0->mLeafStart];
    u32 t3 = 0;
    for (u32 i = 0; i < t0->mLeafNum; i++) {
        t3 |= (t1.pObject->*t1.pCallbackFunc)(x, z, t2[i], t1.UserParam, t1.SystemParam);
    }
    return t3;
}

u32 cGridCollision::traverseCoreMainDefaultNoneOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 2, true>(x, z, TraverseCallbackInfoPtr);
}

u32 cGridCollision::traverseCoreMainDefaultNoneDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 2, false>(x, z, TraverseCallbackInfoPtr);
}

u32 cGridCollision::traverseCoreMainDefaultHalfOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 1, true>(x, z, TraverseCallbackInfoPtr);
}

u32 cGridCollision::traverseCoreMainDefaultHalfDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 1, false>(x, z, TraverseCallbackInfoPtr);
}

u32 cGridCollision::traverseCoreMainDefaultFullOneHitEnd(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 0, true>(x, z, TraverseCallbackInfoPtr);
}

u32 cGridCollision::traverseCoreMainDefaultFullDefault(s32 x, s32 z, uintptr TraverseCallbackInfoPtr) {
    return this->cGridCollision::traverseCoreMain<false, 0, false>(x, z, TraverseCallbackInfoPtr);
}

__attribute__((weak)) u32 cGridCollision::traverseLineSegment(const MtLineSegment& ls, cGridCollision::INSIDE_TRAVERSE_CALLBACK CallbackFunc, uintptr UserParam, bool FlgOneHitEnd) {
    DDON_STUB("cGridCollision::traverseLineSegment")
    return {};
}

u32 cGridCollision::traverseRay(const MtRay& ray, cGridCollision::INSIDE_TRAVERSE_CALLBACK CallbackFunc, uintptr UserParam, bool FlgOneHitEnd) {
    f32 HitToi;
    const bool FlgHitFind = MtCollision::find(ray, mBoundingAABB, &HitToi, nullptr, nullptr);
    if (!FlgHitFind) {
        return 0;
    }
    const bool FlgHitFrom = MtCollision::intersect(mBoundingAABB, ray.from);
    const MtVector3 hpos0 = ray.getPos(HitToi);
    MtLineSegment CheckLS;
    if (FlgHitFrom) {
        CheckLS.p0 = ray.from;
        CheckLS.p1 = hpos0;
    } else {
        const MtRay CheckRay(hpos0 + ray.dir, ray.dir);
        f32 CheckHitToi;
        MtCollision::find(CheckRay, mBoundingAABB, &CheckHitToi, nullptr, nullptr);
        const MtVector3 hpos1 = CheckRay.getPos(CheckHitToi);
        CheckLS.p0 = hpos0;
        CheckLS.p1 = hpos1;
    }
    return traverseLineSegment(CheckLS, CallbackFunc, UserParam, FlgOneHitEnd);
}

u32 cGridCollision::traverseLineSegmentCore(const MtLineSegment& lsL, cGridCollision::INSIDE_TRAVERSE_CALLBACK CallbackFunc, uintptr UserParam, bool FlgOneHitEnd, const s16 GridNoLsPt0U, const s16 GridNoLsPt0V, const s16 GridNoLsPt1U, const s16 GridNoLsPt1V, const f32 StartP0_U, const f32 StartP0_V, const s16 CheckMaxU, const s16 CheckMaxV, const f32 normalU, const f32 normalV, const f32 DirLsU, const f32 DirLsV, const s16 DirGridU, const s16 DirGridV, const s16 GridNumU, const s16 GridNumV, const bool FlgDirU_GT_Zero, const bool FlgDirV_GT_Zero, const u32 UseAxisU, const u32 UseAxisV, const f32 DebugDrawHeight) {
    u32 ret = 0;
    // workaround
    const s16 GridNumU_UseMax = (&mGridNumX)[UseAxisU] - 1;
    const s16 BeforeUBase = static_cast<s16>(convertLocalPosElement2GridElement(StartP0_U, UseAxisU));
    s16 BeforeU = GridNumU_UseMax > BeforeUBase ? BeforeUBase : GridNumU_UseMax;
    BeforeU = BeforeU > 0 ? BeforeU : 0;
    f32 NowCheckPtV = StartP0_V;
    s32 u = GridNoLsPt0U;
    s32 v = GridNoLsPt0V;
    const f32 a = normalU * DirLsU + normalV * DirLsV;
    const f32 a_r = 1.0f / a;
    MtVector3 NowPos;
    NowPos[UseAxisU] = StartP0_U;
    NowPos.y = lsL.p0.y;
    NowPos[UseAxisV] = StartP0_V;
    for (s16 i = 0; i <= CheckMaxV; i++) {
        const f32 NowGridPtV = getLocalGridPos(v + FlgDirV_GT_Zero, UseAxisV);
        const f32 dist = fabsf(NowGridPtV - NowCheckPtV);
        const f32 t = dist * a_r;
        const f32 HitLineDirU = DirLsU * t;
        const f32 HitLineDirV = DirLsV * t;
        NowPos[UseAxisU] += HitLineDirU;
        NowPos[UseAxisV] += HitLineDirV;
        const s16 NowUBase = static_cast<s16>(convertLocalPosElement2GridElement(NowPos[UseAxisU], UseAxisU));
        s16 NowU = GridNumU_UseMax > NowUBase ? NowUBase : GridNumU_UseMax;
        NowU = NowU > 0 ? NowU : 0;
        const s16 LoopNumU = (FlgDirU_GT_Zero ? NowU - BeforeU : BeforeU - NowU) + 1;
        for (s16 j = 0; j < LoopNumU; j++) {
            if (UseAxisU == 0) {
                ret |= (this->*CallbackFunc)(u, v, UserParam);
            } else {
                ret |= (this->*CallbackFunc)(v, u, UserParam);
            }
            if (FlgDirU_GT_Zero) {
                if (u >= GridNoLsPt1U) {
                    if (FlgDirV_GT_Zero ? v >= GridNoLsPt1V : v <= GridNoLsPt1V) {
                        return ret;
                    }
                } else if (u > GridNumU) {
                    return ret;
                }
            } else {
                if (u <= GridNoLsPt1U) {
                    if (FlgDirV_GT_Zero ? v >= GridNoLsPt1V : v <= GridNoLsPt1V) {
                        return ret;
                    }
                } else if (u <= 0) {
                    return ret;
                }
            }
            u += DirGridU;
        }
        BeforeU = NowU;
        NowCheckPtV = NowGridPtV;
        u -= DirGridU;
        v += DirGridV;
    }
    return ret;
}

template unsigned int cGridCollision::traverseCoreMain<false, 0, false>(int, int, long unsigned int);

template unsigned int cGridCollision::traverseCoreMain<false, 0, true>(int, int, long unsigned int);

template unsigned int cGridCollision::traverseCoreMain<false, 1, false>(int, int, long unsigned int);

template unsigned int cGridCollision::traverseCoreMain<false, 1, true>(int, int, long unsigned int);

template unsigned int cGridCollision::traverseCoreMain<false, 2, false>(int, int, long unsigned int);

template unsigned int cGridCollision::traverseCoreMain<false, 2, true>(int, int, long unsigned int);

