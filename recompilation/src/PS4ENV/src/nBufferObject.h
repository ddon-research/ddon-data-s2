#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nPS4 { class BufferObject; }

// Type aliases from DWARF
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace nPS4 {
    class BufferObject
    {
    public:
        virtual ~BufferObject() {}
        virtual void Release();  // vtable slot 2
        virtual void* GetBufferPointer();  // vtable slot 3
        virtual u32 GetBufferSize();  // vtable slot 4
        static void* operator new(size_t);
        static void operator delete(void*);
    protected:
        void* mpBuffer;  // offset: 0x8
        u32 mBufferSize;  // offset: 0x10
    };
}  // namespace nPS4
