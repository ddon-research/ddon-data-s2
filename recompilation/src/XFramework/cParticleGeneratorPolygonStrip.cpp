// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticleGeneratorPolygonStrip.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtSpline.h"
#include "cDraw.h"
#include "cParticle.h"
#include "cParticleGenerator.h"
#include "cParticleManager.h"
#include "cPrim.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#include "sPrimitive.h"
#include "uEffect.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }

inline cParticleGeneratorPolygonStrip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cParticleGeneratorPolygonStrip::MyDTI cParticleGeneratorPolygonStrip::DTI("cParticleGeneratorPolygonStrip", &::cParticleGenerator::DTI, 560ul, 0u, 0u);

MtObject* cParticleGeneratorPolygonStrip::MyDTI::newInstance() const {
    return new (16u) cParticleGeneratorPolygonStrip;
}

void* cParticleGeneratorPolygonStrip::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cParticleGeneratorPolygonStrip::DTI)->memAlloc(sz, align, cParticleGeneratorPolygonStrip::DTI.mID);
}

cParticleGeneratorPolygonStrip::cParticleGeneratorPolygonStrip() {
}

cParticleGeneratorPolygonStrip::~cParticleGeneratorPolygonStrip() {
}

bool cParticleGeneratorPolygonStrip::constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo) {
    if (this->cParticleGenerator::constructParam(pOwner, ListNo, ManagerNo)) {
        return constructParticleMapping(320u, ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpParticleParam) + 368)) * 32u) & 0x1FE0u);
    } else {
        return false;
    }
}

void cParticleGeneratorPolygonStrip::initParam() {
    cParticleGenerator::initParam();
    rEffectList::EFL_PARTICLE_POLYGON_STRIP* pPolygonStripParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam);
    mParticleRotOrder = pPolygonStripParam->RotOrder;
    mParticleRotAxisType = pPolygonStripParam->RotAxisType;
    mParticleDirAxisType = pPolygonStripParam->DirAxisType;
    if (mParticleDirAxisType != 6) {
        mParticleFlagBase |= cParticle::PTCL_FLAG_DEPEND_DIR;
    }
    mDrawType = initCullingParam() ? DRAW_TYPE_CULLING_POLYGON_STRIP : DRAW_TYPE_POLYGON_STRIP;
    u32 t0 = pPolygonStripParam->ColorPlaceType;
    initColor(static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->ColorFlag, static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->Color);
    if (t0 != 0) {
        mPlaceColor[0] = pPolygonStripParam->PlaceColor[0];
        mPlaceColor[1] = pPolygonStripParam->PlaceColor[1];
        mpOrgPlaceColor = pPolygonStripParam->PlaceColor;
    }
}

bool cParticleGeneratorPolygonStrip::allocMemory() {
    rEffectList::EFL_PARTICLE_POLYGON_STRIP* pPolygonStripParam = static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam);
    u32 drawBuffSize = ((pPolygonStripParam->SplineDivideNum + 1) * 2u * sizeof(MtVector4) + pPolygonStripParam->LineOfsNum * 40 + 15) & ~15u;
    if (pPolygonStripParam->LayerDivideNum != 0) {
        drawBuffSize += (pPolygonStripParam->LayerDivideNum + 4) * 128;
    }
    if (!mpOwner->updateDrawBuffSize(drawBuffSize)) {
        return false;
    }
    return initParticleMoveParam(0);
}

void cParticleGeneratorPolygonStrip::applyWorldOffset(const MtVector3& Offset) {
    cParticleGenerator::applyWorldOffset(Offset);
    cPolygonStrip* pPolygonStrip = static_cast<cPolygonStrip*>(mpMoveTopParticle);
    if (pPolygonStrip != nullptr) {
        u32 ofsNum = pPolygonStrip->getLineOfsNum();
        while (pPolygonStrip != nullptr) {
            pPolygonStrip->applyWorldOffset(Offset);
            pPolygonStrip->applyWorldOffsetStripPos(Offset);
            MtVector3* pPosArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pPolygonStrip));
            for (u32 ctr = 0; ctr < ofsNum; ctr++) {
                pPosArray[ctr] += Offset;
                pPosArray[ofsNum + ctr] += Offset;
            }
            pPolygonStrip = static_cast<cPolygonStrip*>(pPolygonStrip->getNext());
        }
    }
}

void cParticleGeneratorPolygonStrip::updateConst() {
    updateWorldMatrix();
    if (mpPath != nullptr) {
        movePath(true);
    }
    if (mpMoveTopParticle != nullptr) {
        if ((mStatus & 4u) != 0) {
            for (cParticle* v0_3 = mpMoveTopParticle;;) {
                if ((v0_3->mStatus & 1u) == 0) {
                    updateConstParticleMove(v0_3);
                    calcPolygonStripOldPos(static_cast<cPolygonStrip*>(v0_3));
                    calcPolygonStripCurPos(static_cast<cPolygonStrip*>(v0_3));
                }
                if (v0_3->mpNext != nullptr) {
                    v0_3 = v0_3->mpNext;
                } else {
                    break;
                }
            }
        }
    }
}

void cParticleGeneratorPolygonStrip::calcPolygonStripOldPos(cPolygonStrip* pPolygonStrip) {
    MtMatrix mat = calcParticleMatrix(pPolygonStrip->getFlag(), pPolygonStrip->mRot[pPolygonStrip->getOldDataIndex()], getParticleMoveCommon(pPolygonStrip)->mCurDir.normalize(), pPolygonStrip->getOldScale());
    MtVector3 vec;
    switch (mParticleRotAxisType) {
    case 0:
        vec = MtVector3::AxisX;
        break;
    case 1:
        vec = MtVector3(-1.0f, 0.0f, 0.0f);
        break;
    case 2:
        vec = MtVector3::AxisY;
        break;
    case 3:
        vec = MtVector3(0.0f, -1.0f, 0.0f);
        break;
    case 4:
    case 6:
        vec = MtVector3::AxisZ;
        break;
    case 5:
        vec = MtVector3(0.0f, 0.0f, -1.0f);
        break;
    default:
        vec = MtVector3::Zero;
        break;
    }
    vec = vec.transformNormal(mat);
    pPolygonStrip->mStripPos[pPolygonStrip->getOldDataIndex()][0] = pPolygonStrip->getOldPos() + vec * ((1.0f - pPolygonStrip->mWidthPlaceRate) * pPolygonStrip->mWidth[pPolygonStrip->getOldDataIndex()]);
    pPolygonStrip->mStripPos[pPolygonStrip->getOldDataIndex()][1] = pPolygonStrip->getOldPos() - vec * (pPolygonStrip->mWidthPlaceRate * pPolygonStrip->mWidth[pPolygonStrip->getOldDataIndex()]);
}

void cParticleGeneratorPolygonStrip::calcPolygonStripCurPos(cPolygonStrip* pPolygonStrip) {
    MtMatrix mat = calcParticleMatrix(pPolygonStrip->getFlag(), pPolygonStrip->mRot[pPolygonStrip->getCurDataIndex()], getParticleMoveCommon(pPolygonStrip)->mCurDir.normalize(), pPolygonStrip->getCurScale());
    MtVector3 vec;
    switch (mParticleRotAxisType) {
    case 4:
    case 6:
        vec = MtVector3::AxisZ;
        break;
    case 0:
        vec = MtVector3::AxisX;
        break;
    case 2:
        vec = MtVector3::AxisY;
        break;
    case 1:
        vec = MtVector3(-1.0f, 0.0f, 0.0f);
        break;
    case 3:
        vec = MtVector3(0.0f, -1.0f, 0.0f);
        break;
    case 5:
        vec = MtVector3(0.0f, 0.0f, -1.0f);
        break;
    default:
        vec = MtVector3::Zero;
        break;
    }
    vec = vec.transformNormal(mat);
    pPolygonStrip->mStripPos[pPolygonStrip->getCurDataIndex()][0] = pPolygonStrip->getCurPos() + vec * ((1.0f - pPolygonStrip->mWidthPlaceRate) * pPolygonStrip->mWidth[pPolygonStrip->getCurDataIndex()]);
    pPolygonStrip->mStripPos[pPolygonStrip->getCurDataIndex()][1] = pPolygonStrip->getCurPos() - vec * (pPolygonStrip->mWidthPlaceRate * pPolygonStrip->mWidth[pPolygonStrip->getCurDataIndex()]);
}

void cParticleGeneratorPolygonStrip::update() {
    cPolygonStrip* pPolygonStrip = static_cast<cPolygonStrip*>(mpMoveTopParticle);
    if (pPolygonStrip == nullptr) {
        return;
    }
    f32 inpRate = mTimeInterpolationRate;
    bool correctFlag = (mpJoint->mConstUpdateFlag || mConstUpdateFlag) && mpOwner->getDeltaTimeRate() > 1.0f;
    u32 ofsNum = pPolygonStrip->getLineOfsNum();
    u32 loopNum = mpOwner->getLoopNum();
    if (loopNum > ofsNum) {
        loopNum = ofsNum;
    }
    while (pPolygonStrip != nullptr) {
        pPolygonStrip->prefetch4();
        MtVector3* pPosArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pPolygonStrip));
        MtVector3 correctOfs0;
        MtVector3 correctOfs1;
        if (correctFlag) {
            correctOfs0 = pPosArray[0];
            correctOfs1 = pPosArray[ofsNum];
        }
        pPosArray[0] = MtVector3::lerp(pPolygonStrip->mStripPos[pPolygonStrip->mOldDataIndex][0], pPolygonStrip->mStripPos[pPolygonStrip->mCurDataIndex][0], inpRate);
        pPosArray[ofsNum] = MtVector3::lerp(pPolygonStrip->mStripPos[pPolygonStrip->mOldDataIndex][1], pPolygonStrip->mStripPos[pPolygonStrip->mCurDataIndex][1], inpRate);
        if (correctFlag) {
            correctOfs0 = pPosArray[0] - correctOfs0;
            correctOfs1 = pPosArray[ofsNum] - correctOfs1;
            for (u32 ctr = 1; ctr < loopNum; ctr++) {
                pPosArray[ctr] += correctOfs0;
                pPosArray[ofsNum + ctr] += correctOfs1;
            }
        }
        pPolygonStrip = static_cast<cPolygonStrip*>(pPolygonStrip->getNext());
    }
}

void cParticleGeneratorPolygonStrip::draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    if (mDrawType == 32) {
        drawParticleCullingPolygonStripLoop(pDraw, Transparency, pDrawBuff);
    } else {
        if (mDrawType == 8) {
            drawParticlePolygonStripLoop(pDraw, Transparency, pDrawBuff);
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawParticlePolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawParticlePolygonStripLoop")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawParticleCullingPolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawParticleCullingPolygonStripLoop")
    /* stub */
}

__attribute__((weak)) bool cParticleGeneratorPolygonStrip::initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param) {
    DDON_STUB("cParticleGeneratorPolygonStrip::initParticle")
    return {};
}

void cParticleGeneratorPolygonStrip::initPolygonStripPos(cPolygonStrip* pPolygonStrip) {
    calcPolygonStripCurPos(pPolygonStrip);
    pPolygonStrip->initOldStripPos();
    u32 ofsNum = pPolygonStrip->getLineOfsNum();
    MtVector3* pPosArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pPolygonStrip));
    MtVector3 pos0 = pPolygonStrip->getCurStripPos(0);
    MtVector3 pos1 = pPolygonStrip->getCurStripPos(1);
    for (u32 ctr = 0; ctr < ofsNum; ctr++) {
        pPosArray[ctr] = pos0;
        pPosArray[ofsNum + ctr] = pos1;
    }
    pPolygonStrip->initTimer(0, static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam)->FollowFrame.calcRange(getParticleRand()));
}

bool cParticleGeneratorPolygonStrip::moveParticleLoop() {
    if (!cParticleGenerator::moveParticleLoop()) {
        return false;
    }
    cParticle* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        if (moveParticlePolygonStrip(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
    if (getColorCorrectType() != 0) {
        for (cPolygonStrip* pPolygonStrip = static_cast<cPolygonStrip*>(mpMoveTopParticle); pPolygonStrip != nullptr; pPolygonStrip = static_cast<cPolygonStrip*>(pPolygonStrip->getNext())) {
            mpOwner->correctColorIntensity(this, pPolygonStrip->getCurColorPtr(), 2, pPolygonStrip->getCurIntIntensityPtr());
        }
    }
    if (mParticleCullingOffset != 0 && mpMoveTopParticle != nullptr) {
        moveParticleCullingLoop();
    }
    return true;
}

bool cParticleGeneratorPolygonStrip::moveParticlePolygonStrip(cParticle* pParticle) {
    cPolygonStrip* pPolygonStrip = static_cast<cPolygonStrip*>(pParticle);
    u32 particleFlag = pParticle->getFlag();
    if (pParticle->isAnimEnable()) {
        if (!moveParticleAnim(pParticle, pPolygonStrip->getAnim(), pPolygonStrip->getPatNoKeyframeRate())) {
            return false;
        }
        pPolygonStrip->updatePatNoRate();
    }
    moveParticleIntensity(pParticle);
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_DRAW_COMMON*>(mpParticleParam)->getKeyframeColorParam();
        pPolygonStrip->setSrcHeadColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygonStrip->getSrcHeadColorKeyframeRate()));
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam)->getKeyframePlaceColorParam();
        pPolygonStrip->setSrcPlaceColor(::nEffect::calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygonStrip->getSrcPlaceColorKeyframeRate()));
    }
    if ((particleFlag & cParticle::PTCL_FLAG_UPDATE_LIFE) != 0) {
        f32 lifeRate = getParticleLifeCommon(pParticle)->mLifeRate;
        pPolygonStrip->setCurHeadColor(calcLifeColor(pPolygonStrip->getSrcHeadColor(), lifeRate));
        if (pPolygonStrip->isColorPlace()) {
            pPolygonStrip->setCurPlaceColor(calcLifeColor(pPolygonStrip->getSrcPlaceColor(), lifeRate));
        } else {
            pPolygonStrip->setCurPlaceColor(pPolygonStrip->getCurHeadColor());
        }
    } else {
        pPolygonStrip->updateCurHeadColor();
        pPolygonStrip->updateCurPlaceColor();
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_SCALE) != 0) {
        if (!moveParticleScale(pParticle, 0.0f)) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_UPDATE_ROT) != 0) {
        MtVector3 curRot = pPolygonStrip->getCurRot();
        MtVector3 rotAdd = pPolygonStrip->getRotAdd();
        moveParticleRot(pParticle, curRot, pPolygonStrip->getOldRot(), rotAdd, static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam)->KeyframeRotParamOffset, static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam)->RotAddCoef);
        pPolygonStrip->setCurRot(curRot);
        pPolygonStrip->setRotAdd(rotAdd);
    }
    if ((pParticle->getStatus() & cParticle::PTCL_STATUS_KEYFRAME_WIDTH) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffectList::EFL_PARTICLE_POLYGON_STRIP*>(mpParticleParam)->getKeyframeWidthParam();
        f32 size = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolygonStrip->getWidthAdd());
        if (size < 0.0f) {
            size = 0.0f;
        }
        pPolygonStrip->setCurWidth(size);
        pParticle->addFlag(cParticle::PTCL_FLAG_UPDATE_SIZE);
    } else if ((pParticle->getStatus() & cParticle::PTCL_STATUS_CALC_WIDTH) != 0) {
        f32 size = pPolygonStrip->getNextWidth();
        if (size <= 0.0f) {
            return false;
        }
        pPolygonStrip->setCurWidth(size);
        }
    movePolygonStripPos(pPolygonStrip);
    return true;
}

void cParticleGeneratorPolygonStrip::movePolygonStripPos(cPolygonStrip* pPolygonStrip) {
    if (pPolygonStrip->getStatus() & cParticle::PTCL_STATUS_FOLLOW_CANCEL) {
        return;
    }
    if (mpOwner->getStatus() & uEffect::STATUS_CHAIN_RESET) {
        initPolygonStripPos(pPolygonStrip);
    }
    calcPolygonStripCurPos(pPolygonStrip);
    if (mpJoint->mConstUpdateFlag || mConstUpdateFlag) {
        calcPolygonStripOldPos(pPolygonStrip);
    }
    MtVector3* pPosArray = reinterpret_cast<MtVector3*>(getParticlePosBuff(pPolygonStrip));
    u32 ofsNum = pPolygonStrip->getLineOfsNum();
    for (u32 ctr = ofsNum - 1; ctr > 0; --ctr) {
        pPosArray[ctr] = pPosArray[ctr - 1];
        pPosArray[ofsNum + ctr] = pPosArray[ofsNum + ctr - 1];
    }
    pPosArray[0] = pPolygonStrip->getCurStripPos(0);
    pPosArray[ofsNum] = pPolygonStrip->getCurStripPos(1);
    if (pPolygonStrip->mStripTimer < pPolygonStrip->getLineOfsNum()) {
        ++pPolygonStrip->mStripTimer;
    }
    if (pPolygonStrip->mFollowTimer != 0) {
        --pPolygonStrip->mFollowTimer;
        if (pPolygonStrip->mFollowTimer == 0) {
            pPolygonStrip->initOldStripPos();
            pPolygonStrip->enableStatus(cParticle::PTCL_STATUS_FOLLOW_CANCEL);
            getParticleMoveCommon(pPolygonStrip)->mMoveRno = cParticle::PTCL_MOVE_RNO_STOP;
        }
    }
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawDividePolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawDividePolygonStrip")
    /* stub */
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawPolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawPolygonStrip")
    /* stub */
}

__attribute__((weak)) u32 cParticleGeneratorPolygonStrip::calcPolygonStripPos(cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cParticleGeneratorPolygonStrip::calcPolygonStripPos")
    return {};
}

bool cParticleGeneratorPolygonStrip::setPolygonStripVertexPattern(cPolygonStrip* pPolygonStrip, nPrim::TexCoord* pCoord) {
    f32 u0, v0, u1, v1;
    if (pPolygonStrip->isAnimEnable()) {
        rEffectAnim::SEQ_PAT* pSeqPat = pPolygonStrip->getSeqPat(mpResourceInfo->getAnim(), mTimeInterpolationRate);
        u0 = pSeqPat->U0;
        v0 = pSeqPat->V0;
        u1 = pSeqPat->U1;
        v1 = pSeqPat->V1;
    } else {
        u0 = 0.0f;
        v0 = 0.0f;
        u1 = 1.0f;
        v1 = 1.0f;
    }
    u32 animFlag = pPolygonStrip->getAnim()->getAnimFlag();
    if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
        f32 t0 = u0;
        u0 = u1;
        u1 = t0;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
        f32 t1 = v0;
        v0 = v1;
        v1 = t1;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_ROT) != 0) {
        pCoord[0].u = pCoord[1].u = u1;
        pCoord[0].v = pCoord[2].v = v0;
        pCoord[2].u = pCoord[3].u = u0;
        pCoord[1].v = pCoord[3].v = v1;
        return true;
    }
    pCoord[0].u = pCoord[2].u = u0;
    pCoord[0].v = pCoord[1].v = v0;
    pCoord[1].u = pCoord[3].u = u1;
    pCoord[2].v = pCoord[3].v = v1;
    return false;
}

__attribute__((weak)) void cParticleGeneratorPolygonStrip::drawDividePolygonStripPrim(cPrim* pPrim, nPrim::Vertex* pVertexBuff, const nPrim::Material& Material, s32 Zofs, s32 Depth, s32 Volume, bool NormalFlag, u32 LayerDivideNum) {
    DDON_STUB("cParticleGeneratorPolygonStrip::drawDividePolygonStripPrim")
    /* stub */
}

const MtDTI& cParticleGeneratorPolygonStrip::getDTI() const {
    return cParticleGeneratorPolygonStrip::DTI;
}

