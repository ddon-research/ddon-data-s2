// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uEffectFilter.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "cDraw.h"
#include "cEffect.h"
#include "cResource.h"
#include "rTexture.h"
#include "uFilter.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEffect { MtVector3 getCameraPos(cDraw* pDraw); }
namespace nEffect { MtMatrix getViewInverseMat(cDraw* pDraw); }

MtObject* uMultiFilter::MyDTI::newInstance() const {
    return nullptr;
}

void uMultiFilter::move() {
    if (mClearFlag) {
        if (mEntry != 0) {
            mEntry = 0;
        } else {
            kill();
        }
    } else {
        mClearFlag = true;
    }
}

void uMultiFilter::draw(cDraw* pDraw) {
    if (mpFilterParam == nullptr || mEntry == 0) {
        return;
    }
    const MtMatrix viewMat = pDraw->getViewMat();
    MtVector4 viewVec;
    viewVec.x = viewMat.m[0].z;
    viewVec.y = viewMat.m[1].z;
    viewVec.z = viewMat.m[2].z;
    viewVec.w = viewMat.m[3].z;
    viewVec *= -1.0f;
    nEffect::FilterParam* pParam;
    nEffect::FilterOrder filterOrder;
    u32 ctr;
    for (ctr = 0; ctr < mEntry; ctr++) {
        pParam = getFilterParam(ctr);
        if (pParam != nullptr) {
            f32 transparency = calcTransparency(pDraw, pParam);
            if (transparency > 0.0f) {
                filterOrder.sort(ctr, pParam, transparency, getFilterOrder(viewVec, ctr));
            }
        }
    }
    if (filterOrder.getEntryNo(0) == -1) {
        return;
    }
    ctr = mDrawMax;
    do {
        ctr--;
        if (filterOrder.getEntryNo(ctr) != -1) {
            drawFilter(pDraw, filterOrder.getEntryNo(ctr), pParam->mTransparencyParam.getViewTransparency(pDraw->getDrawView()));
        }
    } while (ctr > 0);
}

void nEffect::FilterOrder::sort(u32 EntryNo, nEffect::FilterParam* pParam, f32 Transparency, s32 Order) {
    for (u32 ictr = 0; ictr < 4; ictr++) {
        if (mElement[ictr].compare(pParam, Transparency, Order)) {
            for (u32 sctr = 3; sctr > ictr; sctr--) {
                mElement[sctr] = mElement[sctr - 1];
            }
            mElement[ictr].update(EntryNo, pParam, Transparency, Order);
            break;
        }
    }
}

void uMultiFilter::createProperty(MtPropertyList& s) {
    this->uFilter::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawNum", &mDrawNum, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDrawMax", &mDrawMax, 3u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEntry", &mEntry, 3u, 0u);
}

void uMultiFilter::setDrawNum(u32 DrawNum) {
    if (mDrawNum == DrawNum) {
        return;
    }
    freeFilterParam();
    mDrawNum = allocFilterParam(DrawNum);
    mEntry = 0;
}

void uMultiFilter::setDrawMax(u32 DrawMax) {
    if (DrawMax != 0) {
        if (mDrawMax > 4u) {
            mDrawMax = 4;
        } else {
            mDrawMax = DrawMax;
        }
    } else {
        mDrawMax = 1;
    }
}

MtObject* uMultiBlurFilter::MyDTI::newInstance() const {
    return new (16u) uMultiBlurFilter;
}

void* uMultiBlurFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiBlurFilter::DTI)->memAlloc(sz, align, uMultiBlurFilter::DTI.mID);
}

uMultiBlurFilter::uMultiBlurFilter() {
    mDrawNum = 0;
    mDrawMax = 1;
    mEntry = 0;
    mpFilterParam = nullptr;
    mClearFlag = false;
}

uMultiBlurFilter::~uMultiBlurFilter() {
    freeFilterParam();
}

bool uMultiBlurFilter::setFilterParam(nEffect::FilterParam* pSrcParam, rTexture* pAlphaMap) {
    if (mEntry == mDrawNum) {
        return false;
    }
    nEffect::MultiBlurFilterParam* pFilterParam = static_cast<nEffect::MultiBlurFilterParam*>(getFilterParam(mEntry));
    if (pFilterParam == nullptr) {
        return false;
    }
    if (pFilterParam->isUpdate(pSrcParam) && !pFilterParam->mParam.isTexturesCreated()) {
        pFilterParam->mParam.releaseTextures();
        pFilterParam->update(static_cast<nEffect::MultiBlurFilterParam*>(pSrcParam));
        pFilterParam->mParam.createTextures(this);
    } else {
        pFilterParam->update(static_cast<nEffect::MultiBlurFilterParam*>(pSrcParam));
    }
    if (pFilterParam->mParam.mpMaskTexture != pAlphaMap) {
        if (pFilterParam->mParam.mpMaskTexture != nullptr) {
            pFilterParam->mParam.mpMaskTexture->release();
            pFilterParam->mParam.mpMaskTexture = nullptr;
        }
        pFilterParam->mParam.mpMaskTexture = pAlphaMap;
        if (pAlphaMap != nullptr) {
            pAlphaMap->addRef();
        }
    }
    mEntry++;
    return true;
}

u32 uMultiBlurFilter::allocFilterParam(u32 DrawNum) {
    const u32 size = DrawNum * 0x110;
    nEffect::FilterParam* pFilterParam = static_cast<nEffect::FilterParam*>(MtMemoryAllocator::getAllocator(uMultiBlurFilter::DTI)->memAlloc(size, 16));
    if (pFilterParam != nullptr) {
        memset(pFilterParam, 0, size);
        pFilterParam->mSubPriority[2] = 0xffffffff;
        pFilterParam->mSubPriority[0] = 0xffffffff;
        pFilterParam->mSubPriority[1] = 0xffffffff;
        for (u32 ctr = 0; ctr < DrawNum; ctr++) {
            // workaround
            reinterpret_cast<uRadialBlurFilter::RadialBlurParam*>(reinterpret_cast<u8*>(pFilterParam) + 0x40 + static_cast<u64>(ctr) * 0x110)->init();
        }
        mpFilterParam = pFilterParam;
    }
    return DrawNum;
}

void uMultiBlurFilter::freeFilterParam() {
    if (mpFilterParam != nullptr) {
        nEffect::MultiBlurFilterParam* pFilterParam = static_cast<nEffect::MultiBlurFilterParam*>(mpFilterParam);
        for (u32 ctr = 0; ctr < mDrawNum; ctr++) {
            if (pFilterParam[ctr].mParam.mpMaskTexture != nullptr) {
                pFilterParam[ctr].mParam.mpMaskTexture->release();
                pFilterParam[ctr].mParam.mpMaskTexture = nullptr;
            }
            pFilterParam[ctr].mParam.releaseTextures();
        }
        MtMemoryAllocator::getAllocator(uMultiBlurFilter::DTI)->memFree(mpFilterParam);
        mpFilterParam = nullptr;
    }
}

nEffect::FilterParam* uMultiBlurFilter::getFilterParam(u32 No) {
    nEffect::MultiBlurFilterParam* pParam = static_cast<nEffect::MultiBlurFilterParam*>(mpFilterParam);
    if (pParam != nullptr) {
        return pParam + No;
    }
    return nullptr;
}

f32 uMultiBlurFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    if (!(getDrawView() & pFilterParam->mDrawView)) {
        return 0.0f;
    }
    f32 transparency = pFilterParam->mTransparencyParam.getViewTransparency(pdraw->mContext.view);
    uRadialBlurFilter::RadialBlurParam* pParam = &static_cast<nEffect::MultiBlurFilterParam*>(pFilterParam)->mParam;
    switch (pParam->mMode) {
    case uRadialBlurFilter::MODE_3D:
    case uRadialBlurFilter::MODE_3DZ:
    case uRadialBlurFilter::MODE_3D_NORMAL:
    case uRadialBlurFilter::MODE_3DZ_NORMAL: {
        MtVector3 vCameraPos = ::nEffect::getCameraPos(pdraw);
        MtVector3 v = pParam->mPos - vCameraPos;
        f32 dist = v.length();
        if (dist > pParam->mEndZ) {
            transparency = 0.0f;
        } else if (dist > pParam->mStartZ) {
            if (pParam->mStartZ >= pParam->mEndZ) {
                transparency = 0.0f;
            } else {
                transparency *= (pParam->mEndZ - dist) / (pParam->mEndZ - pParam->mStartZ);
            }
        }
        if (pParam->mCullingEnable) {
            transparency *= calcCullingAngleRate(pParam->mCullingRate, pParam->mCullingAngleStart, pParam->mCullingAngleEnd, pParam->mCullingBothDir, pParam->mCullingOverlap, (::nEffect::getViewInverseMat(pdraw).pos() - pParam->mPos).normalize(), pParam->mCullingDir);
        }
        if (pParam->mScreenAttenuateFlag) {
            transparency *= calcScreenAttenuate(pdraw, pParam->mScreenAttenuateRate, pParam->mScreenAttenuateDist, pParam->mPos);
        }
        break;
    }
    case uRadialBlurFilter::MODE_2D:
    case uRadialBlurFilter::MODE_2D_NORMAL: {
        MtVector3 center = pParam->mCenter;
        f32 fCenterDistX = fabsf(0.5f - center.x);
        f32 fCenterDistY = fabsf(0.5f - center.y);
        if (fCenterDistX > pParam->mEndW || fCenterDistY > pParam->mEndH) {
            transparency = 0.0f;
        }
        if (fCenterDistY > pParam->mStartH) {
            if (pParam->mStartH >= pParam->mEndH) {
                transparency = 0.0f;
            } else {
                transparency *= (pParam->mEndH - fCenterDistY) / (pParam->mEndH - pParam->mStartH);
            }
        }
        if (fCenterDistX > pParam->mStartW) {
            if (pParam->mStartW >= pParam->mEndW) {
                transparency = 0.0f;
            } else {
                transparency *= (pParam->mEndW - fCenterDistX) / (pParam->mEndW - pParam->mStartW);
            }
        }
        break;
    }
    default:
        transparency = 0.0f;
        break;
    }
    return transparency;
}

s32 uMultiBlurFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    // workaround
    const uRadialBlurFilter::RadialBlurParam* pParam =
        reinterpret_cast<const uRadialBlurFilter::RadialBlurParam*>(getFilterParam(No) + 1);
    if (pParam->mMode == 0 || pParam->mMode == 3) {
        return 0;
    }
    const MtVector4 t1 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t1.x * pParam->mPos.x +
                                           t1.y * pParam->mPos.y +
                                           t1.z * pParam->mPos.z + ViewVec.w));
}

void uMultiBlurFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    if (pDraw->getScene()) {
        // workaround
        uRadialBlurFilter::drawRadialBlur(
            pDraw,
            this,
            *reinterpret_cast<const uRadialBlurFilter::RadialBlurParam*>(getFilterParam(EntryNo) + 1),
            Transparency);
    }
}

MtObject* uMultiGodRaysFilter::MyDTI::newInstance() const {
    return new (16u) uMultiGodRaysFilter;
}

void* uMultiGodRaysFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiGodRaysFilter::DTI)->memAlloc(sz, align, uMultiGodRaysFilter::DTI.mID);
}

uMultiGodRaysFilter::uMultiGodRaysFilter() {
    mDrawNum = 0;
    mDrawMax = 1;
    mEntry = 0;
    mpFilterParam = nullptr;
    mClearFlag = false;
}

uMultiGodRaysFilter::~uMultiGodRaysFilter() {
    freeFilterParam();
}

bool uMultiGodRaysFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    if (mEntry == mDrawNum) {
        return false;
    }
    nEffect::MultiGodRaysFilterParam* pFilterParam = static_cast<nEffect::MultiGodRaysFilterParam*>(getFilterParam(mEntry));
    if (pFilterParam == nullptr) {
        return false;
    }
    if (pFilterParam->isUpdate(pSrcParam) && !pFilterParam->mParam.isTexturesCreated()) {
        pFilterParam->mParam.releaseTextures();
        pFilterParam->update(static_cast<nEffect::MultiGodRaysFilterParam*>(pSrcParam));
        pFilterParam->mParam.createTextures(this);
    } else {
        pFilterParam->update(static_cast<nEffect::MultiGodRaysFilterParam*>(pSrcParam));
    }
    mEntry++;
    return true;
}

u32 uMultiGodRaysFilter::allocFilterParam(u32 DrawNum) {
    const u32 size = DrawNum * 0x120;
    nEffect::FilterParam* pFilterParam = static_cast<nEffect::FilterParam*>(MtMemoryAllocator::getAllocator(uMultiGodRaysFilter::DTI)->memAlloc(size, 16));
    if (pFilterParam != nullptr) {
        memset(pFilterParam, 0, size);
        pFilterParam->mSubPriority[2] = 0xffffffff;
        pFilterParam->mSubPriority[0] = 0xffffffff;
        pFilterParam->mSubPriority[1] = 0xffffffff;
        for (u32 ctr = 0; ctr < DrawNum; ctr++) {
            // workaround
            reinterpret_cast<uGodRaysFilter::GodRaysParam*>(reinterpret_cast<u8*>(pFilterParam) + 0x40 + static_cast<u64>(ctr) * 0x120)->init();
        }
        mpFilterParam = pFilterParam;
    }
    return DrawNum;
}

void uMultiGodRaysFilter::freeFilterParam() {
    if (mpFilterParam != nullptr) {
        nEffect::MultiGodRaysFilterParam* pFilterParam = static_cast<nEffect::MultiGodRaysFilterParam*>(mpFilterParam);
        for (u32 ctr = 0; ctr < mDrawNum; ctr++) {
            pFilterParam[ctr].mParam.releaseTextures();
        }
        MtMemoryAllocator::getAllocator(uMultiGodRaysFilter::DTI)->memFree(mpFilterParam);
        mpFilterParam = nullptr;
    }
}

nEffect::FilterParam* uMultiGodRaysFilter::getFilterParam(u32 No) {
    nEffect::MultiGodRaysFilterParam* pParam = static_cast<nEffect::MultiGodRaysFilterParam*>(mpFilterParam);
    if (pParam != nullptr) {
        return pParam + No;
    }
    return nullptr;
}

f32 uMultiGodRaysFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    if (!(getDrawView() & pFilterParam->mDrawView)) {
        return 0.0f;
    }
    f32 transparency = pFilterParam->mTransparencyParam.getViewTransparency(pdraw->getDrawView());
    uGodRaysFilter::GodRaysParam* pParam = &static_cast<nEffect::MultiGodRaysFilterParam*>(pFilterParam)->mParam;
    MtVector3 light_pos;
    if (pParam->mUsePoint) {
        light_pos = pParam->mPoint;
        f32 dist = (light_pos - ::nEffect::getCameraPos(pdraw)).length();
        if (dist > pParam->mEndZ) {
            transparency = 0.0f;
        } else if (dist > pParam->mStartZ) {
            if (pParam->mStartZ >= pParam->mEndZ) {
                transparency = 0.0f;
            } else {
                transparency *= (pParam->mEndZ - dist) / (pParam->mEndZ - pParam->mStartZ);
            }
        }
        if (pParam->mCullingEnable) {
            transparency *= calcCullingAngleRate(pParam->mCullingRate, pParam->mCullingAngleStart, pParam->mCullingAngleEnd, pParam->mCullingBothDir, pParam->mCullingOverlap, (::nEffect::getViewInverseMat(pdraw).pos() - light_pos).normalize(), pParam->mCullingDir);
        }
        if (pParam->mScreenAttenuateFlag) {
            transparency *= calcScreenAttenuate(pdraw, pParam->mScreenAttenuateRate, pParam->mScreenAttenuateDist, light_pos);
        }
    } else {
        light_pos = ::nEffect::getCameraPos(pdraw) - pParam->mDirection * pParam->mDirectionLength;
    }
    MtVector3 dir = light_pos - ::nEffect::getCameraPos(pdraw);
    if (pParam->mMode == uGodRaysFilter::MODE_ORTHONORMAL || pParam->mMode == uGodRaysFilter::MODE_ORTHONORMAL_FAST) {
        if (dir.length() < 1.1920929e-07f) {
            return 0.0f;
        }
    }
    return transparency;
}

s32 uMultiGodRaysFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    nEffect::MultiGodRaysFilterParam* pParam = static_cast<nEffect::MultiGodRaysFilterParam*>(getFilterParam(No));
    if (!pParam->mParam.mUsePoint) {
        return 0;
    }
    const MtVector4 t0 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t0.x * pParam->mParam.mPoint.x +
                                           t0.y * pParam->mParam.mPoint.y +
                                           t0.z * pParam->mParam.mPoint.z + ViewVec.w));
}

void uMultiGodRaysFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    // workaround
    uGodRaysFilter::drawGodRays(
        pDraw,
        this,
        *reinterpret_cast<const uGodRaysFilter::GodRaysParam*>(getFilterParam(EntryNo) + 1),
        Transparency);
}

MtObject* uMultiColorCorrectFilter::MyDTI::newInstance() const {
    return new (16u) uMultiColorCorrectFilter;
}

void* uMultiColorCorrectFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiColorCorrectFilter::DTI)->memAlloc(sz, align, uMultiColorCorrectFilter::DTI.mID);
}

uMultiColorCorrectFilter::uMultiColorCorrectFilter() {
    mDrawNum = 0;
    mDrawMax = 1;
    mEntry = 0;
    mpFilterParam = nullptr;
    mClearFlag = false;
}

uMultiColorCorrectFilter::~uMultiColorCorrectFilter() {
    freeFilterParam();
}

void uMultiColorCorrectFilter::move() {
    if (mClearFlag) {
        if (mEntry != 0) {
            mEntry = 0;
        } else {
            kill();
        }
    } else {
        mClearFlag = true;
    }
}

void uMultiColorCorrectFilter::moveAfter() {
    for (u32 ctr = 0; ctr < mEntry; ctr++) {
        nEffect::FilterParam* pFilterParam = getFilterParam(ctr);
        if (pFilterParam != nullptr) {
            // workaround
            reinterpret_cast<uColorCorrectFilter::ColorCorrectParam*>(reinterpret_cast<u8*>(pFilterParam) + 0x40)->updateMatrix();
        }
    }
}

bool uMultiColorCorrectFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    if (mEntry == mDrawNum) {
        return false;
    }
    nEffect::MultiColorCorrectFilterParam* pFilterParam = static_cast<nEffect::MultiColorCorrectFilterParam*>(getFilterParam(mEntry));
    if (pFilterParam == nullptr) {
        return false;
    }
    if (pFilterParam->isUpdate(pSrcParam) && !pFilterParam->mParam.isTexturesCreated()) {
        pFilterParam->mParam.releaseTextures();
        pFilterParam->update(static_cast<nEffect::MultiColorCorrectFilterParam*>(pSrcParam));
        pFilterParam->mParam.createTextures();
    } else {
        pFilterParam->update(static_cast<nEffect::MultiColorCorrectFilterParam*>(pSrcParam));
    }
    mEntry++;
    return true;
}

u32 uMultiColorCorrectFilter::allocFilterParam(u32 DrawNum) {
    const u32 size = DrawNum * 0x4c0;
    nEffect::FilterParam* pFilterParam = static_cast<nEffect::FilterParam*>(MtMemoryAllocator::getAllocator(uMultiColorCorrectFilter::DTI)->memAlloc(size, 16));
    if (pFilterParam != nullptr) {
        memset(pFilterParam, 0, size);
        pFilterParam->mSubPriority[2] = 0xffffffff;
        pFilterParam->mSubPriority[0] = 0xffffffff;
        pFilterParam->mSubPriority[1] = 0xffffffff;
        for (u32 ctr = 0; ctr < DrawNum; ctr++) {
            // workaround
            reinterpret_cast<uColorCorrectFilter::ColorCorrectParam*>(reinterpret_cast<u8*>(pFilterParam) + 0x40 + static_cast<u64>(ctr) * 0x4c0)->init();
        }
        mpFilterParam = pFilterParam;
    }
    return DrawNum;
}

void uMultiColorCorrectFilter::freeFilterParam() {
    if (mpFilterParam != nullptr) {
        nEffect::MultiColorCorrectFilterParam* pFilterParam = static_cast<nEffect::MultiColorCorrectFilterParam*>(mpFilterParam);
        for (u32 ctr = 0; ctr < mDrawNum; ctr++) {
            pFilterParam[ctr].mParam.releaseTextures();
        }
        MtMemoryAllocator::getAllocator(uMultiColorCorrectFilter::DTI)->memFree(mpFilterParam);
        mpFilterParam = nullptr;
    }
}

nEffect::FilterParam* uMultiColorCorrectFilter::getFilterParam(u32 No) {
    nEffect::MultiColorCorrectFilterParam* pParam = static_cast<nEffect::MultiColorCorrectFilterParam*>(mpFilterParam);
    if (pParam != nullptr) {
        return pParam + No;
    }
    return nullptr;
}

f32 uMultiColorCorrectFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    if (!(getDrawView() & pFilterParam->mDrawView & 0x3ff)) {
        return 0.0f;
    }
    f32 transparency = pFilterParam->mTransparencyParam.getViewTransparency(pdraw->mContext.view);
    uColorCorrectFilter::ColorCorrectParam* pParam = &static_cast<nEffect::MultiColorCorrectFilterParam*>(pFilterParam)->mParam;
    MtVector3 vCameraPos = ::nEffect::getCameraPos(pdraw);
    const f32 dist = (pParam->mPos - vCameraPos).length();
    if (dist > pParam->mEndZ) {
        transparency = 0.0f;
    } else if (dist > pParam->mStartZ) {
        if (pParam->mStartZ >= pParam->mEndZ) {
            transparency = 0.0f;
        } else {
            transparency *= (pParam->mEndZ - dist) / (pParam->mEndZ - pParam->mStartZ);
        }
    }
    if (pParam->mCullingEnable) {
        transparency *= calcCullingAngleRate(pParam->mCullingRate, pParam->mCullingAngleStart, pParam->mCullingAngleEnd, pParam->mCullingBothDir, pParam->mCullingOverlap, (::nEffect::getViewInverseMat(pdraw).pos() - pParam->mPos).normalize(), pParam->mCullingDir);
    }
    if (pParam->mScreenAttenuateFlag) {
        transparency *= calcScreenAttenuate(pdraw, pParam->mScreenAttenuateRate, pParam->mScreenAttenuateDist, pParam->mPos);
    }
    return transparency;
}

s32 uMultiColorCorrectFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    // workaround
    const uColorCorrectFilter::ColorCorrectParam* pParam =
        reinterpret_cast<const uColorCorrectFilter::ColorCorrectParam*>(getFilterParam(No) + 1);
    const MtVector4 t1 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t1.x * pParam->mPos.x +
                                           t1.y * pParam->mPos.y +
                                           t1.z * pParam->mPos.z + ViewVec.w));
}

void uMultiColorCorrectFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    if (pDraw->mContext.pscene == nullptr) {
        return;
    }
    uColorCorrectFilter::drawColorCorrect(pDraw, static_cast<uFilter*>(this), static_cast<nEffect::MultiColorCorrectFilterParam*>(getFilterParam(EntryNo))->mParam, Transparency);
}

MtObject* uMultiBloomFilter::MyDTI::newInstance() const {
    return new (16u) uMultiBloomFilter;
}

void* uMultiBloomFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiBloomFilter::DTI)->memAlloc(sz, align, uMultiBloomFilter::DTI.mID);
}

uMultiBloomFilter::uMultiBloomFilter() {
    mDrawNum = 0;
    mDrawMax = 1;
    mEntry = 0;
    mpFilterParam = nullptr;
    mClearFlag = false;
}

uMultiBloomFilter::~uMultiBloomFilter() {
    freeFilterParam();
}

bool uMultiBloomFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    if (mEntry == mDrawNum) {
        return false;
    }
    nEffect::MultiBloomFilterParam* pFilterParam = static_cast<nEffect::MultiBloomFilterParam*>(getFilterParam(mEntry));
    if (pFilterParam == nullptr) {
        return false;
    }
    if (pFilterParam->isUpdate(pSrcParam) && !pFilterParam->mParam.isTexturesCreated()) {
        pFilterParam->mParam.releaseTextures();
        pFilterParam->update(static_cast<nEffect::MultiBloomFilterParam*>(pSrcParam));
        pFilterParam->mParam.createTextures(this);
    } else {
        pFilterParam->update(static_cast<nEffect::MultiBloomFilterParam*>(pSrcParam));
    }
    mEntry++;
    return true;
}

u32 uMultiBloomFilter::allocFilterParam(u32 DrawNum) {
    const u32 size = DrawNum * 0xe0;
    nEffect::FilterParam* pFilterParam = static_cast<nEffect::FilterParam*>(MtMemoryAllocator::getAllocator(uMultiBloomFilter::DTI)->memAlloc(size, 16));
    if (pFilterParam != nullptr) {
        memset(pFilterParam, 0, size);
        pFilterParam->mSubPriority[2] = 0xffffffff;
        pFilterParam->mSubPriority[0] = 0xffffffff;
        pFilterParam->mSubPriority[1] = 0xffffffff;
        for (u32 ctr = 0; ctr < DrawNum; ctr++) {
            // workaround
            reinterpret_cast<uBloomFilter::BloomParam*>(reinterpret_cast<u8*>(pFilterParam) + 0x40 + static_cast<u64>(ctr) * 0xe0)->init();
        }
        mpFilterParam = pFilterParam;
    }
    return DrawNum;
}

void uMultiBloomFilter::freeFilterParam() {
    if (mpFilterParam != nullptr) {
        nEffect::MultiBloomFilterParam* pFilterParam = static_cast<nEffect::MultiBloomFilterParam*>(mpFilterParam);
        for (u32 ctr = 0; ctr < mDrawNum; ctr++) {
            pFilterParam[ctr].mParam.releaseTextures();
        }
        MtMemoryAllocator::getAllocator(uMultiBloomFilter::DTI)->memFree(mpFilterParam);
        mpFilterParam = nullptr;
    }
}

nEffect::FilterParam* uMultiBloomFilter::getFilterParam(u32 No) {
    nEffect::MultiBloomFilterParam* pParam = static_cast<nEffect::MultiBloomFilterParam*>(mpFilterParam);
    if (pParam != nullptr) {
        return pParam + No;
    }
    return nullptr;
}

f32 uMultiBloomFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    if (!(getDrawView() & pFilterParam->mDrawView & 0x3ff)) {
        return 0.0f;
    }
    f32 transparency = pFilterParam->mTransparencyParam.getViewTransparency(pdraw->getDrawView());
    uBloomFilter::BloomParam* pParam = &static_cast<nEffect::MultiBloomFilterParam*>(pFilterParam)->mParam;
    MtVector3 vCameraPos = ::nEffect::getCameraPos(pdraw);
    const f32 dist = (pParam->mPos - vCameraPos).length();
    if (dist > pParam->mEndZ) {
        transparency = 0.0f;
    } else if (dist > pParam->mStartZ) {
        if (pParam->mStartZ >= pParam->mEndZ) {
            transparency = 0.0f;
        } else {
            transparency *= (pParam->mEndZ - dist) / (pParam->mEndZ - pParam->mStartZ);
        }
    }
    if (pParam->mCullingEnable) {
        transparency *= calcCullingAngleRate(pParam->mCullingRate, pParam->mCullingAngleStart, pParam->mCullingAngleEnd, pParam->mCullingBothDir, pParam->mCullingOverlap, (::nEffect::getViewInverseMat(pdraw).pos() - pParam->mPos).normalize(), pParam->mCullingDir);
    }
    if (pParam->mScreenAttenuateFlag) {
        transparency *= calcScreenAttenuate(pdraw, pParam->mScreenAttenuateRate, pParam->mScreenAttenuateDist, pParam->mPos);
    }
    return transparency;
}

s32 uMultiBloomFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    // workaround
    const uBloomFilter::BloomParam* pParam =
        reinterpret_cast<const uBloomFilter::BloomParam*>(getFilterParam(No) + 1);
    const MtVector4 t1 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t1.x * pParam->mPos.x +
                                           t1.y * pParam->mPos.y +
                                           t1.z * pParam->mPos.z + ViewVec.w));
}

void uMultiBloomFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    if (pDraw->getScene()) {
        // workaround
        uBloomFilter::drawBloom(
            pDraw,
            this,
            *reinterpret_cast<const uBloomFilter::BloomParam*>(getFilterParam(EntryNo) + 1),
            Transparency);
    }
}

const MtDTI& uMultiBlurFilter::getDTI() const {
    return uMultiBlurFilter::DTI;
}

const MtDTI& uMultiGodRaysFilter::getDTI() const {
    return uMultiGodRaysFilter::DTI;
}

const MtDTI& uMultiColorCorrectFilter::getDTI() const {
    return uMultiColorCorrectFilter::DTI;
}

const MtDTI& uMultiBloomFilter::getDTI() const {
    return uMultiBloomFilter::DTI;
}

inline uMultiFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiFilter::MyDTI uMultiFilter::DTI("uMultiFilter", &::uFilter::DTI, 112ul, 0u, 3u);

inline uMultiBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiBlurFilter::MyDTI uMultiBlurFilter::DTI("uMultiBlurFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

inline uMultiGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiGodRaysFilter::MyDTI uMultiGodRaysFilter::DTI("uMultiGodRaysFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

inline uMultiColorCorrectFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiColorCorrectFilter::MyDTI uMultiColorCorrectFilter::DTI("uMultiColorCorrectFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

inline uMultiBloomFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiBloomFilter::MyDTI uMultiBloomFilter::DTI("uMultiBloomFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

inline uMultiFilter::~uMultiFilter() {
    // unproven
}

