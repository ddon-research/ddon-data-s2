// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uCnsChain.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollision.h"
#include "../MT/MtDTI.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomOBB.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cCoprocessor.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "cpChain.h"
#include "nCollisionNode.h"
#include "nJointAnimator.h"
#include "rChain.h"
#include "sCollision.h"
#include "uConstraint.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uCnsChain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsChain::MyDTI uCnsChain::DTI("uCnsChain", &::uConstraint::DTI, 5248ul, 0u, 0u);

inline uCnsChain::cCnsChild::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uCnsChain::cCnsChild::MyDTI uCnsChain::cCnsChild::DTI("uCnsChain::cCnsChild", &::uConstraint::DTI, 168ul, 0u, 2u);

MtObject* uCnsChain::MyDTI::newInstance() const {
    return new (16u) uCnsChain;
}

void uCnsChain::usage() {
}

MtObject* uCnsChain::cCnsChild::MyDTI::newInstance() const {
    return new (16u) uCnsChain::cCnsChild;
}

uCnsChain::uCnsChain() {
    mJointNum = 0;
    mpWBBuff = nullptr;
    mpCloneBuff = nullptr;
    mpJointInvBaseMatrix = nullptr;
    mpJointBaseMatrix = nullptr;
    mpJointNoTag = nullptr;
    mBlendRatio = 1.0f;
    mAvailable = false;
    mForcedInvalid = false;
    mpModelOld = nullptr;
    mpModel = nullptr;
    mpChain = nullptr;
    mpJointWork = nullptr;
    mCP.mChainInfoNum = 0;
    mCP.mColInfoNum = 0;
    mCP.mGravity = 0.98f;
    mCP.mSpeedDump = 0.0f;
    mCP.mSolve = 2;
    mCP.mOldWorldPos = MtVector3::Zero;
    mCP.mTransApplyWorld = true;
    mCP.mExforceApplyWorld = false;
    mCP.mExforceFlag = false;
    mCP.mRandomDumpingFlag = true;
    mCP.mMotionBlendRatio = 0.0f;
    mCP.mRandomExforce = MtVector3::Zero;
    mCP.mRandomCtr = 0.0f;
    mCP.mRandomForceStep = 10.0f;
    mCP.mRandomForceTheta = 0.0f;
    mCP.mConstantExforce = MtVector3::Zero;
    mCP.mTimeScale = 1.0f;
    mCP.mLooseRange = 0.2f;
    mCP.mBendRegistRatio = 0.0f;
    mCP.mStabilizeCtr = 0;
    mScrCollision = false;
    mColliderCollision = false;
    mSbcType = 0x7fffffffu;
    mSbcFilter = 0x3fffffffu;
    mColliderType = 1;
    mColliderFilter = 0x3fffffffu;
    mpColliderNode = nullptr;
    mpCollision = nullptr;
    mpColModelOld = nullptr;
    mpColModel = nullptr;
    mpCollisionWork = nullptr;
    mStaticColEnable = false;
    mBoundingAABB.mAABB.minpos = MtVector3::Zero;
    mBoundingAABB.mAABB.maxpos = MtVector3::Zero;
    mpColJointWMat = nullptr;
    setDrawMode(1);
    mChainJob.setBehavior(1);
    mAdjustFirst = true;
    mppCnsChildlen = nullptr;
    mDependJointNum = 0;
    mCnsNum = 0;
    mpDependJoints = nullptr;
}

uCnsChain::~uCnsChain() {
    setChainResource(nullptr);
    setColResource(nullptr);
    if (mpColliderNode != nullptr) {
        delete mpColliderNode;
        mpColliderNode = nullptr;
    }
    releaseBuffer();
}

void uCnsChain::setChainResource(rChain* pResource) {
    if (mpChain != nullptr) {
        mpChain->release();
        mpChain = nullptr;
        for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
            if (mpJointWork[i] != nullptr) {
                delete[] mpJointWork[i];
                mpJointWork[i] = nullptr;
            }
        }
        uCnsChain::getAllocator()->memFree(mpJointWork);
        mpJointWork = nullptr;
        mCP.mChainInfoNum = 0;
    }
    mpChain = pResource;
    if (mpChain != nullptr) {
        mpChain->addRef();
        mCP.mChainInfoNum = mpChain->getChainInfoNum();
        mpJointWork = static_cast<nChain::JointWork**>(uCnsChain::getAllocator()->memAlloc(sizeof(nChain::JointWork*) * mCP.mChainInfoNum, 16));
        if (mpJointWork == nullptr) {
            mForcedInvalid = true;
            return;
        }
        for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
            nChain::ChainInfo* chain_info = &mpChain->getChainInfo(0)[i];
            mpJointWork[i] = new nChain::JointWork[chain_info->joint_info_num];
            if (mpJointWork[i] == nullptr) {
                mForcedInvalid = true;
                return;
            }
        }
        mChainTimeStamp = mpChain->getTimeStamp();
        reset();
    }
}

void uCnsChain::setColResource(rChainCol* pResource) {
    if (mpCollision != nullptr) {
        mpCollision->release();
        mpCollision = nullptr;
        delete[] mpCollisionWork;
        mpCollisionWork = nullptr;
        mCP.mColInfoNum = 0;
    }
    mpCollision = pResource;
    if (mpCollision != nullptr) {
        mpCollision->addRef();
        mCP.mColInfoNum = mpCollision->getColInfoNum();
        mColTimeStamp = mpCollision->getTimeStamp();
        if (mCP.mColInfoNum != 0) {
            mpCollisionWork = new nChain::CollisionWork[mCP.mColInfoNum];
            setupCollisionWork();
        }
    }
}

void uCnsChain::releaseBuffer() {
    if (mpCloneBuff != nullptr) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpCloneBuff));
        mpCloneBuff = nullptr;
    }
    if (mpWBBuff != nullptr) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpWBBuff));
        mpWBBuff = nullptr;
    }
    if (mpJointBaseMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpJointBaseMatrix));
        mpJointBaseMatrix = nullptr;
    }
    if (mpJointInvBaseMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpJointInvBaseMatrix));
        mpJointInvBaseMatrix = nullptr;
    }
    if (mpJointNoTag == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpJointNoTag));
    mpJointNoTag = nullptr;
}

void uCnsChain::kill() {
    deleteConstraint();
    this->uConstraint::kill();
}

void uCnsChain::deleteConstraint() {
    if (mppCnsChildlen == nullptr) {
        if (mpDependJoints != nullptr) {
            MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpDependJoints));
            mpDependJoints = nullptr;
            mDependJointNum = 0;
        }
        return;
    }
    if (mCnsNum == 0) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mppCnsChildlen));
        mppCnsChildlen = nullptr;
        mCnsNum = 0;
        if (mpDependJoints != nullptr) {
            MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpDependJoints));
            mpDependJoints = nullptr;
            mDependJointNum = 0;
        }
        return;
    }
    unsigned int i3 = 0;
    do {
        mppCnsChildlen[i3]->uConstraint::removeConstraint();
        if (mppCnsChildlen[i3] != nullptr) {
            delete mppCnsChildlen[i3];
        }
        i3 += 1u;
    } while (i3 < mCnsNum);
    MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mppCnsChildlen));
    mppCnsChildlen = nullptr;
    mCnsNum = 0;
    if (mpDependJoints != nullptr) {
        MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memFree(static_cast<void*>(mpDependJoints));
        mpDependJoints = nullptr;
        mDependJointNum = 0;
    }
}

void uCnsChain::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpModel == nullptr) {
        return;
    }
    for (u32 i = 0; i < mJointNum; i++) {
        mpCloneBuff[i].joint_wmat.m[3] += MtVector4(offset, 0.0f);
        mpWBBuff[i].joint_wmat.m[3] += MtVector4(offset, 0.0f);
        mpCloneBuff[i].joint_trans += offset;
        mpWBBuff[i].joint_trans += offset;
    }
    mCP.mOldWorldPos = mpModel->getWorldPos();
    if (mpChain != nullptr) {
        mCP.mChainInfoNum = mpChain->getChainInfoNum();
        nChain::ChainInfo* chain_info = mpChain->getChainInfo(0);
        for (u32 chain_no = 0; chain_no < mCP.mChainInfoNum; chain_no++) {
            nChain::JointWork* jw = mpJointWork[chain_no];
            for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
                jw[jnt_no].mWorldMat.m[3] += MtVector4(offset, 0.0f);
                jw[jnt_no].mPos += offset;
                jw[jnt_no].mOldPos += offset;
            }
            chain_info++;
        }
    }
    if (mpCollision != nullptr) {
        for (u32 col_no = 0; col_no < mCP.mColInfoNum; col_no++) {
            mpCollisionWork[col_no].mTargetPos += offset;
            mpCollisionWork[col_no].mPos += offset;
            mpCollisionWork[col_no].mBasePos += offset;
        }
    }
}

MtUI* uCnsChain::createUI(MtProperty& prop) {
    return this->uConstraint::createUI(prop);
}

void uCnsChain::createProperty(MtPropertyList& s) {
    this->uConstraint::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedInvalid", &mForcedInvalid, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mGravity", &mCP.mGravity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mSpeedDump", &mCP.mSpeedDump, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mChainInfoNum", &mCP.mChainInfoNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpChain", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsChain::getChainResource), reinterpret_cast<MT_MFUNC>(&::uCnsChain::setChainResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Restart", static_cast<MT_MFUNC>(&::uCnsChain::reset), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stabilize", static_cast<MT_MFUNC32>(&::uCnsChain::stabilize), 0u, 64u);
    s << MtProperty(static_cast<MtObject*>(this), "StabilizeForDemo", static_cast<MT_MFUNC32>(&::uCnsChain::stabilizeForDemo), 0u, 16u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mTransApplyWorld", &mCP.mTransApplyWorld, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mExforceFlag", &mCP.mExforceFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mExforceApplyWorld", &mCP.mExforceApplyWorld, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mRandomDumpingFlag", &mCP.mRandomDumpingFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mSolve", &mCP.mSolve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mMotionBlendRatio", &mCP.mMotionBlendRatio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mTimeScale", &mCP.mTimeScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mLooseRange", &mCP.mLooseRange, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mBendRegistRatio", &mCP.mBendRegistRatio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mRandomForceStep", &mCP.mRandomForceStep, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mRandomExforce", &mCP.mRandomExforce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mConstantExforce", &mCP.mConstantExforce, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScrCollision", &mScrCollision, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbcType", &mSbcType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSbcFilter", &mSbcFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStaticColEnable", &mStaticColEnable, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mColliderCollision", reinterpret_cast<MT_MFUNC>(&::uCnsChain::getColliderCollision), reinterpret_cast<MT_MFUNC>(&::uCnsChain::setColliderCollision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpColliderNode", reinterpret_cast<MtObject* *>(&mpColliderNode), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderFilter", &mColliderFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderType", &mColliderType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpColModel", reinterpret_cast<MtObject* *>(&mpColModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCollision", "resource", reinterpret_cast<MT_MFUNC>(&::uCnsChain::getColResource), reinterpret_cast<MT_MFUNC>(&::uCnsChain::setColResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mColInfoNum", &mCP.mColInfoNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChainJob", static_cast<MtObject*>(&mChainJob), 0u, 0u);
}

static auto ddon_emit_0x01b66e00 __attribute__((used)) = &uCnsChain::getChainResource;

void uCnsChain::reset() {
    if (mForcedInvalid) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    
    MtQuaternion quat[MAX_JOINT];
    const u32 n = mpModel->mJointNum;
    bool enable = mEnable;
    mEnable = false;
    
    for (u32 i = 0; i < n; i++) {
        uModel::Joint* pjnt = &mpModel->mJoint[i];
        quat[i] = pjnt->mQuat;
        pjnt->mQuat = MtQuaternion::Identity;
    }
    mpModel->updateWorldMatrix();
    
    setupJointBuff(mpModel);
    setupJointWork();
    
    for (u32 i = 0; i < n; i++) {
        uModel::Joint* pjnt = &mpModel->mJoint[i];
        pjnt->mQuat = quat[i];
    }
    mpModel->updateWorldMatrix();
    mEnable = enable;
    
    updateAllJoint();
    
    mCP.mTransDiffVector = MtVector3::Zero;
    MtQuaternion q = mpModel->mQuat;
    mCP.mRotMat.setRotateQuaternion(q);
    mHitCollisionID = -1;
    mCP.mOldWorldPos = mpModel->mWmat.pos();
    
    setupConstraint();
    
    if (mpColModel != nullptr) {
        mpColModel->updateWorldMatrix();
        if (mpColModel->mModelStatus & 1) {
            setupCollisionWork();
        }
    }
}

void uCnsChain::stabilize(u32 wait_cnt) {
    if (mForcedInvalid) {
        return;
    }
    updateJoint();
    mCP.mTransDiffVector = mpModel->getWorldPos();
    mCP.mTransDiffVector -= mCP.mOldWorldPos;
    MtQuaternion q = mpModel->getQuat();
    mCP.mRotMat.setRotateQuaternion(q);
    mHitCollisionID = -1;
    for (u32 i = 0; i < wait_cnt; i++) {
        mCP.mBaseDelta = mCP.mSolveDelta = 1.0f;
        setCollisionDelta();
        callChainMove();
        update2FinalCollision();
    }
    writeBackWMat();
    mCP.mOldWorldPos = mpModel->getWorldPos();
}

void uCnsChain::stabilizeForDemo(u32 wait_cnt) {
    mCP.mStabilizeCtr = wait_cnt;
}

static auto ddon_emit_0x01b66e10 __attribute__((used)) = &uCnsChain::getColliderCollision;

void uCnsChain::setColliderCollision(bool flag) {
    if (flag) {
        if (mpColliderNode != nullptr) {
            delete mpColliderNode;
            mpColliderNode = nullptr;
            sCollision::Node* t0 = new (16u) sCollision::Node(static_cast<MtGeomConvex*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFu, static_cast<MtObject*>(nullptr));
            if ((mpColliderNode = t0) != nullptr) {
                t0->mAttribute = mColliderFilter;
                t0->nCollision::cCollisionNodeObject::addGeometry(static_cast<MtGeomConvex*>(&mBoundingAABB), 0xFFFFFFFFu, 0xFFFFFFFFu, static_cast<MtObject*>(nullptr), false, false);
                mColliderCollision = true;
            } else {
                mForcedInvalid = true;
            }
        } else {
            sCollision::Node* t0 = new (16u) sCollision::Node(static_cast<MtGeomConvex*>(nullptr), 0xFFFFFFFFu, 0xFFFFFFFFu, static_cast<MtObject*>(nullptr));
            if ((mpColliderNode = t0) != nullptr) {
                t0->mAttribute = mColliderFilter;
                t0->nCollision::cCollisionNodeObject::addGeometry(static_cast<MtGeomConvex*>(&mBoundingAABB), 0xFFFFFFFFu, 0xFFFFFFFFu, static_cast<MtObject*>(nullptr), false, false);
                mColliderCollision = true;
            } else {
                mForcedInvalid = true;
            }
        }
    } else {
        if (mColliderCollision) {
            if (mpColliderNode != nullptr) {
                delete mpColliderNode;
                mpColliderNode = nullptr;
            }
            mColliderCollision = false;
        }
    }
}

static auto ddon_emit_0x01b66f10 __attribute__((used)) = &uCnsChain::getColResource;

void uCnsChain::setupJointBuff(uModel* ref_model) {
    mpModel = ref_model;
    releaseBuffer();
    if (!ref_model) {
        mJointNum = 0;
        return;
    }
    mJointNum = ref_model->mJointNum;
    mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memAlloc(sizeof(nJointAnimator::JA_JOINT_BUFF) * mJointNum, 16));
    mpWBBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memAlloc(sizeof(nJointAnimator::JA_JOINT_BUFF) * mJointNum, 16));
    mpJointBaseMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memAlloc(sizeof(MtMatrix) * mJointNum, 16));
    mpJointInvBaseMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memAlloc(sizeof(MtMatrix) * mJointNum, 16));
    mpJointNoTag = static_cast<u8*>(MtMemoryAllocator::getAllocator(uCnsChain::DTI)->memAlloc(256, 16));
    if (!mpCloneBuff || !mpWBBuff || !mpJointBaseMatrix || !mpJointInvBaseMatrix || !mpJointNoTag) {
        mForcedInvalid = true;
        return;
    }
    for (s32 i = 0; i < 256; i++) {
        mpJointNoTag[i] = ref_model->mJointTable[i];
    }
    for (u32 i = 0; i < mJointNum; i++) {
        mpJointBaseMatrix[i] = ref_model->getModel() ? ref_model->getModel()->mLmat[i] : MtMatrix::Identity;
        mpJointInvBaseMatrix[i] = ref_model->getModel() ? ref_model->getModel()->mImat[i] : MtMatrix::Identity;
    }
}

void uCnsChain::blendRotationByWMat() {
    if (!mAvailable) {
        return;
    }
    MtMatrix rot;
    for (u32 i = 0; i < mJointNum; i++) {
        MtMatrix isc_mtx;
        isc_mtx.setScale(mpCloneBuff[i].joint_scale);
        rot = isc_mtx * mpJointInvBaseMatrix[i] * mpWBBuff[i].joint_wmat;
        mpWBBuff[i].joint_quat.setRotationMatrix(rot);
    }
    blendRotationByQuat();
}

void uCnsChain::blendRotationByQuat() {
    if (mAvailable) {
        MtQuaternion qt;
        MtMatrix rot;
        for (u32 i = 0; i < mJointNum; i++) {
            qt = MtQuaternion::slerp(mpWBBuff[i].joint_quat, MtQuaternion::Identity, mBlendRatio);
            mpWBBuff[i].joint_quat = qt * mpCloneBuff[i].joint_quat;
            rot.setRotateQuaternion(qt);
            mpWBBuff[i].joint_wmat = mpCloneBuff[i].joint_wmat * rot;
        }
    }
}

void uCnsChain::writeBackWMat() {
}

__attribute__((weak)) void uCnsChain::setupCollisionWork() {
    DDON_STUB("uCnsChain::setupCollisionWork")
    /* stub */
}

__attribute__((weak)) void uCnsChain::setupJointWork() {
    DDON_STUB("uCnsChain::setupJointWork")
    /* stub */
}

__attribute__((weak)) void uCnsChain::updateAllJoint() {
    DDON_STUB("uCnsChain::updateAllJoint")
    /* stub */
}

__attribute__((weak)) void uCnsChain::setupConstraint() {
    DDON_STUB("uCnsChain::setupConstraint")
    /* stub */
}

void uCnsChain::updateBoundingAABB() {
    if (!mScrCollision && !mColliderCollision) {
        return;
    }
    
    MtVector3 max_v(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    MtVector3 min_v(FLT_MAX, FLT_MAX, FLT_MAX);
    for (u32 chain_no = 0; chain_no < mCP.mChainInfoNum; chain_no++) {
        nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
        nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(chain_info->joint_info_offset + reinterpret_cast<uintptr_t>(chain_info));
        nChain::JointWork* jw = mpJointWork[chain_no];
        for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
            MtVector3 pos_max(jnt_info[jnt_no].col_radius + jw[jnt_no].mPos.x, jnt_info[jnt_no].col_radius + jw[jnt_no].mPos.y, jnt_info[jnt_no].col_radius + jw[jnt_no].mPos.z);
            MtVector3 pos_min(jw[jnt_no].mPos.x - jnt_info[jnt_no].col_radius, jw[jnt_no].mPos.y - jnt_info[jnt_no].col_radius, jw[jnt_no].mPos.z - jnt_info[jnt_no].col_radius);
            max_v.x = max_v.x > pos_max.x ? max_v.x : pos_max.x;
            max_v.y = max_v.y > pos_max.y ? max_v.y : pos_max.y;
            max_v.z = max_v.z > pos_max.z ? max_v.z : pos_max.z;
            min_v.x = min_v.x < pos_min.x ? min_v.x : pos_min.x;
            min_v.y = min_v.y < pos_min.y ? min_v.y : pos_min.y;
            min_v.z = min_v.z < pos_min.z ? min_v.z : pos_min.z;
        }
    }
    
    mBoundingAABB.mAABB.minpos = min_v;
    mBoundingAABB.mAABB.maxpos = max_v;
    
    if (mScrCollision) {
        sCollision::Param param(0x7fffffff, 0x3fffffff, nullptr, 0, 10, nullptr, true, 1, 0, true);
        param.setCollisionTarget(mSbcType, mSbcFilter, 1, true);
        sCollision::getInstance()->correctTraverse(mBoundingAABB, mPreTraverseInfo, param);
    }
}

void uCnsChain::update2FinalCollision() {
    if (mForcedInvalid) {
        return;
    }
    if (mpColModel == nullptr) {
        return;
    }
    if (!mStaticColEnable) {
        return;
    }
    for (u32 col_no = 0; col_no < mCP.mColInfoNum; col_no++) {
        nChain::CollisionWork& cw = mpCollisionWork[col_no];
        if ((cw.mAttr & nChain::ColInfo::COL_ATTR_ATTACHED) != 0) {
            cw.mBaseQuat = cw.mTargetQuat;
            cw.mQuat = cw.mTargetQuat;
            cw.mBasePos = cw.mTargetPos;
            cw.mPos = cw.mBasePos;
            cw.mMat = cw.mFinalMat;
        }
    }
}

void uCnsChain::draw(cDraw* pdraw) {
}

__attribute__((weak)) void uCnsChain::updateJoint() {
    DDON_STUB("uCnsChain::updateJoint")
    /* stub */
}

__attribute__((weak)) void uCnsChain::setCollisionDelta() {
    DDON_STUB("uCnsChain::setCollisionDelta")
    /* stub */
}

void uCnsChain::move() {
    if (!mForcedInvalid) {
        rChain* v0_1 = mpChain;
        if (v0_1 == nullptr) {
            goto region_fe56f5;
        } else {
            if (v0_1->mTimeStamp == mChainTimeStamp) {
                if ((v0_1->mState & 34u) == 0) {
                    goto region_fe56f5;
                }
            }
        }
        setChainResource(v0_1);
        region_fe56f5:;
        rChainCol* v2_3 = mpCollision;
        if (v2_3 != nullptr) {
            if (v2_3->mTimeStamp == mColTimeStamp) {
                if ((v2_3->mState & 34u) == 0) {
                    goto region_fe571d;
                }
            }
        } else {
            goto region_fe571d;
        }
        setColResource(v2_3);
        region_fe571d:;
        uModel* v4_1;
        if (mpModel == nullptr) {
            v4_1 = nullptr;
        } else {
            if ((mpModel->mBeFlag - 1u) <= 1u) {
                v4_1 = mpModel;
            } else {
                mpModel = nullptr;
                v4_1 = nullptr;
            }
        }
        if (v4_1 != mpModelOld) {
            remove();
            reset();
            mpModelOld = mpModel;
        }
        if (mpCollision == nullptr) {
            mStaticColEnable = false;
        }
        uModel* v7_1;
        if (mpColModel == nullptr) {
            v7_1 = nullptr;
        } else {
            if ((mpColModel->mBeFlag - 1u) <= 1u) {
                v7_1 = mpColModel;
            } else {
                mpColModel = nullptr;
                v7_1 = nullptr;
            }
        }
        if (v7_1 != mpColModelOld) {
            reset();
            mpColModelOld = mpColModel;
        }
        updateBoundingAABB();
        if (mColliderCollision) {
            mIntersectedColliderNum = 0;
            (sCollision::mpInstance)->mCollider.sCollision::Collider::entryNode(mpColliderNode, mColliderType);
            (sCollision::mpInstance)->mCollider.sCollision::Collider::enumContact(mpColliderNode, mColliderType, static_cast<MtObject*>(this), reinterpret_cast<sCollision::OBJ_FUNC>(&::uCnsChain::colliderContactCallback), 0u, 0u);
        }
        mAdjustFirst = true;
    }
}

void uCnsChain::colliderContactCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
    if (mForcedInvalid) {
        return;
    }
    if (mode != sCollision::PHASE_ENUM) {
        return;
    }
    MtGeomConvex* t0 = pNode->getGeometry(HitGeomID);
    mpColliderGeoms[mIntersectedColliderNum] = t0;
    mIntersectedColliderNum = ((mIntersectedColliderNum + 1u) <= 8u) ? (mIntersectedColliderNum + 1u) : 7u;
}

void uCnsChain::moveAfter() {
}

void uCnsChain::callChainMove() {
    u32 chain_no = 0;
    if (mCP.mChainInfoNum != 0) {
        do {
            chainMove(chain_no);
            chain_no += 1u;
        } while (chain_no < mCP.mChainInfoNum);
    }
}

__attribute__((weak)) void uCnsChain::chainMove(u32 chain_no) {
    DDON_STUB("uCnsChain::chainMove")
    /* stub */
}

__attribute__((weak)) void uCnsChain::updateCollision() {
    DDON_STUB("uCnsChain::updateCollision")
    /* stub */
}

__attribute__((weak)) void uCnsChain::restrictAngle(u32 chain_no) {
    DDON_STUB("uCnsChain::restrictAngle")
    /* stub */
}

__attribute__((weak)) void uCnsChain::updateWorldMatrix(u32 chain_no) {
    DDON_STUB("uCnsChain::updateWorldMatrix")
    /* stub */
}

void uCnsChain::applySpringChainType(u32 chain_no) {
    nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(chain_info->joint_info_offset + reinterpret_cast<uintptr_t>(chain_info));
    nChain::JointWork* jw = mpJointWork[chain_no];
    for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
        if (jnt_info[jnt_no].attr & nChain::JointInfo::JOINT_ATTR_CONSTRAINT) {
            continue;
        }
        MtVector3 gravity(0.0f, -(mCP.mGravity * jnt_info[jnt_no].mass * chain_info->grav_scaler), 0.0f);
        MtVector3 force = gravity;
        for (u32 node = 0; node < jnt_info[jnt_no].node_num; node++) {
            nChain::JointWork* pair_jw = &jw[jw[jnt_no].mNodeJointWorkIdx[node]];
            MtVector3 jnt_vec = pair_jw->mPos - jw[jnt_no].mPos;
            f32 length;
            f32 lengthSq = jnt_vec.lengthSq();
            if (lengthSq > FLT_EPSILON) {
                length = sqrtf(lengthSq);
                jnt_vec *= 1.0f / length;
                length -= jw[jnt_no].mLength[node];
            } else {
                jnt_vec = jw[jnt_no].mJointVec[node];
                length = 0.0f;
            }
            if (jw[jnt_no].mNodeAttr[node] == nChain::JointWork::NODE_NEIGHBOR) {
                if (mCP.mLooseRange > FLT_EPSILON) {
                    if (fabsf(length) < mCP.mLooseRange * jw[jnt_no].mLength[node]) {
                        length = 0.0f;
                    } else if (length > 0.0f) {
                        length -= mCP.mLooseRange * jw[jnt_no].mLength[node];
                    } else {
                        length += mCP.mLooseRange * jw[jnt_no].mLength[node];
                    }
                }
            }
            force += jnt_vec * length * jnt_info[jnt_no].spring_coef;
            if (jw[jnt_no].mNodeAttr[node] == nChain::JointWork::NODE_PARENT) {
                MtVector3 ideal_pos;
                MtVector3 dir2parent = jw[jnt_no].mJointVec[node];
                MtMatrix mtx = pair_jw->mWorldMat;
                ideal_pos = dir2parent.transformNormal(mtx);
                ideal_pos = pair_jw->mPos - ideal_pos * jw[jnt_no].mOrgLength[node];
                MtVector3 bend_regist_force = ideal_pos - jw[jnt_no].mPos;
                force += bend_regist_force * (jnt_info[jnt_no].bend_regist * mCP.mBendRegistRatio);
            }
            MtVector3 diff_spd = jw[jnt_no].mSpeed - pair_jw->mSpeed;
            diff_spd *= jnt_info[jnt_no].dumping_coef;
            force -= diff_spd;
        }
        jw[jnt_no].mForce = force + jw[jnt_no].mExForce;
    }
}

void uCnsChain::applySpringShakeType(u32 chain_no) {
    nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(chain_info->joint_info_offset + reinterpret_cast<uintptr_t>(chain_info));
    nChain::JointWork* jw = mpJointWork[chain_no];
    f32 core_num = 0.0f;
    MtVector3 core_pos = MtVector3::Zero;
    for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
        if (jnt_info[jnt_no].attr & nChain::JointInfo::JOINT_ATTR_CONSTRAINT) {
            core_pos += mpCloneBuff[mpJointNoTag[jnt_info[jnt_no].ref_joint_no]].joint_wmat.pos();
            core_num += 1.0f;
        }
    }
    core_pos *= 1.0f / core_num;
    MtVector3 org_pos;
    f32 max_dist = 0.0f;
    for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
        org_pos = mpCloneBuff[mpJointNoTag[jnt_info[jnt_no].ref_joint_no]].joint_wmat.pos();
        f32 len = (org_pos - core_pos).lengthSq();
        max_dist = len > max_dist ? len : max_dist;
    }
    max_dist = sqrtf(max_dist) * 1.1f;
    for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
        if (jnt_info[jnt_no].attr & nChain::JointInfo::JOINT_ATTR_CONSTRAINT) {
            continue;
        }
        MtVector3 gravity(0.0f, -(mCP.mGravity * jnt_info[jnt_no].mass * chain_info->grav_scaler), 0.0f);
        MtVector3 base_force = MtVector3::Zero;
        MtVector3 force;
        MtVector3 org_pos = mpCloneBuff[mpJointNoTag[jnt_info[jnt_no].ref_joint_no]].joint_wmat.pos();
        if (mCP.mTransApplyWorld) {
            base_force = mCP.mTransDiffVector * jnt_info[jnt_no].mass * jnt_info[jnt_no].spring_coef;
        }
        f32 len = (org_pos - core_pos).length();
        f32 regist_pow = len / max_dist;
        base_force *= 1.0f - regist_pow;
        force = (org_pos - jw[jnt_no].mPos) * (1.0f - jnt_info[jnt_no].soft_coef) * (1.0f - regist_pow);
        force += base_force + gravity;
        jw[jnt_no].mForce = force + jw[jnt_no].mExForce;
    }
}

__attribute__((weak)) void uCnsChain::applyColliderCollision(u32 chain_no) {
    DDON_STUB("uCnsChain::applyColliderCollision")
    /* stub */
}

__attribute__((weak)) void uCnsChain::applyChainCollision(u32 chain_no) {
    DDON_STUB("uCnsChain::applyChainCollision")
    /* stub */
}

__attribute__((weak)) void uCnsChain::applyScrCollision(u32 chain_no) {
    DDON_STUB("uCnsChain::applyScrCollision")
    /* stub */
}

void uCnsChain::setPri(u32 pri) {
    mPri = pri;
}

void uCnsChain::update() {
    if (mpModel == nullptr) {
        return;
    }
    for (u32 i = 0; i < mCnsNum; i++) {
        mppCnsChildlen[i]->setConstraint(&mpModel->mJoint[mppCnsChildlen[i]->mIndex]);
    }
}

void uCnsChain::remove() {
    if (mppCnsChildlen == nullptr) {
        return;
    }
    for (u32 i = 0; i < mCnsNum; i++) {
        mppCnsChildlen[i]->removeConstraint();
    }
}

__attribute__((weak)) void uCnsChain::adjustCall(u32 idx, u32 attr) {
    DDON_STUB("uCnsChain::adjustCall")
    /* stub */
}

void uCnsChain::chain() {
    if (mForcedInvalid) {
        return;
    }
    if (mpModel == nullptr || mpChain == nullptr) {
        return;
    }
    updateJoint();
    mCP.mTransDiffVector = mpModel->getWorldPos();
    mCP.mTransDiffVector -= mCP.mOldWorldPos;
    MtQuaternion q = mpModel->getQuat();
    mCP.mRotMat.setRotateQuaternion(q);
    mHitCollisionID = -1;
    if (mCP.mStabilizeCtr != 0) {
        stabilize(mCP.mStabilizeCtr);
        mCP.mStabilizeCtr = 0;
    }
    f32 delta = 2.0f;
    delta = delta < getDeltaTime() ? delta : getDeltaTime();
    mCP.mBaseDelta = delta * mCP.mTimeScale;
    mCP.mSolveDelta = mCP.mBaseDelta / mCP.mSolve;
    setCollisionDelta();
    callChainMove();
    update2FinalCollision();
    mCP.mOldWorldPos = mpModel->getWorldPos();
}

const MtDTI& uCnsChain::getDTI() const {
    return uCnsChain::DTI;
}

cResource* uCnsChain::getResource() {
    return nullptr;
}

uModel* uCnsChain::getModel() {
    return mpModel;
}

void uCnsChain::setModel(uModel* pModel) {
    if (pModel == mpModel) {
        return;
    }
    mpModelOld = mpModel;
    this->uConstraint::setModel(pModel);
    if (pModel == nullptr) {
        return;
    }
    if (mpModel == mpModelOld) {
        return;
    }
    setupJointBuff(mpModel);
    setupJointWork();
}

const MtDTI& uCnsChain::cCnsChild::getDTI() const {
    return uCnsChain::cCnsChild::DTI;
}

u32 uCnsChain::cCnsChild::getDependentJointNum() {
    return mpChain->mDependJointNum;
}

uModel::Joint* uCnsChain::cCnsChild::getDependentJoint(u32 idx) {
    return &mpChain->mpModel->mJoint[mpChain->mpDependJoints[idx]];
}

void uCnsChain::cCnsChild::adjust(uModel::Joint* pjnt, uModel* pmod) {
    mpChain->adjustCall(mIndex, mAttr);
}

cResource* uCnsChain::cCnsChild::getResource() {
    return nullptr;
}

inline void* uCnsChain::cCnsChild::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uCnsChain::cCnsChild::DTI.::MtDTI::getID());
}

