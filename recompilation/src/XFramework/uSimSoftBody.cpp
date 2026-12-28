// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uSimSoftBody.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cSoundPhysicsSoftBody.h"
#include "cUnit.h"
#include "nCollisionNode.h"
#include "nDrawConstantTable.h"
#include "nDrawInputLayout.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "../generated/shared/nSound.constants.h"
#include "rDeformWeightMap.h"
#include "rModel.h"
#include "rSoundPhysicsSoftBody.h"
#include "sCollision.h"
#include "sMain.h"
#include "sRender.h"
#include "sScene.h"
#include "sShader2.h"
#include "sUnit.h"
#include "uBaseModel.h"
#include "uCoord.h"
#include "uGrassWind.h"
#include "uISC.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSimSoftBody::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSimSoftBody::MyDTI uSimSoftBody::DTI("uSimSoftBody", &::cUnit::DTI, 3696ul, 0u, 0u);

MtObject* uSimSoftBody::MyDTI::newInstance() const {
    return new (16u) uSimSoftBody;
}

void* uSimSoftBody::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uSimSoftBody::DTI)->memAlloc(sz, align, uSimSoftBody::DTI.mID);
}

void uSimSoftBody::usage() {
}

uSimSoftBody::uSimSoftBody() {
    mCullmask[0] = -1;
    mCullmask[1] = -1;
    mCullmask[2] = -1;
    mCullmask[3] = -1;
    mCallCreateApproxScrCollisionGPU = false;
    mBaseJointNo = -1;
    mLocalOnly = false;
    mUse8Weight = false;
    mUseLOD = true;
    mUse16bit = false;
    mNumLOD = 0;
    mCurrLOD = 0;
    mWorldCoeffTrans = 1.0f;
    mWorldCoeffRot = 1.0f;
    mPrevLodIdx = 0;
    mIsApplyWorldOffset = false;
    mWorldOffset = MtVector3::Zero;
    mGHasTerrainTex = false;
    setDrawView(getDrawView() | 0x200);
    mEnableVTF = true;
    mEnableR2VB = false;
    mRecalcNormal = true;
    mSimState = 0;
    mpTargetUnit = nullptr;
    mSwapPrev = 0;
    mpSwapX[0] = nullptr;
    mpSwapX[1] = nullptr;
    mpSwapX[2] = nullptr;
    mNumParticles = 0;
    mSwapCurr = 1;
    mSwapNext = 2;
    mSwapPrevCpu = 0;
    mSwapCurrCpu = 1;
    mSwapNextCpu = 2;
    mSimTriListNum = 0;
    mConstraintsTail = 0;
    mpA = nullptr;
    mTriListNum = 0;
    mpResWeightMap = nullptr;
    mVtxListNum = 0;
    mpSkinX = nullptr;
    mTblListNum = 0;
    mSkinListTail = 0;
    mAlpha = 1.0f;
    mBeta = 0.9f;
    mGravity = MtVector3(0.0f, -980.0f, 0.0f);
    mTimeStep = 0.016666668f;
    mTimeStep2 = 0.016666668f;
    mTimeStepSq = 0.0002777778f;
    mOldTimeStep = 0.016666668f;
    mDelta = 0.0f;
    mWeightOffset = 0.0f;
    mNumIterate = 1;
    mMaxIterate = 1;
    mMaxStretch = 5.0f;
    mBlowSpPos = MtVector3(0.0f, 0.0f, 0.0f);
    mBlowSpRad = 100.0f;
    mMaxForce = 100.0f;
    mSphereFriction = 0.5f;
    mWeightDisp = false;
    mEditSoundID = false;
    mSoundTrace = false;
    mSoundID = 0;
    mSoundThreashold = 100.0f;
    mpSound = nullptr;
    mpResSPS = nullptr;
    setDrawMode(1);
    mDevelopDrawScale = 1.0f;
    mDevelopDrawOffset = 0;
    mSoundSkip = false;
    mpSoundBuffer = nullptr;
    mCentroidConst = false;
    mSimON = true;
    mResetRestart = true;
    mSimCulling = true;
    mIterateControlON = false;
    mColTest = false;
    mColMode = false;
    mResUpdate = false;
    mIsDbDisp = false;
    mpLocalPrimInfo = nullptr;
    mTimeAcc = 0.0f;
    mTimeAcc2 = 0.0f;
    mVbufNo = 0;
    mVbufNoCpuQuat = 0;
    mSwapCurrDraw = mSwapCurr;
    mVfrIterate = 0;
    mVfrIterate2 = 0;
    mFrameCount = 0;
    mFrameCountCpuQuat = 0;
    for (u32 i = 0; i < 3; i++) {
        mpTexPosFlagLink[i] = nullptr;
        mpTexCpuQuat[i] = nullptr;
        mpSoftBodyVB[i] = nullptr;
    }
    mpTexVtxNormalFlag = nullptr;
    mpTexQuat = nullptr;
    mpTexOrgQuat = nullptr;
    mpTexVtxNormalBlend = nullptr;
    mpTexVtxNormal = nullptr;
    mpTexFaceNormal = nullptr;
    mCalcNormalInit = 0;
    mpPrimVtxPt[0] = nullptr;
    mpPrimVtxPt[1] = nullptr;
    mpPrimVtxPt[2] = nullptr;
    mCreatedSBBase = false;
    mpRebuildSkinningBuffer = nullptr;
    mpSkinningBuffer = nullptr;
    mCallDrawCount = 0;
    mIntersectedColliderNum = 0;
    mApproxScrCollision = false;
    mScrCollision = false;
    mColliderCollision = false;
    mSbcType = 0x7fffffffu;
    mSbcFilter = 0x3fffffffu;
    mColliderType = 1;
    mColliderFilter = 0x3fffffffu;
    mpColliderNode = nullptr;
    mWindGroupMask = 0xffffffffu;
    mGrassWind = false;
    mDetailedWind = false;
    mPseudoWind = false;
    mWindScalePoint = 80.0f;
    mWindScaleDirection = 10.0f;
    mDetailWindStrength = 0.0f;
    mDetailWindHeading = MtVector3::Zero;
    for (u32 i = 0; i < 8; i++) {
        mDirectGrassWind[i] = MtVector4::Zero;
        mDirectGrassWindStrength[i] = 0.0f;
    }
    mSbRayDirection0 = MtVector3(0.0f, 0.0f, 1.0f);
    mSbRayStartPos0 = MtVector3(0.0f, 0.0f, -700.0f);
    mSbRayAttenuator0 = 0.0f;
    mSbRayPower0 = 0.0f;
    mSbRayRadius0 = 0.0f;
    mSbRayDirection1 = MtVector3(0.0f, 0.0f, 1.0f);
    mSbRayStartPos1 = MtVector3(0.0f, 0.0f, -700.0f);
    mSbRayAttenuator1 = 0.0f;
    mSbRayPower1 = 0.0f;
    mSbRayRadius1 = 0.0f;
    mpTexSkin[0] = nullptr;
    mpTexSkin[1] = nullptr;
    mpTexSkin[2] = nullptr;
    mpTexAccmDiff = nullptr;
    mpTexConstDiff = nullptr;
    mpTexSwapX[0][0] = nullptr;
    mpTexSwapX[0][1] = nullptr;
    mpTexSwapX[0][2] = nullptr;
    mpTexSwapX[0][3] = nullptr;
    mpTexSwapX[1][0] = nullptr;
    mpTexSwapX[1][1] = nullptr;
    mpTexSwapX[1][2] = nullptr;
    mpTexSwapX[1][3] = nullptr;
    for (u32 i = 0; i < 3; i++) {
        mpTexColSphere[i] = nullptr;
        mpTexColTriangle[i] = nullptr;
        mpTexColBox[i] = nullptr;
        mpTexColEllipsoid[i] = nullptr;
        mpTexColCapsule[i] = nullptr;
        mpTexColTerrain[i] = nullptr;
    }
    mColSphereListSize = 0;
    mColTriangleListSize = 0;
    mColBoxListSize = 0;
    mColEllipsoidListSize = 0;
    mColCapsuleListSize = 0;
    mImageSpaceCollision = false;
    mColTerrainListSize = 0;
    mpDepthStencil = nullptr;
    mpTexFilterDepthNorm = nullptr;
    for (u32 i = 0; i < 8; i++) {
        mpTexDepthNorm[i] = nullptr;
    }
    mNCollision = false;
    mNCGlobalWeight = 0.0f;
    mVtxColSize = 3.0f;
    mAvoidZFight = 1.0f;
    mpTexSkin2[0][0] = nullptr;
    mpTexSkin2[0][1] = nullptr;
    mpTexSkin2[1][0] = nullptr;
    mpTexSkin2[1][1] = nullptr;
    mpTexColN[0] = nullptr;
    mpTexColN[1] = nullptr;
    mSkinCurr = 0;
    mRelaxationIterations = 1;
    mpISC = nullptr;
    mInitOk = 0;
    mpFixedOrgX = nullptr;
    mIsDeforming = false;
    mWindData = MtVector3::Zero;
    mpCullGeom = nullptr;
    mRebuildJointNum = 0;
    mpRebuildLocalPrimInfo = nullptr;
    mpRebuildSpuFixWeight = nullptr;
    mpRebuildSpuFixJoint = nullptr;
    mpRebuildSpuFixPrimVtxNormal = nullptr;
    mpSpuFixWeight = nullptr;
    mpSpuFixJoint = nullptr;
    mpSpuFixPrimVtxNormal = nullptr;
    mOldJointNum = 0;
    mpLOD = nullptr;
    mBuildState = 1;
}

uSimSoftBody::~uSimSoftBody() {
    clear();
    if (mpResWeightMap != nullptr) {
        mpResWeightMap->release();
        mpResWeightMap = nullptr;
    }
    if (mpColliderNode != nullptr) {
        delete mpColliderNode;
        mpColliderNode = nullptr;
    }
    if (mpResSPS != nullptr) {
        mpResSPS->release();
        mpResSPS = nullptr;
    }
    if (mpSound != nullptr) {
        delete mpSound;
        mpSound = nullptr;
        MtFloat4* t4 = mpSoundBuffer;
        if (t4 != nullptr) {
            MtMemoryAllocator::getAllocator(uSimSoftBody::DTI)->memFree(static_cast<void*>(t4));
            mpSoundBuffer = nullptr;
        }
    } else {
        MtFloat4* t4 = mpSoundBuffer;
        if (t4 != nullptr) {
            MtMemoryAllocator::getAllocator(uSimSoftBody::DTI)->memFree(static_cast<void*>(t4));
            mpSoundBuffer = nullptr;
        }
    }
}

__attribute__((weak)) void uSimSoftBody::clear() {
    DDON_STUB("uSimSoftBody::clear")
    /* stub */
}

void uSimSoftBody::evRebuildSkinningData() {
    nDraw::VertexBuffer* t0 = getTargetVertexBuffer();
    rebuildSkinningData(t0, getTargetPrimitives());
}

__attribute__((weak)) void uSimSoftBody::rebuildSkinningData(nDraw::VertexBuffer* pVB, const rModel::PRIMITIVE_INFO* pprim) {
    DDON_STUB("uSimSoftBody::rebuildSkinningData")
    /* stub */
}

__attribute__((weak)) void uSimSoftBody::createSimData() {
    DDON_STUB("uSimSoftBody::createSimData")
    /* stub */
}

void uSimSoftBody::enableColliderCollision() {
    if (hasTarget()) {
        mBounding = MtGeomSphere(getTargetBoundingSphere());
        if (mpColliderNode != nullptr) {
            delete mpColliderNode;
            mpColliderNode = nullptr;
        }
        mpColliderNode = new (16u) sCollision::Node(nullptr, 0xFFFFFFFF, 0xFFFFFFFF, nullptr);
        mpColliderNode->setAttribute(mColliderFilter);
        mpColliderNode->addGeometry(&mBounding, 0xFFFFFFFF, 0xFFFFFFFF, nullptr, false, false);
        mColliderCollision = true;
    }
}

void uSimSoftBody::disableColliderCollision() {
    if (!mColliderCollision) {
        return;
    }
    if (mpColliderNode != nullptr) {
        delete mpColliderNode;
        mpColliderNode = nullptr;
    }
    mColliderCollision = false;
}

void uSimSoftBody::setSPS(rSoundPhysicsSoftBody* p) {
    if (mpResSPS != nullptr) {
        mpResSPS->release();
        mpResSPS = nullptr;
    }
    mpResSPS = p;
    if (p != nullptr) {
        p->addRef();
        if (mpSound != nullptr) {
            delete mpSound;
            mpSound = nullptr;
        }
        cSoundPhysicsSoftBody* pSoft = new cSoundPhysicsSoftBody();
        mpSound = pSoft;
        pSoft->setResource(mpResSPS);
        mSoundThreashold = mpResSPS->mMinDistance;
    }
}

void uSimSoftBody::setTargetUnit(uModel* pTU) {
    if (pTU->mpModel == nullptr) {
        return;
    }
    if ((pTU->mpModel->mAttr & 16u) == 0) {
        return;
    }
    if (mpResWeightMap == nullptr) {
        return;
    }
    if ((mpResWeightMap->mAttr & 16u) == 0) {
        return;
    }
    mpTargetUnit = pTU;
    createSimData();
}

void uSimSoftBody::setDeformWeightMap(rDeformWeightMap* p) {
    if (mpResWeightMap != nullptr) {
        mpResWeightMap->release();
        mpResWeightMap = nullptr;
    }
    mpResWeightMap = p;
    if (p == nullptr) {
        return;
    }
    p->addRef();
    if (!hasTarget()) {
        return;
    }
    if ((mpResWeightMap->mAttr & 16u) == 0) {
        return;
    }
    createSimData();
}

uISC* uSimSoftBody::getUnitISC() {
    // workaround
    if (mpISC != nullptr && reinterpret_cast<cUnit*>(mpISC)->isEnable()) {
        return mpISC;
    }
    return nullptr;
}

MtUI* uSimSoftBody::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uSimSoftBody::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetUnit", reinterpret_cast<MtObject* *>(&mpTargetUnit), 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRecalcNormal", &mRecalcNormal, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableVTF", &mEnableVTF, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnableR2VB", &mEnableR2VB, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGrassWind", &mGrassWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetailedWind", &mDetailedWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPseudoWind", &mPseudoWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindScalePoint", &mWindScalePoint, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindScaleDirection", &mWindScaleDirection, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGroupMask", &mWindGroupMask, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayDirection0", &mSbRayDirection0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayStartPos0", &mSbRayStartPos0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayRadius0", &mSbRayRadius0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayPower0", &mSbRayPower0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayAttenuator0", &mSbRayAttenuator0, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayDirection1", &mSbRayDirection1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayStartPos1", &mSbRayStartPos1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayRadius1", &mSbRayRadius1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayPower1", &mSbRayPower1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbRayAttenuator1", &mSbRayAttenuator1, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColTest", &mColTest, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxForce", &mMaxForce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColMode", &mColMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlowSpPos", &mBlowSpPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlowSpRad", &mBlowSpRad, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSphereFriction", &mSphereFriction, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNCollision", &mNCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNCGlobalWeight", &mNCGlobalWeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mImageSpaceCollision", &mImageSpaceCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpISC", reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::getUnitISC), reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::setUnitISC), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mApproxScrCollision", &mApproxScrCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScrCollision", &mScrCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbcType", &mSbcType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbcFilter", &mSbcFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mColliderCollision", reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::getColliderCollision), reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::setColliderCollision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpColliderNode", reinterpret_cast<MtObject* *>(&mpColliderNode), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderFilter", &mColliderFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderType", &mColliderType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVtxColSize", &mVtxColSize, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAvoidZFight", &mAvoidZFight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResWeightMap", "resource", reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::getDeformWeightMap), reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::setDeformWeightMap), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSoundTrace", &mSoundTrace, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDevelopDrawScale", &mDevelopDrawScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDevelopDrawOffset", &mDevelopDrawOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpResSPS", "resource", reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::getSPS), reinterpret_cast<MT_MFUNC>(&::uSimSoftBody::setSPS), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mSoundThreashold", &mSoundThreashold, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Rebuild Skinning Data", static_cast<MT_MFUNC>(&::uSimSoftBody::evRebuildSkinningData), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stop", static_cast<MT_MFUNC>(&::uSimSoftBody::evButtonStopSimulation), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Start", static_cast<MT_MFUNC>(&::uSimSoftBody::evButtonStartSimulation), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Simulation", &mSimON, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResetRestart", &mResetRestart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSimCulling", &mSimCulling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Sim TimeStep", &mTimeStep, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlpha", &mAlpha, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxIterate", &mMaxIterate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGravity", &mGravity.x, 32u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "mWeightOffset", &mWeightOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIsDbDisp", &mIsDbDisp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSimState", &mSimState, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldCoeffTrans", &mWorldCoeffTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorldCoeffRot", &mWorldCoeffRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "BaseJointNo", &mBaseJointNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLocalOnly", &mLocalOnly, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexDepthNorm[0]", reinterpret_cast<MtObject* *>(&mpTexDepthNorm[0]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexDepthNorm[1]", reinterpret_cast<MtObject* *>(&mpTexDepthNorm[1]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexColTerrain[0]", reinterpret_cast<MtObject* *>(&mpTexColTerrain[0]), 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseLOD", &mUseLOD, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUse16bit", &mUse16bit, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUse8Weight", &mUse8Weight, 0u, 0u);
    this->cUnit::createProperty(s);
}

void uSimSoftBody::setUnitISC(uISC* pUnit) {
    mpISC = pUnit;
}

static auto ddon_emit_0x01b64700 __attribute__((used)) = &uSimSoftBody::getColliderCollision;

void uSimSoftBody::setColliderCollision(bool flag) {
    if (flag) {
        enableColliderCollision();
    } else {
        if (mColliderCollision) {
            if (mpColliderNode != nullptr) {
                delete mpColliderNode;
                mpColliderNode = nullptr;
            }
            mColliderCollision = false;
        }
    }
}

static auto ddon_emit_0x01b64760 __attribute__((used)) = &uSimSoftBody::getDeformWeightMap;

static auto ddon_emit_0x01b64770 __attribute__((used)) = &uSimSoftBody::getSPS;

void uSimSoftBody::evButtonStopSimulation() {
    mSimON = false;
}

void uSimSoftBody::evButtonStartSimulation() {
    if (mSimON) {
        return;
    }
    mSimON = true;
}

void uSimSoftBody::colliderContactCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mode != sCollision::PHASE_ENUM) {
        return;
    }
    MtGeomConvex* t0 = pNode->getGeometry(HitGeomID);
    mpColliderGeoms[mIntersectedColliderNum] = t0;
    mIntersectedColliderNum = ((mIntersectedColliderNum + 1u) <= 24u) ? (mIntersectedColliderNum + 1u) : 23u;
}

void uSimSoftBody::move() {
    if (mBuildState == REBUILD_FINISH) {
        mBuildState = REBUILD_NONE;
    }
    if (sRender::getInstance()->isDeviceReset() != 0) {
        applyWorldOffset(MtVector3::Zero, MtVector3::Zero);
        mInitOk = 0;
    }
    if (!mEnableVTF) {
        return;
    }
    if (hasTarget() && !isTargetEnable()) {
        setNullTarget();
        return;
    }
    if (mColliderCollision) {
        mIntersectedColliderNum = 0;
        sCollision::getInstance()->getCollider()->enumContact(mpColliderNode, mColliderType, this, reinterpret_cast<sCollision::OBJ_FUNC>(&uSimSoftBody::colliderContactCallback), 0, 0);
    }
    if (hasTarget()) {
        if (mScrCollision || mColliderCollision) {
            mBounding = MtGeomSphere(getTargetBoundingSphere());
        }
    }
}

void uSimSoftBody::restartSimulation(u32 loopNum) {
    applyWorldOffset(MtVector3::Zero, MtVector3::Zero);
    if (!mResetRestart) {
        if (loopNum == 0xFFFFFFFFu) {
            mInitOk = 0;
        }
    } else {
        mInitOk = 0;
    }
}

void uSimSoftBody::startSimulation(u32 loopNum) {
    if (mSimON) {
        return;
    }
    mSimON = true;
}

void uSimSoftBody::stopSimulation() {
    mSimON = false;
}

__attribute__((weak)) void uSimSoftBody::createApproxScrCollisionGPU(cDraw* pdraw) {
    DDON_STUB("uSimSoftBody::createApproxScrCollisionGPU")
    /* stub */
}

void uSimSoftBody::enableApproxScrCollision() {
    mApproxScrCollision = true;
    mColTerrainListSize = 1;
    mCallCreateApproxScrCollisionGPU = true;
}

__attribute__((weak)) void uSimSoftBody::broadPhaseCollision() {
    DDON_STUB("uSimSoftBody::broadPhaseCollision")
    /* stub */
}

void uSimSoftBody::moveAfter() {
    if (!mEnableVTF || mpResWeightMap == nullptr || !hasTarget() || mSimState == 0 || mNumParticles == 0) {
        return;
    }
    if (mVfrIterate == 0) {
        return;
    }
    mVbufNo = mFrameCount % 3;
    ++mFrameCount;
    broadPhaseCollision();
    if (mpSound != nullptr && mpSoundBuffer != nullptr) {
        f32 maxval = 0.0f;
        s32 idx = -1;
        for (u32 i = 0; i < mpResWeightMap->mpLOD->mVtxTexH * 32; ++i) {
            f32 lensq = mpSoundBuffer[i].x * mpSoundBuffer[i].x;
            if (lensq < 10000000.0f && lensq > mSoundThreashold && lensq > maxval) {
                maxval = lensq;
                idx = i;
            }
        }
        if (idx >= 0) {
            f32 param = maxval;
            u32 id = static_cast<u32>(mpSoundBuffer[idx].y);
            if (id < 64) {
                mpSound->requestSe(id, param, mpTargetUnit, -1, reinterpret_cast<uintptr>(this));
                if (mSoundTrace) {
                    getTargetPos();
                }
            }
        }
    }
}

__attribute__((weak)) void uSimSoftBody::draw(cDraw* pdraw) {
    DDON_STUB("uSimSoftBody::draw")
    /* stub */
}

__attribute__((weak)) void uSimSoftBody::psSkinningGPU(cDraw* pdraw, u32 lodidx, u32 mode) {
    DDON_STUB("uSimSoftBody::psSkinningGPU")
    /* stub */
}

void uSimSoftBody::initGPU(cDraw* pdraw, u32 lodidx) {
    for (u32 i = 0; i < 3; i++) {
        pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
        pdraw->setDrawPriority(mPriority++);
        pdraw->setTechnique(0xEE2DAB47u, 11, 0u);
        pdraw->setTexture(0x2D4EF3D3u, mpLOD[lodidx].mpTexSkin[0]);
        pdraw->setTexture(0xB85553D4u, mpResWeightMap->mpLOD[lodidx].mpTexInit);
        pdraw->beginConstantBuffer(0x30Du, true);
        pdraw->endConstantBuffer(0x30Du);
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x311u, false);
        if (pct != nullptr) {
            pct->setScalarF(0x0000u, 0.25f);
            pct->setScalarF(0x1000u, 32.0f);
            pct->setScalarF(0x2000u, static_cast<f32>(mpResWeightMap->mpLOD[lodidx].mVtxTexH));
            pct->setScalarF(0x3000u, 32.0f);
            pct->setScalarF(0x4000u, static_cast<f32>(mpResWeightMap->mpLOD[lodidx].mVtxTexH));
        }
        pdraw->endConstantBuffer(0x311u);
        pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
        pdraw->setInputLayout(0xCC1FE065u, 0u);
        pdraw->setVertexBuffer(0u, mpResWeightMap->mpQuadVB, 8u, 0u);
        pdraw->setRenderTarget(mpLOD[lodidx].mpTexSwapX[0][i]->mpRTView[0], nullptr, 0u, 0u);
        pdraw->setViewport(MtRect(0, 0, mpLOD[lodidx].mpTexSwapX[0][i]->mpRTView[0]->getWidth(), mpLOD[lodidx].mpTexSwapX[0][i]->mpRTView[0]->getHeight()));
        pdraw->clear(0xFu, MtColorF::Zero, 1.0f, 0u);
        pdraw->beginDraw();
        pdraw->draw(4u, 0u);
        pdraw->endDraw();
    }
}

__attribute__((weak)) void uSimSoftBody::psSkinningAddPosGPU(cDraw* pdraw, u32 lodidx) {
    DDON_STUB("uSimSoftBody::psSkinningAddPosGPU")
    /* stub */
}

__attribute__((weak)) void uSimSoftBody::integrateGPU(cDraw* pdraw, u32 lodidx) {
    DDON_STUB("uSimSoftBody::integrateGPU")
    /* stub */
}

void uSimSoftBody::solveEdgeConstGPU2(cDraw* pdraw, u32 batch, u32 lodidx) {
    pdraw->setDrawPriority(mPriority++);
    pdraw->setTexture(0x2D4EF3D3u, mpResWeightMap->mpLOD[lodidx].mpTexBatchVtx[batch]);
    pdraw->setTexture(0xB85553D4u, mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapCurr]);
    pdraw->setTexture(0x820603D6u, mpLOD[lodidx].mpTexSkin[0]);
    pdraw->setRenderTarget(mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->getRenderTargetView(0), nullptr, 0, 0);
    pdraw->beginDraw();
    pdraw->draw(4, 0);
    pdraw->endDraw();
}

__attribute__((weak)) void uSimSoftBody::solveConstGPU(cDraw* pdraw, u32 lodidx) {
    DDON_STUB("uSimSoftBody::solveConstGPU")
    /* stub */
}

__attribute__((weak)) void uSimSoftBody::solveConstIscGPU(cDraw* pdraw, u32 lodidx) {
    DDON_STUB("uSimSoftBody::solveConstIscGPU")
    /* stub */
}

void uSimSoftBody::toLocalSpaceGPU(cDraw* pdraw, u32 lodidx) {
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->setDrawPriority(mPriority++);
    pdraw->setTechnique(0xEE2DAB47u, 9, 0u);
    pdraw->setTexture(0x2D4EF3D3u, mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapCurr]);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setInputLayout(0xCC1FE065u, 0u);
    pdraw->setVertexBuffer(0u, mpResWeightMap->mpQuadVB, 8u, 0u);
    pdraw->setRenderTarget(mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0], nullptr, 0u, 0u);
    pdraw->setViewport(MtRect(0, 0, mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0]->getWidth(), mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0]->getHeight()));
    pdraw->beginDraw();
    pdraw->draw(4u, 0u);
    pdraw->endDraw();
    u32 discard = mpLOD[lodidx].mSwapNext;
    mpLOD[lodidx].mSwapNext = mpLOD[lodidx].mSwapCurr;
    mpLOD[lodidx].mSwapCurr = discard;
    pdraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pdraw->setDrawPriority(mPriority++);
    pdraw->setTechnique(0xEE2DAB47u, 9, 0u);
    pdraw->setTexture(0x2D4EF3D3u, mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapPrev]);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
    pdraw->setInputLayout(0xCC1FE065u, 0u);
    pdraw->setVertexBuffer(0u, mpResWeightMap->mpQuadVB, 8u, 0u);
    pdraw->setRenderTarget(mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0], nullptr, 0u, 0u);
    pdraw->setViewport(MtRect(0, 0, mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0]->getWidth(), mpLOD[lodidx].mpTexSwapX[0][mpLOD[lodidx].mSwapNext]->mpRTView[0]->getHeight()));
    pdraw->beginDraw();
    pdraw->draw(4u, 0u);
    pdraw->endDraw();
    discard = mpLOD[lodidx].mSwapNext;
    mpLOD[lodidx].mSwapNext = mpLOD[lodidx].mSwapPrev;
    mpLOD[lodidx].mSwapPrev = discard;
}

__attribute__((weak)) u32 uSimSoftBody::callDrawPrim(cDraw* pdraw, u32 primIdx, u32 step) {
    DDON_STUB("uSimSoftBody::callDrawPrim")
    return {};
}

__attribute__((weak)) void uSimSoftBody::callDraw(cDraw* pdraw) {
    DDON_STUB("uSimSoftBody::callDraw")
    /* stub */
}

__attribute__((weak)) void uSimSoftBody::callDrawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uSimSoftBody::callDrawModel")
    /* stub */
}

const MtDTI& uSimSoftBody::getDTI() const {
    return uSimSoftBody::DTI;
}

void uSimSoftBody::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWorldOffset = offset;
    mIsApplyWorldOffset = true;
}

void uSimSoftBody::setNullTarget() {
    mpTargetUnit = nullptr;
}

bool uSimSoftBody::hasTarget() const {
    if (mpTargetUnit != nullptr) {
        return mpTargetUnit->mpModel != nullptr;
    } else {
        return false;
    }
}

bool uSimSoftBody::isTargetEnable() const {
    return (mpTargetUnit->mBeFlag - 1u) <= 1u;
}

nDraw::VertexBuffer* uSimSoftBody::getTargetVertexBuffer() const {
    return mpTargetUnit->mpModel->mpVertexBuffer;
}

nDraw::IndexBuffer* uSimSoftBody::getTargetIndexBuffer() const {
    return mpTargetUnit->mpModel->mpIndexBuffer;
}

const rModel::PRIMITIVE_INFO* uSimSoftBody::getTargetPrimitives() const {
    return mpTargetUnit->mpModel->mPrimitiveInfo;
}

u32 uSimSoftBody::getTargetPrimitiveNum() const {
    return mpTargetUnit->mpModel->mPrimitiveNum;
}

u32 uSimSoftBody::getTargetJointNum() const {
    return mpTargetUnit->mJointNum;
}

bool uSimSoftBody::isTargetPartsDisp(u32 no) const {
    return ((mpTargetUnit->mPartsDisp[no >> 5] >> (no & 31u)) & 1u) != 0;
}

const MtVector3& uSimSoftBody::getTargetPos() const {
    return mpTargetUnit->mPos;
}

MtVector3 uSimSoftBody::calcTargetBaseCenterPos() {
    return mpTargetUnit->calcBaseCenterPos();
}

u32 uSimSoftBody::getTargetLODLevel(s32 dist) {
    return mpTargetUnit->getLODLevel(dist);
}

void uSimSoftBody::setTargetPrimState(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp) {
    mpTargetUnit->setPrimState(pdraw, pp);
}

const MtMatrix& uSimSoftBody::getTargetJointMatrix(s32 jointIndex) const {
    if (jointIndex > -1) {
        return mpTargetUnit->mJoint[static_cast<unsigned int>(jointIndex)].mWmat;
    } else {
        return mpTargetUnit->mWmat;
    }
}

const MtMatrix uSimSoftBody::getTargetJointLocalMatrix(s32 jointIndex) const {
    MtMatrix mat;
    if (jointIndex < 0) {
        mat = mpTargetUnit->mWmat;
    } else {
        mat = MtMatrix::Identity;
        u32 parent = jointIndex;
        do {
            MtMatrix lmat;
            lmat.setRotateQuaternion(mpTargetUnit->getJointFromIndex(parent)->mQuat);
            lmat.m[3] = MtVector4(mpTargetUnit->getJointFromIndex(parent)->mTrans, 1.0f);
            mat = mat * lmat;
            parent = mpTargetUnit->getJointFromIndex(parent)->getParentIndex();
        } while (parent != 0xff);
    }
    return mat;
}

s32 uSimSoftBody::getTargetJointIndexFromNo(s32 no) const {
    if (no > -1) {
        if (static_cast<int>(mpTargetUnit->mJointNum) >= static_cast<int>(mpTargetUnit->mJointTable[static_cast<unsigned char>(no)])) {
            return mpTargetUnit->mJointTable[static_cast<unsigned char>(no)];
        }
    }
    return -1;
}

s32 uSimSoftBody::cullingTargetModel(cDraw* pdraw) {
    return mpTargetUnit->cullingModel(pdraw);
}

void uSimSoftBody::setTargetCommonState(cDraw* pdraw) {
    mpTargetUnit->setCommonState(pdraw);
}

void uSimSoftBody::updateTargetBoundary() {
    mpTargetUnit->updateBoundary();
}

const MtSphere& uSimSoftBody::getTargetBoundingSphere() const {
    return mpTargetUnit->mBoundingSphere;
}

void uSimSoftBody::getTargetBoundingAABB(MtAABB& aabb) const {
    getTargetBoundingSphere().getBoundingAABB(aabb);
}

void uSimSoftBody::getTargetTightBoundingAABB(MtAABB& aabb) const {
    MtVector3 temppos[8];
    mpTargetUnit->getBoundingBox().getVertex(temppos);
    aabb = MtAABB(temppos, 8);
}

void uSimSoftBody::createSkinningMatrix(MtVector4* pdst, u32 jnt_num) {
    if (jnt_num != 0) {
        const MtMatrix* pimat = mpTargetUnit->mpModel->mImat;
        for (u32 i = 0; i < jnt_num; i++) {
            MtMatrix tmat;
            tmat.setMulTransposeMatrix(pimat[i], getTargetJointMatrix(i));
            pdst[0] = tmat.m[0];
            pdst[1] = tmat.m[1];
            pdst[2] = tmat.m[2];
            pdst += 3;
        }
    } else {
        MtMatrix tmat = getTargetJointMatrix(-1);
        tmat = tmat.transpose();
        pdst[0] = tmat.m[0];
        pdst[1] = tmat.m[1];
        pdst[2] = tmat.m[2];
    }
}

bool uSimSoftBody::isThisUnit(cUnit* punit) {
    if (punit != mpTargetUnit) {
        return punit == mpTargetUnit->mpParent;
    } else {
        return true;
    }
}

