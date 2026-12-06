// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cParticle.h"
#include "../MT/MtColor.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtLogisticMap.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cPrim.h"
#include "cUnit.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cBillboard::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    // Approximate from the ELF
    unsigned long j0;
    const f32 t0 = Param.mPatNoRate;
    const f32 t1 = Param.mPatSpeed;
    const unsigned short t2 = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&Param) + 0);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = (static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul);
    if (pAnim != nullptr) {
        unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pAnim) + 120);
        j0 = static_cast<unsigned long>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((static_cast<unsigned long>(Param.mSeqNo) * 32) + t4) + 4)) & 0xFFFFu) * 0u) | (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul);
    } else {
        j0 = (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul) | 0x100000000ul;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = (((j0 >> 32) * 0x1000000000000ul) - 0x1000000000000ul) | (j0 & 0xFFFFFFFFFFFFul);
    mAnim.mPatNoRate = t0;
    mAnim.mPatSpeed = t1 - (static_cast<float>(static_cast<unsigned short>(j0 >> 32)) * static_cast<float>(static_cast<int>(t1 / static_cast<float>(static_cast<unsigned short>(j0 >> 32)))));
    const f32 t5 = Param.mPatNoRate;
    mParam[1].w = t5;
    mParam[0].w = mParam[1].w;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    mAnimEnableFlag = 1;
}

void cBillboardStrip::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    // Approximate from the ELF
    unsigned long j0;
    const f32 t0 = Param.mPatNoRate;
    const f32 t1 = Param.mPatSpeed;
    const unsigned short t2 = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&Param) + 0);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 152);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 152) = (static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul);
    if (pAnim != nullptr) {
        unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pAnim) + 120);
        j0 = static_cast<unsigned long>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((static_cast<unsigned long>(Param.mSeqNo) * 32) + t4) + 4)) & 0xFFFFu) * 0u) | (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul);
    } else {
        j0 = (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul) | 0x100000000ul;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 152) = (((j0 >> 32) * 0x1000000000000ul) - 0x1000000000000ul) | (j0 & 0xFFFFFFFFFFFFul);
    mAnim.mPatNoRate = t0;
    mAnim.mPatSpeed = t1 - (static_cast<float>(static_cast<unsigned short>(j0 >> 32)) * static_cast<float>(static_cast<int>(t1 / static_cast<float>(static_cast<unsigned short>(j0 >> 32)))));
    const f32 t5 = Param.mPatNoRate;
    mParam[1].w = t5;
    mParam[0].w = mParam[1].w;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    mAnimEnableFlag = 1;
}

__attribute__((weak)) bool cBillboardStrip::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    DDON_STUB("cBillboardStrip::interpolateDrawParam")
    return {};
}

__attribute__((weak)) void cBillboardStrip::draw(cPrim* pPrim, MtVector3* pPos, u32 VertexNum, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cBillboardStrip::draw")
    /* stub */
}

u32 cClothVertex::getParamBuffSize(u32 ClothType, u32 VertexNum) {
    // Approximate from the ELF
    if (ClothType != 2) {
        if (ClothType != 1) {
            if (ClothType == 0) {
                return VertexNum * 32u;
            }
        }
        return VertexNum * 16u;
    } else {
        return VertexNum * 32u;
    }
}

__attribute__((weak)) void cClothVertex::init(u8* pParamBuff, u32 ClothType, u32 VertexNum) {
    DDON_STUB("cClothVertex::init")
    /* stub */
}

__attribute__((weak)) void cClothVertex::initClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::initClothChainVertex")
    /* stub */
}

__attribute__((weak)) void cClothVertex::initClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, const MtVector3& ForceVec) {
    DDON_STUB("cClothVertex::initClothChainVertexForce")
    /* stub */
}

__attribute__((weak)) void cClothVertex::updateClothStraightVertex(cClothStraight* pClothStraight, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::updateClothStraightVertex")
    /* stub */
}

__attribute__((weak)) void cClothVertex::updateClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt) {
    DDON_STUB("cClothVertex::updateClothChainVertex")
    /* stub */
}

__attribute__((weak)) void cClothVertex::updateClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt, const MtVector3& ForceVec) {
    DDON_STUB("cClothVertex::updateClothChainVertexForce")
    /* stub */
}

__attribute__((weak)) void cClothVertex::updateClothCurveVertex(rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam, cClothCurve* pClothCurve, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::updateClothCurveVertex")
    /* stub */
}

__attribute__((weak)) void cClothVertex::updateClothZigzagVertex(rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam, cClothZigzag* pClothZigzag, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::updateClothZigzagVertex")
    /* stub */
}

void cClothVertex::applyWorldOffset(const MtVector3& Offset) {
    // Approximate from the ELF
    if (mVertexNum != 0) {
        MtVector3* v0_0 = mPos;
        for (unsigned int i0_1 = 0;;) {
            v0_0[i0_1].x = Offset.x + v0_0[i0_1].x;
            v0_0[i0_1].y = Offset.y + v0_0[i0_1].y;
            v0_0[i0_1].z = Offset.z + v0_0[i0_1].z;
            if ((i0_1 + 1u) < mVertexNum) {
                i0_1 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void cClothVertex::initClothChainVertexCommon(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::initClothChainVertexCommon")
    /* stub */
}

__attribute__((weak)) void cEffectChain::initChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec) {
    DDON_STUB("cEffectChain::initChain")
    /* stub */
}

__attribute__((weak)) void cEffectChain::initBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec) {
    DDON_STUB("cEffectChain::initBlendChain")
    /* stub */
}

__attribute__((weak)) void cEffectChain::calcChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length) {
    DDON_STUB("cEffectChain::calcChain")
    /* stub */
}

__attribute__((weak)) void cEffectChain::calcChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec) {
    DDON_STUB("cEffectChain::calcChainForce")
    /* stub */
}

__attribute__((weak)) void cEffectChain::calcBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length) {
    DDON_STUB("cEffectChain::calcBlendChain")
    /* stub */
}

__attribute__((weak)) void cEffectChain::calcBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec) {
    DDON_STUB("cEffectChain::calcBlendChainForce")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::initClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray) {
    DDON_STUB("cEffectClothPolygon::initClothPolygonVec")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::moveClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray, bool ResetFlag) {
    DDON_STUB("cEffectClothPolygon::moveClothPolygonVec")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::initClothPolygonChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec) {
    DDON_STUB("cEffectClothPolygon::initClothPolygonChain")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::initClothPolygonBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec) {
    DDON_STUB("cEffectClothPolygon::initClothPolygonBlendChain")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonChain")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonChainForce")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonBlendChain")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonBlendChainForce")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::updateClothPolygonWave() {
    DDON_STUB("cEffectClothPolygon::updateClothPolygonWave")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::applyClothPolygonWorldOffset(const MtVector3& Offset) {
    DDON_STUB("cEffectClothPolygon::applyClothPolygonWorldOffset")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::initRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::initRadialBlurFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::initColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::initColorCorrectFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::initGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::initGodRaysFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::initBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::initBloomFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::moveRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::moveRadialBlurFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::moveColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::moveColorCorrectFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::moveGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::moveGodRaysFilter")
    /* stub */
}

__attribute__((weak)) void cFilterParticle::moveBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::moveBloomFilter")
    /* stub */
}

__attribute__((weak)) MtVector4 cFilterParticle::calcRadialBlurFilterColor(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::calcRadialBlurFilterColor")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector4 cFilterParticle::calcColorCorrectFilterColor(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    DDON_STUB("cFilterParticle::calcColorCorrectFilterColor")
    __builtin_unreachable();
}

__attribute__((weak)) void cLightParticle::initLight(rEffectList::EFL_PARTICLE_LIGHT* pLightParam) {
    DDON_STUB("cLightParticle::initLight")
    /* stub */
}

void cLightShaft::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    // Approximate from the ELF
    unsigned long j0;
    const f32 t0 = Param.mPatNoRate;
    const f32 t1 = Param.mPatSpeed;
    const unsigned short t2 = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&Param) + 0);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 208);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 208) = (static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul);
    if (pAnim != nullptr) {
        unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pAnim) + 120);
        j0 = static_cast<unsigned long>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((static_cast<unsigned long>(Param.mSeqNo) * 32) + t4) + 4)) & 0xFFFFu) * 0u) | (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul);
    } else {
        j0 = (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul) | 0x100000000ul;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 208) = (((j0 >> 32) * 0x1000000000000ul) - 0x1000000000000ul) | (j0 & 0xFFFFFFFFFFFFul);
    mAnim.mPatNoRate = t0;
    mAnim.mPatSpeed = t1 - (static_cast<float>(static_cast<unsigned short>(j0 >> 32)) * static_cast<float>(static_cast<int>(t1 / static_cast<float>(static_cast<unsigned short>(j0 >> 32)))));
    const f32 t5 = Param.mPatNoRate;
    mPatNoRate[1] = t5;
    mPatNoRate[0] = mPatNoRate[1];
    mPatNoKeyframeRate = Param.mKeyframeRate;
    mAnimEnableFlag = 1;
}

__attribute__((weak)) bool cLightShaft::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    DDON_STUB("cLightShaft::interpolateDrawParam")
    return {};
}

__attribute__((weak)) bool cModelParticle::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param, u32 PatAnimFlag) {
    DDON_STUB("cModelParticle::initAnim")
    return {};
}

__attribute__((weak)) void cModelParticle::interpolateModelTexUVOffset(cPrim::UVOffset* pOffset, rEffectAnim* pAnim, f32 InpRate) {
    DDON_STUB("cModelParticle::interpolateModelTexUVOffset")
    /* stub */
}

bool cParticle::updateSynchroEnable() {
    if (mpSynchroUnit != nullptr) {
        if ((mpSynchroUnit->mBeFlag - 1u) > 1u) {
            mpSynchroUnit = nullptr;
            return false;
        } else {
            return true;
        }
    } else {
        return false;
    }
}

void cParticle::kill() {
    mEnableFlag = 0;
    if (mpSynchroUnit == nullptr) {
        return;
    }
    if ((mpSynchroUnit->mBeFlag - 1u) <= 1u) {
        mpSynchroUnit->kill();
        mpSynchroUnit = nullptr;
    }
}

__attribute__((weak)) MtVector3 cParticleMoveSpin::getCirclePos(const MtVector3& Scale, u32 RotOrder) const {
    DDON_STUB("cParticleMoveSpin::getCirclePos")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 cParticleMoveSpin::getCirclePos(const MtVector3& Scale, u32 RotOrder, u32 RotAxisType) const {
    DDON_STUB("cParticleMoveSpin::getCirclePos")
    __builtin_unreachable();
}

__attribute__((weak)) bool cPolygon::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cPolygon::initAnim")
    return {};
}

__attribute__((weak)) void cPolygon::drawClothPolygon(cPrim* pPrim, MtVector3* pPosBuff, rEffectAnim::SEQ_PAT* pSeqPat, const cClothPolygonDrawParam& DrawParam) {
    DDON_STUB("cPolygon::drawClothPolygon")
    /* stub */
}

__attribute__((weak)) void cPolygonStrip::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cPolygonStrip::initAnim")
    /* stub */
}

__attribute__((weak)) bool cPolygonStrip::interpolateDrawParam(cPrimDrawParam& DrawParam, s32 IntInpRate, s32 Transparency) const {
    DDON_STUB("cPolygonStrip::interpolateDrawParam")
    return {};
}

__attribute__((weak)) bool cPolyline::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cPolyline::initAnim")
    return {};
}

__attribute__((weak)) bool cPrimModel::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cPrimModel::initAnim")
    return {};
}

__attribute__((weak)) bool cPrimModel::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    DDON_STUB("cPrimModel::interpolateDrawParam")
    return {};
}

void cSizeBillboard::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    // Approximate from the ELF
    unsigned long j0;
    const f32 t0 = Param.mPatNoRate;
    const f32 t1 = Param.mPatSpeed;
    const unsigned short t2 = *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(&Param) + 0);
    unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120);
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = (static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul);
    if (pAnim != nullptr) {
        unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pAnim) + 120);
        j0 = static_cast<unsigned long>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>((static_cast<unsigned long>(Param.mSeqNo) * 32) + t4) + 4)) & 0xFFFFu) * 0u) | (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul);
    } else {
        j0 = (((static_cast<unsigned long>(t2) | static_cast<unsigned long>((Param.mSeqNo & 0xFFFFu) * 0x10000u)) | (t3 & 0xFFFFFFFF00000000ul)) & 0xFFFF0000FFFFFFFFul) | 0x100000000ul;
    }
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = (((j0 >> 32) * 0x1000000000000ul) - 0x1000000000000ul) | (j0 & 0xFFFFFFFFFFFFul);
    mAnim.mPatNoRate = t0;
    mAnim.mPatSpeed = t1 - (static_cast<float>(static_cast<unsigned short>(j0 >> 32)) * static_cast<float>(static_cast<int>(t1 / static_cast<float>(static_cast<unsigned short>(j0 >> 32)))));
    const f32 t5 = Param.mPatNoRate;
    mPatNoRate[1] = t5;
    mPatNoRate[0] = mPatNoRate[1];
    mPatNoKeyframeRate = Param.mKeyframeRate;
    mAnimEnableFlag = 1;
}

__attribute__((weak)) void cTexline::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cTexline::initAnim")
    /* stub */
}

__attribute__((weak)) void cTrail::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    DDON_STUB("cTrail::initAnim")
    /* stub */
}

__attribute__((weak)) MtRangeU16 cTrail::calcVertexFrameRange(u32 VertexNum, u32 DivNum) const {
    DDON_STUB("cTrail::calcVertexFrameRange")
    __builtin_unreachable();
}

