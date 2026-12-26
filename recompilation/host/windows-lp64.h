// The Windows build's forced include. The reconstruction
// follows DWARF, where `long` and `unsigned long` are 8 bytes (the PS4 is
// LP64); Windows is LLP64, where they are 4. MinGW's clang keeps the Itanium
// C++ ABI the PS4 uses (a derived class's members go in its base's tail
// padding, which MSVC's ABI never does), so the 64-bit `long` is the one
// difference left.
//
// The C and C++ library headers the sources include are parsed here first,
// with the platform's own `long`; their include guards make the sources'
// later includes no-ops. Only then does `long` name the 8-byte type, for the
// reconstruction's own declarations: every `long` they spell is DWARF's
// 8-byte `long int`, `long unsigned int` or `long long int` (they spell no
// `long double`). The name is `__int64`, one keyword of clang's
// (-fms-extensions): it may stand twice, so `long long int` keeps its meaning,
// where `long long` in its place would give four `long`s, which is an error.
// A literal's suffix (`0ul`) keeps the platform's 4-byte type: no directive
// reaches it.
//
// The load/save library (library/) and its sample add <algorithm>, <chrono>,
// <cmath>, <cstdio>, <cstdlib>, <cstring>, <filesystem>, <fstream>,
// <iterator>, <string>, <system_error>, <type_traits> and <unordered_set>.
// The SDK stand-ins under host/sdk add <sched.h>, <stdint.h>, <sys/types.h>,
// <time.h> and <x86intrin.h> (`<sce_atomic.h>`'s, which the sources include
// after their own declarations begin).
//
// A library header first included after this point would be parsed with the
// wider `long` and fails loudly (its `long` and `long long` overloads
// collide): add it to the list.
#pragma once

#include "sdk-includes.h"
#include "host-containers.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <new>
#include <sched.h>
#include <set>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
#include <system_error>
#include <time.h>
#include <type_traits>
#include <unordered_set>
#include <utility>
#include <vector>
#include <x86intrin.h>

#undef __int64
#define long __int64
