// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uGrass2.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtEaseCurve.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawShader.h"
#include "rGrass.h"
#include "rGrass2.h"
#include "sGrass.h"
#include "sScene.h"
#include "sShader2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGrass2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGrass2::MyDTI uGrass2::DTI("uGrass2", &::cUnit::DTI, 40992ul, 0u, 0u);

__attribute__((weak)) MtObject* uGrass2::MyDTI::newInstance() const {
    DDON_STUB("uGrass2::MyDTI::newInstance")
    return nullptr;
}

void uGrass2::usage() {
}

__attribute__((noinline)) uGrass2::~uGrass2() {
    DDON_STUB("uGrass2::~uGrass2")
    /* stub */
}

void uGrass2::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpGrass", "resource", reinterpret_cast<MT_MFUNC>(&::uGrass2::getResource), reinterpret_cast<MT_MFUNC>(&::uGrass2::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mFadeBeginDistance", &mFadeBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeEndDistance", &mFadeEndDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNearClipDistance", &mNearClipDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeCurve", &mFadeCurve, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mForcedFade", &mForcedFade, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mVisiblePercent", &mVisiblePercent, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPopping", &mPopping, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mRenderMode", &mRenderMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mTextureQuality", &mTextureQuality, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPCFType", &mPCFType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mZPrepassEnable", &mZPrepassEnable, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBillboardMode", &mBillboardMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionScale", &mAmbientOcclusion.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "AmbientOcclusionOffset", &mAmbientOcclusion.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapScale", &mAmbientOcclusion.z, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "LightMapOffset", &mAmbientOcclusion.w, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColorTweak", &mColorTweak, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mLightGroup", &mLightGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMaxLightNum", &mMaxLightNum, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mSH", &mSH, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWindGroup", &mWindGroup, 2048u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mOneFrameTrial", &mOneFrameTrial, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCacheBeginDistance", &mCacheBeginDistance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDebug", &mDebug, 0u, 0u);
}

rGrass2* uGrass2::getResource() {
    return mpGrass;
}

void uGrass2::setResource(rGrass2* p_resource) {
    if (p_resource != nullptr) {
        p_resource->addRef();
    }
    if (mpGrass != nullptr) {
        mpGrass->release();
        mpGrass = nullptr;
    }
    mpGrass = p_resource;
    
    if (p_resource != nullptr) {
        const nDraw::CBUFFER* pcbuf = static_cast<const nDraw::CBUFFER*>(sShader2::getInstance()->getObject(0x2f6u));
        for (u32 kind = 0; kind < rGrass2::MAX_CHANNEL; kind++) {
            rGrass2Setting* p_Setting = mpGrass->getSetting(kind);
            if (p_Setting != nullptr) {
                for (u32 set = 0; set < 8; set++) {
                    if (mpGrassMaterials[kind][set] != nullptr) {
                        MtMemoryAllocator::getAllocator(uGrass2::DTI)->memFree(mpGrassMaterials[kind][set]);
                    }
                    mpGrassMaterials[kind][set] = static_cast<nDraw::ConstantTable*>(MtMemoryAllocator::getAllocator(uGrass2::DTI)->memAlloc(pcbuf->size * 4, 16));
                    memcpy(mpGrassMaterials[kind][set], pcbuf->pinitvalues, pcbuf->size * 4);
                }
            }
        }
    }
}

MtUI* uGrass2::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uGrass2::setup() {
    (sGrass::mpInstance)->sGrass::addGrass(static_cast<MtObject*>(this));
}

__attribute__((weak)) void uGrass2::move() {
    DDON_STUB("uGrass2::move")
    /* stub */
}

void uGrass2::sync() {
    if (getDrawMode() & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) {
        const bool new_mode = (mRenderMode & QL_PER_PIXEL_SHADOW) == 0;
        if (mUsingPointLightMask != new_mode) {
            if (new_mode) {
                sGrass::getInstance()->initLightMask();
            } else {
                sGrass::getInstance()->releaseLightMask();
            }
            mUsingPointLightMask = new_mode;
        }
    } else {
        if (mUsingPointLightMask) {
            sGrass::getInstance()->releaseLightMask();
            mUsingPointLightMask = false;
        }
    }
}

void uGrass2::applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset) {
    mOffset.x = absolute_offset.x;
    mOffset.y = absolute_offset.y;
    mOffset.z = absolute_offset.z;
    mOffset.pad_ = 0.0f;
}

__attribute__((weak)) u32 uGrass2::drawEntry(cDraw* pdraw, uGrass2::Entry* p_entry) {
    DDON_STUB("uGrass2::drawEntry")
    return {};
}

__attribute__((weak)) void uGrass2::setupCommon(cDraw* pdraw) {
    DDON_STUB("uGrass2::setupCommon")
    /* stub */
}

void uGrass2::setupPoint(cDraw* pdraw) {
    setupCommon(pdraw);
    pdraw->setAlphaTest(false, nDraw::CMP_ALWAYS, 0, true);
    pdraw->setPrimitiveTopology(nDraw::PT_POINTLIST);
    sGrass::getInstance()->set6PointIndexBuffer(pdraw);
    nDraw::ConstantTable* pctCommon = pdraw->beginConstantBuffer(0x2f5u, true);
    if (pctCommon != nullptr) {
        pctCommon->setVectorF(0x4c00u, &mFadeParam.x);
        pdraw->endConstantBuffer(0x2f5u);
    }
    pdraw->setFunction(0x994u, 0x994u);
    pdraw->setFunction(0x6acu, 0x6acu);
    pdraw->setFunction(0x9b0u, 0x0b8929b1u);
}

__attribute__((weak)) void uGrass2::drawPoint(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawPoint")
    /* stub */
}

void uGrass2::setupTriangle(cDraw* pdraw) {
    setupCommon(pdraw);
    bool ATC = sGrass::getInstance()->mUseAlphaToCoverage;
    pdraw->setBlendState(ATC ? 0x305u : 0x4d2c8185u, MtColor::White);
    pdraw->setAlphaTest(true, nDraw::CMP_GREATER_EQUAL, 127, true);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLELIST);
    pdraw->setIndexBuffer(sGrass::getInstance()->mp6IndexBuffer, 0);
    pdraw->setFunction(0xb9287994u, mBillboardMode ? 0xb9287994u : 0xce871995u);
    pdraw->setFunction(0x9bcu, 0x9bcu);
    pdraw->setFunction(0x9bfu, 0x9bfu);
    pdraw->setFunction(0x9b0u, 0xb8929b1u);
    pdraw->setFunction(0x988u, 0x52da198au);
    pdraw->setFunction(0x985u, 0x42e35987u);
    pdraw->setFunction(0x9a4u, 0x9a4u);
    if (mRenderMode != 9) {
        pdraw->setFunction(0x98bu, 0x40dd398du);
        pdraw->setFunction(0x98eu, 0xed763990u);
    } else {
        pdraw->setFunction(0x98bu, 0x98bu);
        pdraw->setFunction(0x98eu, 0x98eu);
    }
    pdraw->setFunction(0x991u, 0x76058992u);
    pdraw->setFunction(0x498u, 0x498u);
    const SO_HANDLE TQ[3] = {0xaee182f4u, 0x93bbf17bu, 0xa82cc17cu};
    pdraw->mContext.states[0x2f4] = pdraw->mDefaultStates[TQ[mTextureQuality] & 0xFFFu];
}

__attribute__((weak)) void uGrass2::drawShadowReceiver(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawShadowReceiver")
    /* stub */
}

__attribute__((weak)) void uGrass2::drawDefault(cDraw* pdraw) {
    DDON_STUB("uGrass2::drawDefault")
    /* stub */
}

nDraw::ConstantTable* uGrass2::calcBillboard(cDraw* pdraw, rGrass::cSetting& setting, const MtMatrix& billboard_matrix) {
    f32 width = setting.getScale();
    f32 height = (width * setting.getAspect()) * 2.0f;
    f32 cb = setting.getCurveBeginValue();
    f32 ce = setting.getCurveEndValue();
    MtVector4 BB[16];
    if (pdraw->isClockwise()) {
        BB[0] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[8] = BB[0];
        BB[1] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[9] = BB[1];
        BB[6] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[14] = BB[6];
        BB[7] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[15] = BB[7];
    } else {
        BB[0] = MtVector4(width, 0.0f, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[8] = BB[0];
        BB[1] = MtVector4(-width, 0.0f, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[9] = BB[1];
        BB[6] = MtVector4(width, height, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[14] = BB[6];
        BB[7] = MtVector4(-width, height, 0.0f, 0.0f).transformNormal(billboard_matrix);
        BB[15] = BB[7];
    }
    BB[0].w = cb;
    BB[8].w = cb;
    BB[1].w = cb;
    BB[9].w = cb;
    BB[6].w = ce;
    BB[14].w = ce;
    BB[7].w = ce;
    BB[15].w = ce;
    nDraw::ConstantTable* pctGrass = pdraw->beginConstantBuffer(0x2f7u, true);
    if (pctGrass != nullptr) {
        pctGrass->setVectorArrayF(0x0c00u, &BB[0].x, 16u);
        pdraw->endConstantBuffer(0x2f7u);
    }
    return pctGrass;
}

void uGrass2::draw(cDraw* pdraw) {
    u32 draw_mode = pdraw->getDrawMode() & getDrawMode();
    if (draw_mode == 0 || mpGrass == nullptr || mpGrass->getClusterNum() == 0) {
        return;
    }
    if (sGrass::getInstance()->isFlushed()) {
        return;
    }
    pdraw->pushContext(false);
    if (draw_mode & (nDraw::MODE_DEFAULT | nDraw::MODE_REFLECTION | nDraw::MODE_ENV)) {
        if (!(mRenderMode & QL_DEFERRED_RENDERING)) {
            pdraw->setAutoZPass(mZPrepassEnable);
            drawDefault(pdraw);
        }
    } else if (draw_mode & (nDraw::MODE_SHADOW0_RECV | nDraw::MODE_SHADOW1_RECV)) {
        if (mRenderMode & QL_PER_PIXEL_SHADOW) {
            drawShadowReceiver(pdraw);
        }
    }
    pdraw->popContext(false);
}

const MtDTI& uGrass2::getDTI() const {
    return uGrass2::DTI;
}

