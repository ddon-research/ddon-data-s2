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

bool nDDOMath::checkFloat(f32 value) {
    if (!isfinite(value)) {
        return false;
    }
    return !isnan(value);
}

f32 nDDOMath::getLength(const MtVector3& v0, const MtVector3& v1) {
    MtVector3 vec = v1 - v0;
    return vec.length();
}

f32 nDDOMath::getLengthXZ(const MtVector3& v0, const MtVector3& v1) {
    MtVector3 vec(v1.x - v0.x, 0.0f, v1.z - v0.z);
    return vec.length();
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

f32 nDDOMath::getTargetRadianY(const MtVector3& v0, const MtVector3& v1) {
    MtVector3 vec = (v0 - v1).normalize();
    return clampRadian(atan2f(vec.x, vec.z));
}

f32 nDDOMath::getRadianDifference(f32 rad1, f32 rad2) {
    f32 dist;
    if (rad1 * rad2 < 0.0f) {
        if (rad1 < 0.0f) {
            rad1 += 6.2831855f;
        }
        if (rad2 < 0.0f) {
            rad2 += 6.2831855f;
        }
        dist = rad1 - rad2;
        if (fabsf(dist) > 3.1415927f) {
            if (rad2 > rad1) {
                rad2 = rad2 - rad1;
                rad1 = 6.2831855f;
            } else {
                rad1 = dist;
                rad2 = 6.2831855f;
            }
        }
    }
    dist = rad1 - rad2;
    return dist;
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

f32 nDDOMath::calcYZAngle(const MtVector3& v0, const MtVector3& v1) {
    const f32 t0 = v1.x;
    const f32 t1 = v1.z;
    const f32 t2 = v0.x;
    const f32 t3 = v0.z;
    float t4 = atan2f(t0 - t2, t1 - t3);
    if (t4 >= 0.0f) {
        if ((t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f)))) >= 3.1415927f) {
            const f32 t5 = v1.y;
            const f32 t6 = v0.y;
            float t8 = _FSin(-(-6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f))))), 0u, 0);
            float t9 = _FSin(-(-6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f))))), 1u, 0);
            if ((1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3)))) != 0.0f) {
                f32 angY = atan2f((0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))), (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            } else {
                f32 angY = atan2f(0.0f * (0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))), 0.0f * (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            }
        } else {
            const f32 t5 = v1.y;
            const f32 t6 = v0.y;
            float t8 = _FSin(-(t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f)))), 0u, 0);
            float t9 = _FSin(-(t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f)))), 1u, 0);
            if ((1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3)))) != 0.0f) {
                f32 angY = atan2f((0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))), (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            } else {
                f32 angY = atan2f(0.0f * (0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))), 0.0f * (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            }
        }
    } else {
        if ((6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f))))) >= 3.1415927f) {
            const f32 t5 = v1.y;
            const f32 t6 = v0.y;
            float t8 = _FSin(-(-6.2831855f + (6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f)))))), 0u, 0);
            float t9 = _FSin(-(-6.2831855f + (6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f)))))), 1u, 0);
            if ((1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3)))) != 0.0f) {
                f32 angY = atan2f((0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))), (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            } else {
                f32 angY = atan2f(0.0f * (0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))), 0.0f * (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            }
        } else {
            const f32 t5 = v1.y;
            const f32 t6 = v0.y;
            float t8 = _FSin(-(6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f))))), 0u, 0);
            float t9 = _FSin(-(6.2831855f + (t4 - (6.2831855f * static_cast<float>(static_cast<int>(t4 / 6.2831855f))))), 1u, 0);
            if ((1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3)))) != 0.0f) {
                f32 angY = atan2f((0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))), (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))) * (1.0f / (1.0f + (((0.0f * (t0 - t2)) + (0.0f * (t5 - t6))) + (0.0f * (t1 - t3))))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            } else {
                f32 angY = atan2f(0.0f * (0.0f + (((t5 - t6) + (0.0f * (t0 - t2))) + (0.0f * (t1 - t3)))), 0.0f * (0.0f + (((0.0f * (t5 - t6)) - (t8 * (t0 - t2))) + (t9 * (t1 - t3)))));
                if (-0.0f >= angY) {
                    if (((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))) >= 3.1415927f) {
                        return -6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    } else {
                        return (-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)));
                    }
                } else {
                    if ((6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))))) >= 3.1415927f) {
                        return -6.2831855f + (6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f)))));
                    } else {
                        return 6.2831855f + ((-angY) - (6.2831855f * static_cast<float>(static_cast<int>((-angY) / 6.2831855f))));
                    }
                }
            }
        }
    }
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

bool nDDOMath::isFront(const MtVector3& Pos0, const MtVector3& Pos1, const MtMatrix& MyWorldMatrix, f32 rangeAngY) {
    MtVector3 dir = Pos1 - Pos0;
    dir.y = 0.0f;
    if (dir.lengthSq() > 1.1920929e-07f) {
        dir = dir.normalizeFast();
        f32 ip = MtVector3(MyWorldMatrix.m[2]).innerProduct(dir);
        if (ip >= cosf(rangeAngY)) {
            return true;
        }
    }
    return false;
}

bool nDDOMath::isFront(const MtVector3& Pos0, const MtVector3& Pos1, f32 myAngY, f32 rangeAngY) {
    MtMatrix Mat;
    Mat.setRotateY(myAngY);
    bool res = isFront(Pos0, Pos1, Mat, rangeAngY);
    return res;
}

bool nDDOMath::isRange(const MtVector3& Pos0, const MtVector3& Pos1, f32 myAngY, f32 rangeAngY0, f32 rangeAngY1) {
    MtMatrix Mat;
    Mat.setRotateY(myAngY);
    bool res = isRange(Pos0, Pos1, Mat, rangeAngY0, rangeAngY1);
    return res;
}

bool nDDOMath::isRange(const MtVector3& Pos0, const MtVector3& Pos1, const MtMatrix& MyWorldMatrix, f32 rangeAngY0, f32 rangeAngY1) {
    MtMatrix MidMat, IMidMat;
    MtVector3 v0, v1, vmid, op;
    MtVector3 p0;
    MtVector3 dir;
    v0 = MtVector3(sinf(rangeAngY0), 0.0f, cosf(rangeAngY0));
    v1 = MtVector3(sinf(rangeAngY1), 0.0f, cosf(rangeAngY1));
    op = v0.outerProduct(v1);
    if (op.y > 0.001f) {
        vmid = v0 + v1;
        vmid = vmid.normalizeFast();
        calcRotateVectorYZ(MidMat, MtVector3::AxisY, vmid);
    } else if (op.y < -0.001f) {
        vmid = -(v0 + v1);
        calcRotateVectorYZ(MidMat, MtVector3::AxisY, vmid);
    } else {
        calcRotateVectorYX(MidMat, MtVector3::AxisY, v1);
    }
    IMidMat = MidMat.inverseFast();
    p0 = v0.transformNormal(IMidMat);
    dir = Pos1 - Pos0;
    if (dir.lengthSq() > 1.1920929e-07f) {
        dir = dir.normalizeFast();
        dir = dir.transformNormal(MyWorldMatrix.inverseFast() * IMidMat);
        if (dir.z >= p0.z) {
            return true;
        }
    }
    return false;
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

const MtQuaternion nDDOMath::lerpConstant(const MtQuaternion& q0, const MtQuaternion& q1, f32 rad) {
    MtQuaternion qd = q1 * q0.inverse();
    MtQuaternion qd2;
    MtQuaternion q;
    MtVector3 v(qd.x, qd.y, qd.z);
    if (qd.w < 0.0f) {
        qd.w = -qd.w;
        v = v * -1.0f;
    }
    f32 cs0 = qd.w;
    if (cs0 > 1.0f) {
        cs0 = 1.0f;
    }
    if (cs0 < -1.0f) {
        cs0 = -1.0f;
    }
    const f32 rad0 = acos(cs0) * 2.0f;
    if (rad < 0.0f) {
        rad = 0.0f;
    }
    f32 rad1;
    if (rad <= rad0) {
        rad1 = rad;
    } else {
        rad1 = rad0;
    }
    if (rad > rad1) {
        q = q1;
    } else {
        const f32 rad2 = rad1 * 0.5f;
        const f32 cs1 = cosf(rad2);
        const f32 sn1 = sinf(rad2);
        qd2.w = cs1;
        const f32 vlen = v.lengthSq();
        if (vlen > 1.1920929e-07f) {
            v.setLength(sn1);
            qd2.x = v.x;
            qd2.y = v.y;
            qd2.z = v.z;
        } else {
            qd2.x = 0.0f;
            qd2.y = 0.0f;
            qd2.z = 0.0f;
        }
        qd2 = qd2.normalize();
        q = qd2 * q0;
    }
    return q;
}

const MtVector3 nDDOMath::lerpConstant(const MtVector3& v0, const MtVector3& v1, f32 diff) {
    MtVector3 ret;
    MtVector3 d = v1 - v0;
    f32 len = d.length();
    if (len > 0.1f) {
        if (diff > len) {
            ret = v1;
        } else {
            ret = v0 + d.normalizeFast() * diff;
        }
    } else {
        ret = v0;
    }
    return ret;
}

f32 nDDOMath::getDifference(f32 ang1, f32 ang2) {
    f32 dist;
    if (ang1 * ang2 < 0.0f) {
        if (ang1 < 0.0f) {
            ang1 += 6.2831855f;
        }
        if (ang2 < 0.0f) {
            ang2 += 6.2831855f;
        }
        dist = ang1 - ang2;
        if (fabsf(dist) > 3.1415927f) {
            if (ang2 > ang1) {
                ang2 = ang2 - ang1;
                ang1 = 6.2831855f;
            } else {
                ang1 = dist;
                ang2 = 6.2831855f;
            }
        }
    }
    dist = ang1 - ang2;
    return dist;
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

MtVector3 nDDOMath::lerp(MtVector3& v0, MtVector3& v2, f32 rate) {
    MtVector3 ReturnVal;
    ReturnVal.pad_ = 0.0f;
    ReturnVal.x = (v0.x * (1.0f - rate)) + (v2.x * rate);
    ReturnVal.y = (v0.y * (1.0f - rate)) + (v2.y * rate);
    ReturnVal.z = (v0.z * (1.0f - rate)) + (v2.z * rate);
    return ReturnVal;
}

const MtQuaternion nDDOMath::calcQuaternionFromRotationX(f32 AngleX) {
    MtQuaternion q;
    q.x = _FSin(0.5f * AngleX, 0u, 0);
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = _FSin(0.5f * AngleX, 1u, 0);
    return q;
}

const MtQuaternion nDDOMath::calcQuaternionFromRotationY(f32 AngleY) {
    MtQuaternion q;
    q.x = 0.0f;
    q.y = _FSin(0.5f * AngleY, 0u, 0);
    q.z = 0.0f;
    q.w = _FSin(0.5f * AngleY, 1u, 0);
    return q;
}

const MtQuaternion nDDOMath::calcQuaternionFromRotationZ(f32 AngleZ) {
    MtQuaternion q;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = _FSin(0.5f * AngleZ, 0u, 0);
    q.w = _FSin(0.5f * AngleZ, 1u, 0);
    return q;
}

const MtQuaternion nDDOMath::calcQuaternionFromRotationXYZ(f32 rotx, f32 roty, f32 rotz) {
    const MtQuaternion qx = calcQuaternionFromRotationX(rotx);
    const MtQuaternion qy = calcQuaternionFromRotationY(roty);
    const MtQuaternion qz = calcQuaternionFromRotationZ(rotz);
    const MtQuaternion q = qz * (qy * qx);
    return q;
}

f32 nDDOMath::accelerate(f32 speed, f32 acc) {
    return !(0.0f > (speed + acc)) ? (speed + acc) : 0.0f;
}

const MtVector3 nDDOMath::accelerateXZ(const MtVector3& vel, f32 acc) {
    f32 vy = vel.y;
    MtVector3 vxz(vel.x, 0.0f, vel.z);
    f32 speed = sqrtf(vxz.x * vxz.x + vxz.y * vxz.y + vxz.z * vxz.z);
    f32 spd = speed + acc;
    spd = 0.0f > spd ? 0.0f : spd;
    if (spd > 0.0f) {
        f32 rhl = spd * (1.0f / speed);
        vxz.x *= rhl;
        vxz.z *= rhl;
    } else {
        vxz = MtVector3::Zero;
    }
    return MtVector3(vxz.x, vy, vxz.z);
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

bool nDDOMath::isOppositeVec(const MtVector3& vec1, const MtVector3& vec2, f32 angle) {
    const f32 t0 = vec1.x;
    const f32 t1 = vec1.z;
    float t2 = 1.1920929e-7f;
    if (((0.0f + (t0 * t0)) + (t1 * t1)) > t2) {
        const f32 t3 = vec2.x;
        const f32 t4 = vec2.z;
        float t5 = 1.1920929e-7f;
        if (((0.0f + (t3 * t3)) + (t4 * t4)) > t5) {
            float t6 = 1.0f;
            float t8 = _FSin(angle, 1u, 0);
            if (t8 >= ((((0.0f * (t6 / __builtin_sqrtf((0.0f + (t0 * t0)) + (t1 * t1)))) * (0.0f * (t6 / __builtin_sqrtf((0.0f + (t3 * t3)) + (t4 * t4))))) + ((t0 * (t6 / __builtin_sqrtf((0.0f + (t0 * t0)) + (t1 * t1)))) * (t3 * (t6 / __builtin_sqrtf((0.0f + (t3 * t3)) + (t4 * t4)))))) + ((t1 * (t6 / __builtin_sqrtf((0.0f + (t0 * t0)) + (t1 * t1)))) * (t4 * (t6 / __builtin_sqrtf((0.0f + (t3 * t3)) + (t4 * t4))))))) {
                return true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool nDDOMath::isOpposite(const MtMatrix& mat1, const MtMatrix& mat2, f32 angle) {
    if (isFront(MtVector3(mat1.m[3]), MtVector3(mat2.m[3]), mat1, angle) && isOppositeVec(MtVector3(mat1.m[2]), MtVector3(mat2.m[2]), angle)) {
        return true;
    }
    return false;
}

MtVector3 nDDOMath::getMatrixAngle(MtMatrix& mat, u32 order) {
    switch (order) {
        case 0:
        {
            return mat.eulerAngleXYZ();
        }
        case 1:
        {
            return mat.eulerAngleXZY();
        }
        case 2:
        {
            return mat.eulerAngleYXZ();
        }
        case 3:
        {
            return mat.eulerAngleYZX();
        }
        case 4:
        {
            return mat.eulerAngleZXY();
        }
        case 5:
        {
            return mat.eulerAngleZYX();
        }
        default:
        {
            return MtVector3::Zero;
        }
    }
}

f32 nDDOMath::getAngleFromVector(const MtVector3& v) {
    MtVector3 dir(v.x, 0.0f, v.z);
    f32 AngY = 0.0f;
    if (dir.lengthSq() > 1.1920929e-07f) {
        dir.setLength(1.0f);
        AngY = atan2f(dir.x, dir.z);
    }
    return AngY;
}

MtVector3 nDDOMath::getVectorFromAngle(f32 rad) {
    MtVector3 v;
    v.x = sin(rad);
    v.y = 0.0f;
    v.z = cos(rad);
    return v;
}

MtVector3 nDDOMath::alignVectorXZ(const MtVector3& OrgVec, const MtVector3& Dir) {
    MtVector3 Res(OrgVec);
    MtVector3 d(Dir.x, 0.0f, Dir.z);
    if (d.lengthSq() > 0.0001f) {
        f32 y = Res.y;
        MtVector3 OrgVecXZ(Res.x, 0.0f, Res.z);
        f32 len = OrgVecXZ.length();
        if (len >= 0.01f) {
            d.setLength(len);
            Res.x = d.x;
            Res.y = y;
            Res.z = d.z;
        }
    }
    return Res;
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

void nDDOMath::closest(const MtVector3& pos, const MtSphere& sphere, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    const f32 t0 = sphere.pos.x;
    const f32 t1 = sphere.pos.y;
    const f32 t2 = sphere.pos.z;
    const f32 t3 = pos.x;
    const f32 t4 = pos.y;
    const f32 t5 = pos.z;
    if (__builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))) > 0.0f) {
        const f32 t6 = sphere.r;
        ResultHitPos.x = t0 + ((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
        ResultHitPos.y = t1 + ((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
        ResultHitPos.z = t2 + ((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))));
        ResultHitPos.pad_ = 0.0f;
        ResultHitNormal.x = ((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * (1.0f / __builtin_sqrtf(((((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))))) + (((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))) + (((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))));
        ResultHitNormal.y = ((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * (1.0f / __builtin_sqrtf(((((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))))) + (((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))) + (((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))));
        ResultHitNormal.z = ((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * (1.0f / __builtin_sqrtf(((((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t3 - t0) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2))))))) + (((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t4 - t1) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))) + (((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))) * ((t5 - t2) * (t6 * (1.0f / __builtin_sqrtf((((t3 - t0) * (t3 - t0)) + ((t4 - t1) * (t4 - t1))) + ((t5 - t2) * (t5 - t2)))))))));
        ResultHitNormal.pad_ = 0.0f;
    } else {
        ResultHitPos.x = t3;
        ResultHitPos.y = t4;
        ResultHitPos.z = t5;
        ResultHitPos.pad_ = 0.0f;
        ResultHitNormal.x = MtVector3::AxisY.x;
        ResultHitNormal.y = MtVector3::AxisY.y;
        ResultHitNormal.z = MtVector3::AxisY.z;
        ResultHitNormal.pad_ = 0.0f;
    }
}

__attribute__((weak)) void nDDOMath::closest(const MtVector3& pos, const MtCapsule& capsule, MtVector3& ResultHitPos, MtVector3& ResultHitNormal) {
    DDON_STUB("nDDOMath::closest")
    /* stub */
}

MtVector2 nDDOMath::calcRotateVec2(const MtVector2& v2Dir, f32 fRot) {
    MtVector2 v2Ret;
    const f32 t0 = v2Dir.x;
    float t1 = _FSin(fRot, 1u, 0);
    const f32 t2 = v2Dir.y;
    float t3 = _FSin(fRot, 0u, 0);
    v2Ret.x = (t0 * t1) - (t2 * t3);
    v2Ret.y = (v2Dir.x * t3) + (v2Dir.y * t1);
    return v2Ret;
}

MtVector3 nDDOMath::normalizeOwnerXZ(const MtVector3& vec, uCoord& owner) {
    MtVector3 dir(vec);
    dir.y = 0.0f;
    if (dir.length() <= 1.1920929e-07f) {
        dir = owner.getQuat().getDirection();
        dir.y = 0.0f;
    }
    return dir.normalizeFast();
}

f32 nDDOMath::getLengthSqXZ(const MtVector3& pos1, const MtVector3& pos2) {
    return (0.0f + ((pos1.x - pos2.x) * (pos1.x - pos2.x))) + ((pos1.z - pos2.z) * (pos1.z - pos2.z));
}

