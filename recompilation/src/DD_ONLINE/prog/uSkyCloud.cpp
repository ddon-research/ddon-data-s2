// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyCloud.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cDraw.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nDrawConstantTable.h"
#include "../../XFramework/nDrawMaterial.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSkyCloudModel::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyCloudModel::MyDTI uSkyCloudModel::DTI("uSkyCloudModel", &::uBaseModel::DTI, 4640ul, 0u, 0u);

MtObject* uSkyCloudModel::MyDTI::newInstance() const {
    return new (16u) uSkyCloudModel;
}

void* uSkyCloudModel::operator new(size_t sz, u32 align) {
    return uSkyCloudModel::getAllocator()->memAlloc(sz, align, uSkyCloudModel::DTI.getID());
}

uSkyCloudModel::uSkyCloudModel() {
    mWeatherID = -1;
    mDayOnly = false;
    mViewType = 0;
    mType = 0;
    mSunColorHeight = 200000.0f;
    mSunColorScale = 0.1f;
    mSaturationScale = 1.0f;
    mIntensityScale = 1.0f;
    mAmbColorHeight = 200000.0f;
    mAmbColorScale = 1.0f;
    mSunDir = MtVector3::AxisY;
    mSunColor = MtVector3::Zero;
    mAmbColor = MtVector3::Zero;
    mFogMulRate = 1.0f;
    mFogAddRate = 1.0f;
    mDrawMode = 19;
}

uSkyCloudModel::~uSkyCloudModel() {
}

MtUI* uSkyCloudModel::createUI(MtProperty& prop) {
    return this->uBaseModel::createUI(prop);
}

void uSkyCloudModel::createProperty(MtPropertyList& s) {
    this->uBaseModel::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDayOnly", &mDayOnly, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mType", &mType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColorHeight", &mSunColorHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColorScale", &mSunColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSaturationScale", &mSaturationScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mIntensityScale", &mIntensityScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbColorHeight", &mAmbColorHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbColorScale", &mAmbColorScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunDir", &mSunDir, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSunColor", &mSunColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAmbColor", &mAmbColor, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogMulRate", &mFogMulRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFogAddRate", &mFogAddRate, 0u, 0u);
}

void uSkyCloudModel::setup() {
    this->cUnit::setup();
    mMaxLightNum = getHitLightToModel();
    sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), sUnitExt::GPT_SCR);
}

void uSkyCloudModel::move() {
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    const s32 weather_id = sWeatherManager::getInstance()->getWeatherID();
    const s32 weather_id_old = sWeatherManager::getInstance()->getWeatherIDOld();
    f32 transparency = 0.0f;
    if (mWeatherID == weather_id) {
        transparency = sWeatherManager::getInstance()->getWeatherBlend();
    } else if (mWeatherID == weather_id_old) {
        transparency = 1.0f - sWeatherManager::getInstance()->getWeatherBlend();
    }
    switch (mViewType) {
    case 1:
        transparency *= 1.0f - sWeatherManager::getInstance()->getDayNightBlendRate();
        break;
    case 2:
        transparency *= sWeatherManager::getInstance()->getDayNightBlendRate();
        break;
    }
    setTransparency(transparency);
    if (transparency == 0.0f) {
        return;
    }
    uBaseModel::move();
    mSunDir = sWeatherManager::getInstance()->getSunDirection();
    mSunColor = sWeatherManager::getInstance()->getSunScatteredColorCloud();
    mSunColor *= mSunColorScale;
    MtColorF rgb(mSunColor.x, mSunColor.y, mSunColor.z);
    MtColorHLS hls(rgb);
    hls.s *= mSaturationScale;
    rgb = hls.toRGB();
    mSunColor.x = rgb.r;
    mSunColor.y = rgb.g;
    mSunColor.z = rgb.b;
    mSunColor *= mIntensityScale;
    mAmbColor = sWeatherManager::getInstance()->getSkyAmbientColor(mAmbColorHeight, mAmbColorScale);
    mPos.y = sWeatherManager::getInstance()->getCloudHeightOffset();
}

u32 uSkyCloudModel::getAddTransparentDrawPriority() {
    return static_cast<unsigned int>(static_cast<long>(getTransparency() * 100.0f));
}

void uSkyCloudModel::draw(cDraw* pdraw) {
    if (getTransparency() == 0.0f) {
        return;
    }
    pdraw->setFunction(0xE92AA5E2u, 0xE0BE5AE6u);
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x9E55D333u, false);
    if (pct != nullptr) {
        pct->setScalarF(0xCCC00001u, mFogMulRate);
        pct->setScalarF(0xCCC01001u, mFogAddRate);
    }
    pdraw->endConstantBuffer(0x9E55D333u);
    uBaseModel::draw(pdraw);
    pdraw->setFunction(0xE92AA5E2u, 0xE92AA5E2u);
}

void uSkyCloudModel::setCommonState(cDraw* pdraw) {
    uBaseModel::setCommonState(pdraw);
    if (mType == 0) {
        for (u32 i = 0; i < mMaterialNum; i++) {
            nDraw::Material* pm = getMaterial(i);
            if (pm != nullptr) {
                nDraw::ConstantTable* pct = pm->getConstantBuffer(0x6C80120Eu);
                if (pct != nullptr) {
                    pct->setVectorF(0x83800801u, mSunColor + mAmbColor);
                }
            }
        }
    } else if (mType == 1) {
        for (u32 i = 0; i < mMaterialNum; i++) {
            nDraw::Material* pm = getMaterial(i);
            if (pm != nullptr) {
                nDraw::ConstantTable* pct = pm->getConstantBuffer(0xA3251332u);
                if (pct != nullptr) {
                    pct->setVectorF(0xCC800801u, mSunColor + mAmbColor);
                }
            }
        }
    }
}

const MtDTI& uSkyCloudModel::getDTI() const {
    return uSkyCloudModel::DTI;
}

