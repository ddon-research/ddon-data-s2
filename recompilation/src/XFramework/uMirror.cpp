// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "uMirror.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nDrawInputLayout.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "rRenderTargetTexture.h"
#include "sShader2.h"
#include "sUnit.h"
#include "uCoord.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uMirror::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMirror::MyDTI uMirror::DTI("uMirror", &::cUnit::DTI, 400ul, 0u, 0u);

MtObject* uMirror::MyDTI::newInstance() const {
    return new (16u) uMirror;
}

void uMirror::usage() {
}

uMirror::uMirror() {
    setDrawMode(1);
    mPos = MtVector3::Zero;
    mQuat = MtQuaternion::Identity;
    mScale = MtVector3::One;
    mWmat = MtMatrix::Identity;
    mPlane = MtPlane(MtVector3::AxisZ, MtVector3::Zero);
    mReflection.setReflection(mPlane);
    mRectSize.x = 100.0f;
    mRectSize.y = 100.0f;
    mFar = 1000.0f;
    mMSAA = MSAA_NONE;
    mpTempTex = nullptr;
    mpRTarget = nullptr;
    mpRTTex = nullptr;
    mClearColor = MtColor::Gray;
    f32 d = 2.0f;
    f32 n = 0.0f;
    for (s32 x = -4; x <= 4; x++) {
        f32 w = expf(-(x * x) / d);
        mGaussianWeights[x + 4] = MtVector4(w);
        n += w;
    }
    for (u32 i = 0; i < 9; i++) {
        mGaussianWeights[i] *= 1.0f / n;
    }
    mBlur = 0.0f;
    mpParent = nullptr;
    mParentNo = -1;
    mDrawDist = 4000000.0f;
    mDisp = false;
    mInit = false;
    mpDepthStencil = nullptr;
    nDraw::InputLayout* playout = sShader2::getInstance()->getInputLayout(54);
    nDraw::INPUT_ELEMENT ie_normal;
    for (u32 j = 0; j < playout->getElementNum(); j++) {
        const nDraw::INPUT_ELEMENT* p_ie = &playout->getElements()[j];
        if (strcmp("Normal", p_ie->sname) == 0) {
            ie_normal = *p_ie;
        }
    }
    ie_normal.start = 0;
    ie_normal.offset = 0;
    mIE = ie_normal;
}

void uMirror::setClearColor(const MtColor& c) {
    mClearColor.rgba = c.rgba;
}

uMirror::~uMirror() {
    if (mpRTTex != nullptr) {
        mpRTTex->release();
        mpRTTex = nullptr;
    }
    if (mpRTarget != nullptr) {
        mpRTarget->release();
        mpRTarget = nullptr;
    }
    if (mpTempTex != nullptr) {
        mpTempTex->release();
        mpTempTex = nullptr;
    }
    if (mpDepthStencil == nullptr) {
        return;
    }
    mpDepthStencil->release();
    mpDepthStencil = nullptr;
}

void uMirror::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mAngle", reinterpret_cast<MT_MFUNC>(&::uMirror::getAngle), reinterpret_cast<MT_MFUNC>(&::uMirror::setAngleZXY), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mQuat", &mQuat, 1024u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpParent", reinterpret_cast<MtObject* *>(&mpParent), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mParentNo", &mParentNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mReflection", &mReflection, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWmat", &mWmat, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mDrawDist", reinterpret_cast<MT_MFUNC>(&::uMirror::getDrawDist), reinterpret_cast<MT_MFUNC>(&::uMirror::setDrawDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "mClearColor", reinterpret_cast<MT_MFUNC>(&::uMirror::getClearColor), reinterpret_cast<MT_MFUNC>(&::uMirror::setClearColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "mRectSize", reinterpret_cast<MT_MFUNC>(&::uMirror::getRectSize), reinterpret_cast<MT_MFUNC>(&::uMirror::setRectSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFar", reinterpret_cast<MT_MFUNC>(&::uMirror::getFar), reinterpret_cast<MT_MFUNC>(&::uMirror::setFar), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpRTTex", "resource", reinterpret_cast<MT_MFUNC>(&::uMirror::getRenderTargetTexture), reinterpret_cast<MT_MFUNC>(&::uMirror::setRenderTargetTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mBlur", &mBlur, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDisp", &mDisp, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMSAA", &mMSAA, 0u, 0u);
}

MtVector3 uMirror::getAngle() const {
    MtMatrix mat;
    mat.setRotateQuaternion(mQuat);
    return mat.eulerAngleZXY();
}

void uMirror::setAngleZXY(const MtVector3& agl) {
    setAngle(agl);
}

static auto ddon_emit_0x01b63290 __attribute__((used)) = &uMirror::getDrawDist;

static auto ddon_emit_0x01b632a0 __attribute__((used)) = &uMirror::setDrawDist;

MtColor uMirror::getClearColor() {
    MtColor result;
    result.rgba = mClearColor.rgba;
    return result;
}

MtFloat2 uMirror::getRectSize() {
    return mRectSize;
}

void uMirror::setRectSize(const MtFloat2& v) {
    mRectSize = v;
}

f32 uMirror::getFar() {
    return mFar;
}

void uMirror::setFar(f32 f) {
    mFar = !(1.0f > f) ? f : 1.0f;
}

rRenderTargetTexture* uMirror::getRenderTargetTexture() {
    return mpRTTex;
}

void uMirror::setRenderTargetTexture(rRenderTargetTexture* pRTTex) {
    if (pRTTex != nullptr) {
        const MtDTI& t0 = pRTTex->getDTI();
        MT_CTSTR v0_1 = rRenderTargetTexture::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                if (mpRTTex != nullptr) {
                    mpRTTex->release();
                    mpRTTex = nullptr;
                }
                pRTTex->addRef();
                mpRTTex = pRTTex;
                mUpdate = true;
                mInit = false;
                return;
            }
        }
    }
}

MtUI* uMirror::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uMirror::setAngle(const MtVector3& agl) {
    MtMatrix mat;
    mat.setRotateZXY(agl);
    mQuat.setRotationMatrix(mat);
}

void uMirror::move() {
    MtMatrix mat;
    mWmat = MtMatrix::Identity;
    mat.setRotateQuaternion(mQuat);
    mWmat *= mat;
    mat.setTranslate(mPos);
    MtMatrix lmat = mWmat * mat;
    if (mpParent && !mpParent->isEnable()) {
        mpParent = nullptr;
    }
    if (mpParent) {
        mWmat = lmat * mpParent->getWorldMatrix(mParentNo);
        mWPos = MtVector3::Zero.transformCoord(mWmat);
    } else {
        mWmat = lmat;
        mWPos = mPos;
    }
    MtVector3 vPlaneNor = MtVector3::AxisZ.transformNormal(mWmat);
    mPlane = MtPlane(vPlaneNor, mWPos);
    mReflection.setReflection(MtVector4(vPlaneNor, mPlane.dist));
}

void uMirror::sync() {
    if (!mUpdate) {
        return;
    }
    if (mpRTTex != nullptr) {
        createTempTex();
    }
    mUpdate = false;
}

void uMirror::createTempTex() {
    if (mpRTarget != nullptr) {
        mpRTarget->release();
        mpRTarget = nullptr;
    }
    mpRTarget = new (16u) nDraw::Texture(getDTI().getName(), "RTMirror", mpRTTex->getHandle()->getWidth(), mpRTTex->getHandle()->getHeight(), 1, 1, nDraw::FORMAT_R16G16B16A16_FLOAT, nDraw::USAGE_RENDERTARGET, 0, nDraw::TEXMEMORY_VRAM);
    if (mpTempTex != nullptr) {
        mpTempTex->release();
        mpTempTex = nullptr;
    }
    mpTempTex = new (16u) nDraw::Texture(mpRTTex->getHandle()->getWidth(), mpRTTex->getHandle()->getHeight(), 1, 1, nDraw::FORMAT_B8G8R8A8_UNORM, nDraw::USAGE_RENDERTARGET, 0, nullptr, 0, nullptr, nDraw::TEXMEMORY_VRAM);
    if (mpDepthStencil != nullptr) {
        mpDepthStencil->release();
        mpDepthStencil = nullptr;
    }
    if (mpRTTex != nullptr) {
        mpDepthStencil = new (16u) nDraw::Texture(getDTI().getName(), "Depth Stencil", mpRTTex->getHandle()->getWidth(), mpRTTex->getHandle()->getHeight(), 1, 1, nDraw::FORMAT_D24_UNORM_S8_UINT, nDraw::USAGE_DEPTHSTENCIL, 0, nDraw::TEXMEMORY_VRAM);
    }
}

void uMirror::draw(cDraw* pdraw) {
    if ((pdraw->getDrawMode() & nDraw::MODE_DEFAULT) == 0 || mpRTTex == nullptr || mpDepthStencil == nullptr) {
        return;
    }
    MtSphere s(mWPos, sqrtf(mRectSize.x * mRectSize.x + mRectSize.y * mRectSize.y));
    if (pdraw->intersectSphere(s) < 0) {
        return;
    }
        MtOBB obb;
    obb.initialize(MtVector3(mRectSize.x * 0.5f, mRectSize.y * 0.5f, 0.0f), mWmat);
    if (pdraw->intersectOBB(obb) < 0) {
        return;
    }
    drawMirror(pdraw);
}

__attribute__((weak)) void uMirror::drawMirror(cDraw* pdraw) {
    DDON_STUB("uMirror::drawMirror")
    /* stub */
}

void uMirror::drawMirrorSetup(cDraw* pdraw) {
    pdraw->setFunction(0xA83u, 0xA83u);
    pdraw->setPrimitiveTopology(nDraw::PT_TRIANGLESTRIP);
}

void uMirror::drawBlur(cDraw* pdraw) {
    pdraw->setTechnique(0x316adb18u, 0, 0);
    pdraw->setFunction(0x4d3u, 0x4d3u);
    uFilter::setSampleCount(pdraw, 9);
    f32 weights[9];
    f32 d = mBlur;
    f32 n = 0.0f;
    for (s32 x = -4; x <= 4; x++) {
        f32 w = expf(-(x * x) / d);
        weights[x + 4] = w;
        n += w;
    }
    for (u32 i = 0; i < 9; i++) {
        weights[i] *= 1.0f / n;
    }
    pdraw->setBlendState(389u, MtColor::White);
    pdraw->setRasterizerState(449u);
    pdraw->setDepthStencilState(440u, 0);
    MtRect vp = pdraw->getViewport();
    MtSize sz = vp.size();
    pdraw->setupScene(MtMatrix::Identity, MtMatrix::Identity, vp, 100.0f);
    pdraw->setRenderTarget(mpTempTex->getRenderTargetView(0), nullptr, 0, 0);
    pdraw->setTexture(0x0af34338u, mpRTTex->getHandle());
    setupBlurParam(pdraw, weights, mpRTTex->getHandle()->getWidth());
    pdraw->mContext.states[529] = pdraw->mDefaultStates[378];
    pdraw->setFunction(0x4d5u, 0xf83ff794u);
    uFilter::copyRegion(pdraw, vp, vp, sz);
    pdraw->setRenderTarget(mpRTTex->getHandle()->getRenderTargetView(0), nullptr, 0, 0);
    pdraw->setTexture(0x0af34338u, mpTempTex);
    setupBlurParam(pdraw, weights, mpRTTex->getHandle()->getHeight());
    pdraw->setFunction(0x4d5u, 0x0be9c795u);
    uFilter::copyRegion(pdraw, vp, vp, sz);
}

void uMirror::setupBlurParam(cDraw* pdraw, const f32* weights, u32 w) {
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(0x210, false);
    if (pct) {
        f32 offsets[9];
        f32 iw = 1.0f / w;
        for (s32 i = -4; i <= 4; i++) {
            offsets[i + 4] = i * iw;
        }
        pct->setVectorF(0x400, MtVector4::Zero);
        pct->setVectorF(0x2400, MtVector4::One);
        pct->setScalarArrayF(0x4000, offsets, 9);
        pct->setScalarArrayF(0x30000, weights, 9);
        pdraw->endConstantBuffer(0x210);
    }
}

const MtDTI& uMirror::getDTI() const {
    return uMirror::DTI;
}

