// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
#include <math.h>
#include <ymath.h>
#include "cpChain.h"
#include "../MT/MtCollision.h"
#include "../MT/MtGeomAABB.h"
#include "../MT/MtGeomCapsule.h"
#include "../MT/MtGeomSphere.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtRandom.h"
#include "cCoprocessor.h"
#include "cDma.h"
#include "nJointAnimator.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cpChain::initialize() {
    mpGeomConvex = nullptr;
}

void cpChain::update() {
    switch (mPhase) {
        case 0:
        {
            mpCP = static_cast<nChain::chainParam*>(getJITBuffer(0u));
            mpChainInfo = static_cast<nChain::ChainInfo*>(getJITBuffer(1u));
            mpJointNoTag = static_cast<u8*>(getJITBuffer(2u));
            mpJointWork = static_cast<nChain::JointWork*>(getJITBuffer(5u));
            getLazyPointer(0u);
            mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(0u));
            if (mpChainInfo->chain_type == 2) {
                applySpringShakeType();
            } else {
                if (mpChainInfo->chain_type == 1) {
                    applySpringChainType();
                }
            }
            break;
        }
        case 1:
        {
            mpCP = static_cast<nChain::chainParam*>(getJITBuffer(0u));
            mpChainInfo = static_cast<nChain::ChainInfo*>(getJITBuffer(1u));
            mpColInfo = static_cast<nChain::ColInfo*>(getJITBuffer(3u));
            mpCollisionWork = static_cast<nChain::CollisionWork*>(getJITBuffer(4u));
            mpJointWork = static_cast<nChain::JointWork*>(getJITBuffer(5u));
            getCollisionGeom();
            applyChainCollision();
            break;
        }
        case 2:
        {
            mpCP = static_cast<nChain::chainParam*>(getJITBuffer(0u));
            mpChainInfo = static_cast<nChain::ChainInfo*>(getJITBuffer(1u));
            mpJointNoTag = static_cast<u8*>(getJITBuffer(2u));
            mpJointWork = static_cast<nChain::JointWork*>(getJITBuffer(5u));
            getLazyPointer(0u);
            mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(0u));
            restrictAngle();
            break;
        }
        case 3:
        {
            mpCP = static_cast<nChain::chainParam*>(getJITBuffer(0u));
            mpChainInfo = static_cast<nChain::ChainInfo*>(getJITBuffer(1u));
            mpJointNoTag = static_cast<u8*>(getJITBuffer(2u));
            mpJointWork = static_cast<nChain::JointWork*>(getJITBuffer(5u));
            getLazyPointer(0u);
            mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(0u));
            getLazyPointer(1u);
            mpWBBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(1u));
            updateWorldMatrix();
            putLazyPointer(1u);
            break;
        }
        case 4:
        {
            mpCP = static_cast<nChain::chainParam*>(getJITBuffer(0u));
            mpChainInfo = static_cast<nChain::ChainInfo*>(getJITBuffer(1u));
            mpJointNoTag = static_cast<u8*>(getJITBuffer(2u));
            mpColInfo = static_cast<nChain::ColInfo*>(getJITBuffer(3u));
            mpCollisionWork = static_cast<nChain::CollisionWork*>(getJITBuffer(4u));
            mpJointWork = static_cast<nChain::JointWork*>(getJITBuffer(5u));
            getLazyPointer(0u);
            mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(0u));
            getLazyPointer(1u);
            mpWBBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(waitGetLazyPointer(1u));
            getCollisionGeom();
            allUpdate();
            putLazyPointer(1u);
            break;
        }
        default:
        {
            break;
        }
    }
}

void cpChain::finalize() {
    switch (mPhase) {
    case 1:
        if (mpGeomConvex) {
            for (u32 i = 0; i < mpCP->mColInfoNum; i++) {
                MtMemory::getAllocator(1)->memFree(mpGeomConvex[i]);
            }
            MtMemory::getAllocator(1)->memFree(mpGeomConvex);
        }
        break;
    case 3:
        waitPutLazyPointer(1);
        freeLazyPointer(1);
        break;
    case 4:
        if (mpGeomConvex) {
            for (u32 i = 0; i < mpCP->mColInfoNum; i++) {
                MtMemory::getAllocator(1)->memFree(mpGeomConvex[i]);
            }
            MtMemory::getAllocator(1)->memFree(mpGeomConvex);
        }
        waitPutLazyPointer(1);
        freeLazyPointer(1);
        break;
    }
}

__attribute__((weak)) void cpChain::allUpdate() {
    DDON_STUB("cpChain::allUpdate")
    /* stub */
}

void cpChain::applySpringChainType() {
    nChain::ChainInfo* chain_info = mpChainInfo;
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
    nChain::JointWork* jw = mpJointWork;
    for (u32 jnt_no = 0; jnt_no < chain_info->joint_info_num; jnt_no++) {
        if (jnt_info[jnt_no].attr & nChain::JointInfo::JOINT_ATTR_CONSTRAINT) {
            continue;
        }
        MtVector3 gravity(0.0f, -(mpCP->mGravity * jnt_info[jnt_no].mass * chain_info->grav_scaler), 0.0f);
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
                if (mpCP->mLooseRange > FLT_EPSILON) {
                    if (fabsf(length) < mpCP->mLooseRange * jw[jnt_no].mLength[node]) {
                        length = 0.0f;
                    } else if (length > 0.0f) {
                        length -= mpCP->mLooseRange * jw[jnt_no].mLength[node];
                    } else {
                        length += mpCP->mLooseRange * jw[jnt_no].mLength[node];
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
                force += bend_regist_force * (jnt_info[jnt_no].bend_regist * mpCP->mBendRegistRatio);
            }
            MtVector3 diff_spd = jw[jnt_no].mSpeed - pair_jw->mSpeed;
            diff_spd *= jnt_info[jnt_no].dumping_coef;
            force -= diff_spd;
        }
        jw[jnt_no].mForce = force + jw[jnt_no].mExForce;
    }
}

void cpChain::applySpringShakeType() {
    nChain::ChainInfo* chain_info = mpChainInfo;
    nChain::JointInfo* jnt_info = reinterpret_cast<nChain::JointInfo*>(reinterpret_cast<uintptr_t>(chain_info) + chain_info->joint_info_offset);
    nChain::JointWork* jw = mpJointWork;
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
        MtVector3 gravity(0.0f, -(mpCP->mGravity * jnt_info[jnt_no].mass * chain_info->grav_scaler), 0.0f);
        MtVector3 base_force = MtVector3::Zero;
        MtVector3 force;
        MtVector3 org_pos = mpCloneBuff[mpJointNoTag[jnt_info[jnt_no].ref_joint_no]].joint_wmat.pos();
        if (mpCP->mTransApplyWorld) {
            base_force = mpCP->mTransDiffVector * jnt_info[jnt_no].mass * jnt_info[jnt_no].spring_coef;
        }
        f32 len = (org_pos - core_pos).length();
        f32 regist_pow = len / max_dist;
        base_force *= 1.0f - regist_pow;
        force = (org_pos - jw[jnt_no].mPos) * (1.0f - jnt_info[jnt_no].soft_coef) * (1.0f - regist_pow);
        force += base_force + gravity;
        jw[jnt_no].mForce = force + jw[jnt_no].mExForce;
    }
}

__attribute__((weak)) void cpChain::restrictAngle() {
    DDON_STUB("cpChain::restrictAngle")
    /* stub */
}

__attribute__((weak)) void cpChain::updateCollision() {
    DDON_STUB("cpChain::updateCollision")
    /* stub */
}

__attribute__((weak)) void cpChain::applyChainCollision() {
    DDON_STUB("cpChain::applyChainCollision")
    /* stub */
}

__attribute__((weak)) void cpChain::updateWorldMatrix() {
    DDON_STUB("cpChain::updateWorldMatrix")
    /* stub */
}

__attribute__((weak)) void cpChain::getCollisionGeom() {
    DDON_STUB("cpChain::getCollisionGeom")
    /* stub */
}

