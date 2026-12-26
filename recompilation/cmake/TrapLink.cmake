# A host program linked against the reconstruction, with a definition for
# every symbol its link leaves undefined (traps.cmake). The headers' inline
# bodies, the reconstruction and the program's own files can all reach a
# function or a static member the reconstruction has no definition for.

set(DDON_TRAPS_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/traps.cmake)
# The names of the game's functions and of its other symbols.
set(DDON_GAME_FUNCTIONS ${PROJECT_SOURCE_DIR}/data/functions.tsv)
set(DDON_GAME_SYMBOLS ${PROJECT_SOURCE_DIR}/data/symbols.tsv)

# ddon_add_trap_linked_executable(<name> OBJECTS <object library>...
#                                 [LIBRARIES <imported library>...]
#                                 [LINK_OPTIONS <option>...]):
# the program <name> from the object libraries' objects, the reconstruction
# and <name>-traps.cpp, which a trial link of the same objects writes at
# build time. The objects need an extern "C" ddon_trap(const char*) (the
# load/save library's src/host.cpp has one). The reconstruction is linked
# whole, as the game is: every unit's static constructors run, so the class
# registry holds every class. LIBRARIES are imported targets linked after it (the
# load/save library's zlib, which the game linked with no debug information).
# Their units that do not compile stand in the list at a build's end
# (Units.cmake). A symbol named ddon_... left undefined fails the build:
# it belongs to the host, never to the reconstruction.
function(ddon_add_trap_linked_executable name)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "OBJECTS;LIBRARIES;LINK_OPTIONS")
  if(NOT arg_OBJECTS)
    message(FATAL_ERROR "ddon_add_trap_linked_executable(${name}): no OBJECTS")
  endif()
  include(CheckLinkerFlag)
  set(link_options ${DDON_TARGET} ${DDON_LINK_OPTIONS} ${arg_LINK_OPTIONS})
  check_linker_flag(CXX -fuse-ld=lld DDON_TRAP_LLD)
  if(DDON_TRAP_LLD)
    list(APPEND link_options -fuse-ld=lld)
  endif()

  # The compiler's own tools stand beside it, or beside what its name links to
  # (a distribution's clang++-<version>).
  file(REAL_PATH "${CMAKE_CXX_COMPILER}" compiler)
  cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH beside)
  cmake_path(GET compiler PARENT_PATH beside_real)
  find_program(DDON_CXXFILT NAMES llvm-cxxfilt c++filt HINTS "${beside}" "${beside_real}" REQUIRED)
  # The objects' relocations say which missing symbols are called (traps.cmake).
  find_program(DDON_OBJDUMP NAMES llvm-objdump objdump HINTS "${beside}" "${beside_real}" REQUIRED)
  set(trial_options ${link_options} -Wl,--no-demangle)
  if(DDON_TRAP_LLD)
    list(APPEND trial_options -Wl,--error-limit=0)
  endif()
  set(work ${CMAKE_CURRENT_BINARY_DIR}/${name}-trial)
  set(traps ${CMAKE_CURRENT_BINARY_DIR}/${name}-traps.cpp)
  list(JOIN trial_options "\n" trial_lines)
  set(object_lines)
  set(object_files)
  foreach(objects IN LISTS arg_OBJECTS)
    ddon_name_failed_units(${objects})
    string(APPEND object_lines "$<JOIN:$<TARGET_OBJECTS:${objects}>,\n>\n")
    list(APPEND object_files $<TARGET_OBJECTS:${objects}>)
  endforeach()
  set(library "-Wl,--whole-archive\n$<TARGET_FILE:ddon_reconstruction>\n-Wl,--no-whole-archive\n")
  foreach(imported IN LISTS arg_LIBRARIES)
    string(APPEND library "$<TARGET_LINKER_FILE:${imported}>\n")
  endforeach()
  file(GENERATE OUTPUT ${work}/link-args.txt CONTENT "${object_lines}${library}${trial_lines}\n")
  add_custom_command(
    OUTPUT ${traps}
    COMMAND ${CMAKE_COMMAND}
      "-DCXX=${CMAKE_CXX_COMPILER}" "-DARGS=${work}/link-args.txt" "-DCXXFILT=${DDON_CXXFILT}"
      "-DOBJDUMP=${DDON_OBJDUMP}" "-DGAME_FUNCTIONS=${DDON_GAME_FUNCTIONS}"
      "-DGAME_SYMBOLS=${DDON_GAME_SYMBOLS}"
      "-DTRAPS_FILE=${traps}" "-DWORK=${work}" -DPROGRAM_NAME=${name}
      -P ${DDON_TRAPS_SCRIPT}
    DEPENDS ${arg_OBJECTS} ${object_files} ddon_reconstruction
      $<TARGET_FILE:ddon_reconstruction> ${DDON_TRAPS_SCRIPT}
      ${DDON_GAME_FUNCTIONS} ${DDON_GAME_SYMBOLS}
    COMMENT "Finding what the reconstruction lacks on ${name}'s path"
    VERBATIM)

  add_executable(${name} ${object_files} ${traps})
  target_link_libraries(${name} PRIVATE
    "$<LINK_LIBRARY:WHOLE_ARCHIVE,ddon_reconstruction>" ${arg_LIBRARIES})
  target_link_options(${name} PRIVATE ${link_options})
endfunction()
