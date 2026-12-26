# The load/save library (ddon_resource): loads a root's resource file through
# the game's own `load`, saves it through its own `save`, and destroys it,
# outside any test runner. Its interface is include/ddon/resource.h (standard
# headers only); src/ holds its implementation: resource.cpp, the interface's;
# pc_layout.cpp, the formats of the PC client's 32-bit files that it translates;
# host.cpp, memory, files and stubs (isolate_posix.cpp forks an inner load,
# isolate_other.cpp is Windows', where it cannot); engine/, the stand-ins for
# the engine's services that a load asks for, a file for each; and sdk.cpp,
# the PS4 SDK's functions. roots/ holds the roots it offers: roots.cpp expands
# roots.inc's one line per root through src/root.h's hooks, and roots.h
# includes the roots' headers and their records' field lists, both generated.
# Built on the Linux and Windows hosts.
#
# A program links it with ddon_add_trap_linked_executable(<name> OBJECTS
# <its objects> ddon_resource LIBRARIES ${DDON_RESOURCE_LIBRARIES}
# ...): the reconstruction goes in whole, so every unit's static constructors
# run and the class registry holds every class a file may name only by a
# string, as in the game.

include(${CMAKE_CURRENT_SOURCE_DIR}/Includes.cmake)  # the folders of the engine headers src/ includes

# zlib: the game linked it with no debug information, so the reconstruction
# declares its API (rArchive's streams call inflate) and the host supplies
# it. Inflate's output is fixed by the format, whatever zlib's version.
find_package(ZLIB GLOBAL)
if(NOT ZLIB_FOUND)
  message(FATAL_ERROR "The load/save library needs zlib's headers and library. Ubuntu: "
    "sudo apt install zlib1g-dev; Arch: sudo pacman -S zlib; MSYS2: pacman -S "
    "mingw-w64-clang-x86_64-zlib.")
endif()
set(DDON_RESOURCE_LIBRARIES ZLIB::ZLIB PARENT_SCOPE)
# Windows' zlib has a 4-byte uLong where DWARF's stream has 8 bytes: the
# link wraps the three calls the reconstruction makes, and src/zlib-lp64.cpp
# copies the stream between the two layouts around each.
set(ddon_zlib_adapter)
set(ddon_link_options)
if(DDON_ZLIB_IS_LLP64)
  set(ddon_zlib_adapter src/zlib-lp64.cpp)
  set(ddon_link_options -Wl,--wrap=inflateInit_ -Wl,--wrap=inflate -Wl,--wrap=inflateEnd)
endif()
set(DDON_RESOURCE_LINK_OPTIONS ${ddon_link_options} PARENT_SCOPE)

add_library(ddon_resource OBJECT
  src/resource.cpp src/pc_layout.cpp src/host.cpp src/isolate_posix.cpp src/isolate_other.cpp
  src/engine/engine.cpp src/engine/registry.cpp src/engine/resources.cpp src/engine/files.cpp
  src/engine/archives.cpp src/engine/graphics.cpp src/engine/managers.cpp src/engine/gui.cpp
  src/sdk.cpp ${ddon_zlib_adapter} roots/roots.cpp)
target_compile_options(ddon_resource PRIVATE ${DDON_WARNINGS})
ddon_name_failed_units(ddon_resource)
target_include_directories(ddon_resource
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}/include/ddon)
target_include_directories(ddon_resource SYSTEM
  PRIVATE ${PROJECT_SOURCE_DIR}/src ${DDON_LIBRARY_INCLUDES})
target_link_libraries(ddon_resource PUBLIC ddon_platform ZLIB::ZLIB)
# A root's field dump reads its records' private members, as a debugger
# would.
set_source_files_properties(roots/roots.cpp PROPERTIES COMPILE_OPTIONS -fno-access-control)
