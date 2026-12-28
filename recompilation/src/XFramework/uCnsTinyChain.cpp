// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <ymath.h>
#include "uCnsTinyChain.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "nCollisionNode.h"
#include "nJointAnimator.h"
#include "rChain.h"
#include "rCnsTinyChain.h"
#include "sCollision.h"
#include "sMain.h"
#include "sScene.h"
#include "uCnsGroup.h"
#include "uConstraint.h"
#include "uCoord.h"
#include "uGrassWind.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCnsTinyChain::cChainNode::MyDTI::newInstance() const {
    return new (16u) uCnsTinyChain::cChainNode(static_cast<uCnsTinyChain::cChainGroup*>(nullptr), 0u);
}

uCnsTinyChain::cChainNode::cChainNode(uCnsTinyChain::cChainGroup* pChainGroup, u32 idx) : mAttr(0), mAttach(ATTACH_NONE), mRotMode(ROT_CHILD), mAngleMode(LIMIT_MODE_3D), mRefJntNo(0), mShapeObject(SHAPE_SPHERE), mShapeScroll(SHAPE_SPHERE), mR(5.0f), mAngleLimit(0.7853982f), mAngleAxis(MtMatrix::Identity), mMass(1.0f), mElasticCoef(1.0f), mWindCoef(1.0f), mpChainGroup(pChainGroup), mMat(MtMatrix::Identity), mOld(MtVector3::Zero), mCollAdjust(MtVector3::Zero), mPrevPos(MtVector3::Zero), mQuat(MtQuaternion::Identity), mMotPos(MtVector3::Zero), mDir(MtVector3::Zero), mLen(0.0f), mCLen(0.0f), mLimitD(0.0f), mLimitR(0.0f), mCalc(0), mHit(0) {
    if (idx == 0) {
        mAttach = ATTACH_CONST;
    }
    mJointScale = MtVector3(1.0f, 1.0f, 1.0f);
}

uCnsTinyChain::cChainNode::~cChainNode() {
}

void uCnsTinyChain::cChainNode::createProperty(MtPropertyList& s) {
    this->uCnsGroup::cNode::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttach", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getAttach), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setAttach), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRotMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getRotMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setRotMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRefJntNo", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getRefJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setRefJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getAttr), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setAttr), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMass", &mMass, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mElasticCoef", &mElasticCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindCoef", &mWindCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ShapeObject", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getShapeObject), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setShapeObject), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ShapeScroll", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getShapeScroll), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setShapeScroll), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mR", &mR, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAngleMode", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getAngleMode), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setAngleMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mAngleLimit", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::getAngleLimit), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainNode::setAngleLimit), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mAngleAxis", &mAngleAxis, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointScale", &mJointScale, 1u, 0u);
}

static auto ddon_emit_0x01b68070 __attribute__((used)) = &uCnsTinyChain::cChainNode::getAttach;

static auto ddon_emit_0x01b68080 __attribute__((used)) = &uCnsTinyChain::cChainNode::setAttach;

static auto ddon_emit_0x01b68090 __attribute__((used)) = &uCnsTinyChain::cChainNode::getRotMode;

static auto ddon_emit_0x01b680a0 __attribute__((used)) = &uCnsTinyChain::cChainNode::setRotMode;

static auto ddon_emit_0x01b680b0 __attribute__((used)) = &uCnsTinyChain::cChainNode::getRefJointNo;

static auto ddon_emit_0x01b680c0 __attribute__((used)) = &uCnsTinyChain::cChainNode::setRefJointNo;

static auto ddon_emit_0x01b680d0 __attribute__((used)) = &uCnsTinyChain::cChainNode::getAttr;

static auto ddon_emit_0x01b680e0 __attribute__((used)) = &uCnsTinyChain::cChainNode::setAttr;

static auto ddon_emit_0x01b680f0 __attribute__((used)) = &uCnsTinyChain::cChainNode::getShapeObject;

void uCnsTinyChain::cChainNode::setShapeObject(u32 shape) {
    mShapeObject = shape;
    mpChainGroup->mResetColliderNode = true;
}

static auto ddon_emit_0x01b68110 __attribute__((used)) = &uCnsTinyChain::cChainNode::getShapeScroll;

static auto ddon_emit_0x01b68120 __attribute__((used)) = &uCnsTinyChain::cChainNode::setShapeScroll;

static auto ddon_emit_0x01b68130 __attribute__((used)) = &uCnsTinyChain::cChainNode::getAngleMode;

static auto ddon_emit_0x01b68140 __attribute__((used)) = &uCnsTinyChain::cChainNode::setAngleMode;

static auto ddon_emit_0x01b68150 __attribute__((used)) = &uCnsTinyChain::cChainNode::getAngleLimit;

void uCnsTinyChain::cChainNode::setAngleLimit(f32 lim) {
    f32 t0 = lim * 0.017453294f;
    mAngleLimit = 6.28318548f < t0 ? 6.28318548f : t0;
    mLimitD = MtMath::cosT(mAngleLimit * 0.5f);
    mLimitR = MtMath::sinT(mAngleLimit * 0.5f);
}

MtUI* uCnsTinyChain::cChainNode::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uCnsTinyChain::cChainGroup::MyDTI::newInstance() const {
    return new (16u) cChainGroup(nullptr, 0u);
}

void uCnsTinyChain::cChainGroup::createProperty(MtPropertyList& s) {
    this->uCnsGroup::cGroup::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "AttrCollision", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainGroup::getAttrCollision), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainGroup::setAttrCollision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "AttrForce", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainGroup::getAttrForce), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::cChainGroup::setAttrForce), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mGravity", &mGravity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDamping", &mDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTransForceCoef", &mTransForceCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFrictionCoef", &mFrictionCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflectCoef", &mReflectCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpringCoef", &mSpringCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindCoef", &mWindCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLimitForce", &mLimitForce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColAttribute", &mColAttribute, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColGroup", &mColGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColType", &mColType, 0u, 0u);
}

u32 uCnsTinyChain::cChainGroup::getAttrCollision() {
    return *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 44);
}

void uCnsTinyChain::cChainGroup::setAttrCollision(u32 attr) {
    mAttr = (mAttr & 0xffffff00) | (attr & 0xff);
}

static auto ddon_emit_0x01b68190 __attribute__((used)) = &uCnsTinyChain::cChainGroup::getAttrForce;

static auto ddon_emit_0x01b681a0 __attribute__((used)) = &uCnsTinyChain::cChainGroup::setAttrForce;

MtUI* uCnsTinyChain::cChainGroup::createUI(MtProperty& prop) {
    return this->uCnsGroup::cGroup::createUI(prop);
}

void uCnsTinyChain::cChainGroup::init() {
    uModel* pModel = mpCnsChain->getModel();
    if (pModel == nullptr || !mIsReady) {
        return;
    }
    mLength = 0.0f;
    for (u32 i = 0; i < mNodeNum; i++) {
        uModel::Joint* pjnt = pModel->getJointFromNo(mppChainNodes[i]->mJointNo & 0xFFu);
        if (pjnt == nullptr) {
            continue;
        }
        mppChainNodes[i]->mMat = pjnt->mWmat;
        mppChainNodes[i]->mOld = pjnt->getPos();
        if (i > 0) {
            if ((mpCnsChain->mAttr & ATTR_JOINT_SCALE) != 0) {
                uModel::Joint* ppjnt = pModel->getJointFromNo(mppChainNodes[i - 1]->mJointNo & 0xFFu);
                MtVector3 trans = pjnt->mWmat.m[3] - ppjnt->mWmat.m[3];
                mppChainNodes[i - 1]->setLen(trans.length());
                mLength += mppChainNodes[i - 1]->mLen;
            } else if (mpCnsChain->mIsNScale && (mpCnsChain->mAttr & ATTR_SCALE_EX) != 0) {
                uModel::Joint* ppjnt = pjnt->getParentJoint();
                MtVector3 d = ppjnt->getWorldPos() - pjnt->getWorldPos();
                mppChainNodes[i - 1]->setLen(d.length());
                mLength += mppChainNodes[i - 1]->mLen;
            } else {
                mppChainNodes[i - 1]->setLen(pjnt->mTrans.length() * mpCnsChain->mScale);
                mLength += mppChainNodes[i - 1]->mLen;
            }
        }
        if (i < mNodeNum - 1) {
            uModel::Joint* pcjnt = pModel->getJointFromNo(mppChainNodes[i + 1]->mJointNo & 0xFFu);
            mppChainNodes[i]->mDir = pcjnt->mOffset.normalize();
            if (mppChainNodes[i]->mDir.lengthSq() <= 1.1920929e-07f) {
                mppChainNodes[i]->mDir = MtVector3(0.0f, 1.0f, 0.0f);
            }
        }
    }
}

__attribute__((weak)) void uCnsTinyChain::cChainGroup::adjust(u32 idx, uModel::Joint* pJnt, uModel* pMod) {
    DDON_STUB("uCnsTinyChain::cChainGroup::adjust")
    /* stub */
}

__attribute__((weak)) void uCnsTinyChain::adjustChain(uModel::Joint* pjnt, uModel* pmod) {
    DDON_STUB("uCnsTinyChain::adjustChain")
    /* stub */
}

void uCnsTinyChain::cChainGroup::resetParam() {
    if (mIsReady) {
        uModel* pModel = mpCnsChain->getModel();
        if (pModel == nullptr) {
            return;
        }
        if (mpCnsChain->mIsNScale && (mpCnsChain->mAttr & ATTR_SCALE_EX)) {
            init();
            return;
        }
        if (!(mpCnsChain->mAttr & ATTR_UPPARAM_AT_DISABLE)) {
            for (u32 i = 0; i < mNodeNum; i++) {
                cChainNode* pc = mppChainNodes[i];
                uModel::Joint* pJnt = pModel->getJointFromNo(static_cast<u8>(pc->mJointNo));
                if (pJnt != nullptr) {
                    pc->mMat = pJnt->mWmat;
                    pc->mOld = pJnt->mWmat.m[3];
                    pc->mPrevPos = pc->mOld;
                    pc->mQuat = MtQuaternion::Identity;
                    pc->mMotPos = pc->mOld;
                    pc->mHit = 0;
                }
            }
        }
    }
}

void uCnsTinyChain::cChainGroup::calcOffset() {
    if (!isReady()) {
        return;
    }
    uModel* pModel = mpCnsChain->getModel();
    uModel::Joint* pJnt;
    switch (mppChainNodes[0]->getAttach()) {
    case uCnsTinyChain::cChainNode::ATTACH_REFJOINT:
        pJnt = pModel->getJointFromNo(mppChainNodes[0]->mRefJntNo);
        if (pJnt != nullptr) {
            const u32 parentIndex = pJnt->getParentIndex();
            if (parentIndex != 255u) {
                mRootMat = pJnt->getParentJoint()->mWmat;
            } else {
                mRootMat = pModel->getWorldMatrix(-1);
            }
            mRootMat.m[3] = pJnt->mWmat.m[3];
        } else {
            mRootMat = pModel->getWorldMatrix(-1);
        }
        break;
    case uCnsTinyChain::cChainNode::ATTACH_CONST:
        if ((mpCnsChain->mAttr & uCnsTinyChain::ATTR_USE_WORLDMAT) != 0) {
            pJnt = pModel->getJointFromNo(static_cast<u8>(mppChainNodes[0]->mJointNo));
            const u32 parentIndex = pJnt->getParentIndex();
            if (parentIndex != 255u) {
                mRootMat = pJnt->getParentJoint()->mWmat;
            } else {
                mRootMat = pModel->getWorldMatrix(-1);
            }
            mRootMat.m[3] = pJnt->mWmat.m[3];
        } else {
            pJnt = pModel->getJointFromNo(static_cast<u8>(mppChainNodes[0]->mJointNo));
            if (pJnt != nullptr) {
                mRootMat = MtMatrix::Identity;
                mRootMat.m[3] = MtVector4(pJnt->mTrans, 1.0f);
                const u32 parentIndex = pJnt->getParentIndex();
                MtMatrix parentMat;
                if (parentIndex != 255u) {
                    parentMat = pJnt->getParentJoint()->mWmat;
                } else {
                    parentMat = pModel->getWorldMatrix(-1);
                }
                if ((mAttr & ATTR_SYMMETRY) != 0) {
                    mRootMat.m[0] = -mRootMat.m[0];
                }
                mRootMat = mRootMat * parentMat;
            } else {
                mRootMat = pModel->getWorldMatrix(-1);
            }
        }
        break;
    case uCnsTinyChain::cChainNode::ATTACH_TARGET:
        mRootMat = pModel->getWorldMatrix(-1);
        mRootMat.m[3] = mppChainNodes[0]->mMat.m[3];
        break;
    default:
        mRootMat = pModel->getWorldMatrix(-1);
        mOffset = MtVector4::Zero;
        return;
    }
    mOffset = mRootMat.m[3] - mppChainNodes[0]->mMat.m[3];
    mOffset.w = 0.0f;
}

__attribute__((weak)) void uCnsTinyChain::cChainGroup::updateNode() {
    DDON_STUB("uCnsTinyChain::cChainGroup::updateNode")
    /* stub */
}

void uCnsTinyChain::cChainGroup::updateRotate() {
    if (!isReady()) {
        return;
    }
    if (isScaleEx()) {
        const MtVector3 mscale = mpCnsChain->getModel()->mScale + MtVector3(FLT_EPSILON, FLT_EPSILON, FLT_EPSILON);
        const MtVector3 rscale(1.0f / mscale.x, 1.0f / mscale.y, 1.0f / mscale.z);
        MtMatrix rotMat = mRootMat;
        rotMat.m[0] = rotMat.m[0].normalize();
        rotMat.m[1] = rotMat.m[1].normalize();
        rotMat.m[2] = rotMat.m[2].normalize();
        for (u32 idx = 1; idx < mNodeNum; idx++) {
            cChainNode& pnode = *mppChainNodes[idx - 1];
            cChainNode& cnode = *mppChainNodes[idx];
            MtVector3 d = cnode.mMat.m[3] - pnode.mMat.m[3];
            d *= rscale;
            cnode.mCLen = d.length();
            if (cnode.mCLen > FLT_EPSILON) {
                MtVector3 dir = pnode.mDir.transformNormal(rotMat);
                d *= 1.0f / cnode.mCLen;
                pnode.mQuat.setRotationArc(dir, d);
            } else {
                pnode.mQuat = MtQuaternion::Identity;
            }
            rotMat *= MtMatrix(pnode.mQuat);
            pnode.mMat.m[0] = rotMat.m[0];
            pnode.mMat.m[1] = rotMat.m[1];
            pnode.mMat.m[2] = rotMat.m[2];
        }
        MtMatrix smat = MtMatrix::Identity;
        smat.m[0] *= mscale.x;
        smat.m[1] *= mscale.y;
        smat.m[2] *= mscale.z;
        for (u32 idx = 0; idx < mNodeNum - 1; idx++) {
            cChainNode& pnode = *mppChainNodes[idx];
            const MtVector4 pos = pnode.mMat.m[3];
            pnode.mMat *= smat;
            pnode.mMat.m[3] = pos;
        }
    } else {
        MtMatrix rotMat = mRootMat;
        for (u32 idx = 1; idx < mNodeNum; idx++) {
            cChainNode& pnode = *mppChainNodes[idx - 1];
            cChainNode& cnode = *mppChainNodes[idx];
            MtVector3 d = cnode.mMat.m[3] - pnode.mMat.m[3];
            cnode.mCLen = d.length();
            if (cnode.mCLen > FLT_EPSILON) {
                MtVector3 dir = pnode.mDir.transformNormal(rotMat);
                if (isScale()) {
                    dir = dir.normalizeFast();
                }
                d *= 1.0f / cnode.mCLen;
                if (isJointScale()) {
                    pnode.mQuat.setRotationArc(dir.normalize(), d.normalize());
                } else {
                    pnode.mQuat.setRotationArc(dir, d);
                }
            } else {
                pnode.mQuat = MtQuaternion::Identity;
            }
            rotMat *= MtMatrix(pnode.mQuat);
            pnode.mMat.m[0] = rotMat.m[0];
            pnode.mMat.m[1] = rotMat.m[1];
            pnode.mMat.m[2] = rotMat.m[2];
        }
    }
    if (mNodeNum >= 2) {
        cChainNode& pnode = *mppChainNodes[mNodeNum - 1];
        if (pnode.mRotMode == cChainNode::ROT_CHILD) {
            pnode.mMat.m[0] = mppChainNodes[mNodeNum - 2]->mMat.m[0];
            pnode.mMat.m[1] = mppChainNodes[mNodeNum - 2]->mMat.m[1];
            pnode.mMat.m[2] = mppChainNodes[mNodeNum - 2]->mMat.m[2];
            pnode.mQuat = MtQuaternion::Identity;
        }
    }
}

void uCnsTinyChain::cChainGroup::accumulateForce() {
    if (!isReady() || (mAttr & ATTR_NO_FORCE)) {
        return;
    }
    const bool enableTimeScale = (mpCnsChain->getAttr() & uCnsTinyChain::ATTR_ENABLE_TIMESCALE) != 0;
    const uModel* pModel = mpCnsChain->getModel();
    const f32 stepTime = getStepTime();
    const f32 stepTimeSq = stepTime * stepTime;
    const f32 prevStepScale = stepTime / mpCnsChain->mCalcStepTimeOld;
    const f32 stepScale = stepTime / mpCnsChain->mStepTime;
    const MtVector3 Gravity = mGravity * (stepTimeSq * mpCnsChain->mGravityScaling);
    const f32 WindCoef = mpCnsChain->mWindScaling * mWindCoef;
    const f32 Spring = mSpringCoef * mpCnsChain->mSpringScaling;
    f32 Damping;
    if (enableTimeScale) {
        Damping = (1.0f - (1.0f - mDamping) * (1.0f - mpCnsChain->mGlobalDamping)) * stepScale * 0.5f;
    } else {
        Damping = (1.0f - mDamping) * (1.0f - mpCnsChain->mGlobalDamping);
    }
    f32 LimitForce = 0.0f, LimitForceSq = 0.0f;
    if (mAttr & ATTR_FORCE_LIMIT) {
        LimitForce = mLimitForce * stepTime;
        LimitForceSq = LimitForce * LimitForce;
    }
    MtMatrix parent_mat_old_inverse = MtMatrix::Zero;
    MtVector3 sub_trans = MtVector3::Zero;
    MtMatrix tMat = mRootMat;
    for (u32 idx = 0; idx != mNodeNum; idx++) {
        cChainNode& cnode = *mppChainNodes[idx];
        cnode.mPrevPos = cnode.mMat.m[3];
        if (cnode.mAttach != cChainNode::ATTACH_NONE) {
            continue;
        }
        if ((mpCnsChain->getAttr() & uCnsTinyChain::ATTR_SCROLL_TRANS) && mpCnsChain->mCalcCounter == 1) {
            if (mpCnsChain->getAttr() & uCnsTinyChain::ATTR_SCROLL_ROT) {
                MtVector3 vec;
                if (idx == 1) {
                    if (isScale()) {
                        parent_mat_old_inverse = mpCnsChain->mTransParentMatOld.inverse();
                    } else {
                        parent_mat_old_inverse = mpCnsChain->mTransParentMatOld.inverseFast();
                    }
                }
                vec = cnode.mMat.m[3].transform(parent_mat_old_inverse);
                vec = vec.transform(mpCnsChain->mTransParentMat);
                cnode.mMat.m[3] = MtVector4(vec * mpCnsChain->mTransParentBlend + MtVector3(cnode.mMat.m[3] * (1.0f - mpCnsChain->mTransParentBlend)), 1.0f);
                vec = cnode.mOld.transform(parent_mat_old_inverse);
                vec = vec.transform(mpCnsChain->mTransParentMat);
                            cnode.mOld = vec * mpCnsChain->mTransParentBlend + cnode.mOld * (1.0f - mpCnsChain->mTransParentBlend);
            } else {
                const MtVector3 d = (mpCnsChain->mTransParentMat.m[3] - mpCnsChain->mTransParentMatOld.m[3]) * mpCnsChain->mTransParentBlend;
                cnode.mMat.m[3] += MtVector4(d, 0.0f);
                cnode.mOld += d;
            }
        }
        if (idx == 1 && mppChainNodes[0]->mAttach != cChainNode::ATTACH_NONE) {
            if ((mpCnsChain->getAttr() & uCnsTinyChain::ATTR_SCROLL_TRANS) && mpCnsChain->mCalcCounter == 1) {
                MtVector3 old_vec = mppChainNodes[0]->mOld;
                if (mpCnsChain->getAttr() & uCnsTinyChain::ATTR_SCROLL_ROT) {
                    MtVector3 vec;
                    vec = old_vec.transform(parent_mat_old_inverse);
                    vec = vec.transform(mpCnsChain->mTransParentMat);
                                    old_vec = vec * mpCnsChain->mTransParentBlend + old_vec * (1.0f - mpCnsChain->mTransParentBlend);
                } else {
                    const MtVector3 d = (MtVector3(mpCnsChain->mTransParentMat.m[3]) - MtVector3(mpCnsChain->mTransParentMatOld.m[3])) * mpCnsChain->mTransParentBlend;
                    old_vec += d;
                }
                sub_trans = MtVector3(mppChainNodes[0]->mMat.m[3]) - old_vec;
                mppChainNodes[0]->mOld = mppChainNodes[0]->mMat.m[3];
            } else {
                sub_trans = MtVector3(mppChainNodes[0]->mMat.m[3]) - mppChainNodes[0]->mOld;
            }
            sub_trans *= 1.0f - mTransForceCoef * mpCnsChain->mGlobalTransForceCoef;
            mppChainNodes[0]->mOld = mppChainNodes[0]->mMat.m[3];
        }
        cnode.mMat.m[3] += MtVector4(sub_trans, 0.0f);
        cnode.mOld += sub_trans;
    
        MtVector3 Trans = MtVector3::Zero;
        const uModel::Joint* pCJnt = pModel->getJointFromNo(cnode.mJointNo);
        if ((mAttr & ATTR_FORCE_SPRING) && idx != 0 && Spring != 0.0f) {
            if (mAttr & ATTR_FORCE_SPRING2) {
                if (!(cnode.mAttr & cChainNode::ATTR_SPRING_DISABLE)) {
                    MtVector3 spf = cnode.mMotPos - MtVector3(cnode.mMat.m[3]);
                    spf *= Spring;
                    Trans += spf;
                }
            } else {
                MtMatrix lmat(pCJnt->mQuat, pCJnt->mTrans);
                if (!(cnode.mAttr & cChainNode::ATTR_SPRING_DISABLE)) {
                    MtVector3 spf = lmat.m[3].transform(tMat) - cnode.mMat.m[3];
                    spf *= Spring;
                    Trans += spf;
                }
                cChainNode& pnode = *mppChainNodes[idx - 1];
                tMat = lmat * pnode.mMat;
            }
        }
        if (WindCoef != 0.0f) {
            if (mpCnsChain->getAttr() & uCnsTinyChain::ATTR_SCENE_WIND) {
                uGrassWind* p_wind[8];
                u32 found_wind;
                MtSphere sphere(MtVector3(cnode.mMat.m[3]), cnode.mR);
                MtAABB aabb;
                sphere.getBoundingAABB(aabb);
                found_wind = sScene::getInstance()->getWind(8, aabb, reinterpret_cast<cUnit**>(p_wind), 0xFFFFFFFFu, 0xFFFFFFFFu);
                for (u32 i = 0; i < found_wind; i++) {
                    MtVector3 lwind = p_wind[i]->getForce(MtVector3(cnode.mMat.m[3]));
                    lwind *= stepTimeSq * (WindCoef * cnode.mWindCoef);
                    Trans += lwind;
                }
            }
            Trans += mpCnsChain->mLocalWind * (stepTimeSq * (WindCoef * cnode.mWindCoef) * 0.5f);
        }
        if (enableTimeScale) {
            Trans += (Gravity + (MtVector3(cnode.mMat.m[3]) - cnode.mOld) * (1.0f - Damping) * (getStepTime() / mpCnsChain->mCalcStepTimeOld)) * (1.0f / (Damping + 1.0f));
        } else {
            Trans += Gravity + (MtVector3(cnode.mMat.m[3]) - cnode.mOld) * prevStepScale * Damping;
        }
        cnode.mOld = cnode.mMat.m[3];
        if (mAttr & ATTR_FORCE_LIMIT) {
            const f32 lsq = Trans.lengthSq();
            if (lsq != 0.0f && lsq > LimitForceSq) {
                Trans *= LimitForce / sqrt(lsq);
            }
        }
        cnode.mMat.m[3] += MtVector4(Trans, 0.0f);
    }
}

void uCnsTinyChain::cChainGroup::solveFriction(const MtVector3& pos, MtVector3& old, const MtVector3& v) {
    if (mFrictionCoef == 0.0f) {
        return;
    }
    MtVector3 v0 = pos - old;
    MtVector3 v1 = v;
    f32 len0 = v0.lengthSq();
    f32 len1 = v1.lengthSq();
    if (len0 > 0.001f && len1 > 0.001f) {
        len0 = sqrtf(len0);
        len1 = sqrtf(len1);
        f32 rhl = 1.0f / len0;
        v0 *= rhl;
        rhl = 1.0f / len1;
        v1 *= rhl;
        f32 f = v0.innerProduct(v1);
        f = 1.0f - fabsf(f);
        if (f > 0.001f) {
            v0 = v0.outerProduct(v1);
            v1 = v0.outerProduct(v1);
            v1 = v1.normalizeFast();
            old -= v1 * (len0 * (mFrictionCoef * f));
        }
    }
}

void uCnsTinyChain::cChainGroup::solveReflect(const MtVector3& pos, MtVector3& old, const MtVector3& v) {
    if (mReflectCoef == 0.0f) {
        return;
    }
    MtVector3 v0 = pos - old;
    const f32 n = v0.innerProduct(v);
    if (n < 0.0f) {
        MtMatrix mat = MtMatrix::Identity;
        MtMatrix imat;
        MtVector3 v1 = v.normalize();
        MtVector3 v2 = v0.outerProduct(v1);
        v2 = v2.normalize();
        v0 = v2.outerProduct(v1);
        mat.m[0] = MtVector4(v0, 0.0f);
        mat.m[1] = MtVector4(v1, 0.0f);
        mat.m[2] = MtVector4(v2, 0.0f);
        v0 = old - pos;
        imat = mat.transpose();
        v0 = v0.transformNormal(imat);
        v1 = MtVector3(v0.x, -v0.y, v0.z).transformNormal(mat) + pos;
        v2 = MtVector3(0.0f, v0.y, 0.0f).transformNormal(mat);
        old = v1 + v + v2 * (1.0f - mReflectCoef * mpCnsChain->mReflectScaling);
    }
}

void uCnsTinyChain::cChainGroup::solveStretch() {
    for (u32 idx = 1; idx < mNodeNum; idx++) {
        s32 pIdx;
        s32 cIdx;
        cIdx = (mAttr & ATTR_STRETCH_REVERSE) ? mNodeNum - idx : idx;
        pIdx = cIdx - 1;
        cChainNode& pnode = *mppChainNodes[pIdx];
        cChainNode& cnode = *mppChainNodes[cIdx];
        const f32 len = pnode.mLen;
        MtVector3 pd = pnode.mMat.m[3] - cnode.mMat.m[3];
        const f32 lensq = len * len;
        f32 dsq = pd.lengthSq();
        dsq = lensq / (lensq + dsq) - 0.5f;
        if ((mAttr & ATTR_SHRIVEL) && dsq >= 0.0f) {
            continue;
        }
        pd *= dsq;
        pd *= pnode.mElasticCoef;
        if (pnode.mAttach != cChainNode::ATTACH_NONE) {
            if (cnode.mAttach != cChainNode::ATTACH_NONE) {
                continue;
            }
            cnode.mMat.m[3] -= MtVector4(pd, 0.0f);
            cnode.mMat.m[3] -= MtVector4(pd, 0.0f);
        } else if (cnode.mAttach != cChainNode::ATTACH_NONE) {
            pnode.mMat.m[3] += MtVector4(pd, 0.0f);
            pnode.mMat.m[3] += MtVector4(pd, 0.0f);
        } else if (mAttr & ATTR_SIMPLEX) {
            cnode.mMat.m[3] -= MtVector4(pd, 0.0f);
            cnode.mMat.m[3] -= MtVector4(pd, 0.0f);
        } else {
            const f32 sumMass = pnode.mMass + cnode.mMass;
            MtVector3 s = pd;
            MtVector3 g = pd;
            if (sumMass != 0.0f) {
                s = pd * (2.0f * cnode.mMass / sumMass);
                g = pd * (2.0f * pnode.mMass / sumMass);
            }
            if (mAttr & ATTR_NO_ELASTIC) {
                if (!(mAttr & ATTR_STRETCH_REVERSE)) {
                    pnode.mOld -= s;
                    cnode.mMat.m[3] -= MtVector4(pd * 2.0f, 0.0f);
                    cnode.mOld -= s;
                }
            } else {
                pnode.mMat.m[3] += MtVector4(s, 0.0f);
                cnode.mMat.m[3] -= MtVector4(g, 0.0f);
            }
        }
    }
}

void uCnsTinyChain::cChainGroup::solveAngleLimit2() {
    const u32 lastIdx = mNodeNum - 1;
    MtMatrix rotMat = mRootMat;
    if (isJointScale()) {
        rotMat.m[0] = rotMat.m[0].normalize();
        rotMat.m[1] = rotMat.m[1].normalize();
        rotMat.m[2] = rotMat.m[2].normalize();
    } else if (isNScale()) {
        const MtVector3 scale = mpCnsChain->getModel()->mScale + MtVector3(FLT_EPSILON, FLT_EPSILON, FLT_EPSILON);
        rotMat.m[0] *= 1.0f / scale.x;
        rotMat.m[1] *= 1.0f / scale.y;
        rotMat.m[2] *= 1.0f / scale.z;
    } else if (isScale()) {
        f32 m = 1.0f / mpCnsChain->mScale;
        rotMat.m[0] *= m;
        rotMat.m[1] *= m;
        rotMat.m[2] *= m;
    }
    const f32 reflect = 1.0f - mReflectCoef * mpCnsChain->mReflectScaling;
    for (u32 idx = 1; idx != mNodeNum; idx++) {
        cChainNode& pnode = *mppChainNodes[idx - 1];
        cChainNode& cnode = *mppChainNodes[idx];
        if (isJointScale()) {
            rotMat.m[0] = rotMat.m[0].normalize();
            rotMat.m[1] = rotMat.m[1].normalize();
            rotMat.m[2] = rotMat.m[2].normalize();
        }
        if (pnode.mAngleMode != cChainNode::LIMIT_MODE_NONE) {
            bool act = false;
            const MtMatrix limAxis = pnode.mAngleAxis * rotMat;
            const MtVector3 npos = cnode.mMat.m[3] - pnode.mMat.m[3];
                    MtVector3 cpos = npos.transformNormal(limAxis.inverseFast());
            if (pnode.mAngleMode == cChainNode::LIMIT_MODE_2D) {
                cpos.z = 0.0f;
                act = true;
            }
            const f32 len = cpos.length();
            if (len <= FLT_EPSILON) {
                continue;
            }
            MtVector3 nvec = cpos * (1.0f / len);
            if (nvec.x < pnode.mLimitD) {
                const f32 r = sqrt(nvec.y * nvec.y + nvec.z * nvec.z) + FLT_EPSILON;
                const f32 t = pnode.mLimitR / r;
                nvec.x = pnode.mLimitD;
                nvec.y *= t;
                nvec.z *= t;
                if (mAttr & ATTR_NO_ELASTIC) {
                    cpos = nvec * pnode.mLen;
                } else {
                    cpos = nvec * len;
                }
                act = true;
            }
            if (act) {
                MtVector4 vec(cpos.transformNormal(limAxis) - npos, 0.0f);
                if (mAttr & ATTR_SIMPLEX) {
                    if (cnode.mAttach == cChainNode::ATTACH_NONE) {
                        cnode.mMat.m[3] += vec;
                        vec *= reflect;
                        cnode.mOld += vec;
                    }
                } else if (pnode.mAttach != cChainNode::ATTACH_NONE) {
                    if (cnode.mAttach == cChainNode::ATTACH_NONE) {
                        cnode.mMat.m[3] += vec;
                        vec *= reflect;
                        cnode.mOld += vec;
                    }
                } else if (cnode.mAttach != cChainNode::ATTACH_NONE) {
                    pnode.mMat.m[3] -= vec;
                    vec *= reflect;
                    pnode.mOld -= vec;
                } else {
                    const f32 sumMass = pnode.mMass + cnode.mMass;
                    MtVector3 s;
                    MtVector3 g;
                    if (sumMass == 0.0f) {
                        s = g = vec * 0.5f;
                    } else {
                        s = vec * (cnode.mMass / sumMass);
                        g = vec * (pnode.mMass / sumMass);
                    }
                    pnode.mMat.m[3] -= MtVector4(s, 0.0f);
                    cnode.mMat.m[3] += MtVector4(g, 0.0f);
                    pnode.mOld -= s * reflect;
                    cnode.mOld += g * reflect;
                }
                pnode.addHitFlg(HIT_ANGLE);
            }
        }
        if (idx != lastIdx) {
            const MtVector3 d = cnode.mMat.m[3] - pnode.mMat.m[3];
            const MtVector3 dir = pnode.mDir.transformNormal(rotMat);
            MtQuaternion quat;
            const f32 lenSq = d.lengthSq();
                    if (lenSq <= FLT_EPSILON) {
            quat = MtQuaternion::Identity;
        } else {
            quat = MtQuaternion(dir, d * (1.0f / sqrt(lenSq)));
        }
            const MtMatrix mat(quat);
            rotMat *= mat;
        }
    }
}

void uCnsTinyChain::cChainGroup::dragCapsuleEx(uCnsTinyChain::cChainNode& node0, uCnsTinyChain::cChainNode& node1, f32 rsq, const MtVector3& drag, const MtVector3* pContactPos) {
    f32 dA = 1.0f;
    f32 dB = 1.0f;
    if (pContactPos != nullptr) {
        dA = (*pContactPos - node0.mMat.pos()).lengthSq() - rsq;
        dB = (*pContactPos - node1.mMat.pos()).lengthSq() - rsq;
        if (dA < 0.0f) {
            dA = 0.0f;
        }
        if (dB < 0.0f) {
            dB = 0.0f;
        }
        if (dA == 0.0f && dB == 0.0f) {
            return;
        }
        if (dA > 1.0f) {
            dA = 1.0f;
        }
        if (dB > 1.0f) {
            dB = 1.0f;
        }
    }
    if (node0.mAttach == uCnsTinyChain::cChainNode::ATTACH_NONE) {
        const f32 d = dB / (dA + dB);
        const MtVector3 v = drag * d;
        solveReflect(node0.mMat.pos(), node0.mOld, v);
        node0.mMat.m[3] += MtVector4(v, 0.0f);
        solveFriction(node0.mMat.pos(), node0.mOld, v);
    }
    if (node1.mAttach == uCnsTinyChain::cChainNode::ATTACH_NONE) {
        const f32 d = dA / (dA + dB);
        const MtVector3 v = drag * d;
        solveReflect(node1.mMat.pos(), node1.mOld, v);
        node1.mMat.m[3] += MtVector4(v, 0.0f);
        solveFriction(node1.mMat.pos(), node1.mOld, v);
    }
}

void uCnsTinyChain::cChainGroup::subChainColSphere(uCnsTinyChain::cChainNode& node, uCnsTinyChain::cChainNode* * ppChainNodes, u32 startIdx, u32 num) {
    const u32 lastIdx = num - 1;
    const f32 scale = mpCnsChain->mScale;
    const f32 nodeR = node.mR * scale;
    MtContact contact;
    MtSphere sphere(node.mMat.pos(), nodeR);
    for (u32 i = startIdx; i <= lastIdx; ++i) {
        cChainNode& enode = *ppChainNodes[i];
        if (enode.mR <= 0.0f) {
            continue;
        }
        const f32 enodeR = enode.mR * scale;
        switch (node.mShapeObject) {
        case SHAPE_SPHERE:
            MtCollision::closest(sphere, MtSphere(enode.mMat.pos(), enodeR), &contact, nullptr);
            if (contact.bFind) {
                node.mHit |= HIT_SELF;
                enode.mHit |= HIT_SELF;
                f32 prate, erate;
                const f32 sumMass = node.mMass + enode.mMass;
                prate = sumMass == 0.0f ? 0.5f : enode.mMass / sumMass;
                prate *= contact.distance;
                erate = contact.distance - prate;
                dragSphere(node, contact.normal * prate);
                dragSphere(enode, -contact.normal * erate);
            }
            break;
        case SHAPE_CAPSULE:
            if (i == lastIdx) {
                break;
            }
            {
                cChainNode& enodeNext = *ppChainNodes[i + 1];
                MtCollision::closest(MtCapsule(enode.mMat.pos(), enodeNext.mMat.pos(), enodeR), sphere, nullptr, &contact);
                if (contact.bFind) {
                    node.mHit |= HIT_SELF;
                    enode.mHit |= HIT_SELF;
                    f32 prate, erate;
                    const f32 sumMass = node.mMass + enode.mMass;
                    prate = sumMass == 0.0f ? 0.5f : enode.mMass / sumMass;
                    prate *= contact.distance;
                    erate = contact.distance - prate;
                    dragSphere(node, contact.normal * prate);
                    dragCapsule(enode, enodeNext, enodeR * enodeR, -contact.normal * erate, &contact.pos);
                }
            }
            break;
        }
    }
}

void uCnsTinyChain::cChainGroup::subChainColCapsule(uCnsTinyChain::cChainNode& node, uCnsTinyChain::cChainNode& nodeNext, uCnsTinyChain::cChainNode* * ppChainNodes, u32 startIdx, u32 num) {
    const u32 lastIdx = num - 1;
    const f32 scale = mpCnsChain->mScale;
    MtContact contact;
    MtCapsule capsule(node.mMat.pos(), nodeNext.mMat.pos(), node.mR);
    for (u32 i = startIdx; i <= lastIdx; ++i) {
        cChainNode& enode = *ppChainNodes[i];
        if (enode.mR <= 0.0f) {
            continue;
        }
        const f32 enodeR = enode.mR * scale;
        switch (node.mShapeObject) {
        case SHAPE_SPHERE:
            MtCollision::closest(capsule, MtSphere(enode.mMat.pos(), enodeR), &contact, nullptr);
            if (contact.bFind) {
                node.mHit |= HIT_SELF;
                enode.mHit |= HIT_SELF;
                f32 prate, erate;
                const f32 sumMass = node.mMass + enode.mMass;
                prate = sumMass == 0.0f ? 0.5f : enode.mMass / sumMass;
                prate *= contact.distance;
                erate = contact.distance - prate;
                dragCapsule(node, nodeNext, node.mR * node.mR, contact.normal * prate, &contact.pos);
                dragSphere(enode, -contact.normal * erate);
            }
            break;
        case SHAPE_CAPSULE:
            if (i == lastIdx) {
                break;
            }
            {
                cChainNode& enodeNext = *ppChainNodes[i + 1];
                MtCollision::closest(capsule, MtCapsule(enode.mMat.pos(), enodeNext.mMat.pos(), enodeR), &contact, nullptr);
                if (contact.bFind) {
                    node.mHit |= HIT_SELF;
                    enode.mHit |= HIT_SELF;
                    f32 prate, erate;
                    const f32 sumMass = node.mMass + enode.mMass;
                    prate = sumMass == 0.0f ? 0.5f : enode.mMass / sumMass;
                    prate *= contact.distance;
                    erate = contact.distance - prate;
                    dragCapsule(node, nodeNext, node.mR * node.mR, contact.normal * prate, &contact.pos);
                    dragCapsule(enode, enodeNext, enodeR * enodeR, -contact.normal * erate, &contact.pos);
                }
            }
            break;
        }
    }
}

void uCnsTinyChain::cChainGroup::modelColSphere(u32 idx) {
    MtContact contact;
    cChainNode& node = *mppChainNodes[idx];
    const MtSphere jntGeom(node.mMat.pos(), node.mR);
    u32 num = mpCnsChain->mpModelColRes != nullptr ? mpCnsChain->mpModelColRes->getColInfoNum() : 0;
    for (u32 i = 0; i < num; ++i) {
        const nChain::ColInfo* pData = mpCnsChain->mpModelColRes->getColInfo(i);
        switch (pData->shape) {
        case nChain::ColInfo::SHAPE_SPHERE:
            MtCollision::closest(jntGeom, mpCnsChain->getSphere(*pData), &contact, nullptr);
            break;
        case nChain::ColInfo::SHAPE_CAPSULE:
            MtCollision::closest(mpCnsChain->getCapsule(*pData), jntGeom, nullptr, &contact);
            break;
        case nChain::ColInfo::SHAPE_OBB:
            MtCollision::closest(mpCnsChain->getOBB(*pData), jntGeom, nullptr, &contact);
            break;
        default:
            contact.bFind = false;
            break;
        }
        if (contact.bFind) {
            node.mHit |= HIT_OBJECT;
            contact.normal *= contact.distance;
            dragSphereEx(node, contact.normal);
        }
    }
}

void uCnsTinyChain::cChainGroup::modelColCapsule(u32 idx) {
    if (idx == mNodeNum - 1) {
        return;
    }
    cChainNode& node = *mppChainNodes[idx];
    cChainNode& nodeNext = *mppChainNodes[idx + 1];
    MtContact contact;
    const MtCapsule jntGeom(node.mMat.pos(), nodeNext.mMat.pos(), node.mR);
    const f32 rsq = jntGeom.r * jntGeom.r;
    u32 num = mpCnsChain->getModelColNum();
    for (u32 i = 0; i < num; i++) {
        const nChain::ColInfo* pData = mpCnsChain->getModelColData(i);
        switch (pData->shape) {
        case nChain::ColInfo::SHAPE_SPHERE:
            MtCollision::closest(jntGeom, mpCnsChain->getSphere(*pData), &contact, nullptr);
            break;
        case nChain::ColInfo::SHAPE_CAPSULE:
            MtCollision::closest(jntGeom, mpCnsChain->getCapsule(*pData), &contact, nullptr);
            break;
        case nChain::ColInfo::SHAPE_OBB:
            MtCollision::closest(mpCnsChain->getOBB(*pData), jntGeom, nullptr, &contact);
            break;
        default:
            contact.bFind = false;
            break;
        }
        if (contact.bFind) {
            node.mHit |= HIT_OBJECT;
            contact.normal *= contact.distance;
            dragCapsuleEx(node, nodeNext, rsq, contact.normal, &contact.pos);
        }
    }
}

const MtCapsule uCnsTinyChain::getCapsule(const nChain::ColInfo& data) {
    uModel* pModel;
    f32 scale;
    if (mpModelCol != nullptr) {
        pModel = mpModelCol;
        scale = mModelColScale;
    } else {
        pModel = mpModel;
        scale = mScale;
    }
    const uModel::Joint* pRefJnt = pModel->getJointFromNo(static_cast<u8>(data.ref_joint_no));
    const uModel::Joint* pPairJoint = pModel->getJointFromNo(static_cast<u8>(data.pair_joint_no));
    MtCapsule capsule(data.position, data.extent, data.radius);
    capsule.p0 *= scale;
    capsule.p1 *= scale;
    capsule.r *= scale;
    if (pRefJnt != nullptr) {
        capsule.p0 = MtVector3(capsule.p0.transform(pRefJnt->mWmat));
    } else {
        capsule.p0 = MtVector3(capsule.p0.transform(pModel->getWorldMatrix(-1)));
    }
    if (pPairJoint != nullptr) {
        capsule.p1 = MtVector3(capsule.p1.transform(pPairJoint->mWmat));
    } else {
        capsule.p1 = MtVector3(capsule.p1.transform(pModel->getWorldMatrix(-1)));
    }
    return capsule;
}

const MtOBB uCnsTinyChain::getOBB(const nChain::ColInfo& data) {
    uModel* pModel;
    f32 scale;
    if (mpModelCol != nullptr) {
        pModel = mpModelCol;
        scale = mModelColScale;
    } else {
        pModel = mpModel;
        scale = mScale;
    }
    const uModel::Joint* pRefJnt = pModel->getJointFromNo(static_cast<u8>(data.ref_joint_no));
    MtMatrix coord;
    coord.setRotateXYZ(data.angle);
    coord.m[3] = MtVector4(data.position, 0.0f);
    coord.m[3] *= scale;
    if (pRefJnt != nullptr) {
        coord *= pRefJnt->mWmat;
    }
    return MtOBB(data.extent, coord);
}

void uCnsTinyChain::cChainGroup::solveScrollCollision() {
    if (mpCnsChain->mAttr & uCnsTinyChain::ATTR_VIRTUAL_GROUND) {
        const f32 GroundLevel = mpCnsChain->mGroundLevel;
        for (u32 idx = 0; idx < mNodeNum; ++idx) {
            cChainNode& node = *mppChainNodes[idx];
            if (node.mR == 0.0f) {
                continue;
            }
            const f32 posY = node.mMat.m[3].y - node.mR;
            switch (node.getShapeScroll()) {
            case SHAPE_SPHERE:
                if (GroundLevel > posY) {
                    node.mHit |= HIT_SCROLL;
                    dragSphereEx(node, MtVector3(0.0f, GroundLevel - posY, 0.0f));
                }
                break;
            case SHAPE_CAPSULE:
                if (idx != mNodeNum - 1) {
                    cChainNode& nodeNext = *mppChainNodes[idx + 1];
                    const f32 posYNext = nodeNext.mMat.m[3].y - node.mR;
                    if (GroundLevel > posY) {
                        node.mHit |= HIT_SCROLL;
                        node.mMat.m[3].y = GroundLevel;
                    }
                    if (GroundLevel > posYNext) {
                        node.mHit |= HIT_SCROLL;
                        nodeNext.mMat.m[3].y = GroundLevel;
                    }
                }
                break;
            }
        }
        return;
    }
    if (mAttr & ATTR_SCROLL_TRAVERSE) {
        sCollision::PreTraverseInfo preTraverseInfo;
        MtVector3 max_v(-FLT_MAX);
        MtVector3 min_v(FLT_MAX);
        for (u32 idx = 0; idx != mNodeNum; ++idx) {
            const cChainNode& cnode = *mppChainNodes[idx];
            if (cnode.getAttach() != cChainNode::ATTACH_NONE || cnode.mR == 0.0f) {
                continue;
            }
            MtVector3 pos_max = cnode.mMat.pos();
            MtVector3 pos_min = cnode.mMat.pos();
            pos_max += cnode.mR;
            pos_min -= cnode.mR;
            max_v = max_v.maximize(pos_max);
            min_v = min_v.minimize(pos_min);
            pos_max = pos_min = cnode.mPrevPos;
            pos_max += cnode.mR;
            pos_min -= cnode.mR;
            max_v = max_v.maximize(pos_max);
            min_v = min_v.minimize(pos_min);
        }
        MtGeomAABB aabb(min_v, max_v);
        sCollision::getInstance()->correctTraverse(aabb, preTraverseInfo, mpCnsChain->mSbcParam);
        for (u32 idx = 0; idx < mNodeNum; ++idx) {
            cChainNode& node = *mppChainNodes[idx];
            const MtVector3& old = node.mPrevPos;
            MtVector3 pos = node.mMat.pos();
            switch (node.getShapeScroll()) {
            case SHAPE_SPHERE: {
                const MtSphere jntGeom(MtVector3::Zero, node.mR);
                if (sCollision::getInstance()->adjustPositionCached(pos, old, jntGeom, preTraverseInfo, mpCnsChain->mSbcParam)) {
                    node.mHit |= HIT_SCROLL;
                    dragSphereEx(node, pos - node.mMat.pos());
                }
                break;
            }
            case SHAPE_CAPSULE:
                if (idx != mNodeNum - 1) {
                    cChainNode& nodeNext = *mppChainNodes[idx + 1];
                    const MtCapsule jntGeom(MtVector3::Zero, MtVector3(nodeNext.mMat.m[3] - node.mMat.m[3]), node.mR);
                    if (sCollision::getInstance()->adjustPositionCached(pos, old, jntGeom, preTraverseInfo, mpCnsChain->mSbcParam)) {
                        node.mHit |= HIT_SCROLL;
                        dragCapsuleEx(node, nodeNext, node.mR * node.mR, pos - node.mMat.pos(), nullptr);
                    }
                }
                break;
            }
        }
    } else {
        for (u32 idx = 0; idx != mNodeNum; ++idx) {
            cChainNode& node = *mppChainNodes[idx];
            if (node.mR == 0.0f) {
                continue;
            }
            const MtVector3& old = node.mPrevPos;
            MtVector3 pos = node.mMat.pos();
            switch (node.getShapeScroll()) {
            case SHAPE_SPHERE: {
                const MtSphere jntGeom(MtVector3::Zero, node.mR);
                if (sCollision::getInstance()->adjustPosition(pos, old, jntGeom, mpCnsChain->mSbcParam)) {
                    node.mHit |= HIT_SCROLL;
                    dragSphereEx(node, pos - node.mMat.pos());
                }
                break;
            }
            case SHAPE_CAPSULE:
                if (idx != mNodeNum - 1) {
                    cChainNode& nodeNext = *mppChainNodes[idx + 1];
                    const MtCapsule jntGeom(MtVector3::Zero, MtVector3(nodeNext.mMat.m[3] - node.mMat.m[3]), node.mR);
                    if (sCollision::getInstance()->adjustPosition(pos, old, jntGeom, mpCnsChain->mSbcParam)) {
                        node.mHit |= HIT_SCROLL;
                        dragCapsuleEx(node, nodeNext, node.mR * node.mR, pos - node.mMat.pos(), nullptr);
                    }
                }
                break;
            }
        }
    }
}

void uCnsTinyChain::cChainGroup::solveColliderCollision() {
    const u32 phaseNo = 0;
    if (sCollision::getInstance()->mCollider.getRunCount() == 0) {
        return;
    }
    updateColliderNode();
    sCollision::getInstance()->mCollider.enumContactDirect(mColNode, mColType, phaseNo, mpCnsChain, static_cast<sCollision::OBJ_FUNC>(&uCnsTinyChain::callBackObjectCollision), 0, 3);
    for (u32 i = 0; i < mNodeNum; i++) {
        cChainNode& cnode = *mppChainNodes[i];
        if (cnode.mHit & HIT_COLLIDER) {
            solveReflect(cnode.mMat.pos(), cnode.mOld, cnode.mCollAdjust);
            cnode.mMat.m[3] += MtVector4(cnode.mCollAdjust, 0.0f);
            solveFriction(cnode.mMat.pos(), cnode.mOld, cnode.mCollAdjust);
            cnode.mCollAdjust = MtVector3::Zero;
        }
    }
}

void uCnsTinyChain::cChainGroup::updateColliderNode() {
    if ((this->mAttr & (ATTR_COLLISION_COLLIDER | ATTR_ENTRY_COLLIDER)) == 0) {
        return;
    }
    if (this->mResetColliderNode) {
        this->mResetColliderNode = false;
        this->mColNode.eraseGeometryAll();
        for (u32 i = 0; i < this->mNodeNum; i++) {
            cChainNode& node0 = *this->mppChainNodes[i];
            if (node0.mShapeObject == SHAPE_SPHERE) {
                this->mColNode.addGeometry(&node0.mGeomSphere, 0xffffffffu, 0xffffffffu, nullptr, false, false);
            } else if (node0.mShapeObject == SHAPE_CAPSULE) {
                if (i != this->mNodeNum - 1) {
                    this->mColNode.addGeometry(&node0.mGeomCapsule, 0xffffffffu, 0xffffffffu, nullptr, false, false);
                }
            } else {
                this->mColNode.addGeometry(nullptr, 0xffffffffu, 0xffffffffu, nullptr, false, false);
            }
        }
    }
    this->mColNode.setAttribute(this->mColAttribute);
    this->mColNode.setGroup(this->mColGroup);
    this->mColNode.setUserDataPtr(this);
    for (u32 i = 0; i < this->mNodeNum; i++) {
        cChainNode& node0 = *this->mppChainNodes[i];
        if (node0.mShapeObject == SHAPE_SPHERE) {
            node0.mCollAdjust = MtVector3::Zero;
            node0.mGeomSphere.mSphere.pos = node0.mMat.m[3];
            node0.mGeomSphere.mSphere.r = node0.mR;
        } else if (node0.mShapeObject == SHAPE_CAPSULE) {
            if (i != this->mNodeNum - 1) {
                cChainNode& node1 = *this->mppChainNodes[i + 1];
                node0.mCollAdjust = MtVector3::Zero;
                node1.mCollAdjust = MtVector3::Zero;
                node0.mGeomCapsule.mCapsule.p0 = node0.mMat.m[3];
                node0.mGeomCapsule.mCapsule.p1 = node1.mMat.m[3];
                node0.mGeomCapsule.mCapsule.r = node0.mR;
            }
        }
    }
}

MtObject* uCnsTinyChain::MyDTI::newInstance() const {
    return new (16u) uCnsTinyChain;
}

void* uCnsTinyChain::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uCnsTinyChain::DTI)->memAlloc(sz, align, uCnsTinyChain::DTI.mID);
}

void uCnsTinyChain::usage() {
}

uCnsTinyChain::uCnsTinyChain() : mAttr(ATTR_DEFAULT), mStepTime(0.016666f), mGravityScaling(1.0f), mGlobalTransForceCoef(1.0f), mGlobalDamping(0.0f), mSpringScaling(1.0f), mWindScaling(1.0f), mReflectScaling(1.0f), mSolveStrNum(1), mSolveAngNum(1), mSolveMdlColNum(1), mSolveSelColNum(1), mSolveScrColNum(1), mSolveChnColNum(1), mpResource(nullptr), mppChainGroups(nullptr), mStabilizeNum(0), mpModelColRes(nullptr), mpModelCol(nullptr), mModelColScale(1.0f), mpTransParent(nullptr), mTransParentMat(MtMatrix::Identity), mTransParentMatOld(MtMatrix::Identity), mTransParentBlend(1.0f), mSbcParam(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true), mGroundLevel(0.0f), mTimeScale(1.0f), mTimeScaleOld(1.0f), mTimeCoef(1.0f), mLocalWind(0.0f, 0.0f, 0.0f), mWindNum(0), mActTime(0.0f), mCalcStepTime(0.0f), mCalcStepTimeOld(1.0f), mSolveMaxNum(0), mCostStr(0.0f), mCostAng(0.0f), mCostObj(0.0f), mCostSel(0.0f), mCostScr(0.0f), mCostChn(0.0f), mDependJointNum(0), mpDependJoints(nullptr), mScale(1.0f), mPrevModelNullMat(MtMatrix::Identity), mRestart(0), mAfterEnable(false), mIsScale(false), mIsNScale(false), mWarpFlag(false) {
    memset(mWindAmp, 0, sizeof(mWindAmp));
    memset(mWindCycle, 0, sizeof(mWindCycle));
    mPrevEnable = mEnable;
    mCalcCounter = 0;
}

uCnsTinyChain::~uCnsTinyChain() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    if (mpModelColRes != nullptr) {
        mpModelColRes->release();
        mpModelColRes = nullptr;
    }
    if (mpDependJoints == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uCnsTinyChain::DTI)->memFree(static_cast<void*>(mpDependJoints));
}

void uCnsTinyChain::createProperty(MtPropertyList& s) {
    this->uCnsGroup::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mAttr", &mAttr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGravityScaling", &mGravityScaling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGlobalDamping", &mGlobalDamping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGlobalTransForceCoef", &mGlobalTransForceCoef, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpringScaling", &mSpringScaling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindScaling", &mWindScaling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflectScaling", &mReflectScaling, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundLevel", &mGroundLevel, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Restart", static_cast<MT_MFUNC>(&::uCnsTinyChain::restart), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Warp", static_cast<MT_MFUNC>(&::uCnsTinyChain::warpChain), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Reset Param", static_cast<MT_MFUNC>(&::uCnsTinyChain::resetChainParam), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStabilizeNum", &mStabilizeNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStepTime", &mStepTime, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveStrNum", &mSolveStrNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveAngNum", &mSolveAngNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveSelColNum", &mSolveSelColNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveChnColNum", &mSolveChnColNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveMdlColNum", &mSolveMdlColNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSolveScrColNum", &mSolveScrColNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Reset Depned", static_cast<MT_MFUNC>(&::uCnsTinyChain::reset), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpModelCol", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::getModelCol), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::setModelCol), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpModelColRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::getModelColRes), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::setModelColRes), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTransParent", reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::getTransParent), reinterpret_cast<MT_MFUNC>(&::uCnsTinyChain::setTransParent), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mTransParentMat", &mTransParentMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTransParentBlend", &mTransParentBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLocalWind", &mLocalWind, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindNum", &mWindNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindCycle", &mWindCycle[0], 32u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindAmp", &mWindAmp[0], 32u, 5u);
}

void uCnsTinyChain::restart() {
    mRestart = 1;
}

void uCnsTinyChain::warpChain() {
    mWarpFlag = true;
}

void uCnsTinyChain::resetChainParam() {
    for (u32 i = 0; i < mGroupNum; i++) {
        mppChainGroups[i]->resetParam();
    }
    if (mEnable && !mPrevEnable) {
        mPrevEnable = true;
    }
    uModel* pmod = getModel();
    if (pmod != nullptr) {
        mPrevModelNullMat = pmod->mWmat;
    }
}

static auto ddon_emit_0x01b681d0 __attribute__((used)) = &uCnsTinyChain::getModelCol;

void uCnsTinyChain::setModelCol(uModel* pModel) {
    mpModelCol = pModel;
    if (pModel != nullptr) {
        mModelColScale = pModel->mScale.y;
    } else {
        mModelColScale = 1.0f;
    }
}

static auto ddon_emit_0x01b681e0 __attribute__((used)) = &uCnsTinyChain::getModelColRes;

void uCnsTinyChain::setModelColRes(rChainCol* pres) {
    if (mpModelColRes != nullptr) {
        mpModelColRes->release();
        mpModelColRes = nullptr;
    }
    mpModelColRes = pres;
    if (pres == nullptr) {
        return;
    }
    pres->addRef();
}

static auto ddon_emit_0x01b681f0 __attribute__((used)) = &uCnsTinyChain::getTransParent;

void uCnsTinyChain::setTransParent(uModel* parent_model_ptr) {
    if (parent_model_ptr == mpTransParent) {
        return;
    }
    mpTransParent = parent_model_ptr;
    if (parent_model_ptr == nullptr) {
        return;
    }
    mTransParentMatOld.m[0].x = parent_model_ptr->mWmat.m[0].x;
    mTransParentMatOld.m[0].y = parent_model_ptr->mWmat.m[0].y;
    mTransParentMatOld.m[0].z = parent_model_ptr->mWmat.m[0].z;
    mTransParentMatOld.m[0].w = parent_model_ptr->mWmat.m[0].w;
    mTransParentMatOld.m[1] = parent_model_ptr->mWmat.m[1];
    mTransParentMatOld.m[2] = parent_model_ptr->mWmat.m[2];
    mTransParentMatOld.m[3] = parent_model_ptr->mWmat.m[3];
}

MtUI* uCnsTinyChain::createUI(MtProperty& prop) {
    return this->uCnsGroup::createUI(prop);
}

void uCnsTinyChain::move() {
    if ((mAttr & 0x800000u) == 0) {
        this->uCnsGroup::move();
        if (mpModelCol != nullptr) {
            if ((mpModelCol->mBeFlag - 1u) > 1u) {
                mpModelCol = nullptr;
            }
        }
        if (mpTransParent != nullptr) {
            if ((mpTransParent->mBeFlag - 1u) > 1u) {
                mpTransParent = nullptr;
            }
        }
        if (mRestart == 2) {
            setConstraintEnable(true);
            mRestart = 0;
        } else {
            if (mRestart == 1) {
                setConstraintEnable(false);
                mRestart = 2;
            }
        }
        mPrevEnable = mEnable;
        registCollider();
    }
}

void uCnsTinyChain::moveAfter() {
    if (mpModel == nullptr) {
        return;
    }
    if ((mAttr & 0x10000000u) == 0) {
        return;
    }
    mAfterEnable = true;
    mpModel->updateWorldMatrix();
    mAfterEnable = false;
}

void uCnsTinyChain::draw(cDraw* pDraw) {
}

void uCnsTinyChain::applyWorldOffset(const MtVector3& offset, const MtVector3& abusolute_offset) {
    for (u32 i = 0; i < mGroupNum; ++i) {
        mppChainGroups[i]->applyWorldOffset(offset);
    }
    mTransParentMat.m[3] += MtVector4(offset, 0.0f);
}

void uCnsTinyChain::warp(const MtMatrix& before, const MtMatrix& after) {
    const MtMatrix rmat = before.inverseFast() * after;
    const MtVector3 oldPos = before.pos();
    const MtVector3 newPos = after.pos();
    for (u32 i = 0; i < mGroupNum; i++) {
        cChainGroup* pGroup = mppChainGroups[i];
        for (u32 j = 0; j < pGroup->mNodeNum; j++) {
            MtVector3 v = pGroup->mppChainNodes[j]->mOld;
            v -= oldPos;
            v = v.transformNormal(rmat);
            v += newPos;
            pGroup->mppChainNodes[j]->mOld = v;
    
            v = pGroup->mppChainNodes[j]->mMat.pos();
            v -= oldPos;
            v = v.transformNormal(rmat);
            v += newPos;
            pGroup->mppChainNodes[j]->mMat.setPos(v);
        }
    }
}

void uCnsTinyChain::calcCost() {
    mSolveMaxNum = mSolveStrNum > mSolveMdlColNum ? mSolveStrNum : mSolveMdlColNum;
    if (mSolveMaxNum < mSolveAngNum) {
        mSolveMaxNum = mSolveAngNum;
    }
    if (mSolveMaxNum < mSolveSelColNum) {
        mSolveMaxNum = mSolveSelColNum;
    }
    if (mSolveMaxNum < mSolveScrColNum) {
        mSolveMaxNum = mSolveScrColNum;
    }
    if (mSolveMaxNum < mSolveChnColNum) {
        mSolveMaxNum = mSolveChnColNum;
    }
    mCostStr = mSolveStrNum != 0 ? 1.0f / (static_cast<f32>(mSolveStrNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
    mCostObj = mSolveMdlColNum != 0 ? 1.0f / (static_cast<f32>(mSolveMdlColNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
    mCostAng = mSolveAngNum != 0 ? 1.0f / (static_cast<f32>(mSolveAngNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
    mCostSel = mSolveSelColNum != 0 ? 1.0f / (static_cast<f32>(mSolveSelColNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
    mCostScr = mSolveScrColNum != 0 ? 1.0f / (static_cast<f32>(mSolveScrColNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
    mCostChn = mSolveChnColNum != 0 ? 1.0f / (static_cast<f32>(mSolveChnColNum) / static_cast<f32>(mSolveMaxNum)) : 0.0f;
}

bool uCnsTinyChain::preupdate() {
    mIsScale = mIsNScale = false;
    uModel* pModel = getModel();
    if (pModel == nullptr) {
        return false;
    }
    MtVector3 scale = pModel->mScale;
    uCoord* pParent = pModel->mpParent;
    while (pParent != nullptr) {
        const MtVector3& scl = pParent->mScale;
        scale.x *= scl.x;
        scale.y *= scl.y;
        scale.z *= scl.z;
        pParent = pParent->mpParent;
    }
    if (scale.x != scale.y || scale.y != scale.z) {
        mScale = scale.y > scale.x ? scale.y : scale.x;
        mScale = scale.z > mScale ? scale.z : mScale;
        mIsScale = mIsNScale = true;
    } else {
        mScale = scale.x;
        if (mScale != 1.0f) {
            mIsScale = true;
            mIsNScale = false;
        } else {
            mIsScale = mIsNScale = false;
        }
    }
    if (mScale == 0.0f) {
        return false;
    }
    mPrevModelNullMat = pModel->mWmat;
    return true;
}

void uCnsTinyChain::reset() {
    uModel* pModel = getModel();
    if (pModel == nullptr) {
        return;
    }
    const u32 JointMax = 256;
    pModel->mUpdateJointDependencyReq = true;
    for (u32 i = 0; i < mGroupNum; ++i) {
        const cChainGroup& list = *mppChainGroups[i];
        bool calcFlg = false;
        for (s32 i = static_cast<s32>(list.mNodeNum) - 1; i >= 0; --i) {
            cChainNode* node = list.mppChainNodes[i];
            if (calcFlg) {
                node->mCalc = cChainNode::CALC_MATRIX;
            } else if (node->getAttach() == cChainNode::ATTACH_CONST) {
                node->mCalc = cChainNode::CALC_MATRIX;
                calcFlg = true;
            }
        }
    }
    bool dependJoints[JointMax] = {};
    for (u32 i = 0; i < mGroupNum; ++i) {
        cChainGroup& list = *mppChainGroups[i];
        if (list.mNodeNum == 0) {
            continue;
        }
        uModel::Joint* pJnt = pModel->getJointFromNo(static_cast<u8>(list.mppChainNodes[0]->mJointNo));
        if (pJnt != nullptr && pJnt->mParentIndex != 255) {
            const u32 idx = pJnt->mParentIndex;
            dependJoints[idx] = true;
        }
        for (u32 i = 0; i < list.mNodeNum; ++i) {
            if (list.mppChainNodes[i]->getAttach() == cChainNode::ATTACH_REFJOINT
                && pModel->getJointFromNo(static_cast<u8>(list.mppChainNodes[i]->mJointNo)) != nullptr) {
                const u32 idx = list.mppChainNodes[i]->mRefJntNo;
                dependJoints[pModel->getJointIndexFromNo(idx)] = true;
            }
        }
    }
    if (mpModelColRes != nullptr) {
        const u32 num = mpModelColRes->getColInfoNum();
        for (u32 i = 0; i < num; ++i) {
            if (mpModelColRes->getColInfo(i)->shape == nChain::ColInfo::SHAPE_CAPSULE) {
                const u32 idx = static_cast<u8>(mpModelColRes->getColInfo(i)->pair_joint_no);
                dependJoints[pModel->getJointIndexFromNo(idx)] = true;
            }
            const u32 idx = static_cast<u8>(mpModelColRes->getColInfo(i)->ref_joint_no);
            dependJoints[pModel->getJointIndexFromNo(idx)] = true;
        }
    }
    mDependJointNum = 0;
    for (u32 i = 0; i < JointMax; ++i) {
        if (dependJoints[i]) {
            ++mDependJointNum;
        }
    }
    if (mpDependJoints != nullptr) {
        MtMemoryAllocator::getAllocator(DTI)->memFree(mpDependJoints);
    }
    if (mDependJointNum != 0) {
        const u32 size = mDependJointNum * sizeof(u8);
        mpDependJoints = static_cast<u8*>(MtMemoryAllocator::getAllocator(DTI)->memAlloc(size, 16));
        u32 c = 0;
        for (u32 i = 0; i < JointMax; ++i) {
            if (dependJoints[i]) {
                mpDependJoints[c++] = i;
            }
        }
    } else {
        mpDependJoints = nullptr;
    }
}

void uCnsTinyChain::setResource(cResource* pRes) {
    if (pRes != nullptr) {
        const MtDTI& t0 = pRes->getDTI();
        MT_CTSTR v0_1 = rCnsTinyChain::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                setCnsTinyChainRes(static_cast<rCnsTinyChain*>(pRes));
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
}

void uCnsTinyChain::setCnsTinyChainRes(rCnsTinyChain* pRes) {
    if (mpResource == pRes) {
        return;
    }
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
    mpResource = pRes;
    if (mpResource != nullptr) {
        mpResource->addRef();
        uConstraint::setResource(pRes);
        u32 srcNodeIdx = 0;
        mAttr = pRes->mData.Attr;
        mStepTime = pRes->mData.StepTime;
        mGravityScaling = pRes->mData.GravityScaling;
        mGlobalDamping = pRes->mData.GlobalDamping;
        mGlobalTransForceCoef = pRes->mData.GlobalTransForceCoef;
        mSpringScaling = pRes->mData.SpringScaling;
        mWindScaling = pRes->mData.WindScaling;
        mSolveStrNum = pRes->mData.SolveStrNum;
        mSolveAngNum = pRes->mData.SolveAngNum;
        mSolveMdlColNum = pRes->mData.SolveMdlColNum;
        mSolveScrColNum = pRes->mData.SolveScrColNum;
        mSolveSelColNum = pRes->mData.SolveSelColNum;
        mSolveChnColNum = pRes->mData.SolveChnColNum;
        setGroupNum(pRes->mData.ChainGroupNum);
        for (u32 i = 0; i < mGroupNum; ++i) {
            uCnsTinyChain::cChainGroup* pDestUnit = mppChainGroups[i];
            const rCnsTinyChain::ChainGroup* pSrcUnit = &pRes->mpChainGroup[i];
            pDestUnit->setNodeNum(pSrcUnit->NodeNum);
            pDestUnit->mAttr = pSrcUnit->Attr;
            pDestUnit->mColAttribute = pSrcUnit->ColAttribute;
            pDestUnit->mColGroup = pSrcUnit->ColGroup;
            pDestUnit->mColType = pSrcUnit->ColType;
            pDestUnit->mGravity = pSrcUnit->Gravity;
            pDestUnit->mDamping = pSrcUnit->Damping;
            pDestUnit->mTransForceCoef = pSrcUnit->TransForceCoef;
            pDestUnit->mSpringCoef = pSrcUnit->SpringCoef;
            pDestUnit->mWindCoef = pSrcUnit->WindCoef;
            pDestUnit->mLimitForce = pSrcUnit->LimitForce;
            pDestUnit->mFrictionCoef = pSrcUnit->FrictionCoef;
            pDestUnit->mReflectCoef = pSrcUnit->ReflectCoef;
            for (u32 j = 0; j < pSrcUnit->NodeNum; ++j) {
                uCnsTinyChain::cChainNode* pDestNode = pDestUnit->mppChainNodes[j];
                const rCnsTinyChain::ChainNode* pSrcNode = &pRes->mpChainNode[srcNodeIdx++];
                pDestNode->mJointNo = pSrcNode->JointNo;
                pDestNode->mAttr = pSrcNode->Attr;
                pDestNode->mAttach = pSrcNode->Attach;
                pDestNode->mRotMode = pSrcNode->RotMode;
                pDestNode->mAngleMode = pSrcNode->AngleMode;
                pDestNode->mRefJntNo = pSrcNode->RefJntNo;
                pDestNode->mShapeObject = pSrcNode->ShapeObject;
                pDestNode->mShapeScroll = pSrcNode->ShapeScroll;
                pDestNode->mR = pSrcNode->R * mScale;
                pDestNode->mAngleAxis = pSrcNode->AngleAxis;
                pDestNode->setAngleLimitRad(pSrcNode->AngleLimit);
                pDestNode->mMass = pSrcNode->Mass;
                pDestNode->mElasticCoef = pSrcNode->ElasticCoef;
                if ((pDestNode->mAttr & 2u) != 0) {
                    pDestNode->mAngleMode = 0u;
                }
            }
        }
    }
}

cResource* uCnsTinyChain::getResource() {
    return mpResource;
}

void uCnsTinyChain::registCollider() {
    if (mGroupNum != 0) {
        u32 v0_0 = mGroupNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            cChainGroup* t0 = mppChainGroups[i0_3];
            if (!t0->mIsReady) {
                v1_0 = v0_0;
            } else {
                if ((t0->mAttr & 32u) == 0) {
                    v1_0 = v0_0;
                } else {
                    t0->updateColliderNode();
                    (sCollision::mpInstance)->mCollider.sCollision::Collider::entryNode(&t0->mColNode, t0->mColType);
                    v1_0 = mGroupNum;
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uCnsTinyChain::callBackObjectCollision(sCollision::CALLBACK_MODE Mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, uintptr Param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (Mode != sCollision::PHASE_ENUM) {
        return;
    }
    cChainGroup* group = static_cast<cChainGroup*>(pThisNode->mpUserDataPtr);
    if (HitGeomThisID < group->mNodeNum) {
        cChainNode* * t0 = group->mppChainNodes;
        cChainNode* node0 = t0[HitGeomThisID];
        node0->mHit = node0->mHit | 32u;
        f32 t1 = pContact->distance;
        f32 t2 = pContact->normal.x;
        f32 t3 = pContact->normal.y;
        f32 t4 = pContact->normal.z;
        if (node0->mShapeObject != 1) {
            if (node0->mShapeObject == 2) {
                cChainNode* node1 = t0[HitGeomThisID + 1u];
                node1->mCollAdjust.x = node1->mCollAdjust.x - (t1 * t2);
                node1->mCollAdjust.y = node1->mCollAdjust.y - (t1 * t3);
                node1->mCollAdjust.z = node1->mCollAdjust.z - (t1 * t4);
                node1->mHit = node1->mHit | 32u;
                node0->mCollAdjust.x = node0->mCollAdjust.x - (t1 * t2);
                node0->mCollAdjust.y = node0->mCollAdjust.y - (t1 * t3);
                node0->mCollAdjust.z = node0->mCollAdjust.z - (t1 * t4);
            }
        } else {
            node0->mCollAdjust.x = node0->mCollAdjust.x - (t1 * t2);
            node0->mCollAdjust.y = node0->mCollAdjust.y - (t1 * t3);
            node0->mCollAdjust.z = node0->mCollAdjust.z - (t1 * t4);
        }
    }
}

const MtDTI& uCnsTinyChain::getDTI() const {
    return uCnsTinyChain::DTI;
}

void uCnsTinyChain::setConstraintEnable(bool flg) {
    mEnable = flg;
    for (u32 t0 = 0; t0 < mGroupNum; t0++) {
        mppChainGroups[t0]->resetParam();
    }
    if (mEnable) {
        if (!mPrevEnable) {
            mPrevEnable = true;
        }
    }
    uModel* t1 = getModel();
    if (t1 != nullptr) {
        mPrevModelNullMat = t1->mWmat;
    }
}

u32 uCnsTinyChain::getDependentJointNum() {
    return mDependJointNum;
}

uModel::Joint* uCnsTinyChain::getDependentJoint(u32 idx) {
    if (mpDependJoints[idx] != 0xFF) {
        uModel* t0 = getModel();
        return &t0->mJoint[mpDependJoints[idx]];
    } else {
        return nullptr;
    }
}

uCnsGroup::cGroup* uCnsTinyChain::createGroup(u32 idx) {
    return new (16u) cChainGroup(this, idx);
}

void uCnsTinyChain::resetGroupRef() {
    mppChainGroups = reinterpret_cast<uCnsTinyChain::cChainGroup**>(mppGroups);
}

const MtDTI& uCnsTinyChain::cChainGroup::getDTI() const {
    return uCnsTinyChain::cChainGroup::DTI;
}

u32 uCnsTinyChain::cChainGroup::getDependentJointNum(u32 idx) {
    if (idx != 0) {
        return 0;
    } else {
        return mpCnsGroup->getDependentJointNum();
    }
}

void uCnsTinyChain::cChainGroup::reset() {
    mpCnsChain->reset();
}

uCnsGroup::cNode* uCnsTinyChain::cChainGroup::createNode(u32 idx) {
    return new (16u) uCnsTinyChain::cChainNode(this, idx);
}

void uCnsTinyChain::cChainGroup::resetNodeRef() {
    mppChainNodes = reinterpret_cast<cChainNode**>(mppNodes);
}

const MtDTI& uCnsTinyChain::cChainNode::getDTI() const {
    return uCnsTinyChain::cChainNode::DTI;
}

inline uCnsTinyChain::cChainNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsTinyChain::cChainNode::MyDTI uCnsTinyChain::cChainNode::DTI("uCnsTinyChain::cChainNode", &::uCnsGroup::cNode::DTI, 432ul, 0u, 0u);

inline uCnsTinyChain::cChainGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsTinyChain::cChainGroup::MyDTI uCnsTinyChain::cChainGroup::DTI("uCnsTinyChain::cChainGroup", &::uCnsGroup::cGroup::DTI, 464ul, 0u, 0u);

inline uCnsTinyChain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsTinyChain::MyDTI uCnsTinyChain::DTI("uCnsTinyChain", &::uCnsGroup::DTI, 992ul, 0u, 0u);

inline const MtSphere uCnsTinyChain::getSphere(const nChain::ColInfo& data) {
    uModel* pModel;
    f32 scale;
    if (mpModelCol != nullptr) {
        pModel = mpModelCol;
        scale = mModelColScale;
    } else {
        pModel = mpModel;
        scale = mScale;
    }
    const uModel::Joint* pRefJnt = pModel->getJointFromNo(static_cast<u8>(data.ref_joint_no));
    const MtVector3 pos = MtVector3(data.position) * scale;
    if (pRefJnt != nullptr) {
        return MtSphere(pos.transform(pRefJnt->mWmat), data.radius * scale);
    }
    return MtSphere(pos.transform(pModel->getWorldMatrix(-1)), data.radius * scale);
}

inline void uCnsTinyChain::cChainGroup::applyWorldOffset(const MtVector3& offset) {
    for (u32 i = 0; i < mNodeNum; ++i) {
        mppChainNodes[i]->applyWorldOffset(offset, offset);
    }
}

inline uCnsTinyChain::cChainGroup::cChainGroup(uCnsTinyChain* pCnsChain, u32 idx) : uCnsGroup::cGroup(pCnsChain, idx), mAttr(0u), mColAttribute(0xffffffffu), mColGroup(1u), mColType(1u), mGravity(0.0f, -980.0f, 0.0f), mDamping(0.02f), mTransForceCoef(1.0f), mSpringCoef(0.015f), mWindCoef(1.0f), mFrictionCoef(0.0f), mReflectCoef(0.1f), mLimitForce(100.0f), mpCnsChain(pCnsChain), mppChainNodes(nullptr), mOffset(MtVector4::Identity), mRootMat(MtMatrix::Identity), mLength(0.0f), mColNode(nullptr, 0xffffffffu, 0xffffffffu, nullptr), mResetColliderNode(true), mUseScale(false) {
    // unproven
}

inline void uCnsTinyChain::cChainGroup::dragCapsule(uCnsTinyChain::cChainNode& node0, uCnsTinyChain::cChainNode& node1, f32 rsq, const MtVector3& drag, const MtVector3* pContactPos) {
    f32 dA = 1.0f;
    f32 dB = 1.0f;
    if (pContactPos != nullptr) {
        dA = (*pContactPos - node0.mMat.pos()).lengthSq() - rsq;
        dB = (*pContactPos - node1.mMat.pos()).lengthSq() - rsq;
        if (dA < 0.0f) {
            dA = 0.0f;
        }
        if (dB < 0.0f) {
            dB = 0.0f;
        }
        if (dA == 0.0f && dB == 0.0f) {
            return;
        }
        if (dA > 1.0f) {
            dA = 1.0f;
        }
        if (dB > 1.0f) {
            dB = 1.0f;
        }
    }
    if (node0.getAttach() == cChainNode::ATTACH_NONE) {
        const f32 d = dB / (dA + dB);
        const MtVector3 v = drag * d;
        node0.mMat.m[3] += MtVector4(v, 0.0f);
    }
    if (node1.getAttach() == cChainNode::ATTACH_NONE) {
        const f32 d = dA / (dA + dB);
        const MtVector3 v = drag * d;
        node1.mMat.m[3] += MtVector4(v, 0.0f);
    }
}

inline void uCnsTinyChain::cChainGroup::dragSphere(uCnsTinyChain::cChainNode& node, const MtVector3& drag) {
    if (node.getAttach() == cChainNode::ATTACH_NONE) {
        node.mMat.m[3] += MtVector4(drag, 0.0f);
    }
}

inline void uCnsTinyChain::cChainGroup::dragSphereEx(uCnsTinyChain::cChainNode& node, const MtVector3& drag) {
    if (node.getAttach() == cChainNode::ATTACH_NONE) {
        solveReflect(node.mMat.pos(), node.mOld, drag);
        node.mMat.m[3] += MtVector4(drag, 0.0f);
        solveFriction(node.mMat.pos(), node.mOld, drag);
    }
}

inline void* uCnsTinyChain::cChainGroup::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsTinyChain::cChainGroup::DTI)->memAlloc(sz, align, ::uCnsTinyChain::cChainGroup::DTI.getID());
}

inline void uCnsTinyChain::cChainNode::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mMat.m[3] += MtVector4(offset, 0.0f);
    mOld += MtVector3(offset);
}

inline void uCnsTinyChain::cChainNode::setAngleLimitRad(f32 lim) {
    mAngleLimit = 6.28318548f < lim ? 6.28318548f : lim;
    mLimitD = MtMath::cosT(mAngleLimit * 0.5f);
    mLimitR = MtMath::sinT(mAngleLimit * 0.5f);
}

inline void uCnsTinyChain::cChainNode::setLen(f32 len) {
    mLen = len;
    mLimitD = MtMath::cosT(mAngleLimit * 0.5f);
    mLimitR = MtMath::sinT(mAngleLimit * 0.5f);
}

