// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uModel.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "nMotion.h"
#include "rModel.h"
#include "sCollision.h"
#include "uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) bool uModel::adjustFoot(uModel::Joint* pjnt, const MtVector3& world_rootpos) {
    DDON_STUB("uModel::adjustFoot")
    return {};
}

void uModel::calcBuiltInIK() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->getJointNum() == 0) {
        return;
    }
    
    f32 t = 1.0f - MtVector3(mBasePlane).innerProduct(MtVector3::AxisY);
    if (t < 0.0f) {
        t = 0.0f;
    }
    f32 wfactor = mWaistAdjustCurve.easeIn(t) * mWaistAdjustFactor - mWaistOffset;
    if (mWaistAdjust < wfactor) {
        mWaistAdjust += mWaistAdjustSpeed;
        if (mWaistAdjust > wfactor) {
            mWaistAdjust = wfactor;
        }
    }
    if (mWaistAdjust > wfactor) {
        mWaistAdjust -= mWaistAdjustSpeed;
        if (mWaistAdjust < wfactor) {
            mWaistAdjust = wfactor;
        }
    }
    wfactor = mWaistAdjust;
    
    MtMatrix lmat = mLmat;
    lmat.m[3].y -= wfactor;
    
    u32 n = mJointNum;
    for (u32 i = 0; i < n; i++) {
        Joint* pwk = &mJoint[i];
        switch (pwk->getType()) {
            case 41:
                calcIkFoot2(lmat, pwk->getNo(), 1.0f, 1.0f, true);
                break;
            case 43:
                calcIkFoot3(lmat, pwk->getNo(), 1.0f);
                break;
            case 42:
                calcIkFoot3(lmat, pwk->getNo(), -1.0f);
                break;
            case 3:
                calcIkFoot(lmat, pwk->getNo(), 1.0f, 1.0f);
                break;
            case 4:
                calcIkFoot(lmat, pwk->getNo(), -1.0f, 1.0f);
                break;
            case 7:
                calcIkFoot2(lmat, pwk->getNo(), 1.0f, 1.0f, false);
                break;
            case 8:
                calcIkFoot2(lmat, pwk->getNo(), -1.0f, 1.0f, false);
                break;
            case 9:
                calcIkFoot2(lmat, pwk->getNo(), 1.0f, -1.0f, false);
                break;
            case 10:
                calcIkFoot2(lmat, pwk->getNo(), -1.0f, -1.0f, false);
                break;
            case 5:
                calcIkHand(lmat, pwk->getNo(), 1.0f, true, false);
                break;
            case 6:
                calcIkHand(lmat, pwk->getNo(), -1.0f, true, false);
                break;
            case 44:
                calcIkHand(lmat, pwk->getNo(), 1.0f, true, true);
                break;
            case 45:
                calcIkHand(lmat, pwk->getNo(), -1.0f, true, true);
                break;
            case 21:
                calcIkHand(lmat, pwk->getNo(), 1.0f, false, false);
                break;
            case 22:
                calcIkHand(lmat, pwk->getNo(), -1.0f, false, false);
                break;
            case 46:
                calcIkHand(lmat, pwk->getNo(), 1.0f, false, true);
                break;
            case 47:
                calcIkHand(lmat, pwk->getNo(), -1.0f, false, true);
                break;
            case 15:
                calcIkHand2(lmat, pwk->getNo(), 1.0f, false);
                break;
            case 16:
                calcIkHand2(lmat, pwk->getNo(), -1.0f, false);
                break;
            case 48:
                calcIkHand2(lmat, pwk->getNo(), 1.0f, true);
                break;
            case 49:
                calcIkHand2(lmat, pwk->getNo(), -1.0f, true);
                break;
            case 17:
                calcIkHand7(lmat, pwk->getNo(), 1.0f, true, false);
                break;
            case 18:
                calcIkHand7(lmat, pwk->getNo(), -1.0f, false, false);
                break;
            case 50:
                calcIkHand7(lmat, pwk->getNo(), 1.0f, true, true);
                break;
            case 51:
                calcIkHand7(lmat, pwk->getNo(), -1.0f, false, true);
                break;
            case 11:
                calcIkFoot7(lmat, pwk->getNo(), 1.0f, 1.0f);
                break;
            case 12:
                calcIkFoot7(lmat, pwk->getNo(), -1.0f, 1.0f);
                break;
            case 13:
                calcIkFoot8(lmat, pwk->getNo(), 1.0f, 1.0f);
                break;
            case 14:
                calcIkFoot8(lmat, pwk->getNo(), -1.0f, 1.0f);
                break;
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
                calcIk(lmat, pwk->getNo(), pwk->getType());
                break;
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
                calcIk2(lmat, pwk->getNo(), pwk->getType());
                break;
            default:
                break;
        }
    
        if (pwk->getAttr() & Joint::A_INVERSE_ROTATE) {
            MtQuaternion iquat = pwk->getQuat();
            iquat = mJoint[pwk->getParentIndex()].getQuat().inverse() * iquat;
            pwk->setQuat(MtQuaternion::lerp(pwk->getQuat(), iquat, mRotInverseWeight));
        }
    }
    
    mJoint[0].mTrans.y -= wfactor;
}

__attribute__((weak)) void uModel::calcIkHand(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool old, bool frontup) {
    DDON_STUB("uModel::calcIkHand")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkHand2(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool frontup) {
    DDON_STUB("uModel::calcIkHand2")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkHand7(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool hand_flag, bool frontup) {
    DDON_STUB("uModel::calcIkHand7")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot2(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev, bool frontup) {
    DDON_STUB("uModel::calcIkFoot2")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot3(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot3")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot7(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot7")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot8(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot8")
    /* stub */
}

__attribute__((weak)) void uModel::calcIk(const MtMatrix& nullmat, u32 jnt_no, u32 type) {
    DDON_STUB("uModel::calcIk")
    /* stub */
}

__attribute__((weak)) void uModel::calcIk2(const MtMatrix& nullmat, u32 jnt_no, u32 type) {
    DDON_STUB("uModel::calcIk2")
    /* stub */
}

