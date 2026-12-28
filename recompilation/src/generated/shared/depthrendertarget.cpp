// Reconstructed from the game's DWARF debug information.
#include <new>
#include "depthrendertarget.h"
#include "constants.h"
#include "dataformats.h"
#include "gpumem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

uint32_t sce::Gnm::DepthRenderTarget::getZWriteAddress256ByteBlocks() const {
    return (m_regs[4] & static_cast<long>(0xFFFFFFFF)) >> 0;
}

uint32_t sce::Gnm::DepthRenderTarget::getZSliceSizeInBytes() const {
    const uint32_t bytesPerElement = sce::Gnm::DataFormat::build(getZFormat()).getBytesPerElement();
    return (getSliceSizeDiv64Minus1() + 1) * 64 * 1 * bytesPerElement * (1 << getNumFragments());
}

sce::Gnm::ZFormat sce::Gnm::DepthRenderTarget::getZFormat() const {
    return static_cast<ZFormat>((m_regs[0] & static_cast<long>(0x00000003)) >> 0);
}

uint32_t sce::Gnm::DepthRenderTarget::getSliceSizeDiv64Minus1() const {
    return (m_regs[7] & static_cast<long>(0x003FFFFF)) >> 0;
}

sce::Gnm::NumFragments sce::Gnm::DepthRenderTarget::getNumFragments() const {
    return static_cast<NumFragments>((m_regs[0] & static_cast<long>(0x0000000C)) >> 2);
}

