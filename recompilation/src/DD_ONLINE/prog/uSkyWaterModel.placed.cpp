// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uSkyWaterModel.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "cDDMaterialCtrl.h"
#include "sWeatherManager.h"
#include "uScrModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uSkyWaterModel::uSkyWaterModel() {
    // Approximate from the ELF
    mSunColor.pad_ = 0.0f;
    mAmbColor.pad_ = 0.0f;
    mDiffuseScale.pad_ = 0.0f;
    mDiffuseScaleMin.pad_ = 0.0f;
    mAlbedoColor = MtVector3::One;
    mSpecularColor = MtVector3::One;
    mUseOriginalColor = false;
    if (sWeatherManager::getInstance() != nullptr) {
        mUseSkyColor = sWeatherManager::getInstance()->isEnableSky();
    } else {
        mUseSkyColor = false;
    }
    mSunColorHeight = 200000.0f;
    mSunColorScale = 0.02f;
    mSaturationScale = 0.2f;
    mIntensityScale = 1.0f;
    mAmbColorHeight = 200000.0f;
    mAmbColorScale = 1.0f;
    mSunColor = MtVector3::Zero;
    mAmbColor = MtVector3::Zero;
    mDiffuseScale = MtVector3::One;
    mDiffuseScaleMin.x = 0.1f;
    mDiffuseScaleMin.y = 0.1f;
    mDiffuseScaleMin.z = 0.1f;
    mDiffuseScaleMin.pad_ = 0.0f;
    mpOrgDiffuseColor = nullptr;
    mpDDMaterialCtrl = new (16u) cDDMaterialCtrl;
}

