#pragma once

#include <cstdint>
#include <cstddef>

// Type aliases from DWARF
using u32 = unsigned int;

namespace via {
    namespace Thread {

        void msecSleep(u32 int_ms);
        void secSleep(u32 int_s);

    }  // namespace Thread
}  // namespace via
