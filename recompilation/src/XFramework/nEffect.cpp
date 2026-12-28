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

void nEffect::KeyframeTag::calcTag(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame) {
    mKeyframeNum = KeyframeNum;
    mLoopFlag = LoopFlag;
    if (KeyframeNum <= 1) {
        mDataNo = 0;
        mInpRate = 0.0f;
        mStatus = 2;
        return;
    }
    u32 startFrame = *reinterpret_cast<u32*>(pKeyframeParam);
    u32 endFrame = *reinterpret_cast<u32*>(pKeyframeParam + (KeyframeNum - 1) * DataSize);
    u32 curFrame = Frame;
    if (LoopFlag) {
        if (startFrame == curFrame || endFrame == curFrame) {
            mDataNo = 0;
            mInpRate = 0.0f;
            mStatus = 2;
            return;
        }
        if (curFrame < startFrame) {
            curFrame = endFrame - (startFrame - curFrame) % (endFrame - startFrame);
        } else if (endFrame < curFrame) {
            curFrame = startFrame + (curFrame - endFrame) % (endFrame - startFrame);
        }
    } else {
        if (startFrame >= curFrame) {
            mDataNo = 0;
            mInpRate = 0.0f;
            mStatus = 2;
            return;
        }
        if (endFrame <= curFrame) {
            mDataNo = KeyframeNum - 1;
            mInpRate = 0.0f;
            mStatus = 3;
            return;
        }
    }
    u32 nextFrame = curFrame;
    u32 ctr;
    for (ctr = 1; ctr < KeyframeNum; ctr++) {
        nextFrame = *reinterpret_cast<u32*>(pKeyframeParam + ctr * DataSize);
        if (curFrame == nextFrame) {
            mDataNo = ctr;
            mInpRate = 0.0f;
            mStatus = 1;
            return;
        }
        if (curFrame < nextFrame) {
            break;
        }
    }
    ctr--;
    u32 prevFrame = *reinterpret_cast<u32*>(pKeyframeParam + ctr * DataSize);
    mDataNo = ctr;
    mInpRate = static_cast<f32>(curFrame - prevFrame) / static_cast<f32>(nextFrame - prevFrame);
    mStatus = 0;
}

void nEffect::KeyframeTag::calcTagFix8(u32 KeyframeNum, u8* pKeyframeParam, u32 DataSize, u32 LoopFlag, u32 Frame) {
    mKeyframeNum = KeyframeNum;
    mLoopFlag = LoopFlag;
    if (KeyframeNum <= 1) {
        mDataNo = 0;
        mIntInpRate = 0;
        mStatus = 2;
        return;
    }
    u32 startFrame = *reinterpret_cast<u32*>(pKeyframeParam);
    u32 endFrame = *reinterpret_cast<u32*>(pKeyframeParam + (KeyframeNum - 1) * DataSize);
    u32 curFrame = Frame;
    if (LoopFlag) {
        if (startFrame == curFrame || endFrame == curFrame) {
            mDataNo = 0;
            mIntInpRate = 0;
            mStatus = 2;
            return;
        }
        if (curFrame < startFrame) {
            curFrame = endFrame - (startFrame - curFrame) % (endFrame - startFrame);
        } else if (endFrame < curFrame) {
            curFrame = startFrame + (curFrame - endFrame) % (endFrame - startFrame);
        }
    } else {
        if (startFrame >= curFrame) {
            mDataNo = 0;
            mIntInpRate = 0;
            mStatus = 2;
            return;
        }
        if (endFrame <= curFrame) {
            mDataNo = KeyframeNum - 1;
            mIntInpRate = 0;
            mStatus = 3;
            return;
        }
    }
    u32 nextFrame = curFrame;
    u32 ctr;
    for (ctr = 1; ctr < KeyframeNum; ctr++) {
        nextFrame = *reinterpret_cast<u32*>(pKeyframeParam + ctr * DataSize);
        if (curFrame == nextFrame) {
            mDataNo = ctr;
            mIntInpRate = 0;
            mStatus = 1;
            return;
        }
        if (curFrame < nextFrame) {
            break;
        }
    }
    ctr--;
    u32 prevFrame = *reinterpret_cast<u32*>(pKeyframeParam + ctr * DataSize);
    mDataNo = ctr;
    mIntInpRate = ((curFrame - prevFrame) << 8) / (nextFrame - prevFrame);
    mStatus = 0;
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

u32 nEffect::calcKeyframeU32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate) {
    u32 dataNo1;
    u32 dataNo2;
    if (LoopFlag) {
        dataNo1 = DataNo < KeyframeNum - 2 ? DataNo + 1 : 0;
        dataNo2 = dataNo1 < KeyframeNum - 2 ? dataNo1 + 1 : 0;
    } else {
        dataNo1 = DataNo + 1;
        dataNo2 = DataNo + 2;
    }
    f32 v0 = pU32Param[DataNo].Param.calcRange(Random);
    if (dataNo2 < KeyframeNum) {
        f32 v1 = pU32Param[dataNo1].Param.calcRange(Random);
        f32 d0 = v1 - v0;
        f32 d1 = pU32Param[dataNo2].Param.calcRange(Random) - v1;
        f32 cubic = (2.0f * v0 + -2.0f * v1 + d0 + d1) * (InpRate * InpRate * InpRate);
        f32 square = (-3.0f * v0 + 3.0f * v1 + -2.0f * d0 - d1) * (InpRate * InpRate);
        return static_cast<u32>(square + cubic + d0 * InpRate + v0);
    }
    return static_cast<u32>(v0 * (1.0f - InpRate) + pU32Param[dataNo1].Param.calcRange(Random) * InpRate);
}

u32 nEffect::calcKeyframeU32Spline(u32 KeyframeNum, nEffect::KEYFRAME_U32* pU32Param, u32 LoopFlag, u32 Random, u32 DataNo, f32 InpRate) {
    u32 keyframeMax = KeyframeNum - 1;
    MtVector4 value;
    f32 base;
    if (LoopFlag) {
        if (DataNo == 0) {
            value.x = pU32Param[keyframeMax - 1].calc(Random);
            value.y = pU32Param[0].calc(Random);
            value.z = pU32Param[1].calc(Random);
            value.w = pU32Param[2].calc(Random);
            base = 1.0f / 3.0f;
        } else if (DataNo == keyframeMax - 2) {
            value.x = pU32Param[DataNo - 1].calc(Random);
            value.y = pU32Param[DataNo].calc(Random);
            value.z = pU32Param[DataNo + 1].calc(Random);
            value.w = pU32Param[0].calc(Random);
            base = 1.0f / 3.0f;
        } else {
            if (DataNo == keyframeMax - 1) {
                value.x = pU32Param[DataNo - 1].calc(Random);
                value.y = pU32Param[DataNo].calc(Random);
                value.z = pU32Param[0].calc(Random);
                value.w = pU32Param[1].calc(Random);
                base = 1.0f / 3.0f;
            } else {
                value.x = pU32Param[DataNo - 1].calc(Random);
                value.y = pU32Param[DataNo].calc(Random);
                value.z = pU32Param[DataNo + 1].calc(Random);
                value.w = pU32Param[DataNo + 2].calc(Random);
                base = 1.0f / 3.0f;
            }
        }
    } else {
        if (DataNo == 0) {
            value.x = pU32Param[0].calc(Random);
            value.y = pU32Param[1].calc(Random);
            value.z = pU32Param[2].calc(Random);
            value.w = pU32Param[3].calc(Random);
            base = 0.0f;
        } else if (DataNo == keyframeMax - 1) {
            value.x = pU32Param[DataNo - 2].calc(Random);
            value.y = pU32Param[DataNo - 1].calc(Random);
            value.z = pU32Param[DataNo].calc(Random);
            value.w = pU32Param[DataNo + 1].calc(Random);
            base = 2.0f / 3.0f;
        } else {
            value.x = pU32Param[DataNo - 1].calc(Random);
            value.y = pU32Param[DataNo].calc(Random);
            value.z = pU32Param[DataNo + 1].calc(Random);
            value.w = pU32Param[DataNo + 2].calc(Random);
            base = 1.0f / 3.0f;
        }
    }
    MtSpline spline(value);
    return static_cast<u32>(spline.calcF32(base + InpRate * (1.0f / 3.0f)));
}

__attribute__((weak)) u32 nEffect::calcKeyframeU32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32 Random) {
    DDON_STUB("nEffect::calcKeyframeU32")
    return {};
}

f32 nEffect::calcKeyframeF32(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, f32 Rate) {
    nEffect::KEYFRAME_F32* pF32Param = reinterpret_cast<nEffect::KEYFRAME_F32*>(pKeyframeParam);
    nEffect::KeyframeTag tag;
    tag.calcTag(KeyframeNum, pKeyframeParam, sizeof(nEffect::KEYFRAME_F32), LoopFlag, Frame);
    if (tag.getStatus() != 0) {
        return pF32Param[tag.getDataNo()].calc(Rate);
    }
    switch (InpType) {
    case 3:
        return pF32Param[tag.getDataNo()].calc(Rate);
    case 0: {
        const u32 dataNo0 = tag.getDataNo();
        u32 dataNo1 = dataNo0 + 1;
        if (LoopFlag != 0 && dataNo1 == KeyframeNum - 1) {
            dataNo1 = 0;
        }
        return pF32Param[dataNo0].calc(Rate) * (1.0f - tag.getInpRate()) + pF32Param[dataNo1].calc(Rate) * tag.getInpRate();
    }
    case 1:
        return ::nEffect::calcKeyframeF32Hermite(KeyframeNum, pF32Param, LoopFlag, Rate, tag.getDataNo(), tag.getInpRate());
    case 2:
        return ::nEffect::calcKeyframeF32Spline(KeyframeNum, pF32Param, LoopFlag, Rate, tag.getDataNo(), tag.getInpRate());
    }
    return 0.0f;
}

f32 nEffect::calcKeyframeF32Hermite(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate) {
    u32 dataNo1;
    u32 dataNo2;
    if (LoopFlag) {
        dataNo1 = DataNo < KeyframeNum - 2 ? DataNo + 1 : 0;
        dataNo2 = dataNo1 < KeyframeNum - 2 ? dataNo1 + 1 : 0;
    } else {
        dataNo1 = DataNo + 1;
        dataNo2 = DataNo + 2;
    }
    f32 v0 = pF32Param[DataNo].Param.s + pF32Param[DataNo].Param.r * Rate;
    if (dataNo2 < KeyframeNum) {
        f32 v1 = pF32Param[dataNo1].Param.s + pF32Param[dataNo1].Param.r * Rate;
        f32 d0 = v1 - v0;
        f32 d1 = pF32Param[dataNo2].Param.s + pF32Param[dataNo2].Param.r * Rate - v1;
        return (2.0f * v0 + -2.0f * v1 + d0 + d1) * (InpRate * InpRate * InpRate) + (-3.0f * v0 + 3.0f * v1 + -2.0f * d0 - d1) * (InpRate * InpRate) + d0 * InpRate + v0;
    }
    return v0 * (1.0f - InpRate) + (pF32Param[dataNo1].Param.s + pF32Param[dataNo1].Param.r * Rate) * InpRate;
}

f32 nEffect::calcKeyframeF32Spline(u32 KeyframeNum, nEffect::KEYFRAME_F32* pF32Param, u32 LoopFlag, f32 Rate, u32 DataNo, f32 InpRate) {
    u32 keyframeMax = KeyframeNum - 1;
    MtVector4 value;
    f32 base;
    if (LoopFlag != 0) {
        if (DataNo == 0) {
            value.x = pF32Param[keyframeMax - 1].calc(Rate);
            value.y = pF32Param[0].calc(Rate);
            value.z = pF32Param[1].calc(Rate);
            value.w = pF32Param[2].calc(Rate);
        } else if (DataNo == keyframeMax - 2) {
            value.x = pF32Param[DataNo - 1].calc(Rate);
            value.y = pF32Param[DataNo].calc(Rate);
            value.z = pF32Param[DataNo + 1].calc(Rate);
            value.w = pF32Param[0].calc(Rate);
        } else if (DataNo == keyframeMax - 1) {
            value.x = pF32Param[DataNo - 1].calc(Rate);
            value.y = pF32Param[DataNo].calc(Rate);
            value.z = pF32Param[0].calc(Rate);
            value.w = pF32Param[1].calc(Rate);
        } else {
            value.x = pF32Param[DataNo - 1].calc(Rate);
            value.y = pF32Param[DataNo].calc(Rate);
            value.z = pF32Param[DataNo + 1].calc(Rate);
            value.w = pF32Param[DataNo + 2].calc(Rate);
        }
        base = 1.0f / 3.0f;
    } else {
        if (DataNo == 0) {
            value.x = pF32Param[0].calc(Rate);
            value.y = pF32Param[1].calc(Rate);
            value.z = pF32Param[2].calc(Rate);
            value.w = pF32Param[3].calc(Rate);
            base = 0.0f;
        } else if (DataNo == keyframeMax - 1) {
            value.x = pF32Param[DataNo - 2].calc(Rate);
            value.y = pF32Param[DataNo - 1].calc(Rate);
            value.z = pF32Param[DataNo].calc(Rate);
            value.w = pF32Param[DataNo + 1].calc(Rate);
            base = 2.0f / 3.0f;
        } else {
            value.x = pF32Param[DataNo - 1].calc(Rate);
            value.y = pF32Param[DataNo].calc(Rate);
            value.z = pF32Param[DataNo + 1].calc(Rate);
            value.w = pF32Param[DataNo + 2].calc(Rate);
            base = 1.0f / 3.0f;
        }
    }
    MtSpline spline(value);
    return spline.calcF32(base + InpRate * (1.0f / 3.0f));
}

__attribute__((weak)) f32 nEffect::calcKeyframeF32(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, f32 Rate) {
    DDON_STUB("nEffect::calcKeyframeF32")
    return {};
}

MtColor nEffect::calcKeyframeColor(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, u32 Rate) {
    nEffect::KEYFRAME_COLOR* pColorParam = reinterpret_cast<nEffect::KEYFRAME_COLOR*>(pKeyframeParam);
    nEffect::KeyframeTag tag;
    tag.calcTagFix8(KeyframeNum, pKeyframeParam, sizeof(nEffect::KEYFRAME_COLOR), LoopFlag, Frame);
    if (tag.getStatus() != 0) {
        return pColorParam[tag.getDataNo()].calcColor(Rate);
    }
    switch (InpType) {
    case 3:
        return pColorParam[tag.getDataNo()].calcColor(Rate);
    case 0:
        return ::nEffect::calcKeyframeColorLinear(KeyframeNum, pColorParam, LoopFlag, Rate, tag.getDataNo(), tag.getIntInpRate());
    case 1:
        return ::nEffect::calcKeyframeColorHermite(KeyframeNum, pColorParam, LoopFlag, Rate, tag.getDataNo(), tag.getIntInpRate());
    case 2:
        return ::nEffect::calcKeyframeColorSpline(KeyframeNum, pColorParam, LoopFlag, Rate, tag.getDataNo(), tag.getIntInpRate());
    }
    return MtColor::White;
}

MtColor nEffect::calcKeyframeColorLinear(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 Rate, u32 DataNo, s32 IntInpRate) {
    u32 dataNo1 = DataNo + 1;
    if (LoopFlag && dataNo1 == KeyframeNum - 1) {
        dataNo1 = 0;
    }
    return MtColor::lerp(MtColor::lerp(pColorParam[DataNo].Param[0], pColorParam[DataNo].Param[1], static_cast<s32>(Rate)), MtColor::lerp(pColorParam[dataNo1].Param[0], pColorParam[dataNo1].Param[1], static_cast<s32>(Rate)), IntInpRate);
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

MtColor nEffect::calcKeyframeColorHermiteSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate) {
    u32 dataNo1;
    u32 dataNo2;
    if (LoopFlag) {
        if (DataNo >= KeyframeNum - 2) {
            dataNo1 = 0;
        } else {
            dataNo1 = DataNo + 1;
        }
        if (dataNo1 >= KeyframeNum - 2) {
            dataNo2 = 0;
        } else {
            dataNo2 = dataNo1 + 1;
        }
    } else {
        dataNo1 = DataNo + 1;
        dataNo2 = DataNo + 2;
    }
    
    if (dataNo2 < KeyframeNum) {
        MtVector4 ofs0(
            static_cast<f32>(pColorParam[DataNo].Param[0].r),
            static_cast<f32>(pColorParam[DataNo].Param[0].g),
            static_cast<f32>(pColorParam[DataNo].Param[0].b),
            static_cast<f32>(pColorParam[DataNo].Param[0].a)
        );
        MtVector4 ofs1(
            static_cast<f32>(pColorParam[dataNo1].Param[0].r),
            static_cast<f32>(pColorParam[dataNo1].Param[0].g),
            static_cast<f32>(pColorParam[dataNo1].Param[0].b),
            static_cast<f32>(pColorParam[dataNo1].Param[0].a)
        );
        MtVector4 vec0 = ofs1 - ofs0;
        MtVector4 vec1(
            static_cast<f32>(pColorParam[dataNo2].Param[0].r),
            static_cast<f32>(pColorParam[dataNo2].Param[0].g),
            static_cast<f32>(pColorParam[dataNo2].Param[0].b),
            static_cast<f32>(pColorParam[dataNo2].Param[0].a)
        );
        vec1 = vec1 - ofs1;
        f32 t = static_cast<f32>(IntInpRate) * (1.0f / 256.0f);
        MtVector4 res = (ofs0 * 2.0f + ofs1 * -2.0f + vec0 + vec1) * (t * t * t)
                      + (ofs0 * -3.0f + ofs1 * 3.0f + vec0 * -2.0f - vec1) * (t * t)
                      + vec0 * t
                      + ofs0;
        s32 r = static_cast<s32>(res.x);
        if (r < 0) {
            r = 0;
        } else if (r > 255) {
            r = 255;
        }
        s32 g = static_cast<s32>(res.y);
        if (g < 0) {
            g = 0;
        } else if (g > 255) {
            g = 255;
        }
        s32 b = static_cast<s32>(res.z);
        if (b < 0) {
            b = 0;
        } else if (b > 255) {
            b = 255;
        }
        s32 a = static_cast<s32>(res.w);
        if (a < 0) {
            a = 0;
        } else if (a > 255) {
            a = 255;
        }
        return MtColor(static_cast<u32>(r), static_cast<u32>(g), static_cast<u32>(b), static_cast<u32>(a));
    } else {
        return MtColor::lerp(pColorParam[DataNo].Param[0], pColorParam[dataNo1].Param[0], IntInpRate);
    }
}

__attribute__((weak)) MtColor nEffect::calcKeyframeColorSplineSingle(u32 KeyframeNum, nEffect::KEYFRAME_COLOR* pColorParam, u32 LoopFlag, u32 DataNo, s32 IntInpRate) {
    DDON_STUB("nEffect::calcKeyframeColorSplineSingle")
    __builtin_unreachable();
}

MtFloat2 nEffect::calcKeyframeVector2Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR2* pVectorParam, u32 LoopFlag, const MtFloat2& Rate, u32 DataNo, f32 InpRate) {
    u32 keyframeMax = KeyframeNum - 1;
    MtVector3 offset[4];
    f32 base;
    if (LoopFlag) {
        if (DataNo == 0) {
            offset[0] = MtVector3(pVectorParam[keyframeMax - 1].Param[0].calcRange(Rate.x), pVectorParam[keyframeMax - 1].Param[1].calcRange(Rate.y), 0.0f);
            offset[1] = MtVector3(pVectorParam[0].Param[0].calcRange(Rate.x), pVectorParam[0].Param[1].calcRange(Rate.y), 0.0f);
            offset[2] = MtVector3(pVectorParam[1].Param[0].calcRange(Rate.x), pVectorParam[1].Param[1].calcRange(Rate.y), 0.0f);
            offset[3] = MtVector3(pVectorParam[2].Param[0].calcRange(Rate.x), pVectorParam[2].Param[1].calcRange(Rate.y), 0.0f);
        } else if (DataNo == KeyframeNum - 3) {
            offset[0] = MtVector3(pVectorParam[DataNo-1].Param[0].calcRange(Rate.x), pVectorParam[DataNo-1].Param[1].calcRange(Rate.y), 0.0f);
            offset[1] = MtVector3(pVectorParam[DataNo].Param[0].calcRange(Rate.x), pVectorParam[DataNo].Param[1].calcRange(Rate.y), 0.0f);
            offset[2] = MtVector3(pVectorParam[DataNo+1].Param[0].calcRange(Rate.x), pVectorParam[DataNo+1].Param[1].calcRange(Rate.y), 0.0f);
            offset[3] = MtVector3(pVectorParam[0].Param[0].calcRange(Rate.x), pVectorParam[0].Param[1].calcRange(Rate.y), 0.0f);
        } else if (DataNo == keyframeMax - 1) {
            offset[0] = MtVector3(pVectorParam[DataNo-1].Param[0].calcRange(Rate.x), pVectorParam[DataNo-1].Param[1].calcRange(Rate.y), 0.0f);
            offset[1] = MtVector3(pVectorParam[DataNo].Param[0].calcRange(Rate.x), pVectorParam[DataNo].Param[1].calcRange(Rate.y), 0.0f);
            offset[2] = MtVector3(pVectorParam[0].Param[0].calcRange(Rate.x), pVectorParam[0].Param[1].calcRange(Rate.y), 0.0f);
            offset[3] = MtVector3(pVectorParam[1].Param[0].calcRange(Rate.x), pVectorParam[1].Param[1].calcRange(Rate.y), 0.0f);
        } else {
            offset[0] = MtVector3(pVectorParam[DataNo-1].Param[0].calcRange(Rate.x), pVectorParam[DataNo-1].Param[1].calcRange(Rate.y), 0.0f);
            offset[1] = MtVector3(pVectorParam[DataNo].Param[0].calcRange(Rate.x), pVectorParam[DataNo].Param[1].calcRange(Rate.y), 0.0f);
            offset[2] = MtVector3(pVectorParam[DataNo+1].Param[0].calcRange(Rate.x), pVectorParam[DataNo+1].Param[1].calcRange(Rate.y), 0.0f);
            offset[3] = MtVector3(pVectorParam[DataNo+2].Param[0].calcRange(Rate.x), pVectorParam[DataNo+2].Param[1].calcRange(Rate.y), 0.0f);
        }
        base = 1.0f / 3.0f;
    } else if (DataNo == 0) {
        offset[0] = MtVector3(pVectorParam[0].Param[0].calcRange(Rate.x), pVectorParam[0].Param[1].calcRange(Rate.y), 0.0f);
        offset[1] = MtVector3(pVectorParam[1].Param[0].calcRange(Rate.x), pVectorParam[1].Param[1].calcRange(Rate.y), 0.0f);
        offset[2] = MtVector3(pVectorParam[2].Param[0].calcRange(Rate.x), pVectorParam[2].Param[1].calcRange(Rate.y), 0.0f);
        offset[3] = MtVector3(pVectorParam[3].Param[0].calcRange(Rate.x), pVectorParam[3].Param[1].calcRange(Rate.y), 0.0f);
        base = 0.0f;
    } else if (DataNo == keyframeMax - 1) {
        offset[0] = MtVector3(pVectorParam[DataNo-2].Param[0].calcRange(Rate.x), pVectorParam[DataNo-2].Param[1].calcRange(Rate.y), 0.0f);
        offset[1] = MtVector3(pVectorParam[DataNo-1].Param[0].calcRange(Rate.x), pVectorParam[DataNo-1].Param[1].calcRange(Rate.y), 0.0f);
        offset[2] = MtVector3(pVectorParam[DataNo].Param[0].calcRange(Rate.x), pVectorParam[DataNo].Param[1].calcRange(Rate.y), 0.0f);
        offset[3] = MtVector3(pVectorParam[DataNo+1].Param[0].calcRange(Rate.x), pVectorParam[DataNo+1].Param[1].calcRange(Rate.y), 0.0f);
        base = 2.0f / 3.0f;
    } else {
        offset[0] = MtVector3(pVectorParam[DataNo-1].Param[0].calcRange(Rate.x), pVectorParam[DataNo-1].Param[1].calcRange(Rate.y), 0.0f);
        offset[1] = MtVector3(pVectorParam[DataNo].Param[0].calcRange(Rate.x), pVectorParam[DataNo].Param[1].calcRange(Rate.y), 0.0f);
        offset[2] = MtVector3(pVectorParam[DataNo+1].Param[0].calcRange(Rate.x), pVectorParam[DataNo+1].Param[1].calcRange(Rate.y), 0.0f);
        offset[3] = MtVector3(pVectorParam[DataNo+2].Param[0].calcRange(Rate.x), pVectorParam[DataNo+2].Param[1].calcRange(Rate.y), 0.0f);
        base = 1.0f / 3.0f;
    }
    MtSpline spline(offset);
    MtVector3 vec = spline.calcVector3(base + InpRate * (1.0f / 3.0f));
    return MtFloat2(vec);
}

__attribute__((weak)) MtFloat2 nEffect::calcKeyframeVector2(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat2& Rate) {
    DDON_STUB("nEffect::calcKeyframeVector2")
    __builtin_unreachable();
}

MtVector3 nEffect::calcKeyframeVector3(u32 KeyframeNum, u8* pKeyframeParam, u32 LoopFlag, u32 InpType, u32 Frame, const MtFloat3& Rate, u32* pStatus) {
    nEffect::KEYFRAME_VECTOR3* pVectorParam = reinterpret_cast<nEffect::KEYFRAME_VECTOR3*>(pKeyframeParam);
    nEffect::KeyframeTag tag;
    tag.calcTag(KeyframeNum, pKeyframeParam, sizeof(nEffect::KEYFRAME_VECTOR3), LoopFlag, Frame);
    if (pStatus != nullptr) {
        *pStatus = tag.getStatus();
    }
    if (tag.getStatus() != 0) {
        return pVectorParam[tag.getDataNo()].calc(Rate);
    }
    switch (InpType) {
    case 3:
        return pVectorParam[tag.getDataNo()].calc(Rate);
    case 0: {
        const u32 dataNo0 = tag.getDataNo();
        u32 dataNo1 = dataNo0 + 1;
        if (LoopFlag != 0 && dataNo1 == KeyframeNum - 1) {
            dataNo1 = 0;
        }
        return MtVector3::lerp(pVectorParam[dataNo0].calc(Rate), pVectorParam[dataNo1].calc(Rate), tag.getInpRate());
    }
    case 1:
        return ::nEffect::calcKeyframeVector3Hermite(KeyframeNum, pVectorParam, LoopFlag, Rate, tag.getDataNo(), tag.getInpRate());
    case 2:
        return ::nEffect::calcKeyframeVector3Spline(KeyframeNum, pVectorParam, LoopFlag, Rate, tag.getDataNo(), tag.getInpRate());
    }
    return MtVector3::Zero;
}

MtVector3 nEffect::calcKeyframeVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate) {
    u32 dataNo1;
    u32 dataNo2;
    if (LoopFlag) {
        if (DataNo >= KeyframeNum - 2) {
            dataNo1 = 0;
        } else {
            dataNo1 = DataNo + 1;
        }
        if (dataNo1 >= KeyframeNum - 2) {
            dataNo2 = 0;
        } else {
            dataNo2 = dataNo1 + 1;
        }
    } else {
        dataNo1 = DataNo + 1;
        dataNo2 = DataNo + 2;
    }
    
    MtVector3 ofs0(
        pVectorParam[DataNo].Param[0].s + pVectorParam[DataNo].Param[0].r * Rate.x,
        pVectorParam[DataNo].Param[1].s + pVectorParam[DataNo].Param[1].r * Rate.y,
        pVectorParam[DataNo].Param[2].s + pVectorParam[DataNo].Param[2].r * Rate.z
    );
    MtVector3 ofs1(
        pVectorParam[dataNo1].Param[0].s + pVectorParam[dataNo1].Param[0].r * Rate.x,
        pVectorParam[dataNo1].Param[1].s + pVectorParam[dataNo1].Param[1].r * Rate.y,
        pVectorParam[dataNo1].Param[2].s + pVectorParam[dataNo1].Param[2].r * Rate.z
    );
    if (dataNo2 < KeyframeNum) {
        MtVector3 vec0 = ofs1 - ofs0;
        MtVector3 vec1 = MtVector3(
            pVectorParam[dataNo2].Param[0].s + pVectorParam[dataNo2].Param[0].r * Rate.x,
            pVectorParam[dataNo2].Param[1].s + pVectorParam[dataNo2].Param[1].r * Rate.y,
            pVectorParam[dataNo2].Param[2].s + pVectorParam[dataNo2].Param[2].r * Rate.z
        ) - ofs1;
        return (ofs0 * 2.0f + ofs1 * -2.0f + vec0 + vec1) * (InpRate * InpRate * InpRate)
             + (ofs0 * -3.0f + ofs1 * 3.0f + vec0 * -2.0f - vec1) * (InpRate * InpRate)
             + vec0 * InpRate
             + ofs0;
    } else {
        return MtVector3(
            (1.0f - InpRate) * ofs0.x + InpRate * ofs1.x,
            (1.0f - InpRate) * ofs0.y + InpRate * ofs1.y,
            (1.0f - InpRate) * ofs0.z + InpRate * ofs1.z
        );
    }
}

MtVector3 nEffect::calcKeyframeVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_VECTOR3* pVectorParam, u32 LoopFlag, const MtFloat3& Rate, u32 DataNo, f32 InpRate) {
    u32 keyframeMax = KeyframeNum - 1;
    MtVector3 offset[4];
    f32 base;
    if (LoopFlag) {
        if (DataNo == 0) {
            offset[0] = pVectorParam[keyframeMax - 1].calc(Rate);
            offset[1] = pVectorParam[0].calc(Rate);
            offset[2] = pVectorParam[1].calc(Rate);
            offset[3] = pVectorParam[2].calc(Rate);
        } else if (DataNo == KeyframeNum - 3) {
            offset[0] = pVectorParam[DataNo - 1].calc(Rate);
            offset[1] = pVectorParam[DataNo].calc(Rate);
            offset[2] = pVectorParam[DataNo + 1].calc(Rate);
            offset[3] = pVectorParam[0].calc(Rate);
        } else if (DataNo == keyframeMax - 1) {
            offset[0] = pVectorParam[DataNo - 1].calc(Rate);
            offset[1] = pVectorParam[DataNo].calc(Rate);
            offset[2] = pVectorParam[0].calc(Rate);
            offset[3] = pVectorParam[1].calc(Rate);
        } else {
            offset[0] = pVectorParam[DataNo - 1].calc(Rate);
            offset[1] = pVectorParam[DataNo].calc(Rate);
            offset[2] = pVectorParam[DataNo + 1].calc(Rate);
            offset[3] = pVectorParam[DataNo + 2].calc(Rate);
        }
        base = 1.0f / 3.0f;
    } else if (DataNo == 0) {
        offset[0] = pVectorParam[0].calc(Rate);
        offset[1] = pVectorParam[1].calc(Rate);
        offset[2] = pVectorParam[2].calc(Rate);
        offset[3] = pVectorParam[3].calc(Rate);
        base = 0.0f;
    } else if (DataNo == keyframeMax - 1) {
        offset[0] = pVectorParam[DataNo - 2].calc(Rate);
        offset[1] = pVectorParam[DataNo - 1].calc(Rate);
        offset[2] = pVectorParam[DataNo].calc(Rate);
        offset[3] = pVectorParam[DataNo + 1].calc(Rate);
        base = 2.0f / 3.0f;
    } else {
        offset[0] = pVectorParam[DataNo - 1].calc(Rate);
        offset[1] = pVectorParam[DataNo].calc(Rate);
        offset[2] = pVectorParam[DataNo + 1].calc(Rate);
        offset[3] = pVectorParam[DataNo + 2].calc(Rate);
        base = 1.0f / 3.0f;
    }
    MtSpline spline(offset);
    return spline.calcVector3(base + InpRate * (1.0f / 3.0f));
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, const MtFloat3& Rate, u32* pStatus) {
    DDON_STUB("nEffect::calcKeyframeVector3")
    __builtin_unreachable();
}

MtVector3 nEffect::calcKeyframeFixAngleVector3Linear(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    u32 dataNo1 = DataNo + 1;
    if ((LoopFlag != 0) & (dataNo1 == KeyframeNum - 1)) {
        dataNo1 = 0;
    }
    return MtVector3::lerp(MtVector3(pVectorParam[DataNo].Param[0].calcRange(pRandom[0]), pVectorParam[DataNo].Param[1].calcRange(pRandom[1]), pVectorParam[DataNo].Param[2].calcRange(pRandom[2])), MtVector3(pVectorParam[dataNo1].Param[0].calcRange(pRandom[0]), pVectorParam[dataNo1].Param[1].calcRange(pRandom[1]), pVectorParam[dataNo1].Param[2].calcRange(pRandom[2])), InpRate) * 0.00153398083f;
}

MtVector3 nEffect::calcKeyframeFixAngleVector3Hermite(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    u32 dataNo1;
    u32 dataNo2;
    if (LoopFlag) {
        if (DataNo < KeyframeNum - 2) {
            dataNo1 = DataNo + 1;
        } else {
            dataNo1 = 0;
        }
        if (dataNo1 < KeyframeNum - 2) {
            dataNo2 = dataNo1 + 1;
        } else {
            dataNo2 = 0;
        }
    } else {
        dataNo1 = DataNo + 1;
        dataNo2 = DataNo + 2;
    }
    
    if (dataNo2 < KeyframeNum) {
        MtVector3 ofs0(
            static_cast<f32>(pVectorParam[DataNo].Param[0].r ? pVectorParam[DataNo].Param[0].s + static_cast<s32>(pRandom[0] % (pVectorParam[DataNo].Param[0].r + 1)) : pVectorParam[DataNo].Param[0].s),
            static_cast<f32>(pVectorParam[DataNo].Param[1].r ? pVectorParam[DataNo].Param[1].s + static_cast<s32>(pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1)) : pVectorParam[DataNo].Param[1].s),
            static_cast<f32>(pVectorParam[DataNo].Param[2].r ? pVectorParam[DataNo].Param[2].s + static_cast<s32>(pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1)) : pVectorParam[DataNo].Param[2].s)
        );
        MtVector3 ofs1(
            static_cast<f32>(pVectorParam[dataNo1].Param[0].r ? pVectorParam[dataNo1].Param[0].s + static_cast<s32>(pRandom[0] % (pVectorParam[dataNo1].Param[0].r + 1)) : pVectorParam[dataNo1].Param[0].s),
            static_cast<f32>(pVectorParam[dataNo1].Param[1].r ? pVectorParam[dataNo1].Param[1].s + static_cast<s32>(pRandom[1] % (pVectorParam[dataNo1].Param[1].r + 1)) : pVectorParam[dataNo1].Param[1].s),
            static_cast<f32>(pVectorParam[dataNo1].Param[2].r ? pVectorParam[dataNo1].Param[2].s + static_cast<s32>(pRandom[2] % (pVectorParam[dataNo1].Param[2].r + 1)) : pVectorParam[dataNo1].Param[2].s)
        );
        MtVector3 vec0 = ofs1 - ofs0;
        MtVector3 vec1 = MtVector3(
            static_cast<f32>(pVectorParam[dataNo2].Param[0].r ? pVectorParam[dataNo2].Param[0].s + static_cast<s32>(pRandom[0] % (pVectorParam[dataNo2].Param[0].r + 1)) : pVectorParam[dataNo2].Param[0].s),
            static_cast<f32>(pVectorParam[dataNo2].Param[1].r ? pVectorParam[dataNo2].Param[1].s + static_cast<s32>(pRandom[1] % (pVectorParam[dataNo2].Param[1].r + 1)) : pVectorParam[dataNo2].Param[1].s),
            static_cast<f32>(pVectorParam[dataNo2].Param[2].r ? pVectorParam[dataNo2].Param[2].s + static_cast<s32>(pRandom[2] % (pVectorParam[dataNo2].Param[2].r + 1)) : pVectorParam[dataNo2].Param[2].s)
        ) - ofs1;
        return ((ofs0 * 2.0f + ofs1 * -2.0f + vec0 + vec1) * (InpRate * InpRate * InpRate)
              + (ofs0 * -3.0f + ofs1 * 3.0f + vec0 * -2.0f - vec1) * (InpRate * InpRate)
              + vec0 * InpRate + ofs0) * 0.00153398083f;
    } else {
        MtVector3 ofs0(
            static_cast<f32>(pVectorParam[DataNo].Param[0].r ? pVectorParam[DataNo].Param[0].s + static_cast<s32>(pRandom[0] % (pVectorParam[DataNo].Param[0].r + 1)) : pVectorParam[DataNo].Param[0].s),
            static_cast<f32>(pVectorParam[DataNo].Param[1].r ? pVectorParam[DataNo].Param[1].s + static_cast<s32>(pRandom[1] % (pVectorParam[DataNo].Param[1].r + 1)) : pVectorParam[DataNo].Param[1].s),
            static_cast<f32>(pVectorParam[DataNo].Param[2].r ? pVectorParam[DataNo].Param[2].s + static_cast<s32>(pRandom[2] % (pVectorParam[DataNo].Param[2].r + 1)) : pVectorParam[DataNo].Param[2].s)
        );
        MtVector3 ofs1(
            static_cast<f32>(pVectorParam[dataNo1].Param[0].r ? pVectorParam[dataNo1].Param[0].s + static_cast<s32>(pRandom[0] % (pVectorParam[dataNo1].Param[0].r + 1)) : pVectorParam[dataNo1].Param[0].s),
            static_cast<f32>(pVectorParam[dataNo1].Param[1].r ? pVectorParam[dataNo1].Param[1].s + static_cast<s32>(pRandom[1] % (pVectorParam[dataNo1].Param[1].r + 1)) : pVectorParam[dataNo1].Param[1].s),
            static_cast<f32>(pVectorParam[dataNo1].Param[2].r ? pVectorParam[dataNo1].Param[2].s + static_cast<s32>(pRandom[2] % (pVectorParam[dataNo1].Param[2].r + 1)) : pVectorParam[dataNo1].Param[2].s)
        );
        return MtVector3(
            ofs0.x * (1.0f - InpRate) + ofs1.x * InpRate,
            ofs0.y * (1.0f - InpRate) + ofs1.y * InpRate,
            ofs0.z * (1.0f - InpRate) + ofs1.z * InpRate
        ) * 0.00153398083f;
    }
}

__attribute__((weak)) MtVector3 nEffect::calcKeyframeFixAngleVector3Spline(u32 KeyframeNum, nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam, u32 LoopFlag, u32* pRandom, u32 DataNo, f32 InpRate) {
    DDON_STUB("nEffect::calcKeyframeFixAngleVector3Spline")
    __builtin_unreachable();
}

MtVector3 nEffect::calcKeyframeFixAngleVector3(nEffect::KEYFRAME_INDEX* pIndex, u32 Frame, u32* pRandom) {
    nEffect::KEYFRAME_FIX_ANGLE_VECTOR3* pVectorParam = reinterpret_cast<nEffect::KEYFRAME_FIX_ANGLE_VECTOR3*>(pIndex->getKeyframeParam());
    nEffect::KeyframeTag tag;
    tag.calcTag(pIndex->KeyframeNum, pIndex->getKeyframeParam(), sizeof(nEffect::KEYFRAME_FIX_ANGLE_VECTOR3), pIndex->LoopFlag, Frame);
    if (tag.getStatus() != 0) {
        return pVectorParam[tag.getDataNo()].calc(pRandom);
    }
    switch (pIndex->InpType) {
    case 3:
        return pVectorParam[tag.getDataNo()].calc(pRandom);
    case 0:
        return ::nEffect::calcKeyframeFixAngleVector3Linear(pIndex->KeyframeNum, pVectorParam, pIndex->LoopFlag, pRandom, tag.getDataNo(), tag.getInpRate());
    case 1:
        return ::nEffect::calcKeyframeFixAngleVector3Hermite(pIndex->KeyframeNum, pVectorParam, pIndex->LoopFlag, pRandom, tag.getDataNo(), tag.getInpRate());
    case 2:
        return ::nEffect::calcKeyframeFixAngleVector3Spline(pIndex->KeyframeNum, pVectorParam, pIndex->LoopFlag, pRandom, tag.getDataNo(), tag.getInpRate());
    }
    return MtVector3::Zero;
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

void nEffect::calcLookAtViewMat(MtMatrix* pViewInvMat, const MtVector3& Pos, const MtVector3& Up, u32 BillboardType) {
    MtVector3 dir = static_cast<MtVector3>(pViewInvMat->m[3]) - Pos;
    MtVector3 axisX;
    MtVector3 axisY;
    MtVector3 axisZ;
    switch (BillboardType) {
    case 10:
        dir.x = 0.0f;
        dir = dir.normalize();
        axisX = MtVector3::AxisX;
        axisY.x = dir.y * axisX.z - dir.z * axisX.y;
        axisY.y = dir.z * axisX.x - dir.x * axisX.z;
        axisY.z = dir.x * axisX.y - dir.y * axisX.x;
        if (axisY == MtVector3::Zero) {
            axisZ.x = axisX.y * static_cast<MtVector3>(pViewInvMat->m[1]).z - axisX.z * static_cast<MtVector3>(pViewInvMat->m[1]).y;
            axisZ.y = axisX.z * static_cast<MtVector3>(pViewInvMat->m[1]).x - axisX.x * static_cast<MtVector3>(pViewInvMat->m[1]).z;
            axisZ.z = axisX.x * static_cast<MtVector3>(pViewInvMat->m[1]).y - axisX.y * static_cast<MtVector3>(pViewInvMat->m[1]).x;
            axisZ = axisZ.normalize();
            axisY.x = axisZ.y * axisX.z - axisZ.z * axisX.y;
            axisY.y = axisZ.z * axisX.x - axisZ.x * axisX.z;
            axisY.z = axisZ.x * axisX.y - axisZ.y * axisX.x;
            axisY = axisY.normalize();
        } else {
            axisY = axisY.normalize();
            axisZ.x = axisX.y * axisY.z - axisX.z * axisY.y;
            axisZ.y = axisX.z * axisY.x - axisX.x * axisY.z;
            axisZ.z = axisX.x * axisY.y - axisX.y * axisY.x;
            axisZ = axisZ.normalize();
        }
        break;
    case 11:
        dir.y = 0.0f;
        dir = dir.normalize();
        axisY = MtVector3::AxisY;
        axisX.x = axisY.y * dir.z - axisY.z * dir.y;
        axisX.y = axisY.z * dir.x - axisY.x * dir.z;
        axisX.z = axisY.x * dir.y - axisY.y * dir.x;
        if (axisX == MtVector3::Zero) {
            axisZ.x = pViewInvMat->m[0].y * axisY.z - pViewInvMat->m[0].z * axisY.y;
            axisZ.y = pViewInvMat->m[0].z * axisY.x - pViewInvMat->m[0].x * axisY.z;
            axisZ.z = pViewInvMat->m[0].x * axisY.y - pViewInvMat->m[0].y * axisY.x;
            axisZ = axisZ.normalize();
            axisX.x = axisY.y * axisZ.z - axisY.z * axisZ.y;
            axisX.y = axisY.z * axisZ.x - axisY.x * axisZ.z;
            axisX.z = axisY.x * axisZ.y - axisY.y * axisZ.x;
            axisX = axisX.normalize();
        } else {
            axisX = axisX.normalize();
            axisZ.x = axisX.y * axisY.z - axisX.z * axisY.y;
            axisZ.y = axisX.z * axisY.x - axisX.x * axisY.z;
            axisZ.z = axisX.x * axisY.y - axisX.y * axisY.x;
            axisZ = axisZ.normalize();
        }
        break;
    case 12:
        axisZ = MtVector3::AxisZ;
        axisX.x = Up.y * dir.z - Up.z * dir.y;
        axisX.y = Up.z * dir.x - Up.x * dir.z;
        axisX.z = Up.x * dir.y - Up.y * dir.x;
        if (axisX == MtVector3::Zero) {
            axisY.x = axisZ.y * static_cast<MtVector3>(pViewInvMat->m[0]).z - axisZ.z * static_cast<MtVector3>(pViewInvMat->m[0]).y;
            axisY.y = axisZ.z * static_cast<MtVector3>(pViewInvMat->m[0]).x - axisZ.x * static_cast<MtVector3>(pViewInvMat->m[0]).z;
            axisY.z = axisZ.x * static_cast<MtVector3>(pViewInvMat->m[0]).y - axisZ.y * static_cast<MtVector3>(pViewInvMat->m[0]).x;
            axisY = axisY.normalize();
            axisX.x = axisY.y * axisZ.z - axisY.z * axisZ.y;
            axisX.y = axisY.z * axisZ.x - axisY.x * axisZ.z;
            axisX.z = axisY.x * axisZ.y - axisY.y * axisZ.x;
        } else {
            axisX = axisX.normalize();
            axisY.x = axisZ.y * axisX.z - axisZ.z * axisX.y;
            axisY.y = axisZ.z * axisX.x - axisZ.x * axisX.z;
            axisY.z = axisZ.x * axisX.y - axisZ.y * axisX.x;
            axisY = axisY.normalize();
        }
        break;
    case 9:
        axisZ = (dir == MtVector3::Zero) ? static_cast<MtVector3>(pViewInvMat->m[2]) : dir.normalize();
        axisX.x = Up.y * axisZ.z - Up.z * axisZ.y;
        axisX.y = Up.z * axisZ.x - Up.x * axisZ.z;
        axisX.z = Up.x * axisZ.y - Up.y * axisZ.x;
        if (axisX == MtVector3::Zero) {
            axisY.x = axisZ.y * static_cast<MtVector3>(pViewInvMat->m[0]).z - axisZ.z * static_cast<MtVector3>(pViewInvMat->m[0]).y;
            axisY.y = axisZ.z * static_cast<MtVector3>(pViewInvMat->m[0]).x - axisZ.x * static_cast<MtVector3>(pViewInvMat->m[0]).z;
            axisY.z = axisZ.x * static_cast<MtVector3>(pViewInvMat->m[0]).y - axisZ.y * static_cast<MtVector3>(pViewInvMat->m[0]).x;
            axisY = axisY.normalize();
            axisX.x = axisY.y * axisZ.z - axisY.z * axisZ.y;
            axisX.y = axisY.z * axisZ.x - axisY.x * axisZ.z;
            axisX.z = axisY.x * axisZ.y - axisY.y * axisZ.x;
            axisX = axisX.normalize();
        } else {
            axisX = axisX.normalize();
            axisY.x = axisZ.y * axisX.z - axisZ.z * axisX.y;
            axisY.y = axisZ.z * axisX.x - axisZ.x * axisX.z;
            axisY.z = axisZ.x * axisX.y - axisZ.y * axisX.x;
            axisY = axisY.normalize();
        }
        break;
    default:
        return;
    }
    pViewInvMat->m[0] = MtVector4(axisX, 0.0f);
    pViewInvMat->m[1] = MtVector4(axisY, 0.0f);
    pViewInvMat->m[2] = MtVector4(axisZ, 0.0f);
}

void nEffect::calcLookAtWorldMat(MtMatrix* pWorldMat, const MtVector3& CamPos, const MtVector3& CamUp) {
    MtVector3 dir = CamPos - static_cast<MtVector3>(pWorldMat->m[3]);
    MtVector3 scale;
    scale.x = sqrtf(pWorldMat->m[0].x * pWorldMat->m[0].x + pWorldMat->m[0].y * pWorldMat->m[0].y + pWorldMat->m[0].z * pWorldMat->m[0].z + pWorldMat->m[0].w * pWorldMat->m[0].w);
    scale.y = sqrtf(pWorldMat->m[1].x * pWorldMat->m[1].x + pWorldMat->m[1].y * pWorldMat->m[1].y + pWorldMat->m[1].z * pWorldMat->m[1].z + pWorldMat->m[1].w * pWorldMat->m[1].w);
    scale.z = sqrtf(pWorldMat->m[2].x * pWorldMat->m[2].x + pWorldMat->m[2].y * pWorldMat->m[2].y + pWorldMat->m[2].z * pWorldMat->m[2].z + pWorldMat->m[2].w * pWorldMat->m[2].w);
    MtVector3 axisX;
    MtVector3 axisY;
    MtVector3 axisZ;
    axisZ = (dir == MtVector3::Zero) ? static_cast<MtVector3>(pWorldMat->m[2]) : dir.normalize();
    axisX.x = CamUp.y * axisZ.z - CamUp.z * axisZ.y;
    axisX.y = CamUp.z * axisZ.x - CamUp.x * axisZ.z;
    axisX.z = CamUp.x * axisZ.y - CamUp.y * axisZ.x;
    if (axisX == MtVector3::Zero) {
        axisY.x = axisZ.y * static_cast<MtVector3>(pWorldMat->m[0]).z - axisZ.z * static_cast<MtVector3>(pWorldMat->m[0]).y;
        axisY.y = axisZ.z * static_cast<MtVector3>(pWorldMat->m[0]).x - axisZ.x * static_cast<MtVector3>(pWorldMat->m[0]).z;
        axisY.z = axisZ.x * static_cast<MtVector3>(pWorldMat->m[0]).y - axisZ.y * static_cast<MtVector3>(pWorldMat->m[0]).x;
        axisY = axisY.normalize();
        axisX.x = axisY.y * axisZ.z - axisY.z * axisZ.y;
        axisX.y = axisY.z * axisZ.x - axisY.x * axisZ.z;
        axisX.z = axisY.x * axisZ.y - axisY.y * axisZ.x;
        axisX = axisX.normalize();
    } else {
        axisX = axisX.normalize();
        axisY.x = axisZ.y * axisX.z - axisZ.z * axisX.y;
        axisY.y = axisZ.z * axisX.x - axisZ.x * axisX.z;
        axisY.z = axisZ.x * axisX.y - axisZ.y * axisX.x;
        axisY = axisY.normalize();
    }
    pWorldMat->m[0] = MtVector4(axisX.x * scale.x, axisX.y * scale.x, axisX.z * scale.x, 0.0f);
    pWorldMat->m[1] = MtVector4(axisY.x * scale.y, axisY.y * scale.y, axisY.z * scale.y, 0.0f);
    pWorldMat->m[2] = MtVector4(axisZ.x * scale.z, axisZ.y * scale.z, axisZ.z * scale.z, 0.0f);
}

