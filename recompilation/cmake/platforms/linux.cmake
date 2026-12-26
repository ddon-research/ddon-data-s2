# Linux on x86-64: any clang++, with the system's own C and C++ libraries.
#
# The reconstruction assumes the PS4's data model (an 8-byte `long`, the
# System V and Itanium ABIs), which x86-64 Linux shares.

if(NOT CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER clang++)
  if(DEFINED ENV{DDON_CXX})
    set(CMAKE_CXX_COMPILER "$ENV{DDON_CXX}")
  endif()
endif()

set(DDON_PLATFORM linux)
# Programs of this platform run where they are built.
set(DDON_RUNS_HERE ON)
set(DDON_TARGET --target=x86_64-linux-gnu)
# -fshort-wchar gives wchar_t the PS4's 2 bytes, which Linux makes 4: every
# member after an MT_WCHAR array would move. The sources call no
# wide-character function of the C library, whose 4-byte form it would miss.
set(DDON_COMPILE_OPTIONS -fshort-wchar)
# The first reports a function whose body is missing; the others rename the C
# library's thread handles while its headers are read, and give libstdc++'s
# containers the PS4's layout.
set(DDON_FORCED_HEADERS library/src/stub.h host/host-libc.h host/host-stl.h)
# Stand-ins for the few PS4 SDK headers that the sources include.
set(DDON_SYSTEM_INCLUDES host/sdk)
