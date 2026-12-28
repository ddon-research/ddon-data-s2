// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uCnsIK.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "rCnsIK.h"
#include "sCollision.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCnsIK::uCnsJoint::MyDTI::newInstance() const {
    return new (16u) uCnsIK::uCnsJoint;
}

void uCnsIK::uCnsJoint::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEffector", &mIsEffector, 0u, 0u);
}

MtObject* uCnsIK::JointInfo::MyDTI::newInstance() const {
    return new (16u) JointInfo;
}

uCnsIK::JointInfo::~JointInfo() {
}

void uCnsIK::JointInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mJntNo", reinterpret_cast<MT_MFUNC>(&::uCnsIK::JointInfo::getJntNo), reinterpret_cast<MT_MFUNC>(&::uCnsIK::JointInfo::setJntNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRotMin", &mRotMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotMax", &mRotMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReverse", &mReverse, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScaleOffset", &mScaleOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLen", &mLen, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCnsJoint", static_cast<MtObject*>(&mCnsJoint), 2u, 0u);
    if (mpJoint == nullptr) {
        return;
    }
    s << MtProperty(static_cast<MtObject*>(this), "mpJoint", reinterpret_cast<MtObject* *>(&mpJoint), 18u, 0u);
}

static auto ddon_emit_0x01b67170 __attribute__((used)) = &uCnsIK::JointInfo::getJntNo;

void uCnsIK::JointInfo::setJntNoForProperty(s32 JntNo) {
    setJntNo(JntNo);
}

MtUI* uCnsIK::JointInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

bool uCnsIK::JointInfo::setJntNo(s32 JntNo) {
    if (JntNo < 0) {
        JntNo = -1;
    }
    mJntNo = JntNo;
    uModel* pModel = mpCnsIK->getModel();
    if (pModel != nullptr) {
        if (mIdx == 0) {
            mpCnsIK->setConstraint(pModel, JntNo);
        } else {
            mCnsJoint.setConstraint(pModel, JntNo);
        }
    }
    mpCnsIK->updateJointNum();
    return true;
}

MtObject* uCnsIK::MyDTI::newInstance() const {
    return new (16u) uCnsIK;
}

void uCnsIK::usage() {
}

uCnsIK::uCnsIK() : mCollisionParam(0x7fffffffu, 0x3fffffffu, nullptr, 0, 10, nullptr, true, 1, 0, true) {
    mStatus = 0;
    mpCnsIKRes = nullptr;
    mJointNum = 3;
    mEffNo = 2;
    for (s32 i = 0; i < 4; i++) {
        mJointInfo[i].mIdx = i;
        mJointInfo[i].mpCnsIK = this;
        mJointInfo[i].mCnsJoint.mpCnsIK = this;
    }
    mJointInfo[0].setJntNo(1);
    mJointInfo[1].setJntNo(2);
    mJointInfo[2].setJntNo(3);
    mDirProp = 4;
    mUpProp = 2;
    mFitDir = 1;
    mFitUp = 2;
    mEffectorLimitEnable = false;
    mEffPitchMin = -45.0f;
    mEffPitchMax = 45.0f;
    mEffRotMin = -90.0f;
    mEffRotMax = 90.0f;
    mEffDistMin = 20.0f;
    mEffDistMax = 100.0f;
    mLimitCoordProp = 0;
    mLimitCoordOffset = MtVector3::Zero;
    mJointLimitEnable = false;
    mEffLimitModeProp = LIMIT_MODE_LAST_POSE;
    mJointLimitModeProp = LIMIT_MODE_CLOSER_ANGLE;
    mEffectorBehaviorProp = EFFECTOR_BEHAVIOR_CHILD;
    mLastVBase = MtVector3::Zero;
    mCollisionEnable = false;
    mGroundLevel = -100000000.0f;
    mGroundNormal = MtVector3::AxisY;
    mGroundDistance = 200.0f;
    mFindIntersectionResult = 0;
    mHeelOffset = 10.0f;
    mHeelHeight = 10.0f;
    mFit = true;
    mGroundDistAdapt = false;
    mCheckGroundLengthUpper = 100.0f;
    mCheckGroundLengthLower = 50.0f;
    mCollisionModeProp = 0;
    mCollisionParam = sCollision::Param::Default;
    mEffectorPosEnable = false;
    mEffectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    mEffectorRotEnable = false;
    mEffectorTargetModelEnable = false;
    mpEffectorTargetModel = nullptr;
    mEffectorTargetJointNo = 0;
    mUpVectorPosEnable = false;
    mUpVectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    mUpVectorTargetModelEnable = false;
    mpUpVectorTargetModel = nullptr;
    mUpVectorTargetJointNo = 0;
    mMotionFitDist = 100.0f;
    mMotionFitDisable = false;
    mEffRelWeightNear = 0.5f;
    mEffRelWeightFar = 0.5f;
    mEffRelWeightNearDist = 0.0f;
    mEffRelWeightFarDist = 200.0f;
    mEffectorControl = 0;
    mOffsetMat = MtMatrix::Identity;
    mTransScale = MtVector3::One;
    mCenterPosOffset = MtVector3::Zero;
    mCenterRefJntNo = -1;
    mUseScale = true;
    mLastGroundHeight = 0.0f;
    mLastGroundHit = false;
}

uCnsIK::~uCnsIK() {
    if (mpCnsIKRes != nullptr) {
        mpCnsIKRes->release();
        mpCnsIKRes = nullptr;
    }
}

MT_CTSTR uCnsIK::getName() {
    if (mpCnsIKRes != nullptr) {
        return &mpCnsIKRes->mPath[0];
    } else {
        return this->cUnit::getName();
    }
}

void uCnsIK::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Dir", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 484))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Up", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 488))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseScale", &mUseScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNum", &mJointNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffNo", &mEffNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mJointInfo", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getJointInfo), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setJointInfo), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsIK::getJointInfoNum), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setJointInfoNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "IK Status", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getStatus), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectorControl", &mEffectorControl, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffsetMat", &mOffsetMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterRefJntNo", &mCenterRefJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCenterPosOffset", &mCenterPosOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTransScale", &mTransScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Manipulate EffectorPos", &mEffectorPosEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Manipulate Up Vector", &mUpVectorPosEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffectorPos", &mEffectorPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpVectorPos", &mUpVectorPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Manipulate EffectorRot", &mEffectorRotEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_MATRIX, "mEffectorRot", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getEffectorMat), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setEffectorRot), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectorTargetModelEnable", &mEffectorTargetModelEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpVectorTargetModelEnable", &mUpVectorTargetModelEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpEffectorTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getEffectorTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setEffectorTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpUpVectorTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getUpVectorTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setUpVectorTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEffectorTargetJointNo", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getEffectorTargetJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setEffectorTargetJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mUpVectorTargetJointNo", reinterpret_cast<MT_MFUNC>(&::uCnsIK::getUpVectorTargetJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsIK::setUpVectorTargetJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectorLimitEnable", &mEffectorLimitEnable, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointLimitEnable", &mJointLimitEnable, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffPitchMin", &mEffPitchMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffPitchMax", &mEffPitchMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffRotMin", &mEffRotMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffRotMax", &mEffRotMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffDistMin", &mEffDistMin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffDistMax", &mEffDistMax, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Effector Limit Mode", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3296))), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Joint Limit Mode", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3300))), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Limit Coordinate", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3312))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Limit Coordinate Offset", &mLimitCoordOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Effector Behavior", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3308))), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCollisionEnable", &mCollisionEnable, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Collision Mode", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 3304))), 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeelOffset", &mHeelOffset, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeelHeight", &mHeelHeight, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Fit Heel", &mFit, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ground Distance Adapt", &mGroundDistAdapt, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitDir", &mFitDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFitUp", &mFitUp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Check Upper", &mCheckGroundLengthUpper, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Check Lower", &mCheckGroundLengthLower, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ground Level", &mGroundLevel, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Ground Normal", &mGroundNormal, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroundDistance", &mGroundDistance, 3u, 0u);
    createSCollisionParam(s);
}

static auto ddon_emit_0x01b67230 __attribute__((used)) = &uCnsIK::getJointInfo;

void uCnsIK::setJointInfo(uCnsIK::JointInfo* pJointInfo, s32 Idx) {
    mJointInfo[Idx].setJntNo(pJointInfo->getJntNo());
}

static auto ddon_emit_0x01b67300 __attribute__((used)) = &uCnsIK::getJointInfoNum;

void uCnsIK::setJointInfoNum(s32 Num) {
}

static auto ddon_emit_0x01b67320 __attribute__((used)) = &uCnsIK::getStatus;

MtMatrix uCnsIK::getEffectorMat() {
    MtMatrix mat = mEffectorMat;
    mat.m[3] = MtVector4(mEffectorPos, 1.0f);
    return mat;
}

void uCnsIK::setEffectorRot(const MtMatrix& mat) {
    mEffectorMat.m[0].x = mat.m[0].x;
    mEffectorMat.m[0].y = mat.m[0].y;
    mEffectorMat.m[0].z = mat.m[0].z;
    mEffectorMat.m[0].w = mat.m[0].w;
    mEffectorMat.m[1] = mat.m[1];
    mEffectorMat.m[2] = mat.m[2];
    mEffectorMat.m[3] = mat.m[3];
}

static auto ddon_emit_0x01b67330 __attribute__((used)) = &uCnsIK::getEffectorTargetModel;

void uCnsIK::setEffectorTargetModel(uModel* pModel) {
    mpEffectorTargetModel = pModel;
    mEffectorPosEnable = false;
}

static auto ddon_emit_0x01b67340 __attribute__((used)) = &uCnsIK::getUpVectorTargetModel;

void uCnsIK::setUpVectorTargetModel(uModel* pModel) {
    mpUpVectorTargetModel = pModel;
    mUpVectorPosEnable = false;
}

static auto ddon_emit_0x01b67350 __attribute__((used)) = &uCnsIK::getEffectorTargetJointNo;

void uCnsIK::setEffectorTargetJointNo(u32 JntNo) {
    mEffectorTargetJointNo = JntNo;
}

static auto ddon_emit_0x01b67360 __attribute__((used)) = &uCnsIK::getUpVectorTargetJointNo;

void uCnsIK::setUpVectorTargetJointNo(u32 JntNo) {
    mUpVectorTargetJointNo = JntNo;
}

void uCnsIK::createSCollisionParam(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "CollisionType", &mCollisionParam.type, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CollisionFilter", &mCollisionParam.filter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CollisionCheckGroupBit", &mCollisionParam.checkGroupBit, 0u, 0u);
}

MtUI* uCnsIK::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

MtUI* uCnsIK::createSCollisionUI(MtProperty& prop) {
    return nullptr;
}

void uCnsIK::draw(cDraw* pDraw) {
}

void uCnsIK::setResource(cResource* pRes) {
    if (pRes != nullptr && !pRes->isKindOf(rCnsIK::DTI)) {
        return;
    }
    rCnsIK* pCnsIKRes = static_cast<rCnsIK*>(pRes);
    s32 i = 0;
    if (mpCnsIKRes != nullptr) {
        mpCnsIKRes->release();
        mpCnsIKRes = nullptr;
    }
    if (pCnsIKRes == nullptr) {
        return;
    }
    pCnsIKRes->addRef();
    mpCnsIKRes = pCnsIKRes;
    uConstraint::setResource(pRes);
    for (i = 0; i < 4; i++) {
        mJointInfo[i].setJntNo(-1);
    }
    for (i = 0; i < pCnsIKRes->mJointNum; i++) {
        mJointInfo[i].setJntNo(mpCnsIKRes->mJoint[i].mJntNo);
        mJointInfo[i].mRotMin = mpCnsIKRes->mJoint[i].mRotMin;
        mJointInfo[i].mRotMax = mpCnsIKRes->mJoint[i].mRotMax;
        mJointInfo[i].mReverse = mpCnsIKRes->mJoint[i].mReverse;
        mJointInfo[i].mOffset = mpCnsIKRes->mJoint[i].mOffset;
        mJointInfo[i].mScaleOffset = mpCnsIKRes->mJoint[i].mScaleOffset;
    }
    mUseScale = mpCnsIKRes->mUseScale;
    mDirProp = mpCnsIKRes->mDir;
    mUpProp = mpCnsIKRes->mUp;
    mFitDir = mpCnsIKRes->mFitDir;
    mFitUp = mpCnsIKRes->mFitUp;
    mEffectorLimitEnable = mpCnsIKRes->mEffectorLimitEnable;
    mEffPitchMin = mpCnsIKRes->mEffPitchMin;
    mEffPitchMax = mpCnsIKRes->mEffPitchMax;
    mEffRotMin = mpCnsIKRes->mEffRotMin;
    mEffRotMax = mpCnsIKRes->mEffRotMax;
    mEffDistMin = mpCnsIKRes->mEffDistMin;
    mEffDistMax = mpCnsIKRes->mEffDistMax;
    mJointLimitEnable = mpCnsIKRes->mJointLimitEnable;
    mEffectorTargetModelEnable = mpCnsIKRes->mEffectorTargetModelEnable;
    mEffectorTargetJointNo = mpCnsIKRes->mEffectorTargetJointNo;
    if (mpCnsIKRes->mEffectorTargetModel) {
        mpEffectorTargetModel = nullptr;
        mEffectorPosEnable = false;
    }
    mUpVectorTargetModelEnable = mpCnsIKRes->mUpVectorTargetModelEnable;
    mUpVectorTargetJointNo = mpCnsIKRes->mUpVectorTargetJointNo;
    if (mpCnsIKRes->mUpVectorTargetModel) {
        mpUpVectorTargetModel = nullptr;
        mUpVectorPosEnable = false;
    }
    mCollisionEnable = mpCnsIKRes->mCollisionEnable;
    mHeelOffset = mpCnsIKRes->mHeelOffset;
    mHeelHeight = 0.0f < mpCnsIKRes->mHeelHeight ? mpCnsIKRes->mHeelHeight : 0.0f;
    mFit = mpCnsIKRes->mFit;
    mCheckGroundLengthUpper = mpCnsIKRes->mCheckGroundLengthUpper;
    mCheckGroundLengthLower = mpCnsIKRes->mCheckGroundLengthLower;
    mGroundLevel = mpCnsIKRes->mGroundLevel;
    mGroundDistAdapt = mpCnsIKRes->mGroundDistAdapt;
    mLastGroundHit = false;
    mEffLimitModeProp = mpCnsIKRes->mEffLimitMode;
    mJointLimitModeProp = mpCnsIKRes->mJointLimitMode;
    mCollisionModeProp = mpCnsIKRes->mCollisionMode;
    mEffectorBehaviorProp = mpCnsIKRes->mEffectorBehavior;
    mMotionFitDist = mpCnsIKRes->mMotionFitDist;
    mMotionFitDisable = mpCnsIKRes->mMotionFitDisable;
    mLimitCoordProp = mpCnsIKRes->mLimitCoord;
    mLimitCoordOffset = mpCnsIKRes->mLimitCoordOffset;
    mEffectorControl = mpCnsIKRes->mEffectorControl;
    mOffsetMat = mpCnsIKRes->mOffsetMat;
    mCenterRefJntNo = mpCnsIKRes->mCenterRefJntNo;
    mCenterPosOffset = mpCnsIKRes->mCenterPosOffset;
    mTransScale = mpCnsIKRes->mTransScale;
}

cResource* uCnsIK::getResource() {
    return mpCnsIKRes;
}

void uCnsIK::setPri(u32 Pri) {
    this->uConstraint::setPri(Pri);
    for (s32 i = 0; i <= 3; i += 1) {
        if (mJointInfo[i].mJntNo == -1) {
            break;
        } else {
            if (i > 0) {
                (&mJointInfo[i].mCnsJoint)->setPri(mPri);
            }
        }
    }
}

void uCnsIK::set(uModel* pModel, rCnsIK* pCnsIKRes) {
    setModel(pModel);
    setResource(static_cast<cResource*>(pCnsIKRes));
    mGroundLevel = -100000000.0f;
}

void uCnsIK::setModel(uModel* pModel) {
    this->uConstraint::setModel(pModel);
    mpEffectorTargetModel = pModel;
    mpUpVectorTargetModel = pModel;
}

void uCnsIK::remove() {
    removeConstraint();
    mJointInfo[1].mCnsJoint.removeConstraint();
    mJointInfo[2].mCnsJoint.removeConstraint();
    mJointInfo[3].mCnsJoint.removeConstraint();
    mEffectorPosEnable = false;
}

void uCnsIK::update() {
    s32 i;
    remove();
    updateJointNum();
    for (i = 0; i < mJointNum; i++) {
        mJointInfo[i].setJntNo(mJointInfo[i].getJntNo());
    }
    for (i = mJointNum; i < JOINT_MAX; i++) {
        mJointInfo[i].setJntNo(JOINT_NONE);
    }
}

void uCnsIK::setEffectorPos(const MtVector3& Pos) {
    mEffectorPos.x = Pos.x;
    mEffectorPos.y = Pos.y;
    mEffectorPos.z = Pos.z;
    mEffectorPos.pad_ = 0.0f;
    mEffectorPosEnable = true;
}

void uCnsIK::setUpVectorPos(const MtVector3& Pos) {
    mUpVectorPos.x = Pos.x;
    mUpVectorPos.y = Pos.y;
    mUpVectorPos.z = Pos.z;
    mUpVectorPos.pad_ = 0.0f;
    mUpVectorPosEnable = true;
}

void uCnsIK::adjust(uModel::Joint* pJoint, uModel* pModel) {
    if (!mEnable) {
        return;
    }
    if (mBlendWeight <= 1.1920929e-07f) {
        return;
    }
    if (mJointNum != 3 && mJointNum != 4) {
        return;
    }
    if (mJointNum == 3) {
        if (mJointInfo[0].getJntNo() == mJointInfo[1].getJntNo() ||
            mJointInfo[0].getJntNo() == mJointInfo[2].getJntNo() || mJointInfo[1].getJntNo() == mJointInfo[2].getJntNo()) {
            return;
        }
    }
    if (mJointNum == 4) {
        if (mJointInfo[0].getJntNo() == mJointInfo[1].getJntNo() ||
            mJointInfo[0].getJntNo() == mJointInfo[2].getJntNo() ||
            mJointInfo[0].getJntNo() == mJointInfo[3].getJntNo() || mJointInfo[1].getJntNo() == mJointInfo[2].getJntNo() ||
            mJointInfo[1].getJntNo() == mJointInfo[3].getJntNo() || mJointInfo[2].getJntNo() == mJointInfo[3].getJntNo()) {
            return;
        }
    }
    mStatus = 0;
    
    MtMatrix BaseWMat, BaseIKMat, LimitBaseMat;
    
    if (!setupJointInfo(pModel, mJointInfo, mJointNum, mDir, mUp)) {
        return;
    }
    {
        const MtVector3 Dir = MtVector3(mJointInfo[mEffNo].mWMat.m[3]) - MtVector3(mJointInfo[0].mWMat.m[3]);
        const MtVector3 Up = MtVector3(mJointInfo[0].mWMat.m[2]);
        setRotateVectorXZ(BaseWMat, Dir, Up, mJointInfo[0].mWMat.m[3]);
    }
    
    bool EffectorTargetModelValid = true, UpVectorTargetModelValid = true;
    if (mEffectorTargetModelEnable && mUpVectorTargetModelEnable &&
        mEffectorTargetJointNo == mUpVectorTargetJointNo) {
        EffectorTargetModelValid = false;
        UpVectorTargetModelValid = false;
    }
    
    MtVector3 TmpEffectorPos = mEffectorPos;
    if (!mEffectorPosEnable && !mEffectorTargetModelEnable) {
        mEffectorPos = MtVector3(mJointInfo[mEffNo].mWMat.m[3]);
    }
    if (mEffectorControl != 0) {
        MtMatrix mat;
        if (mEffectorControl & EC_ORIGIN_MOT) {
            uModel::Joint* pJnt = mJointInfo[mEffNo].mpJoint;
            mat = pJnt->getLocalMat();
            while (pJnt->getParentIndex() != 255) {
                pJnt = mpModel->getJointFromIndex(pJnt->getParentIndex());
                mat *= pJnt->getLocalMat();
            }
            mat *= mpModel->getWorldMatrix(-1);
        } else {
            mat = mJointInfo[mEffNo].mWMat;
        }
        mEffectorPos = MtVector3(mat.m[3]);
    
        if (mEffectorControl & EC_TRANS_SCALE) {
            MtVector3 center;
            if (mCenterRefJntNo == -1 || mpModel->getJointIndexFromNo(static_cast<u8>(mCenterRefJntNo)) == 255) {
                center = mpModel->getPos() + mCenterPosOffset.transformNormal(mpModel->getWorldMatrix(-1));
            } else {
                center = mpModel->getJointFromNo(static_cast<u8>(mCenterRefJntNo))->mTrans + mCenterPosOffset.transformNormal(mpModel->getWorldMatrix(-1));
            }
            MtVector3 vec = mEffectorPos - center;
            vec = vec.transformNormal(mpModel->getWorldMatrix(-1).transpose());
            vec.x *= mTransScale.x;
            vec.y *= mTransScale.y;
            vec.z *= mTransScale.z;
            vec = vec.transformNormal(mpModel->getWorldMatrix(-1));
            mEffectorPos = center + vec;
        }
    
        if (mEffectorControl & EC_TRANS_OFFSET) {
            MtVector3 vec = mEffectorPos - mpModel->getPos();
            vec.y = 0.0f;
            MtVector3 vec2 = vec.transformNormal(mOffsetMat);
    
            f32 len = vec2.lengthSq();
            bool up = true;
            if (vec2.y < 0.0f) {
                up = false;
            }
            vec2.y = 0.0f;
            f32 dist = vec2.lengthSq();
            f32 height = sqrtf(len - dist);
            if (up) {
                mEffectorPos.y += height;
            } else {
                mEffectorPos.y -= height;
            }
            mEffectorPos += MtVector3(mOffsetMat.m[3]);
        }
    
        if (mEffectorControl & EC_ROT_OFFSET) {
            mJointInfo[mEffNo].mpJoint->mWmat = mat * mOffsetMat;
        } else {
            mEffectorMat = mat;
        }
    }
    
    if (mEffectorTargetModelEnable && EffectorTargetModelValid) {
        if (mpEffectorTargetModel != nullptr) {
            uModel::Joint* pJnt = mpEffectorTargetModel->getJointFromNo(static_cast<u8>(mEffectorTargetJointNo));
            if (pJnt != nullptr) {
                mEffectorPos = pJnt->getWorldPos();
            }
        }
    }
    if (mEffectorPosEnable) {
        mEffectorPos = TmpEffectorPos;
    }
    
    MtVector3 TmpUpVectorPos = mUpVectorPos;
    if (!mUpVectorPosEnable && !mUpVectorTargetModelEnable) {
        const MtVector3 Dir = MtVector3(mJointInfo[mEffNo].mWMat.m[3]) - MtVector3(mJointInfo[0].mWMat.m[3]);
        const MtVector3 Up = MtVector3(mJointInfo[0].mWMat.m[2]);
        setRotateVectorXZ(BaseWMat, Dir, Up, mJointInfo[0].mWMat.m[3]);
    
        MtVector3 TmpDir = mEffectorPos - MtVector3(mJointInfo[0].mWMat.m[3]);
        MtVector3 TmpUp = Up.outerProduct(TmpDir);
        TmpUp.setLength(100.0f);
        mUpVectorPos = (MtVector3(mJointInfo[0].mWMat.m[3]) + mEffectorPos) * 0.5f + TmpUp;
    } else if (mUpVectorTargetModelEnable && UpVectorTargetModelValid) {
        uModel::Joint* pJnt = mpUpVectorTargetModel->getJointFromNo(static_cast<u8>(mUpVectorTargetJointNo));
        if (pJnt != nullptr) {
            mUpVectorPos = pJnt->getWorldPos();
        }
        const MtVector3 Up = mUpVectorPos - MtVector3(mJointInfo[0].mWMat.m[3]);
        const MtVector3 Dir = mEffectorPos - MtVector3(mJointInfo[0].mWMat.m[3]);
        setRotateVectorXY(BaseWMat, Dir, Up, mJointInfo[0].mWMat.m[3]);
    } else if (mUpVectorPosEnable) {
        mUpVectorPos = TmpUpVectorPos;
        const MtVector3 Up = mUpVectorPos - MtVector3(mJointInfo[0].mWMat.m[3]);
        const MtVector3 Dir = mEffectorPos - MtVector3(mJointInfo[0].mWMat.m[3]);
        setRotateVectorXY(BaseWMat, Dir, Up, mJointInfo[0].mWMat.m[3]);
    }
    
    if (mLimitCoord == LIMIT_COORDINATE_BASE_POSE) {
        MtMatrix EffLimitOffset;
        EffLimitOffset.setRotateXYZ(mLimitCoordOffset);
        MtMatrix OrgMat = EffLimitOffset * getBaseWorldMatrix(pModel, mJointInfo[0].getJntNo());
        MtVector3 Up, Dir;
    
        switch (mDir) {
        case X:
            Dir = MtVector3(OrgMat.m[0]);
            break;
        case Y:
            Dir = MtVector3(OrgMat.m[1]);
            break;
        case Z:
            Dir = MtVector3(OrgMat.m[2]);
            break;
        case NX:
            Dir = -MtVector3(OrgMat.m[0]);
            break;
        case NY:
            Dir = -MtVector3(OrgMat.m[1]);
            break;
        case NZ:
            Dir = -MtVector3(OrgMat.m[2]);
            break;
        }
    
        switch (mUp) {
        case X:
            Up = MtVector3(OrgMat.m[0]);
            break;
        case Y:
            Up = MtVector3(OrgMat.m[1]);
            break;
        case Z:
            Up = MtVector3(OrgMat.m[2]);
            break;
        case NX:
            Up = -MtVector3(OrgMat.m[0]);
            break;
        case NY:
            Up = -MtVector3(OrgMat.m[1]);
            break;
        case NZ:
            Up = -MtVector3(OrgMat.m[2]);
            break;
        }
    
        setRotateVectorXY(OrgMat, Dir, Up, OrgMat.m[3]);
        LimitBaseMat = OrgMat;
    } else {
        LimitBaseMat = BaseWMat;
    }
    
    if (!mEffectorRotEnable) {
        mEffectorMat = mJointInfo[mEffNo].mpJoint->mWmat;
    }
    mJointInfo[mEffNo].mIKWMat = mJointInfo[mEffNo].mWMat;
    
    if (mCollisionEnable) {
        if (mCollisionMode == COLLISION_MODE_FOOT) {
            s32 res = checkGround(mEffectorPos, &mTriInfo);
            if (res == 1) {
                mStatus |= IK_STATUS_EFF_TOUCH_GROUND | IK_STATUS_EFF_CLOSE_GROUND;
            } else if (res == 2) {
                mStatus |= IK_STATUS_EFF_CLOSE_GROUND;
            }
        }
    }
    
    MtVector3 EffPos = mEffectorPos;
    MtVector3 EffDir = EffPos - MtVector3(BaseWMat.m[3]);
    MtVector3 EffUp = MtVector3(BaseWMat.m[2]);
    
    mIsLimitBase = false;
    if (mEffectorLimitEnable) {
        BaseIKMat.identity();
        mIsLimitBase = limitEffector(BaseIKMat, EffDir, EffPos, EffUp, mEffLimitMode == LIMIT_MODE_LAST_POSE ? &mLastVBase : nullptr, LimitBaseMat,
                                     mEffPitchMin, mEffPitchMax, mEffRotMin, mEffRotMax, mEffDistMin * mJointInfo[0].mSclDir, mEffDistMax * mJointInfo[0].mSclDir);
    } else {
        BaseIKMat.identity();
        setRotateVectorXZ(BaseIKMat, EffDir, EffUp, BaseWMat.m[3]);
    }
    if (!mEffectorPosEnable) {
        mEffectorPos = EffPos;
    }
    
    if (mJointNum == 3) {
        calc2BoneIK(mJointInfo[0], mJointInfo[1], mJointInfo[2], EffDir, BaseIKMat, LimitBaseMat);
    } else if (mJointNum == 4) {
        calc3BoneIK(mJointInfo[0], mJointInfo[1], mJointInfo[2], mJointInfo[3], EffDir, BaseIKMat, LimitBaseMat);
    } else {
        for (s32 i = 0; i < mJointNum; i++) {
            mJointInfo[i].mIKWMat = mJointInfo[i].mWMat;
        }
    }
    calcLocalMatrix(pModel, mJointInfo, mJointNum);
    
    mJointInfo[0].mCnsJoint.adjust(pJoint, pModel);
}

__attribute__((weak)) bool uCnsIK::setupJointInfo(uModel* pModel, uCnsIK::JointInfo* JointInfoTbl, s32 Num, uConstraint::DIRECTION DirVector, uConstraint::DIRECTION UpVector) {
    DDON_STUB("uCnsIK::setupJointInfo")
    return {};
}

void uCnsIK::calc2BoneIK(uCnsIK::JointInfo& JointInfo0, uCnsIK::JointInfo& JointInfo1, uCnsIK::JointInfo& JointInfo2, MtVector3& EffDir, MtMatrix& BaseIKMat, MtMatrix& LimitBaseMat) {
    f32 LenA, LenB, LenC, LenEff;
    f32 CosA;
    f32 SinA;
    f32 CosB;
    f32 SinB;
    
    LenEff = EffDir.length();
    if (LenEff >= JointInfo0.mLen + JointInfo1.mLen) {
        mStatus |= IK_STATUS_EFF_OVERSTRETCH;
    }
    LenA = LenEff;
    LenC = JointInfo1.mLen;
    LenB = JointInfo0.mLen;
    
    CosA = solve2BoneIK(LenA, LenB, LenC);
    SinA = sqrtf(1.0f - CosA * CosA);
    CosB = solve2BoneIK(LenC, LenB, LenA);
    SinB = sqrtf(1.0f - CosB * CosB);
    
    if (!JointInfo1.mReverse) {
        JointInfo0.mRotMat.setRotateZSinCos(SinA, CosA);
        JointInfo1.mRotMat.setRotateZSinCos(-SinB, -CosB);
    } else {
        JointInfo0.mRotMat.setRotateZSinCos(-SinA, CosA);
        JointInfo1.mRotMat.setRotateZSinCos(SinB, -CosB);
    }
    JointInfo1.mRotMat.m[3] = MtVector4(JointInfo0.mLen, 0.0f, 0.0f, 1.0f);
    
    JointInfo0.mIKWMat = JointInfo0.mRotMat * BaseIKMat;
    if (mJointLimitEnable) {
        if (mLimitCoord == LIMIT_COORDINATE_BASE_POSE) {
            JointInfo0.mIsLimit = limit(JointInfo0.mIKWMat, LimitBaseMat, JointInfo0.mRotMin, JointInfo0.mRotMax, mJointLimitMode == LIMIT_MODE_LAST_POSE ? &JointInfo0.mLastV : nullptr);
        } else {
            JointInfo0.mIsLimit = limit(JointInfo0.mIKWMat, JointInfo0.mWMat, JointInfo0.mRotMin, JointInfo0.mRotMax, mJointLimitMode == LIMIT_MODE_LAST_POSE ? &JointInfo0.mLastV : nullptr);
        }
    
        JointInfo1.mIKWMat = JointInfo1.mRotMat * JointInfo0.mIKWMat;
        f32 mx, mn;
        mx = JointInfo1.mRotMax;
        mn = JointInfo1.mRotMin;
        if (!JointInfo1.mReverse) {
            if (mx >= 0.0f) {
                mx = 0.0f;
            }
        } else {
            if (mn <= 0.0f) {
                mn = 0.0f;
            }
        }
        if (JointInfo0.mIsLimit || mIsLimitBase) {
            const MtVector4& p = JointInfo1.mIKWMat.m[3];
            MtVector3 Dir = MtVector3(JointInfo0.mIKWMat.m[3]) + EffDir - p;
            Dir = Dir.normalizeFast();
            const MtVector3& Up = JointInfo0.mIKWMat.m[2];
            if (1.0f - fabsf(Dir.innerProduct(Up)) <= 1.1920929e-07f) {
                return;
            }
            uConstraint::setRotateVectorZX(JointInfo1.mIKWMat, Up, Dir, p);
        }
        JointInfo1.mIsLimit = limit(JointInfo1.mIKWMat, JointInfo0.mIKWMat, mn, mx, mJointLimitMode == LIMIT_MODE_LAST_POSE ? &JointInfo1.mLastV : nullptr);
    } else {
        JointInfo1.mIKWMat = JointInfo1.mRotMat * JointInfo0.mIKWMat;
    }
}

void uCnsIK::calc3BoneIK(uCnsIK::JointInfo& JointInfo0, uCnsIK::JointInfo& JointInfo1, uCnsIK::JointInfo& JointInfo2, uCnsIK::JointInfo& JointInfo3, MtVector3& EffDir, MtMatrix& BaseIKMat, MtMatrix& LimitBaseMat) {
    f32 LenA, LenB, LenC, LenEff, LenEff2;
    f32 Cos1, Cos2, Sin1, Sin2;
    f32 cs0, sn0, cs1, sn1;
    f32 r0, r1, r, rm;
    f32 w_mot = 1.0f, w_eff_dist, w_mot_dist, w;
    f32 EffDist;
    
    LenEff = EffDir.length();
    if (LenEff >= JointInfo0.mLen + JointInfo1.mLen + JointInfo2.mLen) {
        mStatus |= IK_STATUS_EFF_OVERSTRETCH;
    }
        EffDist = (MtVector3(JointInfo3.mWMat.m[3]) - (EffDir + BaseIKMat.m[3])).length();
    
    LenA = LenEff;
    LenB = JointInfo0.mLen;
    LenC = JointInfo1.mLen + JointInfo2.mLen;
    cs0 = solve2BoneIK(LenA, LenB, LenC);
    sn0 = sqrtf(1.0f - cs0 * cs0);
    
    LenA = LenEff;
    LenB = JointInfo0.mLen + JointInfo1.mLen;
    LenC = JointInfo2.mLen;
    cs1 = solve2BoneIK(LenA, LenB, LenC);
    sn1 = sqrtf(1.0f - cs1 * cs1);
    
        r0 = atan2(sn0, cs0);
    r1 = atan2(sn1, cs1);
    if (JointInfo1.mReverse && JointInfo2.mReverse) {
        r0 = -r0;
        r1 = -r1;
    } else if (JointInfo1.mReverse) {
        r0 = -r0;
    } else if (JointInfo2.mReverse) {
        r1 = -r1;
    }
    
    f32 Len = LenEff;
    if (Len >= mEffRelWeightFarDist) {
        Len = mEffRelWeightFarDist;
    }
    if (Len <= mEffRelWeightNearDist) {
        Len = mEffRelWeightNearDist;
    }
    Len = (Len - mEffRelWeightNearDist) / (mEffRelWeightFarDist - mEffRelWeightNearDist);
    w_eff_dist = mEffRelWeightNear * (1.0f - Len) + mEffRelWeightFar * Len;
    
    MtMatrix BaseMotMat;
    MtVector3 LDir;
    {
        const MtVector3 Dir = JointInfo3.mWMat.m[3] - JointInfo0.mWMat.m[3];
        uConstraint::setRotateVectorZX(BaseMotMat, BaseIKMat.m[2], Dir, MtVector4::Identity);
    }
    LDir = MtVector3(JointInfo0.mWMat.m[0]).transformNormal(BaseMotMat.transpose());
    if (fabsf(r1 - r0) > 0.0f) {
        rm = atan2(LDir.y, LDir.x);
        w_mot = (rm - r0) / (r1 - r0);
        if (w_mot < 0.0f) {
            w_mot = 0.0f;
        } else if (w_mot > 1.0f) {
            w_mot = 1.0f;
        }
    }
    
    mMotionFitDist = (JointInfo0.mLen + JointInfo1.mLen + JointInfo2.mLen + JointInfo3.mLen) * 0.5f;
    w_mot_dist = EffDist / mMotionFitDist;
    if (w_mot_dist < 0.0f) {
        w_mot_dist = 0.0f;
    }
    if (w_mot_dist > 1.0f) {
        w_mot_dist = 1.0f;
    }
    if (!mMotionFitDisable) {
        w = w_mot * (1.0f - w_mot_dist) + w_eff_dist * w_mot_dist;
    } else {
        w = w_eff_dist;
    }
    
    r = r0 * (1.0f - w) + r1 * w;
    JointInfo0.mRotMat.setRotateZ(r);
    JointInfo0.mIKWMat = JointInfo0.mRotMat * BaseIKMat;
    if (mJointLimitEnable) {
        if (mLimitCoord == LIMIT_COORDINATE_BASE_POSE) {
            JointInfo0.mIsLimit = limit(JointInfo0.mIKWMat, LimitBaseMat, JointInfo0.mRotMin, JointInfo0.mRotMax, mJointLimitMode == LIMIT_MODE_LAST_POSE ? &JointInfo0.mLastV : nullptr);
        } else {
            JointInfo0.mIsLimit = limit(JointInfo0.mIKWMat, JointInfo0.mWMat, JointInfo0.mRotMin, JointInfo0.mRotMax, mJointLimitMode == LIMIT_MODE_LAST_POSE ? &JointInfo0.mLastV : nullptr);
        }
    }
    
    MtMatrix BaseIKMat2;
    MtVector3 EffDir2;
    {
        const MtVector3 p = JointInfo0.mIKWMat.m[0] * JointInfo0.mLen + JointInfo0.mIKWMat.m[3];
        EffDir2 = MtVector3(BaseIKMat.m[3]) + EffDir - p;
        uConstraint::setRotateVectorZX(BaseIKMat2, BaseIKMat.m[2], EffDir2, MtVector4(p, 1.0f));
    }
    LenEff2 = EffDir2.length();
    
    LenA = LenEff2;
    LenC = JointInfo2.mLen;
    LenB = JointInfo1.mLen;
    Cos1 = solve2BoneIK(LenA, LenB, LenC);
    Cos2 = solve2BoneIK(LenC, LenB, LenA);
    Sin1 = sqrtf(1.0f - Cos1 * Cos1);
    Sin2 = sqrtf(1.0f - Cos2 * Cos2);
    
    if (!JointInfo2.mReverse) {
        JointInfo1.mRotMat.setRotateZSinCos(Sin1, Cos1);
        JointInfo2.mRotMat.setRotateZSinCos(-Sin2, -Cos2);
    } else {
        JointInfo1.mRotMat.setRotateZSinCos(-Sin1, Cos1);
        JointInfo2.mRotMat.setRotateZSinCos(Sin2, -Cos2);
    }
    JointInfo2.mRotMat.m[3] = MtVector4(JointInfo1.mLen, 0.0f, 0.0f, 1.0f);
    
    JointInfo1.mIKWMat = JointInfo1.mRotMat * BaseIKMat2;
    JointInfo2.mIKWMat = JointInfo2.mRotMat * JointInfo1.mIKWMat;
    
    f32 mn, mx;
    mx = 180.0f;
    mn = -180.0f;
    if (mJointLimitEnable) {
        mn = JointInfo1.mRotMin;
        mx = JointInfo1.mRotMax;
    }
    if (!JointInfo1.mReverse) {
        if (mn <= -180.0f) {
            mn = -180.0f;
        }
        if (mx >= 0.0f) {
            mx = 0.0f;
        }
    } else {
        if (mn <= 0.0f) {
            mn = 0.0f;
        }
        if (mx >= 180.0f) {
            mx = 180.0f;
        }
    }
    JointInfo1.mIsLimit = limit(JointInfo1.mIKWMat, JointInfo0.mIKWMat, mn, mx, nullptr);
    if (JointInfo1.mIsLimit) {
        JointInfo2.mIKWMat = JointInfo2.mRotMat * JointInfo1.mIKWMat;
        const MtVector4 p = JointInfo2.mIKWMat.m[3];
        const MtVector3 Dir = MtVector3(JointInfo1.mIKWMat.m[3]) + EffDir2 - p;
        uConstraint::setRotateVectorZX(JointInfo2.mIKWMat, JointInfo1.mIKWMat.m[2], Dir, p);
    } else {
        JointInfo2.mIKWMat = JointInfo2.mRotMat * JointInfo1.mIKWMat;
    }
    
    mx = 180.0f;
    mn = -180.0f;
    if (mJointLimitEnable) {
        mn = JointInfo2.mRotMin;
        mx = JointInfo2.mRotMax;
    }
    if (!JointInfo2.mReverse) {
        if (mn <= -180.0f) {
            mn = -180.0f;
        }
        if (mx >= 0.0f) {
            mx = 0.0f;
        }
    } else {
        if (mn <= 0.0f) {
            mn = 0.0f;
        }
        if (mx >= 180.0f) {
            mx = 180.0f;
        }
    }
    JointInfo2.mIsLimit = limit(JointInfo2.mIKWMat, JointInfo1.mIKWMat, mn, mx, nullptr);
}

void uCnsIK::calcLocalMatrix(uModel* pModel, uCnsIK::JointInfo* JointInfoTbl, s32 Num) {
    MtMatrix PMat;
    MtVector3 PScale;
    uModel::Joint* pParent;
    s32 ParentIdx, i;
    
    ParentIdx = JointInfoTbl[0].mpJoint->getParentIndex();
    if (ParentIdx != 0xff) {
        pParent = pModel->getJointFromIndex(ParentIdx);
        PMat = pParent->mWmat;
    } else {
        PMat = pModel->getWorldMatrix(-1);
    }
    
    if (mUseScale) {
        for (i = 0; i < Num; i++) {
            PScale = MtVector3(PMat.m[0].length(), PMat.m[1].length(), PMat.m[2].length());
            PMat.m[0] = PMat.m[0].normalizeFast();
            PMat.m[1] = PMat.m[1].normalizeFast();
            PMat.m[2] = PMat.m[2].normalizeFast();
            JointInfoTbl[i].mMat = JointInfoTbl[i].mCnvMat * JointInfoTbl[i].mIKWMat;
            JointInfoTbl[i].mLMat = JointInfoTbl[i].mMat * PMat.inverseFast();
            JointInfoTbl[i].mLMat.m[3].x /= PScale.x;
            JointInfoTbl[i].mLMat.m[3].y /= PScale.y;
            JointInfoTbl[i].mLMat.m[3].z /= PScale.z;
            JointInfoTbl[i].mLMat.m[3].w = 1.0f;
            PMat = mJointInfo[i].mMat;
        }
    } else {
        for (i = 0; i < Num; i++) {
            JointInfoTbl[i].mMat = JointInfoTbl[i].mCnvMat * JointInfoTbl[i].mIKWMat;
            JointInfoTbl[i].mLMat = JointInfoTbl[i].mMat * PMat.inverseFast();
            JointInfoTbl[i].mLMat.m[3].w = 1.0f;
            PMat = mJointInfo[i].mMat;
        }
    }
}

__attribute__((weak)) void uCnsIK::uCnsJoint::adjust(uModel::Joint* pJoint, uModel* pModel) {
    DDON_STUB("uCnsIK::uCnsJoint::adjust")
    /* stub */
}

__attribute__((weak)) bool uCnsIK::limitEffector(MtMatrix& BaseIKMat, MtVector3& EffDir, MtVector3& EffPos, MtVector3& EffUp, MtVector3* pLastVBase, const MtMatrix& BaseWMat, f32 PitchMin, f32 PitchMax, f32 RotMin, f32 RotMax, f32 DistMin, f32 DistMax) {
    DDON_STUB("uCnsIK::limitEffector")
    return {};
}

bool uCnsIK::limit(MtMatrix& Mat, const MtMatrix& PMat, f32 min, f32 max, MtVector3* pLastV) {
    MtMatrix IWMat;
    MtVector3 v, org_v, org_v_xy, org_v_z, vmin, vmax, vmid, Pos;
    f32 len_org_v_xy, ip;
    IWMat = PMat.transpose();
    org_v = MtVector3(Mat.m[0]).transformNormal(IWMat);
    org_v_xy = MtVector3(org_v.x, org_v.y, 0.0f);
    org_v_z = MtVector3(0.0f, 0.0f, org_v.z);
    len_org_v_xy = org_v_xy.length();
    v = org_v_xy * (1.0f / len_org_v_xy);
    vmin = MtVector3(cosf(min * 0.017453294f), sinf(min * 0.017453294f), 0.0f);
    vmax = MtVector3(cosf(max * 0.017453294f), sinf(max * 0.017453294f), 0.0f);
    ip = vmin.innerProduct(vmax);
    if (ip > 0.9999f) {
        if (min == max) {
            vmid = vmin;
        } else {
            return false;
        }
    } else if (ip < -0.9999f) {
        vmid = MtVector3(vmax.y, -vmax.x, 0.0f);
    } else if (vmin.outerProduct(vmax).z > 0.0f) {
        vmid = (vmin + vmax).normalizeFast();
    } else {
        vmid = -(vmin + vmax).normalizeFast();
    }
    if (pLastV != nullptr) {
        if (*pLastV == MtVector3::Zero) {
            *pLastV = vmax;
        }
    }
    const f32 ipv = v.innerProduct(vmid);
    const f32 ipm = vmin.innerProduct(vmid);
    if (ipv < ipm) {
        MtVector3 Dir;
        if (pLastV != nullptr) {
            Dir = *pLastV;
        } else if (v.innerProduct(vmin) > v.innerProduct(vmax)) {
            Dir = vmin;
        } else {
            Dir = vmax;
        }
        Pos = Dir.normalize() * len_org_v_xy + org_v_z;
        Dir = Pos.transformNormal(PMat);
        const MtVector3 Up = MtVector3(Mat.m[2]);
        uConstraint::setRotateVectorXZ(Mat, Dir, Up, Mat.m[3]);
        return true;
    }
    if (pLastV != nullptr) {
        if (v.innerProduct(vmin) > v.innerProduct(vmax)) {
            *pLastV = vmin;
        } else {
            *pLastV = vmax;
        }
    }
    return false;
}

s32 uCnsIK::checkGround(MtVector3& Pos, sCollision::TriangleInfo* pTriInfo) {
    MtLineSegment Sg;
    s32 Res = 0;
    Sg.p0 = Pos + MtVector3(0.0f, 1.0f, 0.0f) * mCheckGroundLengthUpper * mJointInfo[0].mSclDir;
    Sg.p1 = Pos + MtVector3(0.0f, -1.0f, 0.0f) * mCheckGroundLengthLower * mJointInfo[0].mSclDir;
    mGroundDistance = mCheckGroundLengthLower * mJointInfo[0].mSclDir;
    mFindIntersectionResult = sCollision::getInstance()->findIntersection(Sg, false, pTriInfo, mCollisionParam);
    const f32 heelOffset = mHeelOffset * mJointInfo[0].mSclDir;
    const f32 heelHeight = mHeelHeight * mJointInfo[0].mSclDir;
    if (mFindIntersectionResult) {
        if (mGroundDistAdapt && !mEffectorPosEnable) {
            mGroundDistance = Pos.y - heelOffset - mpModel->mPos.y;
            mGroundDistance = mGroundDistance < 0.0f ? 0.0f : mGroundDistance;
            Pos.y = pTriInfo->hit_pos.y + mGroundDistance + heelOffset;
            mLastGroundHeight = pTriInfo->hit_pos.y;
            mLastGroundHit = true;
        } else {
            mGroundDistance = Pos.y - heelOffset - pTriInfo->hit_pos.y;
            if (mGroundDistance < 0.0f) {
                mGroundDistance = 0.0f;
            }
        }
        if (mGroundDistance <= heelHeight) {
            mGroundNormal = static_cast<MtVector4>(pTriInfo->getHitPlane());
            mGroundNormal = mGroundNormal.normalizeFast();
            Res = 2;
        }
    } else {
        mGroundDistance = Pos.y - heelOffset - mGroundLevel;
        mGroundDistance = mGroundDistance < 0.0f ? 0.0f : mGroundDistance;
        if (mGroundDistAdapt && !mEffectorPosEnable && mLastGroundHit) {
            f32 dist = Pos.y - heelOffset - mpModel->mPos.y;
            dist = dist < 0.0f ? 0.0f : dist;
            Pos.y = dist + (mGroundDistance < mCheckGroundLengthLower ? mGroundDistance : mLastGroundHeight) + heelOffset;
        }
        if (mGroundDistance <= heelHeight) {
            mFindIntersectionResult = 1;
            pTriInfo->hit_plane.normal.x = mGroundNormal.x;
            pTriInfo->hit_plane.normal.y = mGroundNormal.y;
            pTriInfo->hit_plane.normal.z = mGroundNormal.z;
            pTriInfo->hit_pos.x = Pos.x;
            pTriInfo->hit_pos.y = mGroundLevel;
            pTriInfo->hit_pos.z = Pos.z;
            Res = 2;
        }
    }
    if (Res == 2 && mGroundDistance == 0.0f) {
        Pos.y = mTriInfo.hit_pos.y + heelOffset;
        Res = 1;
    }
    return Res;
}

u32 uCnsIK::getDependentJointNum() {
    if (mEffectorTargetModelEnable) {
        if (mpEffectorTargetModel != nullptr) {
            if (mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)] != 0xFF) {
                if (mUpVectorTargetModelEnable) {
                    if (mpUpVectorTargetModel != nullptr) {
                        if (mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)] != 0xFF) {
                            return static_cast<u32>(!((&mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]]) == nullptr) + !((&mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]]) == nullptr));
                        }
                    }
                }
                return !((&mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]]) == nullptr);
            }
        }
    }
    if (mUpVectorTargetModelEnable) {
        if (mpUpVectorTargetModel != nullptr) {
            if (mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)] != 0xFF) {
                return !((&mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]]) == nullptr);
            }
        }
    }
    return 0;
}

uModel::Joint* uCnsIK::getDependentJoint(u32 Idx) {
    if (mEffectorTargetModelEnable) {
        if (!mUpVectorTargetModelEnable) {
            if (mpEffectorTargetModel != nullptr) {
                if ((mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)] != 0xFF) && ((&mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]]) != nullptr)) {
                    return &mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]];
                }
            }
        } else {
            if (Idx != 1) {
                if (Idx == 0) {
                    if (mpEffectorTargetModel != nullptr) {
                        if ((mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)] != 0xFF) && ((&mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]]) != nullptr)) {
                            return &mpEffectorTargetModel->mJoint[mpEffectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3832)]];
                        }
                    }
                    if (mpUpVectorTargetModel != nullptr) {
                        if ((mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)] != 0xFF) && ((&mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]]) != nullptr)) {
                            return &mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]];
                        }
                    }
                }
            } else {
                if (mpUpVectorTargetModel != nullptr) {
                    if ((mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)] != 0xFF) && ((&mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]]) != nullptr)) {
                        return &mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]];
                    }
                }
            }
        }
    } else {
        if (mUpVectorTargetModelEnable) {
            if (mpUpVectorTargetModel != nullptr) {
                if ((mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)] != 0xFF) && ((&mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]]) != nullptr)) {
                    return &mpUpVectorTargetModel->mJoint[mpUpVectorTargetModel->mJointTable[*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 3848)]];
                }
            }
        }
    }
    return nullptr;
}

void uCnsIK::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    for (u32 i = 0; i < Num && i < JOINT_MAX; i++) {
        mJointInfo[i].setJntNo(pJnts[i]->getNo());
    }
}

void uCnsIK::evSetJoint(MtProperty& prop) {
}

void uCnsIK::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mEffectorPos.x = offset.x + mEffectorPos.x;
    mEffectorPos.y = offset.y + mEffectorPos.y;
    mEffectorPos.z = offset.z + mEffectorPos.z;
    mUpVectorPos.x = offset.x + mUpVectorPos.x;
    mUpVectorPos.y = offset.y + mUpVectorPos.y;
    mUpVectorPos.z = offset.z + mUpVectorPos.z;
}

const MtDTI& uCnsIK::uCnsJoint::getDTI() const {
    return uCnsIK::uCnsJoint::DTI;
}

cResource* uCnsIK::uCnsJoint::getResource() {
    return nullptr;
}

const MtDTI& uCnsIK::JointInfo::getDTI() const {
    return uCnsIK::JointInfo::DTI;
}

const MtDTI& uCnsIK::getDTI() const {
    return uCnsIK::DTI;
}

inline uCnsIK::uCnsJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsIK::uCnsJoint::MyDTI uCnsIK::uCnsJoint::DTI("uCnsIK::uCnsJoint", &::uConstraint::DTI, 176ul, 0u, 2u);

inline uCnsIK::JointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsIK::JointInfo::MyDTI uCnsIK::JointInfo::DTI("uCnsIK::JointInfo", &::MtObject::DTI, 672ul, 0u, 0u);

inline uCnsIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsIK::MyDTI uCnsIK::DTI("uCnsIK", &::uConstraint::DTI, 3872ul, 0u, 0u);

inline f32 uCnsIK::solve2BoneIK(f32 LenA, f32 LenB, f32 LenC) {
    f32 CsA = (LenA * LenA + LenB * LenB - LenC * LenC) / (2.0f * LenA * LenB);
    if (CsA > 1.0f) CsA = 1.0f;
    if (CsA < -1.0f) CsA = -1.0f;
    return CsA;
}

inline void uCnsIK::updateJointNum() {
    s32 Num = 0;
    for (s32 i = 0; i < 4; i++) {
        if (mJointInfo[i].mJntNo == -1) {
            break;
        }
        Num++;
    }
    mJointNum = Num;
    if (mJointNum != 0) {
        mEffNo = mJointNum - 1;
    }
}

inline uCnsIK::JointInfo::JointInfo() {
    mIsEffector = false;
    mJntNo = -1;
    mpJoint = nullptr;
    mRotMin = -90.0f;
    mRotMax = 90.0f;
    mWMat = MtMatrix::Identity;
    mRotMat = MtMatrix::Identity;
    mIKWMat = MtMatrix::Identity;
    mCnvMat = MtMatrix::Identity;
    mMat = MtMatrix::Identity;
    mLMat = MtMatrix::Identity;
    mIsLimit = false;
    mLastV = MtVector3::Zero;
    mLen = 0.0f;
    mOffset = 0.0f;
    mScaleOffset = 1.0f;
    mSclDir = 1.0f;
    mCnsJoint.mpJointInfo = this;
    mIdx = 0;
    mReverse = false;
}

inline void* uCnsIK::JointInfo::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsIK::JointInfo::DTI)->memAlloc(sz, align, ::uCnsIK::JointInfo::DTI.getID());
}

inline void* uCnsIK::uCnsJoint::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsIK::uCnsJoint::DTI)->memAlloc(sz, align, ::uCnsIK::uCnsJoint::DTI.getID());
}

inline uCnsIK::uCnsJoint::uCnsJoint() {
    mIsEffector = false;
    mpJointInfo = nullptr;
}

