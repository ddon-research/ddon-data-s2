// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nDrawRasterizerState.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../generated/shared/constants.h"
#include "nDrawResource.h"
#include "../generated/shared/regs.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline nDraw::RasterizerState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::RasterizerState::MyDTI nDraw::RasterizerState::DTI("nDraw::RasterizerState", &::nDraw::Resource::DTI, 104ul, 0u, 0u);

MtObject* nDraw::RasterizerState::MyDTI::newInstance() const {
    return new (16u) ::nDraw::RasterizerState(static_cast<const nDraw::RASTERIZER_DESC*>(nullptr));
}

void* nDraw::RasterizerState::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::RasterizerState::DTI)->memAlloc(sz, align, ::nDraw::RasterizerState::DTI.mID);
}

nDraw::RasterizerState::RasterizerState(const nDraw::RASTERIZER_DESC* pdesc) {
    mDesc = *pdesc;
    static const sce::Gnm::PrimitiveSetupPolygonMode fmode[2] = {
        sce::Gnm::kPrimitiveSetupPolygonModeLine,
        sce::Gnm::kPrimitiveSetupPolygonModeFill,
    };
    static const sce::Gnm::PrimitiveSetupCullFaceMode cmode[3] = {
        sce::Gnm::kPrimitiveSetupCullFaceNone,
        sce::Gnm::kPrimitiveSetupCullFaceFront,
        sce::Gnm::kPrimitiveSetupCullFaceBack,
    };
    static const sce::Gnm::PrimitiveSetupFrontFace face[2] = {
        sce::Gnm::kPrimitiveSetupFrontFaceCw,
        sce::Gnm::kPrimitiveSetupFrontFaceCcw,
    };
    sce::Gnm::PrimitiveSetupPolygonOffsetMode poMode = (pdesc->dbias != 0 || pdesc->dbias_slope < 0.0f || pdesc->dbias_slope > 0.0f) ? sce::Gnm::kPrimitiveSetupPolygonOffsetEnable : sce::Gnm::kPrimitiveSetupPolygonOffsetDisable;
    memset(&mRasterizerStates[0], 0, sizeof(mRasterizerStates[0]));
    RASTERIZER_STATES* prs = &mRasterizerStates[0];
    prs->primSetup.init();
    prs->primSetup.setPolygonMode(fmode[pdesc->fill_mode], fmode[pdesc->fill_mode]);
    prs->primSetup.setCullFace(cmode[pdesc->cull_mode]);
    prs->primSetup.setFrontFace(face[pdesc->front_counter]);
    prs->primSetup.setPolygonOffsetEnable(poMode, poMode);
    prs->scissor = static_cast<sce::Gnm::ScanModeControlViewportScissor>(pdesc->scissor_enable);
    prs->msaa = static_cast<sce::Gnm::ScanModeControlAa>(pdesc->msaa_enable);
    prs->poFrontScale = pdesc->dbias_slope * 16.0f;
    prs->poFrontOffset = static_cast<f32>(pdesc->dbias);
    prs->poBackScale = pdesc->dbias_slope * 16.0f;
    prs->poBackOffset = static_cast<f32>(pdesc->dbias);
    prs->poClamp = pdesc->dbias_clamp;
    mRasterizerStates[1] = mRasterizerStates[0];
    prs = &mRasterizerStates[1];
    prs->primSetup.setFrontFace(face[!pdesc->front_counter]);
    calcCRC(prs, sizeof(*prs));
}

nDraw::RasterizerState::~RasterizerState() {
}

const MtDTI& nDraw::RasterizerState::getDTI() const {
    return nDraw::RasterizerState::DTI;
}

