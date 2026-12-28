// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "cParticle.h"
#include "../MT/MtColor.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtLogisticMap.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "cEffect.h"
#include "cPrim.h"
#include "cUnit.h"
#include "nEffect.h"
#include "nPrim.h"
#include "rEffectAnim.h"
#include "rEffectList.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using u32 = unsigned int;
void setMatFromAngle(MtMatrix* pMat, const MtVector3& Angle, u32 Order);
using f32 = float;
using s32 = int;
namespace nEffect { s32 calcCullingRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, f32 CameraDist, const MtVector3& CameraDir, const MtVector3& ParticleDir, s32 Transparency); }
using f32 = float;
namespace nEffect { f32 calcCullingAngleRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, const MtVector3& CameraDir, const MtVector3& ParticleDir); }

s32 nEffect::calcCullingRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, f32 CameraDist, const MtVector3& CameraDir, const MtVector3& ParticleDir, s32 Transparency) {
    f32 cullingRate = 1.0f;
    if (static_cast<s16>(CullingParam.CullingOptionFlag) & rEffectList::CULLING_OPTION_FLAG_DIST) {
        if (CameraDist <= CullingParam.CullingDistNearStart || CameraDist >= CullingParam.CullingDistFarEnd) {
            cullingRate = 0.0f;
        } else if (CameraDist < CullingParam.CullingDistNearEnd) {
            if (CullingParam.CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_NEAR_CLIP) {
                cullingRate = 0.0f;
            } else {
                cullingRate = (CameraDist - CullingParam.CullingDistNearStart) / (CullingParam.CullingDistNearEnd - CullingParam.CullingDistNearStart);
            }
        } else if (CameraDist > CullingParam.CullingDistFarStart) {
            if (static_cast<s32>(CullingParam.CullingOptionFlag << 16) < 0) {
                cullingRate = 0.0f;
            } else {
                cullingRate = 1.0f - (CameraDist - CullingParam.CullingDistFarStart) / (CullingParam.CullingDistFarEnd - CullingParam.CullingDistFarStart);
            }
        }
    }
    if (CullingParam.CullingFlag & rEffectList::CULLING_FLAG_ANGLE) {
        cullingRate *= calcCullingAngleRate(CullingParam, CameraDir, ParticleDir);
    }
    return static_cast<s32>((CullingParam.CullingRate + (1.0f - CullingParam.CullingRate) * cullingRate) * 256.0f) * Transparency >> 8;
}

f32 nEffect::calcCullingAngleRate(const rEffectList::EFL_PARAM_CULLING& CullingParam, const MtVector3& CameraDir, const MtVector3& ParticleDir) {
    MtVector3 particleDir;
    f32 length = sqrtf(ParticleDir.x * ParticleDir.x + ParticleDir.y * ParticleDir.y + ParticleDir.z * ParticleDir.z);
    particleDir.x = ParticleDir.x;
    particleDir.y = ParticleDir.y;
    particleDir.z = ParticleDir.z;
    if (1.1920929e-07f > length) {
    } else {
        length = 1.0f / length;
        particleDir.x *= length;
        particleDir.y *= length;
        particleDir.z *= length;
    }
    f32 value = particleDir.x * CameraDir.x + particleDir.y * CameraDir.y + particleDir.z * CameraDir.z;
    if (value < -1.0f) {
        value = -1.0f;
    } else if (value > 1.0f) {
        value = 1.0f;
    }
    value = acosf(value);
    f32 cullingAngleRate;
    if (value <= CullingParam.CullingAngleStart) {
        cullingAngleRate = 1.0f;
    } else if (value >= CullingParam.CullingAngleEnd) {
        cullingAngleRate = 0.0f;
    } else {
        cullingAngleRate = 1.0f - (value - CullingParam.CullingAngleStart) / (CullingParam.CullingAngleEnd - CullingParam.CullingAngleStart);
    }
    if (CullingParam.CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_BOTH_DIR) {
        value = -particleDir.y * CameraDir.y - particleDir.x * CameraDir.x - particleDir.z * CameraDir.z;
        if (value < -1.0f) {
            value = -1.0f;
        } else if (value > 1.0f) {
            value = 1.0f;
        }
        value = acosf(value);
        f32 cullingAngleRateRev;
        if (value <= CullingParam.CullingAngleStart) {
            cullingAngleRateRev = 1.0f;
        } else if (value >= CullingParam.CullingAngleEnd) {
            cullingAngleRateRev = 0.0f;
        } else {
            cullingAngleRateRev = 1.0f - (value - CullingParam.CullingAngleStart) / (CullingParam.CullingAngleEnd - CullingParam.CullingAngleStart);
        }
        if (CullingParam.CullingOptionFlag & rEffectList::CULLING_OPTION_FLAG_ANGLE_OVERLAP) {
            if (cullingAngleRate > cullingAngleRateRev) {
                cullingAngleRate = cullingAngleRateRev;
            }
        } else {
            if (cullingAngleRateRev > cullingAngleRate) {
                cullingAngleRate = cullingAngleRateRev;
            }
        }
    }
    return cullingAngleRate;
}

void cEffectChain::initChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec) {
    MtVector3 dist = Vec.normalize() * Length;
    MtVector3 vec = Vec * mAcceleration;
    MtVector3* pChainOfs = getChainOfs(DataIndex);
    MtVector3* pChainSpd = getChainSpd();
    MtVector3 ofs = MtVector3::Zero;
    u32 ctr;
    for (ctr = 0; ctr < mOfsNum; ++ctr) {
        pChainOfs[ctr] = ofs;
        pChainSpd[ctr] = MtVector3::Zero;
        ofs += dist;
    }
    ctr = pChainParam->PreUpdateLoopNum;
    if (pChainParam->OptionFlag & 0x10) {
        while (ctr--) {
            calcChainForce(pChainOfs, pChainSpd, vec, Length, ForceVec);
        }
    } else {
        while (ctr--) {
            calcChain(pChainOfs, pChainSpd, vec, Length);
        }
    }
}

void cEffectChain::calcChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec) {
    MtVector3 forceVec = ForceVec * mForceRate;
    u32 ofsMax = mOfsNum - 1;
    f32 length;
    f32 totalLength = 0.0f;
    f32 holdCoef = 0.0f;
    if (mHoldOfsNum != 0) {
        holdCoef = 1.0f / static_cast<f32>(mHoldOfsNum * mHoldOfsNum);
    }
    u32 ctr;
    for (ctr = 1; ctr < mOfsNum; ++ctr) {
        if (ctr < mHoldOfsNum) {
            f32 rate = holdCoef * static_cast<f32>(ctr * ctr);
            pSpd[ctr] = pSpd[ctr] * ((1.0f - rate) + mFrameInf * rate) + AccelerationVec;
        } else {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
        }
        MtVector3 vec = pOfs[ctr - 1] - pOfs[ctr];
        f32 dist = vec.length();
        if (dist > Length) {
            pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
        }
        pOfs[ctr] += pSpd[ctr] + forceVec * (1.0f - static_cast<f32>(ofsMax - ctr) * mForceVertexAttenuateCoef);
        vec = pOfs[ctr - 1] - pOfs[ctr];
        dist = vec.length();
        if (dist > 1.0e-8f) {
            vec *= (dist - Length) / dist;
            pOfs[ctr] += vec;
            pSpd[ctr] += vec * mVertexInf;
        }
        length = (pOfs[ctr - 1] - pOfs[ctr]).length();
        totalLength += length;
    }
    mTotalLength = totalLength;
}

void cEffectChain::calcChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length) {
    f32 length;
    f32 totalLength = 0.0f;
    f32 holdCoef = 0.0f;
    if (mHoldOfsNum != 0) {
        holdCoef = 1.0f / static_cast<f32>(mHoldOfsNum * mHoldOfsNum);
    }
    u32 ctr;
    for (ctr = 1; ctr < mOfsNum; ++ctr) {
        if (ctr < mHoldOfsNum) {
            f32 rate = holdCoef * static_cast<f32>(ctr * ctr);
            pSpd[ctr] = pSpd[ctr] * ((1.0f - rate) + mFrameInf * rate) + AccelerationVec;
        } else {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
        }
        MtVector3 vec = pOfs[ctr - 1] - pOfs[ctr];
        f32 dist = vec.length();
        if (dist > Length) {
            pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
        }
        pOfs[ctr] += pSpd[ctr];
        vec = pOfs[ctr - 1] - pOfs[ctr];
        dist = vec.length();
        if (dist > 1.0e-8f) {
            vec *= (dist - Length) / dist;
            pOfs[ctr] += vec;
            pSpd[ctr] += vec * mVertexInf;
        }
        length = (pOfs[ctr - 1] - pOfs[ctr]).length();
        totalLength += length;
    }
    mTotalLength = totalLength;
}

void cEffectChain::initBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, u32 DataIndex, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec) {
    MtVector3 dist0 = Vec0.normalize() * Length;
    MtVector3 dist1 = Vec1.normalize() * Length;
    MtVector3 vec0 = Vec0 * mAcceleration;
    MtVector3 vec1 = Vec1 * mAcceleration;
    u32 ofsMax = mOfsNum - 1;
    MtVector3* pChainOfs = getChainOfs(DataIndex);
    MtVector3* pChainSpd = getChainSpd();
    MtVector3 ofs = MtVector3::Zero;
    u32 ctr;
    for (ctr = 0; ctr < mOfsNum; ++ctr) {
        pChainOfs[ctr] = ofs;
        pChainSpd[ctr] = MtVector3::Zero;
        ofs += blendChainVector(dist0, dist1, ctr, ofsMax);
    }
    ctr = pChainParam->PreUpdateLoopNum;
    if (pChainParam->OptionFlag & 0x10) {
        while (ctr--) {
            calcBlendChainForce(pChainOfs, pChainSpd, vec0, vec1, Length, ForceVec);
        }
    } else {
        while (ctr--) {
            calcBlendChain(pChainOfs, pChainSpd, vec0, vec1, Length);
        }
    }
    mStatus |= CHAIN_STATUS_BLEND;
}

void cEffectChain::calcBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec) {
    const MtVector3 forceVec = ForceVec * mForceRate;
    const u32 ofsMax = mOfsNum - 1;
    f32 totalLength = 0.0f;
    f32 holdCoef = 0.0f;
    if (mHoldOfsNum != 0) {
        holdCoef = 1.0f / (mHoldOfsNum * mHoldOfsNum);
    }
    for (u32 ctr = 1; ctr < mOfsNum; ctr++) {
        if (ctr < mHoldOfsNum) {
            const f32 rate = holdCoef * (ctr * ctr);
            pSpd[ctr] = pSpd[ctr] * ((1.0f - rate) * 1.0f + rate * mFrameInf) + blendChainVector(AccelerationVec0, AccelerationVec1, ctr, ofsMax);
        } else {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + blendChainVector(AccelerationVec0, AccelerationVec1, ctr, ofsMax);
        }
        MtVector3 vec = pOfs[ctr - 1] - pOfs[ctr];
        f32 dist = vec.length();
        if (dist > Length) {
            pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
        }
        pOfs[ctr] += pSpd[ctr] + forceVec * (1.0f - (ofsMax - ctr) * mForceVertexAttenuateCoef);
        vec = pOfs[ctr - 1] - pOfs[ctr];
        dist = vec.length();
        if (dist > 1e-08f) {
            vec *= (dist - Length) / dist;
            pOfs[ctr] += vec;
            pSpd[ctr] += vec * mVertexInf;
        }
        totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
    }
    mTotalLength = totalLength;
}

void cEffectChain::calcBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length) {
    const u32 ofsMax = mOfsNum - 1;
    f32 totalLength = 0.0f;
    f32 holdCoef = 0.0f;
    if (mHoldOfsNum != 0) {
        holdCoef = 1.0f / (mHoldOfsNum * mHoldOfsNum);
    }
    for (u32 ctr = 1; ctr < mOfsNum; ctr++) {
        if (ctr < mHoldOfsNum) {
            const f32 rate = holdCoef * (ctr * ctr);
            pSpd[ctr] = pSpd[ctr] * ((1.0f - rate) * 1.0f + rate * mFrameInf) + blendChainVector(AccelerationVec0, AccelerationVec1, ctr, ofsMax);
        } else {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + blendChainVector(AccelerationVec0, AccelerationVec1, ctr, ofsMax);
        }
        MtVector3 vec = pOfs[ctr - 1] - pOfs[ctr];
        f32 dist = vec.length();
        if (dist > Length) {
            pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
        }
        pOfs[ctr] += pSpd[ctr];
        vec = pOfs[ctr - 1] - pOfs[ctr];
        dist = vec.length();
        if (dist > 1e-08f) {
            vec *= (dist - Length) / dist;
            pOfs[ctr] += vec;
            pSpd[ctr] += vec * mVertexInf;
        }
        totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
    }
    mTotalLength = totalLength;
}

void cEffectClothPolygon::initClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray) {
    for (u32 ctr = 0; ctr < mChainNum; ++ctr) {
        f32 posRate = ctr * mWorldPos.x;
        *getClothPolygonWorldPos(ctr) = pVecArray[0] * (1.0f - posRate) + pVecArray[1] * posRate + Pos + pVecArray[3] * fabsf(MtMath::sinT(ctr * mWorldPos.z));
    }
    mNorm = pVecArray[2];
}

__attribute__((weak)) void cEffectClothPolygon::moveClothPolygonVec(const MtVector3& Pos, MtVector3* pVecArray, bool ResetFlag) {
    DDON_STUB("cEffectClothPolygon::moveClothPolygonVec")
    /* stub */
}

void cEffectClothPolygon::initClothPolygonChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec, const MtVector3& ForceVec) {
    MtVector3 dist = Vec.normalize() * Length;
    MtVector3 vec = Vec * mAcceleration;
    MtVector3 ofs;
    MtVector3* pChainOfs;
    MtVector3* pChainSpd;
    u32 chainNo;
    u32 ctr;
    for (chainNo = 0; chainNo < mChainNum; chainNo++) {
        pChainOfs = getClothPolygonOfs(chainNo);
        pChainSpd = getClothPolygonSpd(chainNo);
        ofs = MtVector3::Zero;
        for (ctr = 0; ctr < mOfsNum; ctr++) {
            pChainOfs[ctr] = ofs;
            pChainSpd[ctr] = MtVector3::Zero;
            ofs += dist;
        }
    }
    ctr = pChainParam->PreUpdateLoopNum;
    if (pChainParam->OptionFlag & rEffectList::CHAIN_OPTION_FLAG_FORCE_BLEND) {
        while (ctr--) {
            updateClothPolygonWave();
            for (chainNo = 0; chainNo < mChainNum; chainNo++) {
                pChainOfs = getClothPolygonOfs(chainNo);
                pChainSpd = getClothPolygonSpd(chainNo);
                calcClothPolygonChainForce(pChainOfs, pChainSpd, vec, Length, ForceVec, chainNo);
            }
        }
    } else {
        while (ctr--) {
            updateClothPolygonWave();
            for (chainNo = 0; chainNo < mChainNum; chainNo++) {
                pChainOfs = getClothPolygonOfs(chainNo);
                pChainSpd = getClothPolygonSpd(chainNo);
                calcClothPolygonChain(pChainOfs, pChainSpd, vec, Length, ForceVec, chainNo);
            }
        }
    }
}

void cEffectClothPolygon::updateClothPolygonWave() {
    f32 cycle;
    f32* pParam;
    u32 ctr;
    if (mWaveFlag & 1) {
        pParam = reinterpret_cast<f32*>(reinterpret_cast<u8*>(this) + mChainWaveParamOffset);
        for (ctr = mChainNum - 1; ctr > 0; ctr--) {
            pParam[ctr] = pParam[ctr - 1];
        }
        cycle = pParam[0];
        mChainWaveCycle.mAmpValue = mChainWaveCycle.mAmpValue * mChainWaveCycle.mAmpRate * (1.0f - mChainWaveCycle.mAmpValue);
        cycle += mChainWaveCycle.mAmpValue * mChainWaveSpeed.r + mChainWaveSpeed.s;
        if (cycle < 0.0f) {
            cycle = -cycle;
            cycle = 1.0f - (cycle - static_cast<f32>(static_cast<s32>(cycle)));
        } else if (cycle > 1.0f) {
            cycle -= static_cast<f32>(static_cast<s32>(cycle));
        }
        pParam[0] = cycle;
    }
    if (mWaveFlag & 2) {
        pParam = reinterpret_cast<f32*>(reinterpret_cast<u8*>(this) + mVertexWaveParamOffset);
        for (ctr = mOfsNum - 1; ctr > 0; ctr--) {
            pParam[ctr] = pParam[ctr - 1];
        }
        cycle = pParam[0];
        mVertexWaveCycle.mAmpValue = mVertexWaveCycle.mAmpValue * mVertexWaveCycle.mAmpRate * (1.0f - mVertexWaveCycle.mAmpValue);
        cycle += mVertexWaveCycle.mAmpValue * mVertexWaveSpeed.r + mVertexWaveSpeed.s;
        if (cycle < 0.0f) {
            cycle = -cycle;
            cycle = 1.0f - (cycle - static_cast<f32>(static_cast<s32>(cycle)));
        } else if (cycle > 1.0f) {
            cycle -= static_cast<f32>(static_cast<s32>(cycle));
        }
        pParam[0] = cycle;
    }
}

void cEffectClothPolygon::calcClothPolygonChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    u32 ofsMax = mOfsNum - 1;
    MtVector3 forceVec = ForceVec * mForceRate;
    f32 totalLength = 0.0f;
    f32 dist;
    MtVector3 vec;
    u32 ctr;
    if (mWaveFlag) {
        MtVector3 waveForceVec = ForceVec * (1.0f - MtMath::sinT(ChainNo * 3.14159274f * mWorldPos.x) * mWorldPos.y);
        for (ctr = 1; ctr < mOfsNum; ctr++) {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > Length) {
                pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
            }
            pOfs[ctr] += pSpd[ctr] + forceVec * (1.0f - (ofsMax - ctr) * mForceVertexAttenuateCoef) + waveForceVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > 1e-8f) {
                vec *= (dist - Length) / dist;
                pOfs[ctr] += vec;
                pSpd[ctr] += vec * mVertexInf;
            }
            totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
        }
    } else {
        for (ctr = 1; ctr < mOfsNum; ctr++) {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > Length) {
                pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
            }
            pOfs[ctr] += pSpd[ctr] + forceVec * (1.0f - (ofsMax - ctr) * mForceVertexAttenuateCoef);
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > 1e-8f) {
                vec *= (dist - Length) / dist;
                pOfs[ctr] += vec;
                pSpd[ctr] += vec * mVertexInf;
            }
            totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
        }
    }
    mTotalLength = totalLength;
}

void cEffectClothPolygon::calcClothPolygonChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    f32 totalLength = 0.0f;
    f32 dist;
    MtVector3 vec;
    u32 ctr;
    if (mWaveFlag) {
        MtVector3 waveForceVec = ForceVec * (1.0f - MtMath::sinT(ChainNo * 3.14159274f * mWorldPos.x) * mWorldPos.y);
        for (ctr = 1; ctr < mOfsNum; ctr++) {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > Length) {
                pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
            }
            pOfs[ctr] += pSpd[ctr] + waveForceVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > 1e-8f) {
                vec *= (dist - Length) / dist;
                pOfs[ctr] += vec;
                pSpd[ctr] += vec * mVertexInf;
            }
            totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
        }
    } else {
        for (ctr = 1; ctr < mOfsNum; ctr++) {
            pSpd[ctr] = pSpd[ctr] * mFrameInf + AccelerationVec;
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > Length) {
                pSpd[ctr] += vec * ((dist - Length) / dist * mVertexInf);
            }
            pOfs[ctr] += pSpd[ctr];
            vec = pOfs[ctr - 1] - pOfs[ctr];
            dist = vec.length();
            if (dist > 1e-8f) {
                vec *= (dist - Length) / dist;
                pOfs[ctr] += vec;
                pSpd[ctr] += vec * mVertexInf;
            }
            totalLength += (pOfs[ctr - 1] - pOfs[ctr]).length();
        }
    }
    mTotalLength = totalLength;
}

__attribute__((weak)) void cEffectClothPolygon::initClothPolygonBlendChain(rEffectList::EFL_PARAM_CHAIN* pChainParam, f32 Length, const MtVector3& Vec0, const MtVector3& Vec1, const MtVector3& ForceVec) {
    DDON_STUB("cEffectClothPolygon::initClothPolygonBlendChain")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonBlendChainForce(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonBlendChainForce")
    /* stub */
}

__attribute__((weak)) void cEffectClothPolygon::calcClothPolygonBlendChain(MtVector3* pOfs, MtVector3* pSpd, const MtVector3& AccelerationVec0, const MtVector3& AccelerationVec1, f32 Length, const MtVector3& ForceVec, u32 ChainNo) {
    DDON_STUB("cEffectClothPolygon::calcClothPolygonBlendChain")
    /* stub */
}

void cEffectClothPolygon::applyClothPolygonWorldOffset(const MtVector3& Offset) {
    for (u32 ctr = 0; ctr < mChainNum; ctr++) {
        *getClothPolygonWorldPos(ctr) += Offset;
    }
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

void cBillboard::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
    mParam[0].w = mParam[1].w = Param.mPatNoRate;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    setAnimEnableFlag(true);
}

bool cPolyline::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mTexScrollWorkOffset = 0;
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
        return false;
    }
    mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
    mPatNoRate[0] = mPatNoRate[1] = 0.0f;
    mPatNoKeyframeRate = 0.0f;
    setAnimEnableFlag(false);
    return true;
}

bool cPolygon::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    if (Param.mAnimFlag & rEffectAnim::ANIM_FLAG_HFLIP) {
        if (Param.mAnimFlag & rEffectAnim::ANIM_FLAG_VFLIP) {
            mTangentCoef = -1.0f;
            mBinormalFlag = 0;
            mTangentFlag = 1;
        } else {
            mTangentCoef = -1.0f;
            mBinormalFlag = 1;
            mTangentFlag = 1;
        }
    } else {
        if (Param.mAnimFlag & rEffectAnim::ANIM_FLAG_VFLIP) {
            mTangentCoef = 1.0f;
            mBinormalFlag = 1;
            mTangentFlag = 0;
        } else {
            mTangentCoef = 1.0f;
            mBinormalFlag = 0;
            mTangentFlag = 0;
        }
    }
    mTexScrollWorkOffset = 0;
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
        return false;
    }
    mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
    mPatNoRate[0] = mPatNoRate[1] = 0.0f;
    mPatNoKeyframeRate = 0.0f;
    setAnimEnableFlag(false);
    return true;
}

__attribute__((weak)) void cPolygon::drawClothPolygon(cPrim* pPrim, MtVector3* pPosBuff, rEffectAnim::SEQ_PAT* pSeqPat, const cClothPolygonDrawParam& DrawParam) {
    DDON_STUB("cPolygon::drawClothPolygon")
    /* stub */
}

__attribute__((weak)) void cGridNormal::calc() {
    DDON_STUB("cGridNormal::calc")
    /* stub */
}

void cTexline::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
    } else {
        mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
        mPatNoRate[0] = mPatNoRate[1] = 0.0f;
        mPatNoKeyframeRate = 0.0f;
        setAnimEnableFlag(false);
    }
}

bool cModelParticle::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param, u32 PatAnimFlag) {
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
        mPatAnimFlag = PatAnimFlag;
        return false;
    }
    mAnim.init(nullptr, 0, 0.0f, 0, 0.0f);
    mPatNoRate[0] = mPatNoRate[1] = 0.0f;
    mPatNoKeyframeRate = 0.0f;
    setAnimEnableFlag(false);
    mPatAnimFlag = 0;
    return true;
}

__attribute__((weak)) void cModelParticle::interpolateModelTexUVOffset(cPrim::UVOffset* pOffset, rEffectAnim* pAnim, f32 InpRate) {
    DDON_STUB("cModelParticle::interpolateModelTexUVOffset")
    /* stub */
}

bool cPrimModel::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mTexScrollWorkOffset = 0;
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
        return false;
    }
    mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
    mPatNoRate[0] = mPatNoRate[1] = 0.0f;
    mPatNoKeyframeRate = 0.0f;
    setAnimEnableFlag(false);
    return true;
}

void cMassBillboard::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
    mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
    initPatNoKeyframeRate(Param.mKeyframeRate);
    setAnimEnableFlag(true);
}

void cFilterParticle::initRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    mParam[0].x = mParam[1].x = pRadialBlurFilterParam->StartZ;
    mParam[0].y = mParam[1].y = pRadialBlurFilterParam->EndZ;
    mParam[0].w = mParam[1].w = 0.0f;
    mParam[0].z = mParam[1].z = 0.0f;
    mLifeRate[0] = mLifeRate[1] = LifeRate;
    f32 t0 = pRadialBlurFilterParam->BlurWidth;
    if ((pRadialBlurFilterParam->FilterOptionFlag & 4) != 0) {
        t0 *= LifeRate;
    }
    mParam[0].z = mParam[1].z = t0;
    mColor[0] = mColor[1] = calcRadialBlurFilterColor(pRadialBlurFilterParam, LifeRate);
}

MtVector4 cFilterParticle::calcRadialBlurFilterColor(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    MtVector4 filterColor = calcFilterColor(pRadialBlurFilterParam->FilterColor);
    MtVector3 vec = filterColor;
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (vec[ctr] > intensity) {
            intensity = vec[ctr];
        }
    }
    if (intensity > 1.0f) {
        vec *= 1.0f / intensity;
    }
    if (pRadialBlurFilterParam->FilterOptionFlag & rEffectList::FILTER_OPTION_FLAG_RATE_COLOR) {
        if (pRadialBlurFilterParam->BlendStateType == 0) {
            vec.x = 1.0f - (1.0f - vec.x) * LifeRate;
            vec.y = 1.0f - (1.0f - vec.y) * LifeRate;
            vec.z = 1.0f - (1.0f - vec.z) * LifeRate;
        } else {
            vec *= LifeRate;
        }
        intensity = (intensity - 1.0f) * LifeRate + 1.0f;
    }
    return MtVector4(intensity * vec.x, intensity * vec.y, intensity * vec.z, (pRadialBlurFilterParam->FilterOptionFlag & rEffectList::FILTER_OPTION_FLAG_RATE_ALPHA) ? filterColor.w * LifeRate : filterColor.w);
}

void cFilterParticle::initColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    mParam[0].x = mParam[1].x = pColorCorrectFilterParam->StartZ;
    mParam[0].y = mParam[1].y = pColorCorrectFilterParam->EndZ;
    mParam[0].w = mParam[1].w = 0.0f;
    mParam[0].z = mParam[1].z = 0.0f;
    mLifeRate[0] = mLifeRate[1] = LifeRate;
    mColor[0] = mColor[1] = calcColorCorrectFilterColor(pColorCorrectFilterParam, LifeRate);
}

MtVector4 cFilterParticle::calcColorCorrectFilterColor(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    if (pColorCorrectFilterParam->CCFColorCorrectType == 0) {
        return MtVector4(0.5f, 0.5f, 0.5f, 0.0f);
    }
    MtVector3 vec = calcFilterColor(pColorCorrectFilterParam->Factor);
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (vec[ctr] > intensity) {
            intensity = vec[ctr];
        }
    }
    if (intensity > 1.0f) {
        vec *= 1.0f / intensity;
    }
    switch (pColorCorrectFilterParam->CCFColorCorrectType) {
    case 2:
    case 3:
    case 4:
    case 5:
        vec = (vec - MtVector3(0.5f, 0.5f, 0.5f)) * LifeRate + MtVector3(0.5f, 0.5f, 0.5f);
        break;
    case 8:
    case 9:
        vec = MtVector3::One + (vec - MtVector3::One) * LifeRate;
        break;
    default:
        vec *= LifeRate;
        break;
    }
    intensity = (intensity - 1.0f) * LifeRate + 1.0f;
    return MtVector4(intensity * vec.x, intensity * vec.y, intensity * vec.z, 0.0f);
}

void cFilterParticle::initGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate) {
    initFilterCommon(pGodRaysFilterParam, LifeRate);
    mColor[0] = mColor[1] = calcGodRaysFilterColor(pGodRaysFilterParam, LifeRate);
}

void cFilterParticle::initBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate) {
    initFilterCommon(pBloomFilterParam, LifeRate);
    mColor[0] = mColor[1] = calcBloomFilterColor(pBloomFilterParam, LifeRate);
}

void cFilterParticle::moveRadialBlurFilter(rEffectList::EFL_PARTICLE_RADIAL_BLUR_FILTER* pRadialBlurFilterParam, f32 LifeRate) {
    moveFilterCommon(pRadialBlurFilterParam, LifeRate);
    if (pRadialBlurFilterParam->FilterOptionFlag & rEffectList::FILTER_OPTION_FLAG_RATE_WIDTH) {
        mParam[getCurDataIndex()].z = pRadialBlurFilterParam->BlurWidth * LifeRate;
    }
    mColor[getCurDataIndex()] = calcRadialBlurFilterColor(pRadialBlurFilterParam, LifeRate);
}

void cFilterParticle::moveColorCorrectFilter(rEffectList::EFL_PARTICLE_COLOR_CORRECT_FILTER* pColorCorrectFilterParam, f32 LifeRate) {
    moveFilterCommon(pColorCorrectFilterParam, LifeRate);
    mColor[getCurDataIndex()] = calcColorCorrectFilterColor(pColorCorrectFilterParam, LifeRate);
}

void cFilterParticle::moveGodRaysFilter(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate) {
    moveFilterCommon(pGodRaysFilterParam, LifeRate);
    mColor[getCurDataIndex()] = calcGodRaysFilterColor(pGodRaysFilterParam, LifeRate);
}

void cFilterParticle::moveBloomFilter(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate) {
    moveFilterCommon(pBloomFilterParam, LifeRate);
    mColor[getCurDataIndex()] = calcBloomFilterColor(pBloomFilterParam, LifeRate);
}

void cLightParticle::initLight(rEffectList::EFL_PARTICLE_LIGHT* pLightParam) {
    mLightType = pLightParam->LightType;
    const u32 attr = pLightParam->LightAttribute;
    if ((attr & rEffectList::LIGHT_ATTR_SIMPLE) != 0) {
        mLightAttribute = 72;
        mLightBalance = 1.0f;
        mLightMode = 1;
    } else {
        if ((attr & rEffectList::LIGHT_ATTR_SH) != 0) {
            mLightAttribute = 66;
        } else {
            mLightAttribute = 72;
        }
        mLightBalance = 0.0f;
        mLightMode = 0;
    }
}

void cPolygonStrip::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
    } else {
        mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
        mPatNoRate[0] = mPatNoRate[1] = 0.0f;
        mPatNoKeyframeRate = 0.0f;
        setAnimEnableFlag(false);
    }
}

void cBillboardStrip::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
    mParam[0].w = mParam[1].w = Param.mPatNoRate;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    setAnimEnableFlag(true);
}

__attribute__((weak)) void cBillboardStrip::draw(cPrim* pPrim, MtVector3* pPos, u32 VertexNum, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam) {
    DDON_STUB("cBillboardStrip::draw")
    /* stub */
}

void cSizeBillboard::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
    mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    setAnimEnableFlag(true);
}

void cLightShaft::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
    mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
    mPatNoKeyframeRate = Param.mKeyframeRate;
    setAnimEnableFlag(true);
}

void cTrail::initAnim(rEffectAnim* pAnim, const cParticleAnimParam& Param) {
    mTexScrollWorkOffset = 0;
    if (pAnim != nullptr) {
        mAnim.init(pAnim, Param.mSeqNo, Param.mPatNoRate, Param.mAnimFlag, Param.mPatSpeed);
        mPatNoRate[0] = mPatNoRate[1] = Param.mPatNoRate;
        mPatNoKeyframeRate = Param.mKeyframeRate;
        setAnimEnableFlag(true);
    } else {
        mAnim.init(nullptr, 0, 0.0f, Param.mAnimFlag, 0.0f);
        mPatNoRate[0] = mPatNoRate[1] = 0.0f;
        mPatNoKeyframeRate = 0.0f;
        setAnimEnableFlag(false);
    }
}

MtRangeU16 cTrail::calcVertexFrameRange(u32 VertexNum, u32 DivNum) const {
    u32 timer = mSamplingTimer;
    u32 interval = mSamplingInterval;
    u32 latestOfsIndex = timer / interval + 1;
    u32 oldestOfsIndex = latestOfsIndex < mTrailMaxOfsNum ? 0 : latestOfsIndex - mTrailMaxOfsNum + 1;
    u32 oldestTimer = timer - oldestOfsIndex * interval;
    u32 currentOfsNum = latestOfsIndex - oldestOfsIndex;
    u32 latestVertexNum = currentOfsNum + currentOfsNum * DivNum + 1;
    u32 frameMax = oldestTimer;
    u32 frameMin = oldestTimer * (latestVertexNum - VertexNum) / latestVertexNum;
    if (frameMax < frameMin) {
        frameMin = 0;
    }
    return MtRangeU16(frameMin, frameMax);
}

MtVector3 cParticleMoveSpin::getCirclePos(const MtVector3& Scale, u32 RotOrder) const {
    MtVector3 ofs(MtVector3::Zero);
    ofs.x = mCircleRadius * MtMath::sinT(mCircleAngle);
    ofs.z = mCircleRadius * MtMath::cosT(mCircleAngle);
    ofs.x *= Scale.x;
    ofs.y *= Scale.y;
    ofs.z *= Scale.z;
    MtMatrix mat;
    ::setMatFromAngle(&mat, mCircleRot, RotOrder);
    return MtVector3(ofs.transform(mat)) + mCircleCenterPos;
}

MtVector3 cParticleMoveSpin::getCirclePos(const MtVector3& Scale, u32 RotOrder, u32 RotAxisType) const {
    // workaround
    auto getAxisVector = [](u32 AxisType) -> MtVector3 {
        switch (AxisType) {
        case 0:
            return MtVector3::AxisX;
        case 1:
            return MtVector3(-1.0f, 0.0f, 0.0f);
        case 2:
            return MtVector3::AxisY;
        case 3:
            return MtVector3(0.0f, -1.0f, 0.0f);
        case 4:
        case 6:
            return MtVector3::AxisZ;
        case 5:
            return MtVector3(0.0f, 0.0f, -1.0f);
        }
        return MtVector3::Zero;
    };
    MtVector3 ofs = MtVector3::Zero;
    ofs.x = mCircleRadius * MtMath::sinT(mCircleAngle);
    ofs.z = mCircleRadius * MtMath::cosT(mCircleAngle);
    ofs *= Scale;
    MtMatrix lmat;
    ::setMatFromAngle(&lmat, mCircleRot, RotOrder);
    MtQuaternion quat;
    quat.setRotationArc(getAxisVector(RotAxisType), mCurDir.normalize());
    MtMatrix wmat;
    wmat.setRotateQuaternion(quat);
    wmat = lmat * wmat;
    return MtVector3(ofs.transform(wmat)) + mCircleCenterPos;
}

u32 cClothVertex::getParamBuffSize(u32 ClothType, u32 VertexNum) {
    u32 size;
    switch (ClothType) {
    case 0:
        size = VertexNum * 32;
        break;
    case 1:
        size = VertexNum * 16;
        break;
    case 2:
        size = VertexNum * 32;
        break;
    default:
        size = VertexNum * 16;
        break;
    }
    return size;
}

void cClothVertex::init(u8* pParamBuff, u32 ClothType, u32 VertexNum) {
    mClothType = ClothType;
    mVertexNum = VertexNum;
    mPos = reinterpret_cast<MtVector3*>(pParamBuff);
}

void cClothVertex::initClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    initClothChainVertexCommon(pClothChain, Pos0, Pos1, Scale, DataIndex, InpRate);
    u32 ctr = pClothChain->mPreUpdateLoopNum;
    while (ctr--) {
        updateClothChainVertex(pClothChain, Pos0, Pos1, Scale, DataIndex, InpRate, 1.0f);
    }
}

void cClothVertex::initClothChainVertexCommon(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    MtVector3* speed = mPos + mVertexNum;
    f32 acceleration = pClothChain->mAcceleration;
    u32 vertexMax = mVertexNum - 1;
    MtVector3 ordAcc;
    MtVector3 revAcc;
    MtVector3 spos;
    MtVector3 epos;
    if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_REV) {
        if (pClothChain->mStatus & cEffectChain::CHAIN_STATUS_CONSTRAIN_ORD) {
            ordAcc = MtVector3::lerp(pClothChain->mDir[0][DataIndex ^ 1], pClothChain->mDir[0][DataIndex], InpRate) * acceleration;
            revAcc = MtVector3::lerp(pClothChain->mDir[1][DataIndex ^ 1], pClothChain->mDir[1][DataIndex], InpRate) * acceleration;
            mPos[0] = Pos0;
            spos = mPos[0];
            mPos[vertexMax] = Pos1;
            epos = mPos[vertexMax];
            speed[0] = speed[vertexMax] = MtVector3::Zero;
        } else {
            revAcc = MtVector3::lerp(pClothChain->mDir[1][DataIndex ^ 1], pClothChain->mDir[1][DataIndex], InpRate) * acceleration;
            mPos[vertexMax] = Pos1;
            epos = mPos[vertexMax];
            speed[vertexMax] = MtVector3::Zero;
            mPos[0] = spos = epos + revAcc.normalize() * (Scale * ((pClothChain->mLength[DataIndex] - pClothChain->mLength[DataIndex ^ 1]) * InpRate + pClothChain->mLength[DataIndex ^ 1]));
            speed[0] = revAcc;
            ordAcc = revAcc;
        }
    } else {
        ordAcc = MtVector3::lerp(pClothChain->mDir[0][DataIndex ^ 1], pClothChain->mDir[0][DataIndex], InpRate) * acceleration;
        mPos[0] = Pos0;
        spos = mPos[0];
        speed[0] = MtVector3::Zero;
        mPos[vertexMax] = epos = spos + ordAcc.normalize() * (Scale * ((pClothChain->mLength[DataIndex] - pClothChain->mLength[DataIndex ^ 1]) * InpRate + pClothChain->mLength[DataIndex ^ 1]));
        speed[vertexMax] = ordAcc;
        revAcc = ordAcc;
    }
    f32 rate;
    f32 coef = 1.0f / vertexMax;
    for (u32 ctr = 1; ctr < vertexMax; ctr++) {
        rate = ctr * coef;
        mPos[ctr] = spos + (epos - spos) * rate;
        speed[ctr] = ordAcc + (revAcc - ordAcc) * rate;
    }
}

__attribute__((weak)) void cClothVertex::updateClothChainVertex(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt) {
    DDON_STUB("cClothVertex::updateClothChainVertex")
    /* stub */
}

void cClothVertex::initClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, const MtVector3& ForceVec) {
    initClothChainVertexCommon(pClothChain, Pos0, Pos1, Scale, DataIndex, InpRate);
    u32 ctr = pClothChain->mPreUpdateLoopNum;
    while (ctr--) {
        updateClothChainVertexForce(pClothChain, Pos0, Pos1, Scale, DataIndex, InpRate, 1.0f, ForceVec);
    }
}

__attribute__((weak)) void cClothVertex::updateClothChainVertexForce(cClothChain* pClothChain, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate, f32 Dt, const MtVector3& ForceVec) {
    DDON_STUB("cClothVertex::updateClothChainVertexForce")
    /* stub */
}

void cClothVertex::updateClothStraightVertex(cClothStraight* pClothStraight, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    u32 vertexMax = mVertexNum - 1;
    f32 rate;
    f32 coef = 1.0f / static_cast<f32>(vertexMax);
    for (u32 ctr = 1; ctr < vertexMax; ctr++) {
        rate = coef * static_cast<f32>(ctr);
        mPos[ctr] = Pos0 + (Pos1 - Pos0) * rate;
    }
    mPos[0] = Pos0;
    mPos[vertexMax] = Pos1;
}

void cClothVertex::updateClothCurveVertex(rEffectList::EFL_PARAM_CLOTH_CURVE* pClothCurveParam, cClothCurve* pClothCurve, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    MtVector3 dir = pClothCurve->mDir[DataIndex ^ 1] * (1.0f - InpRate) + pClothCurve->mDir[DataIndex] * InpRate;
    f32 curveAmp = Scale;
    if (pClothCurveParam->CurveOptionFlag & 1) {
        curveAmp = (Pos1 - Pos0).length();
    }
    curveAmp *= pClothCurve->mCurveCoef;
    u32 vertexMax = mVertexNum - 1;
    if (pClothCurve->mCurveType == 0) {
        MtVector3 pos0 = Pos0;
        MtVector3 pos1 = (Pos0 + Pos1) * 0.5f + dir * curveAmp;
        MtVector3 pos2 = Pos1;
        MtVector3 vec0 = pos1 - pos0;
        MtVector3 vec1 = pos2 - pos1;
        MtVector3 vec2 = (pos2 - pos0) * 0.5f;
        f32 rate;
        f32 coef = 1.0f / vertexMax;
        for (u32 ctr = 1; ctr < vertexMax; ctr++) {
            rate = coef * ctr;
            if (rate < 0.5f) {
                rate *= 2.0f;
                mPos[ctr] = MtVector3::hermite(pos0, pos1, vec0, vec2, rate);
            } else {
                rate = (rate - 0.5f) * 2.0f;
                mPos[ctr] = MtVector3::hermite(pos1, pos2, vec2, vec1, rate);
            }
        }
    } else {
        f32 rate;
        f32 coef = 1.0f / vertexMax;
        for (u32 ctr = 1; ctr < vertexMax; ctr++) {
            rate = coef * ctr;
            mPos[ctr] = Pos0 + (Pos1 - Pos0) * rate + dir * (curveAmp * MtMath::sinT(rate * 3.14159274f));
        }
    }
    mPos[0] = Pos0;
    mPos[vertexMax] = Pos1;
}

__attribute__((weak)) void cClothVertex::updateClothZigzagVertex(rEffectList::EFL_PARAM_CLOTH_ZIGZAG* pClothZigzagParam, cClothZigzag* pClothZigzag, const MtVector3& Pos0, const MtVector3& Pos1, f32 Scale, u32 DataIndex, f32 InpRate) {
    DDON_STUB("cClothVertex::updateClothZigzagVertex")
    /* stub */
}

void cClothVertex::applyWorldOffset(const MtVector3& Offset) {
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

bool cBillboardStrip::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    DrawParam.mColor[0] = MtColor::lerp(mColor[mOldDataIndex][0], mColor[mCurDataIndex][0], IntInpRate);
    DrawParam.mColor[1] = MtColor::lerp(mColor[mOldDataIndex][1], mColor[mCurDataIndex][1], IntInpRate);
    DrawParam.mColor[0].a = (DrawParam.mColor[0].a * Transparency) >> 8;
    s32 alpha = static_cast<s32>(DrawParam.mColor[1].a * Transparency) >> 8;
    DrawParam.mColor[1].a = alpha;
    if (DrawParam.mColor[0].a == 0 && static_cast<u8>(alpha) == 0) {
        return false;
    }
    DrawParam.mIntensity = mIntensity[mOldDataIndex] + ((static_cast<s32>(mIntensity[mCurDataIndex] - mIntensity[mOldDataIndex]) * IntInpRate) >> 8);
    DrawParam.mParam = MtVector4::lerp(mParam[mOldDataIndex], mParam[mCurDataIndex], InpRate);
    return true;
}

bool cLightShaft::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    MtColor color = MtColor::lerp(mColor[mOldDataIndex], mColor[mCurDataIndex], IntInpRate);
    s32 alpha = static_cast<s32>(color.a * Transparency) >> 8;
    color.a = alpha;
    DrawParam.mColor[0] = color;
    if (static_cast<u8>(alpha) == 0) {
        return false;
    }
    DrawParam.mIntensity = mIntensity[mOldDataIndex] + (static_cast<s32>((mIntensity[mCurDataIndex] - mIntensity[mOldDataIndex]) * IntInpRate) >> 8);
    DrawParam.mParam.x = (mScale[mCurDataIndex] - mScale[mOldDataIndex]) * InpRate + mScale[mOldDataIndex];
    DrawParam.mColor[1].rgba = 0;
    return true;
}

bool cPolygonStrip::interpolateDrawParam(cPrimDrawParam& DrawParam, s32 IntInpRate, s32 Transparency) const {
    DrawParam.mColor[0] = MtColor::lerp(mColor[mOldDataIndex][0], mColor[mCurDataIndex][0], IntInpRate);
    DrawParam.mColor[1] = MtColor::lerp(mColor[mOldDataIndex][1], mColor[mCurDataIndex][1], IntInpRate);
    DrawParam.mColor[0].a = (DrawParam.mColor[0].a * Transparency) >> 8;
    s32 alpha = static_cast<s32>(DrawParam.mColor[1].a * Transparency) >> 8;
    DrawParam.mColor[1].a = alpha;
    if (DrawParam.mColor[0].a == 0 && static_cast<u8>(alpha) == 0) {
        return false;
    }
    DrawParam.mIntensity = mIntensity[mOldDataIndex] + ((static_cast<s32>(mIntensity[mCurDataIndex] - mIntensity[mOldDataIndex]) * IntInpRate) >> 8);
    return true;
}

bool cPrimModel::interpolateDrawParam(cPrimDrawParam& DrawParam, f32 InpRate, s32 IntInpRate, s32 Transparency) const {
    DrawParam.mColor[0] = MtColor::lerp(mColor[mOldDataIndex][0], mColor[mCurDataIndex][0], IntInpRate);
    DrawParam.mColor[1] = MtColor::lerp(mColor[mOldDataIndex][1], mColor[mCurDataIndex][1], IntInpRate);
    DrawParam.mColor[0].a = (DrawParam.mColor[0].a * Transparency) >> 8;
    s32 alpha = static_cast<s32>(DrawParam.mColor[1].a * Transparency) >> 8;
    DrawParam.mColor[1].a = alpha;
    if (DrawParam.mColor[0].a == 0 && static_cast<u8>(alpha) == 0) {
        return false;
    }
    DrawParam.mIntensity = mIntensity[mOldDataIndex] + ((static_cast<s32>(mIntensity[mCurDataIndex] - mIntensity[mOldDataIndex]) * IntInpRate) >> 8);
    DrawParam.mParam = MtVector4::lerp(mParam[mOldDataIndex], mParam[mCurDataIndex], InpRate);
    return true;
}

inline MtVector4 cFilterParticle::calcBloomFilterColor(rEffectList::EFL_PARTICLE_BLOOM_FILTER* pBloomFilterParam, f32 LifeRate) {
    MtVector4 filterColor = calcFilterColor(pBloomFilterParam->FilterColor);
    MtVector3 vec = filterColor;
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (vec[ctr] > intensity) {
            intensity = vec[ctr];
        }
    }
    if (intensity > 1.0f) {
        vec *= 1.0f / intensity;
    }
    vec *= LifeRate;
    intensity = (intensity - 1.0f) * LifeRate + 1.0f;
    return MtVector4(intensity, intensity, intensity, LifeRate) * MtVector4(vec.x, vec.y, vec.z, filterColor.w);
}

inline MtVector4 cFilterParticle::calcGodRaysFilterColor(rEffectList::EFL_PARTICLE_GOD_RAYS_FILTER* pGodRaysFilterParam, f32 LifeRate) {
    MtVector4 filterColor = calcFilterColor(pGodRaysFilterParam->FilterColor);
    MtVector3 vec = filterColor;
    f32 intensity = 1.0f;
    for (u32 ctr = 0; ctr < 3; ctr++) {
        if (vec[ctr] > intensity) {
            intensity = vec[ctr];
        }
    }
    if (intensity > 1.0f) {
        vec *= 1.0f / intensity;
    }
    vec *= LifeRate;
    intensity = (intensity - 1.0f) * LifeRate + 1.0f;
    return MtVector4(intensity, intensity, intensity, LifeRate) * MtVector4(vec.x, vec.y, vec.z, filterColor.w);
}

inline void cFilterParticle::initFilterCommon(rEffectList::EFL_PARTICLE_FILTER* pFilterParam, f32 LifeRate) {
    mParam[0].x = mParam[1].x = pFilterParam->StartZ;
    mParam[0].y = mParam[1].y = pFilterParam->EndZ;
    mParam[0].w = mParam[1].w = 0.0f;
    mParam[0].z = mParam[1].z = 0.0f;
    mLifeRate[0] = mLifeRate[1] = LifeRate;
}

inline void cFilterParticle::moveFilterCommon(rEffectList::EFL_PARTICLE_FILTER* pFilterParam, f32 LifeRate) {
    if (pFilterParam->DistZAddFlag) {
        f32 t0 = mParam[getOldDataIndex()].x;
        f32 t1 = mParam[getOldDataIndex()].y;
        t0 += pFilterParam->StartZAdd;
        t0 = 0.0f > t0 ? 0.0f : t0;
        t1 += pFilterParam->EndZAdd;
        t1 = t0 > t1 ? t0 : t1;
        mParam[getCurDataIndex()].x = t0;
        mParam[getCurDataIndex()].y = t1;
    }
    mLifeRate[getCurDataIndex()] = LifeRate;
}

