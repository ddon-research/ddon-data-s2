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
#include "nGUI.h"
#include "rTexture.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void uProjectionTexture::usage() {
}

const MtDTI& uProjectionTexture::getDTI() const {
    return uProjectionTexture::DTI;
}

void* uProjectionTexture::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uProjectionTexture::DTI)->memAlloc(sz, align, uProjectionTexture::DTI.mID);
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

__attribute__((weak)) void uProjectionTexture::move() {
    DDON_STUB("uProjectionTexture::move")
    /* stub */
}

__attribute__((weak)) void uProjectionTexture::draw(cDraw* pdraw) {
    DDON_STUB("uProjectionTexture::draw")
    /* stub */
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

void uProjectionTexture::setDrawPass(u32 pass) {
    mDrawPass = pass;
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

void uProjectionTexture::setProjectionMode(u32 mode) {
    mProjectionMode = mode;
}

void uProjectionTexture::setBlendMode(u32 mode) {
    mBlendMode = mode;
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

void uProjectionTexture::setUVWrap(f32 w) {
    mUVWrap = w;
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

__attribute__((weak)) MtMatrix uProjectionTexture::getProjectionTextureMat() const {
    DDON_STUB("uProjectionTexture::getProjectionTextureMat")
    __builtin_unreachable();
}

__attribute__((weak)) bool uProjectionTexture::setupProjection(cDraw* pdraw) {
    DDON_STUB("uProjectionTexture::setupProjection")
    return {};
}

__attribute__((weak)) void uProjectionTexture::setDrawPass(cDraw* pdraw) {
    DDON_STUB("uProjectionTexture::setDrawPass")
    /* stub */
}

__attribute__((weak)) void uProjectionTexture::setBlendState(cDraw* pdraw) {
    DDON_STUB("uProjectionTexture::setBlendState")
    /* stub */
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

inline uProjectionTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uProjectionTexture::MyDTI uProjectionTexture::DTI("uProjectionTexture", &::cUnit::DTI, 224ul, 0u, 0u);

MtObject* uProjectionTexture::MyDTI::newInstance() const {
    return new (16u) uProjectionTexture;
}

