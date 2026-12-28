// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uCnsShakeCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpIKCtrl.h"
#include "cpShakeCtrl.h"
#include "rShakeCtrl.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsShakeCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsShakeCtrl::MyDTI uCnsShakeCtrl::DTI("uCnsShakeCtrl", &::uConstraint::DTI, 288ul, 0u, 0u);

MtObject* uCnsShakeCtrl::MyDTI::newInstance() const {
    return new (16u) uCnsShakeCtrl;
}

void* uCnsShakeCtrl::operator new(size_t sz, u32 align) {
    return uCnsShakeCtrl::getAllocator()->memAlloc(sz, align, uCnsShakeCtrl::DTI.getID());
}

uCnsShakeCtrl::uCnsShakeCtrl() {
    mCycle = 0.0f;
    mAmpTrans = 0.0f;
    mFrame = 0.0f;
    mAmpRot = 0.0f;
    mAmpAxis = 0.0f;
    mDir.pad_ = 0.0f;
    mpChild = nullptr;
    mJoint = 0;
    mpShakeCtrlData = nullptr;
    mpShakeCtrl = nullptr;
    mAxis = MtVector3::AxisY;
    mDir = MtVector3::AxisZ;
    mRate = 0.0f;
    mTimer = 0.0f;
    mIK = 0;
    mATrans = 0.0f;
    mPhase = 0.0f;
    mARot = 0.0f;
    mAAxis = 0.0f;
}

uCnsShakeCtrl::~uCnsShakeCtrl() {
}

void uCnsShakeCtrl::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
}

MtUI* uCnsShakeCtrl::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsShakeCtrl::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsShakeCtrl::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsShakeCtrl::remove() {
    removeConstraint();
}

void uCnsShakeCtrl::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsShakeCtrl::shake(const MtVector3& dir) {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    if (mpShakeCtrl->mpResource == nullptr) {
        return;
    }
    if (mpShakeCtrlData == nullptr) {
        return;
    }
    shake(mpShakeCtrlData->mShakeRot, mpShakeCtrlData->mShakeAxis, mpShakeCtrlData->mShakeTrans, dir);
    mIK = mpShakeCtrlData->mIK;
    if (mpChild == nullptr) {
        return;
    }
    mpChild->shake(mpShakeCtrlData->mChildRate * mpChild->mpShakeCtrlData->mShakeRot, mpShakeCtrlData->mChildRate * mpChild->mpShakeCtrlData->mShakeAxis, mpShakeCtrlData->mChildRate * mpChild->mpShakeCtrlData->mShakeTrans, dir);
}

void uCnsShakeCtrl::shake(f32 shake_rot, f32 shake_axis, f32 shake_trans, const MtVector3& dir) {
    if (mpShakeCtrl == nullptr) {
        return;
    }
    rShakeCtrl* pShakeCtrl = mpShakeCtrl->getCurrentResource();
    if (pShakeCtrl == nullptr || mpShakeCtrlData == nullptr || !mpShakeCtrl->isActive() || mpModel == nullptr) {
        return;
    }
    mEnable = true;
    mDir = dir;
    if (mDir.length() <= 0.01f) {
        return;
    }
    mDir.setLength(1.0f);
    f32 rate = pShakeCtrl->mRate;
    mAmpRot = shake_rot * 0.0174532942f * rate;
    mAmpAxis = shake_axis * 0.0174532942f * rate;
    mAmpTrans = shake_trans * rate;
    mFrame = pShakeCtrl->mFrame;
    mCycle = pShakeCtrl->mCycle;
    MtMatrix wmat = mpModel->getJointFromNo(static_cast<u8>(mJoint))->mWmat;
    MtVector3 axis;
    switch (mpShakeCtrlData->mAxis) {
    case 0:
        axis = wmat.m[0];
        break;
    case 1:
        axis = wmat.m[1];
        break;
    case 2:
        axis = wmat.m[2];
        break;
    case 3:
        axis = -wmat.m[0];
        break;
    case 4:
        axis = -wmat.m[1];
        break;
    case 5:
        axis = -wmat.m[2];
        break;
    default:
        axis = MtVector3::AxisX;
        break;
    }
    MtVector3 RotAxis;
    RotAxis = axis.outerProduct(mDir);
    if (RotAxis.length() < 0.01f) {
        return;
    }
    mLocalRotAxis = MtVector3(RotAxis.x * wmat.m[0].x + RotAxis.y * wmat.m[0].y + RotAxis.z * wmat.m[0].z,
                              RotAxis.x * wmat.m[1].x + RotAxis.y * wmat.m[1].y + RotAxis.z * wmat.m[1].z,
                              RotAxis.x * wmat.m[2].x + RotAxis.y * wmat.m[2].y + RotAxis.z * wmat.m[2].z);
    mLocalRotAxis.setLength(1.0f);
    mARot = mAmpRot;
    mAAxis = mAmpAxis;
    mATrans = mAmpTrans;
    if ((mpShakeCtrlData->mFlag & cShakeCtrl::IMPACT) || mTimer <= mFrame * 0.25f) {
        mPhase = 0.0f;
        mTimer = mFrame;
    }
}

void uCnsShakeCtrl::move() {
    uConstraint::move();
    if (mpShakeCtrl != nullptr) {
        mTimer -= mpModel->getDeltaTime();
        if (mTimer <= 0.0f) {
            mEnable = false;
            mTimer = 0.0f;
            mCycle = 0.0f;
        }
        if (mTimer > 0.0f && mFrame > 0.0f) {
            if (mCycle < 2.0f) {
                mCycle = 2.0f;
            }
            mPhase += 1.0 / mCycle * mpModel->getDeltaTime();
            mARot = mTimer / mFrame * mAmpRot;
            if (mARot <= 0.0f) {
                mARot = 0.0f;
            }
            mAAxis = mTimer / mFrame * mAmpAxis;
            if (mAAxis <= 0.0f) {
                mAAxis = 0.0f;
            }
            mATrans = mTimer / mFrame * mAmpTrans;
            if (mATrans <= 0.0f) {
                mATrans = 0.0f;
            }
            if (mpShakeCtrl->mpIKCtrl != nullptr && mIK != 0) {
                cIKHandle* pIKHandle;
                if (mIK & 1) {
                    pIKHandle = mpShakeCtrl->mpIKCtrl->getIKHandle(nIKCtrl::R_ARM);
                    if (pIKHandle != nullptr) {
                        pIKHandle->setIKActive(true);
                    }
                }
                if (mIK & 2) {
                    pIKHandle = mpShakeCtrl->mpIKCtrl->getIKHandle(nIKCtrl::L_ARM);
                    if (pIKHandle != nullptr) {
                        pIKHandle->setIKActive(true);
                    }
                }
                if (mIK & 4) {
                    pIKHandle = mpShakeCtrl->mpIKCtrl->getIKHandle(nIKCtrl::R_LEG);
                    if (pIKHandle != nullptr) {
                        pIKHandle->setIKActive(true);
                    }
                }
                if (mIK & 8) {
                    pIKHandle = mpShakeCtrl->mpIKCtrl->getIKHandle(nIKCtrl::L_LEG);
                    if (pIKHandle != nullptr) {
                        pIKHandle->setIKActive(true);
                    }
                }
            }
        }
    }
}

void uCnsShakeCtrl::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    if (!mpShakeCtrl) {
        return;
    }
    if (mTimer > 0.0f) {
        f32 cs;
        if (mpShakeCtrlData->mFlag & cShakeCtrl::IMPACT) {
            cs = cos(mPhase * 6.28318548f);
        } else {
            cs = sin(mPhase * 6.28318548f);
        }
        f32 amp_rot = mARot * cs;
        f32 amp_axis = mAAxis * cs;
        f32 amp_trans = mATrans * cs;
        MtVector3 ofs, rot;
        MtMatrix rot_mat;
        MtMatrix axis_mat;
        MtVector3 axis = mLocalRotAxis.transformNormal(pJnt->mWmat);
        rot_mat.setRotateAxis(axis, amp_rot);
        switch (mpShakeCtrlData->mAxis) {
        case 0:
            axis_mat.setRotateX(amp_axis);
            break;
        case 1:
            axis_mat.setRotateY(amp_axis);
            break;
        case 2:
            axis_mat.setRotateZ(amp_axis);
            break;
        case 3:
            axis_mat.setRotateX(-amp_axis);
            break;
        case 4:
            axis_mat.setRotateY(-amp_axis);
            break;
        case 5:
            axis_mat.setRotateZ(-amp_axis);
            break;
        default:
            axis_mat.setRotateY(amp_axis);
            break;
        }
        MtVector3 scl(pJnt->mWmat.m[0].length(), pJnt->mWmat.m[1].length(), pJnt->mWmat.m[2].length());
        MtVector3 pos = MtVector3(pJnt->mWmat.m[3]) + mDir * amp_trans;
        MtMatrix WMat;
        WMat = axis_mat * pJnt->mWmat * rot_mat;
        WMat.m[0].setLength(scl.x);
        WMat.m[1].setLength(scl.y);
        WMat.m[2].setLength(scl.z);
        WMat.m[3] = MtVector4(pos, 1.0f);
        pJnt->mWmat = WMat;
    }
}

void uCnsShakeCtrl::draw(cDraw* pDraw) {
}

void uCnsShakeCtrl::setResource(cResource* pRes) {
}

cResource* uCnsShakeCtrl::getResource() {
    return nullptr;
}

const MtDTI& uCnsShakeCtrl::getDTI() const {
    return uCnsShakeCtrl::DTI;
}

