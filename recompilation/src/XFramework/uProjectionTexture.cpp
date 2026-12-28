// Reconstructed from the game's DWARF debug information.
#include <new>
#include "uProjectionTexture.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDraw.h"
#include "nDrawConstantTable.h"
#include "nDrawResource.h"
#include "nDrawScene.h"
#include "nGUI.h"
#include "rTexture.h"
#include "uCamera.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uProjectionTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uProjectionTexture::MyDTI uProjectionTexture::DTI("uProjectionTexture", &::cUnit::DTI, 224ul, 0u, 0u);

MtObject* uProjectionTexture::MyDTI::newInstance() const {
    return new (16u) uProjectionTexture;
}

void* uProjectionTexture::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uProjectionTexture::DTI)->memAlloc(sz, align, uProjectionTexture::DTI.mID);
}

void uProjectionTexture::usage() {
}

uProjectionTexture::uProjectionTexture() {
    mDrawPass = 22;
    mBlendMode = BM_MODULATE;
    mProjectionMode = PM_ORTHO;
    mColor = MtVector4::One;
    mUpVector = MtVector3::AxisY;
    mNear = 10.0f;
    mFar = 10000.0f;
    mWidth = 1000.0f;
    mHeight = 1000.0f;
    mFov = 45.0f;
    mAspectRatio = 1.0f;
    mCameraPos = MtVector3(0.0f, 1000.0f, 0.0f);
    mCameraDir = MtVector3(0.0f, -0.5f, 0.5f);
    mFadeInEnd = 100.0f;
    mFadeOutStart = 9900.0f;
    mUVWrap = 1.0f;
    mUVOffset = MtFloat2(0.0f, 0.0f);
    mpCamera = nullptr;
    mpTexture = nullptr;
    setDrawMode(1);
}

uProjectionTexture::~uProjectionTexture() {
    if (mpTexture == nullptr) {
        return;
    }
    mpTexture->release();
    mpTexture = nullptr;
}

void uProjectionTexture::move() {
    if (mpCamera) {
        if (!mpCamera->isEnable()) {
            mpCamera = nullptr;
        } else {
            mCameraPos = mpCamera->getViewMat().inverseFast().pos();
            mCameraDir = -mpCamera->getViewMat().inverseFast().m[2];
            mUpVector = MtVector3(mpCamera->getViewMat().inverseFast().m[1]);
            mNear = mpCamera->getNearPlane();
            mFar = mpCamera->getFarPlane();
            if (mpCamera->getProjMat().m[3].w == 0.0f) {
                mProjectionMode = 1;
                mFov = mpCamera->getFov();
                mAspectRatio = mpCamera->getAspect();
            } else {
                mProjectionMode = 0;
                mWidth = 2.0f / mpCamera->getProjMat().m[0].x;
                mHeight = 2.0f / mpCamera->getProjMat().m[1].y;
            }
        }
    }
}

MtUI* uProjectionTexture::createUI(MtProperty& prop) {
    return this->cUnit::createUI(prop);
}

void uProjectionTexture::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawPass", &mDrawPass, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBlendMode", &mBlendMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpTexture", "resource", static_cast<void*>(&mpTexture), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpCamera", reinterpret_cast<MtObject* *>(&mpCamera), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mProjectionMode", &mProjectionMode, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraPos", &mCameraPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCameraDir", &mCameraDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUpVector", &mUpVector, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mNear", &mNear, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFar", &mFar, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mWidth", &mWidth, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mHeight", &mHeight, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFov", &mFov, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mAspectRatio", &mAspectRatio, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVWrap", &mUVWrap, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mUVOffset", &mUVOffset, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeInEnd", &mFadeInEnd, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFadeOutStart", &mFadeOutStart, 0u, 0u);
}

__attribute__((weak)) void uProjectionTexture::draw(cDraw* pdraw) {
    DDON_STUB("uProjectionTexture::draw")
    /* stub */
}

bool uProjectionTexture::setupProjection(cDraw* pdraw) {
    if (!pdraw->getScene()->mpDepth) {
        return false;
    }
    if (!mpTexture) {
        return false;
    }
    MtMatrix shift_mat = MtMatrix::Identity;
    shift_mat.m[0].x = 0.5f;
    shift_mat.m[1].y = -0.5f;
    shift_mat.m[3].x = 0.5f;
    shift_mat.m[3].y = 0.5f;
    MtMatrix vp = getProjectionTextureMat() * shift_mat;
    nDraw::ConstantTable* pct = pdraw->beginConstantBuffer(749, false);
    if (pct) {
        f32 t = 1.0f / (mFar - mNear);
        f32 np = (mFadeInEnd - mNear) * t;
        np = 0.0f < np ? np : 0.0f;
        np = np < 1.0f ? np : 1.0f;
        f32 fp = (mFadeOutStart - mNear) * t;
        fp = np < fp ? fp : np;
        fp = fp < 1.0f ? fp : 1.0f;
        pct->setMatrixF(0x4f00, vp);
        pct->setVectorF(0x18c00, MtVector4(0.0f, 1.0f, np, fp));
        pct->setVectorF(0xc00, mColor);
        pct->setScalarF(0x17000, 0.9f);
        pct->setVectorF(0x14800, MtVector4(mUVOffset.x, mUVOffset.y, mUVWrap, 0.0f));
        pdraw->endConstantBuffer(749);
    }
    setDrawPass(pdraw);
    setBlendState(pdraw);
    setProjectionColorSelector(pdraw);
    return true;
}

MtMatrix uProjectionTexture::getProjectionTextureMat() const {
    MtMatrix view_mat;
    MtMatrix proj_mat;
    view_mat.setLookAtRH(mCameraPos, mCameraPos + mCameraDir, mUpVector);
    if (mProjectionMode == 0) {
        proj_mat.setOrthoRH(mWidth, mHeight, mNear, mFar);
    } else {
        proj_mat.setPerspectiveFovRH(mNear, mFar, mFov * 3.14159274f / 180.0f, mAspectRatio);
    }
    return view_mat * proj_mat;
}

void uProjectionTexture::setDrawPass(cDraw* pdraw) {
    pdraw->setDrawPass(static_cast<nDraw::PASS_TYPE>(mDrawPass), false);
    pdraw->setDrawPriority(1);
}

void uProjectionTexture::setBlendState(cDraw* pdraw) {
    if (mBlendMode == BM_ADD) {
        pdraw->setBlendState(0x18eu, MtColor::White);
    } else {
        pdraw->setBlendState(0x188u, MtColor::White);
    }
}

void uProjectionTexture::setProjectionColorSelector(cDraw* pdraw) {
    if ((*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38032)) == (*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840))) {
        return;
    }
    if ((pdraw->mES & 128u) != 0) {
        u32 t0 = pdraw->mStateCuePt;
        pdraw->mStateCue[t0].index = 2377;
        pdraw->mStateCue[t0].layout = 0;
        unsigned long t1 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840);
        pdraw->mStateCue[t0].state = pdraw->mContext.states[2377];
        pdraw->mStateCuePt = pdraw->mStateCuePt + 1u;
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38032);
        pdraw->mContext.states[2377].crc = 2377;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    } else {
        *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pdraw) + 38840) = *reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pdraw->mDefaultStates) + 38032);
        pdraw->mContext.states[2377].crc = 2377;
        pdraw->mContext.sstate.modified = 1;
        pdraw->mContext.sstate.modifiedcrc = 1;
    }
}

void uProjectionTexture::setTexture(rTexture* ptex) {
    if (mpTexture != nullptr) {
        mpTexture->release();
        mpTexture = nullptr;
    }
    mpTexture = ptex;
    if (ptex == nullptr) {
        return;
    }
    ptex->addRef();
}

void uProjectionTexture::setColor(const MtVector4& col) {
    mColor = col;
}

void uProjectionTexture::setDrawPass(u32 pass) {
    mDrawPass = pass;
}

void uProjectionTexture::setBlendMode(u32 mode) {
    mBlendMode = mode;
}

void uProjectionTexture::setProjectionMode(u32 mode) {
    mProjectionMode = mode;
}

void uProjectionTexture::setNear(f32 n) {
    mNear = n;
}

void uProjectionTexture::setFar(f32 f) {
    mFar = f;
}

void uProjectionTexture::setWidth(f32 w) {
    mWidth = w;
}

void uProjectionTexture::setHeight(f32 h) {
    mHeight = h;
}

void uProjectionTexture::setFov(f32 f) {
    mFov = f;
}

void uProjectionTexture::setAspectRatio(f32 r) {
    mAspectRatio = r;
}

void uProjectionTexture::setFadeInEnd(f32 i) {
    mFadeInEnd = i;
}

void uProjectionTexture::setFadeOutStart(f32 o) {
    mFadeOutStart = o;
}

void uProjectionTexture::setCameraPos(const MtVector3& pos) {
    mCameraPos.x = pos.x;
    mCameraPos.y = pos.y;
    mCameraPos.z = pos.z;
    mCameraPos.pad_ = 0.0f;
}

void uProjectionTexture::setCameraDir(const MtVector3& dir) {
    mCameraDir.x = dir.x;
    mCameraDir.y = dir.y;
    mCameraDir.z = dir.z;
    mCameraDir.pad_ = 0.0f;
}

void uProjectionTexture::setUpVector(const MtVector3& up) {
    mUpVector.x = up.x;
    mUpVector.y = up.y;
    mUpVector.z = up.z;
    mUpVector.pad_ = 0.0f;
}

void uProjectionTexture::setUVWrap(f32 w) {
    mUVWrap = w;
}

const MtDTI& uProjectionTexture::getDTI() const {
    return uProjectionTexture::DTI;
}

