// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "nDrawInputLayout.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../PS4ENV/src/d3d11typesPS4.h"
#include "nDrawResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& nDraw::InputLayout::getDTI() const {
    return nDraw::InputLayout::DTI;
}

void* nDraw::InputLayout::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::nDraw::InputLayout::DTI)->memAlloc(sz, align, ::nDraw::InputLayout::DTI.mID);
}

nDraw::InputLayout::InputLayout(const nDraw::INPUT_ELEMENT* elements, u32 element_num) {
    DDON_STUB("nDraw::InputLayout::InputLayout")
    /* stub */
}

nDraw::InputLayout::~InputLayout() {
    ::MtMemoryAllocator::getAllocator(::nDraw::InputLayout::DTI)->memFree(static_cast<void*>(mElements));
}

__attribute__((weak)) u32 nDraw::InputLayout::write(void* pdst_base, const nDraw::INPUT_ELEMENT& e, const f32* psrc) {
    DDON_STUB("nDraw::InputLayout::write")
    return {};
}

__attribute__((weak)) u32 nDraw::InputLayout::read(f32* pdst, const nDraw::INPUT_ELEMENT& e, const void* psrc_base) {
    DDON_STUB("nDraw::InputLayout::read")
    return {};
}

__attribute__((weak)) void nDraw::InputLayout::addVertexElement(nDraw::GPUINPUT_ELEMENT* velements, u32& velement_num, u32 slot, u32 input_format, s32 input_num, u32 offset, bool instance) {
    DDON_STUB("nDraw::InputLayout::addVertexElement")
    /* stub */
}

inline nDraw::InputLayout::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

nDraw::InputLayout::MyDTI nDraw::InputLayout::DTI("nDraw::InputLayout", &::nDraw::Resource::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* nDraw::InputLayout::MyDTI::newInstance() const {
    DDON_STUB("nDraw::InputLayout::MyDTI::newInstance")
    return nullptr;
}

