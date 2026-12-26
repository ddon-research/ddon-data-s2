#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "constants.h"

// Declarations
namespace sce { namespace Gnm { class Sampler; } }

// Type aliases from DWARF
using __int32_t = int;
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using __uint8_t = unsigned char;
using int32_t = __int32_t;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;
using uint8_t = __uint8_t;

namespace sce {
    namespace Gnm {
        class Sampler
        {
        public:
            void init();
            void setWrapMode(sce::Gnm::WrapMode x, sce::Gnm::WrapMode y, sce::Gnm::WrapMode z);
            void setXyFilterMode(sce::Gnm::FilterMode magFilter, sce::Gnm::FilterMode minFilter);
            void setMipFilterMode(sce::Gnm::MipFilterMode mipFilter);
            void setZFilterMode(sce::Gnm::ZFilterMode zFilter);
            void setAnisotropyRatio(sce::Gnm::AnisotropyRatio anisotropyRatio);
            void setBorderColor(sce::Gnm::BorderColor borderColorMode);
            void setBorderColorTableIndex(uint32_t index);
            void setDepthCompareFunction(sce::Gnm::DepthCompare depthCompareFunc);
            void setForceUnnormalized(bool);
            void setAnisotropyThreshold(uint8_t);
            void setLodRange(uint32_t minLod, uint32_t maxLod);
            void setMipClampRegionSize(uint8_t);
            void setZClampRegionSize(uint8_t);
            void setLodBias(int32_t bias, int32_t secBias);
            void setForceDegamma(bool);
            void setAnisotropyBias(uint8_t);
            void setTruncateEnable(bool);
            void setDisableCubeWrap(bool);
            sce::Gnm::WrapMode getWrapModeX() const;
            sce::Gnm::WrapMode getWrapModeY() const;
            sce::Gnm::WrapMode getWrapModeZ() const;
            sce::Gnm::FilterMode getMagFilterMode() const;
            sce::Gnm::FilterMode getMinFilterMode() const;
            sce::Gnm::ZFilterMode getZFilterMode() const;
            sce::Gnm::MipFilterMode getMipFilterMode() const;
            uint32_t getMinLod() const;
            uint32_t getMaxLod() const;
            uint16_t getLodBias() const;
            uint16_t getLodBiasSecondary() const;
            sce::Gnm::AnisotropyRatio getAnisotropyRatio() const;
            sce::Gnm::DepthCompare getDepthCompareFunction() const;
            bool getForceDegamma() const;
            bool getForceUnnormalized() const;
            uint32_t getAnisotropyThreshold() const;
            sce::Gnm::BorderColor getBorderColor() const;
            uint32_t getBorderColorTableIndex() const;
        public:
            uint32_t m_regs[4];  // offset: 0x0
        };
    }  // namespace Gnm
}  // namespace sce

inline void sce::Gnm::Sampler::init() {
    m_regs[0] = m_regs[1] = m_regs[2] = m_regs[3] = 0;
}

inline void sce::Gnm::Sampler::setAnisotropyRatio(sce::Gnm::AnisotropyRatio anisotropyRatio) {
    m_regs[0] = (m_regs[0] & ~0xE00u) | ((anisotropyRatio << 9) & 0xE00u);
}

inline void sce::Gnm::Sampler::setBorderColor(sce::Gnm::BorderColor borderColorMode) {
    m_regs[3] = (m_regs[3] & ~0xC0000000u) | ((borderColorMode << 30) & 0xC0000000u);
}

inline void sce::Gnm::Sampler::setDepthCompareFunction(sce::Gnm::DepthCompare depthCompareFunc) {
    m_regs[0] = (m_regs[0] & ~0x7000u) | ((depthCompareFunc << 12) & 0x7000u);
}

inline void sce::Gnm::Sampler::setLodBias(int32_t bias, int32_t secBias) {
    m_regs[2] = (m_regs[2] & ~(0x3FFFu | 0xFC000u)) | ((bias << 0) & 0x3FFFu) | ((secBias << 14) & 0xFC000u);
}

inline void sce::Gnm::Sampler::setLodRange(uint32_t minLod, uint32_t maxLod) {
    m_regs[1] = (m_regs[1] & ~(0xFFFu | 0xFFF000u)) | ((minLod << 0) & 0xFFFu) | ((maxLod << 12) & 0xFFF000u);
}

inline void sce::Gnm::Sampler::setMipFilterMode(sce::Gnm::MipFilterMode mipFilter) {
    m_regs[2] = (m_regs[2] & ~0xC000000u) | ((mipFilter << 26) & 0xC000000u);
}

inline void sce::Gnm::Sampler::setWrapMode(sce::Gnm::WrapMode x, sce::Gnm::WrapMode y, sce::Gnm::WrapMode z) {
    m_regs[0] = (m_regs[0] & ~(0x7u | 0x38u | 0x1C0u)) | ((x << 0) & 0x7u) | ((y << 3) & 0x38u) | ((z << 6) & 0x1C0u);
}

inline void sce::Gnm::Sampler::setXyFilterMode(sce::Gnm::FilterMode magFilter, sce::Gnm::FilterMode minFilter) {
    m_regs[2] = (m_regs[2] & ~(0x300000u | 0xC00000u)) | ((magFilter << 20) & 0x300000u) | ((minFilter << 22) & 0xC00000u);
}

inline void sce::Gnm::Sampler::setZFilterMode(sce::Gnm::ZFilterMode zFilter) {
    m_regs[2] = (m_regs[2] & ~0x3000000u) | ((zFilter << 24) & 0x3000000u);
}
