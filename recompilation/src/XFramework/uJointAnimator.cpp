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

const MtDTI& uJointAnimator::getDTI() const {
    return uJointAnimator::DTI;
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

__attribute__((weak)) void uJointAnimator::moveAfter() {
    DDON_STUB("uJointAnimator::moveAfter")
    /* stub */
}

MtUI* uJointAnimator::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uJointAnimator::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendRatio", &mBlendRatio, 0u, 0u);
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

__attribute__((weak)) void uJointAnimator::setupJointBuff(uModel* ref_model) {
    DDON_STUB("uJointAnimator::setupJointBuff")
    /* stub */
}

__attribute__((weak)) void uJointAnimator::blendRotationByWMat() {
    DDON_STUB("uJointAnimator::blendRotationByWMat")
    /* stub */
}

__attribute__((weak)) void uJointAnimator::blendRotationByQuat() {
    DDON_STUB("uJointAnimator::blendRotationByQuat")
    /* stub */
}

void uJointAnimator::writeBackWMat() {
    // Approximate from the ELF
    if (mAvailable) {
        u32 v0_0 = mJointNum;
        if (v0_0 != 0) {
            nJointAnimator::JA_JOINT_BUFF* p0_1 = mpWBBuff;
            uModel::Joint* p0_2 = mpTargetModel->mJoint;
            for (unsigned int i0_3 = 0;;) {
                p0_2->mWmat.m[0].x = p0_1->joint_wmat.m[0].x;
                p0_2->mWmat.m[0].y = p0_1->joint_wmat.m[0].y;
                p0_2->mWmat.m[0].z = p0_1->joint_wmat.m[0].z;
                p0_2->mWmat.m[0].w = p0_1->joint_wmat.m[0].w;
                p0_2->mWmat.m[1] = p0_1->joint_wmat.m[1];
                p0_2->mWmat.m[2] = p0_1->joint_wmat.m[2];
                p0_2->mWmat.m[3] = p0_1->joint_wmat.m[3];
                if ((i0_3 + 1u) < v0_0) {
                    p0_1 += 1;
                    p0_2 += 1;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

inline uJointAnimator::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uJointAnimator::MyDTI uJointAnimator::DTI("uJointAnimator", &::cUnit::DTI, 152ul, 0u, 1u);

MtObject* uJointAnimator::MyDTI::newInstance() const {
    return nullptr;
}

