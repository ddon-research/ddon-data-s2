// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEffect2DExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cParticle2D.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/cZoneListener.h"
#include "cZoneListenerEffect.h"
#include "cZoneListenerMulti.h"
#include "cpWorkRate.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "sWorkRate.h"
#include "../../XFramework/sZone.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "../../XFramework/uEffect2D.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEffect2DExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffect2DExt::MyDTI uEffect2DExt::DTI("uEffect2DExt", &::uEffect2D::DTI, 560ul, 0u, 0u);

inline uEffect2DExtNoPause::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffect2DExtNoPause::MyDTI uEffect2DExtNoPause::DTI("uEffect2DExtNoPause", &::uEffect2DExt::DTI, 560ul, 0u, 0u);

MtObject* uEffect2DExt::MyDTI::newInstance() const {
    return new (16u) uEffect2DExt;
}

void* uEffect2DExt::operator new(size_t sz, u32 align) {
    return uEffect2DExt::getAllocator()->memAlloc(sz, align, uEffect2DExt::DTI.getID());
}

uEffect2DExt::uEffect2DExt() {
    mpNext = nullptr;
    mUniqueID = 0xffffffffffffffff;
    mpGroupNext = nullptr;
    mGroupID = 0xffffffffffffffff;
    mpHandle = nullptr;
    mGroupNo = 0;
    mpParentActor = nullptr;
    mHitStopMode = false;
    mWorkRateMode = false;
    mCustomWorkRateType = 2;
    mUnitEndType = 1;
    mDeltaTimeCoefEx = 1.0f;
    mColorUpdate = false;
    mColorUpdateTimer = 0.0f;
    mColorUpdateTime = 30.0f;
    mZoneUpdateFlag = false;
    mCameraEventOff = 0;
    mCreateCost = 0;
}

uEffect2DExt::~uEffect2DExt() {
    if (sEffect::getInstance() != nullptr) {
        static_cast<sEffectExt*>(sEffect::getInstance())->removeEffect2D(mpHandle, mGroupNo, 2u);
    }
    if (mCorrectColorParam.mpZoneParam != nullptr) {
        delete[] mCorrectColorParam.mpZoneParam;
        mCorrectColorParam.mpZoneParam = nullptr;
    }
    mCorrectColorParam.mZoneParamNum = 0;
}

void uEffect2DExt::setup() {
    this->uEffect2D::setup();
    if ((mUnitGroup & 0x100008000000000ul) == 0) {
        sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), getUnitGroup() | (sUnitExt::GPT_EFFECT));
    }
}

void uEffect2DExt::move() {
    if (mpParentActor != nullptr) {
        if (!mpParentActor->isEnable()) {
            mpParentActor = nullptr;
        }
    }
    if ((mStatus & 8u) == 0) {
        f32 t0 = sWorkRate::getInstance()->calcRaw(mCustomWorkRateType);
        if (mpParentActor != nullptr) {
            if (getWorkRateMode()) {
                if (mpParentActor->getWorkRatePtr() != nullptr) {
                    u32 t1 = mpParentActor->getWorkRatePtr()->getTypeBit();
                    f32 t2 = sWorkRate::getInstance()->calcRaw(t1);
                    f32 t3 = mpParentActor->getWorkRatePtr()->getSpeedAll();
                    mDeltaTimeCoef = mDeltaTimeCoefEx * (t2 * t3);
                } else {
                    mDeltaTimeCoef = mDeltaTimeCoefEx * t0;
                }
            } else {
                mDeltaTimeCoef = mDeltaTimeCoefEx * t0;
            }
        } else {
            mDeltaTimeCoef = mDeltaTimeCoefEx * t0;
        }
    }
    this->uEffect2D::move();
}

void uEffect2DExt::sync() {
}

void uEffect2DExt::moveAfter() {
    if (mZoneUpdateFlag) {
        buildCorrectColorFromZone();
        mZoneUpdateFlag = false;
    } else {
        if (mColorUpdate) {
            if (mCorrectColorParam.mpZoneParam != nullptr) {
                f32 t0 = mColorUpdateTimer;
                if (sWeatherManager::getInstance()->getEffectColorUpdateTime() > t0) {
                    mColorUpdateTimer = sMain::getInstance()->mDeltaTime + mColorUpdateTimer;
                } else {
                    if (static_cast<sEffectExt*>(sEffect::getInstance())->updateColorUpdateCount()) {
                        mColorUpdateTimer = 0.0f;
                        u32 v0_10 = mCorrectColorParam.mZoneParamNum;
                        if (v0_10 != 0) {
                            for (unsigned int i0_3 = 0;;) {
                                updateCorrectColorParam(i0_3);
                                if (v0_10 != (i0_3 + 1u)) {
                                    i0_3 += 1u;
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
    this->uEffect2D::moveAfter();
}

void uEffect2DExt::buildCorrectColorFromZone() {
    if (mCorrectColorParam.mpZoneParam != nullptr) {
        delete[] mCorrectColorParam.mpZoneParam;
        mCorrectColorParam.mpZoneParam = nullptr;
    }
    mCorrectColorParam.mZoneParamNum = 0;
    
    if (sZone::getInstance() == nullptr) {
        return;
    }
    
    u32 num = mGeneratorNum;
    if (num > 0) {
        mCorrectColorParam.mZoneParamNum = num;
        mCorrectColorParam.mpZoneParam = new CORRECT_COLOR_PARAM::ZONE_PARAM[num];
    } else {
        mCorrectColorParam.mZoneParamNum = 0;
        mCorrectColorParam.mpZoneParam = nullptr;
    }
    
    if (mCorrectColorParam.mpZoneParam == nullptr) {
        return;
    }
    
    for (u32 i = 0; i < num; i++) {
        cParticle2DGenerator* pGenerator = &mGenerator[i];
        if (pGenerator == nullptr) {
            continue;
        }
        MtVector3 ckPos(MtVector3::Zero);
        if (getZoneCheckPos(ckPos)) {
            u32 correctType = pGenerator->getColorCorrectType();
            storeColorParamFromZone(i, ckPos, correctType);
        }
    }
}

void uEffect2DExt::draw(cDraw* pDraw) {
    if (!isPossibleDrawFromDrawBuffer()) {
        return;
    }
    this->uEffect2D::draw(pDraw);
}

MtUI* uEffect2DExt::createUI(MtProperty& prop) {
    return this->uEffect2D::createUI(prop);
}

void uEffect2DExt::createProperty(MtPropertyList& s) {
    this->uEffect2D::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpParentActor", reinterpret_cast<MtObject* *>(&mpParentActor), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHitStopMode", &mHitStopMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWorkRateMode", &mWorkRateMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCustomWorkRateType", &mCustomWorkRateType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTimeCoefEx", reinterpret_cast<MT_MFUNC>(&::uEffect2DExt::getDeltaTimeCoefEx), reinterpret_cast<MT_MFUNC>(&::uEffect2DExt::setDeltaTimeCoefEx), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Color Update", reinterpret_cast<MT_MFUNC>(&::uEffect2DExt::getColorUpdateFlag), reinterpret_cast<MT_MFUNC>(&::uEffect2DExt::setColorUpdateFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mColorUpdateTimer", &mColorUpdateTimer, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorUpdateTime", &mColorUpdateTime, 0u, 0u);
}

static auto ddon_emit_0x01ad6030 __attribute__((used)) = &uEffect2DExt::getDeltaTimeCoefEx;

static auto ddon_emit_0x01ad6040 __attribute__((used)) = &uEffect2DExt::setDeltaTimeCoefEx;

static auto ddon_emit_0x01ad6050 __attribute__((used)) = &uEffect2DExt::getColorUpdateFlag;

static auto ddon_emit_0x01ad6060 __attribute__((used)) = &uEffect2DExt::setColorUpdateFlag;

void uEffect2DExt::storeColorParamFromZone(u32 no, const MtVector3& ckPos, u32 correctType) {
    CORRECT_COLOR_PARAM::ZONE_PARAM* pZoneParam = &mCorrectColorParam.mpZoneParam[no];
    if (pZoneParam == nullptr) {
        return;
    }
    pZoneParam->mFlag = 0;
    if (correctType == 0) {
        return;
    }
    switch (correctType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return;
    }
    cZoneListenerEffectColor listener;
    cZoneMultiListener mul_lis;
    listener.setCorrectType(correctType);
    mul_lis.setMyPos(ckPos);
    mul_lis.setCallbackFunc(&listener, &cZoneListenerEffectColor::notified);
    mul_lis.moveMultiListener(static_cast<sEffectExt*>(sEffect::getInstance())->getEfcZoneStack(0));
    if (listener.isHit()) {
        pZoneParam->mFlag = 1;
        pZoneParam->mCorrectType = listener.getCorrectType();
        pZoneParam->mUseSkyColor = listener.getUseSkyColor();
        pZoneParam->mUseMixColor = listener.getUseMixColor();
        u32 type = pZoneParam->mCorrectType;
        if (pZoneParam->mUseSkyColor) {
            MtColor zcolor = sWeatherManager::getInstance()->getEffectColor(type);
            f32 zintensity = sWeatherManager::getInstance()->getEffectIntensity(type);
            f32 zcolorBlend = sWeatherManager::getInstance()->getEffectColorBlend(type);
            f32 zintensityBlend = sWeatherManager::getInstance()->getEffectIntensityBlend(type);
            if (pZoneParam->mUseMixColor) {
                MtColor color = listener.getColor();
                f32 intensity = listener.getIntensity();
                f32 colorBlend = listener.getColorBlend();
                f32 intensityBlend = listener.getIntensityBlend();
                color = MtColor::lerp(MtColor::White, color, colorBlend);
                intensity = 1.0f + (intensity - 1.0f) * intensityBlend;
                pZoneParam->mMixColorBlend = static_cast<u32>(colorBlend * 256.0f);
                pZoneParam->mMixIntensityBlend = static_cast<u32>(intensityBlend * 256.0f);
                pZoneParam->mMixColorR = static_cast<u32>(color.r * 256.0f) / 255;
                pZoneParam->mMixColorG = static_cast<u32>(color.g * 256.0f) / 255;
                pZoneParam->mMixColorB = static_cast<u32>(color.b * 256.0f) / 255;
                pZoneParam->mMixColorA = static_cast<u32>(color.a * 256.0f) / 255;
                pZoneParam->mMixIntensity = static_cast<u32>(intensity * 256.0f);
            }
            pZoneParam->mColorBlend = static_cast<u32>(zcolorBlend * 256.0f);
            pZoneParam->mIntensityBlend = static_cast<u32>(zintensityBlend * 256.0f);
            pZoneParam->mColorR = zcolor.r * pZoneParam->mColorBlend;
            pZoneParam->mColorG = zcolor.g * pZoneParam->mColorBlend;
            pZoneParam->mColorB = zcolor.b * pZoneParam->mColorBlend;
            pZoneParam->mColorA = static_cast<u32>(zcolor.a * 256.0f) / 255;
            pZoneParam->mIntensity = static_cast<u32>(zintensity * 256.0f) * pZoneParam->mIntensityBlend;
        } else {
            MtColor zcolor = listener.getColor();
            f32 zintensity = listener.getIntensity();
            f32 zcolorBlend = listener.getColorBlend();
            f32 zintensityBlend = listener.getIntensityBlend();
            pZoneParam->mColorBlend = static_cast<u32>(zcolorBlend * 256.0f);
            pZoneParam->mIntensityBlend = static_cast<u32>(zintensityBlend * 256.0f);
            pZoneParam->mColorR = zcolor.r * pZoneParam->mColorBlend;
            pZoneParam->mColorG = zcolor.g * pZoneParam->mColorBlend;
            pZoneParam->mColorB = zcolor.b * pZoneParam->mColorBlend;
            pZoneParam->mColorA = static_cast<u32>(zcolor.a * 256.0f) / 255;
            pZoneParam->mIntensity = static_cast<u32>(zintensity * 256.0f) * pZoneParam->mIntensityBlend;
        }
    }
}

void uEffect2DExt::updateCorrectColorParam(u32 no) {
    CORRECT_COLOR_PARAM::ZONE_PARAM* pZoneParam = &mCorrectColorParam.mpZoneParam[no];
    if (pZoneParam != nullptr && pZoneParam->mFlag != 0) {
        u32 type = pZoneParam->mCorrectType;
        if (pZoneParam->mUseSkyColor != 0) {
            MtColor zcolor = sWeatherManager::getInstance()->getEffectColor(type);
            f32 zintensity = sWeatherManager::getInstance()->getEffectIntensity(type);
            f32 zcolorBlend = sWeatherManager::getInstance()->getEffectColorBlend(type);
            f32 zintensityBlend = sWeatherManager::getInstance()->getEffectIntensityBlend(type);
            pZoneParam->mColorBlend = static_cast<u32>(zcolorBlend * 256.0f);
            pZoneParam->mIntensityBlend = static_cast<u32>(zintensityBlend * 256.0f);
            pZoneParam->mColorR = zcolor.r * pZoneParam->mColorBlend;
            pZoneParam->mColorG = zcolor.g * pZoneParam->mColorBlend;
            pZoneParam->mColorB = zcolor.b * pZoneParam->mColorBlend;
            pZoneParam->mColorA = static_cast<u32>(zcolor.a * 256.0f) / 255;
            pZoneParam->mIntensity = static_cast<u32>(zintensity * 256.0f) * pZoneParam->mIntensityBlend;
        }
    }
}

void uEffect2DExt::updateParentPtr() {
    if (mpParent != nullptr) {
        if (!mpParent->isEnable()) {
            mpParent = nullptr;
        }
    }
    if (mpParentActor == nullptr) {
        return;
    }
    if (mpParentActor->isEnable()) {
        return;
    }
    mpParentActor = nullptr;
}

bool uEffect2DExt::createGenerator() {
    mZoneUpdateFlag = true;
    return this->uEffect2D::createGenerator();
}

void uEffect2DExt::correctColorIntensity(cParticle2DGenerator* pGenerator, MtColor* pColor, u32 ColorNum, u32* pIntensity, const MtFloat2& Pos) {
    if (pGenerator->getColorCorrectType() != 1) {
        return;
    }
    if (mCorrectColorParam.mpZoneParam == nullptr) {
        return;
    }
    u32 no = pGenerator->getGeneratorNo();
    uEffect2DExt::CORRECT_COLOR_PARAM::ZONE_PARAM* pZoneParam = &mCorrectColorParam.mpZoneParam[no];
    if (pZoneParam == nullptr) {
        return;
    }
    if (pZoneParam->mFlag == 0) {
        return;
    }
    u32 alphaScale = pZoneParam->mColorA;
    if (pZoneParam->mColorBlend != 0 || alphaScale != 256) {
        u32 rate = 256 - pZoneParam->mColorBlend;
        for (u32 ctr = 0; ctr < ColorNum; ctr++) {
            pColor[ctr].r = (pZoneParam->mColorR + pColor[ctr].r * rate) >> 8;
            pColor[ctr].g = (pZoneParam->mColorG + pColor[ctr].g * rate) >> 8;
            pColor[ctr].b = (pZoneParam->mColorB + pColor[ctr].b * rate) >> 8;
            pColor[ctr].a = (pColor[ctr].a * alphaScale) >> 8;
        }
    }
    if (pZoneParam->mMixColorBlend != 0) {
        for (u32 ctr = 0; ctr < ColorNum; ctr++) {
            pColor[ctr].r = (pColor[ctr].r * pZoneParam->mMixColorR) >> 8;
            pColor[ctr].g = (pColor[ctr].g * pZoneParam->mMixColorG) >> 8;
            pColor[ctr].b = (pColor[ctr].b * pZoneParam->mMixColorB) >> 8;
            pColor[ctr].a = (pColor[ctr].a * pZoneParam->mMixColorA) >> 8;
        }
    }
    if (pIntensity != nullptr) {
        if (pZoneParam->mIntensityBlend != 0) {
            u32 rate = 256 - pZoneParam->mIntensityBlend;
            *pIntensity = (*pIntensity * rate + pZoneParam->mIntensity) >> 8;
        }
        if (pZoneParam->mMixIntensityBlend != 0) {
            *pIntensity = (*pIntensity * pZoneParam->mMixIntensity) >> 8;
        }
    }
}

MtObject* uEffect2DExtNoPause::MyDTI::newInstance() const {
    return new (16u) uEffect2DExtNoPause;
}

uEffect2DExtNoPause::~uEffect2DExtNoPause() {
}

void uEffect2DExtNoPause::setup() {
    this->uEffect2D::setup();
    if ((mUnitGroup & 0x100008000000000ul) == 0) {
        sUnit::getInstance()->setUnitGroupBit(static_cast<cUnit*>(this), getUnitGroup() | (sUnitExt::GPT_EFFECT_NOPAUSE));
    }
}

const MtDTI& uEffect2DExt::getDTI() const {
    return uEffect2DExt::DTI;
}

const MtDTI& uEffect2DExtNoPause::getDTI() const {
    return uEffect2DExtNoPause::DTI;
}

