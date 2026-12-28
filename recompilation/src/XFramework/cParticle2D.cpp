// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "cParticle2D.h"
#include "../MT/MtColor.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtSpline.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cPrim.h"
#include "cPrimTexHandle.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffect2D.h"
#include "rEffectAnim.h"
#include "rModel.h"
#include "sEffect.h"
#include "uEffect2D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { u32 calcKeyframeU32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Random); }
using u32 = unsigned int;
namespace nEffect { MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat2& Rate); }

void cParticle2DGenerator::constructParam(uEffect2D* pOwner, u32 ParticleNum, u32 ParticleTotalSize, u8* pParticleBuffTop) {
    mpOwner = pOwner;
    mGeneratorNo = 0xFFFF;
    mListNo = 0xFFFF;
    mParticleNum = ParticleNum;
    mParticleMoveNum = 0;
    mStatus = GEN_STATUS_ACTIVE;
    mpResourceInfo = nullptr;
    mGeneratorType = rEffect2D::GENERATOR_TYPE_SINGLE;
    mParticleType = rEffect2D::PARTICLE_TYPE_NUM;
    mLifeType = rEffect2D::LIFE_TYPE_NONE;
    mMoveType = rEffect2D::MOVE_TYPE_NONE;
    mpGeneratorParam = nullptr;
    mpParticleParam = nullptr;
    mpLifeParam = nullptr;
    mpMoveParam = nullptr;
    mParticlePosOffset = 0;
    mParticleLifeOffset = 0;
    mParticleMoveOffset = 0;
    mParticleTotalSize = ParticleTotalSize;
    mpParticleBuff = pParticleBuffTop;
    u32 particleMax = ParticleNum - 1;
    cParticle2D* pParticle = getParticle(0);
    mpMoveTopParticle = mpMoveBotParticle = nullptr;
    mpStockTopParticle = pParticle;
    pParticle->constructParam(nullptr, getParticle(1), 0);
    mpStockBotParticle = pParticle = getParticle(particleMax);
    pParticle->constructParam(getParticle(particleMax - 1), nullptr, particleMax);
    for (u32 ctr = 1; ctr < particleMax; ctr++) {
        pParticle = getParticle(ctr);
        pParticle->constructParam(getParticle(ctr - 1), getParticle(ctr + 1), ctr);
    }
}

bool cParticle2DGenerator::setResourceParam(u32 ListNo, u32 GeneratorNo) {
    rEffect2D* pEffect2D = this->mpOwner->mpEffect2D;
    rEffect2D::E2D_INDEX* pIndex = reinterpret_cast<rEffect2D::E2D_INDEX*>(pEffect2D->mpParamBuff + sizeof(rEffect2D::E2D_UNIT)) + ListNo;
    this->mpResourceInfo = &pEffect2D->mResourceInfo[ListNo];
    if (!this->mpResourceInfo->checkCreate()) {
        return false;
    }
    this->mListNo = ListNo;
    this->mGeneratorNo = GeneratorNo;
    this->mGeneratorType = pIndex->GeneratorType;
    this->mParticleType = pIndex->ParticleType;
    this->mLifeType = pIndex->LifeType;
    this->mMoveType = pIndex->MoveType;
    this->mpGeneratorParam = pIndex->GeneratorParamOffset ? reinterpret_cast<rEffect2D::E2D_GENERATOR*>(pEffect2D->mpParamBuff + pIndex->GeneratorParamOffset) : nullptr;
    this->mpParticleParam = pIndex->ParticleParamOffset ? reinterpret_cast<rEffect2D::E2D_PARTICLE_COMMON*>(pEffect2D->mpParamBuff + pIndex->ParticleParamOffset) : nullptr;
    this->mpLifeParam = pIndex->LifeParamOffset ? reinterpret_cast<rEffect2D::E2D_LIFE_FRAME*>(pEffect2D->mpParamBuff + pIndex->LifeParamOffset) : nullptr;
    this->mpMoveParam = pIndex->MoveParamOffset ? reinterpret_cast<rEffect2D::E2D_MOVE_COMMON*>(pEffect2D->mpParamBuff + pIndex->MoveParamOffset) : nullptr;
    if (this->mpGeneratorParam == nullptr || this->mpParticleParam == nullptr) {
        return false;
    }
    if (this->mParticleType == rEffect2D::PARTICLE_TYPE_MODEL) {
        rModel* pModel = this->mpResourceInfo->getModel();
        u32 materialNum = pModel->getMaterialNum();
        for (u32 materialCtr = 0; materialCtr < materialNum; materialCtr++) {
            if (!sEffect::getInstance()->isValidMaterial(pModel->getMaterial(materialCtr))) {
                return false;
            }
        }
    }
    this->mGeneratorOptionFlag = this->mpGeneratorParam->GeneratorOptionFlag;
    u32 offset = uEffect2D::getParticleSize(this->mParticleType);
    u32 particlePosSize = uEffect2D::getParticlePosSize(this->mParticleType, this->mpParticleParam);
    u32 particleLifeSize = uEffect2D::getParticleLifeSize(this->mLifeType);
    u32 particleMoveSize = uEffect2D::getParticleMoveSize(this->mMoveType);
    if (particlePosSize != 0) {
        this->mParticlePosOffset = offset;
        offset += particlePosSize;
    } else {
        this->mParticlePosOffset = 0;
    }
    if (particleLifeSize != 0) {
        this->mParticleLifeOffset = offset;
        offset += particleLifeSize;
    } else {
        this->mParticleLifeOffset = 0;
    }
    this->mParticleMoveOffset = offset;
    this->initParam();
    u32 vertexNum = 0;
    u32 drawBuffSize = 0;
    switch (this->mParticleType) {
    case rEffect2D::PARTICLE_TYPE_POLYLINE:
        {
            rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(this->mpParticleParam);
            vertexNum = pTexlineParam->LineOfsNum;
            if (pTexlineParam->LineDivideNum != 0) {
                drawBuffSize = ((vertexNum * sizeof(MtFloat2)) + 15u) & ~15u;
                vertexNum += (vertexNum - 1) * pTexlineParam->LineDivideNum;
            }
        }
        break;
    case rEffect2D::PARTICLE_TYPE_TEXLINE:
        {
            rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(this->mpParticleParam);
            vertexNum = pTexlineParam->LineOfsNum;
            if (pTexlineParam->LineDivideNum != 0) {
                drawBuffSize = ((vertexNum * sizeof(MtFloat2)) + 15u) & ~15u;
                vertexNum += (vertexNum - 1) * pTexlineParam->LineDivideNum;
            }
        }
        break;
    case rEffect2D::PARTICLE_TYPE_LINE:
        {
            rEffect2D::E2D_PARTICLE_LINE* pLineParam = static_cast<rEffect2D::E2D_PARTICLE_LINE*>(this->mpParticleParam);
            vertexNum = pLineParam->LineOfsNum;
            if (pLineParam->LineDivideNum != 0) {
                drawBuffSize = ((vertexNum * sizeof(MtFloat2)) + 15u) & ~15u;
                vertexNum += (vertexNum - 1) * pLineParam->LineDivideNum;
            }
        }
        break;
    default:
        break;
    }
    if (vertexNum != 0) {
        drawBuffSize += (vertexNum * 64) + (((vertexNum * sizeof(MtFloat2)) + 15u) & ~15u);
    }
    if (this->mpOwner->mDrawBuffSize < drawBuffSize) {
        this->mpOwner->mDrawBuffSize = drawBuffSize;
    }
    return true;
}

__attribute__((weak)) void cParticle2DGenerator::initParam() {
    DDON_STUB("cParticle2DGenerator::initParam")
    /* stub */
}

void cParticle2DGenerator::restart() {
    mStatus &= ~GEN_STATUS_FINISH;
    mStatus |= GEN_STATUS_ACTIVE;
    mRno = GEN_RNO_INIT;
    resetParam();
}

void cParticle2DGenerator::finish() {
    mStatus |= GEN_STATUS_FINISH;
    mRno = GEN_RNO_FINISH;
}

void cParticle2DGenerator::updatePosition() {
    if (mpOwner->getStatus() & uEffect2D::STATUS_WORLD_POS) {
        uCoord* t0 = mpOwner->getParent();
        s32 parentNo;
        if (t0 != nullptr && (parentNo = mpGeneratorParam->ParentNo) >= 0) {
            mWorldPos = t0->getWorldMatrix(parentNo).pos();
        } else {
            mWorldPos = mpOwner->getPos();
        }
    }
    mScreenPos = MtFloat2(mpOwner->getScreenPos().x + mpGeneratorParam->Ofs.x, mpOwner->getScreenPos().y + mpGeneratorParam->Ofs.y);
}

bool cParticle2DGenerator::move() {
    updateDataIndex();
    u32 setNum = updateGenerator();
    if (setNum != 0) {
        cParticle2D* pParticle;
        u32 setCtr;
        for (setCtr = 0; setCtr < setNum; ++setCtr) {
            pParticle = openParticle(mEachFrameMode ? mSetFrameTotal : mSetParticleTotal);
            if (pParticle != nullptr) {
                initParticle(pParticle);
                ++mSetParticleTotal;
            }
        }
        ++mSetFrameTotal;
    }
    mParticleMoveNum = 0;
    if (mpMoveTopParticle != nullptr) {
        switch (getParticleType()) {
        case rEffect2D::PARTICLE_TYPE_SPRITE:
            moveParticleSpriteLoop();
            break;
        case rEffect2D::PARTICLE_TYPE_POLYLINE:
            moveParticlePolylineLoop();
            break;
        case rEffect2D::PARTICLE_TYPE_TEXLINE:
            moveParticleTexlineLoop();
            break;
        case rEffect2D::PARTICLE_TYPE_LINE:
            moveParticleLineLoop();
            break;
        case rEffect2D::PARTICLE_TYPE_MODEL:
            moveParticleModelLoop();
            break;
        }
    }
    updateLevelCorrection();
    if ((mStatus & GEN_STATUS_FINISH) != 0 && mParticleMoveNum == 0) {
        mStatus &= ~GEN_STATUS_ACTIVE;
        return false;
    }
    return true;
}

u32 cParticle2DGenerator::updateGenerator() {
    extern u32 calcKeyframeU32(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect15calcKeyframeU32EPNS_14KEYFRAME_INDEXEjj");
    u32 setNum = 0;
    switch (mRno) {
    case GEN_RNO_INIT:
        mTimer = 0;
        mSetParticleTotal = mSetFrameTotal = 0;
        mSetTimer = mWaitFrame;
        mRno = GEN_RNO_WAIT;
    case GEN_RNO_WAIT:
        if (mSetTimer != 0) {
            --mSetTimer;
            return setNum;
        }
        if (mGeneratorType == rEffect2D::GENERATOR_TYPE_SINGLE) {
            mLoopCtr = 1;
        } else {
            mLoopCtr = mpGeneratorParam->LoopNum.calcRange(getRand());
        }
        mRno = GEN_RNO_READY;
    case GEN_RNO_READY:
        if (mGeneratorType == rEffect2D::GENERATOR_TYPE_SINGLE) {
            mSetTimer = 1;
        } else {
            if (mpGeneratorParam->SetFrameDist == 0.0f) {
                mSetTimer = mpGeneratorParam->SetFrame.calcRange(getRand());
            } else {
                s32 frame = static_cast<s32>(mpGeneratorParam->SetFrame.s + mSetFrameOfs);
                if (frame < mpGeneratorParam->SetFrame.s) {
                    mSetTimer = mpGeneratorParam->SetFrame.s;
                } else if (frame > mpGeneratorParam->SetFrame.s + mpGeneratorParam->SetFrame.r) {
                    mSetTimer = mpGeneratorParam->SetFrame.s + mpGeneratorParam->SetFrame.r;
                } else {
                    mSetTimer = frame;
                    mSetFrameOfs += mpGeneratorParam->SetFrameDist;
                }
            }
        }
        mRno = GEN_RNO_SET;
    case GEN_RNO_SET:
        if (mGeneratorType == rEffect2D::GENERATOR_TYPE_SINGLE) {
            setNum = 1;
        } else {
            if ((mStatus & GEN_STATUS_KEYFRAME_SET_NUM) != 0) {
                nEffect::KEYFRAME_INDEX* pIndex = mpGeneratorParam->getKeyframeSetNumParam();
                setNum = calcKeyframeU32(pIndex, getKeyframeTimer(pIndex), mSetNumKeyframeRandom);
            } else {
                setNum = mpGeneratorParam->SetNum.calcRange(getRand());
            }
        }
        --mSetTimer;
        if (mSetTimer == 0) {
            if (mGeneratorType == rEffect2D::GENERATOR_TYPE_SINGLE) {
                finish();
            } else {
                if (mpGeneratorParam->IntervalFrameDist == 0.0f) {
                    mSetTimer = mpGeneratorParam->IntervalFrame.calcRange(getRand());
                } else {
                    s32 frame = static_cast<s32>(mpGeneratorParam->IntervalFrame.s + mIntervalFrameOfs);
                    if (frame < mpGeneratorParam->IntervalFrame.s) {
                        mSetTimer = mpGeneratorParam->IntervalFrame.s;
                    } else if (frame > mpGeneratorParam->IntervalFrame.s + mpGeneratorParam->IntervalFrame.r) {
                        mSetTimer = mpGeneratorParam->IntervalFrame.s + mpGeneratorParam->IntervalFrame.r;
                    } else {
                        mSetTimer = frame;
                        mIntervalFrameOfs += mpGeneratorParam->IntervalFrameDist;
                    }
                }
                if (mSetTimer == 0) {
                    if (mLoopCtr == 0) {
                        mRno = GEN_RNO_READY;
                    } else {
                        --mLoopCtr;
                        if (mLoopCtr == 0) {
                            finish();
                        } else {
                            mRno = GEN_RNO_READY;
                        }
                    }
                } else {
                    mRno = GEN_RNO_INTERVAL;
                }
            }
        }
        break;
    case GEN_RNO_INTERVAL:
        --mSetTimer;
        if (mSetTimer == 0) {
            if (mLoopCtr == 0) {
                mRno = GEN_RNO_READY;
            } else {
                --mLoopCtr;
                if (mLoopCtr == 0) {
                    finish();
                } else {
                    mRno = GEN_RNO_READY;
                }
            }
        }
        break;
    case GEN_RNO_FINISH:
        break;
    default:
        return setNum;
    }
    ++mTimer;
    return setNum;
}

bool cParticle2DGenerator::initParticle(cParticle2D* pParticle) {
    cParticle2DGenerator::ParticleParam param;
    initParticlePos(pParticle, param);
    switch (getLifeType()) {
    case rEffect2D::LIFE_TYPE_FRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_FRAME_COLOR:
        initParticleLifeFrame(pParticle);
        break;
    case rEffect2D::LIFE_TYPE_KEYFRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_KEYFRAME_COLOR:
        initParticleLifeKeyframe(pParticle);
        break;
    case rEffect2D::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_HIDEFRAME_COLOR:
        initParticleLifeHideframe(pParticle);
        break;
    case rEffect2D::LIFE_TYPE_CURVEFRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_CURVEFRAME_COLOR:
        initParticleLifeCurveframe(pParticle);
        break;
    default:
        break;
    }
    switch (getMoveType()) {
    case rEffect2D::MOVE_TYPE_NONE:
        initParticleMoveNone(pParticle, param);
        break;
    case rEffect2D::MOVE_TYPE_ADD:
        initParticleMoveAdd(pParticle, param);
        break;
    case rEffect2D::MOVE_TYPE_MUL:
        initParticleMoveMul(pParticle, param);
        break;
    case rEffect2D::MOVE_TYPE_CUSTOM:
        initParticleMoveCustom(pParticle, param);
        break;
    }
    switch (getParticleType()) {
    case rEffect2D::PARTICLE_TYPE_SPRITE:
        initParticleSprite(pParticle);
        break;
    case rEffect2D::PARTICLE_TYPE_POLYLINE:
        initParticlePolyline(pParticle);
        break;
    case rEffect2D::PARTICLE_TYPE_TEXLINE:
        initParticleTexline(pParticle);
        break;
    case rEffect2D::PARTICLE_TYPE_LINE:
        initParticleLine(pParticle);
        break;
    case rEffect2D::PARTICLE_TYPE_MODEL:
        initParticleModel(pParticle);
        break;
    }
    return true;
}

void cParticle2DGenerator::moveParticleSpriteLoop() {
    cParticle2D* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        pParticle->update(0);
        if (moveParticleSprite(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
}

void cParticle2DGenerator::moveParticlePolylineLoop() {
    cParticle2D* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        pParticle->update(0);
        if (moveParticlePolyline(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
}

void cParticle2DGenerator::moveParticleTexlineLoop() {
    cParticle2D* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        pParticle->update(0);
        if (moveParticleTexline(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
}

void cParticle2DGenerator::moveParticleLineLoop() {
    cParticle2D* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch4();
        pParticle->update(0);
        if (moveParticleLine(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
}

void cParticle2DGenerator::moveParticleModelLoop() {
    cParticle2D* pParticle = mpMoveTopParticle;
    while (pParticle != nullptr) {
        pParticle->prefetch3();
        pParticle->update(0);
        if (moveParticleModel(pParticle)) {
            pParticle = pParticle->getNext();
        } else {
            pParticle = closeParticle(pParticle);
        }
        mParticleMoveNum++;
    }
}

void cParticle2DGenerator::updateLevelCorrection() {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    if (mpParticleParam == nullptr) {
        return;
    }
    rEffect2D::E2D_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = mpParticleParam->getLevelCorrectionParam();
    if (pLevelCorrectionParam == nullptr) {
        return;
    }
    if (pLevelCorrectionParam->KeyframeRangeParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLevelCorrectionParam->KeyframeRangeParamOffset);
        u32 frame = getKeyframeTimer(pIndex);
        if (frame != 0 && pIndex->RefType != 1) {
            --frame;
        }
        pLevelCorrectionParam->LevelMin = calcKeyframeF32(pIndex, frame, 0.0f);
        pLevelCorrectionParam->LevelMax = calcKeyframeF32(pIndex, frame, 1.0f);
        if (pLevelCorrectionParam->LevelMin < 0.0f) {
            pLevelCorrectionParam->LevelMin = 0.0f;
        } else if (pLevelCorrectionParam->LevelMin > 1.0f) {
            pLevelCorrectionParam->LevelMin = 1.0f;
        }
        if (pLevelCorrectionParam->LevelMax < pLevelCorrectionParam->LevelMin) {
            pLevelCorrectionParam->LevelMax = pLevelCorrectionParam->LevelMin;
        } else if (pLevelCorrectionParam->LevelMax > 1.0f) {
            pLevelCorrectionParam->LevelMax = 1.0f;
        }
    }
}

void cParticle2DGenerator::draw(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff) {
    if ((mStatus & GEN_STATUS_DRAW) == 0) {
        return;
    }
    if (mpMoveTopParticle == nullptr) {
        return;
    }
    if (mpParticleParam->LevelCorrectionParamOffset != 0 && (mPrimAttribute[DrawTargetNo] & (nPrim::Material::ATTR_LV_CORRECTION | nPrim::Material::ATTR_ALPHA_CORRECTION)) != 0) {
        rEffect2D::E2D_PARAM_LEVEL_CORRECTION* pLevelCorrectionParam = mpParticleParam->getLevelCorrectionParam();
        pPrim->setLvCorrection(pLevelCorrectionParam->LevelMin, pLevelCorrectionParam->LevelMax, pLevelCorrectionParam->Attenuation, pLevelCorrectionParam->Color);
    }
    switch (getParticleType()) {
    case rEffect2D::PARTICLE_TYPE_SPRITE:
        drawParticleSpriteLoop(pDraw, pPrim, Transparency, DrawTargetNo);
        break;
    case rEffect2D::PARTICLE_TYPE_POLYLINE:
        drawParticlePolylineLoop(pDraw, pPrim, Transparency, DrawTargetNo, pDrawBuff);
        break;
    case rEffect2D::PARTICLE_TYPE_TEXLINE:
        drawParticleTexlineLoop(pDraw, pPrim, Transparency, DrawTargetNo, pDrawBuff);
        break;
    case rEffect2D::PARTICLE_TYPE_LINE:
        drawParticleLineLoop(pDraw, pPrim, Transparency, DrawTargetNo, pDrawBuff);
        break;
    case rEffect2D::PARTICLE_TYPE_MODEL:
        drawParticleModelLoop(pDraw, pPrim, Transparency, DrawTargetNo);
        break;
    }
}

__attribute__((weak)) void cParticle2DGenerator::drawParticleSpriteLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo) {
    DDON_STUB("cParticle2DGenerator::drawParticleSpriteLoop")
    /* stub */
}

__attribute__((weak)) void cParticle2DGenerator::drawParticlePolylineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff) {
    DDON_STUB("cParticle2DGenerator::drawParticlePolylineLoop")
    /* stub */
}

__attribute__((weak)) void cParticle2DGenerator::drawParticleTexlineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff) {
    DDON_STUB("cParticle2DGenerator::drawParticleTexlineLoop")
    /* stub */
}

__attribute__((weak)) void cParticle2DGenerator::drawParticleLineLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo, u8* pDrawBuff) {
    DDON_STUB("cParticle2DGenerator::drawParticleLineLoop")
    /* stub */
}

__attribute__((weak)) void cParticle2DGenerator::drawParticleModelLoop(cDraw* pDraw, cPrim* pPrim, s32 Transparency, u32 DrawTargetNo) {
    DDON_STUB("cParticle2DGenerator::drawParticleModelLoop")
    /* stub */
}

void cParticle2DGenerator::closeParticleAll() {
    cParticle2D* pParticle = mpMoveTopParticle;
    if (pParticle != nullptr) {
        cParticle2D* v0_0 = pParticle;
        cParticle2D* v1_0;
        cParticle2D* v2_0;
        for (;;) {
            unsigned char t0 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v0_0) + 22);
            v0_0->mEnableFlag = 0;
            cParticle2D* t1 = v0_0->mpPrev;
            cParticle2D* t2 = v0_0->mpNext;
            if (t1 != nullptr) {
                t1->mpNext = t2;
                cParticle2D* t3 = v0_0->mpNext;
                if (t3 != nullptr) {
                    t3->mpPrev = t1;
                    v1_0 = t3;
                } else {
                    mpMoveBotParticle = t1;
                    v1_0 = nullptr;
                }
            } else {
                mpMoveTopParticle = t2;
                if (mpMoveTopParticle != nullptr) {
                    t2->mpPrev = nullptr;
                    v1_0 = t2;
                } else {
                    mpMoveBotParticle = nullptr;
                    v1_0 = nullptr;
                }
            }
            cParticle2D* t4 = mpStockTopParticle;
            if (t4 != nullptr) {
                cParticle2D* t5 = mpStockBotParticle;
                v0_0->mpPrev = t5;
                t5->mpNext = v0_0;
                mpStockBotParticle = v0_0;
                cParticle2D* t6 = v0_0->mpNext;
                v2_0 = t6;
            } else {
                v0_0->mpPrev = nullptr;
                mpStockBotParticle = v0_0;
                mpStockTopParticle = v0_0;
                v2_0 = v1_0;
            }
            v0_0->mpNext = nullptr;
            if (v2_0 != nullptr) {
                v0_0 = v2_0;
            } else {
                break;
            }
        }
    }
}

void cParticle2DGenerator::initParticlePos(cParticle2D* pParticle, cParticle2DGenerator::ParticleParam& Param) {
    MtVector3 ofs = MtVector3::Zero;
    if (mpGeneratorParam->RangeType != rEffect2D::RANGE_TYPE_NONE) {
        f32 rangeDivideRate;
        if (mpGeneratorParam->RangeDivideNum != 0) {
            u32 divNum = mpGeneratorParam->RangeDivideNum;
            if (mpGeneratorParam->RangeType == rEffect2D::RANGE_TYPE_X_RECT || mpGeneratorParam->RangeType == rEffect2D::RANGE_TYPE_Y_RECT) {
                divNum++;
            }
            rangeDivideRate = static_cast<f32>(pParticle->mSetNo % divNum) / static_cast<f32>(mpGeneratorParam->RangeDivideNum);
        } else {
            rangeDivideRate = getRandF();
        }
        if (mStatus & GEN_STATUS_KEYFRAME_RANGE) {
            nEffect::KEYFRAME_INDEX* pIndex = mpGeneratorParam->getKeyframeRangeParam();
            MtFloat2 vec;
            switch (mpGeneratorParam->RangeType) {
            case rEffect2D::RANGE_TYPE_X_RECT:
                vec = ::nEffect::calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), MtFloat2(0.0f, 0.0f));
                ofs.x = vec.x * (rangeDivideRate * 2.0f - 1.0f);
                ofs.y = vec.y * (getRandF() * 2.0f - 1.0f);
                break;
            case rEffect2D::RANGE_TYPE_Y_RECT:
                vec = ::nEffect::calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), MtFloat2(0.0f, 0.0f));
                ofs.x = vec.x * (getRandF() * 2.0f - 1.0f);
                ofs.y = vec.y * (rangeDivideRate * 2.0f - 1.0f);
                break;
            case rEffect2D::RANGE_TYPE_CIRCLE: {
                f32 degree = rangeDivideRate * 6.2831855f;
                f32 rate = 1.0f - MtMath::sinT(getRandF() * 3.1415927f * 0.5f);
                vec = ::nEffect::calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), MtFloat2(rate, rate));
                ofs.x = vec.x * MtMath::cosT(degree);
                ofs.y = vec.y * MtMath::sinT(degree);
                break;
            }
            }
        } else {
            switch (mpGeneratorParam->RangeType) {
            case rEffect2D::RANGE_TYPE_X_RECT:
                ofs.x = mpGeneratorParam->Range[0].s * (rangeDivideRate * 2.0f - 1.0f);
                ofs.y = mpGeneratorParam->Range[1].s * (getRandF() * 2.0f - 1.0f);
                break;
            case rEffect2D::RANGE_TYPE_Y_RECT:
                ofs.x = mpGeneratorParam->Range[0].s * (getRandF() * 2.0f - 1.0f);
                ofs.y = mpGeneratorParam->Range[1].s * (rangeDivideRate * 2.0f - 1.0f);
                break;
            case rEffect2D::RANGE_TYPE_CIRCLE: {
                f32 degree = rangeDivideRate * 6.2831855f;
                f32 rate = 1.0f - MtMath::sinT(getRandF() * 3.1415927f * 0.5f);
                ofs.x = mpGeneratorParam->Range[0].calcRange(rate) * MtMath::cosT(degree);
                ofs.y = mpGeneratorParam->Range[1].calcRange(rate) * MtMath::sinT(degree);
                break;
            }
            }
        }
        ofs = ofs.transformNormal(mLmat);
    }
    pParticle->mFlag = 0;
    if (mpGeneratorParam->RangeDirType != rEffect2D::RANGE_DIR_TYPE_NONE) {
        MtVector3 vec = ofs.normalize();
        switch (mpGeneratorParam->RangeDirType) {
        case rEffect2D::RANGE_DIR_TYPE_DIFFUSE:
            Param.mDir = MtFloat2(vec.x, vec.y);
            break;
        case rEffect2D::RANGE_DIR_TYPE_CONVERGE:
            Param.mDir = MtFloat2(-vec.x, -vec.y);
            break;
        }
        pParticle->mFlag |= cParticle2D::PTCL_FLAG_CALC_DIR;
    }
    pParticle->mPos[0] = pParticle->mPos[1] = MtFloat2(ofs.x + mScreenPos.x, ofs.y + mScreenPos.y);
    Param.mOfs = MtFloat2(ofs.x, ofs.y);
}

void cParticle2DGenerator::initParticleLifeFrame(cParticle2D* pParticle) {
    cParticle2DLifeFrame* pParticleLife = static_cast<cParticle2DLifeFrame*>(pParticle->calcOffset(mParticleLifeOffset));
    pParticleLife->mAppearFrame = mpLifeParam->AppearFrame.calcRange(getRand());
    nEffect::KEYFRAME_INDEX* pIndex = mpLifeParam->getKeyframeKeepFrameParam();
    if (pIndex != nullptr) {
        pParticleLife->mKeepFrame = ::nEffect::calcKeyframeU32(pIndex, getKeyframeTimer(pIndex, pParticle), getRand());
    } else {
        pParticleLife->mKeepFrame = mpLifeParam->KeepFrame.calcRange(getRand());
    }
    pParticleLife->mVanishFrame = mpLifeParam->VanishFrame.calcRange(getRand());
    pParticleLife->mKeepHoldTimer = mpLifeParam->KeepHoldFrame;
    pParticleLife->mKeepHoldFlag = mKeepHoldFlag;
    if (pParticleLife->mAppearFrame != 0) {
        pParticleLife->mLifeTimer = 0;
        pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_APPEAR;
        pParticleLife->mLifeRate = 1.0f / static_cast<f32>(pParticleLife->mAppearFrame + 1);
    } else {
        if (pParticleLife->mKeepFrame != 0) {
            pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
            pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
        } else {
            pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
            if (pParticleLife->mLifeTimer == 0) {
                pParticleLife->mLifeTimer = 1;
            }
        }
        pParticleLife->mLifeRate = 1.0f;
    }
    pParticle->setLifeRate(pParticleLife->mLifeRate);
}

void cParticle2DGenerator::initParticleLifeKeyframe(cParticle2D* pParticle) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    rEffect2D::E2D_LIFE_KEYFRAME* pLifeParam = reinterpret_cast<rEffect2D::E2D_LIFE_KEYFRAME*>(mpLifeParam);
    cParticle2DLifeKeyframe* pParticleLife = static_cast<cParticle2DLifeKeyframe*>(pParticle->calcOffset(mParticleLifeOffset));
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
    pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
    nEffect::KEYFRAME_INDEX* pIndex = pLifeParam->getKeyframeLifeRateParam();
    if (pIndex != nullptr) {
        pParticleLife->mLifeRateKeyframeRate = getRandF();
        pParticleLife->mLifeRate = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleLife->mLifeRateKeyframeRate);
        if (pParticleLife->mLifeRate < 0.0f) {
            pParticleLife->mLifeRate = 0.0f;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_LIFE_RATE);
        }
    } else {
        pParticleLife->mLifeRate = 0.0f;
    }
    pParticle->setLifeRate(pParticleLife->mLifeRate);
}

void cParticle2DGenerator::initParticleLifeHideframe(cParticle2D* pParticle) {
    extern u32 calcKeyframeU32(nEffect::KEYFRAME_INDEX*, u32, u32);
    rEffect2D::E2D_LIFE_HIDEFRAME* pLifeParam = reinterpret_cast<rEffect2D::E2D_LIFE_HIDEFRAME*>(mpLifeParam);
    cParticle2DLifeFrame* pParticleLife = static_cast<cParticle2DLifeFrame*>(pParticle->calcOffset(mParticleLifeOffset));
    pParticleLife->mAppearFrame = pLifeParam->AppearFrame.calcRange(getRand());
    nEffect::KEYFRAME_INDEX* pIndex = pLifeParam->getKeyframeKeepFrameParam();
    if (pIndex != nullptr) {
        pParticleLife->mKeepFrame = calcKeyframeU32(pIndex, getKeyframeTimer(pIndex, pParticle), getRand());
    } else {
        pParticleLife->mKeepFrame = pLifeParam->KeepFrame.calcRange(getRand());
    }
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    pParticleLife->mKeepHoldTimer = pLifeParam->KeepHoldFrame;
    pParticleLife->mKeepHoldFlag = mKeepHoldFlag;
    pParticleLife->mLifeTimer = pLifeParam->HideFrame.calcRange(getRand());
    if (pParticleLife->mLifeTimer == 0) {
        pParticleLife->mLifeTimer = 1;
    }
    pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_HIDE;
    pParticleLife->mLifeRate = 0.0f;
    pParticle->setLifeRate(pParticleLife->mLifeRate);
}

void cParticle2DGenerator::initParticleLifeCurveframe(cParticle2D* pParticle) {
    rEffect2D::E2D_LIFE_CURVEFRAME* pLifeParam = reinterpret_cast<rEffect2D::E2D_LIFE_CURVEFRAME*>(mpLifeParam);
    cParticle2DLifeCurveframe* pParticleLife = static_cast<cParticle2DLifeCurveframe*>(pParticle->calcOffset(mParticleLifeOffset));
    pParticleLife->mLifeRateCurve = pLifeParam->LifeRateCurve;
    pParticleLife->mCurveTimer = 0;
    pParticleLife->mCurveFrame = pLifeParam->LifeRateFrame.calcRange(getRand());
    pParticleLife->mVanishFrame = pLifeParam->VanishFrame.calcRange(getRand());
    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
    pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
    pParticleLife->mLifeRate = pParticleLife->mLifeRateCurve.getValue(0.0f);
    pParticle->setLifeRate(pParticleLife->mLifeRate);
}

void cParticle2DGenerator::initParticleMoveAdd(cParticle2D* pParticle, const cParticle2DGenerator::ParticleParam& Param) {
    cParticle2DMoveAdd* pParticleMove = static_cast<cParticle2DMoveAdd*>(pParticle->calcOffset(mParticleMoveOffset));
    rEffect2D::E2D_MOVE_ADD* pMoveAddParam = static_cast<rEffect2D::E2D_MOVE_ADD*>(mpMoveParam);
    nEffect::KEYFRAME_INDEX* pIndex = pMoveAddParam->getKeyframeRotParam();
    bool calcDirFlag = (pParticle->getFlag() & cParticle2D::PTCL_FLAG_CALC_DIR) != 0;
    f32 rot;
    if (pIndex != nullptr) {
        pParticleMove->mRotKeyframeRate = getRandF();
        rot = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mRotKeyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_ROT);
            calcDirFlag = false;
        }
    } else {
        rot = pMoveAddParam->Rot.calcRange(getRandF());
    }
    MtVector3 dirVec(MtMath::cosT(rot), MtMath::sinT(rot), 0.0f);
    if (calcDirFlag) {
        f32 blendRate = mpGeneratorParam->RangeDirBlendRate.calcRange(getRandF());
        dirVec = dirVec * (1.0f - blendRate) + MtVector3(Param.mDir, 0.0f) * blendRate;
    }
    pIndex = pMoveAddParam->getKeyframeSpeedParam();
    if (pIndex != nullptr) {
        pParticleMove->mSpeedKeyframeRate = getRandF();
        pParticleMove->mSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mSpeedKeyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_SPEED);
        }
    } else {
        pParticleMove->mSpeed = pMoveAddParam->Speed.calcRange(getRandF());
    }
    pParticleMove->mAcceleration = pMoveAddParam->Acceleration.calcRange(getRandF());
    pParticleMove->mGravity.x = pMoveAddParam->GravityX.calcRange(getRandF());
    pParticleMove->mGravity.y = pMoveAddParam->GravityY.calcRange(getRandF());
    pParticleMove->mSpeedVec = MtFloat2(dirVec * pParticleMove->mSpeed);
    pParticleMove->mAccelerationVec = MtFloat2(dirVec * pParticleMove->mAcceleration);
    pIndex = pMoveAddParam->getKeyframeFallSpeedParam();
    if (pIndex != nullptr) {
        pParticleMove->mGravitySpeedKeyframeRate = MtFloat2(getRandF(), getRandF());
        pParticleMove->mGravitySpeed = ::nEffect::calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mGravitySpeedKeyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_GRV_SPEED);
        }
    } else {
        pParticleMove->mGravitySpeed = MtFloat2(0.0f, 0.0f);
    }
    pParticleMove->setDir(MtFloat2(dirVec));
    pParticle->addFlag(cParticle2D::PTCL_FLAG_CALC_DIR);
}

void cParticle2DGenerator::initParticleMoveMul(cParticle2D* pParticle, const cParticle2DGenerator::ParticleParam& Param) {
    cParticle2DMoveMul* pParticleMove = static_cast<cParticle2DMoveMul*>(pParticle->calcOffset(mParticleMoveOffset));
    rEffect2D::E2D_MOVE_MUL* pMoveMulParam = static_cast<rEffect2D::E2D_MOVE_MUL*>(mpMoveParam);
    f32 rot = pMoveMulParam->Rot.calcRange(getRandF());
    MtVector3 dirVec(MtMath::cosT(rot), MtMath::sinT(rot), 0.0f);
    if ((pParticle->getFlag() & cParticle2D::PTCL_FLAG_CALC_DIR) != 0) {
        f32 blendRate = mpGeneratorParam->RangeDirBlendRate.calcRange(getRandF());
        dirVec = dirVec * (1.0f - blendRate) + MtVector3(Param.mDir, 0.0f) * blendRate;
    }
    pParticleMove->mSpeed = pMoveMulParam->Speed.calcRange(getRandF());
    pParticleMove->mSpeedCoef = pMoveMulParam->SpeedCoef.calcRange(getRandF());
    pParticleMove->mGravity.x = pMoveMulParam->GravityX.calcRange(getRandF());
    pParticleMove->mGravity.y = pMoveMulParam->GravityY.calcRange(getRandF());
    pParticleMove->mSpeedVec = MtFloat2(dirVec * pParticleMove->mSpeed);
    pParticleMove->mGravitySpeed = MtFloat2(0.0f, 0.0f);
    pParticleMove->setDir(MtFloat2(dirVec));
    pParticle->addFlag(cParticle2D::PTCL_FLAG_CALC_DIR);
}

void cParticle2DGenerator::initParticleSprite(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    extern MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX*, u32, const MtFloat2&) __asm__("_ZN7nEffect19calcKeyframeVector2EPNS_14KEYFRAME_INDEXEjRK8MtFloat2");
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    cSprite2D* pSprite = static_cast<cSprite2D*>(pParticle);
    rEffect2D::E2D_PARTICLE_SPRITE* pSpriteParam = static_cast<rEffect2D::E2D_PARTICLE_SPRITE*>(mpParticleParam);
    nEffect::KEYFRAME_INDEX* pIndex;
    initPrimMaterial(pSprite, initAnim(pSprite, pSpriteParam->AnimFlag));
    initIntensity(pSprite);
    pIndex = pSpriteParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getRandFix8();
        color = calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pSprite->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pSprite->setBaseColorKeyframeRate(keyframeRate);
    } else {
        color = calcBaseColor();
    }
    pSprite->setBaseColor(color);
    pSprite->initColor(calcLifeColor(color, pSprite->getLifeRate()));
    initBaseScale(pSprite);
    pIndex = pSpriteParam->getKeyframeScaleXYParam();
    if (pIndex != nullptr) {
        MtFloat2 rate(getRandF(), getRandF());
        MtFloat2 vec = calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), rate);
        if (vec.x < 0.0f) {
            vec.x = 0.0f;
        }
        if (vec.y < 0.0f) {
            vec.y = 0.0f;
        }
        pSprite->setBaseScaleXY(vec);
        if (pIndex->InitOnlyFlag == 0) {
            pSprite->setBaseScaleXYAdd(rate);
            pSprite->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_SCALE_XY);
        } else {
            MtFloat2 scaleAddXY(pSpriteParam->ScaleAddX.calcRange(getRandF()), pSpriteParam->ScaleAddY.calcRange(getRandF()));
            if (scaleAddXY != MtFloat2::Zero) {
                pSprite->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE_XY);
            }
            pSprite->setBaseScaleXYAdd(scaleAddXY);
        }
    } else {
        pSprite->setBaseScaleXY(MtFloat2(pSpriteParam->ScaleX.calcRange(getRandF()), pSpriteParam->ScaleY.calcRange(getRandF())));
        MtFloat2 scaleAddXY(pSpriteParam->ScaleAddX.calcRange(getRandF()), pSpriteParam->ScaleAddY.calcRange(getRandF()));
        if (scaleAddXY != MtFloat2::Zero) {
            pSprite->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE_XY);
        }
        pSprite->setBaseScaleXYAdd(scaleAddXY);
    }
    pSprite->initScaleXY();
    pIndex = pSpriteParam->getKeyframeAngleParam();
    if (pIndex != nullptr) {
        f32 rate = getRandF();
        pSprite->initAngle(calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), rate));
        if (pIndex->InitOnlyFlag == 0) {
            pSprite->initAngleAdd(rate);
            pSprite->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE);
        } else {
            f32 angleAdd = pSpriteParam->AngleAdd.calcRange(getRandF());
            if (angleAdd != 0.0f) {
                pSprite->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
                if (pSpriteParam->AngleAddRandomReverse != 0) {
                    if ((getRand() & 1) != 0) {
                        angleAdd = -angleAdd;
                    }
                }
            }
            pSprite->initAngleAdd(angleAdd);
        }
    } else {
        pSprite->initAngle(pSpriteParam->Angle.calcRange(getRandF()));
        f32 angleAdd = pSpriteParam->AngleAdd.calcRange(getRandF());
        if (angleAdd != 0.0f) {
            pSprite->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
            if (pSpriteParam->AngleAddRandomReverse != 0) {
                if ((getRand() & 1) != 0) {
                    angleAdd = -angleAdd;
                }
            }
        }
        pSprite->initAngleAdd(angleAdd);
    }
    if (mColorCorrectType != 0) {
        MtColor color = pSprite->getCurColor();
        u32 intensity = pSprite->getCurIntensity();
        mpOwner->correctColorIntensity(this, &color, 1, &intensity, pSprite->getCurPos());
        pSprite->initColor(color);
        pSprite->initIntIntensity(intensity);
    }
}

__attribute__((weak)) void cParticle2DGenerator::initParticlePolyline(cParticle2D* pParticle) {
    DDON_STUB("cParticle2DGenerator::initParticlePolyline")
    /* stub */
}

void cParticle2DGenerator::initParticleTexline(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    cTexline2D* pTexline = static_cast<cTexline2D*>(pParticle);
    rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(mpParticleParam);
    nEffect::KEYFRAME_INDEX* pIndex;
    pTexline->initTexline(pTexlineParam);
    initPrimMaterial(pTexline, initAnim(pTexline, pTexlineParam->AnimFlag));
    initIntensity(pTexline);
    pIndex = pTexlineParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getRandFix8();
        color = calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pTexline->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pTexline->setBaseHeadColorKeyframeRate(keyframeRate);
    } else {
        color = calcBaseColor();
    }
    pTexline->setBaseHeadColor(color);
    pTexline->initHeadColor(calcLifeColor(color, pTexline->getLifeRate()));
    if (pTexline->isColorPlace()) {
        pIndex = pTexlineParam->getKeyframePlaceColorParam();
        if (pIndex != nullptr) {
            u32 keyframeRate = getRandFix8();
            color = calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
            if (pIndex->InitOnlyFlag == 0) {
                pTexline->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_COLOR);
            }
            pTexline->setBasePlaceColorKeyframeRate(keyframeRate);
        } else {
            color = calcBasePlaceColor();
        }
        pTexline->setBasePlaceColor(color);
        pTexline->initPlaceColor(calcLifeColor(color, pTexline->getLifeRate()));
    } else {
        pTexline->setBasePlaceColor(color);
        pTexline->initPlaceColor(pTexline->getCurHeadColor());
    }
    initBaseScale(pTexline);
    initParticleLineOfs(pTexline, pTexlineParam->getParam());
    if (mColorCorrectType != 0) {
        MtColor lcolor[2];
        lcolor[0] = pTexline->getCurHeadColor();
        lcolor[1] = pTexline->getCurPlaceColor();
        u32 intensity = pTexline->getCurIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity, pTexline->getCurPos());
        pTexline->initHeadColor(lcolor[0]);
        pTexline->initPlaceColor(lcolor[1]);
        pTexline->initIntIntensity(intensity);
    }
}

void cParticle2DGenerator::initParticleLine(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    cLine2D* pLine = static_cast<cLine2D*>(pParticle);
    rEffect2D::E2D_PARTICLE_LINE* pLineParam = static_cast<rEffect2D::E2D_PARTICLE_LINE*>(mpParticleParam);
    nEffect::KEYFRAME_INDEX* pIndex;
    pLine->initLine(pLineParam);
    initPrimMaterial(pLine, 0);
    initIntensity(pLine);
    pIndex = pLineParam->getKeyframeColorParam();
    MtColor color;
    if (pIndex != nullptr) {
        u32 keyframeRate = getRandFix8();
        color = calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pLine->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_COLOR);
        }
        pLine->setBaseHeadColorKeyframeRate(keyframeRate);
    } else {
        color = calcBaseColor();
    }
    pLine->setBaseHeadColor(color);
    pLine->initHeadColor(calcLifeColor(color, pLine->getLifeRate()));
    if (pLine->isColorPlace()) {
        pIndex = pLineParam->getKeyframePlaceColorParam();
        if (pIndex != nullptr) {
            u32 keyframeRate = getRandFix8();
            color = calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
            if (pIndex->InitOnlyFlag == 0) {
                pLine->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_COLOR);
            }
            pLine->setBasePlaceColorKeyframeRate(keyframeRate);
        } else {
            color = calcBasePlaceColor();
        }
        pLine->setBasePlaceColor(color);
        pLine->initPlaceColor(calcLifeColor(color, pLine->getLifeRate()));
    } else {
        pLine->setBasePlaceColor(color);
        pLine->initPlaceColor(pLine->getCurHeadColor());
    }
    initBaseScale(pLine);
    initParticleLineOfs(pLine, pLineParam->getParam());
    if (mColorCorrectType != 0) {
        MtColor lcolor[2];
        lcolor[0] = pLine->getCurHeadColor();
        lcolor[1] = pLine->getCurPlaceColor();
        u32 intensity = pLine->getCurIntensity();
        mpOwner->correctColorIntensity(this, lcolor, 2, &intensity, pLine->getCurPos());
        pLine->initHeadColor(lcolor[0]);
        pLine->initPlaceColor(lcolor[1]);
        pLine->initIntIntensity(intensity);
    }
}

__attribute__((weak)) void cParticle2DGenerator::initParticleModel(cParticle2D* pParticle) {
    DDON_STUB("cParticle2DGenerator::initParticleModel")
    /* stub */
}

u32 cParticle2DGenerator::initAnim(cAnimParticle2D* pAnimParticle, u32 AnimFlag) {
    rEffect2D::E2D_PARTICLE_PAT_COMMON* pParticlePatCommon = static_cast<rEffect2D::E2D_PARTICLE_PAT_COMMON*>(mpParticleParam);
    nEffect::KEYFRAME_INDEX* pIndex = pParticlePatCommon->getKeyframePatNoParam();
    u32 animFlag = AnimFlag;
    if ((animFlag & rEffectAnim::ANIM_FLAG_REVERSE_RAND) != 0) {
        animFlag |= (getRand() & 1) != 0 ? rEffectAnim::ANIM_FLAG_REVERSE : 0;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP_RAND) != 0) {
        animFlag |= (getRand() & 1) != 0 ? rEffectAnim::ANIM_FLAG_VFLIP : 0;
    }
    if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP_RAND) != 0) {
        animFlag |= (getRand() & 16) != 0 ? rEffectAnim::ANIM_FLAG_HFLIP : 0;
    }
    f32 patNo;
    f32 patSpeed;
    if (pIndex != nullptr) {
        pAnimParticle->initPatNoKeyframeRate(getRandF());
        if (pParticlePatCommon->KeyframePatSpeedParamFlag != 0) {
            patNo = static_cast<f32>(pParticlePatCommon->getPatNo(getRand()));
            patSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pAnimParticle), pAnimParticle->getPatNoKeyframeRate());
            if (patSpeed < 0.0f) {
                patSpeed = 0.0f;
            }
        } else {
            patNo = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pAnimParticle), pAnimParticle->getPatNoKeyframeRate());
            if (patNo < 0.0f) {
                patNo = 0.0f;
            } else if (patNo > pParticlePatCommon->PatNoMax) {
                patNo = pParticlePatCommon->PatNoMax;
            }
            patSpeed = pParticlePatCommon->PatSpeed;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pAnimParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_PAT_NO);
            animFlag |= rEffectAnim::ANIM_FLAG_KEYFRAME | rEffectAnim::ANIM_FLAG_MOVE;
        }
    } else {
        patNo = static_cast<f32>(pParticlePatCommon->getPatNo(getRand()));
        patSpeed = pParticlePatCommon->PatSpeed;
    }
    pAnimParticle->getAnim()->init(mpResourceInfo->getAnim(), pParticlePatCommon->getSeqNo(getRand()), patNo, animFlag, patSpeed);
    pAnimParticle->initPatNoRate(patNo);
    return animFlag;
}

void cParticle2DGenerator::initIntensity(cParticle2D* pParticle) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeIntensityParam();
    f32 intensity;
    if (pIndex != nullptr) {
        f32 keyframeRate = getRandF();
        intensity = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (intensity < 0.0f) {
            intensity = 0.0f;
        } else if (intensity > 127.0f) {
            intensity = 127.0f;
        }
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_INTENSITY);
        }
        pParticle->initIntensityKeyframeRate(keyframeRate);
    } else {
        intensity = mpParticleParam->Intensity.calcRange(getRandF());
    }
    pParticle->initIntensity(static_cast<u32>(intensity * 256.0f));
}

MtColor cParticle2DGenerator::calcBaseColor() {
    if ((mColorFlag & 0xf) != 0) {
        if ((mColorFlag & 0x10) != 0) {
            return MtColor::lerp(mColor[0], mColor[1], MtVector4(getRandF(), getRandF(), getRandF(), getRandF()));
        }
        return MtColor::lerp(mColor[0], mColor[1], getRandF());
    }
    if ((mColorFlag & 0x20) != 0) {
        if ((getRand() & 1) == 0) {
            return mColor[1];
        }
    }
    return mColor[0];
}

void cParticle2DGenerator::initBaseScale(cParticle2D* pParticle) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeScaleParam();
    if (pIndex != nullptr) {
        f32 keyframeRate = getRandF();
        f32 scale = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        pParticle->setBaseScale(scale);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->setBaseScaleAdd(keyframeRate);
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_SCALE);
        } else {
            f32 scaleAdd = mpParticleParam->ScaleAdd.calcRange(getRandF());
            if (scaleAdd != 0.0f) {
                pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE);
            }
            pParticle->setBaseScaleAdd(scaleAdd);
        }
    } else {
        pParticle->setBaseScale(mpParticleParam->Scale.calcRange(getRandF()));
        f32 scaleAdd = mpParticleParam->ScaleAdd.calcRange(getRandF());
        if (scaleAdd != 0.0f) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE);
        }
        pParticle->setBaseScaleAdd(scaleAdd);
    }
}

MtColor cParticle2DGenerator::calcBasePlaceColor() {
    if ((mColorFlag & 0xf) != 0) {
        if ((mColorFlag & 0x10) != 0) {
            return MtColor::lerp(mPlaceColor[0], mPlaceColor[1], MtVector4(getRandF(), getRandF(), getRandF(), getRandF()));
        }
        return MtColor::lerp(mPlaceColor[0], mPlaceColor[1], getRandF());
    }
    if ((mColorFlag & 0x20) != 0) {
        if ((getRand() & 1) == 0) {
            return mPlaceColor[1];
        }
    }
    return mPlaceColor[0];
}

void cParticle2DGenerator::initParticleLineOfs(cParticle2D* pParticle, void* pParam) {
    switch (pParticle->getLineType()) {
    case rEffect2D::LINE_TYPE_FOLLOW:
        initParticleLineFollowOfs(pParticle);
        break;
    case rEffect2D::LINE_TYPE_FIX:
        initParticleLineFixOfs(pParticle, static_cast<rEffect2D::E2D_PARAM_LINE_FIX*>(pParam));
        break;
    case rEffect2D::LINE_TYPE_LENGTH:
        initParticleLineLengthOfs(pParticle, static_cast<rEffect2D::E2D_PARAM_LINE_LENGTH*>(pParam));
        break;
    default:
        initParticleLineFollowOfs(pParticle);
        break;
    }
}

void cParticle2DGenerator::initParticleModelTexScroll(cModel2D* pModel) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    rEffect2D::E2D_PARAM_TEX_SCROLL* pTexScrollParam = static_cast<rEffect2D::E2D_PARTICLE_MODEL*>(mpParticleParam)->getTexScrollParam();
    if (pTexScrollParam != nullptr) {
        pModel->mTexScrollWorkOffset = mParticlePosOffset;
    } else {
        pModel->mTexScrollWorkOffset = 0;
        return;
    }
    cTextureScroll* pTexScroll = static_cast<cTextureScroll*>(pModel->calcOffset(mParticlePosOffset));
    pTexScroll->mOffset[0] = pTexScroll->mOffset[1] = MtFloat2::Zero;
    pTexScroll->mSpeedU = pTexScroll->mSpeedV = 0.0f;
    pTexScroll->mSpeedCoef = 1.0f;
    if (pTexScrollParam->KeyframeTexScrollUParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pTexScrollParam->KeyframeTexScrollUParamOffset);
        f32 keyframeRate = getRandF();
        f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pTexScroll->mSpeedU = keyframeRate;
            pModel->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_TEX_SCRL_U);
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getRandF());
            } else {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = param;
            }
        } else {
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getRandF());
                pTexScroll->mSpeedU = param;
            } else {
                pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = param;
                pTexScroll->mSpeedU = pTexScrollParam->TexScrollSpeedU.calcRange(getRandF());
            }
            if (pTexScroll->mSpeedU != 0.0f) {
                pModel->enableStatus(cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_U);
            }
        }
    } else {
        pTexScroll->mOffset[0].x = pTexScroll->mOffset[1].x = pTexScrollParam->TexScrollOffsetU.calcRange(getRandF());
        pTexScroll->mSpeedU = pTexScrollParam->TexScrollSpeedU.calcRange(getRandF());
        if (pTexScroll->mSpeedU != 0.0f) {
            pModel->enableStatus(cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_U);
        }
    }
    if (pTexScrollParam->KeyframeTexScrollVParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pTexScrollParam->KeyframeTexScrollVParamOffset);
        f32 keyframeRate = getRandF();
        f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pTexScroll->mSpeedV = keyframeRate;
            pModel->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_TEX_SCRL_V);
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getRandF());
            } else {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = param;
            }
        } else {
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getRandF());
                pTexScroll->mSpeedV = param;
            } else {
                pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = param;
                pTexScroll->mSpeedV = pTexScrollParam->TexScrollSpeedV.calcRange(getRandF());
            }
            if (pTexScroll->mSpeedV != 0.0f) {
                pModel->enableStatus(cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_V);
            }
        }
    } else {
        pTexScroll->mOffset[0].y = pTexScroll->mOffset[1].y = pTexScrollParam->TexScrollOffsetV.calcRange(getRandF());
        pTexScroll->mSpeedV = pTexScrollParam->TexScrollSpeedV.calcRange(getRandF());
        if (pTexScroll->mSpeedV != 0.0f) {
            pModel->enableStatus(cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_V);
        }
    }
    pTexScroll->mSpeedCoef = pTexScrollParam->TexScrollSpeedCoef;
}

void cParticle2DGenerator::initParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam) {
    extern MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX*, u32, const MtFloat2&) __asm__("_ZN7nEffect19calcKeyframeVector2EPNS_14KEYFRAME_INDEXEjRK8MtFloat2");
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    u32 ofsNum = pParticle->getLineOfsNum();
    cEffectLineFix2D* pLineFix = static_cast<cEffectLineFix2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    if (pLineFixParam->KeyframeScaleXYParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineFixParam->KeyframeScaleXYParamOffset);
        MtFloat2 keyframeRate(getRandF(), getRandF());
        MtFloat2 vec = calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (vec.x < 0.0f) {
            vec.x = 0.0f;
        }
        if (vec.y < 0.0f) {
            vec.y = 0.0f;
        }
        pLineFix->mBaseScaleXY = vec;
        if (pIndex->InitOnlyFlag == 0) {
            pLineFix->mBaseScaleXYAdd = keyframeRate;
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_SCALE_XY);
        } else {
            pLineFix->mBaseScaleXYAdd = MtFloat2(pLineFixParam->ScaleAddX.calcRange(getRandF()), pLineFixParam->ScaleAddY.calcRange(getRandF()));
            if (pLineFix->mBaseScaleXYAdd != MtFloat2::Zero) {
                pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE_XY);
            }
        }
    } else {
        pLineFix->mBaseScaleXY = MtFloat2(pLineFixParam->ScaleX.calcRange(getRandF()), pLineFixParam->ScaleY.calcRange(getRandF()));
        pLineFix->mBaseScaleXYAdd = MtFloat2(pLineFixParam->ScaleAddX.calcRange(getRandF()), pLineFixParam->ScaleAddY.calcRange(getRandF()));
        if (pLineFix->mBaseScaleXYAdd != MtFloat2::Zero) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_SCALE_XY);
        }
    }
    if (pLineFixParam->KeyframeAngleParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineFixParam->KeyframeAngleParamOffset);
        f32 keyframeRate = getRandF();
        pLineFix->mBaseAngle = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE);
            pLineFix->mBaseAngleAdd = keyframeRate;
        } else {
            pLineFix->mBaseAngleAdd = pLineFixParam->AngleAdd.calcRange(getRandF());
            if (pLineFix->mBaseAngleAdd != 0.0f) {
                pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
                if (pLineFixParam->AngleAddRandomReverse != 0) {
                    if ((getRand() & 1) != 0) {
                        pLineFix->mBaseAngleAdd = -pLineFix->mBaseAngleAdd;
                    }
                }
            }
        }
    } else {
        pLineFix->mBaseAngle = pLineFixParam->Angle.calcRange(getRandF());
        pLineFix->mBaseAngleAdd = pLineFixParam->AngleAdd.calcRange(getRandF());
        if (pLineFix->mBaseAngleAdd != 0.0f) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
            if (pLineFixParam->AngleAddRandomReverse != 0) {
                if ((getRand() & 1) != 0) {
                    pLineFix->mBaseAngleAdd = -pLineFix->mBaseAngleAdd;
                }
            }
        }
    }
    calcParticleLineFixOfs(pParticle, pLineFixParam, true);
}

void cParticle2DGenerator::initParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam) {
    u32 ofsNum = pParticle->getLineOfsNum();
    cEffectLineLength2D* pLineLength = static_cast<cEffectLineLength2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    if (pLineLengthParam->KeyframeLengthParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineLengthParam->KeyframeLengthParamOffset);
        f32 keyframeRate = getRandF();
        pLineLength->mBaseLength = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_LENGTH);
            pLineLength->mBaseLengthAdd = keyframeRate;
        } else {
            pLineLength->mBaseLengthAdd = pLineLengthParam->LengthAdd.calcRange(getRandF());
            if (pLineLength->mBaseLengthAdd != 0.0f) {
                pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_LENGTH);
            }
        }
    } else {
        pLineLength->mBaseLength = pLineLengthParam->Length.calcRange(getRandF());
        pLineLength->mBaseLengthAdd = pLineLengthParam->LengthAdd.calcRange(getRandF());
        if (pLineLength->mBaseLengthAdd != 0.0f) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_LENGTH);
        }
    }
    if (pLineLengthParam->KeyframeAngleParamOffset != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineLengthParam->KeyframeAngleParamOffset);
        f32 keyframeRate = getRandF();
        pLineLength->mBaseAngle = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), keyframeRate);
        if (pIndex->InitOnlyFlag == 0) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE);
            pLineLength->mBaseAngleAdd = keyframeRate;
        } else {
            pLineLength->mBaseAngleAdd = pLineLengthParam->AngleAdd.calcRange(getRandF());
            if (pLineLength->mBaseAngleAdd != 0.0f) {
                pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
                if (pLineLengthParam->AngleAddRandomReverse != 0) {
                    if ((getRand() & 1) != 0) {
                        pLineLength->mBaseAngleAdd = -pLineLength->mBaseAngleAdd;
                    }
                }
            }
        }
    } else {
        pLineLength->mBaseAngle = pLineLengthParam->Angle.calcRange(getRandF());
        pLineLength->mBaseAngleAdd = pLineLengthParam->AngleAdd.calcRange(getRandF());
        if (pLineLength->mBaseAngleAdd != 0.0f) {
            pParticle->enableStatus(cParticle2D::PTCL_STATUS_CALC_ANGLE);
            if (pLineLengthParam->AngleAddRandomReverse != 0) {
                if ((getRand() & 1) != 0) {
                    pLineLength->mBaseAngleAdd = -pLineLength->mBaseAngleAdd;
                }
            }
        }
    }
    calcParticleLineLengthOfs(pParticle, pLineLengthParam, true);
}

void cParticle2DGenerator::calcParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam, bool UpdateOldFlag) {
    u32 ofsNum = pParticle->getLineOfsNum();
    cParticle2DMoveCommon* pParticleMove = static_cast<cParticle2DMoveCommon*>(pParticle->calcOffset(mParticleMoveOffset));
    cEffectLineFix2D* pLineFix = static_cast<cEffectLineFix2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    MtFloat2* pOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtFloat2* pLineOfs = pLineFixParam->getLineOfs();
    MtMatrix wmat = calcParticleMatrix(pLineFix->mBaseAngle, pParticleMove->getDir(), pParticle->getFlag());
    f32 scaleX = pParticle->getBaseScale() * pLineFix->mBaseScaleXY.x;
    f32 scaleY = pParticle->getBaseScale() * pLineFix->mBaseScaleXY.y;
    if (UpdateOldFlag) {
        for (u32 ctr = 0; ctr < ofsNum; ++ctr) {
            MtVector3 ofs = MtVector3(pLineOfs[ctr].x * scaleX, pLineOfs[ctr].y * scaleY, 0.0f).transformNormal(wmat);
            pOfsArray[ctr] = pOfsArray[ofsNum + ctr] = MtFloat2(ofs.x, ofs.y);
        }
    } else {
        if (pParticle->getCurDataIndex() != 0) {
            pOfsArray += ofsNum;
        }
        for (u32 ctr = 0; ctr < ofsNum; ++ctr) {
            MtVector3 ofs = MtVector3(pLineOfs[ctr].x * scaleX, pLineOfs[ctr].y * scaleY, 0.0f).transformNormal(wmat);
            pOfsArray[ctr] = MtFloat2(ofs.x, ofs.y);
        }
    }
}

void cParticle2DGenerator::calcParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam, bool UpdateOldFlag) {
    u32 ofsNum = pParticle->getLineOfsNum();
    cParticle2DMoveCommon* pParticleMove = static_cast<cParticle2DMoveCommon*>(pParticle->calcOffset(mParticleMoveOffset));
    cEffectLineLength2D* pLineLength = static_cast<cEffectLineLength2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    MtFloat2* pOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtMatrix wmat = calcParticleMatrix(pLineLength->mBaseAngle, pParticleMove->getDir(), pParticle->getFlag());
    f32 length = (pLineLength->mBaseLength * pParticle->getBaseScale()) / static_cast<f32>(ofsNum - 1);
    if (UpdateOldFlag) {
        for (u32 ctr = 0; ctr < ofsNum; ctr++) {
            MtVector3 ofs = (MtVector3::AxisX * (length * ctr)).transformNormal(wmat);
            pOfsArray[ctr] = pOfsArray[ofsNum + ctr] = MtFloat2(ofs.x, ofs.y);
        }
    } else {
        if (pParticle->getCurDataIndex() != 0) {
            pOfsArray += ofsNum;
        }
        for (u32 ctr = 0; ctr < ofsNum; ctr++) {
            MtVector3 ofs = (MtVector3::AxisX * (length * ctr)).transformNormal(wmat);
            pOfsArray[ctr] = MtFloat2(ofs.x, ofs.y);
        }
    }
}

MtMatrix cParticle2DGenerator::calcParticleMatrix(f32 Angle, const MtFloat2& Dir, u32 ParticleFlag) {
    MtMatrix wmat = MtMatrix::Identity;
    wmat.setRotateZ(Angle);
    if (ParticleFlag & cParticle2D::PTCL_FLAG_CALC_DIR) {
        MtVector3 dir(Dir.x, Dir.y, 0.0f);
        MtQuaternion quat;
        MtMatrix subMat;
        quat.setRotationArc(MtVector3::AxisX, dir);
        subMat.setRotateQuaternion(quat);
        wmat *= subMat;
    }
    wmat.m[3] = MtVector4::Zero;
    return wmat;
}

bool cParticle2DGenerator::moveParticleSprite(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    extern MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX*, u32, const MtFloat2&) __asm__("_ZN7nEffect19calcKeyframeVector2EPNS_14KEYFRAME_INDEXEjRK8MtFloat2");
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    cSprite2D* pSprite = static_cast<cSprite2D*>(pParticle);
    if (!moveParticleCommon(pParticle)) {
        return false;
    }
    if (!moveAnim(pSprite)) {
        return false;
    }
    moveIntensity(pParticle);
    if ((pSprite->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + mpParticleParam->KeyframeColorParamOffset);
        pSprite->setBaseColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pSprite->getBaseColorKeyframeRate()));
    }
    if ((pSprite->getFlag() & cParticle2D::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pSprite->setCurColor(calcLifeColor(pSprite->getBaseColor(), pSprite->getLifeRate()));
    } else {
        pSprite->updateColor();
    }
    if (!moveBaseScale(pParticle)) {
        return false;
    }
    if ((pSprite->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_SCALE_XY) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffect2D::E2D_PARTICLE_SPRITE*>(mpParticleParam)->getKeyframeScaleXYParam();
        pSprite->updateKeyframeBaseScaleXY(calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), pSprite->getBaseScaleXYAdd()));
    } else if ((pSprite->getStatus() & cParticle2D::PTCL_STATUS_CALC_SCALE_XY) != 0) {
        if (!pSprite->updateBaseScaleXY()) {
            return false;
        }
    }
    pSprite->updateScaleXY();
    if ((pSprite->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffect2D::E2D_PARTICLE_SPRITE*>(mpParticleParam)->getKeyframeAngleParam();
        pSprite->setCurAngle(calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pSprite->getAngleAdd()));
    } else if ((pSprite->getStatus() & cParticle2D::PTCL_STATUS_CALC_ANGLE) != 0) {
        pSprite->updateAngle(static_cast<rEffect2D::E2D_PARTICLE_SPRITE*>(mpParticleParam)->AngleAddCoef);
    }
    if (mColorCorrectType != 0) {
        mpOwner->correctColorIntensity(this, pSprite->getCurColorPtr(), 1, pSprite->getCurIntIntensityPtr(), pSprite->getCurPos());
    }
    return true;
}

bool cParticle2DGenerator::moveParticlePolyline(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    cPolyline2D* pPolyline = static_cast<cPolyline2D*>(pParticle);
    if (!moveParticleCommon(pParticle)) {
        return false;
    }
    if (!moveAnim(pPolyline)) {
        return false;
    }
    moveIntensity(pParticle);
    if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + mpParticleParam->KeyframeColorParamOffset);
        pPolyline->setBaseHeadColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getBaseHeadColorKeyframeRate()));
    }
    if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + static_cast<rEffect2D::E2D_PARTICLE_POLYLINE*>(mpParticleParam)->KeyframePlaceColorParamOffset);
        pPolyline->setBasePlaceColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getBasePlaceColorKeyframeRate()));
    }
    if ((pPolyline->getFlag() & cParticle2D::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pPolyline->setCurHeadColor(calcLifeColor(pPolyline->getBaseHeadColor(), pPolyline->getLifeRate()));
        if (pPolyline->isColorPlace()) {
            pPolyline->setCurPlaceColor(calcLifeColor(pPolyline->getBasePlaceColor(), pPolyline->getLifeRate()));
        } else {
            pPolyline->setCurPlaceColor(pPolyline->getCurHeadColor());
        }
    } else {
        pPolyline->updateHeadColor();
        pPolyline->updatePlaceColor();
    }
    if (!moveBaseScale(pParticle)) {
        return false;
    }
    f32 scale = pPolyline->getBaseScale();
    f32 size = pPolyline->getBaseHeadSize();
    if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_HEAD_SIZE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffect2D::E2D_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframeHeadSizeParam();
        size = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getBaseHeadSizeAdd());
        if (size < 0.0f) {
            size = 0.0f;
        }
        pPolyline->setBaseHeadSize(size);
    } else if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_CALC_HEAD_SIZE) != 0) {
        size += pPolyline->getBaseHeadSizeAdd();
        if (size <= 0.0f) {
            return false;
        }
        pPolyline->setBaseHeadSize(size);
    }
    pPolyline->setCurHeadSize(size * scale);
    if (pPolyline->isSizePlace()) {
        size = pPolyline->getBasePlaceSize();
        if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_SIZE) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = static_cast<rEffect2D::E2D_PARTICLE_POLYLINE*>(mpParticleParam)->getKeyframePlaceSizeParam();
            size = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pPolyline->getBasePlaceSizeAdd());
            if (size < 0.0f) {
                size = 0.0f;
            }
            pPolyline->setBasePlaceSize(size);
        } else if ((pPolyline->getStatus() & cParticle2D::PTCL_STATUS_CALC_PLACE_SIZE) != 0) {
            size += pPolyline->getBasePlaceSizeAdd();
            if (size <= 0.0f) {
                return false;
            }
            pPolyline->setBasePlaceSize(size);
        }
        pPolyline->setCurPlaceSize(size * scale);
    } else {
        pPolyline->setCurPlaceSize(pPolyline->getCurHeadSize());
    }
    if (!moveParticleLineOfs(pParticle, static_cast<rEffect2D::E2D_PARTICLE_POLYLINE*>(mpParticleParam)->getParam())) {
        return false;
    }
    if (mColorCorrectType != 0) {
        mpOwner->correctColorIntensity(this, pPolyline->getCurColorPtr(), 2, pPolyline->getCurIntIntensityPtr(), pPolyline->getCurPos());
    }
    return true;
}

bool cParticle2DGenerator::moveParticleTexline(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    cTexline2D* pTexline = static_cast<cTexline2D*>(pParticle);
    if (!moveParticleCommon(pParticle)) {
        return false;
    }
    if (!moveAnim(pTexline)) {
        return false;
    }
    moveIntensity(pParticle);
    if ((pTexline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + mpParticleParam->KeyframeColorParamOffset);
        pTexline->setBaseHeadColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pTexline->getBaseHeadColorKeyframeRate()));
    }
    if ((pTexline->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(mpParticleParam)->KeyframePlaceColorParamOffset);
        pTexline->setBasePlaceColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pTexline->getBasePlaceColorKeyframeRate()));
    }
    if ((pTexline->getFlag() & cParticle2D::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pTexline->setCurHeadColor(calcLifeColor(pTexline->getBaseHeadColor(), pTexline->getLifeRate()));
        if (pTexline->isColorPlace()) {
            pTexline->setCurPlaceColor(calcLifeColor(pTexline->getBasePlaceColor(), pTexline->getLifeRate()));
        } else {
            pTexline->setCurPlaceColor(pTexline->getCurHeadColor());
        }
    } else {
        pTexline->updateHeadColor();
        pTexline->updatePlaceColor();
    }
    if (!moveBaseScale(pParticle)) {
        return false;
    }
    if (!moveParticleLineOfs(pParticle, static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(mpParticleParam)->getParam())) {
        return false;
    }
    if (mColorCorrectType != 0) {
        mpOwner->correctColorIntensity(this, pTexline->getCurColorPtr(), 2, pTexline->getCurIntIntensityPtr(), pTexline->getCurPos());
    }
    return true;
}

bool cParticle2DGenerator::moveParticleLine(cParticle2D* pParticle) {
    extern MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX*, u32, u32) __asm__("_ZN7nEffect17calcKeyframeColorEPNS_14KEYFRAME_INDEXEjj");
    cLine2D* pLine = static_cast<cLine2D*>(pParticle);
    if (!moveParticleCommon(pParticle)) {
        return false;
    }
    moveIntensity(pParticle);
    if ((pLine->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + mpParticleParam->KeyframeColorParamOffset);
        pLine->setBaseHeadColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLine->getBaseHeadColorKeyframeRate()));
    }
    if ((pLine->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_PLACE_COLOR) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + static_cast<rEffect2D::E2D_PARTICLE_LINE*>(mpParticleParam)->KeyframePlaceColorParamOffset);
        pLine->setBasePlaceColor(calcKeyframeColor(pIndex, getKeyframeTimer(pIndex, pParticle), pLine->getBasePlaceColorKeyframeRate()));
    }
    if ((pLine->getFlag() & cParticle2D::PTCL_FLAG_UPDATE_LIFE) != 0) {
        pLine->setCurHeadColor(calcLifeColor(pLine->getBaseHeadColor(), pLine->getLifeRate()));
        if (pLine->isColorPlace()) {
            pLine->setCurPlaceColor(calcLifeColor(pLine->getBasePlaceColor(), pLine->getLifeRate()));
        } else {
            pLine->setCurPlaceColor(pLine->getCurHeadColor());
        }
    } else {
        pLine->updateHeadColor();
        pLine->updatePlaceColor();
    }
    if (!moveBaseScale(pParticle)) {
        return false;
    }
    if (!moveParticleLineOfs(pParticle, static_cast<rEffect2D::E2D_PARTICLE_LINE*>(mpParticleParam)->getParam())) {
        return false;
    }
    if (mColorCorrectType != 0) {
        mpOwner->correctColorIntensity(this, pLine->getCurColorPtr(), 2, pLine->getCurIntIntensityPtr(), pLine->getCurPos());
    }
    return true;
}

__attribute__((weak)) bool cParticle2DGenerator::moveParticleModel(cParticle2D* pParticle) {
    DDON_STUB("cParticle2DGenerator::moveParticleModel")
    return {};
}

bool cParticle2DGenerator::moveParticleCommon(cParticle2D* pParticle) {
    bool result = true;
    switch (mMoveType) {
        case rEffect2D::MOVE_TYPE_NONE: moveParticleMoveNone(pParticle); break;
        case rEffect2D::MOVE_TYPE_ADD: moveParticleMoveAdd(pParticle); break;
        case rEffect2D::MOVE_TYPE_MUL: moveParticleMoveMul(pParticle); break;
        case rEffect2D::MOVE_TYPE_CUSTOM: result = moveParticleMoveCustom(pParticle); break;
    }
    if (!result) {
        return false;
    }
    switch (mLifeType) {
        case rEffect2D::LIFE_TYPE_FRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_FRAME_COLOR:
            return moveParticleLifeFrame(pParticle);
        case rEffect2D::LIFE_TYPE_KEYFRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_KEYFRAME_COLOR:
            return moveParticleLifeKeyframe(pParticle);
        case rEffect2D::LIFE_TYPE_HIDEFRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_HIDEFRAME_COLOR:
            return moveParticleLifeHideframe(pParticle);
        case rEffect2D::LIFE_TYPE_CURVEFRAME_ALPHA:
        case rEffect2D::LIFE_TYPE_CURVEFRAME_COLOR:
            return moveParticleLifeCurveframe(pParticle);
    }
    return true;
}

bool cParticle2DGenerator::moveAnim(cAnimParticle2D* pAnimParticle) {
    if ((pAnimParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_PAT_NO) != 0) {
        rEffect2D::E2D_PARTICLE_PAT_COMMON* pParticlePatCommon = static_cast<rEffect2D::E2D_PARTICLE_PAT_COMMON*>(mpParticleParam);
        nEffect::KEYFRAME_INDEX* pIndex = pParticlePatCommon->getKeyframePatNoParam();
        u32 timer;
        switch (pIndex->RefType) {
        case 1:
            timer = mTimer;
            break;
        case 2:
        case 3:
            timer = mpOwner->mTimer;
            break;
        case 4:
            timer = sEffect::getInstance()->getTimer();
            break;
        default:
            timer = pAnimParticle->getTimer();
            break;
        }
        extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate);
        f32 param = calcKeyframeF32(pIndex, timer, pAnimParticle->getPatNoKeyframeRate());
        if (pParticlePatCommon->KeyframePatSpeedParamFlag != 0) {
            param = param < 0.0f ? 0.0f : param;
            pAnimParticle->getAnim()->setPatSpeedEx(param);
            if (!pAnimParticle->getAnim()->move()) {
                return false;
            }
        } else {
            if (param < 0.0f) {
                param = 0.0f;
            } else if (param > pParticlePatCommon->PatNoMax) {
                param = pParticlePatCommon->PatNoMax;
            }
            if (!pAnimParticle->getAnim()->move(param)) {
                return false;
            }
        }
    } else {
        if (!pAnimParticle->getAnim()->move()) {
            return false;
        }
    }
    pAnimParticle->setCurPatNoRate(pAnimParticle->getAnim()->getPatNoRate());
    return true;
}

void cParticle2DGenerator::moveParticleModelTexScroll(cModel2D* pModel) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    rEffect2D::E2D_PARAM_TEX_SCROLL* pTexScrollParam = static_cast<rEffect2D::E2D_PARTICLE_MODEL*>(mpParticleParam)->getTexScrollParam();
    cTextureScroll* pTexScroll = static_cast<cTextureScroll*>(pModel->calcOffset(mParticlePosOffset));
    u32 curDataIndex = pModel->getCurDataIndex();
    u32 oldDataIndex = pModel->getOldDataIndex();
    {
        bool correctFlag = false;
        if ((pModel->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_TEX_SCRL_U) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pTexScrollParam->KeyframeTexScrollUParamOffset);
            f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pTexScroll->mSpeedU);
            if (pTexScrollParam->KeyframeTexScrollSpeedUParamFlag != 0) {
                pTexScroll->mOffset[curDataIndex].x = pTexScroll->mOffset[oldDataIndex].x + param;
                correctFlag = true;
            } else {
                pTexScroll->mOffset[curDataIndex].x = param;
            }
        } else if ((pModel->getStatus() & cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_U) != 0) {
            pTexScroll->mOffset[curDataIndex].x = pTexScroll->mOffset[oldDataIndex].x + pTexScroll->mSpeedU;
            pTexScroll->mSpeedU *= pTexScroll->mSpeedCoef;
            correctFlag = true;
        }
        if (correctFlag) {
            if (pTexScroll->mOffset[0].x > 2.0f && pTexScroll->mOffset[1].x > 2.0f) {
                pTexScroll->mOffset[0].x -= 2.0f;
                pTexScroll->mOffset[1].x -= 2.0f;
            } else if (pTexScroll->mOffset[0].x < -2.0f && pTexScroll->mOffset[1].x < -2.0f) {
                pTexScroll->mOffset[0].x += 2.0f;
                pTexScroll->mOffset[1].x += 2.0f;
            }
        }
    }
    {
        bool correctFlag = false;
        if ((pModel->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_TEX_SCRL_V) != 0) {
            nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pTexScrollParam->KeyframeTexScrollVParamOffset);
            f32 param = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pModel), pTexScroll->mSpeedV);
            if (pTexScrollParam->KeyframeTexScrollSpeedVParamFlag != 0) {
                pTexScroll->mOffset[curDataIndex].y = pTexScroll->mOffset[oldDataIndex].y + param;
                correctFlag = true;
            } else {
                pTexScroll->mOffset[curDataIndex].y = param;
            }
        } else if ((pModel->getStatus() & cParticle2D::PTCL_STATUS_CALC_TEX_SCRL_V) != 0) {
            pTexScroll->mOffset[curDataIndex].y = pTexScroll->mOffset[oldDataIndex].y + pTexScroll->mSpeedV;
            pTexScroll->mSpeedV *= pTexScroll->mSpeedCoef;
            correctFlag = true;
        }
        if (correctFlag) {
            if (pTexScroll->mOffset[0].y > 2.0f && pTexScroll->mOffset[1].y > 2.0f) {
                pTexScroll->mOffset[0].y -= 2.0f;
                pTexScroll->mOffset[1].y -= 2.0f;
            } else if (pTexScroll->mOffset[0].y < -2.0f && pTexScroll->mOffset[1].y < -2.0f) {
                pTexScroll->mOffset[0].y += 2.0f;
                pTexScroll->mOffset[1].y += 2.0f;
            }
        }
    }
}

bool cParticle2DGenerator::moveParticleMoveAdd(cParticle2D* pParticle) {
    cParticle2DMoveAdd* pParticleMove = static_cast<cParticle2DMoveAdd*>(pParticle->calcOffset(mParticleMoveOffset));
    MtVector3 pos(pParticle->getCurPos(), 0.0f);
    MtVector3 speedVec(pParticleMove->mSpeedVec, 0.0f);
    MtVector3 grvSpeedVec(pParticleMove->mGravitySpeed, 0.0f);
    MtVector3 vec = speedVec + grvSpeedVec;
    pos += vec;
    pParticleMove->setDir(vec.normalize());
    rEffect2D::E2D_MOVE_ADD* pMoveAddParam = static_cast<rEffect2D::E2D_MOVE_ADD*>(mpMoveParam);
    nEffect::KEYFRAME_INDEX* pIndex;
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_ROT) != 0) {
        pIndex = pMoveAddParam->getKeyframeRotParam();
        f32 rot = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mRotKeyframeRate);
        MtVector3 dirVec(MtMath::cosT(rot), MtMath::sinT(rot), 0.0f);
        if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_SPEED) != 0) {
            pIndex = pMoveAddParam->getKeyframeSpeedParam();
            pParticleMove->mSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mSpeedKeyframeRate);
        }
        pParticleMove->mSpeedVec = MtFloat2(dirVec * pParticleMove->mSpeed);
    } else {
        if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_SPEED) != 0) {
            pIndex = pMoveAddParam->getKeyframeSpeedParam();
            pParticleMove->mSpeed = ::nEffect::calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mSpeedKeyframeRate);
            pParticleMove->mSpeedVec = MtFloat2(speedVec.normalize() * pParticleMove->mSpeed);
        }
    }
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_MOVE_GRV_SPEED) != 0) {
        pIndex = pMoveAddParam->getKeyframeFallSpeedParam();
        pParticleMove->mGravitySpeed = ::nEffect::calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), pParticleMove->mGravitySpeedKeyframeRate);
    }
    pParticleMove->mSpeedVec.x += pParticleMove->mAccelerationVec.x;
    pParticleMove->mSpeedVec.y += pParticleMove->mAccelerationVec.y;
    pParticleMove->mGravitySpeed.x += pParticleMove->mGravity.x;
    pParticleMove->mGravitySpeed.y += pParticleMove->mGravity.y;
    pParticle->setCurPos(pos);
    pParticle->addFlag(cParticle2D::PTCL_FLAG_CALC_DIR);
    return true;
}

bool cParticle2DGenerator::moveParticleMoveMul(cParticle2D* pParticle) {
    cParticle2DMoveMul* pParticleMove = static_cast<cParticle2DMoveMul*>(pParticle->calcOffset(mParticleMoveOffset));
    MtVector3 curPos(pParticle->getCurPos(), 0.0f);
    MtVector3 curSpeedVec(pParticleMove->mSpeedVec, 0.0f);
    MtVector3 grvSpeedVec(pParticleMove->mGravitySpeed, 0.0f);
    MtVector3 vec = curSpeedVec + grvSpeedVec;
    curPos += vec;
    pParticleMove->setDir(vec.normalize());
    curSpeedVec *= pParticleMove->mSpeedCoef;
    pParticleMove->mSpeedVec = MtFloat2(curSpeedVec);
    pParticleMove->mGravitySpeed.x = grvSpeedVec.x + pParticleMove->mGravity.x;
    pParticleMove->mGravitySpeed.y = grvSpeedVec.y + pParticleMove->mGravity.y;
    pParticle->setCurPos(curPos);
    pParticle->addFlag(cParticle2D::PTCL_FLAG_CALC_DIR);
    return true;
}

bool cParticle2DGenerator::moveParticleLifeFrame(cParticle2D* pParticle) {
    cParticle2DLifeFrame* pParticleLife = reinterpret_cast<cParticle2DLifeFrame*>(reinterpret_cast<u8*>(pParticle) + mParticleLifeOffset);
    if (pParticle->mFlag & cParticle2D::PTCL_FLAG_KEEP_HOLD_OFF) {
        pParticleLife->mKeepHoldFlag = 0;
    }
    switch (pParticleLife->mLifeRno) {
    case cParticle2D::PTCL_LIFE_RNO_APPEAR:
        pParticleLife->mLifeTimer++;
        if (pParticleLife->mLifeTimer < pParticleLife->mAppearFrame) {
            pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer + 1) / static_cast<f32>(pParticleLife->mAppearFrame + 1);
        } else {
            pParticleLife->mLifeRate = 1.0f;
            if (pParticleLife->mKeepFrame > 0) {
                pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
            } else if (mKeepHoldFlag && pParticleLife->mKeepHoldFlag) {
                pParticleLife->mLifeTimer = 1;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
            } else if (pParticleLife->mVanishFrame > 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        pParticle->mFlag |= cParticle2D::PTCL_FLAG_UPDATE_LIFE;
        break;
    case cParticle2D::PTCL_LIFE_RNO_KEEP:
        if (mKeepHoldFlag && pParticleLife->mKeepHoldFlag) {
            if (pParticleLife->mKeepHoldTimer > 0) {
                pParticleLife->mKeepHoldTimer--;
                if (pParticleLife->mKeepHoldTimer == 0) {
                    pParticleLife->mLifeTimer = 0;
                }
            }
        } else {
            pParticleLife->mLifeTimer--;
        }
        if (pParticleLife->mLifeTimer == 0) {
            if (pParticleLife->mVanishFrame > 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle2D::PTCL_LIFE_RNO_VANISH:
        pParticleLife->mLifeTimer--;
        if (pParticleLife->mLifeTimer > 0) {
            pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            pParticle->mFlag |= cParticle2D::PTCL_FLAG_UPDATE_LIFE;
            break;
        } else {
            pParticleLife->mLifeRate = 0.0f;
            pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
        }
    case cParticle2D::PTCL_LIFE_RNO_FINISH:
        pParticle->mFlag |= cParticle2D::PTCL_FLAG_KILL;
        break;
    default:
        break;
    }
    pParticle->mLifeRate = pParticleLife->mLifeRate;
    return (pParticle->mFlag & cParticle2D::PTCL_FLAG_KILL) == 0;
}

bool cParticle2DGenerator::moveParticleLifeKeyframe(cParticle2D* pParticle) {
    cParticle2DLifeKeyframe* pParticleLife = static_cast<cParticle2DLifeKeyframe*>(pParticle->calcOffset(mParticleLifeOffset));
    f32 vanishRate = 1.0f;
    switch (pParticleLife->mLifeRno) {
    case cParticle2D::PTCL_LIFE_RNO_KEEP:
        if (mKeepHoldFlag == 0 || (pParticle->getFlag() & cParticle2D::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
            if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle2D::PTCL_LIFE_RNO_VANISH:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer != 0) {
            vanishRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
        } else {
            pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            vanishRate = 0.0f;
            pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
        }
        break;
    case cParticle2D::PTCL_LIFE_RNO_FINISH:
        vanishRate = 0.0f;
        pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
        break;
    }
    nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<rEffect2D::E2D_LIFE_KEYFRAME*>(mpLifeParam)->getKeyframeLifeRateParam();
    if (pIndex != nullptr) {
        if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_LIFE_RATE) != 0) {
            u32 frame = getKeyframeTimer(pIndex, pParticle);
            pParticleLife->mLifeRate = vanishRate * ::nEffect::calcKeyframeF32(pIndex, frame, pParticleLife->mLifeRateKeyframeRate);
            if (pParticleLife->mLifeRate < 0.0f) {
                pParticleLife->mLifeRate = 0.0f;
            }
            pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
            if (pIndex->LoopFlag == 0 && frame >= pIndex->getKeyframeFrame(sizeof(nEffect::KEYFRAME_F32), pIndex->KeyframeNum - 1) && pParticleLife->mLifeRate == 0.0f) {
                pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
            }
        }
    } else {
        pParticleLife->mLifeRate = 0.0f;
        pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
    }
    pParticle->setLifeRate(pParticleLife->mLifeRate);
    return (pParticle->getFlag() & cParticle2D::PTCL_FLAG_KILL) == 0;
}

bool cParticle2DGenerator::moveParticleLifeHideframe(cParticle2D* pParticle) {
    cParticle2DLifeFrame* pParticleLife = static_cast<cParticle2DLifeFrame*>(pParticle->calcOffset(mParticleLifeOffset));
    if ((pParticle->getFlag() & cParticle2D::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
        pParticleLife->mKeepHoldFlag = 0;
    }
    switch (pParticleLife->mLifeRno) {
    case cParticle2D::PTCL_LIFE_RNO_HIDE:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer == 0) {
            if (pParticleLife->mAppearFrame != 0) {
                pParticleLife->mLifeTimer = 0;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_APPEAR;
                pParticleLife->mLifeRate = 1.0f / static_cast<f32>(pParticleLife->mAppearFrame + 1);
            } else {
                if (pParticleLife->mKeepFrame != 0) {
                    pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
                    pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                } else {
                    pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
                    pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                    if (pParticleLife->mLifeTimer == 0) {
                        pParticleLife->mLifeTimer = 1;
                    }
                }
                pParticleLife->mLifeRate = 1.0f;
            }
        }
        pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
        break;
    case cParticle2D::PTCL_LIFE_RNO_APPEAR:
        ++pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer < pParticleLife->mAppearFrame) {
            pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer + 1) / static_cast<f32>(pParticleLife->mAppearFrame + 1);
        } else {
            pParticleLife->mLifeRate = 1.0f;
            if (pParticleLife->mKeepFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mKeepFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
            } else if (mKeepHoldFlag != 0 && pParticleLife->mKeepHoldFlag != 0) {
                pParticleLife->mLifeTimer = 1;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_KEEP;
            } else if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
        break;
    case cParticle2D::PTCL_LIFE_RNO_KEEP:
        if (mKeepHoldFlag != 0 && pParticleLife->mKeepHoldFlag != 0) {
            if (pParticleLife->mKeepHoldTimer != 0) {
                --pParticleLife->mKeepHoldTimer;
                if (pParticleLife->mKeepHoldTimer == 0) {
                    pParticleLife->mLifeTimer = 0;
                }
            }
        } else {
            --pParticleLife->mLifeTimer;
        }
        if (pParticleLife->mLifeTimer == 0) {
            if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle2D::PTCL_LIFE_RNO_VANISH:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer != 0) {
            pParticleLife->mLifeRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
            break;
        }
        pParticleLife->mLifeRate = 0.0f;
        pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
    case cParticle2D::PTCL_LIFE_RNO_FINISH:
        pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
        break;
    }
    pParticle->setLifeRate(pParticleLife->mLifeRate);
    return (pParticle->getFlag() & cParticle2D::PTCL_FLAG_KILL) == 0;
}

bool cParticle2DGenerator::moveParticleLifeCurveframe(cParticle2D* pParticle) {
    cParticle2DLifeCurveframe* pParticleLife = static_cast<cParticle2DLifeCurveframe*>(pParticle->calcOffset(mParticleLifeOffset));
    f32 vanishRate = 1.0f;
    switch (pParticleLife->mLifeRno) {
    case cParticle2D::PTCL_LIFE_RNO_KEEP:
        if (mKeepHoldFlag == 0 || (pParticle->getFlag() & cParticle2D::PTCL_FLAG_KEEP_HOLD_OFF) != 0) {
            if (pParticleLife->mVanishFrame != 0) {
                pParticleLife->mLifeTimer = pParticleLife->mVanishFrame;
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_VANISH;
            } else {
                pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
            }
        }
        break;
    case cParticle2D::PTCL_LIFE_RNO_VANISH:
        --pParticleLife->mLifeTimer;
        if (pParticleLife->mLifeTimer != 0) {
            vanishRate = static_cast<f32>(pParticleLife->mLifeTimer) / static_cast<f32>(pParticleLife->mVanishFrame);
            pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
            break;
        }
        pParticleLife->mLifeRno = cParticle2D::PTCL_LIFE_RNO_FINISH;
    case cParticle2D::PTCL_LIFE_RNO_FINISH:
        pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
        vanishRate = 0.0f;
        break;
    }
    ++pParticleLife->mCurveTimer;
    pParticleLife->mLifeRate = vanishRate * pParticleLife->mLifeRateCurve.getValue(static_cast<f32>(pParticleLife->mCurveTimer) / static_cast<f32>(pParticleLife->mCurveFrame));
    if (pParticleLife->mLifeRate < 0.0f) {
        pParticleLife->mLifeRate = 0.0f;
    }
    pParticle->addFlag(cParticle2D::PTCL_FLAG_UPDATE_LIFE);
    if (!pParticleLife->mLifeRateCurve.getLoopFlag()) {
        if (pParticleLife->mCurveTimer >= pParticleLife->mCurveFrame && pParticleLife->mLifeRate == 0.0f) {
            pParticle->addFlag(cParticle2D::PTCL_FLAG_KILL);
        }
    } else {
        if (pParticleLife->mCurveTimer >= pParticleLife->mCurveFrame) {
            pParticleLife->mCurveTimer = pParticleLife->mCurveTimer % pParticleLife->mCurveFrame;
        }
    }
    pParticle->setLifeRate(pParticleLife->mLifeRate);
    return (pParticle->getFlag() & cParticle2D::PTCL_FLAG_KILL) == 0;
}

void cParticle2DGenerator::moveParticleLineFollowOfs(cParticle2D* pParticle) {
    u32 ofsNum = pParticle->getLineOfsNum();
    MtFloat2* pOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtFloat2* pPosArray = pOfsArray + ofsNum * 2;
    MtFloat2 pos = pParticle->getCurPos();
    u32 ctr;
    for (ctr = ofsNum - 1; ctr != 0; --ctr) {
        pPosArray[ctr] = pPosArray[ctr - 1];
    }
    pPosArray[0] = pos;
    if (pParticle->getCurDataIndex() != 0) {
        pOfsArray += ofsNum;
    }
    for (ctr = 0; ctr < ofsNum; ++ctr) {
        pOfsArray[ctr] = MtFloat2(pPosArray[ctr].x - pos.x, pPosArray[ctr].y - pos.y);
    }
}

void cParticle2DGenerator::moveParticleLineFixOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_FIX* pLineFixParam) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    // workaround
    extern MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX*, u32, const MtFloat2&) __asm__("_ZN7nEffect19calcKeyframeVector2EPNS_14KEYFRAME_INDEXEjRK8MtFloat2");
    u32 ofsNum = pParticle->getLineOfsNum();
    cEffectLineFix2D* pLineFix = static_cast<cEffectLineFix2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_SCALE_XY) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineFixParam->KeyframeScaleXYParamOffset);
        pLineFix->mBaseScaleXY = calcKeyframeVector2(pIndex, getKeyframeTimer(pIndex, pParticle), pLineFix->mBaseScaleXYAdd);
    } else if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_CALC_SCALE_XY) != 0) {
        pLineFix->mBaseScaleXY.x += pLineFix->mBaseScaleXYAdd.x;
        pLineFix->mBaseScaleXY.y += pLineFix->mBaseScaleXYAdd.y;
    }
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineFixParam->KeyframeAngleParamOffset);
        pLineFix->mBaseAngle = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pLineFix->mBaseAngleAdd);
    } else if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_CALC_ANGLE) != 0) {
        pLineFix->mBaseAngle += pLineFix->mBaseAngleAdd;
        pLineFix->mBaseAngleAdd *= pLineFixParam->AngleAddCoef;
    }
    calcParticleLineFixOfs(pParticle, pLineFixParam, false);
}

bool cParticle2DGenerator::moveParticleLineLengthOfs(cParticle2D* pParticle, rEffect2D::E2D_PARAM_LINE_LENGTH* pLineLengthParam) {
    // workaround
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    u32 ofsNum = pParticle->getLineOfsNum();
    cEffectLineLength2D* pLineLength = static_cast<cEffectLineLength2D*>(pParticle->calcOffset(mParticlePosOffset + ofsNum * 2 * sizeof(MtFloat2)));
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_LENGTH) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineLengthParam->KeyframeLengthParamOffset);
        pLineLength->mBaseLength = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pLineLength->mBaseLengthAdd);
    } else if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_CALC_LENGTH) != 0) {
        pLineLength->mBaseLength += pLineLength->mBaseLengthAdd;
        if (pLineLength->mBaseLength <= 0.0f) {
            return false;
        }
    }
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_ANGLE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = reinterpret_cast<nEffect::KEYFRAME_INDEX*>(reinterpret_cast<u8*>(mpParticleParam) + pLineLengthParam->KeyframeAngleParamOffset);
        pLineLength->mBaseAngle = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pLineLength->mBaseAngleAdd);
    } else if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_CALC_ANGLE) != 0) {
        pLineLength->mBaseAngle += pLineLength->mBaseAngleAdd;
        pLineLength->mBaseAngleAdd *= pLineLengthParam->AngleAddCoef;
    }
    calcParticleLineLengthOfs(pParticle, pLineLengthParam, false);
    return true;
}

MtVector4 cParticle2DGenerator::calcParticleSpriteRange(const MtFloat2& Pos, const MtFloat2& Scale, const MtPoint& PatCenter, rEffectAnim::SEQ_PAT* pSeqPat, u32 FixAngle) {
    MtVector4 xvec;
    MtVector4 yvec;
    MtVector4 xvsin;
    MtVector4 xvcos;
    MtVector4 yvsin;
    MtVector4 yvcos;
    f32 ofsW = static_cast<f32>(PatCenter.x) * Scale.x;
    f32 ofsH = static_cast<f32>(PatCenter.y) * Scale.y;
    xvec.x = xvec.z = -ofsW;
    xvec.y = xvec.w = static_cast<f32>(pSeqPat->W) * Scale.x - ofsW;
    yvec.x = yvec.y = -ofsH;
    yvec.z = yvec.w = static_cast<f32>(pSeqPat->H) * Scale.y - ofsH;
    f32 angle = static_cast<f32>(FixAngle & 0xfff) * 0.00153398083f;
    f32 sint = MtMath::sinT(-angle);
    f32 cost = MtMath::cosT(-angle);
    xvsin = xvec * sint;
    xvcos = xvec * cost;
    yvsin = yvec * sint;
    yvcos = yvec * cost;
    xvec = yvsin + xvcos;
    yvec = yvcos - xvsin;
    f32 xmin = 0.0f;
    f32 xmax = 0.0f;
    f32 ymin = 0.0f;
    f32 ymax = 0.0f;
    for (u32 ctr = 0; ctr < 4; ctr++) {
        if (xmin > xvec[ctr]) {
            xmin = xvec[ctr];
        } else if (xvec[ctr] > xmax) {
            xmax = xvec[ctr];
        }
        if (ymin > yvec[ctr]) {
            ymin = yvec[ctr];
        } else if (yvec[ctr] > ymax) {
            ymax = yvec[ctr];
        }
    }
    return MtVector4(xmin + Pos.x, ymin + Pos.y, xmax + Pos.x, ymax + Pos.y);
}

u32 cParticle2DGenerator::calcParticleRepeat(MtFloat2* pPosArray, const MtFloat2& Pos, const MtFloat2& Ofs, const MtSize& Size, const MtVector4& Range) {
    u32 drawNum = 0;
    f32 scrnW = Size.w;
    f32 scrnH = Size.h;
    bool xCopyFlag[2] = {false, false}, yCopyFlag[2] = {false, false};
    f32 rDrawPosX[2], rDrawPosY[2];
    rDrawPosX[0] = rDrawPosX[1] = Pos.x;
    if ((mGeneratorOptionFlag & rEffect2D::GENERATOR_OPTION_FLAG_X_REPEAT) != 0) {
        if (Range.x < 0.0f) {
            rDrawPosX[0] = Pos.x + scrnW;
            xCopyFlag[0] = true;
            pPosArray[drawNum].x = rDrawPosX[0] - Ofs.x;
            pPosArray[drawNum].y = Pos.y - Ofs.y;
            ++drawNum;
        }
        if (Range.z > scrnW) {
            rDrawPosX[1] = Pos.x - scrnW;
            xCopyFlag[1] = true;
            pPosArray[drawNum].x = rDrawPosX[1] - Ofs.x;
            pPosArray[drawNum].y = Pos.y - Ofs.y;
            ++drawNum;
        }
    }
    rDrawPosY[0] = rDrawPosY[1] = Pos.y;
    if ((mGeneratorOptionFlag & rEffect2D::GENERATOR_OPTION_FLAG_Y_REPEAT) != 0) {
        if (Range.y < 0.0f) {
            rDrawPosY[0] = Pos.y + scrnH;
            yCopyFlag[0] = true;
            pPosArray[drawNum].x = Pos.x - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[0] - Ofs.y;
            ++drawNum;
        }
        if (Range.w > scrnH) {
            rDrawPosY[1] = Pos.y - scrnH;
            yCopyFlag[1] = true;
            pPosArray[drawNum].x = Pos.x - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[1] - Ofs.y;
            ++drawNum;
        }
    }
    if (xCopyFlag[0]) {
        if (yCopyFlag[0]) {
            pPosArray[drawNum].x = rDrawPosX[0] - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[0] - Ofs.y;
            ++drawNum;
        }
        if (yCopyFlag[1]) {
            pPosArray[drawNum].x = rDrawPosX[0] - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[1] - Ofs.y;
            ++drawNum;
        }
    }
    if (xCopyFlag[1]) {
        if (yCopyFlag[0]) {
            pPosArray[drawNum].x = rDrawPosX[1] - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[0] - Ofs.y;
            ++drawNum;
        }
        if (yCopyFlag[1]) {
            pPosArray[drawNum].x = rDrawPosX[1] - Ofs.x;
            pPosArray[drawNum].y = rDrawPosY[1] - Ofs.y;
            ++drawNum;
        }
    }
    return drawNum;
}

u32 cParticle2DGenerator::setVertexOfsDivExt(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, u32 DivNum, const MtVector4& DrawScale) {
    if (OfsNum <= 3) {
        return setVertexOfsExt(pParticle, pOfsBuff, OfsNum, DrawScale);
    }
    u32 vertexNum = (OfsNum - 1) * DivNum + OfsNum;
    MtFloat2* pBaseOfsBuff = reinterpret_cast<MtFloat2*>(reinterpret_cast<u8*>(pOfsBuff) + ((vertexNum * sizeof(MtFloat2) + 15) & ~size_t(15)));
    u32 ofsNum = setVertexOfsExt(pParticle, pBaseOfsBuff, OfsNum, DrawScale);
    if (ofsNum < 2) {
        return 0;
    }
    switch (ofsNum) {
        case 2: {
            MtVector3 pos[4];
            pBaseOfsBuff[3] = pBaseOfsBuff[1];
            pos[0] = MtVector3(pBaseOfsBuff[0], 0.0f);
            pos[3] = MtVector3(pBaseOfsBuff[3], 0.0f);
            pos[1] = pos[0] + (pos[3] - pos[0]) * (1.0f / 3.0f);
            pos[2] = pos[0] + (pos[3] - pos[0]) * (2.0f / 3.0f);
            pBaseOfsBuff[1] = MtFloat2(pos[1]);
            pBaseOfsBuff[2] = MtFloat2(pos[2]);
            ofsNum = 4;
            break;
        }
        case 3: {
            MtVector3 pos[4];
            MtVector3 cpos;
            pBaseOfsBuff[3] = pBaseOfsBuff[2];
            cpos = MtVector3(pBaseOfsBuff[1], 0.0f);
            pos[0] = MtVector3(pBaseOfsBuff[0], 0.0f);
            pos[3] = MtVector3(pBaseOfsBuff[3], 0.0f);
            pos[1] = pos[0] + (cpos - pos[0]) * (2.0f / 3.0f);
            pos[2] = pos[3] + (cpos - pos[3]) * (2.0f / 3.0f);
            pBaseOfsBuff[1] = MtFloat2(pos[1]);
            pBaseOfsBuff[2] = MtFloat2(pos[2]);
            ofsNum = 4;
            break;
        }
    }
    return calcVertexOfsDiv(pOfsBuff, pBaseOfsBuff, ofsNum, DivNum);
}

u32 cParticle2DGenerator::setVertexOfsDiv(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, u32 DivNum, const MtVector4& DrawScale) {
    if (OfsNum < 4) {
        setVertexOfs(pParticle, pOfsBuff, OfsNum, DrawScale);
        return OfsNum;
    }
    u32 vertexNum = (OfsNum - 1) * DivNum + OfsNum;
    MtFloat2* pBaseOfsBuff = reinterpret_cast<MtFloat2*>(reinterpret_cast<u8*>(pOfsBuff) + ((vertexNum * sizeof(MtFloat2) + 15) & ~size_t(15)));
    setVertexOfs(pParticle, pBaseOfsBuff, OfsNum, DrawScale);
    return calcVertexOfsDiv(pOfsBuff, pBaseOfsBuff, OfsNum, DivNum);
}

u32 cParticle2DGenerator::setVertexOfsExt(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, const MtVector4& DrawScale) {
    MtFloat2* pOldOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtFloat2* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    f32 inpRate = mpOwner->getTimeInterpolationRate();
    u32 ctr;
    for (ctr = 0; ctr < OfsNum; ++ctr) {
        MtVector3 ofs = MtVector3::lerp(MtVector3(pOldOfsArray[ctr], 0.0f), MtVector3(pCurOfsArray[ctr], 0.0f), inpRate) * DrawScale;
        pOfsBuff[ctr] = MtFloat2(ofs);
    }
    cEffectValueU32 line;
    if (!extractLineOfs(pOfsBuff, OfsNum - 1, line)) {
        return 0;
    }
    u32 vnum = line.mValue1 - line.mValue0 + 1;
    if (line.mValue0 != 0) {
        for (ctr = 0; ctr < vnum; ++ctr) {
            pOfsBuff[ctr] = pOfsBuff[line.mValue0 + ctr];
        }
    }
    return vnum;
}

__attribute__((weak)) bool cParticle2DGenerator::setPolylineVertexParamExt(cPolyline2D* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, const MtVector4& Param, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticle2DGenerator::setPolylineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticle2DGenerator::setPolylineVertexParam(cPolyline2D* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, const MtVector4& Param, s32 Transparency) {
    DDON_STUB("cParticle2DGenerator::setPolylineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticle2DGenerator::setTexlineVertexParamExt(cTexline2D* pTexline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticle2DGenerator::setTexlineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticle2DGenerator::setTexlineVertexParam(cTexline2D* pTexline, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticle2DGenerator::setTexlineVertexParam")
    return {};
}

__attribute__((weak)) bool cParticle2DGenerator::setLineVertexParamExt(cLine2D* pLine, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum) {
    DDON_STUB("cParticle2DGenerator::setLineVertexParamExt")
    return {};
}

__attribute__((weak)) bool cParticle2DGenerator::setLineVertexParam(cLine2D* pLine, nPrim::Vertex* pVertex, s32 Transparency) {
    DDON_STUB("cParticle2DGenerator::setLineVertexParam")
    return {};
}

MtMatrix cParticle2DGenerator::calcParticleModelDrawMatrix(const MtVector3& Scale, const MtVector3& Rot, u32 RotOrder) {
    void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);
    MtMatrix mat;
    mat.identity();
    mat.mulScale(Scale);
    MtMatrix subMat;
    setMatFromAngle(&subMat, Rot, RotOrder);
    mat *= subMat;
    return mat;
}

u32 cParticle2DGenerator::calcVertexOfsDiv(MtFloat2* pOfsBuff, MtFloat2* pBaseOfsBuff, u32 OfsNum, u32 DivNum) {
    u32 primNum = OfsNum - 1;
    u32 vertexNum = primNum * DivNum + OfsNum;
    u32 divNum = DivNum + 1;
    f32 divCoef = 1.0f / divNum;
    MtSpline spline;
    MtFloat2 tempOfs;
    u32 vertexCtr = 0;
    u32 primCtr;
    for (primCtr = 0; primCtr < primNum; ++primCtr) {
        if (primCtr == 0) {
            tempOfs.x = pBaseOfsBuff[primCtr].x + (pBaseOfsBuff[primCtr].x - pBaseOfsBuff[primCtr + 1].x);
            tempOfs.y = pBaseOfsBuff[primCtr].y + (pBaseOfsBuff[primCtr].y - pBaseOfsBuff[primCtr + 1].y);
            spline.setFloat2(tempOfs, pBaseOfsBuff[primCtr], pBaseOfsBuff[primCtr + 1], pBaseOfsBuff[primCtr + 2]);
        } else if (primCtr == OfsNum - 2) {
            tempOfs.x = pBaseOfsBuff[primCtr + 1].x + (pBaseOfsBuff[primCtr].x - pBaseOfsBuff[primCtr + 1].x);
            tempOfs.y = pBaseOfsBuff[primCtr + 1].y + (pBaseOfsBuff[primCtr].y - pBaseOfsBuff[primCtr + 1].y);
            spline.setFloat2(pBaseOfsBuff[primCtr - 1], pBaseOfsBuff[primCtr], pBaseOfsBuff[primCtr + 1], tempOfs);
        } else {
            spline.setFloat2(&pBaseOfsBuff[primCtr - 1]);
        }
        pOfsBuff[vertexCtr] = pBaseOfsBuff[primCtr];
        ++vertexCtr;
        f32 ratio = 0.333333343f;
        u32 divCtr;
        for (divCtr = 1; divCtr < divNum; ++divCtr) {
            ratio += divCoef * 0.333333343f;
            pOfsBuff[vertexCtr] = spline.calcFloat2(ratio);
            ++vertexCtr;
        }
    }
    pOfsBuff[vertexNum - 1] = pBaseOfsBuff[primNum];
    return vertexNum;
}

void cParticle2DGenerator::setTexlineVertexPattern(cTexline2D* pTexline, nPrim::Vertex* pVertex, u32 VertexNum) {
    rEffectAnim::SEQ_PAT* pSeqPat = pTexline->getSeqPat(mpResourceInfo->getAnim(), mpOwner->getTimeInterpolationRate());
    u32 animFlag = pTexline->getAnim()->getAnimFlag();
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    if ((animFlag & rEffectAnim::ANIM_FLAG_ROT) != 0) {
        u0 = pSeqPat->U0;
        v0 = pSeqPat->V1;
        u1 = pSeqPat->U1;
        v1 = pSeqPat->V1;
        if ((animFlag & rEffectAnim::ANIM_FLAG_HFLIP) != 0) {
            f32 tmp = u0;
            u0 = u1;
            u1 = tmp;
        }
    } else {
        u0 = pSeqPat->U0;
        v0 = pSeqPat->V0;
        u1 = pSeqPat->U0;
        v1 = pSeqPat->V1;
        if ((animFlag & rEffectAnim::ANIM_FLAG_VFLIP) != 0) {
            f32 tmp = v0;
            v0 = v1;
            v1 = tmp;
        }
    }
    f32 coef = 1.0f / static_cast<f32>(VertexNum);
    f32 rate = coef;
    u32 max = VertexNum - 1;
    u32 ctr = 1;
    while (ctr < max) {
        pVertex[ctr].tex_coord = nPrim::TexCoord(u0 + (u1 - u0) * rate, v0 + (v1 - v0) * rate);
        rate += coef;
        ctr++;
    }
    pVertex[0].tex_coord = nPrim::TexCoord(u0, v0);
    pVertex[max].tex_coord = nPrim::TexCoord(u1, v1);
}

inline cParticle2D* cParticle2DGenerator::closeParticle(cParticle2D* pParticle) {
    pParticle->kill();
    if (pParticle->getPrev() != nullptr) {
        pParticle->getPrev()->setNext(pParticle->getNext());
        if (pParticle->getNext() != nullptr) {
            pParticle->getNext()->setPrev(pParticle->getPrev());
        } else {
            mpMoveBotParticle = pParticle->getPrev();
        }
    } else {
        mpMoveTopParticle = pParticle->getNext();
        if (mpMoveTopParticle == nullptr) {
            mpMoveBotParticle = nullptr;
        } else {
            mpMoveTopParticle->setPrev(nullptr);
        }
    }
    if (mpStockTopParticle != nullptr) {
        pParticle->setPrev(mpStockBotParticle);
        mpStockBotParticle->setNext(pParticle);
        mpStockBotParticle = pParticle;
    } else {
        pParticle->setPrev(nullptr);
        mpStockBotParticle = pParticle;
        mpStockTopParticle = pParticle;
    }
    cParticle2D* pNext = pParticle->getNext();
    pParticle->setNext(nullptr);
    return pNext;
}

inline bool cParticle2DGenerator::extractLineOfs(MtFloat2* pOfsBuff, u32 Max, cEffectValueU32& Line) {
    // unproven
    u32 ctr;
    for (ctr = 0; ctr < Max; ++ctr) {
        if ((MtVector3(pOfsBuff[ctr], 0.0f) - MtVector3(pOfsBuff[ctr + 1], 0.0f)).lengthSq() > 0.1f) {
            break;
        }
    }
    if (ctr >= Max) {
        return false;
    }
    Line.mValue0 = ctr;
    for (++ctr; ctr < Max; ++ctr) {
        if ((MtVector3(pOfsBuff[ctr], 0.0f) - MtVector3(pOfsBuff[ctr + 1], 0.0f)).lengthSq() <= 0.1f) {
            break;
        }
    }
    Line.mValue1 = ctr;
    return Line.mValue1 > Line.mValue0;
}

inline u32 cParticle2DGenerator::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex) const {
    switch (pIndex->RefType) {
    case 2:
    case 3:
        return mpOwner->getTimer();
    case 4:
        return sEffect::getInstance()->getTimer();
    default:
        return getTimer();
    }
}

inline u32 cParticle2DGenerator::getKeyframeTimer(nEffect::KEYFRAME_INDEX* pIndex, cParticle2D* pParticle) const {
    switch (pIndex->RefType) {
    case 1:
        return getTimer();
    case 2:
    case 3:
        return mpOwner->getTimer();
    case 4:
        return sEffect::getInstance()->getTimer();
    default:
        return pParticle->getTimer();
    }
}

inline void cParticle2DGenerator::initParticleLineFollowOfs(cParticle2D* pParticle) {
    u32 ofsNum = pParticle->getLineOfsNum();
    MtFloat2* pOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtFloat2* pPosArray = pOfsArray + ofsNum * 2;
    MtFloat2 pos = pParticle->getCurPos();
    for (u32 ctr = 0; ctr < ofsNum; ++ctr) {
        pOfsArray[ctr] = pOfsArray[ofsNum + ctr] = MtFloat2::Zero;
        pPosArray[ctr] = pos;
    }
}

inline void cParticle2DGenerator::initParticleMoveCustom(cParticle2D* pParticle, const cParticle2DGenerator::ParticleParam& Param) {
    cParticle2DMoveCustom* pParticleMove = static_cast<cParticle2DMoveCustom*>(pParticle->calcOffset(mParticleMoveOffset));
    mpOwner->initParticleMoveCustom(this, pParticle, pParticleMove, Param.mOfs, Param.mDir);
}

inline void cParticle2DGenerator::initParticleMoveNone(cParticle2D* pParticle, const cParticle2DGenerator::ParticleParam& Param) {
    // workaround
    cParticle2DMoveCustom* pParticleMove = static_cast<cParticle2DMoveCustom*>(pParticle->calcOffset(mParticleMoveOffset));
    pParticleMove->setOfs(Param.mOfs);
    pParticleMove->setDir(Param.mDir);
}

inline void cParticle2DGenerator::initPrimMaterial(cParticle2D* pParticle, u32 AnimFlag) {
    for (u32 ctr = 0; ctr < mpOwner->mDrawTargetNum; ++ctr) {
        pParticle->initMaterial(ctr, mpParticleParam->DrawTargetParam[ctr].BlendState, AnimFlag, mPrimAttribute[ctr]);
    }
}

inline bool cParticle2DGenerator::moveBaseScale(cParticle2D* pParticle) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_SCALE) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeScaleParam();
        pParticle->setBaseScale(calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticle->getBaseScaleAdd()));
    } else if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_CALC_SCALE) != 0) {
        if (!pParticle->updateBaseScale(mpParticleParam->ScaleAddCoef)) {
            return false;
        }
    }
    return true;
}

inline void cParticle2DGenerator::moveIntensity(cParticle2D* pParticle) {
    extern f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX*, u32, f32) __asm__("_ZN7nEffect15calcKeyframeF32EPNS_14KEYFRAME_INDEXEjf");
    if ((pParticle->getStatus() & cParticle2D::PTCL_STATUS_KEYFRAME_INTENSITY) != 0) {
        nEffect::KEYFRAME_INDEX* pIndex = mpParticleParam->getKeyframeIntensityParam();
        f32 intensity = calcKeyframeF32(pIndex, getKeyframeTimer(pIndex, pParticle), pParticle->getIntensityKeyframeRate());
        if (intensity < 0.0f) {
            intensity = 0.0f;
        } else if (intensity > 127.0f) {
            intensity = 127.0f;
        }
        pParticle->setBaseIntensity(static_cast<u32>(intensity * 256.0f));
    }
    pParticle->updateIntensity();
}

inline bool cParticle2DGenerator::moveParticleLineOfs(cParticle2D* pParticle, void* pParam) {
    switch (pParticle->getLineType()) {
    case rEffect2D::LINE_TYPE_FOLLOW:
        moveParticleLineFollowOfs(pParticle);
        break;
    case rEffect2D::LINE_TYPE_FIX:
        moveParticleLineFixOfs(pParticle, static_cast<rEffect2D::E2D_PARAM_LINE_FIX*>(pParam));
        break;
    case rEffect2D::LINE_TYPE_LENGTH:
        return moveParticleLineLengthOfs(pParticle, static_cast<rEffect2D::E2D_PARAM_LINE_LENGTH*>(pParam));
    default:
        moveParticleLineFollowOfs(pParticle);
        break;
    }
    return true;
}

inline bool cParticle2DGenerator::moveParticleMoveCustom(cParticle2D* pParticle) {
    cParticle2DMoveCustom* pParticleMove = static_cast<cParticle2DMoveCustom*>(pParticle->calcOffset(mParticleMoveOffset));
    return mpOwner->moveParticleMoveCustom(this, pParticle, pParticleMove);
}

inline bool cParticle2DGenerator::moveParticleMoveNone(cParticle2D* pParticle) {
    const MtFloat2& ofs = static_cast<cParticle2DMoveCustom*>(pParticle->calcOffset(mParticleMoveOffset))->getOfs();
    pParticle->setCurPos(MtFloat2(getScreenPos().x + ofs.x, getScreenPos().y + ofs.y));
    return true;
}

inline cParticle2D* cParticle2DGenerator::openParticle(u32 SetNo) {
    cParticle2D* pParticle = mpStockTopParticle;
    if (pParticle == nullptr) {
        return nullptr;
    }
    mpStockTopParticle = pParticle->getNext();
    if (mpStockTopParticle != nullptr) {
        mpStockBotParticle->setPrev(nullptr);
    } else {
        mpStockBotParticle = nullptr;
    }
    if (mpMoveTopParticle != nullptr) {
        pParticle->setPrev(mpMoveBotParticle);
        mpMoveBotParticle->setNext(pParticle);
        mpMoveBotParticle = pParticle;
    } else {
        pParticle->setPrev(nullptr);
        mpMoveBotParticle = pParticle;
        mpMoveTopParticle = pParticle;
    }
    pParticle->setNext(nullptr);
    pParticle->start(SetNo);
    return pParticle;
}

inline void cParticle2DGenerator::resetParam() {
    mRandCtr = mStartRandCtr;
    if (mGeneratorType == rEffect2D::GENERATOR_TYPE_LOOP) {
        if (mpGeneratorParam->SetFrameDist < 0.0f) {
            mSetFrameOfs = static_cast<f32>(mpGeneratorParam->SetFrame.r);
        } else {
            mSetFrameOfs = 0.0f;
        }
        if (mpGeneratorParam->IntervalFrameDist < 0.0f) {
            mIntervalFrameOfs = static_cast<f32>(mpGeneratorParam->IntervalFrame.r);
        } else {
            mIntervalFrameOfs = 0.0f;
        }
    } else {
        mSetFrameOfs = 0.0f;
        mIntervalFrameOfs = 0.0f;
    }
    switch (mLifeType) {
    case rEffect2D::LIFE_TYPE_FRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_FRAME_COLOR:
    case rEffect2D::LIFE_TYPE_HIDEFRAME_ALPHA:
    case rEffect2D::LIFE_TYPE_HIDEFRAME_COLOR:
        mKeepHoldFlag = mpLifeParam->KeepHoldFlag;
        break;
    default:
        mKeepHoldFlag = 1;
        break;
    }
}

inline void cParticle2DGenerator::setVertexOfs(cParticle2D* pParticle, MtFloat2* pOfsBuff, u32 OfsNum, const MtVector4& DrawScale) {
    MtFloat2* pOldOfsArray = static_cast<MtFloat2*>(pParticle->calcOffset(mParticlePosOffset));
    MtFloat2* pCurOfsArray = pOldOfsArray;
    if (pParticle->getCurDataIndex() != 0) {
        pCurOfsArray += OfsNum;
    } else {
        pOldOfsArray += OfsNum;
    }
    f32 inpRate = mpOwner->getTimeInterpolationRate();
    for (u32 ctr = 0; ctr < OfsNum; ++ctr) {
        MtVector3 ofs = MtVector3::lerp(MtVector3(pOldOfsArray[ctr], 0.0f), MtVector3(pCurOfsArray[ctr], 0.0f), inpRate) * DrawScale;
        pOfsBuff[ctr] = MtFloat2(ofs);
    }
}

