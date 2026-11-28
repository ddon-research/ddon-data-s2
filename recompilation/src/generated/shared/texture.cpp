// Reconstructed from the game's DWARF debug information.
#include <new>
#include "texture.h"
#include "constants.h"
#include "dataformats.h"
#include "gpumem.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) uint32_t sce::Gnm::Texture::getBaseAddress256ByteBlocks() const {
    return (m_regs[0] & static_cast<long>(0xFFFFFFFF)) >> 0;
}

__attribute__((weak)) void* sce::Gnm::Texture::getBaseAddress() const {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(getBaseAddress256ByteBlocks()) << 8);
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getPitchMinus1() const {
    return (m_regs[4] & static_cast<long>(0x07FFE000)) >> 13;
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getWidthMinus1() const {
    return m_regs[2] & 0x3fffu;
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getHeightMinus1() const {
    return (m_regs[2] & static_cast<long>(0x0FFFC000)) >> 14;
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getWidth() const {
    return getWidthMinus1() + 1;
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getHeight() const {
    return getHeightMinus1() + 1;
}

__attribute__((weak)) uint32_t sce::Gnm::Texture::getPitch() const {
    return getPitchMinus1() + 1;
}

