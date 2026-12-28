// Reconstructed from the game's DWARF debug information.
#include <new>
#include <algorithm>
#include <sce_atomic.h>
#include <string.h>
#include "uBaseModel.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawCommandCache.h"
#include "nDrawConstantTable.h"
#include "nDrawMaterial.h"
#include "nDrawMaterialNull.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"
#include "rMaterial.h"
#include "rModel.h"
#include "sCamera.h"
#include "sMain.h"
#include "sRender.h"
#include "sScene.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uBaseModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uBaseModel::MyDTI uBaseModel::DTI("uBaseModel", &::uCoord::DTI, 4528ul, 0u, 0u);

MtObject* uBaseModel::MyDTI::newInstance() const {
    return new (16u) uBaseModel;
}

void* uBaseModel::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uBaseModel::DTI)->memAlloc(sz, align, uBaseModel::DTI.mID);
}

void uBaseModel::usage() {
}

static auto ddon_emit_0x01b5d260 __attribute__((used)) = &uBaseModel::setDissolveEnable;

uBaseModel::~uBaseModel() {
    releaseMaterial();
    if (mpMaterialData != nullptr) {
        mpMaterialData->release();
        mpMaterialData = nullptr;
    }
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    clearCommandCache();
}

void uBaseModel::clearCommandCache() {
    for (u32 i = 0; i < 96; i++) {
        if (mCache[i].p_command != nullptr) {
            mCache[i].p_command->release();
            mCache[i].p_command = nullptr;
        }
    }
    memset(mCache, 0, sizeof(mCache));
    mUseCacheNum = 0;
    mMsxUseCacheNum = 0;
    for (u32 i = 0; i < 96; i++) {
        mCache[i].lock_key = CACHE::UNLOCK_KEY;
    }
}

MT_CTSTR uBaseModel::getName() {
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

void uBaseModel::setModel(rModel* pmod) {
    if (mpModel == pmod) {
        return;
    }
    
    if (mpModel != nullptr) {
        mpModel->release();
        mpModel = nullptr;
    }
    clearCommandCache();
    if (pmod != nullptr) {
        pmod->addRef();
    }
    releaseMaterial();
    
    nDraw::Material** pmaterials = nullptr;
    u32 material_num = 0;
    if (pmod != nullptr) {
        material_num = pmod->getMaterialNum();
        if (material_num <= 4) {
            pmaterials = mpMaterialStack;
        } else {
            pmaterials = static_cast<nDraw::Material**>(getAllocator()->memAlloc(sizeof(nDraw::Material*) * material_num, 16));
        }
        memset(pmaterials, 0, sizeof(nDraw::Material*) * material_num);
    
        u32 no = 0;
        for (u32 i = 0; i < pmod->mPartsNum; i++) {
            no = std::max(no, pmod->mPartsInfo[i].no);
        }
        mPartsDispMax = std::min((no / 32 + 1) * 4, 64u);
    
        rModel::MODEL_INFO* pmi = &pmod->mModelInfo;
        mLODLowDist = static_cast<s32>(pmi->lowdist * 1.7f);
        mLODMidDist = static_cast<s32>(pmi->middist * 1.7f);
        mMatrixPalletEnable = 0;
    } else {
        mMatrixPalletEnable = 0;
        mPartsDispMax = 0;
        mLODLowDist = 1000.0f;
        mLODMidDist = 3000.0f;
    }
    mpMaterials = pmaterials;
    mMaterialNum = material_num;
    mpModel = pmod;
    
    for (u32 i = 0; i < mMaterialNum; i++) {
        resetMaterial(i);
    }
}

void uBaseModel::resetAllMaterial() {
    u32 i = 0;
    if (mMaterialNum != 0) {
        do {
            resetMaterial(i);
            i += 1u;
        } while (i < mMaterialNum);
    }
}

void uBaseModel::setMaterialData(rMaterial* pmat) {
    if (pmat == mpMaterialData) {
        return;
    }
    if (mpMaterialData != nullptr) {
        mpMaterialData->release();
        mpMaterialData = nullptr;
    }
    mpMaterialData = pmat;
    if (pmat != nullptr) {
        pmat->addRef();
    }
    if (mMaterialNum == 0) {
        return;
    }
    unsigned int i3 = 0;
    do {
        resetMaterial(i3);
        i3 += 1u;
    } while (i3 < mMaterialNum);
}

void uBaseModel::updateBoundary() {
    if (mpModel != nullptr) {
        MtVector3 pos = mpModel->getBoundingSphere().pos;
        MtAABB aabb = mpModel->getBoundingBox();
        pos = pos.transform(mWmat);
        mBoundingSphere.pos = pos;
        f32 scale = mScale.y > mScale.x ? mScale.y : mScale.x;
        scale = mScale.z > scale ? mScale.z : scale;
        mBoundingSphere.r = mpModel->getBoundingSphere().r * scale;
        MtMatrix m = mWmat;
        m.setPos(aabb.getCenter().transform(mWmat));
        mBoundingBox.extent = aabb.getExtent();
        mBoundingBox.coord = m;
        mLightReciver.pos = pos;
    }
}

u64 uBaseModel::getSystemUnitGroup() const {
    return 32;
}

void uBaseModel::move() {
    updateViewDraw();
    updateLocalMatrix();
    updateWorldMatrix();
    updateCommandCacheLevel();
}

void uBaseModel::updateViewDraw() {
    if (!isDraw()) {
        mViewDraw = 0;
        mViewDrawNew = getDrawView();
        mViewDrawUpdate = 0;
        return;
    }
    if (mViewDrawUpdate) {
        mViewDraw = mViewDrawNew;
        mViewDrawNew = getDrawView();
        mViewDrawUpdate = 0;
    }
    mViewDraw &= getDrawView();
    for (u32 i = 0; i < 8; i++) {
        if (!sCamera::getInstance()->getViewport(static_cast<sCamera::VIEWPORT_NO>(i))->isVisible()) {
            mViewDraw &= ~(1u << i);
        }
    }
}

void uBaseModel::updateCommandCacheLevel() {
    if (!mCommandCacheOffOld && mCommandCacheOffNow) {
        setCacheMode(CACHE_NONE);
    }
    if (mCommandCacheOffOld && !mCommandCacheOffNow) {
        setCacheMode(CACHE_LEVEL1);
    }
    mCommandCacheOffOld = mCommandCacheOffNow;
    mCommandCacheOffNow = false;
}

void uBaseModel::moveAfter() {
    if (mpModel != nullptr) {
        if (mMaterialNum != 0) {
            u32 v0_0 = mMaterialNum;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mpMaterials[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    mpMaterials[i0_3]->update(mDeltaTime);
                    bool t0 = mpMaterials[i0_3]->nDraw::Material::isCBuffer();
                    mMaterialCBuffer = static_cast<u32>(static_cast<unsigned long>(mMaterialCBuffer) | static_cast<unsigned long>(t0));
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
    }
}

MtUI* uBaseModel::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

void uBaseModel::createProperty(MtPropertyList& s) {
    uCoord::createProperty(s);
    
    s << MtProperty(this, "mpModel", "resource", reinterpret_cast<MT_MFUNC>(&uBaseModel::getModel), reinterpret_cast<MT_MFUNC>(&uBaseModel::setModel), 0, nullptr, nullptr);
    s << MtProperty(this, "mpMaterialData", "resource", reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaterialData), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMaterialData), 0, nullptr, nullptr);
    s << MtProperty(this, "mMaterialIndexDirect", &mMaterialIndexDirect, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mViewDraw", reinterpret_cast<MT_MFUNC>(&uBaseModel::getViewDraw), nullptr, MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "AllOn", reinterpret_cast<MT_MFUNC32>(&uBaseModel::setPartsDispAll), 0, 1);
    s << MtProperty(this, "AllOff", reinterpret_cast<MT_MFUNC32>(&uBaseModel::setPartsDispAll), 0, 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "PartsDisp", reinterpret_cast<MT_MFUNC>(&uBaseModel::isPartsDisp), reinterpret_cast<MT_MFUNC>(&uBaseModel::setPartsDisp), MtProperty::ATTR_ARRAY | MtProperty::ATTR_DYNAMIC, reinterpret_cast<MT_MFUNC>(&uBaseModel::getPartsNum), reinterpret_cast<MT_MFUNC>(&uBaseModel::setPartsNum));
    s << MtProperty(this, "mLightGroup", &mLightGroup, MtProperty::ATTR_UI_SEPARATE, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mLightAttr", reinterpret_cast<MT_MFUNC>(&uBaseModel::getLightAttr), reinterpret_cast<MT_MFUNC>(&uBaseModel::setLightAttr), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "mMaxLightNum", reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaxLightNum), reinterpret_cast<MT_MFUNC>(static_cast<void (uBaseModel::*)(u32)>(&uBaseModel::setMaxLightNum)), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "LightReciver", &mLightReciver.r, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "mMultiShadowReceive", reinterpret_cast<MT_MFUNC>(&uBaseModel::isMultiShadowReceive), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMultiShadowReceive), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "mMaxNumGroup0MultiShadowReceive", reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaxNumGroup0MultiShadowReceive), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMaxNumGroup0MultiShadowReceive), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "mMaxNumGroup1MultiShadowReceive", reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaxNumGroup1MultiShadowReceive), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMaxNumGroup1MultiShadowReceive), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mAmbientMask", &mAmbientMask, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_S32, "mVFCullLevel", reinterpret_cast<MT_MFUNC>(&uBaseModel::getVFCullLevel), reinterpret_cast<MT_MFUNC>(&uBaseModel::setVFCullLevel), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "mLODType", reinterpret_cast<MT_MFUNC>(&uBaseModel::getLODType), reinterpret_cast<MT_MFUNC>(&uBaseModel::setLODType), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "mZPrepassDist", reinterpret_cast<MT_MFUNC>(&uBaseModel::getZPrepassDist), reinterpret_cast<MT_MFUNC>(&uBaseModel::setZPrepassDist), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mLODLowDist", &mLODLowDist, 0, 0);
    s << MtProperty(this, "mLODMidDist", &mLODMidDist, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mDrawPriority", reinterpret_cast<MT_MFUNC>(&uBaseModel::getDrawPriority), reinterpret_cast<MT_MFUNC>(&uBaseModel::setDrawPriority), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "mPriorityBias", reinterpret_cast<MT_MFUNC>(&uBaseModel::getPriorityBias), reinterpret_cast<MT_MFUNC>(&uBaseModel::setPriorityBias), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "mShaderQuality", reinterpret_cast<MT_MFUNC>(&uBaseModel::getShaderQuality), reinterpret_cast<MT_MFUNC>(&uBaseModel::setShaderQuality), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "mTransparency", &mTransparency, 0, 0);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "mFlatTransparency", reinterpret_cast<MT_MFUNC>(&uBaseModel::isFlatTransparency), reinterpret_cast<MT_MFUNC>(&uBaseModel::setFlatTransparency), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "mDissolveEnable", reinterpret_cast<MT_MFUNC>(&uBaseModel::getDissolveEnable), reinterpret_cast<MT_MFUNC>(&uBaseModel::setDissolveEnable), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "mFixPosition", reinterpret_cast<MT_MFUNC>(&uBaseModel::isFixPosition), reinterpret_cast<MT_MFUNC>(&uBaseModel::setFixPosition), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "mShaderAttributes", reinterpret_cast<MT_MFUNC>(&uBaseModel::isShaderAttributes), reinterpret_cast<MT_MFUNC>(&uBaseModel::setShaderAttributes), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "mCacheMode", reinterpret_cast<MT_MFUNC>(&uBaseModel::getCacheMode), reinterpret_cast<MT_MFUNC>(&uBaseModel::setCacheMode), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, "Clear Cache", static_cast<MT_MFUNC>(&uBaseModel::clearCommandCache), 0);
    s << MtProperty(this, MtProperty::TYPE_U32, "mDebugFlags", reinterpret_cast<MT_MFUNC>(&uBaseModel::getDebugFlags), reinterpret_cast<MT_MFUNC>(&uBaseModel::setDebugFlags), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_CLASSREF, "mpMaterials", reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaterial), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMaterial), MtProperty::ATTR_READONLY | MtProperty::ATTR_NOSERIALIZE | MtProperty::ATTR_ARRAY | MtProperty::ATTR_DYNAMIC, reinterpret_cast<MT_MFUNC>(&uBaseModel::getMaterialNum), reinterpret_cast<MT_MFUNC>(&uBaseModel::setMaterialNum));
    s << MtProperty(this, "Reset All Material", static_cast<MT_MFUNC>(&uBaseModel::resetAllMaterial), 0);
    s << MtProperty(this, "mbFilpShadowCast", &mbFilpShadowCast, 0, 0);
    s << MtProperty(this, "mIgnoreFilpShadowPartNo", &mIgnoreFilpShadowPartNo, 0, 0);
}

static auto ddon_emit_0x01b5d290 __attribute__((used)) = &uBaseModel::getModel;

static auto ddon_emit_0x01b5d2a0 __attribute__((used)) = &uBaseModel::getMaterialData;

static auto ddon_emit_0x01b5d2b0 __attribute__((used)) = &uBaseModel::getViewDraw;

u32 uBaseModel::getPartsNum() {
    return 512;
}

void uBaseModel::setPartsNum(u32) {
}

static auto ddon_emit_0x01b5d3c0 __attribute__((used)) = &uBaseModel::getLightAttr;

static auto ddon_emit_0x01b5d3d0 __attribute__((used)) = &uBaseModel::setLightAttr;

static auto ddon_emit_0x01b5d3f0 __attribute__((used)) = &uBaseModel::getMaxLightNum;

static auto ddon_emit_0x01b5d430 __attribute__((used)) = &uBaseModel::isMultiShadowReceive;

static auto ddon_emit_0x01b5d440 __attribute__((used)) = &uBaseModel::setMultiShadowReceive;

static auto ddon_emit_0x01b5d460 __attribute__((used)) = &uBaseModel::getMaxNumGroup0MultiShadowReceive;

static auto ddon_emit_0x01b5d470 __attribute__((used)) = &uBaseModel::setMaxNumGroup0MultiShadowReceive;

static auto ddon_emit_0x01b5d490 __attribute__((used)) = &uBaseModel::getMaxNumGroup1MultiShadowReceive;

static auto ddon_emit_0x01b5d4a0 __attribute__((used)) = &uBaseModel::setMaxNumGroup1MultiShadowReceive;

static auto ddon_emit_0x01b5d4d0 __attribute__((used)) = &uBaseModel::getVFCullLevel;

static auto ddon_emit_0x01b5d4e0 __attribute__((used)) = &uBaseModel::setVFCullLevel;

static auto ddon_emit_0x01b5d510 __attribute__((used)) = &uBaseModel::getLODType;

static auto ddon_emit_0x01b5d520 __attribute__((used)) = &uBaseModel::setLODType;

static auto ddon_emit_0x01b5d550 __attribute__((used)) = &uBaseModel::getZPrepassDist;

static auto ddon_emit_0x01b5d560 __attribute__((used)) = &uBaseModel::setZPrepassDist;

static auto ddon_emit_0x01b5d570 __attribute__((used)) = &uBaseModel::getDrawPriority;

static auto ddon_emit_0x01b5d580 __attribute__((used)) = &uBaseModel::setDrawPriority;

static auto ddon_emit_0x01b5d590 __attribute__((used)) = &uBaseModel::getPriorityBias;

static auto ddon_emit_0x01b5d5a0 __attribute__((used)) = &uBaseModel::setPriorityBias;

static auto ddon_emit_0x01b5d5d0 __attribute__((used)) = &uBaseModel::getShaderQuality;

static auto ddon_emit_0x01b5d5e0 __attribute__((used)) = &uBaseModel::setShaderQuality;

static auto ddon_emit_0x01b5d610 __attribute__((used)) = &uBaseModel::isFlatTransparency;

static auto ddon_emit_0x01b5d620 __attribute__((used)) = &uBaseModel::setFlatTransparency;

static auto ddon_emit_0x01b5d650 __attribute__((used)) = &uBaseModel::getDissolveEnable;

static auto ddon_emit_0x01b5d660 __attribute__((used)) = &uBaseModel::isFixPosition;

static auto ddon_emit_0x01b5d670 __attribute__((used)) = &uBaseModel::setFixPosition;

static auto ddon_emit_0x01b5d6a0 __attribute__((used)) = &uBaseModel::isShaderAttributes;

static auto ddon_emit_0x01b5d6b0 __attribute__((used)) = &uBaseModel::setShaderAttributes;

static auto ddon_emit_0x01b5d6e0 __attribute__((used)) = &uBaseModel::getCacheMode;

void uBaseModel::setCacheMode(uBaseModel::CACHE_MODE v) {
    if (mCacheMode != v) {
        mCacheMode = v;
        clearCommandCache();
    }
}

u32 uBaseModel::getDebugFlags() const {
    return mDebugFlags;
}

static auto ddon_emit_0x01b5d700 __attribute__((used)) = &uBaseModel::setDebugFlags;

nDraw::Material* uBaseModel::getMaterial(u32 index) {
    return mpMaterials[index];
}

void uBaseModel::setMaterial(nDraw::Material* pmaterial, u32 index) {
    if (mpMaterials[index] != pmaterial) {
        if (mpMaterials[index] != nullptr) {
            mpMaterials[index]->release();
            mpMaterials[index] = nullptr;
        }
        mpMaterials[index] = pmaterial;
        if (pmaterial != nullptr) {
            pmaterial->addRef();
        }
        clearCommandCache();
    }
}

static auto ddon_emit_0x01b5d730 __attribute__((used)) = &uBaseModel::getMaterialNum;

void uBaseModel::setMaterialNum(u32) {
}

void uBaseModel::resetMaterial(u32 index) {
    if (mpModel == nullptr) {
        return;
    }
    if (mpMaterials[index] != nullptr) {
        mpMaterials[index]->release();
        mpMaterials[index] = nullptr;
    }
    nDraw::Material* pmat = nullptr;
    if (mpMaterialData != nullptr) {
        if (mMaterialIndexDirect) {
            rMaterial* prMaterial = mpModel->getMaterialResource();
            if (prMaterial != nullptr) {
                u32 idx = prMaterial->getMaterialIndexFromName(mpModel->getMaterialName(index));
                if (idx != 0x7fffffffu) {
                    pmat = mpMaterialData->getMaterial(idx);
                }
            }
        } else {
            pmat = mpMaterialData->getMaterial(mpModel->getMaterialName(index));
        }
        if (pmat != nullptr) {
            mpMaterials[index] = pmat->duplicate();
        } else {
            mpMaterials[index] = new (16u) nDraw::MaterialNull();
        }
    } else {
        if (mpMaterials[index] != nullptr) {
            mpMaterials[index]->release();
            mpMaterials[index] = nullptr;
        }
        mpMaterials[index] = mpModel->getMaterial(index)->duplicate();
    }
    clearCommandCache();
    if (mpMaterials[index]->getFunction(0x5e6c5642u) == 0x3f76564cu || mpMaterials[index]->getFunction(0x5e6c5642u) == 0xe1ee164du) {
        mVtxDisplacementWaveEnable = 1;
    }
    if (mpMaterials[index]->getFunction(0x5e6c5642u) == 0xb872264fu) {
        mVtxDisplacementExpEnable = 1;
    }
    mpMaterials[index]->setLegacyAnimation(false);
}

bool uBaseModel::getBoundary(MtSphere* pdst) {
    if (mpModel != nullptr) {
        pdst->pos.x = mBoundingSphere.pos.x;
        pdst->pos.y = mBoundingSphere.pos.y;
        pdst->pos.z = mBoundingSphere.pos.z;
        pdst->r = mBoundingSphere.r;
        return true;
    } else {
        return false;
    }
}

void uBaseModel::updateWorldMatrix() {
    uCoord::updateWorldMatrix();
    if (mWmat.m[0] == MtVector4::AxisX && mWmat.m[1] == MtVector4::AxisY && mWmat.m[2] == MtVector4::AxisZ) {
        mVFCullScale = 0;
        mVFCullRotate = 0;
        if (mWmat.m[3] == MtVector4::AxisW) {
            mVFCullTranslate = 0;
        } else {
            mVFCullTranslate = 1;
        }
    } else {
        mVFCullScale = 1;
        mVFCullRotate = 1;
        if (mWmat.m[3] == MtVector4::AxisW) {
            mVFCullTranslate = 0;
        } else {
            mVFCullTranslate = 1;
        }
    }
    if (mpModel != nullptr) {
        const MtAABB aabb = mpModel->getBoundingBox();
        MtVector3 pos;
        pos = mpModel->getBoundingSphere().getPosFast().transform(mWmat);
        mBoundingSphere.pos = pos;
        const f32 scale_xy = mScale.x < mScale.y ? mScale.y : mScale.x;
        mBoundingSphere.r = mpModel->getBoundingSphere().r * (scale_xy < mScale.z ? mScale.z : scale_xy);
        const MtVector4 center = aabb.getCenter().transform(mWmat);
        MtMatrix coord = mWmat;
        coord.m[3] = MtVector4(center.x, center.y, center.z, 1.0f);
        mBoundingBox = MtOBB(aabb.getExtent(), coord);
        mLightReciver.pos = pos;
    }
}

s32 uBaseModel::cullingModel(cDraw* pdraw) {
    if (static_cast<s32>(mVFCullLevel) == 0) {
        return 63;
    }
    s32 cullmask = pdraw->intersectSphere(mBoundingSphere);
    if (cullmask >= 0) {
        if (pdraw->cullingSphere(mBoundingSphere)) {
            return -1;
        }
        if (cullmask > 0 && cullmask != 63) {
            cullmask = pdraw->intersectOBB(mBoundingBox, cullmask);
        }
        if (cullmask >= 0) {
            if (pdraw->cullingOBB(mBoundingBox)) {
                return -1;
            }
            if (cullmask > 0 && static_cast<s32>(mVFCullLevel) == 1) {
                return 63;
            }
        }
    }
    return cullmask;
}

__attribute__((weak)) s32 uBaseModel::cullingNonSkin(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, s32 basecullmask) {
    DDON_STUB("uBaseModel::cullingNonSkin")
    return {};
}

MtVector3 uBaseModel::calcBaseCenterPos() {
    MtVector3 cpos = mBoundingSphere.pos;
    uCoord* pp = mpParent;
    while (pp != nullptr) {
        uCoord* pnp = pp->getParent();
        if (pnp == nullptr) {
            MtSphere sphere;
            if (pp->getBoundary(&sphere)) {
                cpos = sphere.pos;
            }
            break;
        }
        pp = pnp;
    }
    return cpos;
}

__attribute__((weak)) s32 uBaseModel::setupShadow(cDraw* pdraw) {
    DDON_STUB("uBaseModel::setupShadow")
    return {};
}

void uBaseModel::setPrimState(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp) {
    static const SO_HANDLE lightmask[4] = {0x795f9593u, 0x6ae3d791u, 0x19eab792u, 0xd4a85793u};
    
    if (pdraw->getScene() != nullptr && (mDrawMode & pp->draw_mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV))) {
        u32 func_pos = 0;
        bool transparent = false;
        nDraw::PASS_TYPE pass = pdraw->getDrawPass();
        if (pdraw->getScene()->getAttributes() & 4) {
            if (pass == nDraw::PASS_TRANSPARENT) {
                if (mMultiShadowReceive) {
                    if (mDrawMode & nDraw::MODE_SHADOW0_RECV) {
                        func_pos = (mDrawMode & nDraw::MODE_SHADOW1_RECV) ? 3 : 1;
                    } else {
                        func_pos = 2;
                    }
                } else {
                    transparent = true;
                }
            }
            pdraw->setFunction(0xea1ac58cu, lightmask[func_pos]);
    
            nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x227u, false);
            if (pct != nullptr) {
                                MtVector3 selector;
                selector.x = (mDrawMode & nDraw::MODE_SHADOW0_RECV) ? 1.0f : 0.0f;
                selector.y = (mDrawMode & nDraw::MODE_SHADOW1_RECV) ? 1.0f : 0.0f;
                selector.z = transparent ? 1.0f : 0.0f;
                pct->setVectorF(0x800u, &selector.x);
                pct->setScalarF(0x3000u, 1.0f);
            }
            pdraw->endConstantBuffer(0x227u);
        } else if (pass == nDraw::PASS_TRANSPARENT) {
            if (mDrawMode & nDraw::MODE_SHADOW0_RECV) {
                pdraw->setFunction(0xea1ac58cu, 0xb9fe26f1u);
            } else {
                pdraw->setFunction(0xea1ac58cu, 0xcaf746f2u);
            }
        } else {
            if (mDrawMode & nDraw::MODE_SHADOW0_RECV) {
                pdraw->setFunction(0xea1ac58cu, 0x6e49a6efu);
            } else {
                pdraw->setFunction(0xea1ac58cu, 0x1d40c6f0u);
            }
        }
    } else {
        pdraw->setFunction(0xea1ac58cu, lightmask[0]);
    
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x227u, false);
        if (pct != nullptr) {
            MtVector3 selector(0.0f, 0.0f, 0.0f);
            pct->setVectorF(0x800u, &selector.x);
            pct->setScalarF(0x3000u, 0.0f);
        }
        pdraw->endConstantBuffer(0x227u);
    }
    
    pdraw->setInputLayout(pp->inputlayout, 0);
    pdraw->setPrimitiveTopology(static_cast<nDraw::PRIMITIVE_TOPOLOGY>(pp->topology));
    
    if (pp->inputlayout == 0x2f55c03du || pp->inputlayout == 0x4325a03eu) {
        pdraw->setFunction(0x61au, 0x5cc2d61bu);
    } else {
        pdraw->setFunction(0x61au, 0x61au);
    }
    
    switch (pp->weight_num) {
        case 0:
            break;
        case 1:
            pdraw->setFunction(0x50au, 0xf68ac50cu);
            pdraw->setFunction(0x512u, 0xc2efc514u);
            break;
        case 2:
            pdraw->setFunction(0x50au, 0x7723150du);
            pdraw->setFunction(0x512u, 0x43461515u);
            break;
        case 3:
        case 4:
            pdraw->setFunction(0x50au, 0x21d7b50fu);
            pdraw->setFunction(0x512u, 0x21770517u);
            break;
        default:
            if (pp->inputlayout == 0x2f55c03du) {
                pdraw->setFunction(0x50au, 0x21d7b50fu);
                pdraw->setFunction(0x512u, 0x21770517u);
            } else {
                pdraw->setFunction(0x50au, 0x8a480511u);
                pdraw->setFunction(0x512u, 0x8ae8b519u);
            }
            break;
    }
}

void uBaseModel::drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask) {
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
    
    f32 bias = mPriorityBias;
    f32 vdist = pdraw->getViewDistance(cpos);
    u32 lod = getLODLevel(static_cast<s32>(pdraw->getLODDistance(cpos)));
    u32 vpri = pdraw->getTransparentPriority(bias + vdist + mBoundingSphere.r);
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
    
    bool light_cull = false;
    if (mLightAttr & LIGHT_PARTS_CULLING) {
        light_cull = (pdraw->getDrawMode() & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV | nDraw::MODE_REFRACTION)) != 0;
    }
    
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
    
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
        if ((mode & pdraw->getDrawMode()) == 0) {
            continue;
        }
        if (basecullmask != 0x3f && cullingNonSkin(pdraw, pp, basecullmask) < 0) {
            continue;
        }
    
        if (material != pp->material_no) {
            if (material >= 0) {
                pdraw->endMaterial();
            }
            material = pp->material_no;
            pdraw->beginMaterial(pmaterials[material]);
            if (pdraw->getDrawMode() == nDraw::MODE_ZPREPASS) {
                pdraw->setBlendState(0x193u, MtColor::White);
            }
        }
    
        setPrimState(pdraw, pp);
        pdraw->setVertexBuffer(0, pvbuf, pp->vertex_stride, pp->vertex_base);
    
        if (isPrioAttrTransparency(pdraw)) {
                        if (pp->sort) {
                MtVector3 wpos = MtVector3(pp->boundary->sphere.pos).transform(mWmat);
                pdraw->setDrawPriority((pdraw->getTransparentPriority(bias + pdraw->getViewDistance(wpos)) | pp->alphapri) + getAddTransparentDrawPriority());
            } else {
                pdraw->setDrawPriority((vpri | pp->alphapri) + getAddTransparentDrawPriority());
            }
        } else {
            pdraw->setDrawPriority(spri + pp->alphapri);
        }
    
        if (light_cull) {
            MtSphere bs = pp->boundary->sphere.transform(mWmat);
            sScene::getInstance()->setLightState(pdraw, mLightGroup, mMaxLightNum, bs);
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

void uBaseModel::cancelState(cDraw* pdraw) {
    if ((((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(&pdraw->mObjectInfos[pdraw->mContext.states[1489].crc & 4095u]) + 0)) * 4096u) | (pdraw->mContext.states[1489].crc & 4095u)) == 0x782055D1) {
        return;
    }
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23824)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632))) {
        return;
    }
    if ((pdraw->mES & 128u) != 0) {
        u32 t0 = pdraw->mStateCuePt;
        pdraw->mStateCue[t0].index = 1489;
        pdraw->mStateCue[t0].layout = 0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632);
        pdraw->mStateCue[t0].state = pdraw->mContext.states[1489];
        pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23824);
        pdraw->mContext.states[1489].crc = 1489;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 24632) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 23824);
        pdraw->mContext.states[1489].crc = 1489;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
}

bool uBaseModel::isPrioAttrTransparency(cDraw* pDraw) {
    if ((pDraw->mContext.pass & 31u) != 15) {
        if ((pDraw->mContext.pass & 31u) != 17) {
            return false;
        }
    }
    return true;
}

void uBaseModel::draw(cDraw* pdraw) {
    cancelState(pdraw);
    getName();
    if (pdraw->getDrawMode() & nDraw::MODE_DEFAULT) {
        norViewDraw(1u << pdraw->getDrawView());
    }
    if (mpModel == nullptr || mTransparency == 0.0f) {
        return;
    }
    s32 cullmask = cullingModel(pdraw);
    if (cullmask < 0) {
        return;
    }
    MtSphere sphere;
    MtVector3 cpos = mBoundingSphere.getPosFast();
    uCoord* proot = getParent();
    while (proot != nullptr) {
        if (proot->getParent() == nullptr) {
            if (proot->getBoundary(&sphere)) {
                cpos = sphere.getPosFast();
            }
            break;
        }
        proot = proot->getParent();
    }
    setCommonState(pdraw);
    s32 shadow_cullmask = setupShadow(pdraw);
    drawModel(pdraw, mpModel, mpMaterials, cpos, cullmask, shadow_cullmask);
    pdraw->setFunction(0x565u, 0x565u);
    pdraw->setTexture(0x39Bu, nullptr);
    if (getDissolveEnable()) {
        pdraw->setFunction(0x5DBu, 0x950A65DDu);
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x23Au, true);
        pct->setScalarF(0x2000u, 0.0f);
        pdraw->endConstantBuffer(0x23Au);
    }
    if (pdraw->getDrawMode() & nDraw::MODE_DEFAULT) {
        orViewDraw(1u << pdraw->getDrawView());
    }
}

uBaseModel::CACHE_TYPE uBaseModel::getCommandCache(cDraw* pdraw) {
    CACHE_TYPE cache = MAX_CACHE;
    if (mCacheMode != CACHE_NONE) {
        if (pdraw->getDrawMode() & nDraw::MODE_DEFAULT) {
            cache = CACHE_DEFAULT;
        } else if (pdraw->getDrawMode() & nDraw::MODE_SHADOW0_CAST) {
            cache = CACHE_SHADOW0_CAST;
        } else if (pdraw->getDrawMode() & nDraw::MODE_SHADOW1_CAST) {
            cache = CACHE_SHADOW1_CAST;
        } else if (pdraw->getDrawMode() & nDraw::MODE_SHADOW0_RECV) {
            cache = CACHE_SHADOW0_RECV;
        } else if (pdraw->getDrawMode() & nDraw::MODE_SHADOW1_RECV) {
            cache = CACHE_SHADOW1_RECV;
        }
    }
    return cache;
}

void uBaseModel::cullingCommandCache(cDraw* pdraw, nDraw::CommandCache* pcache, rModel* pmod, s32 basecullmask, u32 lod) {
    const rModel::PRIMITIVE_INFO* pprim = pmod->mPrimitiveInfo;
    u32 prim_num = pmod->mPrimitiveNum;
    u32 tag_index = 0;
    for (u32 i = 0; i < prim_num; i++) {
        const rModel::PRIMITIVE_INFO* pp = &pprim[i];
        if (!isPartsDisp(pp->parts_no)) {
            continue;
        }
        if (!pp->disp) {
            continue;
        }
        if (!(pp->draw_mode & pdraw->getDrawMode())) {
            continue;
        }
        if (!(pp->lod & lod)) {
            continue;
        }
        u32 mode = pp->draw_mode;
        if (mbFilpShadowCast && mIgnoreFilpShadowPartNo != pp->parts_no) {
            mode ^= (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST);
        }
        if (!(mode & pdraw->getDrawMode())) {
            continue;
        }
        const s32 mask = (basecullmask == 63) ? basecullmask : cullingNonSkin(pdraw, pp, basecullmask);
        const u32 idx = tag_index++;
        const u32 word = idx >> 5;
        const u32 bit = 1 << (idx & 31);
        if (mask >= 0) {
            pcache->mVisibleFlags[word] |= bit;
        } else {
            pcache->mVisibleFlags[word] &= ~bit;
        }
    }
}

void uBaseModel::setCommonState(cDraw* pdraw) {
    u32 old_frame_count = sceAtomicCompareAndSwap32(reinterpret_cast<volatile s32*>(&mMaterialAnimationFlag), mMaterialAnimationFlag, sRender::getInstance()->getFrameCount());
    if (mMaterialAnimationFlag != old_frame_count) {
        nDraw::Material** pmaterials = mpMaterials;
        for (u32 im = 0; im < mMaterialNum; im++) {
            pmaterials[im]->duplicateAnimationCBuffer();
        }
    }
    
    if (mFixPosition) {
        pdraw->setFunction(0x50au, 0x50au);
    } else {
        pdraw->setFunction(0x50au, 0xd3d3750bu);
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x173u, false);
        if (pct != nullptr) {
            pct->setMatrixF(0xE00u, mWmat.transpose());
        }
        pdraw->endConstantBuffer(0x173u);
    }
    pdraw->setFunction(0x61cu, 0x61cu);
    
    if (pdraw->getScene() != nullptr) {
        pdraw->setTexture(0xc496e377u, pdraw->getScene()->getTexture(nDraw::PASS_LIGHT_MASK));
    } else {
        pdraw->setTexture(0xc496e377u, nullptr);
    }
    
    if (pdraw->getDrawMode() & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV | nDraw::MODE_REFRACTION)) {
        MtSphere bsphere = mLightReciver;
        if (mLightAttr & LIGHT_PARENT_RECIVER) {
            if (mpParent != nullptr) {
                bsphere = static_cast<uBaseModel*>(mpParent)->mLightReciver;
            }
        }
        u32 ambient_type = 5;
        if (mLightAttr & LIGHT_SHADOW_REGION) {
            ambient_type |= 2;
        }
        sScene::getInstance()->setAmbientState(pdraw, mLightGroup, ambient_type, bsphere);
        sScene::getInstance()->setLightState(pdraw, mLightGroup, mMaxLightNum, mBoundingSphere);
    }
    
    pdraw->setTransparency(mTransparency);
    if (pdraw->getScene() != nullptr) {
        pdraw->setTexture(0x377b633au, pdraw->getScene()->getDepthTexture());
    } else {
        pdraw->setTexture(0x377b633au, nullptr);
    }
    pdraw->setFunction(0x5dbu, 0x950a65ddu);
    pdraw->setTexture(0x45fbb386u, sScene::getInstance()->getSysTextureHandle(8u));
    {
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x23au, true);
        pct->setScalarF(0x2000u, 0.0f);
        pdraw->endConstantBuffer(0x23au);
    }
    
    if (mDissolveEnable && !(pdraw->getDrawMode() & (nDraw::MODE_SHADOW0_CAST | nDraw::MODE_SHADOW1_CAST))) {
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x23au, true);
        pct->setScalarF(0x2000u, 1.0f);
        pdraw->endConstantBuffer(0x23au);
        pdraw->setFunction(0x5dbu, 0x950a65ddu);
        pdraw->setTexture(0x45fbb386u, sScene::getInstance()->getSysTextureHandle(8u));
    }
    pdraw->setFunction(0x625u, 0x625u);
    
    if (mVtxDisplacementWaveEnable) {
        for (u32 im = 0; im < mMaterialNum; im++) {
            if (mpMaterials[im] != nullptr) {
                const nDraw::ConstantTable* pCBVertexDisplacementWave = mpMaterials[im]->getConstantBuffer(0xceb0f249u);
                f32 startTime[8] = {0.0f};
                f32 fVtxDispWAnimLength = 120.0f;
                if (pCBVertexDisplacementWave != nullptr) {
                    startTime[0] = pCBVertexDisplacementWave->getScalarF(0x0u);
                    startTime[1] = pCBVertexDisplacementWave->getScalarF(0x1000u);
                    startTime[2] = pCBVertexDisplacementWave->getScalarF(0x2000u);
                    startTime[3] = pCBVertexDisplacementWave->getScalarF(0x3000u);
                    startTime[4] = pCBVertexDisplacementWave->getScalarF(0x4000u);
                    startTime[5] = pCBVertexDisplacementWave->getScalarF(0x5000u);
                    startTime[6] = pCBVertexDisplacementWave->getScalarF(0x6000u);
                    startTime[7] = pCBVertexDisplacementWave->getScalarF(0x7000u);
                    fVtxDispWAnimLength = pCBVertexDisplacementWave->getScalarF(0x29000u);
                }
    
                MtFloat2 rand_uv[8];
                for (u32 i = 0; i < 8; i++) {
                    f32 noiseAnim0 = floorf((static_cast<f32>(sMain::getInstance()->getFrameTimer()) + startTime[i]) / fVtxDispWAnimLength);
                    f32 noiseAnim1 = noiseAnim0 * 7.0f;
                    f32 noiseScale = static_cast<f32>(i + 1);
                    MtVector3 noisePos0(noiseScale * noiseAnim0, noiseScale * noiseAnim1, noiseScale * noiseAnim0);
                    MtVector3 noisePos1(noiseScale * noiseAnim1, noiseScale * noiseAnim0, noiseScale * noiseAnim1);
                    rand_uv[i].x = 0.0f;
                    rand_uv[i].y = 0.0f;
                    rand_uv[i].x = fVtxDispPerlinNoiseTurbulence(noisePos0, 4u, 2.0f, 0.5f);
                    rand_uv[i].y = fVtxDispPerlinNoiseTurbulence(noisePos1, 4u, 2.0f, 0.5f);
                }
    
                nDraw::ConstantTable* pct = mpMaterials[im]->getConstantBuffer(0x65ba724bu);
                if (pct != nullptr) {
                    pct->setVectorArrayF(0xC00u, &rand_uv[0].x, 4u);
                }
            }
        }
    }
    
    if (mVtxDisplacementExpEnable) {
        MtMatrix worldmat = mWmat;
        MtMatrix worldmatinv = worldmat.inverse();
        const MtVector3 offset = mpModel->getQuantPosOffset();
        const f32 scale = mpModel->getQuantPosScale();
        nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x24cu, false);
        if (pct != nullptr) {
            pct->setVectorF(0x800u, &offset.x);
            pct->setScalarF(0x3000u, scale);
            pct->setMatrixF(0x4E00u, worldmat.transpose());
            pct->setMatrixF(0x10E00u, worldmatinv.transpose());
        }
        pdraw->endConstantBuffer(0x24cu);
    }
}

const MtDTI& uBaseModel::getDTI() const {
    return uBaseModel::DTI;
}

u32 uBaseModel::getUseCommandCacheNum() {
    return mUseCacheNum;
}

u32 uBaseModel::getUseMaxCommandCacheNum() {
    return mMsxUseCacheNum;
}

u32 uBaseModel::getAddTransparentDrawPriority() {
    return 0;
}

u32 uBaseModel::getLODLevel(s32 dist) {
    if (mLODType <= -1) {
        if (static_cast<float>(dist) > mLODLowDist) {
            return 4;
        } else {
            if (static_cast<float>(dist) > mLODMidDist) {
                return 2;
            } else {
                return 1;
            }
        }
    } else {
        return static_cast<u32>(mLODType);
    }
}

u32 uBaseModel::getHitLightToModel() {
    return 4;
}

inline void uBaseModel::releaseMaterial() {
    for (u32 i = 0; i < mMaterialNum; i++) {
        if (mpMaterials[i] != nullptr) {
            mpMaterials[i]->release();
            mpMaterials[i] = nullptr;
        }
    }
    if (mMaterialNum > 4) {
        getAllocator()->memFree(mpMaterials);
    }
    mpMaterials = nullptr;
    mMaterialNum = 0;
}

