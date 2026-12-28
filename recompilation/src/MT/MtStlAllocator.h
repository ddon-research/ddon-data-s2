#pragma once

#include <cstdint>
#include <cstddef>

// Standard library
#include <memory>

// Declarations
template <typename Type> class MtStlAllocator;

template <typename Type>
class MtStlAllocator : public std::allocator<Type>
{
public:
    using pointer = typename std::allocator<Type>::pointer;
    using size_type = typename std::allocator<Type>::size_type;
public:
    template <class U> struct rebind { typedef MtStlAllocator<U> other; };
    template <typename Type1> MtStlAllocator(const MtStlAllocator<Type1>& allocator);
public:
    MtStlAllocator();
    MtStlAllocator(const MtStlAllocator<Type>& allocator);
    pointer allocate(size_type num);
    void deallocate(pointer block, size_type);
};

// Included after the classes: the generic bodies below need these complete.
#include "MtMemory.h"

template <typename Type>
inline MtStlAllocator<Type>::MtStlAllocator() {
}

template <typename Type>
inline auto MtStlAllocator<Type>::allocate(size_type num) -> pointer {
    return static_cast<pointer>(::MtMemory::getAllocator(3)->memAlloc(num * sizeof(Type), 16u));
}

template <typename Type>
inline void MtStlAllocator<Type>::deallocate(pointer block, size_type) {
    ::MtMemory::getAllocator(3)->memFree(block);
}
