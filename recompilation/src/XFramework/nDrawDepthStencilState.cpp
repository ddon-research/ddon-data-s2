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
    DDON_STUB("nDraw::DepthStencilState::DepthStencilState")
    /* stub */
}

nDraw::DepthStencilState::~DepthStencilState() {
}

inline nDraw::DepthStencilState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::DepthStencilState::MyDTI nDraw::DepthStencilState::DTI("nDraw::DepthStencilState", &::nDraw::Resource::DTI, 40ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::DepthStencilState::MyDTI::newInstance() const {
    DDON_STUB("nDraw::DepthStencilState::MyDTI::newInstance")
    return nullptr;
}

