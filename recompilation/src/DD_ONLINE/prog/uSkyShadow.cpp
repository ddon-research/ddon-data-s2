// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uSkyShadow.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sWeatherManager.h"
#include "../../XFramework/uShadow.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uSkyStableShadow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uSkyStableShadow::MyDTI uSkyStableShadow::DTI("uSkyStableShadow", &::uStableShadow::DTI, 496ul, 0u, 0u);

MtObject* uSkyStableShadow::MyDTI::newInstance() const {
    return new (16u) uSkyStableShadow;
}

uSkyStableShadow::~uSkyStableShadow() {
}

void uSkyStableShadow::createProperty(MtPropertyList& s) {
    this->uStableShadow::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowViewDistanceEx", &mShadowViewDistanceEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDepthBiasEx", &mShadowDepthBiasEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowSlopeScaledDepthBiasEx", &mShadowSlopeScaledDepthBiasEx, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mShadowDistanceScaledDepthBiasEx", &mShadowDistanceScaledDepthBiasEx, 0u, 0u);
}

void uSkyStableShadow::move() {
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    f32 rate = sWeatherManager::getInstance()->getDayNightBlendRate();
    f32 max = 0.7f;
    f32 min = 0.5f;
    f32 scale = (rate - max) * (1.0f / (min - max));
    if (scale > 1.0f) {
        scale = 1.0f;
    } else if (scale < 0.0f) {
        scale = 0.0f;
    }
    setDraw(scale > 0.0f);
    f32 distance = scale * mShadowViewDistanceEx;
    distance = distance < 10.0f ? 10.0f : distance;
    distance = sWeatherManager::getInstance()->calcShadowViewDistance(distance);
    setShadowViewDistance(distance);
    f32 depth_bias = sWeatherManager::getInstance()->calcShadowDepthBias(mShadowDepthBiasEx);
    setShadowDepthBias(depth_bias);
    f32 slope_scaled_depth_bias = sWeatherManager::getInstance()->calcShadowSlopeScaledDepthBias(mShadowSlopeScaledDepthBiasEx);
    setShadowSlopeScaledDepthBias(slope_scaled_depth_bias);
    f32 distance_scaled_depth_bias = sWeatherManager::getInstance()->calcShadowDistanceScaledDepthBias(mShadowDistanceScaledDepthBiasEx);
    setShadowDistanceScaledDepthBias(distance_scaled_depth_bias);
    MtVector3 dir = sWeatherManager::getInstance()->getShadowDirection();
    setLightDir(dir);
    const f32 distance_backforward = sWeatherManager::getInstance()->getWeatherSkyStableShadowBackforwardViewDistance();
    setBackforwardViewDistance(distance_backforward);
    s32 cas_mode = sWeatherManager::getInstance()->getWeatherSkyStableShadowCascade();
    bool smooth = sWeatherManager::getInstance()->isWeatherSkyStableShadowCascadeSmoothOff();
    if (cas_mode == 1) {
        setCascade(false);
        setCascadeSmoothCascade(false);
        return;
    } else if (cas_mode == 2) {
        setCascade(true);
        setCascadeMode(2);
    } else if (cas_mode == 3) {
        setCascade(true);
        setCascadeMode(3);
    }
    setCascadeSmoothCascade(!smooth);
}

void uSkyStableShadow::draw(cDraw* pdraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uShadow::draw(pdraw);
}

const MtDTI& uSkyStableShadow::getDTI() const {
    return uSkyStableShadow::DTI;
}

