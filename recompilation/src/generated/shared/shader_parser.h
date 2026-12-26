#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
namespace sce { namespace Gnmx { class CsShader; } }
namespace sce { namespace Gnmx { class CsVsShader; } }
namespace sce { namespace Gnmx { class EsShader; } }
namespace sce { namespace Gnmx { class GsShader; } }
namespace sce { namespace Gnmx { class HsShader; } }
namespace sce { namespace Gnmx { class LsShader; } }
namespace sce { namespace Gnmx { class PsShader; } }
namespace sce { namespace Gnmx { class VsShader; } }

// Declarations
namespace sce { namespace Gnmx { class ShaderInfo; } }

// Type aliases from DWARF
using __uint32_t = unsigned int;
using uint32_t = __uint32_t;

namespace sce {
    namespace Gnmx {
        class ShaderInfo
        {
        public:
            union
            {
            public:
                const void* m_shaderStruct;  // offset: 0x0
                sce::Gnmx::VsShader* m_vsShader;  // offset: 0x0
                sce::Gnmx::PsShader* m_psShader;  // offset: 0x0
                sce::Gnmx::CsShader* m_csShader;  // offset: 0x0
                sce::Gnmx::LsShader* m_lsShader;  // offset: 0x0
                sce::Gnmx::HsShader* m_hsShader;  // offset: 0x0
                sce::Gnmx::EsShader* m_esShader;  // offset: 0x0
                sce::Gnmx::GsShader* m_gsShader;  // offset: 0x0
                sce::Gnmx::CsVsShader* m_csvsShader;  // offset: 0x0
            };  // offset: 0x0
            const uint32_t* m_gpuShaderCode;  // offset: 0x8
            uint32_t m_gpuShaderCodeSize;  // offset: 0x10
        };
    }  // namespace Gnmx
}  // namespace sce
