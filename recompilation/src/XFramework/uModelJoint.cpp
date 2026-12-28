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

MtObject* uModel::Constraint::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uModel::JointDAGNode::MyDTI::newInstance() const {
    return new (16u) JointDAGNode;
}

MtObject* uModel::Joint::MyDTI::newInstance() const {
    return new (16u) uModel::Joint;
}

void* uModel::Joint::operator new[](size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uModel::Joint::DTI)->memAlloc(sz, align, uModel::Joint::DTI.mID);
}

void uModel::Joint::operator delete[](void* p_addr) {
    MtMemoryAllocator::getAllocator(uModel::Joint::DTI)->memFree(p_addr);
}

uModel::Joint* uModel::Joint::getParentJoint() {
    if (mParentIndex != 255) {
        return &mpModel->mJoint[mParentIndex];
    } else {
        return nullptr;
    }
}

static auto ddon_emit_0x01b63590 __attribute__((used)) = &uModel::Joint::getParentIndex;

MtUI* uModel::Joint::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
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

static auto ddon_emit_0x01b635a0 __attribute__((used)) = &uModel::Joint::getAttr;

static auto ddon_emit_0x01b635b0 __attribute__((used)) = &uModel::Joint::setAttr;

static auto ddon_emit_0x01b635c0 __attribute__((used)) = &uModel::Joint::setParentIndex;

static auto ddon_emit_0x01b635d0 __attribute__((used)) = &uModel::Joint::getSymmetryIndex;

static auto ddon_emit_0x01b635e0 __attribute__((used)) = &uModel::Joint::setSymmetryIndex;

static auto ddon_emit_0x01b635f0 __attribute__((used)) = &uModel::Joint::getType;

static auto ddon_emit_0x01b63600 __attribute__((used)) = &uModel::Joint::setType;

static auto ddon_emit_0x01b63610 __attribute__((used)) = &uModel::Joint::getNo;

static auto ddon_emit_0x01b63620 __attribute__((used)) = &uModel::Joint::setNo;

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

static auto ddon_emit_0x01b63630 __attribute__((used)) = &uModel::Joint::getChildNum;

void uModel::Joint::setConstraint(uModel::Constraint* pc) {
    mpConstraint = pc;
    if (mpModel != nullptr) {
        if (mpModel->isEnable()) {
            mpModel->mMotionCalcFlag |= uModel::Motion::A_MODE_CONSTRAINT;
            mpModel->setPreUpdate(this);
        }
    }
}

void uModel::Joint::setQuat(const MtQuaternion& quat) {
    mQuat = quat;
}

void uModel::Joint::inverseCalcLMat(uModel* pModel, bool Scale) {
    MtMatrix LMat;
    MtMatrix PMat;
    MtVector3 PScl;
    MtVector3 LScl;
    if (mParentIndex == 0xff) {
        PMat = pModel->mWmat;
    } else {
        PMat = pModel->mJoint[mParentIndex].mWmat;
    }
    LMat = mWmat;
    if (Scale) {
        PScl = MtVector3(PMat.m[0].length(), PMat.m[1].length(), PMat.m[2].length());
        LScl = MtVector3(LMat.m[0].length(), LMat.m[1].length(), LMat.m[2].length());
        PMat.m[0] = PMat.m[0].normalizeFast();
        PMat.m[1] = PMat.m[1].normalizeFast();
        PMat.m[2] = PMat.m[2].normalizeFast();
        LMat.m[0] = LMat.m[0].normalizeFast();
        LMat.m[1] = LMat.m[1].normalizeFast();
        LMat.m[2] = LMat.m[2].normalizeFast();
        LMat *= PMat.inverseFast();
        mQuat.setRotationMatrix(LMat);
        mScale.x = LScl.x / PScl.x;
        mScale.y = LScl.y / PScl.y;
        mScale.z = LScl.z / PScl.z;
        mTrans.x = LMat.m[3].x / PScl.x;
        mTrans.y = LMat.m[3].y / PScl.y;
        mTrans.z = LMat.m[3].z / PScl.z;
    } else {
        LMat *= PMat.inverseFast();
        mQuat.setRotationMatrix(LMat);
        mTrans = LMat.pos();
    }
}

void uModel::Joint::setWorldPos(const MtVector3& pos) {
    mWmat.m[3] = MtVector4(pos, 1.0f);
}

void uModel::initJointLocalMatrix() {
    if ((mMotionCalcFlag & uModel::Motion::A_MODE_JOINT_IDENTITY) != 0) {
        for (u32 j = 0; j < mJointNum; j++) {
            Joint* pwk = &mJoint[j];
            pwk->mTrans = MtVector3::Zero;
            pwk->mQuat = MtQuaternion::Identity;
            pwk->mScale = MtVector3::One;
        }
    } else {
        const MtMatrix* pLMat = mpModel->mLmat;
        for (u32 j = 0; j < mJointNum; j++) {
            Joint* pwk = &mJoint[j];
            pwk->mTrans = pwk->mOffset;
            pwk->mQuat.setRotationMatrix(pLMat[j]);
            pwk->mScale = MtVector3::One;
        }
    }
}

bool uModel::isJointInitIdentity() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 4603)) & 16) >> 4);
}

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

void uModel::updateJointWorldMatrix(const u8* jointTable, const u32 jointNum, const u32 updateWorldMode) {
    const bool ConstraintEnable = (updateWorldMode & UPDWM_DISABLE_CONSTRAINT) == 0 && (mMotionCalcFlag & Motion::A_MODE_CONSTRAINT) != 0;
    const bool PreUpdate = (updateWorldMode & UPDWM_PRE_UPDATE) != 0;
    if (mUpdateJointDependencyReq) {
        calcJointDependency();
        mUpdateJointDependencyReq = false;
    }
    const u32 attr = mMotionCalcFlag;
    CalcWMatFunction calcwmat = nullptr;
    if ((attr & Motion::A_MODE_DISABLE_CALCJWM) == 0) {
        if ((attr & Motion::A_MODE_NOSCALE) != 0) {
            calcwmat = &uModel::calcWMatNoScale;
        } else if ((attr & Motion::A_ENABLE_SCALE) != 0) {
            if ((attr & Motion::A_SCALE_INHERIT_WDIR) != 0) {
                calcwmat = &uModel::calcWMat;
            } else if ((attr & Motion::A_SCALE_INHERIT_OFF) != 0) {
                calcwmat = &uModel::calcWMatScaleGlobal;
            } else {
                calcwmat = &uModel::calcWMatScaleInherit;
            }
            mVFCullScale = 1;
        } else {
            calcwmat = &uModel::calcWMat;
        }
    }
    for (u32 i = 0; i < jointNum; i++) {
        Joint* pwk = &mJoint[jointTable[i]];
        if (PreUpdate && !pwk->mPreUpdate) {
            continue;
        }
        if ((pwk->mAttr & Joint::A_DISABLE_CALC_WMAT) != 0) {
            continue;
        }
        if (calcwmat != nullptr) {
            (this->*calcwmat)(pwk);
        }
        if (ConstraintEnable && pwk->mpConstraint != nullptr) {
            pwk->mpConstraint->adjust(pwk, this);
        }
    }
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

void uModel::calcWMatNoScale(uModel::Joint* pwk) {
    MtMatrix mat = pwk->getLocalMat();
    mat *= pwk->getParentIndex() == 0xff ? mWmat : mJoint[pwk->getParentIndex()].mWmat;
    pwk->mWmat = mat;
}

void uModel::calcWMat(uModel::Joint* pwk) {
    MtMatrix mat(pwk->mQuat, pwk->mTrans);
    mat.m[0] *= pwk->mScale.x;
    mat.m[1] *= pwk->mScale.y;
    mat.m[2] *= pwk->mScale.z;
    pwk->mWmat = mat * (pwk->mParentIndex == 0xff ? mWmat : mJoint[pwk->mParentIndex].mWmat);
}

void uModel::calcWMatScaleGlobal(uModel::Joint* pwk) {
    MtMatrix wMat(pwk->mQuat, pwk->mTrans);
    if (pwk->mParentIndex != 0xff) {
        Joint* pparentwk = &mJoint[pwk->mParentIndex];
        MtMatrix parentWMat = pparentwk->mWmat;
        const MtVector4 parentScale(parentWMat.m[0].length(), parentWMat.m[1].length(), parentWMat.m[2].length(), 1.0f);
        const MtVector3 currentScale(pwk->mScale.x * mScale.x, pwk->mScale.y * mScale.y, pwk->mScale.z * mScale.z);
        if (parentScale.x > 1.1920929e-07f) {
            parentWMat.m[0] *= 1.0f / parentScale.x;
        }
        if (parentScale.y > 1.1920929e-07f) {
            parentWMat.m[1] *= 1.0f / parentScale.y;
        }
        if (parentScale.z > 1.1920929e-07f) {
            parentWMat.m[2] *= 1.0f / parentScale.z;
        }
        wMat.m[0] *= currentScale.x;
        wMat.m[1] *= currentScale.y;
        wMat.m[2] *= currentScale.z;
        wMat.m[3] *= parentScale;
        pwk->mWmat = wMat * parentWMat;
    } else {
        const MtVector3& scale = pwk->mScale;
        wMat.m[0] *= scale.x;
        wMat.m[1] *= scale.y;
        wMat.m[2] *= scale.z;
        pwk->mWmat = wMat * mWmat;
    }
}

void uModel::calcWMatScaleInherit(uModel::Joint* pwk) {
    MtMatrix wMat(pwk->mQuat, pwk->mTrans);
    if (pwk->mParentIndex != 0xff) {
        uModel::Joint* pparentwk = &mJoint[pwk->mParentIndex];
        MtMatrix parentWMat = pparentwk->mWmat;
        const MtVector4 parentScale(parentWMat.m[0].length(), parentWMat.m[1].length(), parentWMat.m[2].length(), 1.0f);
        const MtVector3 currentScale(parentScale.x * pwk->mScale.x, parentScale.y * pwk->mScale.y, parentScale.z * pwk->mScale.z);
        if (parentScale.x > 1.1920929e-07f) {
            parentWMat.m[0] *= 1.0f / parentScale.x;
        }
        if (parentScale.y > 1.1920929e-07f) {
            parentWMat.m[1] *= 1.0f / parentScale.y;
        }
        if (parentScale.z > 1.1920929e-07f) {
            parentWMat.m[2] *= 1.0f / parentScale.z;
        }
        wMat.m[0] *= currentScale.x;
        wMat.m[1] *= currentScale.y;
        wMat.m[2] *= currentScale.z;
        wMat.m[3] *= parentScale;
        pwk->mWmat = wMat * parentWMat;
    } else {
        const MtVector3& scale = pwk->mScale;
        wMat.m[0] *= scale.x;
        wMat.m[1] *= scale.y;
        wMat.m[2] *= scale.z;
        pwk->mWmat = wMat * mWmat;
    }
}

void uModel::recomputeLocalMatrix() {
    u32 JntNum = mJointNum;
    for (u32 i = 0; i < JntNum; i++) {
        Joint* pJnt = &mJoint[i];
        pJnt->inverseCalcLMat(this, true);
    }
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

__attribute__((weak)) void uModel::calcJointDependDepth(uModel::Joint* pJnt) {
    DDON_STUB("uModel::calcJointDependDepth")
    /* stub */
}

const MtDTI& uModel::Joint::getDTI() const {
    return uModel::Joint::DTI;
}

uModel::JointDAGNode::~JointDAGNode() {
    if (mLink.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mLink.mpArray));
    }
    mLink.mpArray = nullptr;
    mLink.mLength = 0;
    mLink.mBufsiz = 0;
}

const MtDTI& uModel::JointDAGNode::getDTI() const {
    return uModel::JointDAGNode::DTI;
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

