// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "nMotion.h"
#include "rModel.h"
#include "uBaseModel.h"
#include "uConstraint.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uModel::updateLocalMatrix() {
    this->uCoord::updateLocalMatrix();
    if (mCalcBuiltInIKReq) {
        calcBuiltInIK();
    }
    interpolateMotion();
}

void uModel::updateWorldMatrix() {
    this->uBaseModel::updateWorldMatrix();
    updateJointWorldMatrix(mJointDepthTable, mJointNum, 0u);
    if (((mBeFlag & 7u) != 2) || ((mUnitAttr & 18u) != 18)) {
        mMotionBlurSetup = 2;
    }
    if (mpModel != nullptr) {
        mModelStatus = mModelStatus | 1u;
    }
    updateBoundary();
}

void uModel::updateWorldMatrixEx(u32 flag) {
    this->uBaseModel::updateWorldMatrix();
    if ((flag & 4u) != 0) {
        return;
    }
    updateJointWorldMatrix(mJointDepthTable, mJointNum, flag);
    if (((mBeFlag & 7u) != 2) || ((mUnitAttr & 18u) != 18)) {
        mMotionBlurSetup = 2;
    }
    if (mpModel != nullptr) {
        mModelStatus = mModelStatus | 1u;
    }
    if ((flag & 1u) == 0) {
        updateBoundary();
    }
}

__attribute__((weak)) void uModel::updateJointWorldMatrix(const u8* jointTable, const u32 jointNum, const u32 updateWorldMode) {
    DDON_STUB("uModel::updateJointWorldMatrix")
    /* stub */
}

void uModel::calcJointDepth() {
    const u32 JntNum = mJointNum;
    u32 Depth = 0;
    Joint* pJnt;
    Joint* pJnt2;
    for (u32 i = 0; i < JntNum; i++) {
        pJnt = &mJoint[i];
        pJnt2 = pJnt;
        Depth = 0;
        while (pJnt2->mParentIndex != 0xff) {
            Depth++;
            pJnt2 = &mJoint[pJnt2->mParentIndex];
        }
        pJnt->mDepth = Depth;
        pJnt->mPreUpdate = 0;
    }
    for (u32 i = 0; i < JntNum; i++) {
        if (mJoint[i].mpConstraint != nullptr) {
            setPreUpdate(&mJoint[i]);
        }
    }
    sortJointByDepth();
}

void uModel::calcJointDependency() {
    const u32 JntNum = mJointNum;
    Joint* pJnt;
    for (u32 i = 0; i < JntNum; i++) {
        pJnt = &mJoint[i];
        pJnt->mPreUpdate = 0;
        pJnt->mDepth = 0xffffffff;
        pJnt->mCalcFlag = 0;
    }
    for (u32 i = 0; i < JntNum; i++) {
        calcJointDependDepth(&mJoint[i]);
    }
    sortJointByDepth();
}

void uModel::initJointLocalMatrix() {
    // Approximate from the ELF
    if ((mMotionCalcFlag & 0x10000000u) != 0) {
        u32 v0_0 = mJointNum;
        if (v0_0 != 0) {
            Joint* p0_1 = mJoint;
            for (unsigned int i0_2 = 0;;) {
                p0_1->mTrans.x = MtVector3::Zero.x;
                p0_1->mTrans.y = MtVector3::Zero.y;
                p0_1->mTrans.z = MtVector3::Zero.z;
                p0_1->mTrans.pad_ = 0.0f;
                p0_1->mQuat = MtQuaternion::Identity;
                p0_1->mScale.x = MtVector3::One.x;
                p0_1->mScale.y = MtVector3::One.y;
                p0_1->mScale.z = MtVector3::One.z;
                p0_1->mScale.pad_ = 0.0f;
                if ((i0_2 + 1u) < v0_0) {
                    p0_1 += 1;
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
    } else {
        if (mJointNum != 0) {
            const MtMatrix* pLMat = mpModel->mLmat;
            for (unsigned int i2_8 = 0;;) {
                Joint* t0 = mJoint;
                t0[i2_8].mTrans.x = t0[i2_8].mOffset.x;
                t0[i2_8].mTrans.y = t0[i2_8].mOffset.y;
                t0[i2_8].mTrans.z = t0[i2_8].mOffset.z;
                t0[i2_8].mTrans.pad_ = 0.0f;
                t0[i2_8].mQuat.setRotationMatrix(mpModel->mLmat[i2_8]);
                t0[i2_8].mScale.x = MtVector3::One.x;
                t0[i2_8].mScale.y = MtVector3::One.y;
                t0[i2_8].mScale.z = MtVector3::One.z;
                t0[i2_8].mScale.pad_ = 0.0f;
                if ((i2_8 + 1u) < mJointNum) {
                    i2_8 += 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void uModel::recomputeLocalMatrix() {
    u32 JntNum = mJointNum;
    for (u32 i = 0; i < JntNum; i++) {
        Joint* pJnt = &mJoint[i];
        pJnt->inverseCalcLMat(this, true);
    }
}

bool uModel::isJointInitIdentity() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 4603)) & 16) >> 4);
}

__attribute__((weak)) void uModel::calcJointDependDepth(uModel::Joint* pJnt) {
    DDON_STUB("uModel::calcJointDependDepth")
    /* stub */
}

void uModel::calcWMat(uModel::Joint* pwk) {
    MtMatrix mat(pwk->mQuat, pwk->mTrans);
    mat.m[0] *= pwk->mScale.x;
    mat.m[1] *= pwk->mScale.y;
    mat.m[2] *= pwk->mScale.z;
    pwk->mWmat = mat * (pwk->mParentIndex == 0xff ? mWmat : mJoint[pwk->mParentIndex].mWmat);
}

__attribute__((weak)) void uModel::calcWMatScaleInherit(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMatScaleInherit")
    /* stub */
}

__attribute__((weak)) void uModel::calcWMatScaleGlobal(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMatScaleGlobal")
    /* stub */
}

void uModel::calcWMatNoScale(uModel::Joint* pwk) {
    MtMatrix mat = pwk->getLocalMat();
    mat *= pwk->getParentIndex() == 0xff ? mWmat : mJoint[pwk->getParentIndex()].mWmat;
    pwk->mWmat = mat;
}

const MtDTI& uModel::Joint::getDTI() const {
    return uModel::Joint::DTI;
}

void* uModel::Joint::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uModel::Joint::DTI)->memAlloc(sz, align, uModel::Joint::DTI.mID);
}

void uModel::Joint::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(uModel::Joint::DTI)->memFree(p_addr);
}

void uModel::Joint::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mAttr", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getAttr), reinterpret_cast<MT_MFUNC>(&::uModel::Joint::setAttr), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mParent", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getParentIndex), reinterpret_cast<MT_MFUNC>(&::uModel::Joint::setParentIndex), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSymmetry", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getSymmetryIndex), reinterpret_cast<MT_MFUNC>(&::uModel::Joint::setSymmetryIndex), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mType", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getType), reinterpret_cast<MT_MFUNC>(&::uModel::Joint::setType), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mNo", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getNo), reinterpret_cast<MT_MFUNC>(&::uModel::Joint::setNo), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "mCalcNo", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getCalcNo), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mChildNum", reinterpret_cast<MT_MFUNC>(&::uModel::Joint::getChildNum), static_cast<MT_MFUNC>(0), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mLength", &mLength, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOffset", &mOffset, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShaderAttributes", &mShaderAttributes, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpConstraint", reinterpret_cast<MtObject* *>(&mpConstraint), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mScale", &mScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTrans", &mTrans, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDepth", &mDepth, 0u, 0u);
}

MtUI* uModel::Joint::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uModel::Joint::setQuat(const MtQuaternion& quat) {
    mQuat = quat;
}

void uModel::Joint::setWorldPos(const MtVector3& pos) {
    mWmat.m[3] = MtVector4(pos, 1.0f);
}

__attribute__((weak)) void uModel::Joint::inverseCalcLMat(uModel* pModel, bool Scale) {
    DDON_STUB("uModel::Joint::inverseCalcLMat")
    /* stub */
}

static auto ddon_emit_0x01b635a0 __attribute__((used)) = &uModel::Joint::getAttr;

static auto ddon_emit_0x01b635b0 __attribute__((used)) = &uModel::Joint::setAttr;

uModel::Joint* uModel::Joint::getParentJoint() {
    if (mParentIndex != 255) {
        return &mpModel->mJoint[mParentIndex];
    } else {
        return nullptr;
    }
}

static auto ddon_emit_0x01b63590 __attribute__((used)) = &uModel::Joint::getParentIndex;

static auto ddon_emit_0x01b635c0 __attribute__((used)) = &uModel::Joint::setParentIndex;

static auto ddon_emit_0x01b635d0 __attribute__((used)) = &uModel::Joint::getSymmetryIndex;

static auto ddon_emit_0x01b635e0 __attribute__((used)) = &uModel::Joint::setSymmetryIndex;

static auto ddon_emit_0x01b63610 __attribute__((used)) = &uModel::Joint::getNo;

static auto ddon_emit_0x01b63620 __attribute__((used)) = &uModel::Joint::setNo;

static auto ddon_emit_0x01b635f0 __attribute__((used)) = &uModel::Joint::getType;

static auto ddon_emit_0x01b63600 __attribute__((used)) = &uModel::Joint::setType;

void uModel::Joint::setConstraint(uModel::Constraint* pc) {
    // Approximate from the ELF
    mpConstraint = pc;
    uModel* t0 = mpModel;
    if (t0 != nullptr) {
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 16);
        if ((t0->mBeFlag - 1u) <= 1u) {
            unsigned char t2 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 4603);
            t0->mMotionCalcFlag = t0->mMotionCalcFlag | 0x1000000u;
            unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 160);
            mPreUpdate = 1;
            for (unsigned int v0_3 = (static_cast<unsigned int>(t3) >> 8) & 255u;;) {
                if (v0_3 == 255) {
                    break;
                } else {
                    Joint* t4 = t0->mJoint;
                    unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(&t4[v0_3]) + 160);
                    t4[v0_3].mPreUpdate = 1;
                    v0_3 = (static_cast<unsigned int>(t5) >> 8) & 255u;
                }
            }
        }
    }
}

static auto ddon_emit_0x01b63630 __attribute__((used)) = &uModel::Joint::getChildNum;

u8 uModel::Joint::getCalcNo() {
    if (mpModel == nullptr || mpModel->mJointDepthTable == nullptr) {
        return 0xFF;
    }
    const u8* table = mpModel->mJointDepthTable;
    const u32 idx = mpModel->mJointTable[mNo];
    const u32 n = mpModel->mJointNum;
    for (u32 i = 0; i < n; ++i) {
        if (table[i] == idx) {
            return i;
        }
    }
    return 0xFF;
}

MtObject* uModel::Joint::MyDTI::newInstance() const {
    return new (16u) uModel::Joint;
}

MtObject* uModel::Constraint::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uModel::JointDAGNode::getDTI() const {
    return uModel::JointDAGNode::DTI;
}

uModel::JointDAGNode::~JointDAGNode() {
    if (mLink.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLink.mpArray));
    }
    mLink.mpArray = nullptr;
    mLink.mLength = 0;
    mLink.mBufsiz = 0;
}

MtObject* uModel::JointDAGNode::MyDTI::newInstance() const {
    return new (16u) JointDAGNode;
}

inline uModel::Constraint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Constraint::MyDTI uModel::Constraint::DTI("uModel::Constraint", &::MtObject::DTI, 8ul, 0u, 1u);

inline uModel::JointDAGNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::JointDAGNode::MyDTI uModel::JointDAGNode::DTI("uModel::JointDAGNode", &::MtObject::DTI, 56ul, 0u, 0u);

inline uModel::Joint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Joint::MyDTI uModel::Joint::DTI("uModel::Joint", &::MtObject::DTI, 192ul, 0u, 0u);

inline void uModel::setPreUpdate(uModel::Joint* pJnt) {
    if (pJnt->getModel() != this) {
        return;
    }
    Joint* pJnt2 = pJnt;
    pJnt2->mPreUpdate = 1;
    while (pJnt2->mParentIndex != 0xff) {
        pJnt2 = &mJoint[pJnt2->mParentIndex];
        pJnt2->mPreUpdate = 1;
    }
}

inline void uModel::sortJointByDepth() {
    const u32 num = mJointNum;
    for (u32 i = 0; i < num; i++) {
        mJointDepthTable[i] = i;
    }
    if (num < 2) {
        return;
    }
    for (u32 i = 0; i < num - 1; i++) {
        for (u32 j = i + 1; j < num; j++) {
            u8 no0 = mJointDepthTable[i];
            u8 no1 = mJointDepthTable[j];
            if (mJoint[no0].mDepth > mJoint[no1].mDepth) {
                mJointDepthTable[j] = no0;
                mJointDepthTable[i] = no1;
            }
        }
    }
}

inline void* uModel::JointDAGNode::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uModel::JointDAGNode::DTI)->memAlloc(sz, align, ::uModel::JointDAGNode::DTI.getID());
}

