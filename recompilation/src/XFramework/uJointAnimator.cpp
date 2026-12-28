// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <ymath.h>
#include "uJointAnimator.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cUnit.h"
#include "nJointAnimator.h"
#include "uModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uJointAnimator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uJointAnimator::MyDTI uJointAnimator::DTI("uJointAnimator", &::cUnit::DTI, 152ul, 0u, 1u);

MtObject* uJointAnimator::MyDTI::newInstance() const {
    return nullptr;
}

uJointAnimator::uJointAnimator() {
    mpTargetModelOld = nullptr;
    mpTargetModel = nullptr;
    mJointNum = 0;
    mpWBBuff = nullptr;
    mpCloneBuff = nullptr;
    mpJointInvBaseMatrix = nullptr;
    mpJointBaseMatrix = nullptr;
    mpJointNoTag = nullptr;
    mBlendRatio = 1.0f;
    mAvailable = false;
    mForcedInvalid = false;
}

uJointAnimator::~uJointAnimator() {
    releaseBuffer();
}

void uJointAnimator::releaseBuffer() {
    if (mpCloneBuff != nullptr) {
        MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memFree(static_cast<void*>(mpCloneBuff));
        mpCloneBuff = nullptr;
    }
    if (mpWBBuff != nullptr) {
        MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memFree(static_cast<void*>(mpWBBuff));
        mpWBBuff = nullptr;
    }
    if (mpJointBaseMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memFree(static_cast<void*>(mpJointBaseMatrix));
        mpJointBaseMatrix = nullptr;
    }
    if (mpJointInvBaseMatrix != nullptr) {
        MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memFree(static_cast<void*>(mpJointInvBaseMatrix));
        mpJointInvBaseMatrix = nullptr;
    }
    if (mpJointNoTag == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memFree(static_cast<void*>(mpJointNoTag));
    mpJointNoTag = nullptr;
}

void uJointAnimator::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    if (mpTargetModel == nullptr) {
        return;
    }
    for (u32 i = 0; i < mJointNum; i++) {
        mpCloneBuff[i].joint_wmat.m[3] += MtVector4(offset, 0.0f);
        mpWBBuff[i].joint_wmat.m[3] += MtVector4(offset, 0.0f);
        mpCloneBuff[i].joint_trans += offset;
        mpWBBuff[i].joint_trans += offset;
    }
}

void uJointAnimator::moveAfter() {
    mAvailable = false;
    if (mForcedInvalid) {
        return;
    }
    if (mpTargetModel == nullptr) {
        return;
    }
    u32 attr = 0;
    bool scale_calc = true;
    for (u32 i = 0; i < mpTargetModel->getBlendNum(); i++) {
        uModel::Motion* mot = mpTargetModel->getMotion(static_cast<MOT_TYPE>(i));
        attr |= mot->getAttr();
    }
    if (attr & 0x40) {
        scale_calc = false;
    }
    if (mpTargetModel->isEnable()) {
        for (u32 i = 0; i < mJointNum; i++) {
            uModel::Joint* jnt = mpTargetModel->getJointFromIndex(i);
            mpWBBuff[i].joint_wmat = jnt->getWorldMat();
            mpCloneBuff[i].joint_wmat = mpWBBuff[i].joint_wmat;
            if (scale_calc) {
                mpCloneBuff[i].joint_scale = MtVector3::One;
            } else {
                f32 x = sqrtf(mpCloneBuff[i].joint_wmat.m[0].x * mpCloneBuff[i].joint_wmat.m[0].x +
                              mpCloneBuff[i].joint_wmat.m[0].y * mpCloneBuff[i].joint_wmat.m[0].y +
                              mpCloneBuff[i].joint_wmat.m[0].z * mpCloneBuff[i].joint_wmat.m[0].z +
                              mpCloneBuff[i].joint_wmat.m[0].w * mpCloneBuff[i].joint_wmat.m[0].w);
                f32 y = sqrtf(mpCloneBuff[i].joint_wmat.m[1].x * mpCloneBuff[i].joint_wmat.m[1].x +
                              mpCloneBuff[i].joint_wmat.m[1].y * mpCloneBuff[i].joint_wmat.m[1].y +
                              mpCloneBuff[i].joint_wmat.m[1].z * mpCloneBuff[i].joint_wmat.m[1].z +
                              mpCloneBuff[i].joint_wmat.m[1].w * mpCloneBuff[i].joint_wmat.m[1].w);
                f32 z = sqrtf(mpCloneBuff[i].joint_wmat.m[2].x * mpCloneBuff[i].joint_wmat.m[2].x +
                              mpCloneBuff[i].joint_wmat.m[2].y * mpCloneBuff[i].joint_wmat.m[2].y +
                              mpCloneBuff[i].joint_wmat.m[2].z * mpCloneBuff[i].joint_wmat.m[2].z +
                              mpCloneBuff[i].joint_wmat.m[2].w * mpCloneBuff[i].joint_wmat.m[2].w);
                mpCloneBuff[i].joint_scale = MtVector3(x, y, z);
            }
            mpCloneBuff[i].joint_quat = jnt->getQuat();
            mpCloneBuff[i].joint_trans = jnt->getWorldPos();
        }
        mAvailable = true;
    }
}

MtUI* uJointAnimator::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uJointAnimator::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendRatio", &mBlendRatio, 0u, 0u);
}

void uJointAnimator::setupJointBuff(uModel* ref_model) {
    mpTargetModel = ref_model;
    releaseBuffer();
    if (!ref_model) {
        mJointNum = 0;
        return;
    }
    
    mJointNum = ref_model->mJointNum;
    mpCloneBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memAlloc(sizeof(nJointAnimator::JA_JOINT_BUFF) * mJointNum, 16));
    mpWBBuff = static_cast<nJointAnimator::JA_JOINT_BUFF*>(MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memAlloc(sizeof(nJointAnimator::JA_JOINT_BUFF) * mJointNum, 16));
    mpJointBaseMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memAlloc(sizeof(MtMatrix) * mJointNum, 16));
    mpJointInvBaseMatrix = static_cast<MtMatrix*>(MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memAlloc(sizeof(MtMatrix) * mJointNum, 16));
    mpJointNoTag = static_cast<u8*>(MtMemoryAllocator::getAllocator(uJointAnimator::DTI)->memAlloc(256, 16));
    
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

void uJointAnimator::blendRotationByWMat() {
    if (mAvailable) {
        MtMatrix rot;
        for (u32 i = 0; i < mJointNum; i++) {
            MtMatrix isc_mtx;
            isc_mtx.setScale(mpCloneBuff[i].joint_scale);
            rot = isc_mtx * mpJointInvBaseMatrix[i] * mpWBBuff[i].joint_wmat;
            mpWBBuff[i].joint_quat.setRotationMatrix(rot);
        }
        blendRotationByQuat();
    }
}

void uJointAnimator::blendRotationByQuat() {
    if (!mAvailable) {
        return;
    }
    MtQuaternion qt;
    MtMatrix rot;
    for (u32 i = 0; i < mJointNum; ++i) {
        qt = MtQuaternion::slerp(mpWBBuff[i].joint_quat, MtQuaternion::Identity, mBlendRatio);
        mpWBBuff[i].joint_quat = qt * mpCloneBuff[i].joint_quat;
        rot.setRotateQuaternion(qt);
        mpWBBuff[i].joint_wmat.setMulMatrix(mpCloneBuff[i].joint_wmat, rot);
    }
}

void uJointAnimator::writeBackWMat() {
    if (mAvailable) {
        uModel::Joint* jnt;
        for (u32 i = 0; i < mJointNum; i++) {
            jnt = mpTargetModel->getJointFromIndex(i);
            jnt->mWmat = mpWBBuff[i].joint_wmat;
        }
    }
}

const MtDTI& uJointAnimator::getDTI() const {
    return uJointAnimator::DTI;
}

