// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include "uFullbodyIKHumanDDO.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpIKCtrl.h"
#include "../../XFramework/rFullbodyIKHuman2.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCnsIK.h"
#include "../../XFramework/uCnsLookAt.h"
#include "../../XFramework/uCnsMatrix.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uFullbodyIKHumanDDO::Node::MyDTI::newInstance() const {
    return new (16u) uFullbodyIKHumanDDO::Node;
}

void uFullbodyIKHumanDDO::Node::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mActive", &mActive, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlend", &mBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEff", &mEff, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWMat", &mWMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOrgMat", &mOrgMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJntNo", &mJntNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBIKJntNo", &mFBIKJntNo, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAssigned", &mAssigned, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRotate", &mRotate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffOffset", &mEffOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEffTgtModel", reinterpret_cast<MtObject* *>(&mpEffTgtModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffTgtJntNo", &mEffTgtJntNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEffTgtAlign", &mEffTgtAlign, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mResist", &mResist, 0u, 0u);
}

MtUI* uFullbodyIKHumanDDO::Node::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* uFullbodyIKHumanDDO::uCnsFBIKMatrix::MyDTI::newInstance() const {
    return new (16u) uFullbodyIKHumanDDO::uCnsFBIKMatrix;
}

uFullbodyIKHumanDDO::uCnsFBIKMatrix::~uCnsFBIKMatrix() {
    removeConstraint();
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::uCnsFBIKMatrix::getJoint), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::uCnsFBIKMatrix::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mMat", &mMat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFBIKJntNo", &mFBIKJntNo, 1u, 0u);
}

static auto ddon_emit_0x01ad73a0 __attribute__((used)) = &uFullbodyIKHumanDDO::uCnsFBIKMatrix::getJoint;

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::setJointForProperty(u32 JntNo) {
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

MtUI* uFullbodyIKHumanDDO::uCnsFBIKMatrix::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::remove() {
    removeConstraint();
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::adjust(uModel::Joint* pJnt, uModel* pModel) {
    if (!getEnable()) {
        return;
    }
    MtVector3 scl(pJnt->mWmat.m[0].length(), pJnt->mWmat.m[1].length(), pJnt->mWmat.m[2].length());
    uModel::Joint* pj = mpFBIKModel->getJointFromNo(mFBIKJntNo);
    if (pj == nullptr) {
        return;
    }
    MtMatrix Mat(pj->mWmat);
    Mat.m[0] *= scl.x;
    Mat.m[1] *= scl.y;
    Mat.m[2] *= scl.z;
    pJnt->mWmat = Mat;
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::draw(cDraw* pDraw) {
}

void uFullbodyIKHumanDDO::uCnsFBIKMatrix::setResource(cResource* pRes) {
}

MtObject* uFullbodyIKHumanDDO::uCnsUpVectorCalc::MyDTI::newInstance() const {
    return new (16u) uFullbodyIKHumanDDO::uCnsUpVectorCalc;
}

uFullbodyIKHumanDDO::uCnsUpVectorCalc::~uCnsUpVectorCalc() {
}

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "Joint", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::uCnsUpVectorCalc::getJoint), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::uCnsUpVectorCalc::setJointForProperty), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mJoint", &mJoint, 1u, 0u);
}

static auto ddon_emit_0x01ad7410 __attribute__((used)) = &uFullbodyIKHumanDDO::uCnsUpVectorCalc::getJoint;

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::setJointForProperty(u32 JntNo) {
    mJoint = JntNo;
    if (getModel() == nullptr) {
        return;
    }
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

MtUI* uFullbodyIKHumanDDO::uCnsUpVectorCalc::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::update() {
    setConstraint(getModel(), static_cast<s32>(mJoint));
}

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::remove() {
    removeConstraint();
}

__attribute__((weak)) void uFullbodyIKHumanDDO::uCnsUpVectorCalc::adjust(uModel::Joint* pJnt, uModel* pModel) {
    DDON_STUB("uFullbodyIKHumanDDO::uCnsUpVectorCalc::adjust")
    /* stub */
}

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::draw(cDraw* pDraw) {
}

void uFullbodyIKHumanDDO::uCnsUpVectorCalc::setResource(cResource* pRes) {
}

MtObject* uFullbodyIKHumanDDO::MyDTI::newInstance() const {
    return new (16u) uFullbodyIKHumanDDO;
}

void* uFullbodyIKHumanDDO::operator new(size_t sz, u32 align) {
    return uFullbodyIKHumanDDO::getAllocator()->memAlloc(sz, align, uFullbodyIKHumanDDO::DTI.getID());
}

uFullbodyIKHumanDDO::uFullbodyIKHumanDDO() {
    mpTargetModel = nullptr;
    mpResource = nullptr;
    mSpineHandleLength = 20.0f;
    mPri = 10000;
    mIteration = 30;
    mUpperBodyRotRate = 0.4f;
    mUpperBodyTransRate = 0.3f;
    mUpperBodySyncRate = 0.5f;
    mLowerBodyRotRate = 0.2f;
    mLowerBodyTransRate = 0.1f;
    mLowerBodySyncRate = 0.3f;
    mHeadLookAtRate = 0.5f;
    mUpperBodyLookAtRate = 0.01f;
    mLowerBodyLookAtRate = 0.01f;
    mWaistHeightLimit = 30.0f;
    mNeckOffset = MtMatrix::Identity;
    mUpperBodyOffset = MtMatrix::Identity;
    mLowerBodyOffset = MtMatrix::Identity;
    for (u32 i = 0; i < IDX_FBIK_JOINT_MAX; i++) {
        const u32 FBIKJntNo = getFBIKJointNoFromIndex(static_cast<FBIK_JOINT_IDX>(i));
        mNode[i].mFBIKJntNo = FBIKJntNo;
        mCnsFBIKMatrix[i].mFBIKJntNo = FBIKJntNo;
    }
    mUpdateTargetModel = true;
    mTrunkDebugDisplay = false;
    mRCollarRotBlend = 0.5f;
    mLCollarRotBlend = 0.5f;
    mUseSpineRot = true;
    mSpineUpperRotRate = 0.0f;
    mSpine0RotRate = 4.0f;
    mSpine1RotRate = 3.0f;
    mSpine2RotRate = 2.0f;
    mSpine3RotRate = 1.0f;
    mSpine4RotRate = 0.0f;
    mLookAtWorldCoordRot = true;
    mRCollarUpBlend = 1.0f;
    mRCollarDownBlend = 0.3f;
    mRCollarFrontBlend = 0.5f;
    mRCollarBackBlend = 0.5f;
    mLCollarUpBlend = 1.0f;
    mLCollarDownBlend = 0.3f;
    mLCollarFrontBlend = 0.5f;
    mLCollarBackBlend = 0.5f;
}

uFullbodyIKHumanDDO::~uFullbodyIKHumanDDO() {
    if (mpResource != nullptr) {
        mpResource->release();
        mpResource = nullptr;
    }
}

void uFullbodyIKHumanDDO::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpTargetModel", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getTargetModel), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setTargetModel), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getResource), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mPri", &mPri, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIteration", &mIteration, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpperBodyRotRate", &mUpperBodyRotRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpperBodyTransRate", &mUpperBodyTransRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpperBodySyncRate", &mUpperBodySyncRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowerBodyRotRate", &mLowerBodyRotRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowerBodyTransRate", &mLowerBodyTransRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowerBodySyncRate", &mLowerBodySyncRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeadLookAtRate", &mHeadLookAtRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpperBodyLookAtRate", &mUpperBodyLookAtRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLowerBodyLookAtRate", &mLowerBodyLookAtRate, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWaistHeightLimit", &mWaistHeightLimit, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpineHandleLength", &mSpineHandleLength, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollarRotBlend", &mRCollarRotBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLCollarRotBlend", &mLCollarRotBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollarUpBlend", &mRCollarUpBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollarDownBlend", &mRCollarDownBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollarFrontBlend", &mRCollarFrontBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRCollarBackBlend", &mRCollarBackBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLCollarUpBlend", &mLCollarUpBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLCollarDownBlend", &mLCollarDownBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLCollarFrontBlend", &mLCollarFrontBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLCollarBackBlend", &mLCollarBackBlend, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseSpineRot", &mUseSpineRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpineUpperRotRate", &mSpineUpperRotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpine0RotRate", &mSpine0RotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpine1RotRate", &mSpine1RotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpine2RotRate", &mSpine2RotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpine3RotRate", &mSpine3RotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSpine4RotRate", &mSpine4RotRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLookAtWorldCoordRot", &mLookAtWorldCoordRot, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpdateTargetModel", &mUpdateTargetModel, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "EffectorJoint", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getEffectorJoint), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setEffectorJoint), 160u, reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getEffectorJointNum), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setEffectorJointNum));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "JointAssign", reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getAssignedJoint), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setAssignedJoint), 161u, reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::getAssignedJointNum), reinterpret_cast<MT_MFUNC>(&::uFullbodyIKHumanDDO::setAssignedJointNum));
    s << MtProperty(static_cast<MtObject*>(this), "mRArm", static_cast<MtObject*>(&mRArm), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLArm", static_cast<MtObject*>(&mLArm), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRLeg", static_cast<MtObject*>(&mRLeg), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLLeg", static_cast<MtObject*>(&mLLeg), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLookAt", static_cast<MtObject*>(&mLookAt), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mState", &mState, 1u, 0u);
    this->uModel::createProperty(s);
}

static auto ddon_emit_0x01ad7490 __attribute__((used)) = &uFullbodyIKHumanDDO::getTargetModel;

void uFullbodyIKHumanDDO::setTargetModel(uModel* pModel) {
    if (pModel == nullptr) {
        return;
    }
    u32 t0 = sUnit::getInstance()->getMoveLineOrder(pModel->mMoveLine);
    if (t0 < sUnit::getInstance()->getMoveLineOrder(mMoveLine)) {
        mpTargetModel = pModel;
        if (mpResource != nullptr) {
            setResource(mpResource);
        }
    }
}

static auto ddon_emit_0x01ad74a0 __attribute__((used)) = &uFullbodyIKHumanDDO::getResource;

void uFullbodyIKHumanDDO::setResource(rFullbodyIKHuman2* pRes) {
    if (mpTargetModel != nullptr) {
        if (sUnit::getInstance()->getMoveLineOrder(mpTargetModel->getMoveLine()) >= sUnit::getInstance()->getMoveLineOrder(getMoveLine())) {
            return;
        }
    }
    
    if (mpResource != pRes) {
        if (mpResource != nullptr) {
            mpResource->release();
            mpResource = nullptr;
        }
        if (pRes != nullptr) {
            mpResource = pRes;
            mpResource->addRef();
        }
    }
    
    if (mpResource == nullptr) {
        return;
    }
    
    mIteration = pRes->mIteration;
    
    mUpperBodyRotRate = pRes->mUpperBodyRotRate;
    mUpperBodyTransRate = pRes->mUpperBodyTransRate;
    mUpperBodySyncRate = pRes->mUpperBodySyncRate;
    mLowerBodyRotRate = pRes->mLowerBodyRotRate;
    mLowerBodyTransRate = pRes->mLowerBodyTransRate;
    mLowerBodySyncRate = pRes->mLowerBodySyncRate;
    mWaistHeightLimit = pRes->mWaistHeightLimit;
    
    mHeadLookAtRate = pRes->mHeadLookAtRate;
    mUpperBodyLookAtRate = pRes->mUpperBodyLookAtRate;
    mLowerBodyLookAtRate = pRes->mLowerBodyLookAtRate;
    
    mRCollarRotBlend = pRes->mRCollarRotBlend;
    mLCollarRotBlend = pRes->mLCollarRotBlend;
    mRCollarUpBlend = pRes->mRCollarUpBlend;
    mRCollarDownBlend = pRes->mRCollarDownBlend;
    mRCollarFrontBlend = pRes->mRCollarFrontBlend;
    mRCollarBackBlend = pRes->mRCollarBackBlend;
    mLCollarUpBlend = pRes->mLCollarUpBlend;
    mLCollarDownBlend = pRes->mLCollarDownBlend;
    mLCollarFrontBlend = pRes->mLCollarFrontBlend;
    mLCollarBackBlend = pRes->mLCollarBackBlend;
    
    mSpineUpperRotRate = pRes->mSpineUpperRotRate;
    mSpine0RotRate = pRes->mSpine0RotRate;
    mSpine1RotRate = pRes->mSpine1RotRate;
    mSpine2RotRate = pRes->mSpine2RotRate;
    mSpine3RotRate = pRes->mSpine3RotRate;
    mSpine4RotRate = pRes->mSpine4RotRate;
    
    for (u32 i = 0; i < ASSIGN_JOINT_NUM; i++) {
        if (mpResource->mJointAssign[i].mTargetJntNo != JT_NULL && mpResource->mJointAssign[i].mFBIKJntNo != JT_NULL) {
            assignJoint(mpResource->mJointAssign[i].mTargetJntNo, static_cast<FBIK_JOINT>(mpResource->mJointAssign[i].mFBIKJntNo));
            mNode[i].mEffOffset = mpResource->mJointAssign[i].mEffOffset;
            mNode[i].mRotate = mpResource->mJointAssign[i].mRotate;
        }
    }
    
    mNode[IDX_LOOK_AT].mJntNo = -1;
}

uFullbodyIKHumanDDO::Node* uFullbodyIKHumanDDO::getEffectorJoint(u32 idx) {
    switch (idx) {
        case 0:
        {
            return &mNode[3];
        }
        case 1:
        {
            return &mNode[6];
        }
        case 2:
        {
            return &mNode[9];
        }
        case 3:
        {
            return &mNode[12];
        }
        case 4:
        {
            return &mNode[0];
        }
        case 5:
        {
            return &mNode[25];
        }
        default:
        {
            return nullptr;
        }
    }
}

void uFullbodyIKHumanDDO::setEffectorJoint(uFullbodyIKHumanDDO::Node* node, u32 idx) {
}

u32 uFullbodyIKHumanDDO::getEffectorJointNum() {
    return 6;
}

void uFullbodyIKHumanDDO::setEffectorJointNum(u32 n) {
}

uFullbodyIKHumanDDO::Node* uFullbodyIKHumanDDO::getAssignedJoint(u32 idx) {
    return &mNode[idx];
}

void uFullbodyIKHumanDDO::setAssignedJoint(uFullbodyIKHumanDDO::Node* node, u32 idx) {
}

u32 uFullbodyIKHumanDDO::getAssignedJointNum() {
    return 24;
}

void uFullbodyIKHumanDDO::setAssignedJointNum(u32 n) {
}

MtUI* uFullbodyIKHumanDDO::createUI(MtProperty& prop) {
    return this->uModel::createUI(prop);
}

__attribute__((weak)) void uFullbodyIKHumanDDO::init(uModel* pModel, rFullbodyIKHuman2* pFBIKRes) {
    DDON_STUB("uFullbodyIKHumanDDO::init")
    /* stub */
}

void uFullbodyIKHumanDDO::assignJoint(u32 jnt_no, uFullbodyIKHumanDDO::FBIK_JOINT fbik_joint) {
    if (mpTargetModel == nullptr) {
        return;
    }
    uModel::Joint* pJnt = mpTargetModel->getJointFromNo(jnt_no);
    if (pJnt != nullptr) {
        u32 jnt_idx = mpTargetModel->getJointIndexFromNo(pJnt->mNo);
        u32 fbik_jnt_idx = getFBIKJointIndexFromNo(fbik_joint);
        if (jnt_idx != 255) {
            mNode[fbik_jnt_idx].mJntNo = jnt_no;
            mNode[fbik_jnt_idx].mAssigned = true;
            mCnsFBIKMatrix[fbik_jnt_idx].set(mpTargetModel, jnt_no, this, fbik_joint, 1000);
            mCnsFBIKMatrix[fbik_jnt_idx].mEnable = false;
            mCnsFBIKMatrix[fbik_jnt_idx].setPri(mPri);
        }
    }
}

uFullbodyIKHumanDDO::Node* uFullbodyIKHumanDDO::getNode(uFullbodyIKHumanDDO::FBIK_JOINT JointNo) {
    if (static_cast<int>(JointNo) <= 254) {
        if (static_cast<int>(JointNo) <= 9) {
            switch (JointNo) {
                case JT_CENTER:
                {
                    return &mNode[0];
                }
                case JT_UPPER_BODY:
                {
                    return &mNode[22];
                }
                case JT_CHEST:
                {
                    return &mNode[24];
                }
                case JT_LOWER_BODY:
                {
                    return &mNode[23];
                }
                default:
                {
                    return &mNode[26];
                }
            }
        } else {
            if (static_cast<int>(JointNo) <= 19) {
                switch (static_cast<unsigned int>(JointNo - 10)) {
                    case 0:
                    {
                        return &mNode[15];
                    }
                    case 1:
                    {
                        return &mNode[1];
                    }
                    case 2:
                    {
                        return &mNode[2];
                    }
                    case 3:
                    {
                        return &mNode[3];
                    }
                    default:
                    {
                        return &mNode[26];
                    }
                }
            } else {
                if (static_cast<int>(JointNo) <= 29) {
                    switch (static_cast<unsigned int>(JointNo - 20)) {
                        case 0:
                        {
                            return &mNode[16];
                        }
                        case 1:
                        {
                            return &mNode[4];
                        }
                        case 2:
                        {
                            return &mNode[5];
                        }
                        case 3:
                        {
                            return &mNode[6];
                        }
                        default:
                        {
                            return &mNode[26];
                        }
                    }
                } else {
                    if (static_cast<int>(JointNo) <= 39) {
                        if (JointNo != JT_RIGHT_THIGH) {
                            if (JointNo == JT_RIGHT_KNEE) {
                                return &mNode[8];
                            } else {
                                if (JointNo == JT_RIGHT_FOOT) {
                                    return &mNode[9];
                                } else {
                                    return &mNode[26];
                                }
                            }
                        } else {
                            return &mNode[7];
                        }
                    } else {
                        if (static_cast<int>(JointNo) <= 49) {
                            if (JointNo != JT_LEFT_THIGH) {
                                if (JointNo == JT_LEFT_KNEE) {
                                    return &mNode[11];
                                } else {
                                    if (JointNo == JT_LEFT_FOOT) {
                                        return &mNode[12];
                                    } else {
                                        return &mNode[26];
                                    }
                                }
                            } else {
                                return &mNode[10];
                            }
                        } else {
                            if (static_cast<int>(JointNo) <= 59) {
                                if (JointNo == JT_NECK) {
                                    return &mNode[14];
                                } else {
                                    if (JointNo == JT_HEAD) {
                                        return &mNode[13];
                                    } else {
                                        return &mNode[26];
                                    }
                                }
                            } else {
                                switch (static_cast<unsigned int>(JointNo - 60)) {
                                    case 0:
                                    {
                                        return &mNode[17];
                                    }
                                    case 1:
                                    {
                                        return &mNode[18];
                                    }
                                    case 2:
                                    {
                                        return &mNode[19];
                                    }
                                    case 3:
                                    {
                                        return &mNode[20];
                                    }
                                    case 4:
                                    {
                                        return &mNode[21];
                                    }
                                    case 10:
                                    {
                                        return &mNode[25];
                                    }
                                    default:
                                    {
                                        return &mNode[26];
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        return &mNode[26];
    }
}

void uFullbodyIKHumanDDO::setup() {
    init(mpTargetModel, mpResource);
}

void uFullbodyIKHumanDDO::move() {
    updateFullbodyIK();
}

void uFullbodyIKHumanDDO::updateFullbodyIK() {
    if (mpTargetModel == nullptr) {
        return;
    }
    if (mpTargetModel->isEnable()) {
        if (mNode[0].mAssigned) {
            if (mNode[1].mAssigned) {
                if (mNode[2].mAssigned) {
                    if (mNode[3].mAssigned) {
                        if (mNode[4].mAssigned) {
                            if (mNode[5].mAssigned) {
                                if (mNode[6].mAssigned) {
                                    if (mNode[7].mAssigned) {
                                        if (mNode[8].mAssigned) {
                                            if (mNode[9].mAssigned) {
                                                if (mNode[10].mAssigned) {
                                                    if (mNode[11].mAssigned) {
                                                        if (mNode[12].mAssigned) {
                                                            (&mUpperBody)->move();
                                                            (&mLowerBody)->move();
                                                            (&mCenter)->move();
                                                            (&mRArm)->move();
                                                            (&mLArm)->move();
                                                            (&mRLeg)->move();
                                                            (&mLLeg)->move();
                                                            (&mRHand)->move();
                                                            (&mLHand)->move();
                                                            (&mRFoot)->move();
                                                            (&mLFoot)->move();
                                                            mLookAt.uCnsLookAt::move();
                                                            (&mRCollar)->move();
                                                            (&mLCollar)->move();
                                                            prepare();
                                                            calc();
                                                            finish();
                                                            updateTargetModel(mUpdateTargetModel);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uFullbodyIKHumanDDO::moveAfter() {
}

__attribute__((weak)) void uFullbodyIKHumanDDO::prepare() {
    DDON_STUB("uFullbodyIKHumanDDO::prepare")
    /* stub */
}

__attribute__((weak)) void uFullbodyIKHumanDDO::calc() {
    DDON_STUB("uFullbodyIKHumanDDO::calc")
    /* stub */
}

void uFullbodyIKHumanDDO::finish() {
    mChest.setMatrix(mNode[IDX_CHEST].mWMat);
    mCenter.setMatrix(mNode[IDX_CENTER].mWMat);
    mUpperBody.setMatrix(mNode[IDX_UPPER_BODY].mWMat);
    mLowerBody.setMatrix(mNode[IDX_LOWER_BODY].mWMat);
    mRCollar.setMatrix(mNode[IDX_RIGHT_COLLAR].mWMat);
    mLCollar.setMatrix(mNode[IDX_LEFT_COLLAR].mWMat);
    mSpine0.setMatrix(mNode[IDX_SPINE0].mWMat);
    mSpine1.setMatrix(mNode[IDX_SPINE1].mWMat);
    mSpine2.setMatrix(mNode[IDX_SPINE2].mWMat);
    mSpine3.setMatrix(mNode[IDX_SPINE3].mWMat);
    mSpine4.setMatrix(mNode[IDX_SPINE4].mWMat);
    mRArm.setEnable(true);
    mLArm.setEnable(true);
    mRLeg.setEnable(true);
    mLLeg.setEnable(true);
    mRHand.setMatrix(mNode[IDX_RIGHT_HAND].mWMat);
    mRHand.mRot = mNode[IDX_RIGHT_HAND].mRotate;
    mRHand.setBlend(mNode[IDX_RIGHT_HAND].mBlend, 1.0f);
    mRHand.setEnable(true);
    mLHand.setMatrix(mNode[IDX_LEFT_HAND].mWMat);
    mLHand.mRot = mNode[IDX_LEFT_HAND].mRotate;
    mLHand.setBlend(mNode[IDX_LEFT_HAND].mBlend, 1.0f);
    mLHand.setEnable(true);
    mRFoot.setMatrix(mNode[IDX_RIGHT_FOOT].mWMat);
    mRFoot.mRot = mNode[IDX_RIGHT_FOOT].mRotate;
    mRFoot.setBlend(mNode[IDX_RIGHT_FOOT].mBlend, 1.0f);
    mRFoot.setEnable(true);
    mLFoot.setMatrix(mNode[IDX_LEFT_FOOT].mWMat);
    mLFoot.mRot = mNode[IDX_LEFT_FOOT].mRotate;
    mLFoot.setBlend(mNode[IDX_LEFT_FOOT].mBlend, 1.0f);
    mLFoot.setEnable(true);
    if (mNode[IDX_LOOK_AT].mActive) {
        mLookAt.setTargetWPos(MtVector3(mNode[IDX_LOOK_AT].mWMat.m[3]));
        mLookAt.setBlend(mHeadLookAtRate, 1.0f);
        mLookAt.setEnable(true);
    } else {
        mLookAt.setEnable(false);
    }
    updateWorldMatrix();
    for (u32 i = 0; i < IDX_FBIK_JOINT_MAX; i++) {
        if (i == IDX_LOOK_AT) {
            continue;
        }
        const u32 No = getFBIKJointNoFromIndex(static_cast<FBIK_JOINT_IDX>(i));
        uModel::Joint* pJnt = getJointFromNo(static_cast<u8>(No));
        if (pJnt != nullptr) {
            mNode[i].mWMat = pJnt->mWmat;
        }
    }
}

void uFullbodyIKHumanDDO::copyJointMatrix(uFullbodyIKHumanDDO::FBIK_JOINT_IDX fbik_jnt_idx, uFullbodyIKHumanDDO::FBIK_JOINT_IDX fbik_alt_jnt_idx) {
    Node* pNode = getNode(fbik_jnt_idx);
    MtMatrix Mat;
    if (pNode->mAssigned) {
        Mat = mpTargetModel->getJointFromNo(pNode->mJntNo)->mWmat;
        Mat.m[0] = Mat.m[0].normalizeFast();
        Mat.m[1] = Mat.m[1].normalizeFast();
        Mat.m[2] = Mat.m[2].normalizeFast();
        pNode->mWMat = pNode->mOrgMat = Mat;
        if (!pNode->mActive) {
            pNode->mEff = Mat;
        }
        getJointFromNo(pNode->mFBIKJntNo)->mWmat = pNode->mWMat;
    } else {
        Node* pNodeAlt = getNode(fbik_alt_jnt_idx);
        pNode->mWMat = pNode->mOrgMat = pNodeAlt->mWMat;
        getJointFromNo(pNode->mFBIKJntNo)->mWmat = pNodeAlt->mWMat;
    }
}

void uFullbodyIKHumanDDO::setEffector(uFullbodyIKHumanDDO::Node* pNode) {
    MtMatrix EffMat;
    if (pNode->mActive) {
        if (pNode->mpEffTgtModel && pNode->mpEffTgtModel->isEnable()) {
            if (pNode->mEffTgtJntNo == 0xff) {
                EffMat = pNode->mpEffTgtModel->mWmat;
                if (pNode->mEffTgtAlign) {
                    EffMat.m[0] = EffMat.m[0].normalizeFast();
                    EffMat.m[1] = EffMat.m[1].normalizeFast();
                    EffMat.m[2] = EffMat.m[2].normalizeFast();
                    pNode->mEff = EffMat;
                } else {
                    pNode->mEff.m[3] = EffMat.m[3];
                }
            } else {
                uModel::Joint* pJnt = pNode->mpEffTgtModel->getJointFromNo(pNode->mEffTgtJntNo);
                if (pJnt) {
                    EffMat = pJnt->mWmat;
                    if (pNode->mEffTgtAlign) {
                        EffMat.m[0] = EffMat.m[0].normalizeFast();
                        EffMat.m[1] = EffMat.m[1].normalizeFast();
                        EffMat.m[2] = EffMat.m[2].normalizeFast();
                        pNode->mEff = EffMat;
                    } else {
                        pNode->mEff.m[3] = EffMat.m[3];
                    }
                }
            }
        }
    } else {
        pNode->mEff.m[3] = MtVector4(pNode->mEffOffset.transformCoord(pNode->mWMat), 1.0f);
    }
}

MtQuaternion uFullbodyIKHumanDDO::makeRotQuat(const MtVector3& start, const MtVector3& end, f32 blend) const {
    MtVector3 p = start.normalizeFast();
    MtVector3 q = end.normalizeFast();
    if (p.lengthSq() < FLT_EPSILON || q.lengthSq() < FLT_EPSILON) {
        return MtQuaternion::Identity;
    }
    MtQuaternion quat(p, q);
    MtQuaternion rot = MtQuaternion::slerpFast(MtQuaternion::Identity, quat, blend);
    return rot;
}

void uFullbodyIKHumanDDO::updateTargetModel(bool Update) {
    if (Update) {
        mCnsFBIKMatrix[0].mEnable = true;
        mCnsFBIKMatrix[1].mEnable = true;
        mCnsFBIKMatrix[2].mEnable = true;
        mCnsFBIKMatrix[3].mEnable = true;
        mCnsFBIKMatrix[4].mEnable = true;
        mCnsFBIKMatrix[5].mEnable = true;
        mCnsFBIKMatrix[6].mEnable = true;
        mCnsFBIKMatrix[7].mEnable = true;
        mCnsFBIKMatrix[8].mEnable = true;
        mCnsFBIKMatrix[9].mEnable = true;
        mCnsFBIKMatrix[10].mEnable = true;
        mCnsFBIKMatrix[11].mEnable = true;
        mCnsFBIKMatrix[12].mEnable = true;
        mCnsFBIKMatrix[13].mEnable = true;
        mCnsFBIKMatrix[14].mEnable = true;
        mCnsFBIKMatrix[15].mEnable = true;
        mCnsFBIKMatrix[16].mEnable = true;
        mCnsFBIKMatrix[17].mEnable = true;
        mCnsFBIKMatrix[18].mEnable = true;
        mCnsFBIKMatrix[19].mEnable = true;
        mCnsFBIKMatrix[20].mEnable = true;
        mCnsFBIKMatrix[21].mEnable = true;
        mCnsFBIKMatrix[22].mEnable = true;
        mCnsFBIKMatrix[23].mEnable = true;
        mCnsFBIKMatrix[24].mEnable = true;
        mCnsFBIKMatrix[25].mEnable = true;
        mCnsFBIKMatrix[26].mEnable = true;
        mpTargetModel->updateWorldMatrix();
    }
    mCnsFBIKMatrix[0].mEnable = false;
    mCnsFBIKMatrix[1].mEnable = false;
    mCnsFBIKMatrix[2].mEnable = false;
    mCnsFBIKMatrix[3].mEnable = false;
    mCnsFBIKMatrix[4].mEnable = false;
    mCnsFBIKMatrix[5].mEnable = false;
    mCnsFBIKMatrix[6].mEnable = false;
    mCnsFBIKMatrix[7].mEnable = false;
    mCnsFBIKMatrix[8].mEnable = false;
    mCnsFBIKMatrix[9].mEnable = false;
    mCnsFBIKMatrix[10].mEnable = false;
    mCnsFBIKMatrix[11].mEnable = false;
    mCnsFBIKMatrix[12].mEnable = false;
    mCnsFBIKMatrix[13].mEnable = false;
    mCnsFBIKMatrix[14].mEnable = false;
    mCnsFBIKMatrix[15].mEnable = false;
    mCnsFBIKMatrix[16].mEnable = false;
    mCnsFBIKMatrix[17].mEnable = false;
    mCnsFBIKMatrix[18].mEnable = false;
    mCnsFBIKMatrix[19].mEnable = false;
    mCnsFBIKMatrix[20].mEnable = false;
    mCnsFBIKMatrix[21].mEnable = false;
    mCnsFBIKMatrix[22].mEnable = false;
    mCnsFBIKMatrix[23].mEnable = false;
    mCnsFBIKMatrix[24].mEnable = false;
    mCnsFBIKMatrix[25].mEnable = false;
    mCnsFBIKMatrix[26].mEnable = false;
}

void uFullbodyIKHumanDDO::recomputeLocalMatrix() {
    u32 JntNum = getJointNum();
    for (u32 i = 0; i < JntNum; ++i) {
        uModel::Joint* pJnt = getJointFromIndex(i);
        pJnt->mWmat.m[0] = pJnt->mWmat.m[0].normalizeFast();
        pJnt->mWmat.m[1] = pJnt->mWmat.m[1].normalizeFast();
        pJnt->mWmat.m[2] = pJnt->mWmat.m[2].normalizeFast();
    }
    for (u32 i = 0; i < JntNum; ++i) {
        uModel::Joint* pJnt = getJointFromIndex(i);
        uModel::Joint* pParentJnt = pJnt->getParentJoint();
        MtMatrix LMat;
        if (pParentJnt) {
            LMat = pJnt->mWmat * pParentJnt->mWmat.inverseFast();
        } else {
            MtMatrix PMat = mWmat;
            PMat.m[0] = PMat.m[0].normalizeFast();
            PMat.m[1] = PMat.m[1].normalizeFast();
            PMat.m[2] = PMat.m[2].normalizeFast();
            LMat = pJnt->mWmat * PMat.inverseFast();
        }
        MtVector3 trans;
        trans = LMat.m[3];
        pJnt->mQuat.setRotationMatrix(LMat);
        pJnt->mTrans = trans;
    }
}

void uFullbodyIKHumanDDO::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mPos += offset;
    mWmat.m[3] += MtVector4(offset, 0.0f);
    for (u32 i = 0; i < 27u; i++) {
        mNode[i].mEff.m[3] += MtVector4(offset, 0.0f);
    }
}

void uFullbodyIKHumanDDO::kill() {
    for (u32 i = 0; i < 27; ++i) {
        mCnsFBIKMatrix[i].remove();
    }
    if ((mUnitAttr & UATTR_FIX) != 0) {
        return;
    }
    if (mBeFlag == BEFLAG_PRE_MOVE || mBeFlag == BEFLAG_MOVE) {
        mBeFlag = BEFLAG_PRE_DELETE;
    }
}

void uFullbodyIKHumanDDO::draw(cDraw* pDraw) {
}

const MtDTI& uFullbodyIKHumanDDO::Node::getDTI() const {
    return uFullbodyIKHumanDDO::Node::DTI;
}

const MtDTI& uFullbodyIKHumanDDO::uCnsFBIKMatrix::getDTI() const {
    return uFullbodyIKHumanDDO::uCnsFBIKMatrix::DTI;
}

cResource* uFullbodyIKHumanDDO::uCnsFBIKMatrix::getResource() {
    return nullptr;
}

const MtDTI& uFullbodyIKHumanDDO::uCnsUpVectorCalc::getDTI() const {
    return uFullbodyIKHumanDDO::uCnsUpVectorCalc::DTI;
}

cResource* uFullbodyIKHumanDDO::uCnsUpVectorCalc::getResource() {
    return nullptr;
}

const MtDTI& uFullbodyIKHumanDDO::getDTI() const {
    return uFullbodyIKHumanDDO::DTI;
}

inline uFullbodyIKHumanDDO::Node::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFullbodyIKHumanDDO::Node::MyDTI uFullbodyIKHumanDDO::Node::DTI("uFullbodyIKHumanDDO::Node", &::MtObject::DTI, 272ul, 0u, 0u);

inline uFullbodyIKHumanDDO::uCnsFBIKMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFullbodyIKHumanDDO::uCnsFBIKMatrix::MyDTI uFullbodyIKHumanDDO::uCnsFBIKMatrix::DTI("uFullbodyIKHumanDDO::uCnsFBIKMatrix", &::uConstraint::DTI, 256ul, 0u, 2u);

inline uFullbodyIKHumanDDO::uCnsUpVectorCalc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFullbodyIKHumanDDO::uCnsUpVectorCalc::MyDTI uFullbodyIKHumanDDO::uCnsUpVectorCalc::DTI("uFullbodyIKHumanDDO::uCnsUpVectorCalc", &::uConstraint::DTI, 176ul, 0u, 2u);

inline uFullbodyIKHumanDDO::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFullbodyIKHumanDDO::MyDTI uFullbodyIKHumanDDO::DTI("uFullbodyIKHumanDDO", &::uModel::DTI, 43616ul, 0u, 0u);

