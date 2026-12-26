// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nDrawDepthStencilState.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "nDrawResource.h"
#include "../generated/shared/regs.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nDraw::DepthStencilState::getDTI() const {
    return nDraw::DepthStencilState::DTI;
}

void* nDraw::DepthStencilState::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::DepthStencilState::DTI)->memAlloc(sz, align, ::nDraw::DepthStencilState::DTI.mID);
}

nDraw::DepthStencilState::DepthStencilState(const nDraw::DEPTHSTENCIL_DESC* pdesc) {
    mDesc = *pdesc;
    static const sce::Gnm::CompareFunc cmp[8] = {
        sce::Gnm::kCompareFuncNever,
        sce::Gnm::kCompareFuncLess,
        sce::Gnm::kCompareFuncEqual,
        sce::Gnm::kCompareFuncLessEqual,
        sce::Gnm::kCompareFuncGreater,
        sce::Gnm::kCompareFuncNotEqual,
        sce::Gnm::kCompareFuncGreaterEqual,
        sce::Gnm::kCompareFuncAlways,
    };
    static const sce::Gnm::StencilOp sop[8] = {
        sce::Gnm::kStencilOpKeep,
        sce::Gnm::kStencilOpZero,
        sce::Gnm::kStencilOpReplaceOp,
        sce::Gnm::kStencilOpAddClamp,
        sce::Gnm::kStencilOpSubClamp,
        sce::Gnm::kStencilOpInvert,
        sce::Gnm::kStencilOpAddWrap,
        sce::Gnm::kStencilOpSubWrap,
    };
    DEPTHSTENCIL_STATES* pds = &mDepthStencilStates;
    bool depthEnable = pdesc->depth_enable != 0;
    sce::Gnm::DepthControlZWrite depthWrite = static_cast<sce::Gnm::DepthControlZWrite>(pdesc->depth_wmask);
    sce::Gnm::CompareFunc depthFunc = cmp[pdesc->depth_func];
    bool stencilEnable = pdesc->stencil_enable != 0;
    bool separateStencil = pdesc->fface_func != pdesc->bface_func || pdesc->fface_op_fail != pdesc->bface_op_fail || pdesc->fface_op_pass != pdesc->bface_op_pass || pdesc->fface_op_dfail != pdesc->bface_op_dfail;
    sce::Gnm::CompareFunc stencilFunc = cmp[pdesc->fface_func];
    sce::Gnm::CompareFunc stencilFuncBack = cmp[pdesc->bface_func];
    u8 stencil_rmask = pdesc->stencil_rmask;
    u8 stencil_opVal = 1;
    u8 stencil_testVal = 1;
    u8 stencil_wmask = pdesc->stencil_wmask;
    sce::Gnm::StencilOp stencilFail = sop[pdesc->fface_op_fail];
    sce::Gnm::StencilOp stencilZPass = sop[pdesc->fface_op_pass];
    sce::Gnm::StencilOp stencilZFail = sop[pdesc->fface_op_dfail];
    sce::Gnm::StencilOp stencilFailBack = sop[pdesc->bface_op_fail];
    sce::Gnm::StencilOp stencilZPassBack = sop[pdesc->bface_op_pass];
    sce::Gnm::StencilOp stencilZFailBack = sop[pdesc->bface_op_dfail];
    sce::Gnm::DepthStencilControl& dsc = pds->dsControl;
    dsc.init();
    dsc.setDepthEnable(depthEnable);
    dsc.setDepthControl(depthWrite, depthFunc);
    dsc.setStencilEnable(stencilEnable);
    dsc.setSeparateStencilEnable(separateStencil);
    dsc.setStencilFunction(stencilFunc);
    if (separateStencil) {
        dsc.setStencilFunctionBack(stencilFuncBack);
    }
    sce::Gnm::StencilControl& sc = pds->sControl;
    sc.m_mask = stencil_rmask;
    sc.m_opVal = stencil_opVal;
    sc.m_testVal = stencil_testVal;
    sc.m_writeMask = stencil_wmask;
    sce::Gnm::StencilOpControl& sopc = pds->sOpControl;
    sopc.init();
    sopc.setStencilOps(stencilFail, stencilZPass, stencilZFail);
    if (separateStencil) {
        sopc.setStencilOpsBack(stencilFailBack, stencilZPassBack, stencilZFailBack);
    }
    calcCRC(&mDepthStencilStates, sizeof(mDepthStencilStates));
}

nDraw::DepthStencilState::~DepthStencilState() {
}

inline nDraw::DepthStencilState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DepthStencilState::MyDTI nDraw::DepthStencilState::DTI("nDraw::DepthStencilState", &::nDraw::Resource::DTI, 40ul, 0u, 0u);

MtObject* nDraw::DepthStencilState::MyDTI::newInstance() const {
    return new (16u) ::nDraw::DepthStencilState(static_cast<const nDraw::DEPTHSTENCIL_DESC*>(nullptr));
}

