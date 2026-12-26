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
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uMirror::usage() {
}

const MtDTI& uMirror::getDTI() const {
    return uMirror::DTI;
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

MtUI* uMirror::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

__attribute__((weak)) void uMirror::move() {
    DDON_STUB("uMirror::move")
    /* stub */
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

__attribute__((weak)) void uMirror::draw(cDraw* pdraw) {
    DDON_STUB("uMirror::draw")
    /* stub */
}

void uMirror::setAngle(const MtVector3& agl) {
    MtMatrix mat;
    mat.setRotateZXY(agl);
    mQuat.setRotationMatrix(mat);
}

void uMirror::setAngleZXY(const MtVector3& agl) {
    setAngle(agl);
}

__attribute__((weak)) MtVector3 uMirror::getAngle() const {
    DDON_STUB("uMirror::getAngle")
    __builtin_unreachable();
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

MtColor uMirror::getClearColor() {
    MtColor result;
    result.rgba = mClearColor.rgba;
    return result;
}

void uMirror::setClearColor(const MtColor& c) {
    mClearColor.rgba = c.rgba;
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

static auto ddon_emit_0x01b63290 __attribute__((used)) = &uMirror::getDrawDist;

static auto ddon_emit_0x01b632a0 __attribute__((used)) = &uMirror::setDrawDist;

__attribute__((weak)) void uMirror::createTempTex() {
    DDON_STUB("uMirror::createTempTex")
    /* stub */
}

__attribute__((weak)) void uMirror::drawMirrorSetup(cDraw* pdraw) {
    DDON_STUB("uMirror::drawMirrorSetup")
    /* stub */
}

__attribute__((weak)) void uMirror::drawMirror(cDraw* pdraw) {
    DDON_STUB("uMirror::drawMirror")
    /* stub */
}

__attribute__((weak)) void uMirror::drawBlur(cDraw* pdraw) {
    DDON_STUB("uMirror::drawBlur")
    /* stub */
}

__attribute__((weak)) void uMirror::setupBlurParam(cDraw* pdraw, const f32* weights, u32 w) {
    DDON_STUB("uMirror::setupBlurParam")
    /* stub */
}

inline uMirror::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMirror::MyDTI uMirror::DTI("uMirror", &::cUnit::DTI, 400ul, 0u, 0u);

MtObject* uMirror::MyDTI::newInstance() const {
    return new (16u) uMirror;
}

