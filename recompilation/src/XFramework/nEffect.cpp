// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include "nEffect.h"
#include "../MT/MtColor.h"
#include "../MT/MtMath.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtSpline.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate); }
using f32 = float;
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { f32 calcKeyframeF32(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, f32 Rate); }
using u32 = unsigned int;
namespace nEffect { u32 calcKeyframeU32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Random); }
using u32 = unsigned int;
namespace nEffect { u32 convertDrawPass(u32 EntryType); }
using u32 = unsigned int;
namespace nEffect { void calcFixViewInvMat(MtMatrix* pViewInvMat, u32 BillboardType); }
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate); }
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { MtColor calcKeyframeColor(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, u32 Rate); }
using u32 = unsigned int;
namespace nEffect { void calcLookAtViewMat(MtMatrix* pViewInvMat, const MtVector3& Pos, const MtVector3& Up, u32 BillboardType); }
namespace nEffect { void calcLookAtWorldMat(MtMatrix* pWorldMat, const MtVector3& CamPos, const MtVector3& CamUp); }
using u32 = unsigned int;
namespace nEffect { MtFloat2 calcKeyframeVector2(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat2& Rate); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus); }
using u32 = unsigned int;
using u8 = unsigned char;
namespace nEffect { MtVector3 calcKeyframeVector3(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, const MtFloat3& Rate, u32* pStatus); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32Spline(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { u32 calcKeyframeU32Spline(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { f32 calcKeyframeF32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { u32 calcKeyframeU32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate); }
using s32 = int;
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColorLinear(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate); }
using s32 = int;
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColorSpline(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate); }
using s32 = int;
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColorHermite(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtFloat2 calcKeyframeVector2Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR2* pVectorParam, u32 LoopFlag, const MtFloat2& Rate, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate); }
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeFixAngleVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32* pRandom); }
using s32 = int;
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColorSplineSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate); }
using s32 = int;
using u32 = unsigned int;
namespace nEffect { MtColor calcKeyframeColorHermiteSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeFixAngleVector3Linear(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeFixAngleVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate); }
using f32 = float;
using u32 = unsigned int;
namespace nEffect { MtVector3 calcKeyframeFixAngleVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate); }

__attribute__((weak)) void nEffect::KeyframeTag::calcTag(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame) {
    DDON_STUB("nEffect::KeyframeTag::calcTag")
    /* stub */
}

__attribute__((weak)) void nEffect::KeyframeTag::calcTagFix8(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame) {
    DDON_STUB("nEffect::KeyframeTag::calcTagFix8")
    /* stub */
}

f32 nEffect::SimpleCurve::getValue(f32 x) const {
    if (x <= 0.0f) {
        return mY[0];
    }
    if (x >= 1.0f) {
        return mLoopFlag ? mY[0] : mY[3];
    }
    u32 nRef = mLoopFlag ? 3 : 0;
    if (x <= mX[1]) {
        nRef += 0;
    } else if (x <= mX[2]) {
        nRef += 1;
    } else {
        nRef += 2;
    }
    const u32 E = static_cast<u32>(-1);
    static const u32 nIndices[6][4] = {
        {E, 0, 1, 2},
        {0, 1, 2, 3},
        {1, 2, 3, E},
        {2, 0, 1, 2},
        {0, 1, 2, 0},
        {1, 2, 0, 1},
    };
    const u32* p = nIndices[nRef];
    f32 y1 = mY[p[1]];
    f32 y2 = mY[p[2]];
    f32 x1 = mX[p[1]];
    f32 dx12 = p[1] == 2 ? 1.0f - x1 : mX[p[2]] - x1;
    f32 d1;
    if (p[0] == E) {
        d1 = y2 - y1;
    } else {
        f32 y0 = mY[p[0]];
        f32 dx01 = p[0] == 2 ? 1.0f - mX[p[0]] : x1 - mX[p[0]];
        d1 = (y2 - (y0 + (y1 - y0) * (1.0f - dx12 / dx01))) * 0.5f;
    }
    f32 d2;
    if (p[3] == E) {
        d2 = y2 - y1;
    } else {
        f32 y3 = mY[p[3]];
        f32 dx23 = p[2] == 2 ? 1.0f - mX[p[2]] : mX[p[3]] - mX[p[2]];
        d2 = (y2 + (y3 - y2) * (dx12 / dx23) - y1) * 0.5f;
    }
    f32 t = (x - x1) / dx12;
    f32 v = (2.0f * y1 + -2.0f * y2 + d1 + d2) * (t * t * t) + (-3.0f * y1 + 3.0f * y2 + -2.0f * d1 - d2) * (t * t) + d1 * t + y1;
    return std::max(std::min(v, 1.0f), 0.0f);
}

__attribute__((weak)) u32 nEffect::calcKeyframeU32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeU32Hermite")
    return {};
}

__attribute__((weak)) u32 nEffect::calcKeyframeU32Spline(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeU32Spline")
    return {};
}

__attribute__((weak)) u32 nEffect::calcKeyframeU32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Random) {
    DDON_STUB("nEffect::calcKeyframeU32")
    return {};
}

__attribute__((weak)) f32 nEffect::calcKeyframeF32(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, f32 Rate) {
    DDON_STUB("nEffect::calcKeyframeF32")
    return {};
}

__attribute__((weak)) f32 nEffect::calcKeyframeF32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeF32Hermite")
    return {};
}

__attribute__((weak)) f32 nEffect::calcKeyframeF32Spline(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeF32Spline")
    return {};
}

__attribute__((weak)) f32 nEffect::calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate) {
    DDON_STUB("nEffect::calcKeyframeF32")
    return {};
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColor(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, u32 Rate) {
    DDON_STUB("nEffect::calcKeyframeColor")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorLinear(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorLinear")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorHermite(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorHermite")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorSpline(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorSpline")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColor(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Rate) {
    DDON_STUB("nEffect::calcKeyframeColor")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorHermiteSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorHermiteSingle")
    __builtin_unreachable();
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorSplineSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorSplineSingle")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat2 nEffect::calcKeyframeVector2Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR2* pVectorParam, u32 LoopFlag, const MtFloat2& Rate, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeVector2Spline")
    __builtin_unreachable();
}

__attribute__((weak)) MtFloat2 nEffect::calcKeyframeVector2(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat2& Rate) {
    DDON_STUB("nEffect::calcKeyframeVector2")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeVector3(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, const MtFloat3& Rate, u32* pStatus) {
    DDON_STUB("nEffect::calcKeyframeVector3")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeVector3Hermite")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeVector3Spline")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus) {
    DDON_STUB("nEffect::calcKeyframeVector3")
    __builtin_unreachable();
}

MtVector3 nEffect::calcKeyframeFixAngleVector3Linear(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    // Approximate from the ELF
    if (pVectorParam[DataNo].Param[0].r != 0) {
        if (pVectorParam[DataNo].Param[1].r != 0) {
            if (pVectorParam[DataNo].Param[2].r != 0) {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                }
            } else {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                }
            }
        } else {
            if (pVectorParam[DataNo].Param[2].r != 0) {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                }
            } else {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[0].s + ((*pRandom) % (pVectorParam[DataNo].Param[0].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                }
            }
        }
    } else {
        if (pVectorParam[DataNo].Param[1].r != 0) {
            if (pVectorParam[DataNo].Param[2].r != 0) {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                }
            } else {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[1].s + (pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1u)))))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                }
            }
        } else {
            if (pVectorParam[DataNo].Param[2].r != 0) {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(static_cast<int>(pVectorParam[DataNo].Param[2].s + (pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1u)))))));
                        }
                    }
                }
            } else {
                if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r != 0) {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s + ((*pRandom) % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                } else {
                    if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r != 0) {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s + (pRandom[1] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    } else {
                        if (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r != 0) {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(static_cast<int>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s + (pRandom[2] % (pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].r + 1u))))) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        } else {
                            return MtVector3(0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[0].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[0].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[1].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[1].s))), 0.0015339808f * ((InpRate * static_cast<float>(pVectorParam[(((LoopFlag != 0) && ((KeyframeNum - 1u) == (DataNo + 1u))) == false) ? (DataNo + 1u) : 0u].Param[2].s)) + ((1.0f - InpRate) * static_cast<float>(pVectorParam[DataNo].Param[2].s))));
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeFixAngleVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeFixAngleVector3Hermite")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeFixAngleVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeFixAngleVector3Spline")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeFixAngleVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32* pRandom) {
    DDON_STUB("nEffect::calcKeyframeFixAngleVector3")
    __builtin_unreachable();
}

u32 nEffect::convertDrawPass(u32 EntryType) {
    switch (EntryType) {
        case 0:
        {
            return 17;
        }
        case 1:
        {
            return 23;
        }
        case 2:
        {
            return 19;
        }
        case 3:
        {
            return 15;
        }
        default:
        {
            return 17;
        }
    }
}

__attribute__((weak)) void nEffect::calcFixViewInvMat(MtMatrix* pViewInvMat, u32 BillboardType) {
    DDON_STUB("nEffect::calcFixViewInvMat")
    /* stub */
}

__attribute__((weak)) void nEffect::calcLookAtViewMat(MtMatrix* pViewInvMat, const MtVector3& Pos, const MtVector3& Up, u32 BillboardType) {
    DDON_STUB("nEffect::calcLookAtViewMat")
    /* stub */
}

__attribute__((weak)) void nEffect::calcLookAtWorldMat(MtMatrix* pWorldMat, const MtVector3& CamPos, const MtVector3& CamUp) {
    DDON_STUB("nEffect::calcLookAtWorldMat")
    /* stub */
}

