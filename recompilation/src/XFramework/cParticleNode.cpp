// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleNode.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleManager.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sGpuParticle.h"
#include "uBaseEffect.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cParticleNode::getDTI() const {
    return cParticleNode::DTI;
}

void* cParticleNode::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleNode::DTI)->memAlloc(sz, align, cParticleNode::DTI.mID);
}

cParticleNode::cParticleNode() {
    mConstUpdateFlag = 1;
    for (s32 ctr = 0; ctr < 4; ctr++) {
        mParam[ctr] = MtMatrix::Zero;
    }
    mParticleNum = 0;
    mParticleMoveNum = 0;
    mLifeRate = 1.0f;
    mParticleScaleBase = 1.0f;
    mParticleScale = 1.0f;
    mTime = -1.0f;
    mNodeLoopNum = 0;
    mNodeLoopCtr = 0;
    mPatPoint = MtPoint::Zero;
    mPatSize = 0;
    mPatColNum = 0;
    mPatTotalNum = 0;
    mPatNoMax = 0;
    mNodeLoopFlag = 1;
    mLoopStartFlag = 0;
    mPatNoInpFlag = 0;
    mColorVecFlag = 0;
    mNodeDrawType = NODE_DRAW_TYPE_BEZIER;
    mNodeRangeType = 0;
    for (s32 ctr = 0; ctr < 8; ctr++) {
        mDrawVolume[ctr] = 1.0f;
    }
}

cParticleNode::~cParticleNode() {
}

bool cParticleNode::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (!cParticleManager::constructParam(pOwner, ListNo, ManagerNo)) {
        return false;
    }
    rEffectList* pEffectList = mpOwner->getEffectList();
    rEffectList::EFL_INDEX* pIndex = pEffectList->getEFLIndex(ListNo);
    mpParticleParam = pEffectList->getParticleParam(pIndex);
    mpLifeParam = pEffectList->getLifeParam(pIndex);
    mParticleType = pIndex->ParticleType;
    mLifeType = pIndex->LifeType;
    mParticleNum = mpGeneratorParam->ParticleNum;
    if (!(mpGeneratorParam->GeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_VOLUME_FIX)) {
        switch (mParticleVolume) {
        case 0:
            mParticleNum = mParticleNum * 5 / 16;
            break;
        case 1:
            mParticleNum = mParticleNum * 9 / 16;
            break;
        }
    }
    if (mParticleNum == 0) {
        mParticleNum = 1;
    }
    mParticleMoveNum = mParticleNum;
    mParticleBuffSize = (sizeof(cParticle) + getParticleLifeSize() + 15) & ~15u;
    return true;
}

__attribute__((weak)) void cParticleNode::initParam() {
    DDON_STUB("cParticleNode::initParam")
    /* stub */
}

void cParticleNode::resetParam() {
    cParticleManager::resetParam();
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR:
        mKeepHoldFlag = mpLifeParam->KeepHoldFlag;
        break;
    default:
        mKeepHoldFlag = 1;
        break;
    }
    initNodeLoop();
}

void cParticleNode::restart() {
    cParticleManager::restart();
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR:
        mKeepHoldFlag = mpLifeParam->KeepHoldFlag;
        break;
    default:
        mKeepHoldFlag = 1;
        break;
    }
    rEffectList::EFL_PARTICLE_NODE_BILLBOARD* pNodeBillboardParam = static_cast<rEffectList::EFL_PARTICLE_NODE_BILLBOARD*>(mpParticleParam);
    mNodeLoopNum = pNodeBillboardParam->NodeLoopNum;
    initNodeLoop();
}

void cParticleNode::finish(bool Mode) {
    cParticleManager::finish(Mode);
    if (mGeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_SYNCHRO_VANISH) {
        mStatus |= MAN_STATUS_VANISH;
    }
    if ((mGeneratorOptionFlag & rEffectList::GENERATOR_OPTION_FLAG_REVIVAL) && !Mode) {
        mRno = MAN_RNO_REVIVAL;
    } else {
        mStatus |= MAN_STATUS_FINISH | MAN_STATUS_PARTICLE_MOVE;
        mRno = MAN_RNO_FINISH;
        if (mNodeLoopFlag) {
            mNodeLoopFlag = 0;
            mNodeLoopNum = 2;
            mNodeLoopCtr = 1;
        }
    }
}

void cParticleNode::setup() {
    this->cParticleManager::setup();
    mpOwner->setupNode(this);
    mStatus = mStatus | 0x10000u;
}

u32 cParticleNode::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleNode::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleNode::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextParticle(mParticleNum)) == nullptr) {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    } else {
        return true;
    }
}

void cParticleNode::updateWorldMatrix() {
    mParticleScale = mParticleScaleBase * mpOwner->getParticleScale();
    mMatrix = getWorldMatrix();
    if (mpJoint->getRelationScaleType() == rEffectList::RELATION_SCALE_TYPE_FULL) {
        mParticleScale *= getLargestScale();
        MtVector3 scale = getScale();
        mMatrix.m[0] *= scale.x;
        mMatrix.m[1] *= scale.y;
        mMatrix.m[2] *= scale.z;
    }
    switch (updateBoundaryControl()) {
    case 2:
        finish(true);
        break;
    case 3:
        finish(true);
        mRno = MAN_RNO_KILL;
        mParticleMoveNum = 0;
        break;
    }
    updateLevelCorrection();
    mpOwner->applyNodeWorldMatrix(this);
    mStatus |= MAN_STATUS_SETUP_WORLD_MATRIX;
}

void cParticleNode::applyWorldOffset(const MtVector3& Offset) {
    mMatrix.m[3] += MtVector4(Offset, 0.0f);
}

__attribute__((weak)) bool cParticleNode::move() {
    DDON_STUB("cParticleNode::move")
    return {};
}

void cParticleNode::updateConst() {
    updateWorldMatrix();
}

void cParticleNode::update() {
    if (mRno == MAN_RNO_SET || mRno == MAN_RNO_FINISH) {
        f32 addTime = mpOwner->getDeltaTimeRate() * mParticleSpeed;
        if (mNodeLoopFlag) {
            f32 t0 = mTime + addTime;
            mTime = t0 - static_cast<s32>(t0);
        } else {
            mTime += addTime;
            if (mNodeLoopCtr) {
                s32 quot = static_cast<s32>(mTime);
                if (quot > 0) {
                    mTime -= quot;
                    if (mNodeLoopCtr < static_cast<u32>(quot)) {
                        mNodeLoopCtr = 0;
                    } else {
                        mNodeLoopCtr -= quot;
                    }
                }
            }
        }
    }
}

void cParticleNode::draw(cDraw* pDraw, s32 Transparency, u8*) {
    if (mParticleMoveNum != 0 && (mRno == MAN_RNO_SET || mRno == MAN_RNO_FINISH) && mParticleScale != 0.0f && mLifeRate != 0.0f) {
        if (!isCulling(pDraw)) {
            u32 particleNum = static_cast<u32>(mParticleMoveNum * mDrawVolume[pDraw->getDrawView()]);
            if (particleNum != 0) {
                drawGpuParticle(pDraw, Transparency * (1.0f / 256.0f), particleNum);
            }
        }
    }
}

__attribute__((weak)) void cParticleNode::initParamCommon() {
    DDON_STUB("cParticleNode::initParamCommon")
    /* stub */
}

void cParticleNode::initCoreParticle() {
    cParticle* pParticle = getCoreParticle();
    pParticle->start(0, 0);
    cParticleLifeCommon* pParticleLifeCommon = getCoreParticleLifeCommon();
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
        initParticleLifeFrame(pParticle, static_cast<cParticleLifeFrame*>(pParticleLifeCommon));
        break;
    case rEffectList::LIFE_TYPE_KEYFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_KEYFRAME_COLOR:
        // workaround
        initParticleLifeKeyframe(pParticle, reinterpret_cast<cParticleLifeKeyframe*>(pParticleLifeCommon));
        break;
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR:
        initParticleLifeHideframe(pParticle, static_cast<cParticleLifeFrame*>(pParticleLifeCommon));
        break;
    case rEffectList::LIFE_TYPE_CURVEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_CURVEFRAME_COLOR:
        initParticleLifeCurveframe(pParticle, static_cast<cParticleLifeCurveframe*>(pParticleLifeCommon));
        break;
    default:
        pParticleLifeCommon->mLifeRate = 1.0f;
        break;
    }
    if (mLifeRateCurveFlag) {
        pParticleLifeCommon->curveLifeRate();
    }
}

bool cParticleNode::moveCoreParticle() {
    cParticle* pParticle = reinterpret_cast<cParticle*>(mpParticleBuff);
    pParticle->update(0);
    cParticleLifeCommon* pParticleLifeCommon = reinterpret_cast<cParticleLifeCommon*>(mpParticleBuff + sizeof(cParticle));
    bool continueFlag = true;
    switch (mLifeType) {
    case 1:
    case 2:
        continueFlag = moveParticleLifeFrame(pParticle, static_cast<cParticleLifeFrame*>(pParticleLifeCommon));
        break;
    case 3:
    case 4:
        continueFlag = moveParticleLifeKeyframe(pParticle, static_cast<cParticleLifeKeyframe*>(pParticleLifeCommon));
        break;
    case 5:
    case 6:
        continueFlag = moveParticleLifeHideframe(pParticle, static_cast<cParticleLifeFrame*>(pParticleLifeCommon));
        break;
    case 7:
    case 8:
        continueFlag = moveParticleLifeCurveframe(pParticle, static_cast<cParticleLifeCurveframe*>(pParticleLifeCommon));
        break;
    }
    if (mLifeRateCurveFlag) {
        pParticleLifeCommon->mLifeRate *= pParticleLifeCommon->mLifeRate;
    }
    mLifeRate = pParticleLifeCommon->mLifeRate;
    if (continueFlag) {
        if (mNodeLoopCtr != 0 || mNodeLoopFlag != 0 || mTime < 1.0f) {
            mParticleMoveNum = (mStatus & 4) ? mParticleNum : 0;
            return true;
        }
    }
    mParticleMoveNum = 0;
    return false;
}

void cParticleNode::drawGpuParticle(cDraw* pDraw, f32 Transparency, u32 ParticleNum) {
    if (mpContext == nullptr) {
        return;
    }
    u32 drawNum;
    if (mNodeRangeType == 0) {
        switch (getNodeDrawType()) {
        case NODE_DRAW_TYPE_BEZIER:
            drawNum = drawGpuParticleLoopOff<true, true, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_SPLINE:
            drawNum = drawGpuParticleLoopOff<true, false, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_BEZIER_ANIM:
            drawNum = drawGpuParticleLoopOff<true, true, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_SPLINE_ANIM:
            drawNum = drawGpuParticleLoopOff<true, false, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_BEZIER:
            drawNum = drawGpuParticleLoopOn<true, true, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_SPLINE:
            drawNum = drawGpuParticleLoopOn<true, false, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_BEZIER_ANIM:
            drawNum = drawGpuParticleLoopOn<true, true, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_SPLINE_ANIM:
            drawNum = drawGpuParticleLoopOn<true, false, true>(pDraw, Transparency, ParticleNum);
            break;
        default:
            return;
        }
    } else {
        switch (getNodeDrawType()) {
        case NODE_DRAW_TYPE_BEZIER:
            drawNum = drawGpuParticleLoopOff<false, true, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_SPLINE:
            drawNum = drawGpuParticleLoopOff<false, false, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_BEZIER_ANIM:
            drawNum = drawGpuParticleLoopOff<false, true, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_SPLINE_ANIM:
            drawNum = drawGpuParticleLoopOff<false, false, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_BEZIER:
            drawNum = drawGpuParticleLoopOn<false, true, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_SPLINE:
            drawNum = drawGpuParticleLoopOn<false, false, false>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_BEZIER_ANIM:
            drawNum = drawGpuParticleLoopOn<false, true, true>(pDraw, Transparency, ParticleNum);
            break;
        case NODE_DRAW_TYPE_LOOP_SPLINE_ANIM:
            drawNum = drawGpuParticleLoopOn<false, false, true>(pDraw, Transparency, ParticleNum);
            break;
        default:
            return;
        }
    }
    if (drawNum != 0) {
        mpContext->setTexture(pDraw, mpResourceInfo->mpTexture[0], mPatPoint, mPatSize, mPatColNum, mPatTotalNum);
        mpContext->drawParticleArray(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), drawNum, mMaterial, setPrimEnv(pDraw));
    }
}

inline cParticleNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleNode::MyDTI cParticleNode::DTI("cParticleNode", &::cParticleManager::DTI, 624ul, 0u, 0u);

MtObject* cParticleNode::MyDTI::newInstance() const {
    return new (16u) cParticleNode;
}

const MtDTI& cParticleNodeInfinite::getDTI() const {
    return cParticleNodeInfinite::DTI;
}

void* cParticleNodeInfinite::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleNodeInfinite::DTI)->memAlloc(sz, align, cParticleNodeInfinite::DTI.mID);
}

cParticleNodeInfinite::cParticleNodeInfinite() {
    mColorVecFlag = 1;
}

cParticleNodeInfinite::~cParticleNodeInfinite() {
}

bool cParticleNodeInfinite::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    return this->cParticleNode::constructParam(pOwner, ListNo, ManagerNo);
}

void cParticleNodeInfinite::initParam() {
    cParticleManager::initParam();
    initParamCommon();
    rEffectList::EFL_PARTICLE_NODE_BILLBOARD* pNodeBillboardParam = static_cast<rEffectList::EFL_PARTICLE_NODE_BILLBOARD*>(mpParticleParam);
    if (mpResourceInfo->getAnim() != nullptr) {
        rEffectAnim::SEQ_INDEX* pSeqIndex = mpResourceInfo->getAnim()->getSeqIndex(pNodeBillboardParam->SeqNoMin);
        mPatPoint = pSeqIndex->ConPatBasePoint;
        mPatSize = pSeqIndex->ConPatSizeW;
        mPatColNum = pSeqIndex->ConPatColNum;
        mPatTotalNum = pSeqIndex->ConPatTotalNum;
    }
    initInfNodeLoop();
}

void cParticleNodeInfinite::resetParam() {
    cParticleManager::resetParam();
    switch (mLifeType) {
    case 1:
    case 2:
    case 5:
    case 6:
        mKeepHoldFlag = mpLifeParam->KeepHoldFlag;
        break;
    default:
        mKeepHoldFlag = 1;
        break;
    }
    mNodeLoopFlag = 1;
    mNodeLoopCtr = 0;
    for (int i = 0; i < 8; i++) {
        mDrawVolume[i] = 1.0f;
    }
}

void cParticleNodeInfinite::restart() {
    cParticleManager::restart();
    switch (mLifeType) {
    case rEffectList::LIFE_TYPE_FRAME_ALPHA:
    case rEffectList::LIFE_TYPE_FRAME_COLOR:
    case rEffectList::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffectList::LIFE_TYPE_HIDEFRAME_COLOR:
        mKeepHoldFlag = mpLifeParam->KeepHoldFlag;
        break;
    default:
        mKeepHoldFlag = 1;
        break;
    }
    resetNodeParam();
}

u32 cParticleNodeInfinite::getParticleNum() const {
    return mParticleNum;
}

u32 cParticleNodeInfinite::getParticleMoveNum() const {
    return mParticleMoveNum;
}

bool cParticleNodeInfinite::allocMemory() {
    if ((mpContext = (sGpuParticle::mpInstance)->sGpuParticle::createContextInfParticle(mParticleNum)) == nullptr) {
        mpOwner->mStatus = mpOwner->mStatus | 0x8000000u;
        return false;
    } else {
        return true;
    }
}

__attribute__((weak)) bool cParticleNodeInfinite::move() {
    DDON_STUB("cParticleNodeInfinite::move")
    return {};
}

__attribute__((weak)) void cParticleNodeInfinite::update() {
    DDON_STUB("cParticleNodeInfinite::update")
    /* stub */
}

__attribute__((weak)) void cParticleNodeInfinite::draw(cDraw* pDraw, s32 Transparency, u8*) {
    DDON_STUB("cParticleNodeInfinite::draw")
    /* stub */
}

inline cParticleNodeInfinite::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleNodeInfinite::MyDTI cParticleNodeInfinite::DTI("cParticleNodeInfinite", &::cParticleNode::DTI, 624ul, 0u, 0u);

MtObject* cParticleNodeInfinite::MyDTI::newInstance() const {
    return new (16u) cParticleNodeInfinite;
}

inline void cParticleNode::resetNodeParam() {
    // unproven
    mNodeLoopCtr = 0;
    mNodeLoopFlag = 1;
    setDrawVolume(1.0f);
}

