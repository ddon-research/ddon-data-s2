#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "nDrawInputLayout.h"

// Forward declarations
namespace nDraw { struct INPUT_ELEMENT; }
namespace nDraw { struct InputLayouts; }
namespace nDraw { struct ST_EXPRESSION; }
namespace nPS4 { class GeometryShaderObject; }
namespace nPS4 { class PixelShaderObject; }
namespace nPS4 { class VertexShaderObject; }

namespace nDraw {
    enum CLASS_TYPE
    {
        CT_UNDEFINED = 0,
        CT_VOID = 1,
        CT_SCALAR = 2,
        CT_VECTOR = 3,
        CT_MATRIX = 4,
        CT_STRUCT = 5,
        CT_OBJECT = 6,
    };
}  // namespace nDraw

namespace nDraw {
    enum DATA_TYPE
    {
        DT_UNDEFINED = 0,
        DT_FLOAT = 1,
        DT_HALF = 2,
        DT_BOOL = 3,
        DT_INT = 4,
        DT_UINT = 5,
        DT_DOUBLE = 6,
        DT_STRING = 7,
        DT_VOID = 8,
    };
}  // namespace nDraw

namespace nDraw {
    enum OBJECT_TYPE
    {
        OT_CBUFFER = 0,
        OT_TEXTURE = 1,
        OT_FUNCTION = 2,
        OT_SAMPLER = 3,
        OT_BLEND = 4,
        OT_DEPTHSTENCIL = 5,
        OT_RASTERIZER = 6,
        OT_TECHNIQUE = 7,
        OT_STRUCT = 8,
        OT_INPUTLAYOUT = 9,
        OT_SAMPLERCMP = 10,
        OT_POINTSTREAM = 11,
        OT_LINESTREAM = 12,
        OT_TRIANGLESTREAM = 13,
        OT_INPUTPATCH = 14,
        OT_OUTPUTPATCH = 15,
    };
}  // namespace nDraw

namespace nDraw {
    enum SHADER_TYPE
    {
        SHADER_VS = 0,
        SHADER_PS = 1,
        SHADER_GS = 2,
        SHADER_HS = 3,
        SHADER_DS = 4,
        SHADER_CS = 5,
        SHADER_ES = 6,
    };
}  // namespace nDraw

// Declarations
namespace nDraw { struct CBUFFER; }
namespace nDraw { struct FUNCTION; }
namespace nDraw { struct INPUTLAYOUT; }
namespace nDraw { struct OBJECT; }
namespace nDraw { struct PASS; }
namespace nDraw { struct SHADER; }
namespace nDraw { struct SHADER_CODE; }
namespace nDraw { struct SHADER_DESC; }
namespace nDraw { struct SHADER_INPUT; }
namespace nDraw { struct SHADER_KEY; }
namespace nDraw { struct SHADER_OBJECT_KEY; }
namespace nDraw { struct SHADER_PARAM; }
namespace nDraw { struct SHADER_PARAMINFO; }
namespace nDraw { struct SQ_BASE; }
namespace nDraw { struct STRUCT; }
namespace nDraw { struct ST_BASE; }
namespace nDraw { struct ST_BLOCK; }
namespace nDraw { struct ST_DECLARATION; }
namespace nDraw { struct ST_DO; }
namespace nDraw { struct ST_FOR; }
namespace nDraw { struct ST_IF; }
namespace nDraw { struct ST_RETURN; }
namespace nDraw { struct ST_SWITCH; }
namespace nDraw { struct ST_WHILE; }
namespace nDraw { struct TECHNIQUE; }
namespace nDraw { struct VARIABLE; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using __uint64_t = long unsigned int;
namespace nDraw { using HComputeShader = void*; }
namespace nDraw { using HDomainShader = void*; }
namespace nDraw { using HGeometryShader = nPS4::GeometryShaderObject*; }
namespace nDraw { using HHullShader = void*; }
namespace nDraw { using HInputLayout = nDraw::InputLayouts*; }
namespace nDraw { using HPixelShader = nPS4::PixelShaderObject*; }
namespace nDraw { using HVertexShader = nPS4::VertexShaderObject*; }
using u16 = unsigned short;
using u64 = __uint64_t;

namespace nDraw {
    struct OBJECT
    {
    public:
        MT_CTSTR name;  // offset: 0x0
        MT_CTSTR sname;  // offset: 0x8
        u32 type : 6;  // offset: 0x10
        u32 attr : 16;  // offset: 0x10
        u32 annotation_num : 10;  // offset: 0x10
        u32 sindex : 16;  // offset: 0x14
        u32 index : 16;  // offset: 0x14
        u32 hash;  // offset: 0x18
        u32 padding1;  // offset: 0x1c
        nDraw::VARIABLE* annotations;  // offset: 0x20
    };
}  // namespace nDraw

namespace nDraw {
    struct PASS
    {
    public:
        SO_HANDLE vs_handle;  // offset: 0x0
        SO_HANDLE ps_handle;  // offset: 0x4
        SO_HANDLE gs_handle;  // offset: 0x8
        SO_HANDLE hs_handle;  // offset: 0xc
        SO_HANDLE ds_handle;  // offset: 0x10
        SO_HANDLE cs_handle;  // offset: 0x14
        union
        {
        public:
            struct
            {
            public:
                u32 blend : 10;  // offset: 0x0
                u32 rasterizer : 10;  // offset: 0x0
                u32 depthstencil : 12;  // offset: 0x0
            };  // offset: 0x0
            u32 states;  // offset: 0x0
        };  // offset: 0x18
        u32 technique : 16;  // offset: 0x1c
        u32 annotation_num : 16;  // offset: 0x1c
        MT_CTSTR name;  // offset: 0x20
        nDraw::VARIABLE* annotations;  // offset: 0x28
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_CODE
    {
    public:
        u32 reserved : 1;  // offset: 0x0
        u32 compiled : 1;  // offset: 0x0
        u32 regcount : 8;  // offset: 0x0
        u32 codesize : 22;  // offset: 0x0
        u32 crc;  // offset: 0x4
        void* pcode;  // offset: 0x8
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_DESC
    {
    public:
        u32 colorout : 8;  // offset: 0x0
        u32 depthout : 1;  // offset: 0x0
        u32 discard : 1;  // offset: 0x0
        u32 compiled : 1;  // offset: 0x0
        u32 reserved : 21;  // offset: 0x0
        u32 padding;  // offset: 0x4
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_INPUT
    {
    public:
        SO_HANDLE layouts[4];  // offset: 0x0
        u32 crc;  // offset: 0x10
        u32 padding1;  // offset: 0x14
        void* playout;  // offset: 0x18
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_OBJECT_KEY
    {
    public:
        SO_HANDLE handle;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        union
        {
        public:
            SO_HANDLE hdata;  // offset: 0x0
            void* pdata;  // offset: 0x0
        };  // offset: 0x8
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_PARAM
    {
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 slot : 6;  // offset: 0x0
                u32 index : 10;  // offset: 0x0
                u32 size : 16;  // offset: 0x0
            } constant;  // offset: 0x0
            struct
            {
            public:
                u32 slot : 6;  // offset: 0x0
                u32 index : 10;  // offset: 0x0
                u32 reserve : 16;  // offset: 0x0
            } sampler;  // offset: 0x0
            struct
            {
            public:
                u32 slot : 6;  // offset: 0x0
                u32 index : 10;  // offset: 0x0
                u32 reserve : 16;  // offset: 0x0
            } texture;  // offset: 0x0
        };  // offset: 0x0
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_PARAMINFO
    {
    public:
        u32 param_num : 8;  // offset: 0x0
        u32 sampler_num : 8;  // offset: 0x0
        u32 texture_num : 8;  // offset: 0x0
        u32 cbuffer_num : 8;  // offset: 0x0
    };
}  // namespace nDraw

namespace nDraw {
    struct SQ_BASE
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 reserved : 28;  // offset: 0x0
    };
}  // namespace nDraw

namespace nDraw {
    struct STRUCT : public nDraw::OBJECT
    {
    public:
        u32 size : 10;  // offset: 0x28
        u32 member_num : 12;  // offset: 0x28
        u32 rcount : 10;  // offset: 0x28
        u32 padding1;  // offset: 0x2c
        nDraw::VARIABLE* members;  // offset: 0x30
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_BASE
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 reserved : 28;  // offset: 0x0
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_BLOCK
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 statement_num : 16;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_BASE* statements[1];  // offset: 0x8
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_DECLARATION
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 variable : 14;  // offset: 0x0
        u32 reserved : 14;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pinitializer;  // offset: 0x8
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_DO
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 reserved : 16;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pcondition;  // offset: 0x8
        nDraw::ST_BASE* pstatement;  // offset: 0x10
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_FOR
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 initializer_num : 8;  // offset: 0x0
        u32 iterator_num : 8;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pcondition;  // offset: 0x8
        nDraw::ST_BASE* pstatement;  // offset: 0x10
        nDraw::ST_BASE* psubstatement[1];  // offset: 0x18
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_IF
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 reserved : 16;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pcondition;  // offset: 0x8
        nDraw::ST_BASE* pthen;  // offset: 0x10
        nDraw::ST_BASE* pelse;  // offset: 0x18
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_RETURN
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 reserved : 28;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pstatement;  // offset: 0x8
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_SWITCH
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 reserved : 16;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pselector;  // offset: 0x8
        nDraw::ST_BASE* pstatement;  // offset: 0x10
    };
}  // namespace nDraw

namespace nDraw {
    struct ST_WHILE
    {
    public:
        u32 type : 4;  // offset: 0x0
        u32 attrtype : 4;  // offset: 0x0
        u32 attrcount : 8;  // offset: 0x0
        u32 reserved : 16;  // offset: 0x0
        u32 padding1;  // offset: 0x4
        nDraw::ST_EXPRESSION* pcondition;  // offset: 0x8
        nDraw::ST_BASE* pstatement;  // offset: 0x10
    };
}  // namespace nDraw

namespace nDraw {
    struct TECHNIQUE : public nDraw::OBJECT
    {
    public:
        u32 pass_num : 16;  // offset: 0x28
        u32 segmentation : 1;  // offset: 0x28
        u32 reserved2 : 15;  // offset: 0x28
        u32 padding1;  // offset: 0x2c
        nDraw::PASS passes[1];  // offset: 0x30
    };
}  // namespace nDraw

namespace nDraw {
    struct VARIABLE
    {
    public:
        MT_CTSTR name;  // offset: 0x0
        u32 attr : 19;  // offset: 0x8
        u32 ctype : 3;  // offset: 0x8
        u32 size : 10;  // offset: 0x8
        union
        {
        public:
            struct
            {
            public:
                u32 dtype : 4;  // offset: 0x0
                u32 col_num : 4;  // offset: 0x0
                u32 row_num : 4;  // offset: 0x0
                u32 reserved : 8;  // offset: 0x0
                u32 element_num : 12;  // offset: 0x0
            };  // offset: 0x0
            struct
            {
            public:
                u32 hstruct : 12;  // offset: 0x0
                u32 padding4 : 8;  // offset: 0x0
                u32 padding : 12;  // offset: 0x0
            };  // offset: 0x0
            struct
            {
            public:
                u32 padding2 : 12;  // offset: 0x0
                u32 otype : 4;  // offset: 0x0
                u32 ttype : 4;  // offset: 0x0
                u32 padding3 : 12;  // offset: 0x0
            };  // offset: 0x0
        };  // offset: 0xc
        MT_CTSTR sname;  // offset: 0x10
        u32 sindex : 8;  // offset: 0x18
        u32 offset : 10;  // offset: 0x18
        u32 svalue : 6;  // offset: 0x18
        u32 annotation_num : 8;  // offset: 0x18
        u32 padding1;  // offset: 0x1c
        nDraw::VARIABLE* annotations;  // offset: 0x20
        void* pinitvalues;  // offset: 0x28
    };
}  // namespace nDraw

namespace nDraw {
    struct CBUFFER : public nDraw::OBJECT
    {
    public:
        u32 size : 16;  // offset: 0x28
        u32 variable_num : 16;  // offset: 0x28
        u32 crc;  // offset: 0x2c
        nDraw::VARIABLE* variables;  // offset: 0x30
        void* pinitvalues;  // offset: 0x38
    };
}  // namespace nDraw

namespace nDraw {
    struct FUNCTION : public nDraw::OBJECT
    {
    public:
        u32 argument_num : 8;  // offset: 0x28
        u32 local_num : 12;  // offset: 0x28
        u32 immediate_num : 12;  // offset: 0x28
        u32 object_num : 10;  // offset: 0x2c
        u32 depend_num : 9;  // offset: 0x2c
        u32 direct_call : 1;  // offset: 0x2c
        u32 attrtype : 4;  // offset: 0x2c
        u32 attrcount : 8;  // offset: 0x2c
        u32 domain : 2;  // offset: 0x30
        u32 partitioning : 3;  // offset: 0x30
        u32 output_topology : 2;  // offset: 0x30
        u32 maxtessfactor : 13;  // offset: 0x30
        u32 patchconstant_func : 12;  // offset: 0x30
        u32 padding1;  // offset: 0x34
        nDraw::VARIABLE* locals;  // offset: 0x38
        u32* immediates;  // offset: 0x40
        nDraw::ST_BASE* pstatement;  // offset: 0x48
        u16* objects;  // offset: 0x50
        u16* depends;  // offset: 0x58
        nDraw::VARIABLE ret;  // offset: 0x60
    };
}  // namespace nDraw

namespace nDraw {
    struct INPUTLAYOUT : public nDraw::OBJECT
    {
    public:
        u32 element_num : 16;  // offset: 0x28
        u32 stride : 16;  // offset: 0x28
        u32 padding1;  // offset: 0x2c
        void* pdefaultvalues;  // offset: 0x30
        nDraw::INPUT_ELEMENT elements[1];  // offset: 0x38
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER
    {
    public:
        nDraw::SHADER_DESC desc;  // offset: 0x0
        nDraw::SHADER_PARAM* params;  // offset: 0x8
        nDraw::SHADER_PARAMINFO vs_param;  // offset: 0x10
        nDraw::SHADER_PARAMINFO ps_param;  // offset: 0x14
        nDraw::SHADER_PARAMINFO gs_param;  // offset: 0x18
        nDraw::SHADER_PARAMINFO hs_param;  // offset: 0x1c
        nDraw::SHADER_PARAMINFO ds_param;  // offset: 0x20
        nDraw::SHADER_PARAMINFO cs_param;  // offset: 0x24
        nDraw::HVertexShader pvs;  // offset: 0x28
        nDraw::HPixelShader pps;  // offset: 0x30
        nDraw::HGeometryShader pgs;  // offset: 0x38
        nDraw::HHullShader phs;  // offset: 0x40
        nDraw::HDomainShader pds;  // offset: 0x48
        nDraw::HComputeShader pcs;  // offset: 0x50
        nDraw::HInputLayout playout;  // offset: 0x58
        u32* resources;  // offset: 0x60
        u32 resource_num;  // offset: 0x68
        u32 padding;  // offset: 0x6c
    };
}  // namespace nDraw

namespace nDraw {
    struct SHADER_KEY
    {
    public:
        u64 id;  // offset: 0x0
        u32 version;  // offset: 0x8
        u32 size;  // offset: 0xc
        SO_HANDLE technique;  // offset: 0x10
        SO_HANDLE layouts[4];  // offset: 0x14
        u32 encode_targets;  // offset: 0x24
        u32 reserved;  // offset: 0x28
        u16 tech_pass;  // offset: 0x2c
        u16 key_num;  // offset: 0x2e
        nDraw::SHADER_OBJECT_KEY keys[1];  // offset: 0x30
    };
}  // namespace nDraw
