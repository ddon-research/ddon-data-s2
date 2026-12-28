// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rendertarget.h"
#include "constants.h"
#include "dataformats.h"
#include "gpumem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uint32_t sce::Gnm::RenderTarget::getBaseAddress256ByteBlocks() const {
    return (m_regs[0] & static_cast<long>(0xFFFFFFFF)) >> 0;
}

uint32_t sce::Gnm::RenderTarget::getSliceSizeInBytes() const {
    const uint32_t bytesPerElement = getDataFormat().getBytesPerElement();
    return (getSliceSizeDiv64Minus1() + 1) * 64 * 1 * bytesPerElement * (1 << getNumFragments());
}

uint32_t sce::Gnm::RenderTarget::getSliceSizeDiv64Minus1() const {
    return (m_regs[2] & static_cast<long>(0x003FFFFF)) >> 0;
}

sce::Gnm::NumFragments sce::Gnm::RenderTarget::getNumFragments() const {
    return static_cast<sce::Gnm::NumFragments>((m_regs[5] & static_cast<long>(0x00018000)) >> 15);
}

