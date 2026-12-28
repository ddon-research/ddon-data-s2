// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <ymath.h>
#include "uChain.h"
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
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtRandom.h"
#include "cCoprocessor.h"
#include "cDraw.h"
#include "cResource.h"
#include "cpChain.h"
#include "nCollisionNode.h"
#include "nJointAnimator.h"
#include "rChain.h"
#include "sCollision.h"
#include "uJointAnimator.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uChain::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uChain::MyDTI uChain::DTI("uChain", &::uJointAnimator::DTI, 4880ul, 0u, 0u);

MtObject* uChain::MyDTI::newInstance() const {
    return new (16u) uChain;
}

void uChain::usage() {
}

uChain::uChain() {
    mpTargetModelOld = nullptr;
    mpTargetModel = nullptr;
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
    mSbcType = sCollision::TYPE_ALL;
    mSbcFilter = sCollision::FILTER_ALL;
    mColliderType = sCollision::TYPE_DEFAULT;
    mColliderFilter = sCollision::FILTER_ALL;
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
}

uChain::~uChain() {
    setChainResource(nullptr);
    setColResource(nullptr);
    if (mpColliderNode != nullptr) {
        delete mpColliderNode;
        mpColliderNode = nullptr;
    }
}

void uChain::setChainResource(rChain* pResource) {
    if (mpChain != nullptr) {
        mpChain->release();
        mpChain = nullptr;
        for (u32 i = 0; i < mCP.mChainInfoNum; i++) {
            if (mpJointWork[i] != nullptr) {
                delete[] mpJointWork[i];
                mpJointWork[i] = nullptr;
            }
        }
        uChain::getAllocator()->memFree(mpJointWork);
        mpJointWork = nullptr;
        mCP.mChainInfoNum = 0;
    }
    mpChain = pResource;
    if (mpChain != nullptr) {
        mpChain->addRef();
        mCP.mChainInfoNum = mpChain->getChainInfoNum();
        mpJointWork = static_cast<nChain::JointWork**>(uChain::getAllocator()->memAlloc(sizeof(nChain::JointWork*) * mCP.mChainInfoNum, 16));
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

void uChain::setColResource(rChainCol* pResource) {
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

void uChain::reset() {
    if (mForcedInvalid) {
        return;
    }
    if (mpTargetModel == nullptr) {
        return;
    }
    if ((mpTargetModel->getModelStatus() & uModel::S_JOINT_READY) == 0) {
        return;
    }
    setupJointBuff(mpTargetModel);
    setupJointWork();
    uJointAnimator::moveAfter();
    mCP.mTransDiffVector = MtVector3::Zero;
    MtQuaternion q = mpTargetModel->getQuat();
    mCP.mRotMat.setRotateQuaternion(q);
    mHitCollisionID = -1;
    mCP.mOldWorldPos = mpTargetModel->getWorldPos();
    if (mpColModel == nullptr) {
        return;
    }
    if ((mpColModel->getModelStatus() & uModel::S_JOINT_READY) == 0) {
        return;
    }
    setupCollisionWork();
}

__attribute__((weak)) void uChain::setupCollisionWork() {
    DDON_STUB("uChain::setupCollisionWork")
    /* stub */
}

void uChain::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uJointAnimator::applyWorldOffset(offset, MtVector3::Zero);
    mCP.mOldWorldPos = mpTargetModel->getWorldPos();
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

void uChain::createProperty(MtPropertyList& s) {
    this->uJointAnimator::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedInvalid", &mForcedInvalid, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTargetModel", reinterpret_cast<MtObject* *>(&mpTargetModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mGravity", &mCP.mGravity, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mSpeedDump", &mCP.mSpeedDump, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpChain", "resource", reinterpret_cast<MT_MFUNC>(&::uChain::getChainResource), reinterpret_cast<MT_MFUNC>(&::uChain::setChainResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mChainInfoNum", &mCP.mChainInfoNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Restart", static_cast<MT_MFUNC>(&::uChain::reset), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Stabilize", static_cast<MT_MFUNC32>(&::uChain::stabilize), 0u, 64u);
    s << MtProperty(static_cast<MtObject*>(this), "StabilizeForDemo", static_cast<MT_MFUNC32>(&::uChain::stabilizeForDemo), 0u, 16u);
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
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mColliderCollision", reinterpret_cast<MT_MFUNC>(&::uChain::getColliderCollision), reinterpret_cast<MT_MFUNC>(&::uChain::setColliderCollision), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpColliderNode", reinterpret_cast<MtObject* *>(&mpColliderNode), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderFilter", &mColliderFilter, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColliderType", &mColliderType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpColModel", reinterpret_cast<MtObject* *>(&mpColModel), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCollision", "resource", reinterpret_cast<MT_MFUNC>(&::uChain::getColResource), reinterpret_cast<MT_MFUNC>(&::uChain::setColResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCP.mColInfoNum", &mCP.mColInfoNum, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mChainJob", static_cast<MtObject*>(&mChainJob), 0u, 0u);
}

static auto ddon_emit_0x01b5d840 __attribute__((used)) = &uChain::getChainResource;

void uChain::stabilize(u32 wait_cnt) {
    if (mForcedInvalid) {
        return;
    }
    if (!updateStatus()) {
        return;
    }
    uJointAnimator::moveAfter();
    mCP.mTransDiffVector = mpTargetModel->getWorldPos();
    mCP.mTransDiffVector -= mCP.mOldWorldPos;
    MtQuaternion q = mpTargetModel->getQuat();
    mCP.mRotMat.setRotateQuaternion(q);
    mHitCollisionID = -1;
    for (u32 i = 0; i < wait_cnt; i++) {
        mCP.mBaseDelta = mCP.mSolveDelta = 1.0f;
        setCollisionDelta();
        callChainMove();
        update2FinalCollision();
    }
    writeBackWMat();
    mCP.mOldWorldPos = mpTargetModel->getWorldPos();
}

void uChain::stabilizeForDemo(u32 wait_cnt) {
    mCP.mStabilizeCtr = wait_cnt;
}

static auto ddon_emit_0x01b5d850 __attribute__((used)) = &uChain::getColliderCollision;

void uChain::setColliderCollision(bool flag) {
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

static auto ddon_emit_0x01b5d950 __attribute__((used)) = &uChain::getColResource;

MtUI* uChain::createUI(MtProperty& prop) {
    return this->uJointAnimator::createUI(prop);
}

bool uChain::updateStatus() {
    bool b9_0;
    if (mForcedInvalid) {
        b9_0 = false;
    } else {
        rChain* v0_1 = mpChain;
        if (v0_1 == nullptr) {
            goto region_e720c1;
        } else {
            if (v0_1->mTimeStamp == mChainTimeStamp) {
                if ((v0_1->mState & 34u) == 0) {
                    goto region_e720c1;
                }
            }
        }
        setChainResource(v0_1);
        region_e720c1:;
        rChainCol* v2_3 = mpCollision;
        if (v2_3 != nullptr) {
            if (v2_3->mTimeStamp == mColTimeStamp) {
                if ((v2_3->mState & 34u) == 0) {
                    goto region_e720e9;
                }
            }
        } else {
            goto region_e720e9;
        }
        setColResource(v2_3);
        region_e720e9:;
        uModel* v4_0;
        if (mpTargetModel == nullptr) {
            v4_0 = nullptr;
        } else {
            if ((mpTargetModel->mBeFlag - 1u) <= 1u) {
                v4_0 = mpTargetModel;
            } else {
                mpTargetModel = nullptr;
                v4_0 = nullptr;
            }
        }
        uModel* v5_0;
        if (v4_0 == mpTargetModelOld) {
            v5_0 = v4_0;
        } else {
            reset();
            mpTargetModelOld = mpTargetModel;
            v5_0 = mpTargetModel;
        }
        if (mpCollision == nullptr) {
            mStaticColEnable = false;
        }
        uModel* v7_2;
        if (mpColModel == nullptr) {
            v7_2 = nullptr;
        } else {
            if ((mpColModel->mBeFlag - 1u) <= 1u) {
                v7_2 = mpColModel;
            } else {
                mpColModel = nullptr;
                v7_2 = nullptr;
            }
        }
        uModel* v8_0;
        if (v7_2 == mpColModelOld) {
            v8_0 = v5_0;
        } else {
            reset();
            mpColModelOld = mpColModel;
            v8_0 = mpTargetModel;
        }
        if (v8_0 != nullptr) {
            if (mpChain != nullptr) {
                b9_0 = static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(v8_0) + 4592)) & 1);
            } else {
                b9_0 = false;
            }
        } else {
            b9_0 = false;
        }
    }
    return b9_0;
}

__attribute__((weak)) void uChain::setupJointWork() {
    DDON_STUB("uChain::setupJointWork")
    /* stub */
}

void uChain::updateBoundingAABB() {
    if (!mScrCollision && !mColliderCollision) {
        return;
    }
    MtVector3 max_v(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    MtVector3 min_v(FLT_MAX, FLT_MAX, FLT_MAX);
    for (u32 chain_no = 0; chain_no < mCP.mChainInfoNum; chain_no++) {
        nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
        nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
        nChain::JointWork* jw = mpJointWork[chain_no];
        for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
            MtVector3 pos_max = jw[jnt_no].mPos + MtVector3(jnt_info[jnt_no].col_radius, jnt_info[jnt_no].col_radius, jnt_info[jnt_no].col_radius);
            MtVector3 pos_min = jw[jnt_no].mPos - MtVector3(jnt_info[jnt_no].col_radius, jnt_info[jnt_no].col_radius, jnt_info[jnt_no].col_radius);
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
        sCollision::mpInstance->correctTraverse(mBoundingAABB, mPreTraverseInfo, param);
    }
}

void uChain::update2FinalCollision() {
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

void uChain::draw(cDraw* pdraw) {
}

__attribute__((weak)) void uChain::setCollisionDelta() {
    DDON_STUB("uChain::setCollisionDelta")
    /* stub */
}

void uChain::move() {
    if (mForcedInvalid) {
        return;
    }
    updateBoundingAABB();
    if (!mColliderCollision) {
        return;
    }
    mIntersectedColliderNum = 0;
    (sCollision::mpInstance)->mCollider.sCollision::Collider::entryNode(mpColliderNode, mColliderType);
    (sCollision::mpInstance)->mCollider.sCollision::Collider::enumContact(mpColliderNode, mColliderType, static_cast<MtObject*>(this), reinterpret_cast<sCollision::OBJ_FUNC>(&::uChain::colliderContactCallback), 0u, 0u);
}

void uChain::colliderContactCallback(sCollision::CALLBACK_MODE mode, sCollision::Node* pThisNode, sCollision::Node* pNode, MtContact* pContact, u32 param, sCollision::TriangleInfo* pTriInfo, u32 HitGeomThisID, u32 HitGeomID, bool Hited) {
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

void uChain::moveAfter() {
    if (mForcedInvalid) {
        return;
    }
    if (!updateStatus()) {
        return;
    }
    uJointAnimator::moveAfter();
    mCP.mTransDiffVector = mpTargetModel->getWorldPos();
    mCP.mTransDiffVector -= mCP.mOldWorldPos;
    MtQuaternion q = mpTargetModel->getQuat();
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
    writeBackWMat();
    update2FinalCollision();
    mCP.mOldWorldPos = mpTargetModel->getWorldPos();
}

void uChain::callChainMove() {
    u32 chain_no = 0;
    if (mCP.mChainInfoNum != 0) {
        do {
            chainMove(chain_no);
            chain_no += 1u;
        } while (chain_no < mCP.mChainInfoNum);
    }
}

__attribute__((weak)) void uChain::chainMove(u32 chain_no) {
    DDON_STUB("uChain::chainMove")
    /* stub */
}

__attribute__((weak)) void uChain::updateCollision() {
    DDON_STUB("uChain::updateCollision")
    /* stub */
}

__attribute__((weak)) void uChain::restrictAngle(u32 chain_no) {
    DDON_STUB("uChain::restrictAngle")
    /* stub */
}

__attribute__((weak)) void uChain::updateWorldMatrix(u32 chain_no) {
    DDON_STUB("uChain::updateWorldMatrix")
    /* stub */
}

void uChain::applySpringChainType(u32 chain_no) {
    nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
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

void uChain::applySpringShakeType(u32 chain_no) {
    nChain::ChainInfo* chain_info = mpChain->getChainInfo(chain_no);
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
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

__attribute__((weak)) void uChain::applyColliderCollision(u32 chain_no) {
    DDON_STUB("uChain::applyColliderCollision")
    /* stub */
}

__attribute__((weak)) void uChain::applyChainCollision(u32 chain_no) {
    DDON_STUB("uChain::applyChainCollision")
    /* stub */
}

__attribute__((weak)) void uChain::applyScrCollision(u32 chain_no) {
    DDON_STUB("uChain::applyScrCollision")
    /* stub */
}

void uChain::writeBackWMat() {
    if (!mAvailable) {
        return;
    }
    uModel::Joint* jnt;
    nChain::ChainInfo* chain_info = mpChain->getChainInfo(0);
    u32 jointNo;
    for (u32 chain_no = 0; chain_no < mCP.mChainInfoNum; chain_no++) {
        nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
        for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
                        jointNo = mpJointNoTag[jnt_info[jnt_no].ref_joint_no];
            jnt = &mpTargetModel->mJoint[jointNo];
            const MtMatrix& wmat = mpWBBuff[jointNo].joint_wmat;
            jnt->mWmat = wmat;
        }
        chain_info++;
    }
}

const MtDTI& uChain::getDTI() const {
    return uChain::DTI;
}

