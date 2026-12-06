#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nPS4 { class ShaderDesc; }

// Type aliases from DWARF
using MT_CHAR = char;
using u32 = unsigned int;
using u8 = unsigned char;

namespace nPS4 {
    class ShaderDesc
    {
    public:
        struct ConstantBuffer;
        struct SamplerState;
        struct TextureBuffer;
        struct Attribute;
    public:
        struct ConstantBuffer
        {
        public:
            struct Element;
        public:
            struct Element
            {
            public:
                MT_CHAR mName[64];  // offset: 0x0
                u8 mType;  // offset: 0x40
                u32 mOffset;  // offset: 0x44
                u32 mSize;  // offset: 0x48
            };
        public:
            MT_CHAR mName[64];  // offset: 0x0
            u32 mResourceIndex;  // offset: 0x40
            u32 mSize;  // offset: 0x44
            Element* mpElements;  // offset: 0x48
            u32 mElementsNum;  // offset: 0x50
        };
    public:
        struct SamplerState
        {
        public:
            MT_CHAR mName[64];  // offset: 0x0
            u32 mResourceIndex;  // offset: 0x40
        };
    public:
        struct TextureBuffer
        {
        public:
            MT_CHAR mName[64];  // offset: 0x0
            u32 mResourceIndex;  // offset: 0x40
        };
    public:
        struct Attribute
        {
        public:
            u32 mResourceIndex;  // offset: 0x0
        };
    public:
        ShaderDesc();
        virtual ~ShaderDesc() {}
        void create(void*, u32);
        u32 getConstantBuffersNum() const;
        const ConstantBuffer* getConstantBuffer(u32 index) const;
        u32 getSamplerStatesNum() const;
        const SamplerState* getSamplerState(u32 index) const;
        u32 getTextureBuffersNum() const;
        const TextureBuffer* getTextureBuffer(u32 index) const;
        u32 getInputAttributesNum() const;
        const Attribute* getInputAttribute(u32) const;
    private:
        ConstantBuffer* mpConstantBuffers;  // offset: 0x8
        u32 mConstantBuffersNum;  // offset: 0x10
        SamplerState* mpSamplerStates;  // offset: 0x18
        u32 mSamplerStatesNum;  // offset: 0x20
        TextureBuffer* mpTextureBuffers;  // offset: 0x28
        u32 mTextureBuffersNum;  // offset: 0x30
        Attribute* mpInputAttributes;  // offset: 0x38
        u32 mInputAttributesNum;  // offset: 0x40
    };
}  // namespace nPS4

inline nPS4::ShaderDesc::ShaderDesc() {
}
