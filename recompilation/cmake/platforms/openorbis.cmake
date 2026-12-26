# The PS4 with the open OpenOrbis toolchain in OO_PS4_TOOLCHAIN (the variable
# its samples use) and any clang++, for builders without the Orbis SDK.
# Nothing runs on the computer that builds it.

if(NOT DEFINED ENV{OO_PS4_TOOLCHAIN})
  message(FATAL_ERROR "openorbis: set OO_PS4_TOOLCHAIN to the OpenOrbis PS4 toolchain")
endif()
file(TO_CMAKE_PATH "$ENV{OO_PS4_TOOLCHAIN}" DDON_OPENORBIS)
if(NOT EXISTS "${DDON_OPENORBIS}/include/c++/v1")
  # A git clone's include/ has the PS4 headers alone.
  message(FATAL_ERROR "openorbis: no include/c++/v1 under OO_PS4_TOOLCHAIN (${DDON_OPENORBIS}). "
    "Only the release archive holds the C and C++ headers: download toolchain-llvm-18.tar.gz from "
    "https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/releases/tag/v0.5.4, extract it, and set "
    "OO_PS4_TOOLCHAIN to the OpenOrbis/PS4Toolchain folder inside it.")
endif()
if(NOT CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER clang++)
  if(DEFINED ENV{DDON_CXX})
    file(TO_CMAKE_PATH "$ENV{DDON_CXX}" CMAKE_CXX_COMPILER)
  elseif(CMAKE_HOST_WIN32)
    set(ddon_msys2 "C:/msys64")
    if(DEFINED ENV{DDON_MSYS2})
      file(TO_CMAKE_PATH "$ENV{DDON_MSYS2}" ddon_msys2)
    endif()
    set(CMAKE_CXX_COMPILER "${ddon_msys2}/clang64/bin/clang++.exe")
  endif()
endif()

set(DDON_PLATFORM openorbis)
set(DDON_RUNS_HERE OFF)
# The triple is the PS4's own, which upstream clang knows: OpenOrbis's samples
# use x86_64-pc-freebsd12-elf, whose 4-byte wchar_t moves every member after
# an MT_WCHAR array.
set(DDON_TARGET --target=x86_64-scei-ps4)
# _DEFAULT_SOURCE keeps the POSIX calls libc++ makes visible at -std=c++17,
# which musl hides under __STRICT_ANSI__.
set(DDON_COMPILE_OPTIONS -fPIC -funwind-tables -D_DEFAULT_SOURCE
  "SHELL:-isysroot \"${DDON_OPENORBIS}\"")
# It renames musl's thread handles while the library's headers are read, and
# gives libc++'s containers the PS4's layout.
set(DDON_FORCED_HEADERS host/openorbis-libc.h)
# The toolchain's headers (musl's and libc++'s), then stand-ins for the SDK
# headers that it lacks.
set(DDON_SYSTEM_INCLUDES "${DDON_OPENORBIS}/include" "${DDON_OPENORBIS}/include/c++/v1" host/sdk)
