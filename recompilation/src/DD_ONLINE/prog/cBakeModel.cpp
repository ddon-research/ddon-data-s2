// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <string.h>
#include <system_error>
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
#include "../../XFramework/nDraw.h"
#include "../../XFramework/nDrawBuffer.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawIndexBuffer.h"
#include "../../XFramework/nDrawInputLayout.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawVertexBuffer.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

void cBakeModel::finalize() {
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
    mQuantPosOffset = MtVector4::Zero;
}

bool cBakeModel::setModel(rModel* pmod, bool material_flag) {
    if (mpModel == pmod) {
        return true;
    }
    if (pmod != nullptr) {
        if (pmod->getJointNum() == 0) {
            return false;
        }
        pmod->addRef();
    }
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    mpModel = pmod;
    if (material_flag) {
        for (u32 i = 0; i < mMaterialNum; i++) {
            if (mpaMaterials[i] != nullptr) {
                mpaMaterials[i]->release();
                mpaMaterials[i] = nullptr;
            }
        }
        mMaterialNum = 0;
        nDraw::Material** pmaterials = nullptr;
        u32 material_num = 0;
        if (pmod != nullptr) {
            if (pmod->getMaterialNum() > 0) {
                material_num = pmod->getMaterialNum();
                pmaterials = static_cast<nDraw::Material**>(gCESAllocator->memAlloc(sizeof(nDraw::Material*) * material_num, 16));
                for (u32 i = 0; i < material_num; i++) {
                    pmaterials[i] = pmod->getMaterial(i)->duplicate();
                }
            }
        }
        gCESAllocator->memFree(mpaMaterials);
        mpaMaterials = pmaterials;
        mMaterialNum = material_num;
    }
    return true;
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

bool cBakeModel::rebuildQuantPos(cpBakeJoint* pcallback, const MtAABB& aabb, bool isSoftBody) {
    if ((mStat & 8) == 0) {
        return false;
    }
    mAABB = aabb;
    f32 minv = std::min(std::min(mAABB.minpos.x, mAABB.minpos.y), mAABB.minpos.z);
    f32 maxv = std::max(std::max(mAABB.maxpos.x, mAABB.maxpos.y), mAABB.maxpos.z);
    mQuantPosScale = maxv - minv;
    mQuantPosOffset = MtVector4(mAABB.minpos, 0.0f);
    mStat &= ~8;
    mStat |= 0x10;
    return true;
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

void cBakeModel::setTransparencySortPolymorphic(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, uModel* pumodel) {
    MtVector3 wpos = MtVector3(pp->boundary->sphere.pos).transform(pumodel->getJointFromIndex(pp->boundary->joint)->mWmat);
    pdraw->setDrawPriority(pdraw->getTransparentPriority(pdraw->getViewDistance(wpos) + pumodel->mPriorityBias) | pp->alphapri);
}

bool cBakeModel::checkSoftBodyResource() {
    return true;
}

bool cBakeModel::convertSoftBody() {
    return true;
}

void cBakeModel::setConvertJointTable(uModel* punit) {
    const u32 PrimeJointNum = punit->getJointNum();
    u8 primeTbl[256] = {0};
    for (u32 i = 0; i < PrimeJointNum; i++) {
        primeTbl[i] = punit->getJointFromIndex(i)->getNo();
    }
    const u32 SubJointNum = getModel()->getJointNum();
    const rModel::JOINT_INFO* jnt = getModel()->getJointInfo();
    memset(mConvertJointForCE, 0, sizeof(mConvertJointForCE));
    for (u32 i = 0; i < SubJointNum; i++) {
        const u8 jntNo = jnt[i].no;
        for (u32 k = 0; k < PrimeJointNum; k++) {
            if (primeTbl[k] == jntNo) {
                mConvertJointForCE[i] = k;
                break;
            }
        }
    }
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
    return ((mpCallerUnit->mPartsDisp[no >> 5] >> (no & 31u)) & 1u) != 0;
}

const MtVector3& cBakeModelEx::getPos() {
    return mpCallerUnit->mPos;
}

const MtMatrix& cBakeModelEx::getWorldNullMatrix() {
    return mpCallerUnit->mWmat;
}

const uModel::Joint* cBakeModelEx::getJointFromIndex(s32 jointIndex) {
    return &mpCallerUnit->mJoint[static_cast<unsigned int>(jointIndex)];
}

void cBakeModelEx::setCustomSimSoftBody(MT_CTSTR path, BakedQueue* pbq, uModel* mpCallerUnit) {
    if (path != nullptr && mpCallerUnit != nullptr) {
        if (mpCustomSoftBody != nullptr) {
            mpCustomSoftBody->kill();
            mpCustomSoftBody = nullptr;
        }
        if (mpDeformWeightMap != nullptr) {
            mpDeformWeightMap->release();
            mpDeformWeightMap = nullptr;
        }
        mpDeformWeightMap = static_cast<rDeformWeightMap*>(sArchiveManager::getInstance()->createRes(rDeformWeightMap::DTI, path, 1u, false));
        if (mpDeformWeightMap != nullptr) {
            mpCustomSoftBody = new (16u) uCustomSimSoftBody;
            if (mpCustomSoftBody != nullptr) {
                sUnit* p = sUnit::getInstance();
                p->addBottom(static_cast<MOVE_LINE>(p->getNextMoveLineId(mpCallerUnit->getMoveLine())), mpCustomSoftBody, sUnitExt::GPT_SUB_ALL1);
                mpCustomSoftBody->setBakeModel(this);
                mpCustomSoftBody->setDeformWeightMap(mpDeformWeightMap);
                mpCustomSoftBody->setTargetUnit(mpCallerUnit);
            }
        }
    }
}

u32 cBakeModelEx::callDrawPrimWrapper(cDraw* pdraw, u32 primIdx, u32 step, u32 lodidx) {
    if (!mDisableSoftBody) {
        if ((mpCustomSoftBody != nullptr) && ((mpCustomSoftBody->mBuildState & 6u) == 0)) {
            return mpCustomSoftBody->callDrawPrim(pdraw, primIdx, step);
        }
    }
    return 1;
}

void cBakeModelEx::resetSoftBodyStream(cDraw* pdraw) {
    if (!mDisableSoftBody) {
        if (mpCustomSoftBody != nullptr) {
            if ((mpCustomSoftBody->mBuildState & 6u) != 0) {
                return;
            } else {
                unsigned int t0 = pdraw->mContext.layouts[1];
                if (t0 != 0) {
                    if ((pdraw->mES & 128u) != 0) {
                        u32 t1 = pdraw->mStateCuePt;
                        pdraw->mStateCue[t1].index = 1;
                        pdraw->mStateCue[t1].layout = 1;
                        pdraw->mStateCue[t1].state.crc = t0;
                        pdraw->mStateCuePt = t1 + 1u;
                    }
                    pdraw->mContext.layouts[1] = 0;
                    pdraw->mContext.sstate.modified = 1;
                    pdraw->mContext.sstate.modifiedcrc = 1;
                }
            }
        } else {
            return;
        }
    } else {
        return;
    }
    if (pdraw->mContext.gstate.offset[1] == 0) {
        if (pdraw->mContext.gstate.pvbuf[1] == nullptr) {
            if (pdraw->mContext.gstate.stride[1] == 0) {
                goto region_32df5;
            }
        }
    }
    pdraw->mContext.gstate.pvbuf[1] = nullptr;
    pdraw->mContext.gstate.stride[1] = 0;
    pdraw->mContext.gstate.offset[1] = 0;
    pdraw->mContext.gstate.modified = 1;
    region_32df5:;
    const nDraw::SHADER_STATE* v5_0;
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 25024)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 25832))) {
        v5_0 = pdraw->mDefaultStates;
    } else {
        if ((pdraw->mES & 128u) != 0) {
            u32 t2 = pdraw->mStateCuePt;
            pdraw->mStateCue[t2].index = 1564;
            pdraw->mStateCue[t2].layout = 0;
            unsigned long t3 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 25832);
            pdraw->mStateCue[t2].state = pdraw->mContext.states[1564];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
        }
        const nDraw::SHADER_STATE* v4_0 = pdraw->mDefaultStates;
        unsigned long v4_1 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 25024);
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 25832) = v4_1;
        pdraw->mContext.states[1564].crc = 1564;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        v5_0 = v4_0;
    }
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v5_0) + 26416)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 27224))) {
        return;
    } else {
        unsigned long v6_0;
        if ((pdraw->mES & 128u) == 0) {
            v6_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(v5_0) + 26416);
        } else {
            u32 t4 = pdraw->mStateCuePt;
            pdraw->mStateCue[t4].index = 1651;
            pdraw->mStateCue[t4].layout = 0;
            unsigned long t5 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 27224);
            pdraw->mStateCue[t4].state = pdraw->mContext.states[1651];
            pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
            v6_0 = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 26416);
        }
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 27224) = v6_0;
        pdraw->mContext.states[1651].crc = 1651;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
        return;
    }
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

void cBakeModelEx::setTransparencySortPolymorphic(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, uModel* pumodel) {
}

void cBakeModelEx::udpatePtr() {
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

void cBakeModelEx::issueBakedSoftModel(cDraw* pdraw, uModel* pCallerUnit, const MtVector3& cpos, u32 lod, s32 basecullmask, s32 shadow_cullmask, f32 vdist, u32 vpri, u32 spri) {
    const rModel::PRIMITIVE_INFO* pprim = getPrimitives();
    u32 prim_num = getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = getVertexBuffer();
    nDraw::Material** pmaterials = getMaterials();
    u32 draw_mode = pdraw->getDrawMode();
    __builtin_prefetch(pprim);
    if ((draw_mode & nDraw::MODE_MOTIONBLUR) != 0 && vdist > pCallerUnit->mMotionBlurDist) {
        return;
    }
    pdraw->setIndexBuffer(getIndexBuffer(), 0);
    s32 material = -1;
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
        __builtin_prefetch(pp + 2);
        if (!pCallerUnit->isPartsDisp(pp->parts_no) || !pp->disp) {
            continue;
        }
        if ((pp->lod & lod) == 0) {
            continue;
        }
        u32 mode = pp->draw_mode;
        if (pCallerUnit->mbFilpShadowCast && pCallerUnit->mIgnoreFilpShadowPartNo != pp->parts_no) {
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
            mpCustomSoftBody->callDrawPrim(pdraw, 0, 2);
            pdraw->beginMaterial(pmat);
        }
        pCallerUnit->setPrimState(pdraw, pp);
        pdraw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
        u32 sbdraw = mpCustomSoftBody->callDrawPrim(pdraw, i, 1);
        if (pmat->getDrawPass() == nDraw::PASS_OVERLAP || pmat->getDrawPass() == nDraw::PASS_TRANSPARENT) {
            if (pp->sort) {
                MtVector3 wpos;
                                if (pCallerUnit->mJointNum == 0) {
                    wpos = MtVector3(MtVector3(pp->boundary->sphere.pos).transform(pCallerUnit->mWmat));
                } else {
                    uModel::Joint* joint = pCallerUnit->getJointFromIndex(pp->boundary->joint);
                    wpos = MtVector3(MtVector3(pp->boundary->sphere.pos).transform(joint->mWmat));
                }
                pdraw->setDrawPriority(pdraw->getTransparentPriority(pdraw->getViewDistance(wpos) + pCallerUnit->mPriorityBias) | pp->alphapri);
            } else {
                pdraw->setDrawPriority(pp->alphapri + vpri);
            }
        } else {
            pdraw->setDrawPriority(spri);
        }
        pdraw->beginDraw();
        pdraw->drawIndexed(pp->index_num, pp->index_ofs, pp->index_base);
        pdraw->endDraw();
        mpCustomSoftBody->callDrawPrim(pdraw, 0, 2);
    }
    if (material >= 0) {
        pdraw->endMaterial();
    }
    pdraw->setInputLayout(0, 1);
    pdraw->setVertexBuffer(1, nullptr, 0, 0);
    pdraw->setFunction(0xC270E61Cu, 0xC270E61Cu);
    pdraw->setFunction(0x673u, 0x673u);
}

void nCEnvelope::setConvertEnvelopeLargeAllocator(void* padr, u32 size) {
    gCELAllocator = MtScalableAllocator::createAllocator("Convert Allocator", padr, size, MtScalableAllocator::DefaultAttr, 2, 1);
}

void nCEnvelope::setConvertEnvelopeSmallAllocator(void* padr, u32 size) {
    gCESAllocator = MtScalableAllocator::createAllocator("BakeModel Allocator", padr, size, MtScalableAllocator::DefaultAttr, 2, 1);
}

