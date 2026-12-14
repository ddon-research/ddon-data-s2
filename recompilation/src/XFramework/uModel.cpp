// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawBuffer.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "nMotion.h"
#include "rModel.h"
#include "rMotionList.h"
#include "sCollision.h"
#include "sRender.h"
#include "sScene.h"
#include "uBaseModel.h"
#include "uConstraint.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uModel::getDTI() const {
    return uModel::DTI;
}

void* uModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uModel::DTI)->memAlloc(sz, align, uModel::DTI.mID);
}

__attribute__((noinline)) uModel::~uModel() {
    DDON_STUB("uModel::~uModel")
    /* stub */
}

MT_CTSTR uModel::getName() {
    // Approximate from the ELF
    rModel* v0_0 = mpModel;
    unsigned int i0_1;
    int v0_3;
    if (v0_0 == nullptr) {
        return this->cUnit::getName();
    } else {
        i0_1 = 0;
        v0_3 = 0;
    }
    for (;;) {
        if (v0_0->mPath[i0_1] == 0) {
            break;
        } else {
            if (v0_0->mPath[i0_1] == 92) {
                v0_3 = static_cast<int>(i0_1 + 1u);
            }
            i0_1 = i0_1 + 1u;
        }
    }
    return &v0_0->mPath[v0_3];
}

void uModel::move() {
    updateViewDraw();
    updateShaderAttributes();
    moveMotion();
    updateLocalMatrix();
    updateWorldMatrix();
}

void uModel::draw(cDraw* pdraw) {
    // Approximate from the ELF
    if ((((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 560)) & 0xFF00000000ul) ^ 0x900000000ul) == 0) {
        if (mpModel != nullptr) {
            if (mpModel->mRCNInfo.map_vertex_base != nullptr) {
                if (mIsRCNEnable) {
                    updatePosition(pdraw);
                    updateNormal(pdraw);
                }
            }
        }
    } else {
        pdraw->pushContext(false);
        this->uBaseModel::draw(pdraw);
        pdraw->popContext(false);
    }
}

__attribute__((weak)) void uModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    DDON_STUB("uModel::applyWorldOffset")
    /* stub */
}

void uModel::updateLocalMatrix() {
    this->uCoord::updateLocalMatrix();
    if (mCalcBuiltInIKReq) {
        calcBuiltInIK();
    }
    interpolateMotion();
}

void uModel::updateWorldMatrix() {
    // Approximate from the ELF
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
    // Approximate from the ELF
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

const MtMatrix& uModel::getWorldMatrix(s32 parent_no) const {
    if (parent_no > -1) {
        if (mJointTable[static_cast<unsigned char>(parent_no)] != 0xFF) {
            return mJoint[mJointTable[static_cast<unsigned char>(parent_no)]].mWmat;
        }
    }
    return mWmat;
}

__attribute__((weak)) void uModel::createProperty(MtPropertyList& s) {
    DDON_STUB("uModel::createProperty")
    /* stub */
}

MtUI* uModel::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

__attribute__((weak)) void uModel::setModel(rModel* pmod) {
    DDON_STUB("uModel::setModel")
    /* stub */
}

__attribute__((weak)) void uModel::calcJointDepth() {
    DDON_STUB("uModel::calcJointDepth")
    /* stub */
}

__attribute__((weak)) void uModel::calcJointDependency() {
    DDON_STUB("uModel::calcJointDependency")
    /* stub */
}

static auto ddon_emit_0x01b63360 __attribute__((used)) = &uModel::getJointNum;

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

__attribute__((weak)) void uModel::setMotionList(rMotionList* pmot, u32 bank) {
    DDON_STUB("uModel::setMotionList")
    /* stub */
}

bool uModel::setMotion(u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    return setMotionEx(0u, mot_no, hokan, frame, speed, attr);
}

__attribute__((weak)) bool uModel::setMotionEx(u32 src, u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    DDON_STUB("uModel::setMotionEx")
    return {};
}

__attribute__((weak)) void uModel::moveMotion() {
    DDON_STUB("uModel::moveMotion")
    /* stub */
}

__attribute__((weak)) void uModel::setBlendNum(u32 n) {
    DDON_STUB("uModel::setBlendNum")
    /* stub */
}

static auto ddon_emit_0x01b63320 __attribute__((used)) = &uModel::getBlendNum;

static auto ddon_emit_0x01b63330 __attribute__((used)) = &uModel::updateJointDependency;

__attribute__((weak)) void uModel::recomputeLocalMatrix() {
    DDON_STUB("uModel::recomputeLocalMatrix")
    /* stub */
}

static auto ddon_emit_0x01b63310 __attribute__((used)) = &uModel::getKeyFrameNum;

bool uModel::isJointInitIdentity() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 4603)) & 16) >> 4);
}

__attribute__((weak)) void uModel::updateShaderAttributes() {
    DDON_STUB("uModel::updateShaderAttributes")
    /* stub */
}

__attribute__((weak)) void uModel::setCommonState(cDraw* pdraw) {
    DDON_STUB("uModel::setCommonState")
    /* stub */
}

__attribute__((weak)) void uModel::updateBoundary() {
    DDON_STUB("uModel::updateBoundary")
    /* stub */
}

__attribute__((weak)) void uModel::calcJointDependDepth(uModel::Joint* pJnt) {
    DDON_STUB("uModel::calcJointDependDepth")
    /* stub */
}

__attribute__((weak)) void uModel::interpolateMotion() {
    DDON_STUB("uModel::interpolateMotion")
    /* stub */
}

__attribute__((weak)) void uModel::calcWMat(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMat")
    /* stub */
}

__attribute__((weak)) void uModel::calcWMatScaleInherit(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMatScaleInherit")
    /* stub */
}

__attribute__((weak)) void uModel::calcWMatScaleGlobal(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMatScaleGlobal")
    /* stub */
}

__attribute__((weak)) void uModel::calcWMatNoScale(uModel::Joint* pwk) {
    DDON_STUB("uModel::calcWMatNoScale")
    /* stub */
}

__attribute__((weak)) void uModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    DDON_STUB("uModel::drawModel")
    /* stub */
}

void uModel::cullingCommandCache(cDraw* pdraw, nDraw::CommandCache* pcache, rModel* pmod, s32 basecullmask, u32 lod) {
    if (mJointNum == 0) {
        this->uBaseModel::cullingCommandCache(pdraw, pcache, pmod, basecullmask, lod);
    }
}

__attribute__((weak)) void uModel::updateMotionParam() {
    DDON_STUB("uModel::updateMotionParam")
    /* stub */
}

__attribute__((weak)) void uModel::setupMotionParam(MOT_TYPE src, nMotion::MOTION_INFO* pinfo) {
    DDON_STUB("uModel::setupMotionParam")
    /* stub */
}

__attribute__((weak)) void uModel::calcSymmetry(uModel::Joint* pJnt, MtVector3* ptrans, MtQuaternion* pquat) {
    DDON_STUB("uModel::calcSymmetry")
    /* stub */
}

bool uModel::adjustHand(uModel::Joint* pjnt, const MtVector3& world_rootpos) {
    return false;
}

__attribute__((weak)) bool uModel::adjustFoot(uModel::Joint* pjnt, const MtVector3& world_rootpos) {
    DDON_STUB("uModel::adjustFoot")
    return {};
}

__attribute__((weak)) void uModel::calcBuiltInIK() {
    DDON_STUB("uModel::calcBuiltInIK")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkHand(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool old, bool frontup) {
    DDON_STUB("uModel::calcIkHand")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkHand2(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool frontup) {
    DDON_STUB("uModel::calcIkHand2")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkHand7(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev, bool hand_flag, bool frontup) {
    DDON_STUB("uModel::calcIkHand7")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot2(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev, bool frontup) {
    DDON_STUB("uModel::calcIkFoot2")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot3(const MtMatrix& nullmat, u32 jnt_no, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot3")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot7(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot7")
    /* stub */
}

__attribute__((weak)) void uModel::calcIkFoot8(const MtMatrix& nullmat, u32 jnt_no, f32 uprev, f32 rotrev) {
    DDON_STUB("uModel::calcIkFoot8")
    /* stub */
}

__attribute__((weak)) void uModel::calcIk(const MtMatrix& nullmat, u32 jnt_no, u32 type) {
    DDON_STUB("uModel::calcIk")
    /* stub */
}

__attribute__((weak)) void uModel::calcIk2(const MtMatrix& nullmat, u32 jnt_no, u32 type) {
    DDON_STUB("uModel::calcIk2")
    /* stub */
}

uModel::Joint* uModel::getJointFromIndexForProp(u32 index) {
    return &mJoint[index];
}

rMotionList* uModel::getMotionListProp(u32 bank) {
    return mpMotionList[bank];
}

u32 uModel::getMotionListNum() const {
    return 16;
}

__attribute__((weak)) void uModel::setMotionListNum(u32) {
}

__attribute__((weak)) void uModel::initRCN() {
    DDON_STUB("uModel::initRCN")
    /* stub */
}

__attribute__((weak)) void uModel::updatePosition(cDraw* pdraw) {
    DDON_STUB("uModel::updatePosition")
    /* stub */
}

__attribute__((weak)) void uModel::updateNormal(cDraw* pdraw) {
    DDON_STUB("uModel::updateNormal")
    /* stub */
}

bool uModel::isInterpolating() {
    // Approximate from the ELF
    u32 v0_1 = mBlendNum;
    bool b2_0;
    if (v0_1 == 0) {
        b2_0 = false;
    } else {
        for (unsigned int i0_2 = 0;;) {
            if ((mMotion[i0_2].mState & 256) != 0) {
                b2_0 = true;
                return b2_0;
            } else {
                if ((i0_2 + 1u) < v0_1) {
                    i0_2 += 1u;
                } else {
                    break;
                }
            }
        }
        b2_0 = false;
    }
    return b2_0;
}

__attribute__((weak)) void uModel::updateMotionFrame() {
    DDON_STUB("uModel::updateMotionFrame")
    /* stub */
}

__attribute__((weak)) void uModel::updateMotionNullParam() {
    DDON_STUB("uModel::updateMotionNullParam")
    /* stub */
}

__attribute__((weak)) void uModel::updateMotionJointParam() {
    DDON_STUB("uModel::updateMotionJointParam")
    /* stub */
}

__attribute__((weak)) void uModel::updateMotionJointParamEx() {
    DDON_STUB("uModel::updateMotionJointParamEx")
    /* stub */
}

__attribute__((weak)) void uModel::updateFrame() {
    DDON_STUB("uModel::updateFrame")
    /* stub */
}

__attribute__((weak)) void uModel::setupMotion() {
    DDON_STUB("uModel::setupMotion")
    /* stub */
}

inline uModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::MyDTI uModel::DTI("uModel", &::uBaseModel::DTI, 8032ul, 0u, 0u);

MtObject* uModel::MyDTI::newInstance() const {
    return new (16u) uModel;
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

uModel::Joint::~Joint() {
    mpModel = nullptr;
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

__attribute__((weak)) void uModel::Joint::setWorldPos(const MtVector3& pos) {
    DDON_STUB("uModel::Joint::setWorldPos")
    /* stub */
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

__attribute__((weak)) u32 uModel::Joint::getType() const {
    DDON_STUB("uModel::Joint::getType")
    return {};
}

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

__attribute__((weak)) u8 uModel::Joint::getCalcNo() {
    DDON_STUB("uModel::Joint::getCalcNo")
    return {};
}

inline uModel::Joint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Joint::MyDTI uModel::Joint::DTI("uModel::Joint", &::MtObject::DTI, 192ul, 0u, 0u);

MtObject* uModel::Joint::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) uModel::Joint;
}

u32 uModel::Constraint::getDependentJointNum() {
    return 0;
}

uModel::Joint* uModel::Constraint::getDependentJoint(u32 idx) {
    return nullptr;
}

uConstraint* uModel::Constraint::getUConstraint() {
    return nullptr;
}

uModel::Constraint* uModel::Constraint::getNextConstraint() {
    return nullptr;
}

uModel::Constraint* uModel::Constraint::getPrevConstraint() {
    return nullptr;
}

inline uModel::Constraint::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Constraint::MyDTI uModel::Constraint::DTI("uModel::Constraint", &::MtObject::DTI, 8ul, 0u, 1u);

MtObject* uModel::Constraint::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uModel::Motion::getDTI() const {
    return uModel::Motion::DTI;
}

uModel::Motion::Motion() {
    DDON_STUB("uModel::Motion::Motion")
    /* stub */
}

uModel::Motion::~Motion() {
    MtMemoryAllocator::getAllocator(uModel::Motion::DTI)->memFree(static_cast<void*>(mJoint));
}

MtUI* uModel::Motion::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void uModel::Motion::createProperty(MtPropertyList& s) {
    DDON_STUB("uModel::Motion::createProperty")
    /* stub */
}

__attribute__((weak)) void uModel::Motion::setMotionNo(u32 no) {
    DDON_STUB("uModel::Motion::setMotionNo")
    /* stub */
}

static auto ddon_emit_0x01b63800 __attribute__((used)) = &uModel::Motion::getMotionNo;

static auto ddon_emit_0x01b63820 __attribute__((used)) = &uModel::Motion::setFrame;

static auto ddon_emit_0x01b63810 __attribute__((used)) = &uModel::Motion::getPrevFrame;

bool uModel::Motion::isMotionEnd() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 10)) & 4) >> 2);
}

bool uModel::Motion::isMotionNextEnd() const {
    return (mState & 5) != 0;
}

static auto ddon_emit_0x01b63830 __attribute__((used)) = &uModel::Motion::getSpeed;

static auto ddon_emit_0x01b637f0 __attribute__((used)) = &uModel::Motion::setSpeed;

__attribute__((weak)) u32 uModel::Motion::calcSequence(u32 page, s32 minframe, s32 maxframe) {
    DDON_STUB("uModel::Motion::calcSequence")
    return {};
}

static auto ddon_emit_0x01b63840 __attribute__((used)) = &uModel::Motion::getKeyFrameNum;

bool uModel::Motion::hasKeyFrame(u32 idx) const {
    if (idx < mKeyFrameNum) {
        return mpKeyFrameInfo[idx].key_num != 0;
    } else {
        return false;
    }
}

u16 uModel::Motion::getKeyFrameWork(u32 idx) const {
    if (idx < mKeyFrameNum) {
        return static_cast<unsigned short>(mpKeyFrameInfo[idx].info >> 8);
    } else {
        return 0;
    }
}

u32 uModel::Motion::getKeyFrame(u32 idx) const {
    // Approximate from the ELF
    if (idx < mKeyFrameNum) {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpKeyFrameData[idx]) + 4);
    } else {
        return 0;
    }
}

u32 uModel::Motion::getPrevKeyFrame(u32 idx) const {
    // Approximate from the ELF
    return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&mpKeyFrameData[idx]) + 8);
}

__attribute__((weak)) f32 uModel::Motion::getKeyFrameF32(u32 idx) const {
    DDON_STUB("uModel::Motion::getKeyFrameF32")
    return {};
}

__attribute__((weak)) void uModel::Motion::calcKeyFrame(f32 frame) {
    DDON_STUB("uModel::Motion::calcKeyFrame")
    /* stub */
}

inline uModel::Motion::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::Motion::MyDTI uModel::Motion::DTI("uModel::Motion", &::MtObject::DTI, 384ul, 0u, 0u);

__attribute__((weak)) MtObject* uModel::Motion::MyDTI::newInstance() const {
    DDON_STUB("uModel::Motion::MyDTI::newInstance")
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

inline uModel::JointDAGNode::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::JointDAGNode::MyDTI uModel::JointDAGNode::DTI("uModel::JointDAGNode", &::MtObject::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* uModel::JointDAGNode::MyDTI::newInstance() const {
    DDON_STUB("uModel::JointDAGNode::MyDTI::newInstance")
    return nullptr;
}

