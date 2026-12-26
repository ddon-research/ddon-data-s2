# One unit's compile, run as `cmake -P unit.cmake -- <the compiler's command>`
# (Units.cmake). A unit that fails leaves <object>.failed, with the source's path
# on the first line and then its first error after the path within the project,
# and the build goes on.

# A script has no policies of its project: without this line CMake 3 reads a
# quoted word as the variable of that name.
cmake_minimum_required(VERSION 3.25)

set(command)
set(object)
set(source)
set(after_dashes OFF)
math(EXPR last "${CMAKE_ARGC} - 1")
foreach(index RANGE ${last})
  set(argument "${CMAKE_ARGV${index}}")
  if(after_dashes)
    if(previous STREQUAL "-o")
      set(object "${argument}")
    elseif(previous STREQUAL "-c")
      set(source "${argument}")
    endif()
    list(APPEND command "${argument}")
    set(previous "${argument}")
  elseif(argument STREQUAL "--")
    set(after_dashes ON)
  endif()
endforeach()

execute_process(COMMAND ${command} RESULT_VARIABLE code ERROR_VARIABLE errors ECHO_ERROR_VARIABLE)
if(code STREQUAL "0")
  file(REMOVE "${object}.failed")
  # A check writes no object: an empty one says that the unit was read, so the
  # next check reads only what changed since.
  if(NOT EXISTS "${object}")
    file(TOUCH "${object}")
  endif()
  return()
endif()
# Without the precompiled header no unit compiles: that is one fault, not one each.
if(object MATCHES "\\.pch$")
  message(FATAL_ERROR "the headers that every unit reads do not compile")
endif()
string(REGEX MATCH "[^\n]*error:[^\n]*" first "${errors}")
if(first STREQUAL "")
  set(first "the compiler ended with ${code}")
endif()
file(REMOVE "${object}")
cmake_path(CONVERT "${source}" TO_CMAKE_PATH_LIST source)
string(REPLACE "\\" "/" first "${first}")
string(FIND "${first}" "${source}" named)
if(named EQUAL -1)
  set(first "${source}: ${first}")
endif()
cmake_path(GET CMAKE_CURRENT_LIST_DIR PARENT_PATH project)
string(REPLACE "${project}/" "" first "${first}")
file(WRITE "${object}.failed" "${source}\n${first}")
