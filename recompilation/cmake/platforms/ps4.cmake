# The PS4 with the Orbis SDK in SCE_ORBIS_SDK_DIR: its compiler, its archiver
# and its own headers. Nothing runs on the computer that builds it.

if(NOT DEFINED ENV{SCE_ORBIS_SDK_DIR})
  message(FATAL_ERROR "ps4: set SCE_ORBIS_SDK_DIR to the folder of the Orbis SDK 12.000")
endif()
file(TO_CMAKE_PATH "$ENV{SCE_ORBIS_SDK_DIR}" ddon_orbis)
set(CMAKE_CXX_COMPILER "${ddon_orbis}/host_tools/bin/orbis-clang++.exe")
set(CMAKE_AR "${ddon_orbis}/host_tools/bin/orbis-ar.exe" CACHE FILEPATH "The Orbis SDK's archiver")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(DDON_PLATFORM ps4)
set(DDON_RUNS_HERE OFF)
