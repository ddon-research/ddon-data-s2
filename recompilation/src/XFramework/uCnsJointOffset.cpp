// Reconstructed from the game's DWARF debug information.
#include <new>
#include <ymath.h>
#include "uCnsJointOffset.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsJointOffset.h"
#include "uConstraint.h"
#include "uCoord.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uCnsJointOffset::usage() {
}

const MtDTI& uCnsJointOffset::getDTI() const {
    return uCnsJointOffset::DTI;
}

void* uCnsJointOffset::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uCnsJointOffset::DTI)->memAlloc(sz, align, uCnsJointOffset::DTI.mID);
}

uCnsJointOffset::uCnsJointOffset() {
    mJoint = 0;
    mOrder = uCoord::ORDER_XYZ;
    mScl = MtVector3(1.0f, 1.0f, 1.0f);
    mRot = MtVector3::Zero;
    mTrans = MtVector3::Zero;
    mpCnsJointOffsetRes = nullptr;
}

uCnsJointOffset::~uCnsJointOffset() {
    if (mpCnsJointOffsetRes == nullptr) {
        return;
    }
    mpCnsJointOffsetRes->release();
    mpCnsJointOffsetRes = nullptr;
}

void uCnsJointOffset::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsJointOffset::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent == nullptr) {
                    return;
                } else {
                    v0_0 = v0_0->mpParent;
                }
            } else {
                break;
            }
        }
    }
    if (pRes != mpCnsJointOffsetRes) {
        if (mpCnsJointOffsetRes != nullptr) {
            mpCnsJointOffsetRes->release();
            mpCnsJointOffsetRes = nullptr;
        }
        if (pRes != nullptr) {
            pRes->addRef();
            mpCnsJointOffsetRes = static_cast<rCnsJointOffset*>(pRes);
            this->uConstraint::setResource(pRes);
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 208) = mpCnsJointOffsetRes->mOrder;
            mScl.x = mpCnsJointOffsetRes->mScl.x;
            mScl.y = mpCnsJointOffsetRes->mScl.y;
            mScl.z = mpCnsJointOffsetRes->mScl.z;
            mScl.pad_ = 0.0f;
            mRot.x = mpCnsJointOffsetRes->mRot.x;
            mRot.y = mpCnsJointOffsetRes->mRot.y;
            mRot.z = mpCnsJointOffsetRes->mRot.z;
            mRot.pad_ = 0.0f;
            mTrans.x = mpCnsJointOffsetRes->mTrans.x;
            mTrans.y = mpCnsJointOffsetRes->mTrans.y;
            mTrans.z = mpCnsJointOffsetRes->mTrans.z;
            mTrans.pad_ = 0.0f;
            mJoint = mpCnsJointOffsetRes->mJoint;
            if (getModel() != nullptr) {
                setConstraint(getModel(), static_cast<s32>(mJoint));
            }
        }
    }
}

cResource* uCnsJointOffset::getResource() {
    return mpCnsJointOffsetRes;
}

void uCnsJointOffset::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    
    MtMatrix RMat, NMat;
    MtVector3 Rot = mRot * 0.0174532925f;
    
    switch (mOrder) {
    case uCoord::ORDER_XYZ: RMat.setRotateXYZ(Rot); break;
    case uCoord::ORDER_XZY: RMat.setRotateXZY(Rot); break;
    case uCoord::ORDER_YXZ: RMat.setRotateYXZ(Rot); break;
    case uCoord::ORDER_YZX: RMat.setRotateYZX(Rot); break;
    case uCoord::ORDER_ZXY: RMat.setRotateZXY(Rot); break;
    case uCoord::ORDER_ZYX: RMat.setRotateZYX(Rot); break;
    }
    
    MtMatrix LMat, PMat;
    MtVector3 Scl;
    u32 ParentIndex = pJnt->getParentIndex();
    if (ParentIndex != 0xff) {
        PMat = pModel->getJointFromIndex(ParentIndex)->mWmat;
    } else {
        PMat = pModel->getWorldMatrix(-1);
    }
    LMat = pJnt->mWmat * PMat.inverse();
    
    f32 w = mBlendWeight;
    
    Scl = MtVector3(LMat.m[0].length(), LMat.m[1].length(), LMat.m[2].length());
    Scl.x = Scl.x * mScl.x * w + Scl.x * (1.0f - w);
    Scl.y = Scl.y * mScl.y * w + Scl.y * (1.0f - w);
    Scl.z = Scl.z * mScl.z * w + Scl.z * (1.0f - w);
    
    LMat.m[0].setLength(1.0f);
    LMat.m[1].setLength(1.0f);
    LMat.m[2].setLength(1.0f);
    LMat.m[3] += MtVector4(mTrans * w, 0.0f);
    
    MtQuaternion q;
    q.setRotationMatrix(RMat);
    q = MtQuaternion::lerp(MtQuaternion::Identity, q, w);
    RMat.setRotateQuaternion(q);
    
    pJnt->mWmat = RMat * LMat * PMat;
    pJnt->mWmat.m[0] *= Scl.x;
    pJnt->mWmat.m[1] *= Scl.y;
    pJnt->mWmat.m[2] *= Scl.z;
}

void uCnsJointOffset::remove() {
    removeConstraint();
}

void uCnsJointOffset::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsJointOffset::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    if (Num == 0) {
        return;
    }
    mJoint = (*pJnts)->mNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

static auto ddon_emit_0x01b67450 __attribute__((used)) = &uCnsJointOffset::getJoint;

void uCnsJointOffset::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsJointOffsetRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsJointOffset::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsJointOffset::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uCnsJointOffset::getJoint), reinterpret_cast<MT_MFUNC>(&::uCnsJointOffset::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mScl", &mScl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOrder", &(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 208)), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRot", &mRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
}

MtUI* uCnsJointOffset::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsJointOffset::draw(cDraw* pDraw) {
}

void uCnsJointOffset::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uCnsJointOffset::setJointForProperty(u32 JntNo) {
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

inline uCnsJointOffset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsJointOffset::MyDTI uCnsJointOffset::DTI("uCnsJointOffset", &::uConstraint::DTI, 240ul, 0u, 0u);

MtObject* uCnsJointOffset::MyDTI::newInstance() const {
    return new (16u) uCnsJointOffset;
}

