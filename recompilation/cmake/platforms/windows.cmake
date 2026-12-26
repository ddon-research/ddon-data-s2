# Windows on x86-64: MSYS2's clang64 (the MinGW target with libc++), which
# keeps the Itanium C++ ABI of the PS4 on Windows.

if(NOT CMAKE_CXX_COMPILER)
  if(DEFINED ENV{DDON_CXX})
    file(TO_CMAKE_PATH "$ENV{DDON_CXX}" CMAKE_CXX_COMPILER)
  else()
    set(ddon_msys2 "C:/msys64")
    if(DEFINED ENV{DDON_MSYS2})
      file(TO_CMAKE_PATH "$ENV{DDON_MSYS2}" ddon_msys2)
    endif()
    set(CMAKE_CXX_COMPILER "${ddon_msys2}/clang64/bin/clang++.exe")
    if(NOT EXISTS "${CMAKE_CXX_COMPILER}")
      message(FATAL_ERROR "windows: no compiler at ${CMAKE_CXX_COMPILER}. Install MSYS2 "
        "(https://www.msys2.org), then in its CLANG64 shell: pacman -S "
        "mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-lld mingw-w64-clang-x86_64-zlib. "
        "DDON_MSYS2 names another MSYS2 folder, DDON_CXX another compiler.")
    endif()
  endif()
endif()

set(DDON_PLATFORM windows)
# Programs of this platform run where they are built.
set(DDON_RUNS_HERE ON)
set(DDON_TARGET --target=x86_64-w64-windows-gnu)
# Windows' `long` has 4 bytes, the PS4's 8. host/windows-lp64.h gives the
# reconstruction's own `long` 8 bytes with clang's `__int64`
# (-fms-extensions) once the library headers are read, and libc++'s
# containers the PS4's layout.
set(DDON_COMPILE_OPTIONS -fms-extensions)
set(DDON_FORCED_HEADERS library/src/stub.h host/windows-lp64.h)
# Stand-ins for the few PS4 SDK headers that the sources include.
set(DDON_SYSTEM_INCLUDES host/sdk)
# The programs hold their libraries, so they start without MSYS2 on PATH.
set(DDON_LINK_OPTIONS -static)
# zlib comes from the compiler's own folder, never from another program's.
cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH ddon_bin)
cmake_path(GET ddon_bin PARENT_PATH ZLIB_ROOT)
set(ZLIB_USE_STATIC_LIBS ON)
# Its `uLong` has 4 bytes, where the game's zlib has 8 (library/src/zlib-lp64.cpp).
set(DDON_ZLIB_IS_LLP64 ON)
