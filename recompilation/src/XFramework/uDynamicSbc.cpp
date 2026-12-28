// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uDynamicSbc.h"
#include "../MT/MtCollisionDefine.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cBVHCollision.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nCollision.h"
#include "rDynamicSbc.h"
#include "rModel.h"
#include "sCollision.h"
#include "sMain.h"
#include "sResource.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uDynamicSbc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uDynamicSbc::MyDTI uDynamicSbc::DTI("uDynamicSbc", &::cUnit::DTI, 480ul, 0u, 0u);

MtObject* uDynamicSbc::MyDTI::newInstance() const {
    return new (16u) uDynamicSbc;
}

uDynamicSbc::~uDynamicSbc() {
    clear();
}

void uDynamicSbc::clear() {
    if (mpRegisterInfo != nullptr && sCollision::getInstance() != nullptr) {
        sCollision::getInstance()->unregistResource(*mpRegisterInfo);
        mpRegisterInfo = nullptr;
    }
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinX != nullptr) {
        delete[] mpSkinX;
        mpSkinX = nullptr;
    }
    if (mpPartsInfo != nullptr) {
        delete[] mpPartsInfo;
        mpPartsInfo = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        delete[] mpSkinningBuffer;
        mpSkinningBuffer = nullptr;
    }
}

MtUI* uDynamicSbc::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uDynamicSbc::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSbcType", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getSbcType), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setSbcType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSbcGroup", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getSbcGroup), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setSbcGroup), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpOwner", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getOwnerUI), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setOwnerUI), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpStaticData", "resource", reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::getStaticData), reinterpret_cast<MT_MFUNC>(&::uDynamicSbc::setStaticData), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFlgMultiThread", &mFlgMultiThread, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFlgPartsActive", &mFlgPartsActive[0], 32u, 256u);
    this->cUnit::createProperty(s);
}

static auto ddon_emit_0x01bbd3d0 __attribute__((used)) = &uDynamicSbc::getSbcType;

static auto ddon_emit_0x01bbd3e0 __attribute__((used)) = &uDynamicSbc::setSbcType;

static auto ddon_emit_0x01bbd3f0 __attribute__((used)) = &uDynamicSbc::getSbcGroup;

static auto ddon_emit_0x01bbd400 __attribute__((used)) = &uDynamicSbc::setSbcGroup;

uModel* uDynamicSbc::getOwnerUI() {
    return mpOwner;
}

void uDynamicSbc::setOwnerUI(uModel* pmod) {
    setOwner(pmod, static_cast<rDynamicSbc*>(nullptr));
}

rDynamicSbc* uDynamicSbc::getStaticData() {
    return mpStaticData;
}

void uDynamicSbc::setStaticData(rDynamicSbc* pRDSbc) {
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        ::operator delete[](static_cast<void*>(mpSkinningBuffer));
        mpSkinningBuffer = nullptr;
    }
    mpStaticData = pRDSbc;
    if (pRDSbc == nullptr) {
        return;
    }
    mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pRDSbc->mJointNum * 3u) * 16));
    pRDSbc->addRef();
}

void uDynamicSbc::setup() {
    this->cUnit::setup();
}

void uDynamicSbc::move() {
    if (mpOwner != nullptr) {
        u32 i = 0;
        uModel* v0_1 = mpOwner;
        uModel* v1_1;
        for (;;) {
            mFlgPartsActive[i] = (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<char*>(v0_1) + ((i >> 3) & 0x1FFFFFFCu)) + 324)) >> (i & 31u)) & 1u) != 0;
            v1_1 = mpOwner;
            if ((i + 1u) != 256) {
                i = i + 1u;
                v0_1 = v1_1;
            } else {
                break;
            }
        }
        if (v1_1 != nullptr) {
            if (v1_1->mBeFlag > 2u) {
                mpOwner = nullptr;
                clear();
                return;
            }
        }
    }
}

void uDynamicSbc::sync() {
}

void uDynamicSbc::moveAfter() {
}

void uDynamicSbc::draw(cDraw* pdraw) {
}

void uDynamicSbc::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    clear();
}

void uDynamicSbc::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    updateCollision(true, true, true, true);
}

void uDynamicSbc::updateCollision(bool FlgRunPhase0, bool FlgRunPhase1, bool FlgRunPhase2, bool FlgRunExecute) {
    if (mpOwner == nullptr) {
        return;
    }
    mFlgSetup = true;
    if (FlgRunPhase0) {
        if (mFlgMultiThread) {
            updateVertexBefore();
            sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&uDynamicSbc::updateVertexJob), 0);
            sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&uDynamicSbc::updateVertexJob), 1);
            if (FlgRunExecute) {
                sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
            }
        } else {
            updateVertexBefore();
            updateVertexJob(2);
        }
    }
    if (FlgRunPhase1) {
        if (mFlgMultiThread) {
            for (u32 PartsIndex = 0; PartsIndex < mPartsNum; PartsIndex++) {
                cPartsInfo& PartsInfo = mpPartsInfo[PartsIndex];
                const u32 BvhNum = PartsInfo.getBvhInfoNum();
                if (mFlgPartsActive[PartsInfo.mPartsID]) {
                    for (u32 BvhIndex = 0; BvhIndex < BvhNum; BvhIndex++) {
                        MtCollisionUtil::MtU32_U16Two tmp;
                        tmp.high = PartsIndex;
                        tmp.low = BvhIndex;
                        sMain::getInstance()->addJob(this, static_cast<MT_MFUNC32>(&uDynamicSbc::updateCollisionJob), tmp.param);
                    }
                }
            }
            if (FlgRunExecute) {
                sMain::getInstance()->executeJob(sMain::JOB_DYNAMIC32);
            }
        } else {
            for (u32 PartsIndex = 0; PartsIndex < mPartsNum; PartsIndex++) {
                cPartsInfo& PartsInfo = mpPartsInfo[PartsIndex];
                const u32 BvhNum = PartsInfo.getBvhInfoNum();
                if (mFlgPartsActive[PartsInfo.mPartsID]) {
                    for (u32 BvhIndex = 0; BvhIndex < BvhNum; BvhIndex++) {
                        MtCollisionUtil::MtU32_U16Two tmp;
                        tmp.high = PartsIndex;
                        tmp.low = BvhIndex;
                        updateCollisionJob(tmp.param);
                    }
                }
            }
        }
    }
    if (FlgRunPhase2) {
        mBoundingAABB.setEmpty();
        for (u32 PartsIndex = 0; PartsIndex < mPartsNum; PartsIndex++) {
            cPartsInfo& PartsInfo = mpPartsInfo[PartsIndex];
            const u32 BvhNum = PartsInfo.getBvhInfoNum();
            if (mFlgPartsActive[PartsInfo.mPartsID]) {
                for (u32 BvhIndex = 0; BvhIndex < BvhNum; BvhIndex++) {
                    mBoundingAABB.inflate(PartsInfo.getBvhInfo(BvhIndex).getBvhPtr()->mHeader.aabb);
                }
            }
        }
    }
}

MT_CTSTR uDynamicSbc::getName() {
    return getDTI().mName;
}

void uDynamicSbc::setOwner(uModel* pmod, rDynamicSbc* pUseDynamicSbc) {
    mpOwner = pmod;
    if (pmod == nullptr) {
        return;
    }
    if (pUseDynamicSbc != nullptr) {
        if (mpStaticData != nullptr) {
            mpStaticData->release();
            mpStaticData = nullptr;
        }
        if (mpSkinningBuffer != nullptr) {
            ::operator delete[](static_cast<void*>(mpSkinningBuffer));
            mpSkinningBuffer = nullptr;
        }
        mpStaticData = pUseDynamicSbc;
        mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pUseDynamicSbc->mJointNum * 3u) * 16));
        pUseDynamicSbc->addRef();
        if (mpStaticData != nullptr) {
            makeDynamicCollisionWorkData();
        } else {
            mpOwner = nullptr;
        }
    } else {
        if (pmod->mpModel != nullptr) {
            makeDynamicCollisionData();
            if (mpStaticData != nullptr) {
                makeDynamicCollisionWorkData();
            } else {
                mpOwner = nullptr;
            }
        }
    }
}

void uDynamicSbc::makeDynamicCollisionData() {
    if (mpOwner == nullptr) {
        return;
    }
    rModel* pRModel = mpOwner->mpModel;
    if (pRModel == nullptr) {
        return;
    }
    cResource* t0 = (sResource::mpInstance)->create(rDynamicSbc::DTI, &pRModel->mPath[0], 1u);
    if (t0 == nullptr) {
        return;
    }
    if (mpStaticData != nullptr) {
        mpStaticData->release();
        mpStaticData = nullptr;
    }
    if (mpSkinningBuffer != nullptr) {
        ::operator delete[](static_cast<void*>(mpSkinningBuffer));
        mpSkinningBuffer = nullptr;
    }
    mpStaticData = static_cast<rDynamicSbc*>(t0);
    rDynamicSbc* pDynamicSbc = static_cast<rDynamicSbc*>(t0);
    mpSkinningBuffer = static_cast<MtVector4*>(::operator new[](static_cast<size_t>(pDynamicSbc->mJointNum * 3u) * 16));
    t0->addRef();
    t0->release();
}

__attribute__((weak)) void uDynamicSbc::makeDynamicCollisionWorkData() {
    DDON_STUB("uDynamicSbc::makeDynamicCollisionWorkData")
    /* stub */
}

void uDynamicSbc::updateCollisionJob(u32 JobInfo) {
    const MtCollisionUtil::MtU32_U16Two tmp = {.param = JobInfo};
    u32 PartsNo = tmp.high;
    u32 BvhNo = tmp.low;
    cPartsInfo& PartsInfo = mpPartsInfo[PartsNo];
    cBvhJobInfo& BvhInfo = PartsInfo.getBvhInfo(BvhNo);
    MtAABB* pRootAABB = mpPartsInfo[PartsNo].getBvhInfo(BvhNo).mpTriangleAABB;
    MtAABB TotalAABB(MtVector3::Max, MtVector3::Min);
    MtAABB TriAABB;
    u32 i = 0;
    while (i < BvhInfo.mTriangleNum) {
        const MtTriangle tri = getTriangle(PartsNo, BvhNo, i);
        MtAABB& aabb = mpPartsInfo[PartsNo].getBvhInfo(BvhNo).mpTriangleAABB[i];
        const MtVector3 min01 = tri.p0.minimize(tri.p1);
        const MtVector3 max01 = tri.p0.maximize(tri.p1);
        TriAABB.minpos = min01.minimize(tri.p2) - MtVector3::One;
        TriAABB.maxpos = max01.maximize(tri.p2) + MtVector3::One;
        TotalAABB.inflate(TriAABB);
        aabb = TriAABB;
        i++;
    }
    BvhInfo.getBvhPtr()->buildOnlineFast(TotalAABB, pRootAABB, false);
}

void uDynamicSbc::updateVertexBefore() {
    for (u32 i = 0; i < 256; i++) {
        MtMatrix tmat;
        const u32 OwnerJointIndex = mpOwner->mJointTable[i];
        const u32 MyJointIndex = mpStaticData->mJointTable[i];
        if (OwnerJointIndex == 255 || MyJointIndex == 255) {
            continue;
        }
        const uModel::Joint& JointNow = mpOwner->mJoint[OwnerJointIndex];
        const rDynamicSbc::JointInfo& JointInfo = mpStaticData->mpJointInfo[MyJointIndex];
        const MtMatrix& JointInvMat = JointInfo.BasePoseInverseMatrix;
        tmat = JointInvMat * JointNow.mWmat;
        tmat = tmat.transpose();
        mpSkinningBuffer[MyJointIndex * 3 + 0] = tmat.m[0];
        mpSkinningBuffer[MyJointIndex * 3 + 1] = tmat.m[1];
        mpSkinningBuffer[MyJointIndex * 3 + 2] = tmat.m[2];
    }
}

void uDynamicSbc::updateVertexJob(u32 JobID) {
    const CpuSkiningJobInfo& JobInfo = mCpuSkinningInfo[JobID];
    for (u32 i = JobInfo.StartVertexIdx; i < JobInfo.EndVertexIdx; i++) {
        MtVector3& wpos = mpSkinX[i];
        const rDynamicSbc::VertexJointInfo& v = mpStaticData->mpVertexJointInfo[i];
        const MtVector4& vpos = mpStaticData->mpVertexPos[i];
        const MtVector4& vweight = mpStaticData->mpVertexWeight[i];
        const bool FlgNext = vweight.y != 0.0f;
        const f32 weight = vweight.x;
        const u32 offset = v.j0 * 3;
        MtVector4 wmat0 = mpSkinningBuffer[offset] * weight;
        MtVector4 wmat1 = mpSkinningBuffer[offset + 1] * weight;
        MtVector4 wmat2 = mpSkinningBuffer[offset + 2] * weight;
        if (FlgNext) {
            const bool FlgNext = vweight.z != 0.0f;
            const f32 weight = vweight.y;
            const u32 offset = v.j1 * 3;
            wmat0 += mpSkinningBuffer[offset] * weight;
            wmat1 += mpSkinningBuffer[offset + 1] * weight;
            wmat2 += mpSkinningBuffer[offset + 2] * weight;
            if (FlgNext) {
                const bool FlgNext = vweight.w != 0.0f;
                const f32 weight = vweight.z;
                const u32 offset = v.j2 * 3;
                wmat0 += mpSkinningBuffer[offset] * weight;
                wmat1 += mpSkinningBuffer[offset + 1] * weight;
                wmat2 += mpSkinningBuffer[offset + 2] * weight;
                if (FlgNext) {
                    const f32 weight = vweight.w;
                    const u32 offset = v.j3 * 3;
                    wmat0 += mpSkinningBuffer[offset] * weight;
                    wmat1 += mpSkinningBuffer[offset + 1] * weight;
                    wmat2 += mpSkinningBuffer[offset + 2] * weight;
                }
            }
        }
        wpos.x = wmat0.x * vpos.x + wmat0.y * vpos.y + wmat0.z * vpos.z + wmat0.w * vpos.w;
        wpos.y = wmat1.x * vpos.x + wmat1.y * vpos.y + wmat1.z * vpos.z + wmat1.w * vpos.w;
        wpos.z = wmat2.x * vpos.x + wmat2.y * vpos.y + wmat2.z * vpos.z + wmat2.w * vpos.w;
    }
}

bool uDynamicSbc::isUse() {
    bool ret = mpOwner != nullptr && mpOwner->mpModel != nullptr && mFlgSetup;
    if (ret) {
        if (mBeFlag == BEFLAG_MOVE && (mUnitAttr & UATTR_MOVE)) {
            ret = true;
        } else {
            ret = false;
        }
    }
    return ret;
}

const MtDTI& uDynamicSbc::getDTI() const {
    return uDynamicSbc::DTI;
}

uModel* uDynamicSbc::getOwner() {
    return mpOwner;
}

MtVector3 uDynamicSbc::getTriangleNormal(u32 PartsIndex, u32 BvhIndex, u32 TriIndex) const {
    return getTriangle(PartsIndex, BvhIndex, TriIndex).getNormal();
}

inline void* uDynamicSbc::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uDynamicSbc::DTI.::MtDTI::getID());
}

inline uDynamicSbc::uDynamicSbc() {
    mpSkinX = nullptr;
    mpPartsInfo = nullptr;
    mPartsNum = 0;
    mpOwner = nullptr;
    mpStaticData = nullptr;
    mpSkinningBuffer = nullptr;
    mBoundingAABB.setEmpty();
    for (u32 i = 0; i < 3; i++) {
        mCpuSkinningInfo[i].StartVertexIdx = 0;
        mCpuSkinningInfo[i].EndVertexIdx = 0;
    }
    mpRegisterInfo = nullptr;
    memset(mFlgPartsActive, true, sizeof(mFlgPartsActive));
    mFlgSetup = false;
    mFlgMultiThread = true;
}

inline uDynamicSbc::cBvhJobInfo::~cBvhJobInfo() {
    // unproven
    if (mpBvh != nullptr) {
        delete mpBvh;
        mpBvh = nullptr;
    }
    if (mpTriangleAABB != nullptr) {
        memFree(mpTriangleAABB);
        mpTriangleAABB = nullptr;
    }
}

inline uDynamicSbc::cPartsInfo::~cPartsInfo() {
    // unproven
}

