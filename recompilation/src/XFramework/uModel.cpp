// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "sRender.h"
#include "sScene.h"
#include "uBaseModel.h"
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

uModel::uModel() {
    setDrawMode(0x1827);
    mModelStatus = 0;
    mJointNum = 0;
    mJoint = nullptr;
    mEnvelopeHandle = 0xffffffffu;
    mJointTable = mDefaultJointTable;
    memset(mpMotionList, 0, sizeof(mpMotionList));
    mpModel = nullptr;
    mBlendNum = 4;
    mUpdateNormal = false;
    mMotionBlurSetup = 0;
    mMotionBlurLimite = 100.0f;
    mMotionBlurDist = 2000.0f;
    mShowJointNo = true;
    mJointDepthTable = nullptr;
    mUpdateJointDependencyReq = false;
    mNullTransScale = MtVector3::One;
    mDeltaPos = MtVector3::Zero;
    mDeltaQuat = MtQuaternion::Identity;
    memset(mMorphWeight, 0, sizeof(mMorphWeight));
    mpSkinMeshCollisionPtr = this;
    mMotionCalcFlag = 0;
    mMotionInterpolateAttr = 0;
    mKeyFrameNum = 4;
    mpShaderAttributes[0] = nullptr;
    mpShaderAttributes[1] = nullptr;
    mBasePlane = MtPlane(MtVector3::AxisY, MtVector3::Zero);
    mCalcBuiltInIKReq = false;
    mHeelHeight = 0.0f;
    mWaistOffset = 0.0f;
    mWaistAdjustFactor = 0.0f;
    mWaistAdjust = 0.0f;
    mWaistAdjustCurve = MtEaseCurve::Linear;
    mAnkleAdjust = true;
    mFootAdjust = true;
    mWaistAdjustSpeed = 2.0f;
    mRotInverseWeight = 1.0f;
    mFootAdjustType = 0xffffffffu;
    mFootAdjustFilter = 0x3fffffffu;
    mFootAdjustGroupBit = 1;
    mpNormalSubMap = nullptr;
    mpTangentMap = nullptr;
    mpNormalMap = nullptr;
    mpPositionMap = nullptr;
    mpInterpolationJoint = nullptr;
}

__attribute__((noinline)) uModel::~uModel() {
    DDON_STUB("uModel::~uModel")
    /* stub */
}

MT_CTSTR uModel::getName() {
    if (mpModel != nullptr) {
        MT_CTSTR path = mpModel->getPath();
        s32 i;
        s32 p = 0;
        for (i = 0; path[i] != '\0'; i++) {
            if (path[i] == '\\') {
                p = i + 1;
            }
        }
        return &path[p];
    }
    return cUnit::getName();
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

void uModel::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    uCoord::applyWorldOffset(offset, absolute_offset);
    for (u32 i = 0; i < mJointNum; i++) {
        mJoint[i].mWmat.m[3] += MtVector4(offset, 0.0f);
    }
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

void uModel::setModel(rModel* pmod) {
    if (mpModel == pmod) {
        return;
    }
    
    if (mKeyFrameNum != 0 && mMotion[0].mpKeyFrameData == nullptr) {
        const u32 heapSize = mKeyFrameNum * mBlendNum * sizeof(Motion::KeyFrameData);
        mMotion[0].mpKeyFrameData = static_cast<Motion::KeyFrameData*>(getAllocator()->memAlloc(heapSize, 16));
        if (mMotion[0].mpKeyFrameData == nullptr) {
            return;
        }
        memset(mMotion[0].mpKeyFrameData, 0, heapSize);
        for (u32 i = 1; i < mBlendNum; i++) {
            mMotion[i].mpKeyFrameData = &mMotion[0].mpKeyFrameData[i * mKeyFrameNum];
        }
    }
    
    bool reset_joint;
    mModelStatus = 0;
    if (pmod == nullptr || pmod->getJointNum() != mJointNum) {
        sScene::getInstance()->releaseEnvelope(mEnvelopeHandle);
        mEnvelopeHandle = 0xffffffff;
        for (u32 i = 0; i < mBlendNum; i++) {
            getAllocator()->memFree(mMotion[i].mJoint);
            mMotion[i].mJoint = nullptr;
        }
        if (mJoint != nullptr) {
            delete[] mJoint;
            mJoint = nullptr;
        }
        getAllocator()->memFree(mJointDepthTable);
        mJointDepthTable = nullptr;
        mJointNum = 0;
        mMotionBlurSetup = 2;
        getAllocator()->memFree(mpInterpolationJoint);
        mpInterpolationJoint = nullptr;
        reset_joint = true;
    } else {
        reset_joint = mpModel == nullptr || memcmp(mpModel->getJointInfo(), pmod->getJointInfo(), sizeof(rModel::JOINT_INFO) * mJointNum) != 0;
    }
    
    uBaseModel::setModel(pmod);
    
    if (mpModel != nullptr) {
        const rModel::JOINT_INFO* jnt = mpModel->getJointInfo();
        const u32 jnt_num = mpModel->getJointNum();
        const MtMatrix* lmat = mpModel->getJointLocalMatrix();
        mJointTable = const_cast<u8*>(mpModel->getJointTable());
    
        if (mJoint == nullptr && jnt_num != 0) {
            mJoint = new (16u) Joint[jnt_num];
            mJointDepthTable = static_cast<u8*>(getAllocator()->memAlloc(jnt_num, 16));
            if (mJoint == nullptr) {
                if (mpModel != nullptr) {
                    mpModel->release();
                    mpModel = nullptr;
                }
                return;
            }
            for (u32 i = 0; i < mBlendNum; i++) {
                mMotion[i].mJoint = static_cast<MJOINT_WORK*>(getAllocator()->memAlloc(sizeof(MJOINT_WORK) * jnt_num, 16));
                if (mMotion[i].mJoint != nullptr) {
                    memset(mMotion[i].mJoint, 0, sizeof(MJOINT_WORK) * jnt_num);
                }
                mMotion[i].mState |= 2;
            }
            mJointNum = static_cast<u8>(jnt_num);
    
            mpInterpolationJoint = static_cast<InterpolationJoint*>(getAllocator()->memAlloc(sizeof(InterpolationJoint) * jnt_num, 16));
            memset(mpInterpolationJoint, 0, sizeof(InterpolationJoint) * jnt_num);
            for (u32 i = 0; i < jnt_num; i++) {
                mpInterpolationJoint[i].mMotType = 0xffffffff;
            }
    
            if (mMatrixPalletEnable == 0) {
                mEnvelopeHandle = sScene::getInstance()->createEnvelope(mpModel->getJointNum());
            }
        }
    
        if (reset_joint) {
            for (u32 i = 0; i < jnt_num; i++) {
                const rModel::JOINT_INFO* pjt = &jnt[i];
                Joint* pwk = &mJoint[i];
                pwk->mParentIndex = pjt->parent;
                pwk->mType = 0;
                pwk->mNo = pjt->no;
                pwk->mAttr = 0;
                pwk->mSymmetryIndex = pjt->symmetry;
                pwk->mOffset = pjt->offset;
                pwk->mLength = pjt->length;
                pwk->mWmat = lmat[i];
                pwk->mpConstraint = nullptr;
                pwk->mTrans = pwk->mOffset;
                pwk->mQuat.setRotationMatrix(lmat[i]);
                pwk->mScale = MtVector3::One;
                pwk->mDepth = 0;
                pwk->mpModel = this;
                pwk->mPreUpdate = 0;
            }
    
            u8 childNum[256];
            memset(childNum, 0, sizeof(childNum));
            for (s32 i = mJointNum - 1; i >= 0; i--) {
                Joint* pJnt = &mJoint[static_cast<u32>(i)];
                if (pJnt->mParentIndex != 0xff) {
                    childNum[pJnt->mParentIndex]++;
                }
            }
            for (u32 i = 0; i < mJointNum; i++) {
                mJoint[i].mChildNum = childNum[i];
            }
            calcJointDepth();
        }
    } else {
        mJointTable = const_cast<u8*>(mDefaultJointTable);
    }
    
    initRCN();
}

static auto ddon_emit_0x01b63360 __attribute__((used)) = &uModel::getJointNum;

bool uModel::setMotion(u32 mot_no, f32 hokan, f32 frame, f32 speed, u32 attr) {
    return setMotionEx(0u, mot_no, hokan, frame, speed, attr);
}

static auto ddon_emit_0x01b63320 __attribute__((used)) = &uModel::getBlendNum;

static auto ddon_emit_0x01b63330 __attribute__((used)) = &uModel::updateJointDependency;

static auto ddon_emit_0x01b63310 __attribute__((used)) = &uModel::getKeyFrameNum;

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

void uModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    if (mJointNum == 0) {
        uBaseModel::drawModel(pdraw, pmod, pmaterials, cpos, basecullmask, shadow_cullmask);
        return;
    }
    
    const rModel::PRIMITIVE_INFO* pprim = pmod->getPrimitives();
    u32 prim_num = pmod->getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = pmod->getVertexBuffer();
    u32 draw_mode = pdraw->getDrawMode();
    __builtin_prefetch(pprim);
    
    f32 vdist = pdraw->getViewDistance(cpos);
    if ((draw_mode & nDraw::MODE_MOTIONBLUR) && vdist > mMotionBlurDist) {
        return;
    }
    
    nDraw::VertexBuffer* pvivb = nullptr;
    u32* pvibase = nullptr;
    bool rcn_enable = false;
    if (pmod->mRCNInfo.map_vertex_base != nullptr && (pdraw->getDrawMode() & (nDraw::MODE_OUTLINE | nDraw::MODE_MOTIONBLUR)) == 0) {
        const rModel::RECALCNORMAL_INFO& info = pmod->mRCNInfo;
        pvivb = info.vertex_to_index;
        pvibase = info.map_vertex_base;
        rcn_enable = true;
        pdraw->setInputLayout(0xc25bb072u, 3);
    }
    
    u32 lod = getLODLevel(static_cast<s32>(pdraw->getLODDistance(cpos)));
    u32 vpri = pdraw->getTransparentPriority(mPriorityBias + vdist + mBoundingSphere.r);
    s32 dist = static_cast<s32>(vdist + mBoundingSphere.r);
    if (dist > 0xffffff) {
        dist = 0xffffff;
    }
    if (dist < 0) {
        dist = 0;
    }
    u32 spri = dist | (mDrawPriority << 24);
    nDraw::RenderTargetView* pbackupTarget = pdraw->getRenderTarget(0);
    nDraw::DepthStencilView* pbackupDSView = pdraw->getDepthStencil();
    pdraw->setIndexBuffer(pmod->getIndexBuffer(), 0);
    
    s32 material = -1;
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
        __builtin_prefetch(pp + 2);
    
        if (isPartsDisp(pp->parts_no) == false || pp->disp == 0) {
            continue;
        }
        if ((pp->lod & lod) == 0) {
            continue;
        }
    
        u32 mode = pp->draw_mode;
        if (mbFilpShadowCast && mIgnoreFilpShadowPartNo != pp->parts_no) {
            mode ^= nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST;
        }
        if ((mode & draw_mode) == 0) {
            continue;
        }
    
        nDraw::Material* pmat = pmaterials[pp->material_no];
        if (material != pp->material_no) {
            if (material >= 0) {
                pdraw->endMaterial();
            }
            material = pp->material_no;
            pdraw->beginMaterial(pmat);
            if (pdraw->getDrawMode() == nDraw::MODE_ZPREPASS) {
                pdraw->setBlendState(0x193u, MtColor::White);
            }
        }
    
        setPrimState(pdraw, pp);
        pdraw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
        if (rcn_enable) {
            pdraw->setVertexBuffer(3, pvivb, sizeof(u32), pvibase[i]);
        }
    
        if (pdraw->getDrawPass() == nDraw::PASS_OVERLAP || pdraw->getDrawPass() == nDraw::PASS_TRANSPARENT) {
            if (pp->sort) {
                MtVector3 wpos = MtVector3(pp->boundary->sphere.pos).transform(mJoint[pp->boundary->joint].mWmat);
                pdraw->setDrawPriority(pdraw->getTransparentPriority(pdraw->getViewDistance(wpos) + mPriorityBias) | pp->alphapri);
            } else {
                pdraw->setDrawPriority(vpri | pp->alphapri);
            }
        } else {
            pdraw->setDrawPriority(spri + pp->alphapri);
        }
    
        pdraw->beginDraw();
        pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
        pdraw->endDraw();
    }
    
    if (material >= 0) {
        pdraw->endMaterial();
    }
    if (pbackupTarget != nullptr && pbackupTarget->getWidth() != pdraw->getRenderTargetSize().w) {
        pdraw->setRenderTarget(pbackupTarget, pbackupDSView, 0, 0);
    }
}

void uModel::cullingCommandCache(cDraw* pdraw, nDraw::CommandCache* pcache, rModel* pmod, s32 basecullmask, u32 lod) {
    if (mJointNum == 0) {
        this->uBaseModel::cullingCommandCache(pdraw, pcache, pmod, basecullmask, lod);
    }
}

bool uModel::adjustHand(uModel::Joint* pjnt, const MtVector3& world_rootpos) {
    return false;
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

void uModel::setMotionListNum(u32) {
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

inline uModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uModel::MyDTI uModel::DTI("uModel", &::uBaseModel::DTI, 8032ul, 0u, 0u);

MtObject* uModel::MyDTI::newInstance() const {
    return new (16u) uModel;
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

