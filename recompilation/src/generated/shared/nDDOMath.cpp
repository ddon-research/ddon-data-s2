// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "nDDOMath.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtRandom.h"
#include "../../XFramework/uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) bool nDDOMath::checkFloat(f32 value) {
    if (!isfinite(value)) {
        return false;
    }
    return !isnan(value);
}

__attribute__((weak)) f32 nDDOMath::getLength(const MtVector3& v0, const MtVector3& v1) {
    DDON_STUB("nDDOMath::getLength")
    return {};
}

__attribute__((weak)) f32 nDDOMath::getLengthXZ(const MtVector3& v0, const MtVector3& v1) {
    DDON_STUB("nDDOMath::getLengthXZ")
    return {};
}

f32 nDDOMath::clampRadian(f32 rad) {
    if (rad >= 0.0f) {
        if ((rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f)))) >= 3.1415927f) {
            return -6.2831855f + (rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f))));
        } else {
            return rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f)));
        }
    } else {
        if ((6.2831855f + (rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f))))) >= 3.1415927f) {
            return -6.2831855f + (6.2831855f + (rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f)))));
        } else {
            return 6.2831855f + (rad - (6.2831855f * static_cast<float>(static_cast<int>(rad / 6.2831855f))));
        }
    }
}

__attribute__((weak)) f32 nDDOMath::getTargetRadianY(const MtVector3& v0, const MtVector3& v1) {
    DDON_STUB("nDDOMath::getTargetRadianY")
    return {};
}

__attribute__((weak)) f32 nDDOMath::getRadianDifference(f32 rad1, f32 rad2) {
    DDON_STUB("nDDOMath::getRadianDifference")
    return {};
}

__attribute__((weak)) MtVector3 nDDOMath::calcVelocityXZ(f32 speed, f32 rotY) {
    DDON_STUB("nDDOMath::calcVelocityXZ")
    __builtin_unreachable();
}

f32 nDDOMath::calcAngLimit(f32 ang) {
    if (ang >= 0.0f) {
        if ((ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)))) >= 3.1415927f) {
            return -6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))));
        } else {
            return ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)));
        }
    } else {
        if ((6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))))) >= 3.1415927f) {
            return -6.2831855f + (6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)))));
        } else {
            return 6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))));
        }
    }
}

f32 nDDOMath::calcXZAngle(const MtVector3& v0, const MtVector3& v1) {
    f32 ang = atan2f(v1.x - v0.x, v1.z - v0.z);
    if (ang >= 0.0f) {
        if ((ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)))) >= 3.1415927f) {
            return -6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))));
        } else {
            return ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)));
        }
    } else {
        if ((6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))))) >= 3.1415927f) {
            return -6.2831855f + (6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f)))));
        } else {
            return 6.2831855f + (ang - (6.2831855f * static_cast<float>(static_cast<int>(ang / 6.2831855f))));
        }
    }
}

__attribute__((weak)) f32 nDDOMath::calcYZAngle(const MtVector3& v0, const MtVector3& v1) {
    DDON_STUB("nDDOMath::calcYZAngle")
    return {};
}

f32 nDDOMath::calcAngle(const MtVector3& v0, const MtVector3& v1) {
        f32 cos = ((v1.x * v0.x) + (v1.y * v0.y) + (v1.z * v0.z)) / (sqrtf(((v0.x * v0.x) + (v0.y * v0.y)) + (v0.z * v0.z)) * sqrtf(((v1.x * v1.x) + (v1.y * v1.y)) + (v1.z * v1.z)));
        cos = (cos > 1.0f) ? 1.0f : cos;
        cos = (cos < -1.0f) ? -1.0f : cos;
        return acosf(cos);
}

__attribute__((weak)) f32 nDDOMath::calcAngleSign(const MtVector3& v0, const MtVector3& v1, const MtVector3& Axis) {
    DDON_STUB("nDDOMath::calcAngleSign")
    return {};
}

__attribute__((weak)) bool nDDOMath::isFront(const MtVector3& Pos0, const MtVector3& Pos1, const MtMatrix& MyWorldMatrix, f32 rangeAngY) {
    DDON_STUB("nDDOMath::isFront")
    return {};
}

__attribute__((weak)) bool nDDOMath::isFront(const MtVector3& Pos0, const MtVector3& Pos1, f32 myAngY, f32 rangeAngY) {
    DDON_STUB("nDDOMath::isFront")
    return {};
}

__attribute__((weak)) bool nDDOMath::isRange(const MtVector3& Pos0, const MtVector3& Pos1, f32 myAngY, f32 rangeAngY0, f32 rangeAngY1) {
    DDON_STUB("nDDOMath::isRange")
    return {};
}

__attribute__((weak)) bool nDDOMath::isRange(const MtVector3& Pos0, const MtVector3& Pos1, const MtMatrix& MyWorldMatrix, f32 rangeAngY0, f32 rangeAngY1) {
    DDON_STUB("nDDOMath::isRange")
    return {};
}

bool nDDOMath::isInSide(const MtVector3& Pos0, const MtVector3& Pos1, f32 range, f32 min) {
    if (min > 1.1920929e-7f) {
        if ((min * min) > ((((Pos1.x - Pos0.x) * (Pos1.x - Pos0.x)) + ((Pos1.y - Pos0.y) * (Pos1.y - Pos0.y))) + ((Pos1.z - Pos0.z) * (Pos1.z - Pos0.z)))) {
            return false;
        }
    }
    return (range * range) >= ((((Pos1.x - Pos0.x) * (Pos1.x - Pos0.x)) + ((Pos1.y - Pos0.y) * (Pos1.y - Pos0.y))) + ((Pos1.z - Pos0.z) * (Pos1.z - Pos0.z)));
}

bool nDDOMath::isInSideXZ(const MtVector3& Pos0, const MtVector3& Pos1, f32 range, f32 min) {
    if (min > 1.1920929e-7f) {
        if ((min * min) > (((Pos1.x - Pos0.x) * (Pos1.x - Pos0.x)) + ((Pos1.z - Pos0.z) * (Pos1.z - Pos0.z)))) {
            return false;
        }
    }
    return (range * range) >= (((Pos1.x - Pos0.x) * (Pos1.x - Pos0.x)) + ((Pos1.z - Pos0.z) * (Pos1.z - Pos0.z)));
}

__attribute__((weak)) const MtQuaternion nDDOMath::lerpConstant(const MtQuaternion& q0, const MtQuaternion& q1, f32 rad) {
    DDON_STUB("nDDOMath::lerpConstant")
    __builtin_unreachable();
}

__attribute__((weak)) const MtVector3 nDDOMath::lerpConstant(const MtVector3& v0, const MtVector3& v1, f32 diff) {
    DDON_STUB("nDDOMath::lerpConstant")
    __builtin_unreachable();
}

__attribute__((weak)) f32 nDDOMath::getDifference(f32 ang1, f32 ang2) {
    DDON_STUB("nDDOMath::getDifference")
    return {};
}

__attribute__((weak)) f32 nDDOMath::lerpAngleConstant(f32 CurrentAngle, f32 TargetAngle, f32 max) {
    DDON_STUB("nDDOMath::lerpAngleConstant")
    return {};
}

u32 nDDOMath::lerp(u32 a, u32 b, f32 rate) {
    return static_cast<unsigned int>(static_cast<long>(((1.0 - static_cast<double>(rate)) * static_cast<double>(a)) + (static_cast<double>(b) * static_cast<double>(rate))));
}

f32 nDDOMath::lerp(f32 a, f32 b, f32 rate) {
    return (a * (1.0f - rate)) + (b * rate);
}

__attribute__((weak)) MtVector3 nDDOMath::lerp(MtVector3& v0, MtVector3& v2, f32 rate) {
    DDON_STUB("nDDOMath::lerp")
    __builtin_unreachable();
}

__attribute__((weak)) const MtQuaternion nDDOMath::calcQuaternionFromRotationX(f32 AngleX) {
    DDON_STUB("nDDOMath::calcQuaternionFromRotationX")
    __builtin_unreachable();
}

__attribute__((weak)) const MtQuaternion nDDOMath::calcQuaternionFromRotationY(f32 AngleY) {
    DDON_STUB("nDDOMath::calcQuaternionFromRotationY")
    __builtin_unreachable();
}

__attribute__((weak)) const MtQuaternion nDDOMath::calcQuaternionFromRotationZ(f32 AngleZ) {
    DDON_STUB("nDDOMath::calcQuaternionFromRotationZ")
    __builtin_unreachable();
}

__attribute__((weak)) const MtQuaternion nDDOMath::calcQuaternionFromRotationXYZ(f32 rotx, f32 roty, f32 rotz) {
    DDON_STUB("nDDOMath::calcQuaternionFromRotationXYZ")
    __builtin_unreachable();
}

__attribute__((weak)) f32 nDDOMath::accelerate(f32 speed, f32 acc) {
    DDON_STUB("nDDOMath::accelerate")
    return {};
}

__attribute__((weak)) const MtVector3 nDDOMath::accelerateXZ(const MtVector3& vel, f32 acc) {
    DDON_STUB("nDDOMath::accelerateXZ")
    __builtin_unreachable();
}

f32 nDDOMath::random(f32 min, f32 max) {
    return min + ((max - min) * (2.3283064e-10f * static_cast<float>(MtRandom::instance.nrand())));
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorXY(MtMatrix& mat, const MtVector3& DirX, const MtVector3& UpY, const MtVector3& UpY2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorXY")
    return {};
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorXZ(MtMatrix& mat, const MtVector3& DirX, const MtVector3& UpZ, const MtVector3& UpZ2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorXZ")
    return {};
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorYX(MtMatrix& mat, const MtVector3& DirY, const MtVector3& UpX, const MtVector3& UpX2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorYX")
    return {};
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorYZ(MtMatrix& mat, const MtVector3& DirY, const MtVector3& UpZ, const MtVector3& UpZ2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorYZ")
    return {};
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorZX(MtMatrix& mat, const MtVector3& DirZ, const MtVector3& UpX, const MtVector3& UpX2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorZX")
    return {};
}

__attribute__((weak)) bool nDDOMath::calcRotateVectorZY(MtMatrix& mat, const MtVector3& DirZ, const MtVector3& UpY, const MtVector3& UpY2, const MtVector3& Pos) {
    DDON_STUB("nDDOMath::calcRotateVectorZY")
    return {};
}

bool nDDOMath::calcRotateVectorYZ(MtQuaternion& q, const MtVector3& DirY, const MtVector3& UpZ) {
    MtMatrix mat;
    bool t0 = nDDOMath::calcRotateVectorYZ(mat, DirY, UpZ, MtVector3::Zero, MtVector3::Zero);
    if (t0) {
        q.setRotationMatrix(mat);
    }
    return t0;
}

bool nDDOMath::calcRotateVectorZY(MtQuaternion& q, const MtVector3& DirZ, const MtVector3& UpY) {
    MtMatrix mat;
    bool t0 = nDDOMath::calcRotateVectorZY(mat, DirZ, UpY, MtVector3::Zero, MtVector3::Zero);
    if (t0) {
        q.setRotationMatrix(mat);
    }
    return t0;
}

__attribute__((weak)) bool nDDOMath::isOppositeVec(const MtVector3& vec1, const MtVector3& vec2, f32 angle) {
    DDON_STUB("nDDOMath::isOppositeVec")
    return {};
}

__attribute__((weak)) bool nDDOMath::isOpposite(const MtMatrix& mat1, const MtMatrix& mat2, f32 angle) {
    DDON_STUB("nDDOMath::isOpposite")
    return {};
}

__attribute__((weak)) MtVector3 nDDOMath::getMatrixAngle(MtMatrix& mat, u32 order) {
    DDON_STUB("nDDOMath::getMatrixAngle")
    __builtin_unreachable();
}

__attribute__((weak)) f32 nDDOMath::getAngleFromVector(const MtVector3& v) {
    DDON_STUB("nDDOMath::getAngleFromVector")
    return {};
}

__attribute__((weak)) MtVector3 nDDOMath::getVectorFromAngle(f32 rad) {
    DDON_STUB("nDDOMath::getVectorFromAngle")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nDDOMath::alignVectorXZ(const MtVector3& OrgVec, const MtVector3& Dir) {
    DDON_STUB("nDDOMath::alignVectorXZ")
    __builtin_unreachable();
}

f32 nDDOMath::dd_acos(f32 cs) {
    if (-1.0f > cs) {
        return acosf(-1.0f);
    } else {
        if (cs > 1.0f) {
            return acosf(1.0f);
        } else {
            return acosf(cs);
        }
    }
}

__attribute__((weak)) void nDDOMath::closest(const MtVector3& pos, const MtSphere& sphere, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    DDON_STUB("nDDOMath::closest")
    /* stub */
}

__attribute__((weak)) void nDDOMath::closest(const MtVector3& pos, const MtCapsule& capsule, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    DDON_STUB("nDDOMath::closest")
    /* stub */
}

__attribute__((weak)) MtVector2 nDDOMath::calcRotateVec2(const MtVector2& v2Dir, f32 fRot) {
    DDON_STUB("nDDOMath::calcRotateVec2")
    __builtin_unreachable();
}

__attribute__((weak)) MtVector3 nDDOMath::normalizeOwnerXZ(const MtVector3& vec, uCoord& owner) {
    DDON_STUB("nDDOMath::normalizeOwnerXZ")
    __builtin_unreachable();
}

__attribute__((weak)) f32 nDDOMath::getLengthSqXZ(const MtVector3& pos1, const MtVector3& pos2) {
    DDON_STUB("nDDOMath::getLengthSqXZ")
    return {};
}

