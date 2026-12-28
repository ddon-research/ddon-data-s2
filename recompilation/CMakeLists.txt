cmake_minimum_required(VERSION 3.25)

# A platform is one file, cmake/platforms/<name>.cmake, which its preset names
# as the toolchain: the compiler and every setting that differs. The sources
# are the same on each.
if(NOT CMAKE_TOOLCHAIN_FILE)
  message(FATAL_ERROR "Choose a platform: cmake --workflow --preset <linux, windows, ps4 or openorbis>")
endif()
project(ddon_reconstruction LANGUAGES CXX)
set(CMAKE_CXX_EXTENSIONS OFF)
message(STATUS "Building for ${DDON_PLATFORM} with ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")

option(DDON_BUILD_TESTS "Check the classes' sizes, and test the sample" ON)
option(DDON_BUILD_SAMPLES "Build the load-resource sample, where programs run (Linux, Windows)" ON)
option(DDON_LEAVE_OUT_FAILED_UNITS
  "Finish the library without the units that do not compile, instead of failing" OFF)

include(cmake/Sources.cmake)
include(cmake/Units.cmake)
include(cmake/TrapLink.cmake)

# Warnings: none for the reconstruction (src/), which is written as the game's
# machine code needs it; these for the project's own code (library/, samples/
# and tests/), which reads the headers of src/ as system headers.
set(DDON_WARNINGS -Wall -Wextra)

# How this platform compiles the sources and whatever includes their headers.
add_library(ddon_platform INTERFACE)
target_compile_features(ddon_platform INTERFACE cxx_std_17)
target_compile_options(ddon_platform INTERFACE
  ${DDON_TARGET} ${DDON_COMPILE_OPTIONS} -fno-rtti -fno-exceptions)
foreach(folder IN LISTS DDON_SYSTEM_INCLUDES)
  cmake_path(ABSOLUTE_PATH folder)
  target_include_directories(ddon_platform SYSTEM INTERFACE "${folder}")
endforeach()
# What the sources expect of the PS4's headers and this platform's do not
# give is forced in front of every unit.
foreach(header IN LISTS DDON_FORCED_HEADERS)
  target_compile_options(ddon_platform INTERFACE
    "SHELL:-include \"${PROJECT_SOURCE_DIR}/${header}\"")
endforeach()
# It holds most of the C++ library, so the units read it precompiled, from
# this library of one empty unit.
file(WRITE ${CMAKE_BINARY_DIR}/headers.cpp "// The unit that the forced headers are precompiled for.\n")
add_library(ddon_headers OBJECT ${CMAKE_BINARY_DIR}/headers.cpp)
target_link_libraries(ddon_headers PRIVATE ddon_platform)
target_compile_options(ddon_headers PRIVATE -w)
foreach(header IN LISTS DDON_FORCED_HEADERS)
  target_precompile_headers(ddon_headers PRIVATE "${PROJECT_SOURCE_DIR}/${header}")
endforeach()

# The units, the list of those that do not compile, then the library of the
# others' objects (cmake/Units.cmake).
add_library(ddon_units OBJECT ${DDON_SOURCES})
target_link_libraries(ddon_units PRIVATE ddon_platform)
target_compile_options(ddon_units PRIVATE -w)
set(ddon_unit_objects "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/ddon_units.dir")
set(ddon_list_options "-DUNITS=${ddon_unit_objects}")
if(DDON_LEAVE_OUT_FAILED_UNITS)
  # The empty object of ddon_headers (its precompiled header stands among its
  # objects) takes the place of each unit left out.
  list(APPEND ddon_list_options
    "-DLEFT_OUT=$<FILTER:$<TARGET_OBJECTS:ddon_headers>,EXCLUDE,pch>")
endif()
ddon_list_failed_units(failed-units ALL OPTIONS ${ddon_list_options})
ddon_name_failed_units(ddon_units IN failed-units)

# The game replaces the C++ library's `operator new` and `delete` (MtMemory.cpp)
# with ones that ask its own allocators. A program that runs here keeps the
# host's, which its library calls before those allocators stand: the unit is
# compiled with the others, and its object stays out of the library.
set(ddon_library_objects "$<TARGET_OBJECTS:ddon_units>")
if(DDON_RUNS_HERE)
  set(ddon_library_objects
    "$<FILTER:$<TARGET_OBJECTS:ddon_units>,EXCLUDE,/src/MT/MtMemory[.]cpp[.]>")
endif()
add_library(ddon_reconstruction STATIC ${ddon_library_objects})
set_target_properties(ddon_reconstruction PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(ddon_reconstruction PUBLIC ddon_platform)
add_dependencies(ddon_reconstruction failed-units)
if(DDON_LEAVE_OUT_FAILED_UNITS)
  add_dependencies(failed-units ddon_headers)
  add_custom_command(TARGET ddon_reconstruction POST_BUILD
    COMMAND ${CMAKE_COMMAND} "-DOBJECTS=${ddon_unit_objects}" -DAFTER=ON
      -P ${DDON_FAILED_UNITS_SCRIPT}
    VERBATIM)
endif()

# check-syntax: the compiler reads every unit and writes no code, the quick
# check after a change (cmake --workflow --preset <platform>-check).
add_library(ddon_syntax OBJECT EXCLUDE_FROM_ALL ${DDON_SOURCES})
target_link_libraries(ddon_syntax PRIVATE ddon_platform)
target_compile_options(ddon_syntax PRIVATE -fsyntax-only -w)
ddon_list_failed_units(check-syntax)
ddon_name_failed_units(ddon_syntax IN check-syntax)

if(DDON_FORCED_HEADERS)
  target_precompile_headers(ddon_units REUSE_FROM ddon_headers)
  target_precompile_headers(ddon_syntax REUSE_FROM ddon_headers)
endif()

if(DDON_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

# The load/save library (library/, target ddon_resource) and its
# load-resource sample run where they are built.
if(DDON_RUNS_HERE)
  add_subdirectory(library)
  if(DDON_BUILD_SAMPLES)
    add_subdirectory(samples/load-resource)
  endif()
endif()
