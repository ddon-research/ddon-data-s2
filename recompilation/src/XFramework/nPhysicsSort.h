#pragma once

#include <cstdint>
#include <cstddef>

// Declarations
namespace nPhysics { class Sort; }

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using u32 = unsigned int;
using uintptr = __uintptr_t;

namespace nPhysics {
    class Sort
    {
    public:
        Sort();
        virtual ~Sort() {}
        static void SortRadix(u32* __restrict key, uintptr* __restrict address, u32* __restrict key_shelter, uintptr* __restrict address_shelter, const u32 num);
    };
}  // namespace nPhysics

inline nPhysics::Sort::Sort() {
}
