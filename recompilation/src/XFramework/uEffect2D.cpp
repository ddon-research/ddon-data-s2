// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "uEffect2D.h"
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
#include "cEffect.h"
#include "cParticle2D.h"
#include "cPrim.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nPrim.h"
#include "rEffect2D.h"
#include "rRenderTargetTexture.h"
#include "rTexture.h"
#include "sEffect.h"
#include "sMain.h"
#include "sPrimitive.h"
#include "sRender.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEffect { MtVector4 getViewInversePos(cDraw* pDraw); }

inline uEffect2D::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEffect2D::MyDTI uEffect2D::DTI("uEffect2D", &::uCoord::DTI, 448ul, 0u, 0u);

MtObject* uEffect2D::MyDTI::newInstance() const {
    return new (16u) uEffect2D;
}

void* uEffect2D::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uEffect2D::DTI)->memAlloc(sz, align, uEffect2D::DTI.mID);
}

uEffect2D::uEffect2D() {
    mDrawMode = 0;
    mStatus = STATUS_INIT;
    mBaseFps = sMain::getInstance()->getFps();
    mDeltaTimeCoef = 1.0f;
    mDrawPass = 0x11;
    mLoopNum = 1;
    mTimeInterpolationRate = 1.0f;
    mTimer = 0;
    mLifeTimer = 0;
    mLoopFrame = 1;
    mLifeFrame = 0;
    mWaitFrame = 0;
    mGeneratorNum = mGeneratorMoveNum = 0;
    mGeneratorBuffSize = 0;
    mGenerator = nullptr;
    mpEffect2D = nullptr;
    mGroupFlag = 0xffffffffu;
    mMaterialFlag = 0xffffffffu;
    mScreenPos.x = mScreenPos.y = 0.0f;
    mKillNo = 0;
    mEndType = 0;
    mCreateFlag = 0;
    mRTFlag = 0;
    mSizeAdjustType = sEffect::getInstance()->mDefaultSizeAdjustType;
    mEffectScale = 1.0f;
    mDrawBuffSize = 0;
    mDrawPriority = 0;
    mAlphaRate = 1.0f;
    mpTempTexture[0] = nullptr;
    mpTempTexture[1] = nullptr;
    mpTempTexture[2] = nullptr;
    mpTempTexture[3] = nullptr;
    mDrawTargetNum = 1;
    mRTBaseMapColor = MtColor::Black;
    mRTNormalMapColor = MtColor::White;
    mRTMaskMapAlpha = 0;
    mIntTimeInterpolationRate = 0x100;
    mpDepthStencil[0] = nullptr;
    mpDepthStencil[1] = nullptr;
    mpDepthStencil[2] = nullptr;
    mpDepthStencil[3] = nullptr;
}

uEffect2D::~uEffect2D() {
    if (mGenerator != nullptr) {
        MtMemoryAllocator::getAllocator(uEffect2D::DTI)->memFree(static_cast<void*>(mGenerator));
        mGenerator = nullptr;
    }
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mDrawBuffSize = 0;
    mKillNo = 0;
    mCreateFlag = 0;
    if (mpEffect2D != nullptr) {
        mpEffect2D->release();
        mpEffect2D = nullptr;
    }
    if (mpTempTexture[0] != nullptr) {
        mpTempTexture[0]->release();
        mpTempTexture[0] = nullptr;
    }
    if (mpTempTexture[1] != nullptr) {
        mpTempTexture[1]->release();
        mpTempTexture[1] = nullptr;
    }
    if (mpTempTexture[2] != nullptr) {
        mpTempTexture[2]->release();
        mpTempTexture[2] = nullptr;
    }
    if (mpTempTexture[3] != nullptr) {
        mpTempTexture[3]->release();
        mpTempTexture[3] = nullptr;
    }
    if (mpDepthStencil[0] != nullptr) {
        mpDepthStencil[0]->release();
        mpDepthStencil[0] = nullptr;
    }
    if (mpDepthStencil[1] != nullptr) {
        mpDepthStencil[1]->release();
        mpDepthStencil[1] = nullptr;
    }
    if (mpDepthStencil[2] != nullptr) {
        mpDepthStencil[2]->release();
        mpDepthStencil[2] = nullptr;
    }
    if (mpDepthStencil[3] != nullptr) {
        mpDepthStencil[3]->release();
        mpDepthStencil[3] = nullptr;
    }
}

void uEffect2D::setup() {
}

void uEffect2D::move() {
    unsigned int v0_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 352);
    unsigned int v1_0;
    if ((mCreateFlag & 1u) != 0) {
        v1_0 = v0_0;
        goto region_fcceec;
    } else {
        if (mpParent != nullptr) {
            if ((mpParent->mBeFlag - 1u) > 1u) {
                mpParent = nullptr;
                goto region_fccf22;
            }
        }
    }
    if (mpEffect2D == nullptr) {
        v1_0 = v0_0;
    } else {
        if (!createGenerator()) {
            goto region_fccf22;
        }
        v1_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 352);
    }
    region_fcceec:;
    if ((v1_0 & 0xFFFFu) != 0) {
        if (((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(sEffect::mpInstance) + 560)) >> 16) >= (v1_0 & 0xFFFFu)) {
            if ((v1_0 & 0xFFFFu) < (sEffect::mpInstance)->mKillNoMin) {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
    region_fccf22:;
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 272);
    mStatus = mStatus & 65503u;
    if ((mStatus & 4u) != 0) {
        setSleepMode(true);
    } else {
        kill();
    }
}

__attribute__((weak)) void uEffect2D::moveAfter() {
    DDON_STUB("uEffect2D::moveAfter")
    /* stub */
}

void uEffect2D::doRestart() {
    u32 ctr = 0;
    while (ctr < mGeneratorNum) {
        mGenerator[ctr].restart();
        mGenerator[ctr].closeParticleAll();
        ctr++;
    }
    mGeneratorMoveNum = mGeneratorNum;
    restart();
}

bool uEffect2D::getTimerControlMode() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 1);
}

void uEffect2D::draw(cDraw* pDraw) {
    if (mpEffect2D == nullptr) {
        return;
    }
    if (getSleepMode()) {
        return;
    }
    if ((mRTFlag & 1u) != 0) {
        if (isSubSceneDraw(pDraw)) {
            drawSubScene(pDraw);
        }
    } else {
        drawScene(pDraw);
    }
}

__attribute__((weak)) void uEffect2D::drawSubScene(cDraw* pDraw) {
    DDON_STUB("uEffect2D::drawSubScene")
    /* stub */
}

void uEffect2D::drawScene(cDraw* pDraw) {
    s32 intAlphaRate = getDrawAlphaRate(pDraw);
    if (intAlphaRate != 0) {
        cPrim* pPrim = sPrimitive::getInstance()->getCPrim(pDraw, static_cast<nDraw::PASS_TYPE>(mDrawPass), this);
        u8* pDrawBuff = nullptr;
        if (mDrawBuffSize != 0) {
            pDrawBuff = sEffect::getInstance()->getTempBuff(pDraw->getJobThreadIndex(), mDrawBuffSize);
        }
        u32 generatorCtr = 0;
        while (generatorCtr < mGeneratorNum) {
            mGenerator[generatorCtr].draw(pDraw, pPrim, intAlphaRate, 0, pDrawBuff);
            generatorCtr++;
        }
    }
}

void uEffect2D::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "mpParent", reinterpret_cast<MT_MFUNC>(&::uCoord::getParent), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setEffectParent), 144u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mScreenPos", &mScreenPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SleepMode", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getSleepMode), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setSleepMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "SchedulerMode", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getSchedulerMode), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setSchedulerMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "EventMode", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getEventMode), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setEventMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TimerControlMode", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getTimerControlMode), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setTimerControlMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "WorldPosMode", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getWorldPosMode), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setWorldPosMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "RestartFlag", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getRestartFlag), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setRestartFlag), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDeltaTimeCoef", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getDeltaTimeCoef), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDeltaTimeCoef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBaseFps", &mBaseFps, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTimeInterpolationRate", &mTimeInterpolationRate, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mEndType", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getEndType), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setEndType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTimer", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getTimer), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setTimer), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLoopFrame", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getLoopFrame), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setLoopFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mLifeFrame", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getLifeFrame), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setLifeFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mWaitFrame", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getWaitFrame), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setWaitFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mKillNo", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getKillNo), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setKillNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mSizeAdjustType", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getSizeAdjustType), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setSizeAdjustType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mEffectScale", &mEffectScale, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawPriority", &mDrawPriority, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAlphaRate", &mAlphaRate, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Group", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getGroupFlagBit), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setGroupFlagBit), 162u, reinterpret_cast<MT_MFUNC>(&::uEffect2D::getFlagBitNum), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Material", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getMaterialFlagBit), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setMaterialFlagBit), 162u, reinterpret_cast<MT_MFUNC>(&::uEffect2D::getFlagBitNum), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDummyU32));
    s << MtProperty(static_cast<MtObject*>(this), "mGroupFlag", &mGroupFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaterialFlag", &mMaterialFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpEffect2D", "resource", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getEffect2D), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setEffect2D), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Finish", static_cast<MT_MFUNC>(&::uEffect2D::doFinish), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Restart", static_cast<MT_MFUNC>(&::uEffect2D::doRestart), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Clear", static_cast<MT_MFUNC>(&::uEffect2D::doClear), 0u);
    s << MtProperty(static_cast<MtObject*>(this), "KeepHoldOff", static_cast<MT_MFUNC>(&::uEffect2D::doKeepHoldOff), 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorNum", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getGeneratorNum), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorMoveNum", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getGeneratorMoveNum), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mGeneratorBuffSize", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getGeneratorBuffSize), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setDummyU32), 129u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mRTBaseMapColor", &mRTBaseMapColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRTNormalMapColor", &mRTNormalMapColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mRTMaskMapAlpha", reinterpret_cast<MT_MFUNC>(&::uEffect2D::getRTMaskMapAlpha), reinterpret_cast<MT_MFUNC>(&::uEffect2D::setRTMaskMapAlpha), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool uEffect2D::getSchedulerMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 4) >> 2);
}

static auto ddon_emit_0x01b66260 __attribute__((used)) = &uEffect2D::setSchedulerMode;

bool uEffect2D::getEventMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 8) >> 3);
}

static auto ddon_emit_0x01b66290 __attribute__((used)) = &uEffect2D::setEventMode;

static auto ddon_emit_0x01b662b0 __attribute__((used)) = &uEffect2D::setTimerControlMode;

bool uEffect2D::getWorldPosMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 273)) & 2) >> 1);
}

static auto ddon_emit_0x01b662e0 __attribute__((used)) = &uEffect2D::setWorldPosMode;

static auto ddon_emit_0x01b66300 __attribute__((used)) = &uEffect2D::getDeltaTimeCoef;

static auto ddon_emit_0x01b66310 __attribute__((used)) = &uEffect2D::setDeltaTimeCoef;

static auto ddon_emit_0x01b66320 __attribute__((used)) = &uEffect2D::getEndType;

static auto ddon_emit_0x01b66330 __attribute__((used)) = &uEffect2D::setEndType;

static auto ddon_emit_0x01b66350 __attribute__((used)) = &uEffect2D::getTimer;

static auto ddon_emit_0x01b66360 __attribute__((used)) = &uEffect2D::setTimer;

static auto ddon_emit_0x01b66370 __attribute__((used)) = &uEffect2D::getLoopFrame;

void uEffect2D::setLoopFrame(u32 LoopFrame) {
    if (mLoopFrame != LoopFrame) {
        mLoopFrame = LoopFrame;
    }
}

static auto ddon_emit_0x01b663c0 __attribute__((used)) = &uEffect2D::getLifeFrame;

void uEffect2D::setLifeFrame(u32 LifeFrame) {
    if (mLifeFrame != LifeFrame) {
        mLifeFrame = mLifeTimer = LifeFrame;
    }
}

static auto ddon_emit_0x01b66430 __attribute__((used)) = &uEffect2D::getWaitFrame;

static auto ddon_emit_0x01b66440 __attribute__((used)) = &uEffect2D::setWaitFrame;

static auto ddon_emit_0x01b66450 __attribute__((used)) = &uEffect2D::getKillNo;

static auto ddon_emit_0x01b66460 __attribute__((used)) = &uEffect2D::setKillNo;

static auto ddon_emit_0x01b66470 __attribute__((used)) = &uEffect2D::getSizeAdjustType;

static auto ddon_emit_0x01b66480 __attribute__((used)) = &uEffect2D::setSizeAdjustType;

bool uEffect2D::getGroupFlagBit(u32 No) const {
    return ((static_cast<unsigned long>(mGroupFlag) >> static_cast<unsigned long>(No & 31u)) & 1ul) != 0;
}

static auto ddon_emit_0x01b664c0 __attribute__((used)) = &uEffect2D::setGroupFlagBit;

static auto ddon_emit_0x01b664f0 __attribute__((used)) = &uEffect2D::getFlagBitNum;

void uEffect2D::setDummyU32(u32) {
}

bool uEffect2D::getMaterialFlagBit(u32 No) const {
    return ((static_cast<unsigned long>(mMaterialFlag) >> static_cast<unsigned long>(No & 31u)) & 1ul) != 0;
}

static auto ddon_emit_0x01b66530 __attribute__((used)) = &uEffect2D::setMaterialFlagBit;

static auto ddon_emit_0x01b66560 __attribute__((used)) = &uEffect2D::getEffect2D;

void uEffect2D::setEffect2D(rEffect2D* pEffect2D) {
    releaseGenerator();
    mCreateFlag = 0;
    mRTFlag = 0;
    if (mpEffect2D != nullptr) {
        mpEffect2D->release();
        mpEffect2D = nullptr;
    }
    mpEffect2D = pEffect2D;
    if (mpEffect2D != nullptr) {
        mpEffect2D->addRef();
        mBaseFps = mpEffect2D->getBaseFps();
        rEffect2D::E2D_UNIT* pUnitParam = mpEffect2D->getE2DUnit();
        if (pUnitParam != nullptr) {
            mDrawPriority = pUnitParam->DrawPriority;
            if ((pUnitParam->UnitOptionFlag & rEffect2D::UNIT_OPTION_FLAG_DRAW_VIEW) != 0) {
                setDrawView(pUnitParam->DrawView);
            }
        }
    } else {
        mStatus |= STATUS_IMPROPER_RESOURCE;
        mBaseFps = sMain::getInstance()->getFps();
        return;
    }
    if ((mStatus & STATUS_SCHEDULER) == 0) {
        createGenerator();
    }
}

void uEffect2D::doFinish() {
    for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
        mGenerator[ctr].finish();
        mGenerator[ctr].setKeepHoldFlag(0);
    }
}

void uEffect2D::doClear() {
    releaseGenerator();
    mCreateFlag = 0;
    mRTFlag = 0;
    if (mpEffect2D != nullptr) {
        mpEffect2D->release();
        mpEffect2D = nullptr;
    }
    if (mpTempTexture[0] != nullptr) {
        mpTempTexture[0]->release();
        mpTempTexture[0] = nullptr;
    }
    if (mpTempTexture[1] != nullptr) {
        mpTempTexture[1]->release();
        mpTempTexture[1] = nullptr;
    }
    if (mpTempTexture[2] != nullptr) {
        mpTempTexture[2]->release();
        mpTempTexture[2] = nullptr;
    }
    if (mpTempTexture[3] != nullptr) {
        mpTempTexture[3]->release();
        mpTempTexture[3] = nullptr;
    }
    if (mpDepthStencil[0] != nullptr) {
        mpDepthStencil[0]->release();
        mpDepthStencil[0] = nullptr;
    }
    if (mpDepthStencil[1] != nullptr) {
        mpDepthStencil[1]->release();
        mpDepthStencil[1] = nullptr;
    }
    if (mpDepthStencil[2] != nullptr) {
        mpDepthStencil[2]->release();
        mpDepthStencil[2] = nullptr;
    }
    if (mpDepthStencil[3] != nullptr) {
        mpDepthStencil[3]->release();
        mpDepthStencil[3] = nullptr;
    }
    mGroupFlag = 0xFFFFFFFF;
    mMaterialFlag = 0xFFFFFFFF;
}

void uEffect2D::doKeepHoldOff() {
    for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
        mGenerator[ctr].mKeepHoldFlag = 0;
    }
}

static auto ddon_emit_0x01b66570 __attribute__((used)) = &uEffect2D::getGeneratorNum;

static auto ddon_emit_0x01b66580 __attribute__((used)) = &uEffect2D::getGeneratorMoveNum;

static auto ddon_emit_0x01b66590 __attribute__((used)) = &uEffect2D::getGeneratorBuffSize;

static auto ddon_emit_0x01b665a0 __attribute__((used)) = &uEffect2D::getRTMaskMapAlpha;

static auto ddon_emit_0x01b665b0 __attribute__((used)) = &uEffect2D::setRTMaskMapAlpha;

MtUI* uEffect2D::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

u64 uEffect2D::getSystemUnitGroup() const {
    return 16;
}

bool uEffect2D::getBoundary(MtSphere* pdst) {
    pdst->pos.x = mPos.x;
    pdst->pos.y = mPos.y;
    pdst->pos.z = mPos.z;
    pdst->r = 100.0f;
    return true;
}

MT_CTSTR uEffect2D::getName() {
    rEffect2D* v0_0 = mpEffect2D;
    unsigned int i0_1;
    unsigned int v0_3;
    if (v0_0 == nullptr) {
        return this->cUnit::getName();
    } else {
        i0_1 = 0;
        v0_3 = 0;
    }
    for (;;) {
        if (v0_0->mPath[i0_1] == 0) {
            break;
        } else {
            if (v0_0->mPath[i0_1] == 92) {
                v0_3 = i0_1 + 1u;
            }
            i0_1 += 1u;
        }
    }
    return &v0_0->mPath[v0_3];
}

void uEffect2D::updateWorldMatrix() {
    if (mpParent != nullptr) {
        if (mpParent->isEnable()) {
            if (mParentNo < 0) {
                mWmat = mpParent->mWmat;
            } else {
                mWmat = mpParent->getWorldMatrix(mParentNo);
            }
            mPos = MtVector3(mWmat.m[3].x, mWmat.m[3].y, mWmat.m[3].z);
            if (!checkRelation()) {
                switch (mEndType) {
                    case 2:
                        for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
                            mGenerator[ctr].setKeepHoldFlag(0);
                        }
                        break;
                    case 1:
                        mStatus |= STATUS_FINISH;
                        break;
                    case 0:
                        for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
                            mGenerator[ctr].finish();
                            mGenerator[ctr].setKeepHoldFlag(0);
                        }
                        break;
                    default:
                        break;
                }
            }
        } else {
            setEffectParent(nullptr);
            switch (mEndType) {
                case 2:
                    for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
                        mGenerator[ctr].setKeepHoldFlag(0);
                    }
                    break;
                case 1:
                    mStatus |= STATUS_FINISH;
                    break;
                case 0:
                    for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
                        mGenerator[ctr].finish();
                        mGenerator[ctr].setKeepHoldFlag(0);
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

void uEffect2D::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mWmat.m[3] += MtVector4(offset, 0.0f);
    mPos += offset;
    for (u32 ctr = 0; ctr < mGeneratorNum; ++ctr) {
        mGenerator[ctr].applyWorldOffset(offset);
    }
}

void uEffect2D::setEffectParent(uCoord* pParent) {
    if (pParent != nullptr) {
        mpParent = pParent;
        mStatus = mStatus | 512u;
    } else {
        mpParent = nullptr;
    }
}

void uEffect2D::setAlphaRate(f32 AlphaRate) {
    mAlphaRate = AlphaRate;
    if (0.0f > AlphaRate) {
        mAlphaRate = 0.0f;
    } else {
        if (AlphaRate > 1.0f) {
            mAlphaRate = 1.0f;
        }
    }
}

void uEffect2D::setResourceParam(rEffect2D* pEffect2D, u32 GroupFlag, u32 MaterialFlag) {
    mGroupFlag = GroupFlag;
    mMaterialFlag = MaterialFlag;
    setEffect2D(pEffect2D);
}

bool uEffect2D::checkRelation() {
    return true;
}

__attribute__((weak)) bool uEffect2D::initUnitParam() {
    DDON_STUB("uEffect2D::initUnitParam")
    return {};
}

__attribute__((weak)) bool uEffect2D::createGenerator() {
    DDON_STUB("uEffect2D::createGenerator")
    return {};
}

bool uEffect2D::getParticleTotalSize(u32 ListNo, cEffectValueU32& Value) {
    rEffect2D::E2D_INDEX* pIndex = reinterpret_cast<rEffect2D::E2D_INDEX*>(mpEffect2D->getE2DUnit() + 1) + ListNo;
    rEffect2D::E2D_PARTICLE_COMMON* pParticleParam = pIndex->ParticleParamOffset != 0 ? reinterpret_cast<rEffect2D::E2D_PARTICLE_COMMON*>(mpEffect2D->mpParamBuff + pIndex->ParticleParamOffset) : nullptr;
    u32 particleSize = getParticleSize(pIndex->ParticleType);
    if (particleSize == 0) {
        return false;
    }
    particleSize += getParticlePosSize(pIndex->ParticleType, pParticleParam);
    particleSize += getParticleLifeSize(pIndex->LifeType);
    particleSize += getParticleMoveSize(pIndex->MoveType);
    rEffect2D::E2D_GENERATOR* pGeneratorParam = pIndex->GeneratorParamOffset != 0 ? reinterpret_cast<rEffect2D::E2D_GENERATOR*>(mpEffect2D->mpParamBuff + pIndex->GeneratorParamOffset) : nullptr;
    if (pGeneratorParam == nullptr) {
        return false;
    }
    Value.mValue0 = pGeneratorParam->ParticleNum;
    Value.mValue1 = particleSize;
    return true;
}

void uEffect2D::releaseGenerator() {
    if (mGenerator != nullptr) {
        MtMemoryAllocator::getAllocator(uEffect2D::DTI)->memFree(static_cast<void*>(mGenerator));
        mGenerator = nullptr;
    }
    mGeneratorNum = 0;
    mGeneratorMoveNum = 0;
    mDrawBuffSize = 0;
    mKillNo = 0;
    mCreateFlag = 0;
}

void uEffect2D::correctColorIntensity(cParticle2DGenerator* pGenerator, MtColor* pColor, u32 ColorNum, u32* pIntensity, const MtFloat2& Pos) {
}

void uEffect2D::initParticleMoveCustom(cParticle2DGenerator* pGenerator, cParticle2D* pParticle, cParticle2DMoveCustom* pParticleMove, const MtFloat2& Ofs, const MtFloat2& Dir) {
    MtFloat2 screenPos = pGenerator->getScreenPos();
    pParticle->initPos(MtFloat2(screenPos.x + Ofs.x, screenPos.y + Ofs.y));
    pParticleMove->setOfs(Ofs);
    pParticleMove->setDir(Dir);
}

bool uEffect2D::moveParticleMoveCustom(cParticle2DGenerator* pGenerator, cParticle2D* pParticle, cParticle2DMoveCustom* pParticleMove) {
    MtFloat2 ofs = pParticleMove->mOfs;
    MtFloat2 screenPos;
    screenPos.x = pGenerator->mScreenPos.x + ofs.x;
    screenPos.y = pGenerator->mScreenPos.y + ofs.y;
    pParticle->mPos[pParticle->mCurDataIndex] = screenPos;
    return true;
}

s32 uEffect2D::getDrawAlphaRate(cDraw* pDraw) const {
    f32 alphaRate = mAlphaRate;
    rEffect2D::E2D_UNIT* pUnitParam = mpEffect2D->getE2DUnit();
    if ((pUnitParam->UnitOptionFlag & rEffect2D::UNIT_OPTION_FLAG_CULLING) != 0) {
        MtVector3 camPos(::nEffect::getViewInversePos(pDraw));
        f32 camDist = (camPos - mPos).length();
        if (camDist <= pUnitParam->CullingDistNearStart || camDist >= pUnitParam->CullingDistFarEnd) {
            alphaRate = 0.0f;
        } else if (camDist < pUnitParam->CullingDistNearEnd) {
            if ((pUnitParam->UnitOptionFlag & rEffect2D::UNIT_OPTION_FLAG_CULLING_NEAR_CLIP) != 0) {
                alphaRate = 0.0f;
            } else {
                alphaRate *= (camDist - pUnitParam->CullingDistNearStart) / (pUnitParam->CullingDistNearEnd - pUnitParam->CullingDistNearStart);
            }
        } else if (camDist > pUnitParam->CullingDistFarStart) {
            if ((pUnitParam->UnitOptionFlag & rEffect2D::UNIT_OPTION_FLAG_CULLING_FAR_CLIP) != 0) {
                alphaRate = 0.0f;
            } else {
                alphaRate *= 1.0f - (camDist - pUnitParam->CullingDistFarStart) / (pUnitParam->CullingDistFarEnd - pUnitParam->CullingDistFarStart);
            }
        }
    }
    return static_cast<s32>(alphaRate * 256.0f);
}

bool uEffect2D::isSubSceneDraw(cDraw* pDraw) const {
    return (pDraw->mContext.drawmode & nDraw::MODE_DEFAULT) != 0;
}

u32 uEffect2D::getParticleSize(u32 ParticleType) {
    switch (ParticleType) {
        case 0:
        {
            return 200;
        }
        case 1:
        {
            return 200;
        }
        case 2:
        {
            return 168;
        }
        case 3:
        {
            return 136;
        }
        case 4:
        {
            return 240;
        }
        default:
        {
            return 0;
        }
    }
}

u32 uEffect2D::getParticlePosSize(u32 ParticleType, rEffect2D::E2D_PARTICLE_COMMON* pParticleParam) {
    u32 size = 0;
    if (pParticleParam != nullptr) {
        u32 lineOfsNum = 0;
        u32 lineType = rEffect2D::LINE_TYPE_NUM;
        switch (ParticleType) {
        case rEffect2D::PARTICLE_TYPE_POLYLINE: {
            rEffect2D::E2D_PARTICLE_POLYLINE* pPolylineParam = static_cast<rEffect2D::E2D_PARTICLE_POLYLINE*>(pParticleParam);
            lineOfsNum = pPolylineParam->LineOfsNum;
            lineType = pPolylineParam->LineType;
            break;
        }
        case rEffect2D::PARTICLE_TYPE_TEXLINE: {
            rEffect2D::E2D_PARTICLE_TEXLINE* pTexlineParam = static_cast<rEffect2D::E2D_PARTICLE_TEXLINE*>(pParticleParam);
            lineOfsNum = pTexlineParam->LineOfsNum;
            lineType = pTexlineParam->LineType;
            break;
        }
        case rEffect2D::PARTICLE_TYPE_LINE: {
            rEffect2D::E2D_PARTICLE_LINE* pLineParam = static_cast<rEffect2D::E2D_PARTICLE_LINE*>(pParticleParam);
            lineOfsNum = pLineParam->LineOfsNum;
            lineType = pLineParam->LineType;
            break;
        }
        case rEffect2D::PARTICLE_TYPE_MODEL: {
            rEffect2D::E2D_PARTICLE_MODEL* pModelParam = static_cast<rEffect2D::E2D_PARTICLE_MODEL*>(pParticleParam);
            if (pModelParam->TexScrollParamOffset != 0) {
                size = 32;
            }
            break;
        }
        }
        if (lineOfsNum != 0) {
            switch (lineType) {
            case rEffect2D::LINE_TYPE_FIX:
                size = (sizeof(cEffectLineFix2D) + sizeof(MtFloat2) * 2 * lineOfsNum + 15) & ~15u;
                break;
            case rEffect2D::LINE_TYPE_LENGTH:
                size = (sizeof(cEffectLineLength2D) + sizeof(MtFloat2) * 2 * lineOfsNum + 15) & ~15u;
                break;
            default:
                size = (sizeof(MtFloat2) * 3 * lineOfsNum + 15) & ~15u;
                break;
            }
        }
    }
    return size;
}

u32 uEffect2D::getParticleLifeSize(u32 LifeType) {
    switch (LifeType - 1u) {
        case 0:
        {
            return 16;
        }
        case 1:
        {
            return 16;
        }
        case 2:
        {
            return 16;
        }
        case 3:
        {
            return 16;
        }
        case 4:
        {
            return 16;
        }
        case 5:
        {
            return 16;
        }
        case 6:
        {
            return 48;
        }
        case 7:
        {
            return 48;
        }
        default:
        {
            return 0;
        }
    }
}

u32 uEffect2D::getParticleMoveSize(u32 MoveType) {
    switch (MoveType) {
        case 0:
        {
            return 16;
        }
        case 1:
        {
            return 64;
        }
        case 2:
        {
            return 64;
        }
        case 3:
        {
            return 16;
        }
        default:
        {
            return 0;
        }
    }
}

const MtDTI& uEffect2D::getDTI() const {
    return uEffect2D::DTI;
}

bool uEffect2D::getSleepMode() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 2) >> 1);
}

void uEffect2D::setSleepMode(bool Mode) {
    if (Mode) {
        mStatus = mStatus | 2u;
    } else {
        mStatus = mStatus & 65533u;
    }
}

bool uEffect2D::getRestartFlag() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 272)) & 16) >> 4);
}

void uEffect2D::setRestartFlag(bool Flag) {
    if (Flag) {
        mStatus = mStatus | 16u;
    } else {
        mStatus = mStatus & 65519u;
    }
}

