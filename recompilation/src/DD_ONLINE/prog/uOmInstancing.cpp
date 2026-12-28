// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <system_error>
#include "uOmInstancing.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollisionDefine.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cInstancing.h"
#include "cOmControl.h"
#include "../../XFramework/cSwing.h"
#include "nDDOUtility.h"
#include "../../XFramework/nDrawIndexBuffer.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawResource.h"
#include "../../XFramework/nDrawVertexBuffer.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "rOmParam.h"
#include "../../XFramework/rSwingModel.h"
#include "sFlag.h"
#include "sGame.h"
#include "sOmManager.h"
#include "../../XFramework/sScene.h"
#include "../../XFramework/uBaseModel.h"
#include "uOmSwingModel.h"
#include "../../XFramework/uSwingModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uOmSwingModelInstancing::MyDTI::newInstance() const {
    return new (16u) uOmSwingModelInstancing;
}

void uOmSwingModelInstancing::move() {
    uParentuOmSwingModel::move();
    if (getModel() != nullptr) {
        rModel::MODEL_INFO ModelInfo = *getModel()->getModelInfo();
        if (sOmManager::getInstance()->mAQCLODScale > 0.0f) {
            ModelInfo.middist = 1.0f / sOmManager::getInstance()->mAQCLODScale * ModelInfo.middist;
            ModelInfo.lowdist = 1.0f / sOmManager::getInstance()->mAQCLODScale * ModelInfo.lowdist;
        }
        mInstance.updateLODParam(&ModelInfo);
        mInstance.move();
    }
}

void uOmSwingModelInstancing::drawModelNonSkinInstance(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    if (isPossibleDrawFromDrawBuffer() == false) {
        return;
    }
    if (pdraw->getDrawMode() & nDraw::MODE_MOTIONBLUR) {
        return;
    }
    
    const rModel::PRIMITIVE_INFO* pprim = pmod->getPrimitives();
    u32 prim_num = pmod->getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = pmod->getVertexBuffer();
    if (prim_num == 0) {
        return;
    }
    
    s32 material = -1;
    pdraw->setIndexBuffer(pmod->getIndexBuffer(), 0);
    
    bool light_cull = false;
    if ((mLightAttr & LIGHT_PARTS_CULLING) && (pdraw->getDrawMode() & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV | nDraw::MODE_REFRACTION))) {
        light_cull = true;
    }
    bool is_cached = mCacheMode != CACHE_NONE;
    
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
    
        if (isPartsDisp(pp->parts_no) == false || pp->disp == 0) {
            continue;
        }
        if ((pp->draw_mode & pdraw->getDrawMode()) == 0) {
            continue;
        }
    
        if (material != pp->material_no) {
            if (material >= 0) {
                pdraw->endMaterial();
            }
            material = pp->material_no;
            pdraw->beginMaterial(pmaterials[material]);
        }
    
        setPrimState(pdraw, pp);
        pdraw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
    
        if (light_cull && !is_cached) {
            MtSphere bs = pp->boundary->sphere.transform(mWmat);
            sScene::getInstance()->setLightState(pdraw, mLightGroup, mMaxLightNum, bs);
        }
    
        pdraw->beginDraw();
        drawInstance(pdraw, pp, pmaterials[pp->material_no]);
        pdraw->endDraw();
    }
    
    if (material >= 0) {
        pdraw->endMaterial();
    }
}

void uOmSwingModelInstancing::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
    if (isPossibleDrawFromDrawBuffer() == false) {
        return;
    }
    
    rSwingModel* p_swing = mSwing.getSwing();
    if (p_swing == nullptr || p_swing->mpPrimQuantInfo == nullptr) {
        drawModelNonSkinInstance(pdraw, pmod, pmaterials, cpos, basecullmask, shadow_cullmask);
        return;
    }
    
    if (pdraw->getDrawMode() & nDraw::MODE_MOTIONBLUR) {
        return;
    }
    
    const rModel::PRIMITIVE_INFO* pprim = pmod->getPrimitives();
    u32 prim_num = pmod->getPrimitiveNum();
    nDraw::VertexBuffer* pvbuf = pmod->getVertexBuffer();
    if (prim_num == 0) {
        return;
    }
    
    s32 material = -1;
    pdraw->setIndexBuffer(pmod->getIndexBuffer(), 0);
    
    bool light_cull = false;
    if ((mLightAttr & LIGHT_PARTS_CULLING) && (pdraw->getDrawMode() & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV | nDraw::MODE_REFRACTION))) {
        light_cull = true;
    }
    bool is_cached = mCacheMode != CACHE_NONE;
    
    cSwingModel::SWING_CONTEXT context;
    mSwing.initContext(context);
    
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
        mSwing.updateQuant(context, i);
    
        if (isPartsDisp(pp->parts_no) == false || pp->disp == 0) {
            continue;
        }
        if ((pp->draw_mode & pdraw->getDrawMode()) == 0) {
            continue;
        }
    
        if (material != pp->material_no || mSwing.updateCheck(context)) {
            if (material != pp->material_no) {
                if (material >= 0) {
                    pdraw->endMaterial();
                }
                material = pp->material_no;
                nDraw::Material* pm = pmaterials[material];
                pdraw->beginMaterial(pm);
                resetShaderFunction(pdraw);
            }
            mSwing.apply(pdraw, context);
        }
    
        setPrimState(pdraw, pp);
        pdraw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
    
        if (light_cull && !is_cached) {
            MtSphere bs = pp->boundary->sphere.transform(mWmat);
            sScene::getInstance()->setLightState(pdraw, mLightGroup, mMaxLightNum, bs);
        }
    
        mSwing.applyWind(pdraw, pp->boundary->aabb, context);
    
        pdraw->beginDraw();
        drawInstance(pdraw, pp, pmaterials[pp->material_no]);
        pdraw->endDraw();
    }
    
    if (material >= 0) {
        pdraw->endMaterial();
    }
    pdraw->setFunction(0xc270e61cu, 0xc270e61cu);
}

MtObject* uOmSwingInstancing::MyDTI::newInstance() const {
    return new (16u) uOmSwingInstancing;
}

void* uOmSwingInstancing::operator new(size_t sz, u32 align) {
    return uOmSwingInstancing::getAllocator()->memAlloc(sz, align, uOmSwingInstancing::DTI.getID());
}

uOmSwingInstancing::uOmSwingInstancing() {
    mWorldOffset = MtVector3::Zero;
    mHoldNum = 0;
    for (u32 i = 0; i < HOLD_MAX; i++) {
        mResID[i] = 0;
        mHoldID[i] = 0;
    }
}

uOmSwingInstancing::~uOmSwingInstancing() {
}

void uOmSwingInstancing::createProperty(MtPropertyList& s) {
    uParentuOmSwingModel::createProperty(s);
}

void uOmSwingInstancing::setup() {
    this->uOmSwingModel::setup();
    (&mInstance)->setup();
}

void uOmSwingInstancing::init(s32 omNumber) {
}

void uOmSwingInstancing::move() {
    uOmSwingModelInstancing::move();
    if (getSwing() != nullptr) {
        if (sFlag::getInstance()->chkFlag_SystemFix(5)) {
            if (sGame::getInstance()->isEventTreeHIGH()) {
                setLODType(LOD_HIGH);
            } else {
                setLODType(LOD_AUTO);
            }
        } else {
            setLODType(LOD_AUTO);
        }
    }
}

bool uOmSwingInstancing::delInstance(u64 resID) {
    if (scePthreadMutexLock(&mCS.mCSection) == 0) {
        if (mHoldNum != 0) {
            u32 v0_0 = mHoldNum;
            u32 j = 0;
            u32 v1_2;
            u32 v2_0;
            u32 v3_0;
            for (;;) {
                if (resID == mResID[j]) {
                    mInstance.delInstance(mHoldID[j]);
                    if ((j + 1u) >= mHoldNum) {
                        v2_0 = mHoldNum;
                    } else {
                        v1_2 = j;
                        for (;;) {
                            mHoldID[v1_2] = mHoldID[v1_2 + 1u];
                            mResID[v1_2] = mResID[v1_2 + 1u];
                            if ((v1_2 + 2u) < mHoldNum) {
                                v1_2 += 1u;
                            } else {
                                v2_0 = mHoldNum;
                                break;
                            }
                        }
                    }
                    mHoldNum = v2_0 - 1u;
                    v3_0 = v2_0 - 1u;
                } else {
                    v3_0 = v0_0;
                }
                if ((j + 1u) < v3_0) {
                    v0_0 = v3_0;
                    j += 1u;
                } else {
                    break;
                }
            }
        }
        if (scePthreadMutexUnlock(&mCS.mCSection) == 0) {
            return mHoldNum != 0;
        }
    }
    abort();
}

void uOmSwingInstancing::addInstance(MtMatrix* pMat, u32 MatNum, u64 resID, bool isFade) {
    if (mHoldNum + 1 >= HOLD_MAX) {
        return;
    }
    mCS.lock();
    s32 id = mInstance.getId();
    if (id >= 0) {
        mHoldID[mHoldNum] = id;
        mResID[mHoldNum] = resID;
        mHoldNum++;
        const cOmParam* pparam = nullptr;
        if (mpControl != nullptr) {
            pparam = mpControl->getOmParam();
        }
        if (pparam == nullptr && mpTree != nullptr) {
            pparam = mpTree->mpOmParam;
        }
        if (pparam != nullptr) {
            if ((pparam->mDetailBehavior & 0x20000) != 0) {
                mInstance.setCamFadeEnable(false);
            } else {
                mInstance.setCamFadeEnable(true);
            }
        }
        if (isFade) {
            mInstance.setFadeInFrame(8.0f);
            mInstance.setFadeOutFrame(8.0f);
        } else {
            mInstance.setFadeInFrame(0.0f);
            mInstance.setFadeOutFrame(0.0f);
        }
        mInstance.addInstance(id, pMat, MatNum, isFade);
    }
    mCS.unlock();
}

void uOmSwingInstancing::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWmat.m[3] += MtVector4(offset, 0.0f);
    if (mpParent == nullptr) {
        mPos += offset;
    }
    mWorldOffset = offset;
    mWorldAbsOffset = absolute_offset;
}

const MtDTI& uOmSwingModelInstancing::getDTI() const {
    return uOmSwingModelInstancing::DTI;
}

const MtDTI& uOmSwingInstancing::getDTI() const {
    return uOmSwingInstancing::DTI;
}

inline uOmSwingModelInstancing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmSwingModelInstancing::MyDTI uOmSwingModelInstancing::DTI("uOmSwingModelInstancing", &::uOmSwingModel::DTI, 10160ul, 0u, 0u);

inline uOmSwingInstancing::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uOmSwingInstancing::MyDTI uOmSwingInstancing::DTI("uOmSwingInstancing", &::uOmSwingModelInstancing::DTI, 22496ul, 0u, 0u);

template void uInstancing<uOmSwingModel, cInstancingFromMatrices>::createProperty(MtPropertyList&);

template void uInstancing<uOmSwingModel, cInstancingFromMatrices>::kill();

template void uInstancing<uOmSwingModel, cInstancingFromMatrices>::move();

template void uInstancing<uOmSwingModel, cInstancingFromMatrices>::setup();

template void uInstancing<uOmSwingModel, cInstancingFromMatrices>::sync();

template uInstancing<uOmSwingModel, cInstancingFromMatrices>::~uInstancing();

