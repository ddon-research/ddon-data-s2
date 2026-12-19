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

const MtDTI& nDraw::SamplerState::getDTI() const {
    return nDraw::SamplerState::DTI;
}

void* nDraw::SamplerState::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::SamplerState::DTI)->memAlloc(sz, align, ::nDraw::SamplerState::DTI.mID);
}

nDraw::SamplerState::SamplerState(const nDraw::SAMPLER_DESC* pdesc) {
    DDON_STUB("nDraw::SamplerState::SamplerState")
    /* stub */
}

__attribute__((weak)) nDraw::HSamplerState nDraw::SamplerState::getHandle() const {
    DDON_STUB("nDraw::SamplerState::getHandle")
    return {};
}

static auto ddon_emit_0x01bbc7d0 __attribute__((used)) = &nDraw::SamplerState::getDesc;

nDraw::SamplerState::~SamplerState() {
}

inline nDraw::SamplerState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::SamplerState::MyDTI nDraw::SamplerState::DTI("nDraw::SamplerState", &::nDraw::Resource::DTI, 96ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::SamplerState::MyDTI::newInstance() const {
    DDON_STUB("nDraw::SamplerState::MyDTI::newInstance")
    return nullptr;
}

