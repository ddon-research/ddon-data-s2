// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawSamplerState.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nDrawResource.h"
#include "../generated/shared/sampler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::SamplerState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::SamplerState::MyDTI nDraw::SamplerState::DTI("nDraw::SamplerState", &::nDraw::Resource::DTI, 96ul, 0u, 0u);

MtObject* nDraw::SamplerState::MyDTI::newInstance() const {
    return new (16u) ::nDraw::SamplerState(static_cast<const nDraw::SAMPLER_DESC*>(nullptr));
}

void* nDraw::SamplerState::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::SamplerState::DTI)->memAlloc(sz, align, ::nDraw::SamplerState::DTI.mID);
}

nDraw::SamplerState::SamplerState(const nDraw::SAMPLER_DESC* pdesc) : mDesc(*pdesc) {
    static const sce::Gnm::WrapMode wrapMode[5] = {
        sce::Gnm::kWrapModeWrap,
        sce::Gnm::kWrapModeMirror,
        sce::Gnm::kWrapModeClampLastTexel,
        sce::Gnm::kWrapModeClampBorder,
        sce::Gnm::kWrapModeMirrorOnceLastTexel,
    };
    sce::Gnm::WrapMode wrapX = wrapMode[pdesc->address_u];
    sce::Gnm::WrapMode wrapY = wrapMode[pdesc->address_v];
    sce::Gnm::WrapMode wrapZ = wrapMode[pdesc->address_w];
    sce::Gnm::FilterMode min = sce::Gnm::kFilterModePoint;
    sce::Gnm::FilterMode mag = sce::Gnm::kFilterModePoint;
    sce::Gnm::MipFilterMode mip = sce::Gnm::kMipFilterModeNone;
    sce::Gnm::ZFilterMode dep = sce::Gnm::kZFilterModeNone;
    bool bComp = false;
    switch (pdesc->filter) {
    case 0:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = false;
        break;
    case 1:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = false;
        break;
    case 2:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = false;
        break;
    case 3:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = false;
        break;
    case 4:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = false;
        break;
    case 5:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = false;
        break;
    case 6:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = false;
        break;
    case 7:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = false;
        break;
    case 8:
        min = sce::Gnm::kFilterModeAnisoBilinear;
        mag = sce::Gnm::kFilterModeAnisoBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = false;
        break;
    case 9:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = true;
        break;
    case 10:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = true;
        break;
    case 11:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = true;
        break;
    case 12:
        min = sce::Gnm::kFilterModePoint;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = true;
        break;
    case 13:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = true;
        break;
    case 14:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModePoint;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = true;
        break;
    case 15:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModePoint;
        dep = sce::Gnm::kZFilterModePoint;
        bComp = true;
        break;
    case 16:
        min = sce::Gnm::kFilterModeBilinear;
        mag = sce::Gnm::kFilterModeBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = true;
        break;
    case 17:
        min = sce::Gnm::kFilterModeAnisoBilinear;
        mag = sce::Gnm::kFilterModeAnisoBilinear;
        mip = sce::Gnm::kMipFilterModeLinear;
        dep = sce::Gnm::kZFilterModeLinear;
        bComp = true;
        break;
    }
    sce::Gnm::DepthCompare cmpfunc = sce::Gnm::kDepthCompareAlways;
    switch (pdesc->cmp_func) {
    case 0:
        cmpfunc = sce::Gnm::kDepthCompareNever;
        break;
    case 1:
        cmpfunc = sce::Gnm::kDepthCompareLess;
        break;
    case 2:
        cmpfunc = sce::Gnm::kDepthCompareEqual;
        break;
    case 3:
        cmpfunc = sce::Gnm::kDepthCompareLessEqual;
        break;
    case 4:
        cmpfunc = sce::Gnm::kDepthCompareGreater;
        break;
    case 5:
        cmpfunc = sce::Gnm::kDepthCompareNotEqual;
        break;
    case 6:
        cmpfunc = sce::Gnm::kDepthCompareGreaterEqual;
        break;
    case 7:
        cmpfunc = sce::Gnm::kDepthCompareAlways;
        break;
    }
    f32 lodMin = pdesc->lod_min >= 16.0f ? 15.9f : pdesc->lod_min;
    u32 minLod = lodMin < 0.0f ? 0 : static_cast<u32>(lodMin * 256.0f) > 0xFFF ? 0xFFF : static_cast<u32>(lodMin * 256.0f);
    f32 lodMax = pdesc->lod_max >= 16.0f ? 15.9f : pdesc->lod_max;
    u32 maxLod = lodMax < 0.0f ? 0 : static_cast<u32>(lodMax * 256.0f) > 0xFFF ? 0xFFF : static_cast<u32>(lodMax * 256.0f);
    s32 lodBias = static_cast<s32>(pdesc->lod_bias * 256.0f);
    u32 bias = lodBias < -0x2000 ? -0x2000 : lodBias > 0x1FFF ? 0x1FFF : lodBias;
    u32 secBias = 0;
    static const sce::Gnm::AnisotropyRatio anisoRatio[17] = {
        sce::Gnm::kAnisotropyRatio1,
        sce::Gnm::kAnisotropyRatio1,
        sce::Gnm::kAnisotropyRatio2,
        sce::Gnm::kAnisotropyRatio2,
        sce::Gnm::kAnisotropyRatio4,
        sce::Gnm::kAnisotropyRatio4,
        sce::Gnm::kAnisotropyRatio8,
        sce::Gnm::kAnisotropyRatio8,
        sce::Gnm::kAnisotropyRatio8,
        sce::Gnm::kAnisotropyRatio8,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
        sce::Gnm::kAnisotropyRatio16,
    };
    sce::Gnm::AnisotropyRatio aniso = anisoRatio[pdesc->max_aniso];
    sce::Gnm::BorderColor border = sce::Gnm::kBorderColorFromTable;
    if (pdesc->border_color[0] == 0.0f && pdesc->border_color[1] == 0.0f && pdesc->border_color[2] == 0.0f) {
        if (pdesc->border_color[3] == 0.0f) {
            border = sce::Gnm::kBorderColorTransBlack;
        } else if (pdesc->border_color[3] == 1.0f) {
            border = sce::Gnm::kBorderColorOpaqueBlack;
        }
    } else if (pdesc->border_color[0] == 1.0f && pdesc->border_color[1] == 1.0f && pdesc->border_color[2] == 1.0f && pdesc->border_color[3] == 1.0f) {
        border = sce::Gnm::kBorderColorOpaqueWhite;
    }
    mSamplerState.init();
    mSamplerState.setWrapMode(wrapX, wrapY, wrapZ);
    mSamplerState.setXyFilterMode(mag, min);
    mSamplerState.setMipFilterMode(mip);
    mSamplerState.setZFilterMode(dep);
    mSamplerState.setLodRange(minLod, maxLod);
    mSamplerState.setLodBias(bias, secBias);
    mSamplerState.setAnisotropyRatio(aniso);
    if (bComp) {
        mSamplerState.setDepthCompareFunction(cmpfunc);
    }
    mSamplerState.setBorderColor(border);
    calcCRC(&mDesc, sizeof(mDesc));
}

nDraw::SamplerState::~SamplerState() {
}

const MtDTI& nDraw::SamplerState::getDTI() const {
    return nDraw::SamplerState::DTI;
}

nDraw::HSamplerState nDraw::SamplerState::getHandle() const {
    return const_cast<nDraw::HSamplerState>(&mSamplerState);
}

static auto ddon_emit_0x01bbc7d0 __attribute__((used)) = &nDraw::SamplerState::getDesc;

