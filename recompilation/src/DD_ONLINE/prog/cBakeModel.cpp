// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cBakeModel.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDebug.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtScalableAllocator.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpBakeJoint.h"
#include "../../XFramework/nDrawBuffer.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawIndexBuffer.h"
#include "../../XFramework/nDrawInputLayout.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawVertexBuffer.h"
#include "../../XFramework/rDeformWeightMap.h"
#include "../../XFramework/rModel.h"
#include "sArchiveManager.h"
#include "sBakingJointOrder.h"
#include "../../XFramework/sShader2.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uBaseModel.h"
#include "../../XFramework/uCoord.h"
#include "uCustomSimSoftBody.h"
#include "../../XFramework/uModel.h"
#include "../../XFramework/uSimSoftBody.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

static MtScalableAllocator* gCELAllocator;

static MtScalableAllocator* gCESAllocator;

const MtDTI& cBakeModel::getDTI() const {
    return cBakeModel::DTI;
}

cBakeModel::cBakeModel() {
    mStat = 0;
    mpPrimitiveInfo = nullptr;
    mPrimitiveInfoNum = 0;
    mTempVertexBufferSize = 0;
    mpTempVertexBuffer = nullptr;
    mpIndexBuffer = nullptr;
    mpVertexBuffer = nullptr;
    mpModel = nullptr;
    mMaterialNum = 0;
    mpaNukiMaterials = nullptr;
    mpaMaterials = nullptr;
    memset(static_cast<void*>(&mConvertJointForCE[0]), 0, 1025ul);
    memset(static_cast<void*>(&mpCommandCache[0]), 0, 1152ul);
    memset(static_cast<void*>(&mCacheThread[0]), 255, 384ul);
    mQuantPosScale = 1.0f;
}

void cBakeModel::initialize() {
    // Approximate from the ELF
    mStat = 0;
    mpPrimitiveInfo = nullptr;
    mPrimitiveInfoNum = 0;
    mTempVertexBufferSize = 0;
    mpTempVertexBuffer = nullptr;
    mpIndexBuffer = nullptr;
    mpVertexBuffer = nullptr;
    mpModel = nullptr;
    mMaterialNum = 0;
    mpaNukiMaterials = nullptr;
    mpaMaterials = nullptr;
    memset(static_cast<void*>(&mConvertJointForCE[0]), 0, 1025ul);
    memset(static_cast<void*>(&mpCommandCache[0]), 0, 1152ul);
    memset(static_cast<void*>(&mCacheThread[0]), 255, 384ul);
    mQuantPosScale = 1.0f;
}

__attribute__((weak)) void cBakeModel::finalize() {
    // Approximate from the ELF
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    if (mpVertexBuffer != nullptr) {
        mpVertexBuffer->release();
        mpVertexBuffer = nullptr;
    }
    if (mpIndexBuffer != nullptr) {
        mpIndexBuffer->release();
        mpIndexBuffer = nullptr;
    }
    if (mMaterialNum != 0) {
        u32 v0_0 = mMaterialNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mpaMaterials[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                mpaMaterials[i0_3]->release();
                mpaMaterials[i0_3] = nullptr;
                v1_0 = mMaterialNum;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    (gCESAllocator)->memFree(static_cast<void*>(mpaMaterials));
    mpaMaterials = nullptr;
    mMaterialNum = 0;
    if (mpPrimitiveInfo != nullptr) {
        (gCESAllocator)->memFree(static_cast<void*>(mpPrimitiveInfo));
        mpPrimitiveInfo = nullptr;
    }
    mQuantPosScale = 1.0f;
    mQuantPosOffset.x = MtVector4::Zero.x;
    mQuantPosOffset.y = MtVector4::Zero.y;
    mQuantPosOffset.z = MtVector4::Zero.z;
    mQuantPosOffset.w = MtVector4::Zero.w;
}

__attribute__((weak)) bool cBakeModel::setModel(rModel* pmod, bool material_flag) {
    DDON_STUB("cBakeModel::setModel")
    return {};
}

void cBakeModel::buildJointIndexTable(uModel* pumodel) {
    // Approximate from the ELF
    if (mpModel != nullptr) {
        if (pumodel != nullptr) {
            if (pumodel->isEnable()) {
                if (pumodel->mpModel != nullptr) {
                    if (mpModel->getJointNum() != 0) {
                        u32 v0_0 = mpModel->getJointNum();
                        const rModel::JOINT_INFO* p0_1 = mpModel->getJointInfo();
                        for (unsigned char* p0_3 = &mOrgToMod[0];;) {
                            *p0_3 = pumodel->mJointTable[p0_1->no];
                            if ((v0_0 - 1u) != 0) {
                                v0_0 += 0xFFFFFFFFu;
                                p0_1 += 1;
                                p0_3 += 1;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

__attribute__((weak)) bool cBakeModel::buildBakeJointsVertex(cpBakeJoint* pcallback, uModel* pumodel, bool isSoftBody) {
    DDON_STUB("cBakeModel::buildBakeJointsVertex")
    return {};
}

__attribute__((weak)) bool cBakeModel::rebuildQuantPos(cpBakeJoint* pcallback, const MtAABB& aabb, bool isSoftBody) {
    DDON_STUB("cBakeModel::rebuildQuantPos")
    return {};
}

nDraw::Material* cBakeModel::getMaterial(u32 index) {
    return mpaMaterials[index];
}

void cBakeModel::setMaterial(nDraw::Material* pmaterial, u32 index) {
    if (pmaterial == mpaMaterials[index]) {
        return;
    }
    if (mpaMaterials[index] != nullptr) {
        mpaMaterials[index]->release();
        mpaMaterials[index] = nullptr;
    }
    mpaMaterials[index] = pmaterial;
    if (pmaterial == nullptr) {
        return;
    }
    pmaterial->addRef();
}

u32 cBakeModel::callDrawPrimWrapper(cDraw* pdraw, u32 primIdx, u32 step, u32 lodidx) {
    return 1;
}

void cBakeModel::drawIndexedPolymorphic(u32 i, cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, bool edge) {
    pdraw->beginDraw();
    pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
    pdraw->endDraw();
}

__attribute__((weak)) void cBakeModel::setTransparencySortPolymorphic(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, uModel* pumodel) {
    DDON_STUB("cBakeModel::setTransparencySortPolymorphic")
    /* stub */
}

bool cBakeModel::checkSoftBodyResource() {
    return true;
}

bool cBakeModel::convertSoftBody() {
    return true;
}

__attribute__((weak)) void cBakeModel::setConvertJointTable(uModel* punit) {
    DDON_STUB("cBakeModel::setConvertJointTable")
    /* stub */
}

__attribute__((weak)) void cBakeModel::issueBakingModel(cDraw* pdraw, uModel* pCallerUnit, const MtVector3& cpos, u32 lod, s32 basecullmask, s32 shadow_cullmask, f32 vdist, u32 vpri, u32 spri) {
    DDON_STUB("cBakeModel::issueBakingModel")
    /* stub */
}

__attribute__((weak)) void cBakeModel::issueBakedModel(cDraw* pdraw, uModel* pCallerUnit, const MtVector3& cpos, u32 lod, s32 basecullmask, s32 shadow_cullmask, f32 vdist, u32 vpri, u32 spri) {
    DDON_STUB("cBakeModel::issueBakedModel")
    /* stub */
}

inline cBakeModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBakeModel::MyDTI cBakeModel::DTI("cBakeModel", &::MtObject::DTI, 2992ul, 0u, 0u);

MtObject* cBakeModel::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) cBakeModel;
}

void cBakeModelEx::initialize() {
    // Approximate from the ELF
    mStat = 0;
    mpPrimitiveInfo = nullptr;
    mPrimitiveInfoNum = 0;
    mTempVertexBufferSize = 0;
    mpTempVertexBuffer = nullptr;
    mpIndexBuffer = nullptr;
    mpVertexBuffer = nullptr;
    mpModel = nullptr;
    mMaterialNum = 0;
    mpaNukiMaterials = nullptr;
    mpaMaterials = nullptr;
    memset(static_cast<void*>(&mConvertJointForCE[0]), 0, 1025ul);
    memset(static_cast<void*>(&mpCommandCache[0]), 0, 1152ul);
    memset(static_cast<void*>(&mCacheThread[0]), 255, 384ul);
    mQuantPosScale = 1.0f;
    mpCallBack = nullptr;
    mDisableSoftBody = false;
    mpDeformWeightMap = nullptr;
    mpCustomSoftBody = nullptr;
}

void cBakeModelEx::finalize() {
    this->cBakeModel::finalize();
    if (mpCustomSoftBody != nullptr) {
        mpCustomSoftBody->mIsDeleteComplete = true;
    }
    if (mpDeformWeightMap == nullptr) {
        return;
    }
    mpDeformWeightMap->release();
    mpDeformWeightMap = nullptr;
}

bool cBakeModelEx::isEnable() {
    return mpCallerUnit->isEnable();
}

u32 cBakeModelEx::getJointNum() {
    return mpCallBack->getSkinJointNum();
}

bool cBakeModelEx::isPartsDisp(u32 no) {
    // Approximate from the ELF
    return ((static_cast<unsigned long>(mpCallerUnit->mPartsDisp[no >> 5]) >> static_cast<unsigned long>(no & 31u)) & 1ul) != 0;
}

const MtVector3& cBakeModelEx::getPos() {
    return mpCallerUnit->mPos;
}

const MtMatrix& cBakeModelEx::getWorldNullMatrix() {
    return mpCallerUnit->mWmat;
}

const uModel::Joint* cBakeModelEx::getJointFromIndex(s32 jointIndex) {
    // Approximate from the ELF
    return &mpCallerUnit->mJoint[static_cast<unsigned int>(jointIndex)];
}

__attribute__((weak)) void cBakeModelEx::setCustomSimSoftBody(MT_CTSTR path, BakedQueue* pbq, uModel* mpCallerUnit) {
    DDON_STUB("cBakeModelEx::setCustomSimSoftBody")
    /* stub */
}

u32 cBakeModelEx::callDrawPrimWrapper(cDraw* pdraw, u32 primIdx, u32 step, u32 lodidx) {
    if (!mDisableSoftBody) {
        if ((mpCustomSoftBody != nullptr) && ((mpCustomSoftBody->mBuildState & 6u) == 0)) {
            return mpCustomSoftBody->callDrawPrim(pdraw, primIdx, step);
        }
    }
    return 1;
}

__attribute__((weak)) void cBakeModelEx::resetSoftBodyStream(cDraw* pdraw) {
    DDON_STUB("cBakeModelEx::resetSoftBodyStream")
    /* stub */
}

bool cBakeModelEx::checkSoftBodyResource() {
    if (mpCustomSoftBody != nullptr) {
        return mpCustomSoftBody->mpTargetUnit != nullptr;
    } else {
        return false;
    }
}

void cBakeModelEx::drawIndexedPolymorphic(u32 i, cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, bool edge) {
    if (!mDisableSoftBody) {
        if (mpCustomSoftBody != nullptr) {
            if ((mpCustomSoftBody->mBuildState & 6u) == 0) {
                pdraw->beginDraw();
                pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
                pdraw->endDraw();
            }
        }
    } else {
        pdraw->beginDraw();
        pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
        pdraw->endDraw();
    }
}

__attribute__((weak)) void cBakeModelEx::setTransparencySortPolymorphic(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, uModel* pumodel) {
}

__attribute__((weak)) void cBakeModelEx::udpatePtr() {
}

bool cBakeModelEx::convertSoftBody() {
    if (mpCustomSoftBody != nullptr) {
        mpCustomSoftBody->rebuildSkinningData(mpVertexBuffer, mpPrimitiveInfo);
        mpCustomSoftBody->mBakeRebuildComplete = true;
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void cBakeModelEx::issueBakedSoftModel(cDraw* pdraw, uModel* pCallerUnit, const MtVector3& cpos, u32 lod, s32 basecullmask, s32 shadow_cullmask, f32 vdist, u32 vpri, u32 spri) {
    DDON_STUB("cBakeModelEx::issueBakedSoftModel")
    /* stub */
}

__attribute__((weak)) void nCEnvelope::setConvertEnvelopeLargeAllocator(void* padr, u32 size) {
    DDON_STUB("nCEnvelope::setConvertEnvelopeLargeAllocator")
    /* stub */
}

__attribute__((weak)) void nCEnvelope::setConvertEnvelopeSmallAllocator(void* padr, u32 size) {
    DDON_STUB("nCEnvelope::setConvertEnvelopeSmallAllocator")
    /* stub */
}

