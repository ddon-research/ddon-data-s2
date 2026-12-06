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

__attribute__((weak)) void nEffect::FilterOrder::sort(u32 EntryNo, nEffect::FilterParam* pParam, f32 Transparency, s32 Order) {
    DDON_STUB("nEffect::FilterOrder::sort")
    /* stub */
}

const MtDTI& uMultiBloomFilter::getDTI() const {
    return uMultiBloomFilter::DTI;
}

void* uMultiBloomFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiBloomFilter::DTI)->memAlloc(sz, align, uMultiBloomFilter::DTI.mID);
}

uMultiBloomFilter::uMultiBloomFilter() {
    DDON_STUB("uMultiBloomFilter::uMultiBloomFilter")
    /* stub */
}

uMultiBloomFilter::~uMultiBloomFilter() {
    DDON_STUB("uMultiBloomFilter::~uMultiBloomFilter")
    /* stub */
}

__attribute__((weak)) bool uMultiBloomFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    DDON_STUB("uMultiBloomFilter::setFilterParam")
    return {};
}

__attribute__((weak)) u32 uMultiBloomFilter::allocFilterParam(u32 DrawNum) {
    DDON_STUB("uMultiBloomFilter::allocFilterParam")
    return {};
}

__attribute__((weak)) void uMultiBloomFilter::freeFilterParam() {
    DDON_STUB("uMultiBloomFilter::freeFilterParam")
    /* stub */
}

__attribute__((weak)) nEffect::FilterParam* uMultiBloomFilter::getFilterParam(u32 No) {
    DDON_STUB("uMultiBloomFilter::getFilterParam")
    return nullptr;
}

__attribute__((weak)) f32 uMultiBloomFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    DDON_STUB("uMultiBloomFilter::calcTransparency")
    return {};
}

__attribute__((weak)) s32 uMultiBloomFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    // workaround
    const uBloomFilter::BloomParam* pParam =
        reinterpret_cast<const uBloomFilter::BloomParam*>(getFilterParam(No) + 1);
    const MtVector4 t1 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t1.x * pParam->mPos.x +
                                           t1.y * pParam->mPos.y +
                                           t1.z * pParam->mPos.z + ViewVec.w));
}

__attribute__((weak)) void uMultiBloomFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    if (pDraw->getScene()) {
        // workaround
        uBloomFilter::drawBloom(
            pDraw,
            this,
            *reinterpret_cast<const uBloomFilter::BloomParam*>(getFilterParam(EntryNo) + 1),
            Transparency);
    }
}

inline uMultiBloomFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiBloomFilter::MyDTI uMultiBloomFilter::DTI("uMultiBloomFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

__attribute__((weak)) MtObject* uMultiBloomFilter::MyDTI::newInstance() const {
    DDON_STUB("uMultiBloomFilter::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uMultiBlurFilter::getDTI() const {
    return uMultiBlurFilter::DTI;
}

void* uMultiBlurFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiBlurFilter::DTI)->memAlloc(sz, align, uMultiBlurFilter::DTI.mID);
}

uMultiBlurFilter::uMultiBlurFilter() {
    DDON_STUB("uMultiBlurFilter::uMultiBlurFilter")
    /* stub */
}

uMultiBlurFilter::~uMultiBlurFilter() {
    DDON_STUB("uMultiBlurFilter::~uMultiBlurFilter")
    /* stub */
}

__attribute__((weak)) bool uMultiBlurFilter::setFilterParam(nEffect::FilterParam* pSrcParam, rTexture* pAlphaMap) {
    DDON_STUB("uMultiBlurFilter::setFilterParam")
    return {};
}

__attribute__((weak)) u32 uMultiBlurFilter::allocFilterParam(u32 DrawNum) {
    DDON_STUB("uMultiBlurFilter::allocFilterParam")
    return {};
}

__attribute__((weak)) void uMultiBlurFilter::freeFilterParam() {
    DDON_STUB("uMultiBlurFilter::freeFilterParam")
    /* stub */
}

__attribute__((weak)) nEffect::FilterParam* uMultiBlurFilter::getFilterParam(u32 No) {
    DDON_STUB("uMultiBlurFilter::getFilterParam")
    return nullptr;
}

__attribute__((weak)) f32 uMultiBlurFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    DDON_STUB("uMultiBlurFilter::calcTransparency")
    return {};
}

__attribute__((weak)) s32 uMultiBlurFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    DDON_STUB("uMultiBlurFilter::getFilterOrder")
    return {};
}

__attribute__((weak)) void uMultiBlurFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    if (pDraw->getScene()) {
        // workaround
        uRadialBlurFilter::drawRadialBlur(
            pDraw,
            this,
            *reinterpret_cast<const uRadialBlurFilter::RadialBlurParam*>(getFilterParam(EntryNo) + 1),
            Transparency);
    }
}

inline uMultiBlurFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiBlurFilter::MyDTI uMultiBlurFilter::DTI("uMultiBlurFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

__attribute__((weak)) MtObject* uMultiBlurFilter::MyDTI::newInstance() const {
    DDON_STUB("uMultiBlurFilter::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uMultiColorCorrectFilter::getDTI() const {
    return uMultiColorCorrectFilter::DTI;
}

void* uMultiColorCorrectFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiColorCorrectFilter::DTI)->memAlloc(sz, align, uMultiColorCorrectFilter::DTI.mID);
}

uMultiColorCorrectFilter::uMultiColorCorrectFilter() {
    DDON_STUB("uMultiColorCorrectFilter::uMultiColorCorrectFilter")
    /* stub */
}

uMultiColorCorrectFilter::~uMultiColorCorrectFilter() {
    DDON_STUB("uMultiColorCorrectFilter::~uMultiColorCorrectFilter")
    /* stub */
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

__attribute__((weak)) void uMultiColorCorrectFilter::moveAfter() {
    DDON_STUB("uMultiColorCorrectFilter::moveAfter")
    /* stub */
}

__attribute__((weak)) bool uMultiColorCorrectFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    DDON_STUB("uMultiColorCorrectFilter::setFilterParam")
    return {};
}

__attribute__((weak)) u32 uMultiColorCorrectFilter::allocFilterParam(u32 DrawNum) {
    DDON_STUB("uMultiColorCorrectFilter::allocFilterParam")
    return {};
}

__attribute__((weak)) void uMultiColorCorrectFilter::freeFilterParam() {
    DDON_STUB("uMultiColorCorrectFilter::freeFilterParam")
    /* stub */
}

__attribute__((weak)) nEffect::FilterParam* uMultiColorCorrectFilter::getFilterParam(u32 No) {
    DDON_STUB("uMultiColorCorrectFilter::getFilterParam")
    return nullptr;
}

__attribute__((weak)) f32 uMultiColorCorrectFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    DDON_STUB("uMultiColorCorrectFilter::calcTransparency")
    return {};
}

__attribute__((weak)) s32 uMultiColorCorrectFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    // workaround
    const uColorCorrectFilter::ColorCorrectParam* pParam =
        reinterpret_cast<const uColorCorrectFilter::ColorCorrectParam*>(getFilterParam(No) + 1);
    const MtVector4 t1 = ViewVec;
    return static_cast<s32>(__builtin_fabsf(t1.x * pParam->mPos.x +
                                           t1.y * pParam->mPos.y +
                                           t1.z * pParam->mPos.z + ViewVec.w));
}

__attribute__((weak)) void uMultiColorCorrectFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    DDON_STUB("uMultiColorCorrectFilter::drawFilter")
    /* stub */
}

inline uMultiColorCorrectFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiColorCorrectFilter::MyDTI uMultiColorCorrectFilter::DTI("uMultiColorCorrectFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

__attribute__((weak)) MtObject* uMultiColorCorrectFilter::MyDTI::newInstance() const {
    DDON_STUB("uMultiColorCorrectFilter::MyDTI::newInstance")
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

__attribute__((weak)) void uMultiFilter::draw(cDraw* pDraw) {
    DDON_STUB("uMultiFilter::draw")
    /* stub */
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

inline uMultiFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiFilter::MyDTI uMultiFilter::DTI("uMultiFilter", &::uFilter::DTI, 112ul, 0u, 3u);

MtObject* uMultiFilter::MyDTI::newInstance() const {
    return nullptr;
}

const MtDTI& uMultiGodRaysFilter::getDTI() const {
    return uMultiGodRaysFilter::DTI;
}

void* uMultiGodRaysFilter::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(uMultiGodRaysFilter::DTI)->memAlloc(sz, align, uMultiGodRaysFilter::DTI.mID);
}

uMultiGodRaysFilter::uMultiGodRaysFilter() {
    DDON_STUB("uMultiGodRaysFilter::uMultiGodRaysFilter")
    /* stub */
}

uMultiGodRaysFilter::~uMultiGodRaysFilter() {
    DDON_STUB("uMultiGodRaysFilter::~uMultiGodRaysFilter")
    /* stub */
}

__attribute__((weak)) bool uMultiGodRaysFilter::setFilterParam(nEffect::FilterParam* pSrcParam) {
    DDON_STUB("uMultiGodRaysFilter::setFilterParam")
    return {};
}

__attribute__((weak)) u32 uMultiGodRaysFilter::allocFilterParam(u32 DrawNum) {
    DDON_STUB("uMultiGodRaysFilter::allocFilterParam")
    return {};
}

__attribute__((weak)) void uMultiGodRaysFilter::freeFilterParam() {
    DDON_STUB("uMultiGodRaysFilter::freeFilterParam")
    /* stub */
}

__attribute__((weak)) nEffect::FilterParam* uMultiGodRaysFilter::getFilterParam(u32 No) {
    DDON_STUB("uMultiGodRaysFilter::getFilterParam")
    return nullptr;
}

__attribute__((weak)) f32 uMultiGodRaysFilter::calcTransparency(cDraw* pdraw, nEffect::FilterParam* pFilterParam) {
    DDON_STUB("uMultiGodRaysFilter::calcTransparency")
    return {};
}

__attribute__((weak)) s32 uMultiGodRaysFilter::getFilterOrder(const MtVector4& ViewVec, u32 No) {
    DDON_STUB("uMultiGodRaysFilter::getFilterOrder")
    return {};
}

__attribute__((weak)) void uMultiGodRaysFilter::drawFilter(cDraw* pDraw, u32 EntryNo, f32 Transparency) {
    // workaround
    uGodRaysFilter::drawGodRays(
        pDraw,
        this,
        *reinterpret_cast<const uGodRaysFilter::GodRaysParam*>(getFilterParam(EntryNo) + 1),
        Transparency);
}

inline uMultiGodRaysFilter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMultiGodRaysFilter::MyDTI uMultiGodRaysFilter::DTI("uMultiGodRaysFilter", &::uMultiFilter::DTI, 112ul, 0u, 2u);

__attribute__((weak)) MtObject* uMultiGodRaysFilter::MyDTI::newInstance() const {
    DDON_STUB("uMultiGodRaysFilter::MyDTI::newInstance")
    return nullptr;
}

