// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uCnsDDOIK.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDelegate.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpIKCtrl.h"
#include "../../XFramework/rCnsIK.h"
#include "../../XFramework/sCollision.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uCnsDDOIK::uCnsJoint::MyDTI::newInstance() const {
    return new (16u) uCnsDDOIK::uCnsJoint;
}

void uCnsDDOIK::uCnsJoint::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mIsEffector", &mIsEffector, 0u, 0u);
}

MtObject* uCnsDDOIK::JointInfo::MyDTI::newInstance() const {
    return new (16u) uCnsDDOIK::JointInfo;
}

uCnsDDOIK::JointInfo::~JointInfo() {
}

void uCnsDDOIK::JointInfo::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mJntNo", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::JointInfo::getJntNo), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::JointInfo::setJntNoForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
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

static auto ddon_emit_0x01ad3530 __attribute__((used)) = &uCnsDDOIK::JointInfo::getJntNo;

void uCnsDDOIK::JointInfo::setJntNoForProperty(s32 JntNo) {
    setJntNo(JntNo);
}

MtUI* uCnsDDOIK::JointInfo::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uCnsDDOIK::MyDTI::newInstance() const {
    return new (16u) uCnsDDOIK;
}

void* uCnsDDOIK::operator new(size_t sz, u32 align) {
    return uCnsDDOIK::getAllocator()->memAlloc(sz, align, uCnsDDOIK::DTI.getID());
}

uCnsDDOIK::uCnsDDOIK() : mCollisionParam(sCollision::DEFAULT_TYPE, sCollision::FILTER_ALL, nullptr, 0u, 10u, nullptr, true, 1u, 0u, true) {
    s32 i = 0;
    mStatus = 0u;
    mpCnsIKRes = nullptr;
    mJointNum = 3;
    mEffNo = 2;
    for (i = 0; i < JOINT_MAX; i++) {
        mJointInfo[i].mIdx = i;
        mJointInfo[i].mpCnsIK = this;
        mJointInfo[i].mCnsJoint.mpCnsIK = this;
    }
    mJointInfo[0].setJntNo(1);
    mJointInfo[1].setJntNo(2);
    mJointInfo[2].setJntNo(3);
    mDir = uConstraint::NY;
    mUp = uConstraint::Z;
    mFitDir = 1;
    mFitUp = 2;
    mEffectorLimitEnable = false;
    mEffPitchMin = -45.0f;
    mEffPitchMax = 45.0f;
    mEffRotMin = -90.0f;
    mEffRotMax = 90.0f;
    mEffDistMin = 20.0f;
    mEffDistMax = 100.0f;
    mLimitCoord = LIMIT_COORDINATE_MOTION;
    mLimitCoordOffset = MtVector3::Zero;
    mJointLimitEnable = false;
    mEffLimitMode = LIMIT_MODE_LAST_POSE;
    mJointLimitMode = LIMIT_MODE_CLOSER_ANGLE;
    mEffectorBehavior = EFFECTOR_BEHAVIOR_CHILD;
    mLastVBase = MtVector3::Zero;
    mCollisionEnable = false;
    mGroundLevel = -100000000.0f;
    mGroundNormal = MtVector3::AxisY;
    mGroundDistance = 200.0f;
    mFindIntersectionResult = 0u;
    mHeelOffset = 10.0f;
    mHeelHeight = 10.0f;
    mFit = true;
    mGroundDistAdapt = false;
    mCheckGroundLengthUpper = 100.0f;
    mCheckGroundLengthLower = 50.0f;
    mCollisionMode = COLLISION_MODE_FOOT;
    mCollisionParam = sCollision::Param::Default;
    mUpVectorTargetModelEnable = false;
    mEffectorPosEnable = false;
    mEffectorRotEnable = false;
    mUpVectorPosEnable = false;
    mEffectorTargetModelEnable = false;
    mEffectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    mUpVectorPos = MtVector3(0.0f, 0.0f, 0.0f);
    mpEffectorTargetModel = nullptr;
    mEffectorTargetJointNo = 0u;
    mpUpVectorTargetModel = nullptr;
    mUpVectorTargetJointNo = 0u;
    mMotionFitDist = 100.0f;
    mMotionFitDisable = false;
    mEffRelWeightNear = 0.5f;
    mEffRelWeightFar = 0.5f;
    mEffRelWeightNearDist = 0.0f;
    mEffRelWeightFarDist = 200.0f;
    mEffectorControl = 0u;
    mOffsetMat = MtMatrix::Identity;
    mTransScale = MtVector3::One;
    mCenterPosOffset = MtVector3::Zero;
    mCenterRefJntNo = -1;
    mUseScale = true;
    mLastGroundHeight = 0.0f;
    mLastGroundHit = false;
    mpIKCtrl = nullptr;
}

uCnsDDOIK::~uCnsDDOIK() {
    // Approximate from the ELF
    if (mpCnsIKRes == nullptr) {
        return;
    }
    mpCnsIKRes->release();
    mpCnsIKRes = nullptr;
}

MT_CTSTR uCnsDDOIK::getName() {
    if (mpCnsIKRes != nullptr) {
        return &mpCnsIKRes->mPath[0];
    } else {
        return this->cUnit::getName();
    }
}

void uCnsDDOIK::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpCnsIKRes", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getResource), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Dir", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 484))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Up", reinterpret_cast<s32*>(&(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 488))), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseScale", &mUseScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJointNum", &mJointNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffNo", &mEffNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mJointInfo", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getJointInfo), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setJointInfo), 160u, reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getJointInfoNum), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setJointInfoNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "IK Status", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getStatus), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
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
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_MATRIX, "mEffectorRot", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getEffectorMat), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setEffectorRot), 2176u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectorTargetModelEnable", &mEffectorTargetModelEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpVectorTargetModelEnable", &mUpVectorTargetModelEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpEffectorTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getEffectorTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setEffectorTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpUpVectorTargetModel", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getUpVectorTargetModel), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setUpVectorTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEffectorTargetJointNo", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getEffectorTargetJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setEffectorTargetJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mUpVectorTargetJointNo", reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::getUpVectorTargetJointNo), reinterpret_cast<MT_MFUNC>(&::uCnsDDOIK::setUpVectorTargetJointNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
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

static auto ddon_emit_0x01ad3620 __attribute__((used)) = &uCnsDDOIK::getJointInfo;

void uCnsDDOIK::setJointInfo(uCnsDDOIK::JointInfo* pJointInfo, s32 Idx) {
    mJointInfo[Idx].setJntNo(pJointInfo->getJntNo());
}

static auto ddon_emit_0x01ad36f0 __attribute__((used)) = &uCnsDDOIK::getJointInfoNum;

void uCnsDDOIK::setJointInfoNum(s32 Num) {
}

static auto ddon_emit_0x01ad3710 __attribute__((used)) = &uCnsDDOIK::getStatus;

MtMatrix uCnsDDOIK::getEffectorMat() {
    MtMatrix mat = mEffectorMat;
    mat.m[3] = MtVector4(mEffectorPos, 1.0f);
    return mat;
}

void uCnsDDOIK::setEffectorRot(const MtMatrix& mat) {
    mEffectorMat.m[0].x = mat.m[0].x;
    mEffectorMat.m[0].y = mat.m[0].y;
    mEffectorMat.m[0].z = mat.m[0].z;
    mEffectorMat.m[0].w = mat.m[0].w;
    mEffectorMat.m[1] = mat.m[1];
    mEffectorMat.m[2] = mat.m[2];
    mEffectorMat.m[3] = mat.m[3];
}

static auto ddon_emit_0x01ad3720 __attribute__((used)) = &uCnsDDOIK::getEffectorTargetModel;

void uCnsDDOIK::setEffectorTargetModel(uModel* pModel) {
    mpEffectorTargetModel = pModel;
    mEffectorPosEnable = false;
}

static auto ddon_emit_0x01ad3730 __attribute__((used)) = &uCnsDDOIK::getUpVectorTargetModel;

void uCnsDDOIK::setUpVectorTargetModel(uModel* pModel) {
    mpUpVectorTargetModel = pModel;
    mUpVectorPosEnable = false;
}

static auto ddon_emit_0x01ad3740 __attribute__((used)) = &uCnsDDOIK::getEffectorTargetJointNo;

void uCnsDDOIK::setEffectorTargetJointNo(u32 JntNo) {
    mEffectorTargetJointNo = JntNo;
}

static auto ddon_emit_0x01ad3750 __attribute__((used)) = &uCnsDDOIK::getUpVectorTargetJointNo;

void uCnsDDOIK::setUpVectorTargetJointNo(u32 JntNo) {
    mUpVectorTargetJointNo = JntNo;
}

void uCnsDDOIK::createSCollisionParam(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "CollisionType", &mCollisionParam.type, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CollisionFilter", &mCollisionParam.filter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "CollisionCheckGroupBit", &mCollisionParam.checkGroupBit, 0u, 0u);
}

MtUI* uCnsDDOIK::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

MtUI* uCnsDDOIK::createSCollisionUI(MtProperty& prop) {
    return nullptr;
}

void uCnsDDOIK::draw(cDraw* pDraw) {
}

void uCnsDDOIK::setResource(cResource* pRes) {
    if (pRes != nullptr && !pRes->isKindOf(rCnsIK::DTI)) {
        return;
    }
    rCnsIK* pCnsIKRes = static_cast<rCnsIK*>(pRes);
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
    for (s32 i = 0; i < 4; i++) {
        mJointInfo[i].setJntNo(-1);
    }
    for (s32 i = 0; i < pCnsIKRes->mJointNum; i++) {
        mJointInfo[i].setJntNo(mpCnsIKRes->mJoint[i].mJntNo);
        setJointRotMin(i, mpCnsIKRes->mJoint[i].mRotMin);
        setJointRotMax(i, mpCnsIKRes->mJoint[i].mRotMax);
        mJointInfo[i].mReverse = mpCnsIKRes->mJoint[i].mReverse;
        mJointInfo[i].mOffset = mpCnsIKRes->mJoint[i].mOffset;
        mJointInfo[i].mScaleOffset = mpCnsIKRes->mJoint[i].mScaleOffset;
    }
    setEnableScale(mpCnsIKRes->mUseScale);
    setDir(static_cast<uConstraint::DIRECTION>(mpCnsIKRes->mDir));
    setUp(static_cast<uConstraint::DIRECTION>(mpCnsIKRes->mUp));
    setFitDir(mpCnsIKRes->mFitDir);
    setFitUp(mpCnsIKRes->mFitUp);
    setEffectorLimitEnable(mpCnsIKRes->mEffectorLimitEnable);
    setEffPitchMin(mpCnsIKRes->mEffPitchMin);
    setEffPitchMax(mpCnsIKRes->mEffPitchMax);
    setEffRotMin(mpCnsIKRes->mEffRotMin);
    setEffRotMax(mpCnsIKRes->mEffRotMax);
    setEffDistMin(mpCnsIKRes->mEffDistMin);
    setEffDistMax(mpCnsIKRes->mEffDistMax);
    setJointLimitEnable(mpCnsIKRes->mJointLimitEnable);
    mEffectorTargetModelEnable = mpCnsIKRes->mEffectorTargetModelEnable;
    mEffectorTargetJointNo = mpCnsIKRes->mEffectorTargetJointNo;
    if (mpCnsIKRes->mEffectorTargetModel) {
        setEffectorTargetModel(nullptr);
    }
    mUpVectorTargetModelEnable = mpCnsIKRes->mUpVectorTargetModelEnable;
    mUpVectorTargetJointNo = mpCnsIKRes->mUpVectorTargetJointNo;
    if (mpCnsIKRes->mUpVectorTargetModel) {
        setUpVectorTargetModel(nullptr);
    }
    setCollisionEnable(mpCnsIKRes->mCollisionEnable);
    setHeelOffset(mpCnsIKRes->mHeelOffset);
    setHeelHeight(mpCnsIKRes->mHeelHeight);
    setFit(mpCnsIKRes->mFit);
    setCheckGroundLengthUpper(mpCnsIKRes->mCheckGroundLengthUpper);
    setCheckGroundLengthLower(mpCnsIKRes->mCheckGroundLengthLower);
    setGroundLevel(mpCnsIKRes->mGroundLevel);
    setGroundDistAdapt(mpCnsIKRes->mGroundDistAdapt);
    setEffLimitMode(static_cast<LIMIT_MODE>(mpCnsIKRes->mEffLimitMode));
    setJointLimitMode(static_cast<LIMIT_MODE>(mpCnsIKRes->mJointLimitMode));
    setCollisionMode(static_cast<COLLISION_MODE>(mpCnsIKRes->mCollisionMode));
    setEffectorBehavior(static_cast<EFFECTOR_BEHAVIOR>(mpCnsIKRes->mEffectorBehavior));
    setMotionFitDist(mpCnsIKRes->mMotionFitDist);
    setMotionFitDisable(mpCnsIKRes->mMotionFitDisable);
    mLimitCoord = static_cast<LIMIT_COORDINATE>(mpCnsIKRes->mLimitCoord);
    mLimitCoordOffset = mpCnsIKRes->mLimitCoordOffset;
    mEffectorControl = mpCnsIKRes->mEffectorControl;
    mOffsetMat = mpCnsIKRes->mOffsetMat;
    mCenterRefJntNo = mpCnsIKRes->mCenterRefJntNo;
    mCenterPosOffset = mpCnsIKRes->mCenterPosOffset;
    mTransScale = mpCnsIKRes->mTransScale;
}

cResource* uCnsDDOIK::getResource() {
    return mpCnsIKRes;
}

void uCnsDDOIK::setPri(u32 Pri) {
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

void uCnsDDOIK::set(uModel* pModel, rCnsIK* pCnsIKRes) {
    setModel(pModel);
    setResource(static_cast<cResource*>(pCnsIKRes));
    mGroundLevel = -100000000.0f;
}

void uCnsDDOIK::setModel(uModel* pModel) {
    this->uConstraint::setModel(pModel);
    mpEffectorTargetModel = pModel;
    mpUpVectorTargetModel = pModel;
}

void uCnsDDOIK::remove() {
    removeConstraint();
    mJointInfo[1].mCnsJoint.removeConstraint();
    mJointInfo[2].mCnsJoint.removeConstraint();
    mJointInfo[3].mCnsJoint.removeConstraint();
    mEffectorPosEnable = false;
}

void uCnsDDOIK::update() {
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

void uCnsDDOIK::setEffectorPos(const MtVector3& Pos) {
    mEffectorPos = Pos;
    mEffectorPosEnable = true;
}

__attribute__((weak)) void uCnsDDOIK::adjust(uModel::Joint* pJoint, uModel* pModel) {
    DDON_STUB("uCnsDDOIK::adjust")
    /* stub */
}

__attribute__((weak)) bool uCnsDDOIK::setupJointInfo(uModel* pModel, uCnsDDOIK::JointInfo* JointInfoTbl, s32 Num, uConstraint::DIRECTION DirVector, uConstraint::DIRECTION UpVector) {
    DDON_STUB("uCnsDDOIK::setupJointInfo")
    return {};
}

void uCnsDDOIK::calc2BoneIK(uCnsDDOIK::JointInfo& JointInfo0, uCnsDDOIK::JointInfo& JointInfo1, uCnsDDOIK::JointInfo& JointInfo2, MtVector3& EffDir, MtMatrix& BaseIKMat, MtMatrix& LimitBaseMat) {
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

void uCnsDDOIK::calc3BoneIK(uCnsDDOIK::JointInfo& JointInfo0, uCnsDDOIK::JointInfo& JointInfo1, uCnsDDOIK::JointInfo& JointInfo2, uCnsDDOIK::JointInfo& JointInfo3, MtVector3& EffDir, MtMatrix& BaseIKMat, MtMatrix& LimitBaseMat) {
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

void uCnsDDOIK::calcLocalMatrix(uModel* pModel, uCnsDDOIK::JointInfo* JointInfoTbl, s32 Num) {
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

__attribute__((weak)) void uCnsDDOIK::uCnsJoint::adjust(uModel::Joint* pJoint, uModel* pModel) {
    DDON_STUB("uCnsDDOIK::uCnsJoint::adjust")
    /* stub */
}

__attribute__((weak)) bool uCnsDDOIK::limitEffector(MtMatrix& BaseIKMat, MtVector3& EffDir, MtVector3& EffPos, MtVector3& EffUp, MtVector3* pLastVBase, const MtMatrix& BaseWMat, f32 PitchMin, f32 PitchMax, f32 RotMin, f32 RotMax, f32 DistMin, f32 DistMax) {
    DDON_STUB("uCnsDDOIK::limitEffector")
    return {};
}

bool uCnsDDOIK::limit(MtMatrix& Mat, const MtMatrix& PMat, f32 min, f32 max, MtVector3* pLastV) {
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

s32 uCnsDDOIK::checkGround(MtVector3& Pos, sCollision::TriangleInfo* pTriInfo) {
    MtLineSegment Sg;
    s32 Res = 0;
    Sg.p0 = Pos + MtVector3(0.0f, 1.0f, 0.0f) * mCheckGroundLengthUpper * mJointInfo[0].mSclDir;
    Sg.p1 = Pos + MtVector3(0.0f, -1.0f, 0.0f) * mCheckGroundLengthLower * mJointInfo[0].mSclDir;
    mGroundDistance = mCheckGroundLengthLower * mJointInfo[0].mSclDir;
    mFindIntersectionResult = sCollision::getInstance()->findIntersection(Sg, false, pTriInfo, mCollisionParam);
    const f32 heelOffset = mJointInfo[0].mSclDir * mHeelOffset;
    const f32 heelHeight = mJointInfo[0].mSclDir * mHeelHeight;
    if (mFindIntersectionResult) {
        if (mGroundDistAdapt && !mEffectorPosEnable) {
            mGroundDistance = Pos.y - heelOffset - mpModel->mPos.y;
            mGroundDistance = mGroundDistance < 0.0f ? 0.0f : mGroundDistance;
            Pos.y = mGroundDistance + pTriInfo->hit_pos.y + heelOffset;
            mLastGroundHeight = pTriInfo->hit_pos.y;
            mLastGroundHit = true;
        } else {
            mGroundDistance = Pos.y - heelOffset - pTriInfo->hit_pos.y;
            if (mGroundDistance < 0.0f) {
                mGroundDistance = 0.0f;
            }
        }
        if (mGroundDistance <= heelHeight) {
            mGroundNormal = pTriInfo->hit_plane;
            mGroundNormal = mGroundNormal.normalizeFast();
            Res = 2;
        }
    } else {
        mGroundDistance = Pos.y - heelOffset - mGroundLevel;
        mGroundDistance = mGroundDistance < 0.0f ? 0.0f : mGroundDistance;
        if (mGroundDistAdapt && !mEffectorPosEnable && mLastGroundHit) {
            f32 dist = Pos.y - heelOffset - mpModel->mPos.y;
            dist = dist < 0.0f ? 0.0f : dist;
            Pos.y = dist + (mCheckGroundLengthLower > mGroundDistance ? mGroundDistance : mLastGroundHeight) + heelOffset;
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

u32 uCnsDDOIK::getDependentJointNum() {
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

uModel::Joint* uCnsDDOIK::getDependentJoint(u32 Idx) {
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

void uCnsDDOIK::evSetJoints(uModel::Joint* * pJnts, u32 Num) {
    for (u32 i = 0; i < Num && i < JOINT_MAX; i++) {
        mJointInfo[i].setJntNo(pJnts[i]->getNo());
    }
}

void uCnsDDOIK::evSetJoint(MtProperty& prop) {
}

void uCnsDDOIK::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mEffectorPos.x = offset.x + mEffectorPos.x;
    mEffectorPos.y = offset.y + mEffectorPos.y;
    mEffectorPos.z = offset.z + mEffectorPos.z;
    mUpVectorPos.x = offset.x + mUpVectorPos.x;
    mUpVectorPos.y = offset.y + mUpVectorPos.y;
    mUpVectorPos.z = offset.z + mUpVectorPos.z;
}

MtVector3 uCnsDDOIK::calcUpVectorArmR() {
    MtVector3 Result;
    Result = calcUpVectorArm(MtVector3(-100.0f, 0.0f, 0.0f), MtVector3(-100.0f, -100.0f, -100.0f), -1.0f);
    return Result;
}

MtVector3 uCnsDDOIK::calcUpVectorArm(const MtVector3& InnerUpOffset, const MtVector3& OuterUpOffset, f32 ip_sign) {
    MtVector3 Result = MtVector3::Zero;
    if (mpIKCtrl != nullptr) {
        MtMatrix BaseMatOrg = mpIKCtrl->mChestMat;
        MtMatrix BaseMat;
        mpIKCtrl->updateChestMatrix(BaseMat);
        MtMatrix& RootMat = mJointInfo[0].mpJoint->mWmat;
        MtVector3 EffPos = mEffectorPos;
        MtVector3 EffPosOrg = mJointInfo[2].mWMat.m[3];
        Result = cpIKCtrl::calcUpVectorArm(BaseMatOrg, BaseMatOrg, RootMat, RootMat, EffPos, EffPosOrg, InnerUpOffset, OuterUpOffset, ip_sign);
    }
    return Result;
}

MtVector3 uCnsDDOIK::calcUpVectorArmL() {
    MtVector3 Result;
    Result = calcUpVectorArm(MtVector3(100.0f, 0.0f, 0.0f), MtVector3(100.0f, -100.0f, -100.0f), 1.0f);
    return Result;
}

MtVector3 uCnsDDOIK::calcUpVectorLeg() {
    MtVector3 Result;
    MtMatrix& RootMat = mJointInfo[0].mpJoint->mWmat;
    MtVector3 EffPos = mEffectorPos;
    MtVector3 EffPosOrg = mJointInfo[2].mWMat.m[3];
    Result = cpIKCtrl::calcUpVectorLeg(RootMat, RootMat, EffPos, EffPosOrg, 1.0f);
    return Result;
}

const MtDTI& uCnsDDOIK::uCnsJoint::getDTI() const {
    return uCnsDDOIK::uCnsJoint::DTI;
}

cResource* uCnsDDOIK::uCnsJoint::getResource() {
    return nullptr;
}

const MtDTI& uCnsDDOIK::JointInfo::getDTI() const {
    return uCnsDDOIK::JointInfo::DTI;
}

const MtDTI& uCnsDDOIK::getDTI() const {
    return uCnsDDOIK::DTI;
}

inline uCnsDDOIK::uCnsJoint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsDDOIK::uCnsJoint::MyDTI uCnsDDOIK::uCnsJoint::DTI("uCnsDDOIK::uCnsJoint", &::uConstraint::DTI, 176ul, 0u, 2u);

inline uCnsDDOIK::JointInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsDDOIK::JointInfo::MyDTI uCnsDDOIK::JointInfo::DTI("uCnsDDOIK::JointInfo", &::MtObject::DTI, 672ul, 0u, 0u);

inline uCnsDDOIK::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsDDOIK::MyDTI uCnsDDOIK::DTI("uCnsDDOIK", &::uConstraint::DTI, 3904ul, 0u, 0u);

