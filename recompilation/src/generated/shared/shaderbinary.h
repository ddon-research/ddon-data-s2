#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "shader.h"

// Forward declarations
namespace sce { namespace Gnm { class InputUsageSlot; } }
namespace sce { namespace Gnm { class PixelInputSemantic; } }
namespace sce { namespace Gnm { class PsStageRegisters; } }
namespace sce { namespace Gnm { class VertexExportSemantic; } }
namespace sce { namespace Gnm { class VertexInputSemantic; } }
namespace sce { namespace Gnm { class VsStageRegisters; } }

// Declarations
namespace sce { namespace Gnmx { class PsShader; } }
namespace sce { namespace Gnmx { class ShaderCommonData; } }
namespace sce { namespace Gnmx { class VsShader; } }

// Type aliases from DWARF
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using __uint8_t = unsigned char;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;
using uint8_t = __uint8_t;

namespace sce {
    namespace Gnmx {
        class ShaderCommonData
        {
        public:
            uint32_t m_shaderSize : 23;  // offset: 0x0
            uint32_t m_shaderIsUsingSrt : 1;  // offset: 0x0
            uint32_t m_numInputUsageSlots : 8;  // offset: 0x0
            uint16_t m_embeddedConstantBufferSizeInDQW;  // offset: 0x4
            uint16_t m_scratchSizeInDWPerThread;  // offset: 0x6
        };
    }  // namespace Gnmx
}  // namespace sce

namespace sce {
    namespace Gnmx {
        class VsShader
        {
        public:
            void applyFetchShaderModifier(uint32_t);
            void patchShaderGpuAddress(void* gpuAddress);
            void* getBaseAddress() const;
            const sce::Gnm::InputUsageSlot* getInputUsageSlotTable() const;
            const sce::Gnm::VertexInputSemantic* getInputSemanticTable() const;
            const sce::Gnm::VertexExportSemantic* getExportSemanticTable() const;
            uint32_t computeSize() const;
            uint8_t getVertexOffsetUserRegister() const;
            uint8_t getInstanceOffsetUserRegister() const;
        public:
            sce::Gnmx::ShaderCommonData m_common;  // offset: 0x0
            sce::Gnm::VsStageRegisters m_vsStageRegisters;  // offset: 0x8
            uint8_t m_numInputSemantics;  // offset: 0x24
            uint8_t m_numExportSemantics;  // offset: 0x25
            uint8_t m_gsModeOrNumInputSemanticsCs;  // offset: 0x26
            uint8_t m_fetchControl;  // offset: 0x27
        };
    }  // namespace Gnmx
}  // namespace sce

namespace sce {
    namespace Gnmx {
        class PsShader
        {
        public:
            void patchShaderGpuAddress(void* gpuAddress);
            void* getBaseAddress() const;
            const sce::Gnm::InputUsageSlot* getInputUsageSlotTable() const;
            const sce::Gnm::PixelInputSemantic* getPixelInputSemanticTable() const;
            uint32_t computeSize() const;
        public:
            sce::Gnmx::ShaderCommonData m_common;  // offset: 0x0
            sce::Gnm::PsStageRegisters m_psStageRegisters;  // offset: 0x8
            uint8_t m_numInputSemantics;  // offset: 0x38
            uint8_t m_reserved[3];  // offset: 0x39
        };
    }  // namespace Gnmx
}  // namespace sce
