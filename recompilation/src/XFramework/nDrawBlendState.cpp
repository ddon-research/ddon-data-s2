// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nDrawBlendState.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nDrawResource.h"
#include "../generated/shared/regs.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::BlendState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::BlendState::MyDTI nDraw::BlendState::DTI("nDraw::BlendState", &::nDraw::Resource::DTI, 48ul, 0u, 0u);

MtObject* nDraw::BlendState::MyDTI::newInstance() const {
    return new (16u) ::nDraw::BlendState(static_cast<const nDraw::BLEND_DESC*>(nullptr));
}

void* nDraw::BlendState::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::BlendState::DTI)->memAlloc(sz, align, ::nDraw::BlendState::DTI.mID);
}

nDraw::BlendState::BlendState(const nDraw::BLEND_DESC* pdesc) {
    mDesc = *pdesc;
    static const sce::Gnm::BlendMultiplier bt[17] = {
        sce::Gnm::kBlendMultiplierZero,
        sce::Gnm::kBlendMultiplierOne,
        sce::Gnm::kBlendMultiplierSrcColor,
        sce::Gnm::kBlendMultiplierOneMinusSrcColor,
        sce::Gnm::kBlendMultiplierSrcAlpha,
        sce::Gnm::kBlendMultiplierOneMinusSrcAlpha,
        sce::Gnm::kBlendMultiplierDestAlpha,
        sce::Gnm::kBlendMultiplierOneMinusDestAlpha,
        sce::Gnm::kBlendMultiplierDestColor,
        sce::Gnm::kBlendMultiplierOneMinusDestColor,
        sce::Gnm::kBlendMultiplierSrcAlphaSaturate,
        sce::Gnm::kBlendMultiplierConstantColor,
        sce::Gnm::kBlendMultiplierOneMinusConstantColor,
        sce::Gnm::kBlendMultiplierSrc1Color,
        sce::Gnm::kBlendMultiplierInverseSrc1Color,
        sce::Gnm::kBlendMultiplierSrc1Alpha,
        sce::Gnm::kBlendMultiplierInverseSrc1Alpha,
    };
    static const sce::Gnm::BlendFunc op[5] = {
        sce::Gnm::kBlendFuncAdd,
        sce::Gnm::kBlendFuncSubtract,
        sce::Gnm::kBlendFuncReverseSubtract,
        sce::Gnm::kBlendFuncMin,
        sce::Gnm::kBlendFuncMax,
    };
    memset(&mBlendStates, 0, sizeof(mBlendStates));
    bool separateAlpha = !(pdesc->blend_asrc == 1 && pdesc->blend_adest == 0 && pdesc->blend_aop == 0) && (pdesc->blend_op != pdesc->blend_aop || pdesc->blend_src != pdesc->blend_asrc || pdesc->blend_dest != pdesc->blend_adest);
    BLEND_STATES* pbs = &mBlendStates;
    pbs->blendControl.init();
    pbs->blendControl.setBlendEnable(pdesc->blend_enable != 0);
    sce::Gnm::BlendMultiplier srcBm = (pdesc->blend_op == 3 || pdesc->blend_op == 4) ? sce::Gnm::kBlendMultiplierOne : bt[pdesc->blend_src];
    sce::Gnm::BlendMultiplier dstBm = (pdesc->blend_op == 3 || pdesc->blend_op == 4) ? sce::Gnm::kBlendMultiplierOne : bt[pdesc->blend_dest];
    pbs->blendControl.setColorEquation(srcBm, op[pdesc->blend_op], dstBm);
    pbs->blendControl.setSeparateAlphaEnable(separateAlpha);
    if (separateAlpha) {
        srcBm = (pdesc->blend_aop == 3 || pdesc->blend_aop == 4) ? sce::Gnm::kBlendMultiplierOne : bt[pdesc->blend_asrc];
        dstBm = (pdesc->blend_aop == 3 || pdesc->blend_aop == 4) ? sce::Gnm::kBlendMultiplierOne : bt[pdesc->blend_adest];
        pbs->blendControl.setAlphaEquation(srcBm, op[pdesc->blend_aop], dstBm);
    }
    for (u32 i = 0; i < 8; i++) {
        pbs->renderTargetMask |= pdesc->wmask[i] << (i * 4);
    }
    pbs->alphaToMaskControl.init();
    pbs->alphaToMaskControl.setEnabled(static_cast<sce::Gnm::AlphaToMaskMode>(pdesc->atc_enable));
    pbs->alphaToMaskControl.setPixelDitherThresholds(sce::Gnm::kAlphaToMaskDitherDisabled, sce::Gnm::kAlphaToMaskDitherDisabled, sce::Gnm::kAlphaToMaskDitherDisabled, sce::Gnm::kAlphaToMaskDitherDisabled);
    pbs->alphaToMaskControl.setDitherMode(sce::Gnm::kAlphaToMaskDitherModeDisabled);
    calcCRC(&mBlendStates, sizeof(mBlendStates));
}

nDraw::BlendState::~BlendState() {
}

const MtDTI& nDraw::BlendState::getDTI() const {
    return nDraw::BlendState::DTI;
}

