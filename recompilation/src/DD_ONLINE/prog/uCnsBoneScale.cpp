// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uCnsBoneScale.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCnsBoneScale::MyDTI::newInstance() const {
    return new (16u) uCnsBoneScale;
}

uCnsBoneScale::~uCnsBoneScale() {
}

void uCnsBoneScale::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
}

MtUI* uCnsBoneScale::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsBoneScale::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsBoneScale::remove() {
    removeConstraint();
}

void uCnsBoneScale::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsBoneScale::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    u32 ParentIndex = pJnt->mParentIndex;
    MtMatrix PMat;
    PMat.identity();
    if (ParentIndex != 0xff) {
        uModel::Joint* pParentJnt = pModel->getJointFromIndex(ParentIndex);
        if (pParentJnt) {
            PMat = pParentJnt->mWmat;
        }
    } else {
        PMat = pModel->getWorldMatrix(-1);
    }
    MtVector3 pos;
    pos.x = pJnt->mTrans.x;
    pos.y = pJnt->mTrans.y;
    pos.z = pJnt->mTrans.z;
    pos = pos.transformCoord(PMat);
    MtMatrix RMat;
    RMat.identity();
    RMat.m[0].setLength(mScl.x);
    RMat.m[1].setLength(mScl.y);
    RMat.m[2].setLength(mScl.z);
    pJnt->mWmat = RMat * pJnt->mWmat;
    pJnt->mWmat.m[3] = MtVector4(pos, 1.0f);
}

void uCnsBoneScale::draw(cDraw* pDraw) {
}

void uCnsBoneScale::setResource(cResource* pRes) {
}

cResource* uCnsBoneScale::getResource() {
    return nullptr;
}

MtObject* cCnsBoneScaleCtrl::MyDTI::newInstance() const {
    return new (16u) cCnsBoneScaleCtrl;
}

cCnsBoneScaleCtrl::cCnsBoneScaleCtrl() {
    mbEnable = false;
    mpCnsBoneScale = nullptr;
    mStartScale = MtVector3::Zero;
    mScale = MtVector3::Zero;
    mFrame = 0.0f;
    mNo = 0;
}

cCnsBoneScaleCtrl::~cCnsBoneScaleCtrl() {
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    mpCnsBoneScale->remove();
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    delete mpCnsBoneScale;
    mpCnsBoneScale = nullptr;
}

void cCnsBoneScaleCtrl::updatePtr() {
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    if (mpCnsBoneScale->isEnable()) {
        return;
    }
    mpCnsBoneScale = nullptr;
}

void cCnsBoneScaleCtrl::update(f32 deltatime) {
    if (!mbEnable) {
        return;
    }
    if (mpCnsBoneScale == nullptr) {
        return;
    }
    mFrame += deltatime;
    if (mFrame > mFrameMax) {
        mFrame = mFrameMax;
    }
    f32 per = 1.0f;
    if (mFrameMax > 1.0f) {
        per = mFrame / mFrameMax;
    }
    mpCnsBoneScale->mScl = MtVector3::lerp(mStartScale, mScale, per);
}

bool cCnsBoneScaleCtrl::setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, f32 scaleX, f32 scaleY, f32 scaleZ, f32 frame, u32 pri) {
    if (pModel == nullptr) {
        return false;
    }
    bool overWrite = mbEnable;
    if (overWrite && mJointNo != JntNo) {
        return false;
    }
    if (mpCnsBoneScale == nullptr) {
        mpCnsBoneScale = new (16u) uCnsBoneScale();
        if (mpCnsBoneScale == nullptr) {
            return false;
        }
    }
    if (!uConstraint::checkJointNo(pModel, static_cast<s32>(JntNo))) {
        return false;
    }
    u32 Idx = pModel->getJointIndexFromNo(JntNo);
    uModel::Joint* pJnt = pModel->getJointFromIndex(Idx);
    if (pJnt == nullptr) {
        return false;
    }
    if (overWrite) {
        if (mFrameMax >= 1.0f) {
            mStartScale = MtVector3::lerp(mStartScale, mScale, mFrame / mFrameMax);
        } else {
            mStartScale = pJnt->mScale;
        }
    } else {
        mStartScale = pJnt->mScale;
    }
    mScale.x = scaleX;
    mScale.y = scaleY;
    mScale.z = scaleZ;
    mFrameMax = frame;
    mFrame = 0.0f;
    mJointNo = JntNo;
    mbEnable = true;
    mNo = no;
    mpCnsBoneScale->set(pModel, JntNo, pri);
    return true;
}

bool cCnsBoneScaleCtrl::setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, const MtVector3& initScale, const MtVector3& endScale, f32 frame, u32 pri) {
    if (pModel == nullptr) {
        return false;
    }
    if (mbEnable && mJointNo != JntNo) {
        return false;
    }
    if (mpCnsBoneScale == nullptr) {
        mpCnsBoneScale = new (16u) uCnsBoneScale();
        if (mpCnsBoneScale == nullptr) {
            return false;
        }
    }
    if (!uConstraint::checkJointNo(pModel, static_cast<s32>(JntNo))) {
        return false;
    }
    u32 Idx = pModel->getJointIndexFromNo(JntNo);
    uModel::Joint* pJnt = pModel->getJointFromIndex(Idx);
    if (pJnt == nullptr) {
        return false;
    }
    mStartScale = initScale;
    mScale = endScale;
    mpCnsBoneScale->mScl = mStartScale;
    mFrameMax = frame;
    mFrame = 0.0f;
    mJointNo = JntNo;
    mbEnable = true;
    mNo = no;
    mpCnsBoneScale->set(pModel, JntNo, pri);
    return true;
}

const MtDTI& uCnsBoneScale::getDTI() const {
    return uCnsBoneScale::DTI;
}

const MtDTI& cCnsBoneScaleCtrl::getDTI() const {
    return cCnsBoneScaleCtrl::DTI;
}

inline uCnsBoneScale::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsBoneScale::MyDTI uCnsBoneScale::DTI("uCnsBoneScale", &::uConstraint::DTI, 192ul, 0u, 0u);

inline cCnsBoneScaleCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCnsBoneScaleCtrl::MyDTI cCnsBoneScaleCtrl::DTI("cCnsBoneScaleCtrl", &::MtObject::DTI, 80ul, 0u, 0u);

