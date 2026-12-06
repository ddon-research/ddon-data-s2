#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../generated/shared/lwcue_base.h"
#include "nBufferObject.h"

// Forward declarations
namespace sce { namespace Gnmx { class EsShader; } }
namespace sce { namespace Gnmx { class GsShader; } }
namespace sce { namespace Gnmx { struct InputResourceOffsets; } }
namespace sce { namespace Gnmx { class PsShader; } }
namespace sce { namespace Gnmx { class VsShader; } }

// Declarations
namespace nPS4 { class GeometryShaderObject; }
namespace nPS4 { class PixelShaderObject; }
namespace nPS4 { class ShaderObject; }
namespace nPS4 { class VertexShaderObject; }

// Type aliases from DWARF
using u32 = unsigned int;

namespace nPS4 {
    class ShaderObject : public nPS4::BufferObject
    {
    };
}  // namespace nPS4

namespace nPS4 {
    class VertexShaderObject : public nPS4::ShaderObject
    {
    public:
        VertexShaderObject();
        virtual ~VertexShaderObject() {}
        virtual void create(void*, u32);  // vtable slot 5
        virtual void create(void*, u32, bool);  // vtable slot 7
        void createFetchShader(void*, u32, void*);
        const sce::Gnmx::VsShader* getVsCode() const;
        const sce::Gnmx::EsShader* getEsCode() const;
        const void* getFetchShader() const;
        u32 getShaderModifier() const;
        const sce::Gnmx::InputResourceOffsets* getInputResourceOffsets() const;
    private:
        sce::Gnmx::VsShader* mpVs;  // offset: 0x18
        sce::Gnmx::EsShader* mpEs;  // offset: 0x20
        void* mpFetchShader;  // offset: 0x28
        u32 mShaderModifier;  // offset: 0x30
        sce::Gnmx::InputResourceOffsets mInputResourceOffsets;  // offset: 0x34
    };
}  // namespace nPS4

namespace nPS4 {
    class GeometryShaderObject : public nPS4::ShaderObject
    {
    public:
        GeometryShaderObject();
        virtual ~GeometryShaderObject() {}
        virtual void create(void*, u32);  // vtable slot 5
        const sce::Gnmx::GsShader* getGsCode() const;
        const sce::Gnmx::InputResourceOffsets* getInputResourceOffsets() const;
    private:
        sce::Gnmx::GsShader* mpGs;  // offset: 0x18
        sce::Gnmx::InputResourceOffsets mInputResourceOffsets;  // offset: 0x20
    };
}  // namespace nPS4

namespace nPS4 {
    class PixelShaderObject : public nPS4::ShaderObject
    {
    public:
        PixelShaderObject();
        virtual ~PixelShaderObject() {}
        virtual void create(void*, u32);  // vtable slot 5
        const sce::Gnmx::PsShader* getPsCode() const;
        const sce::Gnmx::InputResourceOffsets* getInputResourceOffsets() const;
    private:
        sce::Gnmx::PsShader* mpPs;  // offset: 0x18
        sce::Gnmx::InputResourceOffsets mInputResourceOffsets;  // offset: 0x20
    };
}  // namespace nPS4

inline nPS4::GeometryShaderObject::GeometryShaderObject() {
}

inline nPS4::PixelShaderObject::PixelShaderObject() {
}

inline nPS4::VertexShaderObject::VertexShaderObject() {
}
