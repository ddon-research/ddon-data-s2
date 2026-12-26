#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace sce { namespace Gnm { class PsStageRegisters; } }
namespace sce { namespace Gnm { class VsStageRegisters; } }

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;

namespace sce {
    namespace Gnm {
        class PsStageRegisters
        {
        public:
            void patchShaderGpuAddress(void* gpuAddress);
            bool isSharingContext(const sce::Gnm::PsStageRegisters) const;
        public:
            uint32_t m_spiShaderPgmLoPs;  // offset: 0x0
            uint32_t m_spiShaderPgmHiPs;  // offset: 0x4
            uint32_t m_spiShaderPgmRsrc1Ps;  // offset: 0x8
            uint32_t m_spiShaderPgmRsrc2Ps;  // offset: 0xc
            uint32_t m_spiShaderZFormat;  // offset: 0x10
            uint32_t m_spiShaderColFormat;  // offset: 0x14
            uint32_t m_spiPsInputEna;  // offset: 0x18
            uint32_t m_spiPsInputAddr;  // offset: 0x1c
            uint32_t m_spiPsInControl;  // offset: 0x20
            uint32_t m_spiBarycCntl;  // offset: 0x24
            uint32_t m_dbShaderControl;  // offset: 0x28
            uint32_t m_cbShaderMask;  // offset: 0x2c
        };
    }  // namespace Gnm
}  // namespace sce

namespace sce {
    namespace Gnm {
        class VsStageRegisters
        {
        public:
            void applyFetchShaderModifier(uint32_t);
            void patchShaderGpuAddress(void* gpuAddress);
            bool isSharingContext(const sce::Gnm::VsStageRegisters) const;
        public:
            uint32_t m_spiShaderPgmLoVs;  // offset: 0x0
            uint32_t m_spiShaderPgmHiVs;  // offset: 0x4
            uint32_t m_spiShaderPgmRsrc1Vs;  // offset: 0x8
            uint32_t m_spiShaderPgmRsrc2Vs;  // offset: 0xc
            uint32_t m_spiVsOutConfig;  // offset: 0x10
            uint32_t m_spiShaderPosFormat;  // offset: 0x14
            uint32_t m_paClVsOutCntl;  // offset: 0x18
        };
    }  // namespace Gnm
}  // namespace sce
