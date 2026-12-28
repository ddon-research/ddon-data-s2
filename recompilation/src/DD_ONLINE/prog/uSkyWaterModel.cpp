// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyWaterModel.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cDDMaterialCtrl.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../XFramework/nDrawScene.h"
#include "../../XFramework/nDrawTexture.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/sRender.h"
#include "sRenderExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uScrModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSkyWaterModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyWaterModel::MyDTI uSkyWaterModel::DTI("uSkyWaterModel", &::uScrBaseModel::DTI, 4752ul, 0u, 0u);

MtObject* uSkyWaterModel::MyDTI::newInstance() const {
    return new (16u) uSkyWaterModel;
}

uSkyWaterModel::~uSkyWaterModel() {
    if (mpOrgDiffuseColor != nullptr) {
        MtMemoryAllocator::getAllocator(uSkyWaterModel::DTI)->memFree(static_cast<void*>(mpOrgDiffuseColor));
        mpOrgDiffuseColor = nullptr;
    }
    if (mpDDMaterialCtrl == nullptr) {
        return;
    }
    delete mpDDMaterialCtrl;
    mpDDMaterialCtrl = nullptr;
}

MtUI* uSkyWaterModel::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

void uSkyWaterModel::createProperty(MtPropertyList& s) {
    this->uScrBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mUseOriginalColor", &mUseOriginalColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUseSkyColor", &mUseSkyColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColorHeight", &mSunColorHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColorScale", &mSunColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSaturationScale", &mSaturationScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntensityScale", &mIntensityScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbColorHeight", &mAmbColorHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbColorScale", &mAmbColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseScale", &mDiffuseScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDiffuseScaleMin", &mDiffuseScaleMin, 0u, 0u);
}

void uSkyWaterModel::setup() {
    this->uScrBaseModel::setup();
    sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), sUnitExt::GPT_SCR);
    cDDMaterialCtrl* t0 = mpDDMaterialCtrl;
    if (t0 == nullptr) {
        return;
    }
    t0->mpOwner = static_cast<uBaseModel*>(this);
    t0->init();
    mpDDMaterialCtrl->setMaterialMode(8u);
}

void uSkyWaterModel::move() {
    uScrBaseModel::move();
    requestCommandCacheOff();
    if (mUseOriginalColor || sWeatherManager::getInstance() == nullptr) {
        return;
    }
    mAlbedoColor = MtVector3::One;
    mSpecularColor = MtVector3::One;
    if (mUseSkyColor) {
        mSunColor = sWeatherManager::getInstance()->getSunScatteredColorWater();
        mSunColor *= mSunColorScale;
        MtColorF rgb(mSunColor.x, mSunColor.y, mSunColor.z);
        MtColorHLS hls(rgb);
        hls.s *= mSaturationScale;
        rgb = hls.toRGB();
        mSunColor.x = rgb.r;
        mSunColor.y = rgb.g;
        mSunColor.z = rgb.b;
        mSunColor *= mIntensityScale;
        mAmbColor = sWeatherManager::getInstance()->getSunAmbientColorWater();
        mDiffuseScale = mSunColor + mAmbColor;
        if (mDiffuseScale.x < mDiffuseScaleMin.x) {
            mDiffuseScale.x = mDiffuseScaleMin.x;
        }
        if (mDiffuseScale.y < mDiffuseScaleMin.y) {
            mDiffuseScale.y = mDiffuseScaleMin.y;
        }
        if (mDiffuseScale.z < mDiffuseScaleMin.z) {
            mDiffuseScale.z = mDiffuseScaleMin.z;
        }
    }
}

void uSkyWaterModel::moveAfter() {
    this->uScrBaseModel::moveAfter();
    if (mMaterialNum != 0) {
        u32 v0_0 = mMaterialNum;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            cDDMaterialCtrl* t0 = mpDDMaterialCtrl;
            if (t0 == nullptr) {
                v1_0 = v0_0;
            } else {
                t0->setCommonState(getMaterial(i0_3), mpModel, i0_3);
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

bool uSkyWaterModel::isPrioAttrTransparency(cDraw* pDraw) {
    bool ret = uBaseModel::isPrioAttrTransparency(pDraw);
    nDraw::PASS_TYPE pt = pDraw->getDrawPass();
    if (static_cast<sRenderExt*>(sRender::getInstance())->isEnablePrioAttrExpand()) {
        ret |= !ret & (pt == nDraw::PASS_WATER);
    }
    return ret;
}

void uSkyWaterModel::draw(cDraw* pdraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    nDraw::Scene* pscene = pdraw->getScene();
    if (!pscene) {
        return;
    }
    if (pdraw->getDrawMode() & 1) {
        pdraw->pushContext(false);
        uBaseModel::draw(pdraw);
        pdraw->setDrawPass(nDraw::PASS_WATER, false);
        pdraw->setDrawPriority(-1);
        MtRect rgn = pdraw->getViewport();
        pdraw->resolve(rgn, rgn.lt(), pdraw->getScene()->getDepthTexture(), 4, 0);
        pdraw->popContext(false);
    } else {
        uBaseModel::draw(pdraw);
    }
}

void uSkyWaterModel::setCommonState(cDraw* pdraw) {
    uScrBaseModel::setCommonState(pdraw);
    if (!mUseOriginalColor) {
        for (u32 i = 0; i < mMaterialNum; i++) {
            nDraw::Material* pm = getMaterial(i);
            if (pm) {
                pm->setVectorF(0x5b801801, mAlbedoColor);
                pm->setVectorF(0x5b828801, mSpecularColor);
                if (mpOrgDiffuseColor) {
                    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120e);
                    if (pct) {
                        if (mUseSkyColor) {
                            pct->setVectorF(0x83800801, mpOrgDiffuseColor[i] * mDiffuseScale);
                        } else {
                            pct->setVectorF(0x83800801, mpOrgDiffuseColor[i]);
                        }
                    }
                }
            }
        }
    }
}

void uSkyWaterModel::setModel(rModel* pmod) {
    if (mpModel == pmod) {
        return;
    }
    uBaseModel::setModel(pmod);
    if (mpOrgDiffuseColor != nullptr) {
        getAllocator()->memFree(mpOrgDiffuseColor);
        mpOrgDiffuseColor = nullptr;
    }
    u32 num = getMaterialNum();
    if (num != 0) {
        mpOrgDiffuseColor = static_cast<MtVector3*>(getAllocator()->memAlloc(sizeof(MtVector3) * num, 16));
        if (mpOrgDiffuseColor != nullptr) {
            for (u32 i = 0; i < num; i++) {
                nDraw::Material* pm = getMaterial(i);
                if (pm != nullptr) {
                    nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6c80120e);
                    if (pct != nullptr) {
                        mpOrgDiffuseColor[i] = *static_cast<MtVector3*>(static_cast<void*>(pct));
                    }
                }
            }
        }
    }
}

const MtDTI& uSkyWaterModel::getDTI() const {
    return uSkyWaterModel::DTI;
}

