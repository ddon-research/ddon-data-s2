// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uProjectionEffect.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cParticleManager.h"
#include "cResource.h"
#include "nDraw.h"
#include "nDrawTexture.h"
#include "nPrim.h"
#include "rEffectList.h"
#include "rRenderTargetTexture.h"
#include "rTexture.h"
#include "sEffect.h"
#include "sRender.h"
#include "sScene.h"
#include "uEffect.h"
#include "uProjectionTexture.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uProjectionEffect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uProjectionEffect::MyDTI uProjectionEffect::DTI("uProjectionEffect", &::uEffect::DTI, 768ul, 0u, 0u);

MtObject* uProjectionEffect::MyDTI::newInstance() const {
    return new (16u) uProjectionEffect;
}

void uProjectionEffect::usage() {
}

uProjectionEffect::~uProjectionEffect() {
    if (mpProjectionTexture != nullptr) {
        delete mpProjectionTexture;
        mpProjectionTexture = nullptr;
    }
    if (mpRTTexture != nullptr) {
        mpRTTexture->release();
        mpRTTexture = nullptr;
    }
    if (mpTempTexture == nullptr) {
        return;
    }
    mpTempTexture->release();
    mpTempTexture = nullptr;
}

void uProjectionEffect::setProjectionTexture(bool Mode) {
    if (Mode) {
        if (mpProjectionTexture == nullptr) {
            uProjectionTexture* t0 = new (16u) uProjectionTexture;
            if ((mpProjectionTexture = t0) != nullptr) {
                t0->setTexture(static_cast<rTexture*>(mpRTTexture));
                mpProjectionTexture->setCameraPos(mViewPos);
                mpProjectionTexture->setCameraDir(mViewDir);
                mpProjectionTexture->setUpVector(mViewUpVec);
                mpProjectionTexture->setWidth(mViewWidth);
                mpProjectionTexture->setHeight(mViewHeight);
                mpProjectionTexture->setNear(mViewNear);
                mpProjectionTexture->setFar(mViewFar);
                mpProjectionTexture->setColor(mColor);
                mpProjectionTexture->uProjectionTexture::setDrawPass(mDrawPass);
                mpProjectionTexture->setBlendMode(mBlendMode);
                mpProjectionTexture->setProjectionMode(mProjectionMode);
                mpProjectionTexture->setFov(mFov);
                mpProjectionTexture->setAspectRatio(mAspectRatio);
                mpProjectionTexture->setUVWrap(mUVWrap);
                mpProjectionTexture->setFadeInEnd(mFadeInEnd);
                mpProjectionTexture->setFadeOutStart(mFadeOutStart);
            }
        }
    } else {
        if (mpProjectionTexture != nullptr) {
            delete mpProjectionTexture;
            mpProjectionTexture = nullptr;
        }
    }
}

void uProjectionEffect::sync() {
    this->uEffect::sync();
    if ((mCalcViewPos & 1u) == 0) {
        return;
    }
    mViewPos.x = (mPos.x + mViewOfs.x) - (mViewDirDist * mViewDir.x);
    mViewPos.y = (mPos.y + mViewOfs.y) - (mViewDirDist * mViewDir.y);
    mViewPos.z = (mPos.z + mViewOfs.z) - (mViewDirDist * mViewDir.z);
    mViewPos.pad_ = 0.0f;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setCameraPos(mViewPos);
}

void uProjectionEffect::draw(cDraw* pDraw) {
    if (getSleepMode()) {
        return;
    }
    if ((mDrawEffect & 1u) != 0) {
        this->uEffect::draw(pDraw);
    }
    if ((mDrawProjection & 1u) == 0) {
        return;
    }
    if (mpRTTexture != nullptr) {
        if ((pDraw->mContext.drawmode & 1u) != 0) {
            drawProjectionTexture(pDraw);
        }
    }
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->draw(pDraw);
}

void uProjectionEffect::drawProjectionTexture(cDraw* pDraw) {
    s32 transparency = static_cast<s32>(mTransparencyParam.getViewTransparency(pDraw->getDrawView()) * 256.0f);
    if (transparency == 0) {
        return;
    }
    pDraw->setDrawPass(nDraw::PASS_SUBSCENE, false);
    pDraw->mContext.priority = 0;
    pDraw->beginBranch(nDraw::MODE_DEFAULT, mpEffectList->getPath());
    MtMatrix viewMat;
    MtMatrix projMat;
    viewMat.setLookAtRH(mViewPos, mViewPos + mViewDir, mViewUpVec);
    projMat.setOrthoRH(mViewWidth, mViewHeight, mViewNear, mViewFar);
    pDraw->setupScene(viewMat, projMat, MtRect(0, 0, mpRTTexture->mOrgWidth, mpRTTexture->mOrgHeight), 100.0f);
    sScene::getInstance()->setFogState(pDraw, 0);
    pDraw->setDrawPass(nDraw::PASS_BEGIN, false);
    pDraw->mContext.priority = 1;
    pDraw->mContext.view = pDraw->mContext.view;
    pDraw->mContext.techpass = pDraw->mContext.techpass;
    pDraw->mContext.drawmode = pDraw->mContext.drawmode;
    pDraw->mContext.drawmask_and = pDraw->mContext.drawmask_and;
    pDraw->setRenderTarget(mpRTTexture->mpTexture->mpRTView[0], nullptr, 0, 0);
    pDraw->clear(15, MtColorF::Zero, 1.0f, 0);
    nPrim::beginBranch(pDraw, nullptr, 0, false);
    u8* pDrawBuff = nullptr;
    if (mDrawBuffSize != 0) {
        pDrawBuff = sEffect::getInstance()->getTempBuff(pDraw->getJobThreadIndex(), mDrawBuffSize);
    }
    for (cParticleManager* pManager = mpManager; pManager; pManager = pManager->getNext()) {
        pManager->draw(pDraw, transparency, pDrawBuff);
    }
    nPrim::endBranch(pDraw, nullptr, 0);
    pDraw->setDrawPass(nDraw::PASS_SCREEN, false);
    pDraw->mContext.priority = 1;
    pDraw->mContext.drawmask_and = pDraw->mContext.drawmask_and;
    sRender::getInstance()->makeMipMapSubLevel(pDraw, mpRTTexture->mpTexture, mpTempTexture, 0xe8a14415, false, MtColor::White);
    pDraw->endBranch();
}

void uProjectionEffect::createProperty(MtPropertyList& s) {
    this->uEffect::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDrawEffect", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::isDrawEffect), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setDrawEffect), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mDrawProjection", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::isDrawProjection), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setDrawProjection), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mViewWidth", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewWidth), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewWidth), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mViewHeight", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewHeight), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewHeight), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mViewNear", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewNear), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewNear), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mViewFar", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewFar), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewFar), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mCalcViewPos", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::isCalcViewPos), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setCalcViewPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mViewDirDist", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewDirDist), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewDirDist), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mpRTTexture", "resource", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getRTTexture), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setRTTexture), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mViewPos", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewPos), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewPos), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mViewDir", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewDir), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewDir), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mViewUpVec", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewUpVec), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewUpVec), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR3, "mViewOfs", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getViewOfs), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setViewOfs), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "mProjectionTexture", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getProjectionTexture), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setProjectionTexture), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mDrawPass", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getDrawPass), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setDrawPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBlendMode", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getBlendMode), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setBlendMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mProjectionMode", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getProjectionMode), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setProjectionMode), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "mColor", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getColor), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFov", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getFov), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setFov), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mAspectRatio", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getAspectRatio), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setAspectRatio), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mUVWrap", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getUVWrap), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setUVWrap), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeInEnd", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getFadeInEnd), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setFadeInEnd), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "mFadeOutStart", reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::getFadeOutStart), reinterpret_cast<MT_MFUNC>(&::uProjectionEffect::setFadeOutStart), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b66740 __attribute__((used)) = &uProjectionEffect::isDrawEffect;

static auto ddon_emit_0x01b66750 __attribute__((used)) = &uProjectionEffect::setDrawEffect;

static auto ddon_emit_0x01b66770 __attribute__((used)) = &uProjectionEffect::isDrawProjection;

static auto ddon_emit_0x01b66780 __attribute__((used)) = &uProjectionEffect::setDrawProjection;

static auto ddon_emit_0x01b667a0 __attribute__((used)) = &uProjectionEffect::getViewWidth;

void uProjectionEffect::setViewWidth(f32 ViewWidth) {
    mViewWidth = ViewWidth;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setWidth(ViewWidth);
}

static auto ddon_emit_0x01b667b0 __attribute__((used)) = &uProjectionEffect::getViewHeight;

void uProjectionEffect::setViewHeight(f32 ViewHeight) {
    mViewHeight = ViewHeight;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setHeight(ViewHeight);
}

static auto ddon_emit_0x01b667c0 __attribute__((used)) = &uProjectionEffect::getViewNear;

void uProjectionEffect::setViewNear(f32 ViewNear) {
    mViewNear = ViewNear;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setNear(ViewNear);
}

static auto ddon_emit_0x01b667d0 __attribute__((used)) = &uProjectionEffect::getViewFar;

void uProjectionEffect::setViewFar(f32 ViewFar) {
    mViewFar = ViewFar;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setFar(ViewFar);
}

static auto ddon_emit_0x01b667e0 __attribute__((used)) = &uProjectionEffect::isCalcViewPos;

static auto ddon_emit_0x01b667f0 __attribute__((used)) = &uProjectionEffect::setCalcViewPos;

static auto ddon_emit_0x01b66810 __attribute__((used)) = &uProjectionEffect::getViewDirDist;

static auto ddon_emit_0x01b66820 __attribute__((used)) = &uProjectionEffect::setViewDirDist;

static auto ddon_emit_0x01b66830 __attribute__((used)) = &uProjectionEffect::getRTTexture;

void uProjectionEffect::setRTTexture(rRenderTargetTexture* pRTTexture) {
    if (mpRTTexture != nullptr) {
        mpRTTexture->release();
        mpRTTexture = nullptr;
    }
    if (mpTempTexture != nullptr) {
        mpTempTexture->release();
        mpTempTexture = nullptr;
    }
    mpRTTexture = pRTTexture;
    if (pRTTexture != nullptr) {
        pRTTexture->addRef();
        if (mpProjectionTexture != nullptr) {
            mpProjectionTexture->setTexture(static_cast<rTexture*>(mpRTTexture));
        }
    } else {
        if (mpProjectionTexture != nullptr) {
            mpProjectionTexture->setTexture(static_cast<rTexture*>(pRTTexture));
        }
    }
}

static auto ddon_emit_0x01b66840 __attribute__((used)) = &uProjectionEffect::getViewPos;

void uProjectionEffect::setViewPos(const MtVector3& ViewPos) {
    mViewPos.x = ViewPos.x;
    mViewPos.y = ViewPos.y;
    mViewPos.z = ViewPos.z;
    mViewPos.pad_ = 0.0f;
    if ((mCalcViewPos & 1u) != 0) {
        return;
    }
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setCameraPos(mViewPos);
}

static auto ddon_emit_0x01b66880 __attribute__((used)) = &uProjectionEffect::getViewDir;

void uProjectionEffect::setViewDir(const MtVector3& ViewDir) {
    const f32 t0 = ViewDir.x;
    const f32 t1 = ViewDir.y;
    const f32 t2 = ViewDir.z;
    if (1.1920929e-7f > __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (t2 * t2))) {
        mViewDir.x = t0;
        mViewDir.y = t1;
        mViewDir.z = t2;
    } else {
        mViewDir.x = t0 * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (t2 * t2)));
        mViewDir.y = t1 * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (t2 * t2)));
        mViewDir.z = t2 * (1.0f / __builtin_sqrtf(((t0 * t0) + (t1 * t1)) + (t2 * t2)));
    }
    mViewDir.pad_ = 0.0f;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setCameraDir(mViewDir);
}

static auto ddon_emit_0x01b668c0 __attribute__((used)) = &uProjectionEffect::getViewUpVec;

void uProjectionEffect::setViewUpVec(const MtVector3& ViewUpVec) {
    mViewUpVec.x = ViewUpVec.x;
    mViewUpVec.y = ViewUpVec.y;
    mViewUpVec.z = ViewUpVec.z;
    mViewUpVec.pad_ = 0.0f;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setUpVector(mViewUpVec);
}

static auto ddon_emit_0x01b66900 __attribute__((used)) = &uProjectionEffect::getViewOfs;

void uProjectionEffect::setViewOfs(const MtVector3& ViewOfs) {
    mViewOfs.x = ViewOfs.x;
    mViewOfs.y = ViewOfs.y;
    mViewOfs.z = ViewOfs.z;
    mViewOfs.pad_ = 0.0f;
}

bool uProjectionEffect::getProjectionTexture() const {
    return mpProjectionTexture != nullptr;
}

static auto ddon_emit_0x01b66980 __attribute__((used)) = &uProjectionEffect::getDrawPass;

void uProjectionEffect::setDrawPass(u32 DrawPass) {
    mDrawPass = DrawPass;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->uProjectionTexture::setDrawPass(static_cast<unsigned char>(DrawPass));
}

static auto ddon_emit_0x01b66990 __attribute__((used)) = &uProjectionEffect::getBlendMode;

void uProjectionEffect::setBlendMode(u32 BlendMode) {
    mBlendMode = BlendMode;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setBlendMode(static_cast<unsigned char>(BlendMode));
}

static auto ddon_emit_0x01b669a0 __attribute__((used)) = &uProjectionEffect::getProjectionMode;

void uProjectionEffect::setProjectionMode(u32 ProjectionMode) {
    mProjectionMode = ProjectionMode;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setProjectionMode(static_cast<unsigned char>(ProjectionMode));
}

static auto ddon_emit_0x01b669b0 __attribute__((used)) = &uProjectionEffect::getColor;

void uProjectionEffect::setColor(const MtVector4& Color) {
    mColor = Color;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setColor(mColor);
}

static auto ddon_emit_0x01b669c0 __attribute__((used)) = &uProjectionEffect::getFov;

void uProjectionEffect::setFov(f32 Fov) {
    mFov = Fov;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setFov(Fov);
}

static auto ddon_emit_0x01b669d0 __attribute__((used)) = &uProjectionEffect::getAspectRatio;

void uProjectionEffect::setAspectRatio(f32 AspectRatio) {
    mAspectRatio = AspectRatio;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setAspectRatio(AspectRatio);
}

static auto ddon_emit_0x01b669e0 __attribute__((used)) = &uProjectionEffect::getUVWrap;

void uProjectionEffect::setUVWrap(f32 UVWrap) {
    mUVWrap = UVWrap;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setUVWrap(UVWrap);
}

static auto ddon_emit_0x01b669f0 __attribute__((used)) = &uProjectionEffect::getFadeInEnd;

void uProjectionEffect::setFadeInEnd(f32 FadeInEnd) {
    mFadeInEnd = FadeInEnd;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setFadeInEnd(FadeInEnd);
}

static auto ddon_emit_0x01b66a00 __attribute__((used)) = &uProjectionEffect::getFadeOutStart;

void uProjectionEffect::setFadeOutStart(f32 FadeOutStart) {
    mFadeOutStart = FadeOutStart;
    if (mpProjectionTexture == nullptr) {
        return;
    }
    mpProjectionTexture->setFadeOutStart(FadeOutStart);
}

MtUI* uProjectionEffect::createUI(MtProperty& prop) {
    return this->uEffect::createUI(prop);
}

const MtDTI& uProjectionEffect::getDTI() const {
    return uProjectionEffect::DTI;
}

inline void* uProjectionEffect::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uProjectionEffect::DTI.::MtDTI::getID());
}

inline uProjectionEffect::uProjectionEffect() {
    mViewPos = MtVector3(0.0f, 1000.0f, 0.0f);
    mViewOfs = MtVector3(0.0f, 0.0f, 0.0f);
    mViewDir = MtVector3(0.0f, -0.5f, 0.5f);
    mViewUpVec = MtVector3::AxisY;
    mViewWidth = 1000.0f;
    mViewHeight = 1000.0f;
    mViewNear = 10.0f;
    mViewFar = 10000.0f;
    mpRTTexture = nullptr;
    mpTempTexture = nullptr;
    mViewDirDist = 0.0f;
    mDrawEffect = true;
    mDrawProjection = true;
    mCalcViewPos = false;
    mpProjectionTexture = nullptr;
    mColor = MtVector4::One;
    mDrawPass = nDraw::PASS_FILTER;
    mBlendMode = uProjectionTexture::BM_MODULATE;
    mProjectionMode = uProjectionTexture::PM_ORTHO;
    mFov = 45.0f;
    mAspectRatio = 1.0f;
    mUVWrap = 1.0f;
    mFadeInEnd = 100.0f;
    mFadeOutStart = 9900.0f;
}

