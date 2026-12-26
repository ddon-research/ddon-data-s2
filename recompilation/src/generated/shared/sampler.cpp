// Reconstructed from the game's DWARF debug information.
#include <new>
#include "sampler.h"
#include "constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sce::Gnm::BorderColor sce::Gnm::Sampler::getBorderColor() const {
    return static_cast<BorderColor>((m_regs[3] & static_cast<long>(0xC0000000)) >> 30);
}

